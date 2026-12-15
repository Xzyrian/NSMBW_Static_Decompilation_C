/* gm_boss_05.c - d_en_bossNP's boss units (linked 0x80B59F00-0x80B73A7B), the profiles built at
 * 0x80B59F00-0x80B671D0: daEnBossLudwig_c (EN_BOSS_LUDWIG), daEnBossMorton_c (EN_BOSS_MORTON),
 * daEnBossRoy_c (EN_BOSS_ROY), daEnBossWendy_c (EN_BOSS_WENDY): the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_boss-05.md). Functions that were in gm_eb_boss.c
 * (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnBossWendy_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-
 * Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts
 * "probably" is a reading of its calls and fields, not of every branch; "not read further" lists
 * what a function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EBL_SIZE            4376        /* daEnBossLudwig_c */
#define EBM_SIZE            3744        /* daEnBossMorton_c */
#define EBR_SIZE            4328        /* daEnBossRoy_c */
#define EBW_SIZE            3992        /* daEnBossWendy_c */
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
#define AC_MAX_SPEED_F      272         /* dBaseActor_c: float mMaxSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define AWMMAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define AWMPLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define CSSEQMNG_P          0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCCRSIN_C_M_ISDISPOFF 0x8042A1B0u /* dScCrsin_c::m_isDispOff */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_803576F4          0x803576F4u /* (by use) */
#define D_80358144          0x80358144u /* (by use) */
#define D_80358184          0x80358184u /* (by use) */
#define D_803581C4          0x803581C4u /* (by use) */
#define D_80358204          0x80358204u /* (by use) */
#define D_80358244          0x80358244u /* (by use) */
#define D_80358284          0x80358284u /* (by use) */
#define D_803582C4          0x803582C4u /* (by use) */
#define D_80358304          0x80358304u /* (by use) */
#define D_80358344          0x80358344u /* (by use) */
#define D_80358384          0x80358384u /* (by use) */
#define D_80358404          0x80358404u /* (by use) */
#define D_80358484          0x80358484u /* (by use) */
#define D_80358544          0x80358544u /* (by use) */
#define D_80358584          0x80358584u /* (by use) */
#define D_803585C4          0x803585C4u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358744          0x80358744u /* (by use) */
#define D_80358784          0x80358784u /* (by use) */
#define D_803587C4          0x803587C4u /* (by use) */
#define D_80358804          0x80358804u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80377DE0          0x80377DE0u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8099A528          0x8099A528u /* (by use) */
#define D_80B1CF10          0x80B1CF10u /* (by use) */
#define D_80B215E0          0x80B215E0u /* (by use) */
#define D_80B21620          0x80B21620u /* (by use) */
#define D_80B26BB0          0x80B26BB0u /* (by use) */
#define EBL_BSS_D140        0x80B8D140u /* (daEnBossLudwig_c's bss, by use) */
#define EBL_DATA_3EB0       0x80B83EB0u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3F88       0x80B83F88u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3F98       0x80B83F98u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FA4       0x80B83FA4u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FB0       0x80B83FB0u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FB8       0x80B83FB8u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FC4       0x80B83FC4u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FD0       0x80B83FD0u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FE0       0x80B83FE0u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_3FE8       0x80B83FE8u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_4020       0x80B84020u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_46D8       0x80B846D8u /* (daEnBossLudwig_c's data, by use) */
#define EBL_DATA_4DE4       0x80B84DE4u /* (daEnBossLudwig_c's data, by use) */
#define EBL_PROFILE         0x80B83B18u /* the profile EN_BOSS_LUDWIG (its build first) and the unit's data after it */
#define EBL_RO_50A8         0x80B750A8u /* (daEnBossLudwig_c's rodata, by use) */
#define EBL_RO_5250         0x80B75250u /* (daEnBossLudwig_c's rodata, by use) */
#define EBL_SID_AIRBEGIN    0x80B8D14Cu /* daEnBossLudwig_c StateID_AirBegin (sFStateID_c, its static init) */
#define EBL_SID_AIRFALL     0x80B8D24Cu /* daEnBossLudwig_c StateID_AirFall (sFStateID_c, its static init) */
#define EBL_SID_AIRHIGH     0x80B8D30Cu /* daEnBossLudwig_c StateID_AirHigh (sFStateID_c, its static init) */
#define EBL_SID_AIRJUMP     0x80B8D18Cu /* daEnBossLudwig_c StateID_AirJump (sFStateID_c, its static init) */
#define EBL_SID_AIRRISE_1ST 0x80B8D1CCu /* daEnBossLudwig_c StateID_AirRise_1st (sFStateID_c, its static init) */
#define EBL_SID_AIRSTOMP    0x80B8D34Cu /* daEnBossLudwig_c StateID_AirStomp (sFStateID_c, its static init) */
#define EBL_SID_ATTACK      0x80B8D44Cu /* daEnBossLudwig_c StateID_Attack (sFStateID_c, its static init) */
#define EBL_SID_DEMOESCAPE_JUMP 0x80B8D60Cu /* daEnBossLudwig_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBL_SID_DEMOESCAPE_READY 0x80B8D5CCu /* daEnBossLudwig_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBL_SID_DEMOFALL    0x80B8D50Cu /* daEnBossLudwig_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBL_SID_DEMOFALLED  0x80B8D54Cu /* daEnBossLudwig_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EBL_SID_LANDON      0x80B8D38Cu /* daEnBossLudwig_c StateID_LandOn (sFStateID_c, its static init) */
#define EBL_SID_QUICKATTACK 0x80B8D4CCu /* daEnBossLudwig_c StateID_QuickAttack (sFStateID_c, its static init) */
#define EBL_SID_QUICKATTACKST 0x80B8D48Cu /* daEnBossLudwig_c StateID_QuickAttackSt (sFStateID_c, its static init) */
#define EBL_SID_SHELLATK_ED 0x80B8D68Cu /* daEnBossLudwig_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBL_VTABLE          0x80B84028u /* daEnBossLudwig_c's vtable */
#define EBM_BSS_D6C8        0x80B8D6C8u /* (daEnBossMorton_c's bss, by use) */
#define EBM_DATA_525C       0x80B8525Cu /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_5268       0x80B85268u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_5288       0x80B85288u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_5298       0x80B85298u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_52A4       0x80B852A4u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_52B4       0x80B852B4u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_52EC       0x80B852ECu /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_5948       0x80B85948u /* (daEnBossMorton_c's data, by use) */
#define EBM_DATA_5E00       0x80B85E00u /* (daEnBossMorton_c's data, by use) */
#define EBM_PROFILE         0x80B84E50u /* the profile EN_BOSS_MORTON (its build first) and the unit's data after it */
#define EBM_RO_5310         0x80B75310u /* (daEnBossMorton_c's rodata, by use) */
#define EBM_RO_5398         0x80B75398u /* (daEnBossMorton_c's rodata, by use) */
#define EBM_RO_53F0         0x80B753F0u /* (daEnBossMorton_c's rodata, by use) */
#define EBM_SID_AIRSPIN     0x80B8D6D4u /* daEnBossMorton_c StateID_AirSpin (sFStateID_c, its static init) */
#define EBM_SID_AIRWAIT     0x80B8D714u /* daEnBossMorton_c StateID_AirWait (sFStateID_c, its static init) */
#define EBM_SID_BIGJUMP     0x80B8D894u /* daEnBossMorton_c StateID_BigJump (sFStateID_c, its static init) */
#define EBM_SID_DEMOESCAPE_JUMP 0x80B8DA14u /* daEnBossMorton_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBM_SID_DEMOESCAPE_READY 0x80B8D9D4u /* daEnBossMorton_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBM_SID_DEMOFALL    0x80B8D914u /* daEnBossMorton_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBM_SID_DEMOFALLED  0x80B8D954u /* daEnBossMorton_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EBM_SID_QUAKE       0x80B8D794u /* daEnBossMorton_c StateID_Quake (sFStateID_c, its static init) */
#define EBM_SID_QUAKEFALL   0x80B8D754u /* daEnBossMorton_c StateID_QuakeFall (sFStateID_c, its static init) */
#define EBM_SID_SHELLATK_ED 0x80B8D7D4u /* daEnBossMorton_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBM_VTABLE          0x80B852F8u /* daEnBossMorton_c's vtable */
#define EBR_BSS_DA48        0x80B8DA48u /* (daEnBossRoy_c's bss, by use) */
#define EBR_DATA_6218       0x80B86218u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_62E0       0x80B862E0u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_62EC       0x80B862ECu /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_62F8       0x80B862F8u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_6304       0x80B86304u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_6314       0x80B86314u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_631C       0x80B8631Cu /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_632C       0x80B8632Cu /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_633C       0x80B8633Cu /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_634C       0x80B8634Cu /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_6354       0x80B86354u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_69B8       0x80B869B8u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_6FE4       0x80B86FE4u /* (daEnBossRoy_c's data, by use) */
#define EBR_DATA_AB64       0x80B7AB64u /* (daEnBossRoy_c's data, by use) */
#define EBR_PROFILE         0x80B85E68u /* the profile EN_BOSS_ROY (its build first) and the unit's data after it */
#define EBR_RO_55C8         0x80B755C8u /* (daEnBossRoy_c's rodata, by use) */
#define EBR_RO_56F0         0x80B756F0u /* (daEnBossRoy_c's rodata, by use) */
#define EBR_SID_AIRSPIN     0x80B8DA54u /* daEnBossRoy_c StateID_AirSpin (sFStateID_c, its static init) */
#define EBR_SID_AIRWAIT     0x80B8DA94u /* daEnBossRoy_c StateID_AirWait (sFStateID_c, its static init) */
#define EBR_SID_BIGJUMP     0x80B8DB94u /* daEnBossRoy_c StateID_BigJump (sFStateID_c, its static init) */
#define EBR_SID_DEMOAWAKE_WAIT 0x80B8DC14u /* daEnBossRoy_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBR_SID_DEMOESCAPE_JUMP 0x80B8DDD4u /* daEnBossRoy_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBR_SID_DEMOESCAPE_READY 0x80B8DD94u /* daEnBossRoy_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBR_SID_DEMOFALL    0x80B8DCD4u /* daEnBossRoy_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBR_SID_DEMOFALLED  0x80B8DD14u /* daEnBossRoy_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EBR_SID_DEMOIKAKU_WAIT 0x80B8DC94u /* daEnBossRoy_c StateID_DemoIkaku_Wait (sFStateID_c, its static init) */
#define EBR_SID_QUAKE       0x80B8DB14u /* daEnBossRoy_c StateID_Quake (sFStateID_c, its static init) */
#define EBR_SID_QUAKEFALL   0x80B8DAD4u /* daEnBossRoy_c StateID_QuakeFall (sFStateID_c, its static init) */
#define EBR_SID_SHELLATK_ED 0x80B8DE54u /* daEnBossRoy_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBR_VTABLE          0x80B86360u /* daEnBossRoy_c's vtable */
#define EBW_BSS_DE90        0x80B8DE90u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_DEDC        0x80B8DEDCu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_DF1C        0x80B8DF1Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E01C        0x80B8E01Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E09C        0x80B8E09Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E0DC        0x80B8E0DCu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E11C        0x80B8E11Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E19C        0x80B8E19Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E1DC        0x80B8E1DCu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E25C        0x80B8E25Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E29C        0x80B8E29Cu /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E2D8        0x80B8E2D8u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E2E4        0x80B8E2E4u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E2E8        0x80B8E2E8u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E2F8        0x80B8E2F8u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E300        0x80B8E300u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E308        0x80B8E308u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E314        0x80B8E314u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E318        0x80B8E318u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E328        0x80B8E328u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E334        0x80B8E334u /* (daEnBossWendy_c's bss, by use) */
#define EBW_BSS_E340        0x80B8E340u /* (daEnBossWendy_c's bss, by use) */
#define EBW_DATA_7298       0x80B77298u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7408       0x80B87408u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7504       0x80B87504u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7510       0x80B87510u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7518       0x80B87518u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7520       0x80B87520u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_752C       0x80B8752Cu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7530       0x80B87530u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_753C       0x80B8753Cu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_7550       0x80B87550u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_758C       0x80B8758Cu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_820C       0x80B8820Cu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8278       0x80B88278u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8288       0x80B88288u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_82AC       0x80B882ACu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8AA8       0x80B88AA8u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8AD0       0x80B88AD0u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8AF4       0x80B88AF4u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8D80       0x80B88D80u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8D90       0x80B88D90u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8DD4       0x80B88DD4u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8DF0       0x80B88DF0u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8E18       0x80B88E18u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8EA0       0x80B88EA0u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8F28       0x80B88F28u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_8FB0       0x80B88FB0u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_9038       0x80B89038u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_90C0       0x80B890C0u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_9158       0x80B89158u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_917C       0x80B8917Cu /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_9180       0x80B89180u /* (daEnBossWendy_c's data, by use) */
#define EBW_DATA_B2E8       0x80B7B2E8u /* (daEnBossWendy_c's data, by use) */
#define EBW_PROFILE         0x80B87060u /* the profile EN_BOSS_WENDY (its build first) and the unit's data after it */
#define EBW_RO_5810         0x80B75810u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5930         0x80B75930u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5A68         0x80B75A68u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5A98         0x80B75A98u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5AD8         0x80B75AD8u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5AF0         0x80B75AF0u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5B58         0x80B75B58u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5C00         0x80B75C00u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5C18         0x80B75C18u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5C20         0x80B75C20u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5C38         0x80B75C38u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5C60         0x80B75C60u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_RO_5CB0         0x80B75CB0u /* (daEnBossWendy_c's rodata, by use) */
#define EBW_VTABLE          0x80B87594u /* daEnBossWendy_c's vtable */
#define FN_EBW_6D1A0        0x80B6D1A0u /* ebw_6d1a0 (a function pointer) */
#define FN_EBW_6D1C0        0x80B6D1C0u /* ebw_6d1c0 (a function pointer) */
#define FN_EBW_6E620        0x80B6E620u /* ebw_6e620 (a function pointer) */
#define FN_EBW_726F0        0x80B726F0u /* ebw_726f0 (a function pointer) */
#define FN_EBW_73A60        0x80B73A60u /* ebw_73a60 (a function pointer) */
#define F_0                 0x80B75184u /* 0f */
#define F_0_0625            0x80B751B4u /* 0.0625f */
#define F_0_1               0x80B751E4u /* 0.1f */
#define F_0_1_56E4          0x80B756E4u /* 0.1f */
#define F_0_3               0x80B754B0u /* 0.3f */
#define F_0_3_5940          0x80B75940u /* 0.3f */
#define F_0_5460            0x80B75460u /* 0f */
#define F_0_5694            0x80B75694u /* 0f */
#define F_0_58D8            0x80B758D8u /* 0f */
#define F_0_5BF8            0x80B75BF8u /* 0f */
#define F_0_5C00            0x80B75C00u /* 0f */
#define F_0_5C18            0x80B75C18u /* 0f */
#define F_0_5C8C            0x80B75C8Cu /* 0f */
#define F_1                 0x80B75180u /* 1f */
#define F_10                0x80B75254u /* 10f */
#define F_106               0x80B754C4u /* 106f */
#define F_110               0x80B7590Cu /* 110f */
#define F_120               0x80B751C4u /* 120f */
#define F_130               0x80B75C38u /* 130f */
#define F_15                0x80B75900u /* 15f */
#define F_16                0x80B75188u /* 16f */
#define F_1_2               0x80B87408u /* 1.2f */
#define F_1_53F0            0x80B753F0u /* 1f */
#define F_1_545C            0x80B7545Cu /* 1f */
#define F_1_5690            0x80B75690u /* 1f */
#define F_1_58D4            0x80B758D4u /* 1f */
#define F_1_5C1C            0x80B75C1Cu /* 1f */
#define F_1_5C9C            0x80B75C9Cu /* 1f */
#define F_1_6218            0x80B86218u /* 1f */
#define F_2                 0x80B751A4u /* 2f */
#define F_24                0x80B754A0u /* 24f */
#define F_24_58DC           0x80B758DCu /* 24f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_5               0x80B751F8u /* 2.5f */
#define F_2_5_56E0          0x80B756E0u /* 2.5f */
#define F_2_5_5954          0x80B75954u /* 2.5f */
#define F_3                 0x80B751C8u /* 3f */
#define F_30                0x80B75498u /* 30f */
#define F_32                0x80B7524Cu /* 32f */
#define F_3_7               0x80B754B8u /* 3.7f */
#define F_45                0x80B7549Cu /* 45f */
#define F_48                0x80B754C0u /* 48f */
#define F_48_56FC           0x80B756FCu /* 48f */
#define F_48_58E0           0x80B758E0u /* 48f */
#define F_5                 0x80B75948u /* 5f */
#define F_52                0x80B75904u /* 52f */
#define F_54                0x80B75494u /* 54f */
#define F_55                0x80B75944u /* 55f */
#define F_5500              0x80B75490u /* 5500f */
#define F_5500_5908         0x80B75908u /* 5500f */
#define F_5_8AF4            0x80B88AF4u /* 5f */
#define F_8                 0x80B7518Cu /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_80_5B50           0x80B75B50u /* 80f */
#define F_8_5468            0x80B75468u /* 8f */
#define F_8_5708            0x80B75708u /* 8f */
#define F_8_5968            0x80B75968u /* 8f */
#define F_9999              0x80B75C90u /* 9999f */
#define F_M140              0x80B75C20u /* -140f */
#define F_M300              0x80B75CB0u /* -300f */
#define F_M4                0x80B754ACu /* -4f */
#define F_M4_56D8           0x80B756D8u /* -4f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PY_PLAYER_ENTRY     0x80354E50u /* daPyMng_c::mPlayerEntry[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_REST             0x80354E90u /* daPyMng_c::mRest[4] */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define WCAMERA_P           0x8042A284u /* dWCamera_c::m_instance */

/* 0x80B59F00: the profile's build (EN_BOSS_LUDWIG): new daEnBossLudwig_c, its constructor inlined (the vtable 0x80B84028) */
static void ebl_build(GM_CTX) {
    I2_FN(0x80B59F00u);
    R(3) = 4376;
    BL(0x80B59F18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B59F28u, fn_800A88A0);
        R(3) = EBL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        gm_set_u32(R(31) + 3724, R(31));
        R(6) = EBL_DATA_46D8;
        R(3) = R(31) + 3780;
        R(4) = D_80B26BB0;
        gm_set_u32(R(31) + 3772, R(6));
        R(5) = D_80B1CF10;
        R(6) = 296;
        R(7) = 2;
        gm_set_u32(R(31) + 3776, R(31));
        BL(0x80B59F68u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80B59F80: not read further (by use): no calls */
static void ebl_59f80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59F90: not read further (by use): no calls */
static void ebl_59f90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FA0: not read further (by use): no calls */
static void ebl_59fa0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FB0: not read further (by use): no calls */
static void ebl_59fb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FC0: not read further (by use): no calls */
static void ebl_59fc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FD0: not read further (by use): no calls */
static void ebl_59fd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FE0: not read further (by use): no calls */
static void ebl_59fe0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B59FF0: not read further (by use): no calls */
static void ebl_59ff0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A000: not read further (by use): no calls */
static void ebl_5a000(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A010: not read further (by use): no calls */
static void ebl_5a010(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A020: not read further (by use): no calls */
static void ebl_5a020(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A030: not read further (by use): no calls */
static void ebl_5a030(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A040: not read further (by use): no calls */
static void ebl_5a040(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A050: not read further (by use): no calls */
static void ebl_5a050(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A060: not read further (by use): no calls */
static void ebl_5a060(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A070: not read further (by use): no calls */
static void ebl_5a070(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A080: not read further (by use): no calls */
static void ebl_5a080(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5A090: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 172, + 176, + 180, + 258, + 840 */
static void ebl_5a090(GM_CTX) {
    I2_FN(0x80B5A090u);
    NV_R(31, EBL_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(30) + 3772;
    NV_R(29, EBL_RO_50A8);
    BL(0x80B5A0C8u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(5, R(29) + 216);
    R(3) = R(30);
    LFS(4, R(29) + 220);
    R(4) = R(30) + AC_POS_X;
    LFS(3, R(29) + 224);
    LFS(2, R(29) + 228);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(30) + AC_SCALE_X, 5);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 5);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    STFS(R(30) + 208, 4);
    STFS(R(30) + 212, 3);
    STFS(R(30) + 216, 4);
    BL(0x80B5A124u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5A13Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x80B5A15Cu, fn_800B30C0);
    LFS(4, R(29) + 232);
    R(9) = R(31) + 32;
    LFS(3, R(29) + 236);
    R(8) = R(31) + 72;
    LFS(2, R(30) + AC_POS_X);
    R(7) = R(31) + 188;
    LFS(1, R(30) + AC_POS_Y);
    R(6) = R(31) + 288;
    LFS(0, R(30) + AC_POS_Z);
    R(0) = R(31) + 440;
    STFS(R(30) + 2112, 4);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(29) + 100;
    STFS(R(30) + 2116, 3);
    gm_set_u32(R(30) + 1872, R(9));
    gm_set_u32(R(30) + 1876, R(8));
    gm_set_u32(R(30) + 1880, R(7));
    gm_set_u32(R(30) + 1884, R(6));
    gm_set_u32(R(30) + 1888, R(0));
    STFS(R(30) + 3736, 2);
    STFS(R(30) + 3740, 1);
    STFS(R(30) + 3744, 0);
    BL(0x80B5A1BCu, hle_ActivePhysics_InitWithStruct);
    R(4) = R(31) + 920;
    R(3) = R(30) + 328;
    LFS(1, R(4) + 96);
    LFS(0, R(4) + 92);
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 1);
    LFS(1, R(4) + 104);
    LFS(0, R(4) + 100);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 1);
    BL(0x80B5A1E8u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(29) + 16;
    R(6) = R(29) + 0;
    R(7) = R(29) + 40;
    BL(0x80B5A200u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 0;
    R(3) = R(29) + 140;
    R(4) = R(31) + 800;
    gm_set_u32(R(30) + 2800, R(3));
    R(3) = 1;
    gm_set_u32(R(30) + 3692, R(4));
    gm_set_u32(R(30) + 2772, R(0));
    gm_set_u32(R(30) + 2768, R(0));
}

/* 0x80B5A240: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void ebl_createModel_a240(GM_CTX) {
    I2_FN(0x80B5A240u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBL_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 1044;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 1064;
    R(3) = R(6) + 4;
    BL(0x80B5A27Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1064;
    BL(0x80B5A28Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B5A2B0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B5A2B8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1072;
    BL(0x80B5A2C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B5A2E4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1080;
    BL(0x80B5A2F0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B5A318u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B5A338u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1096;
    BL(0x80B5A344u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B5A368u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5A380u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B5A390u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1104;
    BL(0x80B5A39Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B5A3C0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B5A3C8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1120;
    BL(0x80B5A3D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B5A3F4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B5A410: daEnBossLudwig_c::execute (vtable 0x80B84028 + 0x20) */
static void ebl_execute(GM_CTX) {
    I2_FN(0x80B5A410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B5A438u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B5A444u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B5A460: daEnBossLudwig_c::deleteReady (vtable 0x80B84028 + 0x38) */
static void ebl_deleteReady(GM_CTX) {
    return;
}

/* 0x80B5A470: daEnBossLudwig_c::doDelete (vtable 0x80B84028 + 0x14) */
static void ebl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B5A480: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebl_calcModel_a480(GM_CTX) {
    I2_FN(0x80B5A480u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBL_RO_50A8);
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
    BL(0x80B5A4E0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B5A4F4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B5A508u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 88;
    LFS(2, R(31) + 224);
    FU(3) = FU(1);
    BL(0x80B5A51Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B5A52Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B5A540u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 40;
    LFS(2, R(31) + 240);
    FU(3) = FU(1);
    BL(0x80B5A554u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B5A564u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B5A578u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B5A584u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B5A590u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B5A59Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B5A5C0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebl_calcModel_a5c0(GM_CTX) {
    I2_FN(0x80B5A5C0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBL_RO_50A8);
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
    BL(0x80B5A620u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B5A634u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B5A648u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 88;
    LFS(2, R(31) + 244);
    FU(3) = FU(1);
    BL(0x80B5A65Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B5A66Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B5A680u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 40;
    LFS(2, R(31) + 248);
    FU(3) = FU(1);
    BL(0x80B5A694u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B5A6A4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B5A6B8u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B5A6C4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B5A6D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B5A6DCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B5A700: not read further (by use): no calls */
static void ebl_5a700(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B5A710: not read further (by use): no calls */
static void ebl_5a710(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B5A720: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebl_5a720(GM_CTX) {
    I2_FN(0x80B5A720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B5A744u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B5A754u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B5A760u, hle_fn_8016F130);
}

/* 0x80B5A780: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void ebl_5a780(GM_CTX) {
    I2_FN(0x80B5A780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B5A79Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B5A7ACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B5A7B8u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EBL_DATA_3EB0;
    LFS(1, sp + 8);
    LFS(2, R(3) + 96);
    LFS(0, R(3) + 92);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 104);
    LFS(0, R(3) + 100);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B5A820: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5a820(GM_CTX) {
    return;
}

/* 0x80B5A830: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180 */
static void ebl_5a830(GM_CTX) {
    I2_FN(0x80B5A830u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(5) = 0;
    R(6) = sp + 8;
    R(7) = 0;
    R(8) = 0;
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = 283;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B5A870u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B5A8A0: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebl_5a8a0(GM_CTX) {
    I2_FN(0x80B5A8A0u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B5A8C4u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1120, R(0));
    }
}

/* 0x80B5A8F0: not read further (by use): no calls */
static void ebl_5a8f0(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 32);
}

/* 0x80B5A900: not read further (by use): no calls */
static void ebl_5a900(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 64);
}

/* 0x80B5A910: not read further (by use): no calls */
static void ebl_5a910(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 68));
}

/* 0x80B5A920: not read further (by use): no calls */
static void ebl_5a920(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 70));
}

/* 0x80B5A930: not read further (by use): no calls */
static void ebl_5a930(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 72));
}

/* 0x80B5A940: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebl_5a940(GM_CTX) {
    R(8) = EBL_DATA_3EB0;
    R(4) = R(3);
    LFS(1, R(8) + 96);
    R(7) = EBL_RO_50A8;
    LFS(0, R(8) + 92);
    R(5) = R(7) + 16;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 0;
    R(7) = R(7) + 40;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 104);
    LFS(0, R(8) + 100);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B5A990: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebl_5a990(GM_CTX) {
    R(8) = EBL_DATA_3EB0;
    R(4) = R(3);
    LFS(1, R(8) + 112);
    R(7) = EBL_RO_50A8;
    LFS(0, R(8) + 108);
    R(5) = R(7) + 64;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 52;
    R(7) = R(7) + 88;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 120);
    LFS(0, R(8) + 116);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B5A9E0: not read further (by use): no calls; fields + 1528 */
static void ebl_5a9e0(GM_CTX) {
    I2_FN(0x80B5A9E0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AA10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5AA2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBL_DATA_3EB0;
        R(3) = (int16_t)ld16(base, (R(3) + 28));
    } else {
        R(3) = EBL_DATA_3EB0;
        R(3) = (int16_t)ld16(base, (R(3) + 30));
    }
}

/* 0x80B5AA80: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebl_5aa80(GM_CTX) {
    I2_FN(0x80B5AA80u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AAA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1406;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5AACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1405;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5AAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5AB00: not read further (by use): calls fn_80168230; fields + 3780, + 4076 */
static void ebl_5ab00(GM_CTX) {
    I2_FN(0x80B5AB00u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B5AB24u, hle_fn_80168230);
    R(12) = gm_u32(R(31) + 4076);
    R(3) = R(31) + 4076;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EBL_DATA_3F88;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 3780);
    R(3) = R(31) + 3780;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EBL_DATA_3F98;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AB7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5AB90: not read further (by use): no calls */
static void ebl_5ab90(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 26));
}

/* 0x80B5ABA0: not read further (by use): no calls */
static void ebl_5aba0(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 52);
}

/* 0x80B5ABB0: not read further (by use): no calls */
static void ebl_5abb0(GM_CTX) {
    R(4) = EBL_DATA_3EB0;
    LFS(0, R(4) + 56);
    STFS(R(3) + 2764, 0);
}

/* 0x80B5ABD0: not read further (by use): calls fn_80064790, fn_800B30C0; fields + 172, + 176, + 2112, + 2116 */
static void ebl_5abd0(GM_CTX) {
    I2_FN(0x80B5ABD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(4) = sp + 8;
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = sp + 16;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x80B5AC14u, hle_fn_80064790);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B5AC24u, fn_800B30C0);
        LFS(0, R(29) + 2112);
        FS(31, F(0) + F(1));
        BL(0x80B5AC30u, fn_800B30C0);
        LFS(0, R(29) + 2116);
        R(3) = 0x80B70000u;
        LFS(2, F_2);
        FS(0, F(0) + F(1));
        LFS(1, R(29) + AC_POS_X);
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FS(0, F(31) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                if (CMPS(R(30), 0) != 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B5AC78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    gm_set_u32(R(30) + 0, R(0));
                }
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80B5ACC0: not read further (by use): no calls */
static void ebl_5acc0(GM_CTX) {
    R(3) = 1;
}

/* 0x80B5ACD0: not read further (by use): calls checkGround__5dBc_cFPC7mVec3_cPfUcUcSc; fields + 172, + 176, + 180, + 840, + 911 */
static void ebl_5acd0(GM_CTX) {
    I2_FN(0x80B5ACD0u);
    gptr sp = gm_frame_sp;
    R(6) = 1;
    R(5) = EBL_RO_50A8;
    R(4) = R(5) + 256;
    LFS(2, R(5) + 228);
    R(0) = gm_u8(R(3) + 840);
    R(7) = -1;
    LFS(0, R(5) + 220);
    R(5) = R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(4) + R(0));
    R(4) = sp + 8;
    FS(1, F(3) + F(1));
    STFS(sp + 12, 1);
    LFS(1, R(3) + AC_POS_Y);
    FS(1, F(2) + F(1));
    STFS(sp + 16, 1);
    LFS(1, R(3) + AC_POS_Z);
    R(3) = sp + 12;
    STFS(sp + 20, 1);
    STFS(sp + 8, 0);
    R(5) = gm_u8(R(5) + 911);
    BL(0x80B5AD3Cu, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80B5AD60: not read further (by use): no calls; fields + 236, + 3728 */
static void ebl_5ad60(GM_CTX) {
    R(4) = 0x80B70000u;
    R(5) = EBL_DATA_3EB0;
    LFS(1, F_0_0625);
    LFS(2, R(5) + 8);
    LFS(0, R(3) + 3728);
    FS(1, F(2) * F(1));
    LFS(3, R(5) + 4);
    FS(0, F(0) + F(1));
    STFS(R(3) + 3728, 0);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 3728, 2);
    }
    LFS(1, R(3) + 236);
    LFS(0, R(3) + 3728);
    FS(0, F(1) + F(0));
    STFS(R(3) + 236, 0);
    cr_fcmp(ctx, 0, F(0), F(3));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 236, 3);
}

/* 0x80B5ADC0: not read further (by use): no calls */
static void ebl_5adc0(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 12);
}

/* 0x80B5ADD0: not read further (by use): no calls */
static void ebl_5add0(GM_CTX) {
    R(4) = EBL_DATA_3EB0;
    LFS(0, R(4) + 36);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 40);
    STFS(R(3) + FB_PARAM, 0);
    LFS(0, R(4) + 44);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B5AE00: not read further (by use): no calls */
static void ebl_5ae00(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 48));
}

/* 0x80B5AE10: not read further (by use): no calls */
static void ebl_5ae10(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    R(3) = (int16_t)ld16(base, (R(3) + 60));
}

/* 0x80B5AE20: not read further (by use): no calls; fields + 96, + 916 */
static void ebl_5ae20(GM_CTX) {
    I2_FN(0x80B5AE20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B5AE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803585C4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_QUICKATTACKST;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5AE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_AIRBEGIN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5AEACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5AEC0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebl_setAnim_aec0(GM_CTX) {
    I2_FN(0x80B5AEC0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FA4;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5AEE4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B5AF00u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5AF18u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5AF30: not read further (by use): no calls */
static void ebl_5af30(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 76);
}

/* 0x80B5AF40: not read further (by use): no calls */
static void ebl_5af40(GM_CTX) {
    R(3) = EBL_DATA_3EB0;
    LFS(1, R(3) + 80);
}

/* 0x80B5AF50: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 (by use) */
static void ebl_setAnim_af50(GM_CTX) {
    I2_FN(0x80B5AF50u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FB0;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5AF78u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5AF90u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B5AFA4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B5AFB4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 20868);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80B5AFD0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
}

/* 0x80B5AFF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5aff0(GM_CTX) {
    return;
}

/* 0x80B5B000: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_5b000(GM_CTX) {
    I2_FN(0x80B5B000u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5B02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B5B034u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5B03Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B5B044u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B5B07Cu, fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B5B088u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 628, R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = EBL_SID_AIRJUMP;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5B0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B5B0E0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, rndInt__8dGameComFUl; fields + 96, + 840, + 1348 (by use) */
static void ebl_setAnim_b0e0(GM_CTX) {
    I2_FN(0x80B5B0E0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FB8;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5B110u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5B128u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5B138u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5B144u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 272;
    LFS(2, R(31) + 244);
    R(3) = 3;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 220);
    LFS(3, R(4) + R(0));
    LFS(0, R(31) + 280);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    BL(0x80B5B178u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 3;
    gm_set_u32(R(30) + 2120, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1372);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B1A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1223;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B1C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5B1E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5b1e0(GM_CTX) {
    return;
}

/* 0x80B5B1F0: not read further (by use): calls ebl_5acd0, HandleYSpeed, doSpriteMovement; fields + 96, + 176, + 236, + 840, + 1540, + 3740 */
static void ebl_5b1f0(GM_CTX) {
    I2_FN(0x80B5B1F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5B218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5B220u, hle_fn_4_3E280);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 840);
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
        STFS(R(31) + AC_SPEED_MAX_X, 0);
    }
    R(3) = R(31);
    BL(0x80B5B24Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5B254u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(31) + AC_POS_Y);
        R(3) = 0x80B70000u;
        LFS(1, R(31) + 3740);
        LFS(0, F_120);
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBL_SID_AIRRISE_1ST;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5B2BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B5B2D0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 840, + 1348, + 2120 (by use) */
static void ebl_setAnim_b2d0(GM_CTX) {
    I2_FN(0x80B5B2D0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FC4;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5B300u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5B318u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5B328u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5B334u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 292);
    LFS(0, R(31) + 220);
    R(7) = 0x80B80000u;
    R(0) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    STFS(R(30) + AC_ACCEL_F, 1);
    R(4) = R(7) + 16048;
    R(3) = gm_u8(R(3) + R(0));
    R(0) = 0x43300000u;
    STFS(R(30) + 3728, 0);
    R(5) = 0;
    R(3) = (int8_t)R(3);
    LFS(3, R(31) + 264);
    LFS(0, R(4) + 12);
    R(6) = R(3) ^ 0x80000000u;
    STFS(R(30) + AC_ACCEL_Y, 0);
    R(3) = R(30) + 1348;
    { uint32_t ea_ = (R(31) + 304); FU(2) = ld64(base, ea_); }
    R(4) = 1226;
    LFS(1, R(7) + 16048);
    LFS(0, R(31) + 296);
    gm_set_u32(sp + 20, R(6));
    FS(3, F(3) * F(1));
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    FS(0, F(1) - F(2));
    FS(0, F(0) * F(3));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B3BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 2120);
    R(0) = R(3) - 1;
    gm_set_u32(R(30) + 2120, R(0));
}

/* 0x80B5B3E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5b3e0(GM_CTX) {
    return;
}

/* 0x80B5B3F0: not read further (by use): calls ebl_5acc0, ebl_5acd0, HandleXSpeed, ebl_5ad60, doSpriteMovement, ebl_5ab00 ..; fields + 96, + 176, + 1540, + 3740 */
static void ebl_5b3f0(GM_CTX) {
    I2_FN(0x80B5B3F0u);
    NV_R(31, R(3));
    BL(0x80B5B408u, hle_fn_4_3E270);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B41Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5B424u, hle_fn_4_3E280);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31);
    BL(0x80B5B440u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5B448u, hle_fn_4_3E310);
    R(3) = R(31);
    BL(0x80B5B450u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B5B458u, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B46Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B5B478u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    LFS(2, R(31) + 3740);
    R(3) = EBL_DATA_3EB0;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(3) + 16);
    FS(1, F(2) + F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        R(0) = (int16_t)ld16(base, (R(3) + 24));
        gm_set_u32(R(31) + 3704, R(0));
        R(3) = R(31);
        R(4) = EBL_SID_AIRFALL;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5B4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5B4F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 840, + 1348, + 2120 (by use) */
static void ebl_setAnim_b4f0(GM_CTX) {
    I2_FN(0x80B5B4F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FC4;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5B520u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5B538u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5B548u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5B554u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1408;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B570u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = gm_u32(R(30) + 2120);
    R(3) = R(30) + 1348;
    R(4) = 1226;
    R(5) = 0;
    R(0) = R(6) - 1;
    gm_set_u32(R(30) + 2120, R(0));
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80B80000u;
    LFS(3, R(31) + 220);
    R(4) = (int8_t)R(4);
    LFS(2, R(31) + 312);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    { uint32_t ea_ = (R(31) + 304); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    STFS(R(30) + 3728, 3);
    FS(1, F(0) - F(1));
    STFS(R(30) + AC_ACCEL_F, 2);
    LFS(0, R(3) + 16048);
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80B5B600: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5b600(GM_CTX) {
    return;
}

/* 0x80B5B610: not read further (by use): calls ebl_5acc0, ebl_5ab00, ebl_5acd0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, HandleXSpeed, ebl_5ad60 ..; fields + 96, + 176, + 244, + 840, + 1540, + 3704, + 3740 */
static void ebl_5b610(GM_CTX) {
    I2_FN(0x80B5B610u);
    NV_R(31, R(3));
    BL(0x80B5B628u, hle_fn_4_3E270);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B63Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5B644u, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B658u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 3704);
    R(3) = R(31);
    R(0) = R(4) - 1;
    gm_set_u32(R(31) + 3704, R(0));
    BL(0x80B5B66Cu, hle_fn_4_3E280);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B5B68Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), R(3)) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            LFS(0, R(31) + AC_SPEED_MAX_X);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = EBL_DATA_3EB0;
            STFS(R(31) + AC_SPEED_MAX_X, 0);
            R(0) = (int16_t)ld16(base, (R(3) + 24));
            gm_set_u32(R(31) + 3704, R(0));
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(0) = gm_u32(R(31) + 3704);
        if (CMPS(R(0), 0) <= 0) {
            R(3) = R(31);
            R(4) = R(31) + AC_POS_X;
            BL(0x80B5B6D8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = gm_u8(R(31) + 840);
            if (CMPS(R(0), R(3)) != 0) {
                LFS(0, R(31) + AC_SPEED_MAX_X);
                R(0) = R(0) ^ 0x1u;
                gm_set_u8(R(31) + 840, (uint8_t)R(0));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + AC_SPEED_MAX_X, 0);
            }
            R(3) = EBL_DATA_3EB0;
            R(0) = (int16_t)ld16(base, (R(3) + 24));
            gm_set_u32(R(31) + 3704, R(0));
        }
    }
    R(3) = R(31);
    BL(0x80B5B710u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5B718u, hle_fn_4_3E310);
    R(3) = R(31);
    BL(0x80B5B720u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B5B72Cu, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B5B764u, fn_800AA620);
    LFS(2, R(31) + 3740);
    R(3) = EBL_DATA_3EB0;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(3) + 16);
    FS(1, F(2) + F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_AIRFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5B7A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5B7C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 244 (by use) */
static void ebl_setAnim_b7c0(GM_CTX) {
    I2_FN(0x80B5B7C0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FD0;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5B7F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5B808u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5B818u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5B824u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + AC_SPEED_MAX_X);
    LFS(0, R(31) + 264);
    LFS(2, R(31) + 312);
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_ACCEL_F, 2);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80B5B860: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5b860(GM_CTX) {
    return;
}

/* 0x80B5B870: not read further (by use): calls ebl_5acd0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, HandleXSpeed, HandleYSpeed, doSpriteMovement, ebl_5ab00 ..; fields + 96, + 176, + 244, + 840, + 916, + 1540, + 2120, + 3704 */
static void ebl_5b870(GM_CTX) {
    I2_FN(0x80B5B870u);
    NV_R(31, EBL_BSS_D140);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5B8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 3704);
    R(3) = R(30);
    R(0) = R(4) - 1;
    gm_set_u32(R(30) + 3704, R(0));
    BL(0x80B5B8B8u, hle_fn_4_3E280);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80B70000u;
        R(3) = R(30);
        LFS(0, F_0);
        R(4) = R(30) + AC_POS_X;
        STFS(R(30) + AC_SPEED_X, 0);
        BL(0x80B5B8D8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = gm_u8(R(30) + 840);
        if (CMPS(R(0), R(3)) == 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            LFS(0, R(30) + AC_SPEED_MAX_X);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = EBL_DATA_3EB0;
            STFS(R(30) + AC_SPEED_MAX_X, 0);
            R(0) = (int16_t)ld16(base, (R(3) + 24));
            gm_set_u32(R(30) + 3704, R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(0) = gm_u32(R(30) + 3704);
        if (CMPS(R(0), 0) <= 0) {
            R(3) = R(30);
            R(4) = R(30) + AC_POS_X;
            BL(0x80B5B924u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = gm_u8(R(30) + 840);
            if (CMPS(R(0), R(3)) != 0) {
                LFS(0, R(30) + AC_SPEED_MAX_X);
                R(0) = R(0) ^ 0x1u;
                gm_set_u8(R(30) + 840, (uint8_t)R(0));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(30) + AC_SPEED_MAX_X, 0);
            }
            R(3) = EBL_DATA_3EB0;
            R(0) = (int16_t)ld16(base, (R(3) + 24));
            gm_set_u32(R(30) + 3704, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80B5B95Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B5B964u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5B96Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80B5B974u, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B5B994u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5B9BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B5B9CCu, fn_800AA620);
    LFS(2, R(30) + 3740);
    R(3) = EBL_DATA_3EB0;
    LFS(0, R(30) + AC_POS_Y);
    LFS(1, R(3) + 20);
    FS(1, F(2) + F(1));
    if (!wm_fle(GM_PASS, 0, 1)) {
        return;
    }
    R(0) = gm_u32(R(30) + 2120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 1)) {
        skip_3 = 1;
    }
    int skip_4 = 0;
    if (!skip_3) {
        R(3) = R(30);
        R(4) = R(30) + 3732;
        BL(0x80B5BA08u, hle_fn_4_3E180);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 332;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5BA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_4 = 1;
        }
        if (!skip_4) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 396;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5BA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 204;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5BA60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BA74u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5BA90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 840, + 1348 (by use) */
static void ebl_setAnim_ba90(GM_CTX) {
    I2_FN(0x80B5BA90u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FC4;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5BAC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5BAD8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5BAE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5BAF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1408;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BB10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1226;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BB2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80B80000u;
    LFS(3, R(31) + 220);
    R(4) = (int8_t)R(4);
    LFS(2, R(31) + 312);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    { uint32_t ea_ = (R(31) + 304); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    STFS(R(30) + 3728, 3);
    FS(1, F(0) - F(1));
    STFS(R(30) + AC_ACCEL_F, 2);
    LFS(0, R(3) + 16048);
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80B5BBA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5bba0(GM_CTX) {
    return;
}

/* 0x80B5BBB0: not read further (by use): calls ebl_5acc0, getPlayer__9daPyMng_cFi, ebl_5acd0, HandleXSpeed, ebl_5ad60, doSpriteMovement ..; fields + 96, + 172, + 176, + 232, + 244, + 840, + 1540, + 3732 */
static void ebl_5bbb0(GM_CTX) {
    I2_FN(0x80B5BBB0u);
    NV_R(29, R(3));
    BL(0x80B5BBD0u, hle_fn_4_3E270);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 3732);
    BL(0x80B5BBECu, hle_getPlayer__9daPyMng_cFi);
    LFS(1, R(3) + 172);
    NV_R(31, R(3));
    LFS(0, R(29) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = R(29);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    NV_R(30, (int8_t)R(0));
    BL(0x80B5BC1Cu, hle_fn_4_3E280);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(29) + AC_SPEED_X, 0);
    } else {
        R(0) = gm_u8(R(29) + 840);
        if (CMPS(R(0), R(30)) != 0) {
            LFS(2, R(31) + 172);
            R(3) = 0x80B70000u;
            LFS(1, R(29) + AC_POS_X);
            LFS(0, F_16);
            FS(1, F(2) - F(1));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            if (wm_fge(GM_PASS, 1, 0)) {
                LFS(1, R(29) + AC_SPEED_X);
                R(0) = R(0) ^ 0x1u;
                LFS(0, R(29) + AC_SPEED_MAX_X);
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                gm_set_u8(R(29) + 840, (uint8_t)R(0));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(29) + AC_SPEED_X, 1);
                STFS(R(29) + AC_SPEED_MAX_X, 0);
            }
        }
    }
    R(3) = R(29);
    BL(0x80B5BC90u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80B5BC98u, hle_fn_4_3E310);
    R(3) = R(29);
    BL(0x80B5BCA0u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80B5BCA8u, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BCBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80B5BCC8u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BCF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(29);
    R(4) = (int16_t)R(0);
    BL(0x80B5BD00u, fn_800AA620);
    LFS(2, R(29) + 3740);
    R(3) = EBL_DATA_3EB0;
    LFS(0, R(29) + AC_POS_Y);
    LFS(1, R(3) + 16);
    FS(1, F(2) + F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_AIRHIGH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5BD40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5BD60: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 172, + 840, + 1348 (by use) */
static void ebl_setAnim_bd60(GM_CTX) {
    I2_FN(0x80B5BD60u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FC4;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5BD90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5BDA8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5BDB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5BDC4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1408;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1226;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BDFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80B5BE00u, fn_800B30C0);
    LFS(0, R(30) + AC_POS_X);
    if (wm_fge(GM_PASS, 0, 1)) {
        R(0) = 1;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    }
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80B80000u;
    LFS(3, R(31) + 220);
    R(4) = (int8_t)R(4);
    LFS(2, R(31) + 316);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    { uint32_t ea_ = (R(31) + 304); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    STFS(R(30) + 3728, 3);
    FS(1, F(0) - F(1));
    STFS(R(30) + AC_ACCEL_F, 2);
    LFS(0, R(3) + 16048);
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80B5BE90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5be90(GM_CTX) {
    return;
}

/* 0x80B5BEA0: not read further (by use): calls ebl_5acc0, ebl_5acd0, HandleXSpeed, ebl_5ad60, doSpriteMovement, ebl_5ab00 ..; fields + 96, + 176, + 1540, + 3740 */
static void ebl_5bea0(GM_CTX) {
    I2_FN(0x80B5BEA0u);
    NV_R(31, R(3));
    BL(0x80B5BEB8u, hle_fn_4_3E270);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5BED4u, hle_fn_4_3E280);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31);
    BL(0x80B5BEF0u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5BEF8u, hle_fn_4_3E310);
    R(3) = R(31);
    BL(0x80B5BF00u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B5BF08u, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BF1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B5BF28u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5BF50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B5BF60u, fn_800AA620);
    LFS(2, R(31) + 3740);
    R(3) = EBL_DATA_3EB0;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(3) + 16);
    FS(1, F(2) + F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_AIRHIGH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5BFA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5BFC0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebl_setAnim_bfc0(GM_CTX) {
    I2_FN(0x80B5BFC0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FD0;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5BFF0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5C008u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5C018u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5C024u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 220);
    LFS(2, R(31) + 292);
    LFS(0, R(31) + 320);
    STFS(R(30) + AC_ACCEL_F, 2);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B5C060: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c060(GM_CTX) {
    return;
}

/* 0x80B5C070: not read further (by use): calls ebl_5acd0, HandleXSpeed, HandleYSpeed, doSpriteMovement, ebl_5ab00, fn_800AA620; fields + 96, + 236, + 276, + 1540 */
static void ebl_5c070(GM_CTX) {
    I2_FN(0x80B5C070u);
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + AC_ACCEL_Y);
    LFS(1, R(31) + 324);
    LFS(0, R(31) + 328);
    FS(1, F(2) - F(1));
    STFS(R(30) + AC_ACCEL_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_ACCEL_Y, 0);
    }
    R(3) = R(30);
    BL(0x80B5C0D4u, hle_fn_4_3E280);
    if (CMPS(R(3), 0) == 0) {
        LFS(0, R(31) + 220);
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
    }
    LFS(31, R(30) + AC_SPEED_Y);
    R(3) = R(30);
    BL(0x80B5C0F4u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B5C0FCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5C104u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80B5C10Cu, hle_fn_4_3E0B0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B5C144u, fn_800AA620);
    LFS(1, R(31) + 220);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(30) + AC_SPEED_Y);
        if (wm_fle(GM_PASS, 0, 1)) {
            STFS(R(30) + AC_SPEED_X, 1);
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = EBL_SID_AIRSTOMP;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5C180u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B5C1A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebl_setAnim_c1a0(GM_CTX) {
    I2_FN(0x80B5C1A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FD0;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5C1D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5C1E8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 288);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5C1F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1604;
    BL(0x80B5C204u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 220);
    LFS(0, R(31) + 328);
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80B5C230: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c230(GM_CTX) {
    return;
}

/* 0x80B5C240: not read further (by use): calls HandleYSpeed, doSpriteMovement, SmoothRotation__FPsss, checkFootEnm__5dBc_cFv; fields + 96, + 1540 */
static void ebl_5c240(GM_CTX) {
    I2_FN(0x80B5C240u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5C270u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5C278u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C28Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + AC_ANGLE_Y;
    R(4) = 0;
    R(5) = 1536;
    BL(0x80B5C29Cu, hle_SmoothRotation__FPsss);
    R(3) = R(31) + 492;
    BL(0x80B5C2A4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBL_SID_LANDON;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5C2D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5C2F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96 (by use) */
static void ebl_setAnim_c2f0(GM_CTX) {
    I2_FN(0x80B5C2F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FE0;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5C320u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5C338u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5C348u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5C354u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 220);
    R(3) = R(30);
    LFS(0, R(31) + 280);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1328);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1376);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C398u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5C3B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c3b0(GM_CTX) {
    return;
}

/* 0x80B5C3C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_5c3c0(GM_CTX) {
    I2_FN(0x80B5C3C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C3E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5C3F0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5C3F8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5C400u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B5C41Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358284;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5C440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5C460: not read further (by use): calls fn_800AC470 */
static void ebl_5c460(GM_CTX) {
    I2_FN(0x80B5C460u);
    NV_R(31, R(3));
    BL(0x80B5C478u, fn_800AC470);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5C4A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c4a0(GM_CTX) {
    return;
}

/* 0x80B5C4B0: not read further (by use): calls fn_80166280, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA2A0, fn_800AA400 ..; fields + 96, + 864, + 1528, + 1540, + 1896, + 1904, + 1944, + 2764 */
static void ebl_5c4b0(GM_CTX) {
    I2_FN(0x80B5C4B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C4DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1660;
    R(4) = 1;
    BL(0x80B5C4E8u, hle_fn_80166280);
    R(3) = R(30);
    BL(0x80B5C4F0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5C4F8u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B5C500u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x80B5C51Cu, fn_800AA2A0);
    gm_set_u32(R(30) + 1892, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80B5C540u, fn_800AA400);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 1904);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0;
            } else {
                BL(0x80B5C650u, hle_search__7fBase_cFUi);
                R(4) = R(3);
            }
            R(3) = R(30);
            BL(0x80B5C65Cu, fn_800AA6A0);
            R(3) = gm_u32(R(30) + 1896);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1896, R(0));
            if (!CR_BIT(ctx, 1)) {
                if (CMPS(R(31), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EBL_SID_ATTACK;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B5C690u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80B5C574u, fn_800AB650);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1904, R(3));
    R(3) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C5A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1944);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1192);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5C5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    { ctx->lr = 0x80B5C5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80B70000u;
    LFS(0, R(30) + 2764);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 20952); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) / F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    gm_set_u32(R(30) + 1896, R(0));
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B5C6B0: not read further (by use): no calls; fields + 96 */
static void ebl_5c6b0(GM_CTX) {
    I2_FN(0x80B5C6B0u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C6CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B5C6F0: not read further (by use): calls fn_800AC7A0 */
static void ebl_5c6f0(GM_CTX) {
    I2_FN(0x80B5C6F0u);
    NV_R(31, R(3));
    BL(0x80B5C708u, fn_800AC7A0);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5C730: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c730(GM_CTX) {
    return;
}

/* 0x80B5C740: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, search__7fBase_cFUi, fn_800AA6A0 ..; fields + 96, + 864, + 1540, + 1904, + 1944 */
static void ebl_5c740(GM_CTX) {
    I2_FN(0x80B5C740u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5C770u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5C778u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5C780u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1604;
            BL(0x80B5C838u, hle_isAnimationDone__Q23m3d6fanm_cFv);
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
                    { ctx->lr = 0x80B5C86Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80358384;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B5C88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = gm_u32(R(31) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(4) = 0;
    } else {
        BL(0x80B5C7C4u, hle_search__7fBase_cFUi);
        R(4) = R(3);
    }
    R(3) = R(31);
    BL(0x80B5C7D0u, fn_800AA6A0);
    R(3) = R(31);
    BL(0x80B5C7D8u, fn_800AB700);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1256);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C7F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1420);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1660;
    LFS(1, F_0);
    R(4) = 1;
    BL(0x80B5C81Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = 0;
    R(0) = 2;
    gm_set_u32(R(31) + 1904, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5C8A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1880, + 2764 (by use) */
static void ebl_setAnim_c8a0(GM_CTX) {
    I2_FN(0x80B5C8A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1880);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B5C8CCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B5C8E4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_3);
        R(4) = R(31) + 1604;
        BL(0x80B5C8F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B5C904u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B5C920: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5c920(GM_CTX) {
    return;
}

/* 0x80B5C930: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_5c930(GM_CTX) {
    I2_FN(0x80B5C930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5C958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5C960u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5C968u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5C970u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B5C98Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_QUICKATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5C9B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5C9D0: not read further (by use): calls fn_800AC7A0; fields + 96 */
static void ebl_5c9d0(GM_CTX) {
    I2_FN(0x80B5C9D0u);
    NV_R(31, R(3));
    BL(0x80B5C9E8u, fn_800AC7A0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5C9FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 1904, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5CA20: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5ca20(GM_CTX) {
    return;
}

/* 0x80B5CA30: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, search__7fBase_cFUi, fn_800AA6A0 ..; fields + 96, + 864, + 1540, + 1904 */
static void ebl_5ca30(GM_CTX) {
    I2_FN(0x80B5CA30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5CA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5CA60u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5CA68u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5CA70u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1604;
            BL(0x80B5CB3Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80358384;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B5CB60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = gm_u32(R(31) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(4) = 0;
    } else {
        BL(0x80B5CAB4u, hle_search__7fBase_cFUi);
        R(4) = R(3);
    }
    R(3) = R(31);
    BL(0x80B5CAC0u, fn_800AA6A0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1300);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CAD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B5CADCu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1256);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CAF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1420);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CB0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1660;
    LFS(1, F_0);
    R(4) = 1;
    BL(0x80B5CB20u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = 0;
    R(0) = 2;
    gm_set_u32(R(31) + 1904, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5CB80: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 840 (by use) */
static void ebl_setAnim_cb80(GM_CTX) {
    I2_FN(0x80B5CB80u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FE8;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5CBB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5CBC8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5CBD8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5CBE4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(31) + 220);
    R(3) = R(30);
    LFS(2, R(31) + 332);
    R(4) = R(30) + AC_POS_X;
    LFS(1, R(31) + 280);
    LFS(0, R(31) + 320);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    BL(0x80B5CC30u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CC48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(30) + 1940, R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CC80u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B5CCA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5cca0(GM_CTX) {
    return;
}

/* 0x80B5CCB0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540 */
static void ebl_5ccb0(GM_CTX) {
    I2_FN(0x80B5CCB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5CCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5CCE0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5CCE8u, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_2_5);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5CD1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5CD30: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. (by use) */
static void ebl_setAnim_cd30(GM_CTX) {
    I2_FN(0x80B5CD30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    R(0) = 0x43300000u;
    R(5) = EBL_DATA_3EB0;
    { uint32_t ea_ = (R(4) + 20952); FU(1) = ld64(base, ea_); }
    NV_R(30, 0x80B80000u);
    R(4) = R(30) + 16368;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    R(5) = (int16_t)ld16(base, (R(5) + 90));
    gm_set_u32(sp + 16, R(0));
    R(0) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80B5CD90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B5CDA8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B5CDB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(29) + 1604;
    LFS(1, F_1);
    BL(0x80B5CDC8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 16368;
    BL(0x80B5CDD4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B5CDF4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1540;
    LFS(1, F_0);
    R(4) = R(29) + 1708;
    BL(0x80B5CE08u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 20864);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B5CE18u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80B5CE40: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5ce40(GM_CTX) {
    return;
}

/* 0x80B5CE50: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1540, + 1708 */
static void ebl_5ce50(GM_CTX) {
    I2_FN(0x80B5CE50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5CE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B5CE94u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5CE9Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5CEA4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBL_SID_DEMOFALLED;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5CED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5CEF0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348 (by use) */
static void ebl_setAnim_cef0(GM_CTX) {
    I2_FN(0x80B5CEF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 16384;
    NV_R(30, EBL_RO_50A8);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5CF24u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B5CF3Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 220);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B5CF4Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 216);
    R(3) = R(29) + 1604;
    BL(0x80B5CF58u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 16384;
    BL(0x80B5CF64u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B5CF84u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 220);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B5CF94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 216);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B5CFA4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 220);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(1, R(30) + 216);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1411;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5CFE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    LFS(0, R(30) + 340);
    R(0) = 1;
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B5D030: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5d030(GM_CTX) {
    return;
}

/* 0x80B5D040: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1540, + 1708 */
static void ebl_5d040(GM_CTX) {
    I2_FN(0x80B5D040u);
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5D074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B5D090u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5D098u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 344);
    R(3) = R(30) + 1604;
    BL(0x80B5D0B8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 216);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1412;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 348);
        R(3) = R(30) + 1604;
        BL(0x80B5D104u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 216);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5D124u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1413;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5D140u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B5D148u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 220);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B5D178u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B5D188u, fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B5D1E0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 288, + 900 (by use) */
static void ebl_setAnim_d1e0(GM_CTX) {
    I2_FN(0x80B5D1E0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) + 16400;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5D210u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B5D228u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(28) + 1540;
    LFS(1, F_0);
    R(4) = R(28) + 1604;
    BL(0x80B5D23Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(28) + 1604;
    LFS(1, F_1);
    BL(0x80B5D24Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1536;
    R(4) = R(29) + 16400;
    BL(0x80B5D258u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1704, R(3));
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1708;
    R(7) = 1;
    BL(0x80B5D278u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 20868);
    R(3) = R(28) + 1540;
    R(4) = R(28) + 1708;
    BL(0x80B5D288u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 20864);
    R(3) = R(28) + 1708;
    R(4) = 0;
    BL(0x80B5D298u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(0) = 1;
    LFS(0, R(30) + 20868);
    R(3) = gm_u32(R(28) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(28) + AC_SPEED_X, 0);
    R(3) = R(3) | 0x3u;
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u32(R(28) + AC_PROPERTIES, R(4));
    gm_set_u32(R(28) + 900, R(3));
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B5D2F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5d2f0(GM_CTX) {
    return;
}

/* 0x80B5D300: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1540, + 1708 */
static void ebl_5d300(GM_CTX) {
    I2_FN(0x80B5D300u);
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5D334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D348u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B5D350u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5D358u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D36Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    BL(0x80B5D374u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 220);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B5D38Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D3B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 352);
    R(3) = R(30) + 1604;
    BL(0x80B5D3C0u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1414;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 356);
    R(3) = R(30) + 1604;
    BL(0x80B5D3F4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1415;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5D430: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void ebl_setAnim_d430(GM_CTX) {
    I2_FN(0x80B5D430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B5D45Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B5D474u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8);
        R(4) = R(31) + 1604;
        BL(0x80B5D488u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B5D494u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B5D4D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5d4d0(GM_CTX) {
    return;
}

/* 0x80B5D4E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_5d4e0(GM_CTX) {
    I2_FN(0x80B5D4E0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5D50Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B5D514u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B5D51Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B5D524u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D54Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B5D55Cu, fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B5D568u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBL_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5D594u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B5D5B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 2112, + 2116 (by use) */
static void ebl_setAnim_d5b0(GM_CTX) {
    I2_FN(0x80B5D5B0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_3FC4;
    NV_R(31, EBL_RO_50A8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B5D5E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B5D600u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B5D610u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1604;
    BL(0x80B5D61Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    BL(0x80B5D620u, fn_800B30C0);
    LFS(0, R(30) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B5D62Cu, fn_800B30C0);
    LFS(0, R(30) + 2116);
    LFS(2, R(30) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 216);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 220);
    LFS(1, R(31) + 408);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(30) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 412);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        LFS(0, R(31) + 412);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 264);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
                skip_5 = 1;
            }
        }
        if (!skip_5) {
            LFS(0, R(31) + 264);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 416);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 2;
                    skip_5 = 1;
                }
            }
            if (!skip_5) {
                R(0) = 3;
            }
        }
    }
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 392;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 376;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 360;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 220);
    R(3) = R(30) + 1348;
    st16(base, (R(30) + 1280), R(0));
    R(4) = 1416;
    R(5) = 0;
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D734u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B5D790: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5d790(GM_CTX) {
    return;
}

/* 0x80B5D7A0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebl_5d7a0(GM_CTX) {
    I2_FN(0x80B5D7A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B5D7D8u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B5D7E0u, hle_doSpriteMovement);
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5D80Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_32);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B5D860: not read further (by use): calls fn_800AD9D0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0; fields + 96, + 172, + 284, + 840, + 1280, + 3748, + 3752, + 3756 */
static void ebl_5d860(GM_CTX) {
    I2_FN(0x80B5D860u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B5D880u, fn_800AD9D0);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B5D88Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    BL(0x80B5D894u, fn_800B30C0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1704);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 3748, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D8C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(0, F(31) + F(1));
    R(3) = R(31);
    STFS(R(31) + 3764, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1704);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(3) = R(31);
    STFS(R(31) + 3752, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5D8FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    FS(0, F(31) - F(1));
    R(3) = gm_u8(R(3) + R(8));
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = 0x43300000u;
    R(7) = 0x80B70000u;
    R(3) = (int8_t)R(3);
    R(6) = R(3) ^ 0x80000000u;
    STFS(R(31) + 3768, 0);
    R(4) = R(31) + R(0);
    { uint32_t ea_ = (R(7) + 20952); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(6));
    R(3) = 0x80B70000u;
    LFS(2, R(4) + 3764);
    gm_set_u32(sp + 8, R(5));
    LFS(1, R(31) + AC_POS_X);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(2) - F(1));
    FS(3, F(0) - F(3));
    LFS(0, R(3) + 20868);
    FS(1, F(3) * F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = R(8) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(0, F_0_1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, F_0);
    R(3) = R(31) + R(0);
    LFS(1, R(3) + 3748);
    STFS(R(31) + AC_SPEED_MAX_X, 1);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_ACCEL_F, 0);
    LFS(0, R(31) + 3764);
    STFS(R(31) + 3756, 0);
    LFS(3, R(31) + 3748);
    for (;;) {
        LFS(0, R(31) + 3748);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3756);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3756, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3756);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3756, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    LFS(0, R(31) + 3768);
    STFS(R(31) + 3760, 0);
    LFS(3, R(31) + 3752);
    for (;;) {
        LFS(0, R(31) + 3752);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3760);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3760, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3760);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3760, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(0) = 1;
    R(3) = EBL_DATA_3EB0;
    R(3) = ld16(base, (R(3) + 88));
    st16(base, (R(31) + 1280), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5DA90: a tail call to dGeomEnable (no StateID or vtable here refers to it) (by use) */
static void ebl_thunk_5da90(GM_CTX) {
    dGeomEnable_800ADAF0(ctx, base); return;
}

/* 0x80B5DAA0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl ..; fields + 96, + 172, + 232, + 258, + 840, + 864, + 1280, + 2752 */
static void ebl_5daa0(GM_CTX) {
    I2_FN(0x80B5DAA0u);
    NV_R(31, R(3));
    BL(0x80B5DAB8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5DAC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5DAC8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5DAD0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B5DAF0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B5DAFCu, checkHead__5dBc_cFUl_8006EF40);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5DB20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5DB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5DB48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = EBL_RO_5250;
            R(3) = R(31) + AC_ANGLE_Z;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 128;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B5DC08u, hle_SmoothRotation__FPsss);
            R(0) = gm_u8(R(31) + 840);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80B70000u;
                LFS(1, R(31) + AC_SPEED_X);
                LFS(0, F_0);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    return;
                }
                R(3) = R(0) ^ 0x1u;
                R(0) = 1;
                gm_set_u8(R(31) + 840, (uint8_t)R(3));
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            R(3) = 0x80B70000u;
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, F_0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                return;
            }
            R(3) = R(0) ^ 0x1u;
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBL_SID_SHELLATK_ED;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B5DC80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B5DB78u, hle_SmoothRotation__FPsss);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_6 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3756);
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_6 = 1;
        }
        if (!skip_6) {
            LFS(0, R(31) + 3752);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
            skip_6 = 1;
        }
    }
    if (!skip_6) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3760);
        if (wm_fle(GM_PASS, 1, 0)) {
            LFS(0, R(31) + 3748);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
        }
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 3;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B5DCA0: not read further (by use): no calls; fields + 840 */
static void ebl_5dca0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 3748);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80B5DCC0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_5dcc0(GM_CTX) {
    return;
}

/* 0x80B5DCD0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, SmoothRotation__FPsss; fields + 96, + 232, + 258, + 840, + 2752 */
static void ebl_5dcd0(GM_CTX) {
    I2_FN(0x80B5DCD0u);
    NV_R(31, R(3));
    BL(0x80B5DCE8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5DCF0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5DCF8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5DD0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B5DD14u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    R(3) = R(4) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2752), R(0));
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B5DD60u, hle_SmoothRotation__FPsss);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_X);
    R(4) = EBL_DATA_3EB0;
    LFS(0, F_0);
    LFS(2, R(4) + 84);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5DDA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80B5DDDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5DDF0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebl_5ddf0(GM_CTX) {
    I2_FN(0x80B5DDF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B5DE1Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBL_DATA_4020;
    BL(0x80B5DE40u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 20952); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B5DE88u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B5DEA0u, hle_fn_80241AA0);
    }
}

/* 0x80B5DEC0: not read further (by use): no calls */
static void ebl_5dec0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10);
}

/* 0x80B5DED0: not read further (by use): no calls */
static void ebl_5ded0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B5DEE0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebl_sinit(GM_CTX) {
    I2_FN(0x80B5DEE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 896;
    NV_R(28, EBL_BSS_D140);
    R(0) = gm_u8(R(28) + 1408);
    NV_R(27, EBL_RO_50A8);
    LFS(4, R(27) + 216);
    NV_R(29, EBL_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(3, R(27) + 452);
    NV_R(26, R(29) + 72);
    LFS(2, R(27) + 332);
    LFS(1, R(27) + 456);
    NV_R(25, 1231);
    LFS(0, R(27) + 460);
    R(11) = R(29) + 800;
    R(8) = 1097;
    R(12) = 1232;
    R(10) = 1233;
    R(9) = 1234;
    R(7) = 1235;
    R(6) = 1221;
    R(5) = 1225;
    R(4) = 1227;
    R(3) = 1228;
    R(0) = 1229;
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(26) + 20, 4);
    STFS(R(26) + 24, 3);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(26) + 28, 4);
    STFS(R(26) + 32, 2);
    STFS(sp + 48, 4);
    STFS(sp + 52, 1);
    STFS(R(26) + 36, 4);
    STFS(R(26) + 40, 1);
    STFS(sp + 40, 4);
    STFS(sp + 44, 0);
    STFS(R(26) + 44, 4);
    STFS(R(26) + 48, 0);
    gm_set_u32(R(29) + 800, R(25));
    gm_set_u32(R(11) + 8, R(12));
    gm_set_u32(R(11) + 16, R(10));
    gm_set_u32(R(11) + 24, R(9));
    gm_set_u32(R(11) + 32, R(8));
    gm_set_u32(R(11) + 40, R(7));
    gm_set_u32(R(11) + 48, R(6));
    gm_set_u32(R(11) + 56, R(5));
    gm_set_u32(R(11) + 64, R(4));
    gm_set_u32(R(11) + 72, R(3));
    gm_set_u32(R(11) + 80, R(8));
    gm_set_u32(R(11) + 88, R(0));
    gm_set_u32(R(11) + 96, R(8));
    gm_set_u32(R(11) + 104, R(8));
    gm_set_u32(R(11) + 112, R(8));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(27) + 228);
        R(3) = R(29) + 920;
        LFS(4, R(27) + 220);
        R(0) = 1;
        LFS(3, R(27) + 464);
        LFS(2, R(27) + 436);
        LFS(1, R(27) + 428);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 92, 4);
        STFS(R(3) + 96, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 100, 2);
        STFS(R(3) + 104, 1);
        STFS(sp + 16, 4);
        STFS(sp + 20, 0);
        STFS(R(3) + 108, 4);
        STFS(R(3) + 112, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 116, 0);
        STFS(R(3) + 120, 0);
        gm_set_u8(R(28) + 1408, (uint8_t)R(0));
    }
    R(5) = R(29) + 3184;
    R(4) = R(29) + 3196;
    R(3) = R(29) + 3208;
    R(11) = gm_u32(R(29) + 3184);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 3976);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3196);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3208);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 828, R(11));
    gm_set_u32(sp + 832, R(10));
    gm_set_u32(sp + 836, R(9));
    gm_set_u32(sp + 840, R(8));
    gm_set_u32(sp + 844, R(7));
    gm_set_u32(sp + 848, R(6));
    gm_set_u32(sp + 852, R(5));
    gm_set_u32(sp + 856, R(4));
    gm_set_u32(sp + 860, R(0));
    BL(0x80B5E098u, hle_fn_4_3D530);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80B5E0A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 852));
    R(12) = gm_u32(sp + 856);
    R(11) = gm_u32(sp + 860);
    NV_R(30, EBL_DATA_4DE4);
    R(10) = gm_u32(sp + 840);
    NV_R(31, 0x80B60000u);
    R(9) = gm_u32(sp + 844);
    R(4) = R(31) - 3504;
    R(8) = gm_u32(sp + 848);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 828);
    R(6) = gm_u32(sp + 832);
    R(0) = gm_u32(sp + 836);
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
    BL(0x80B5E114u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3220;
    R(4) = R(29) + 3232;
    R(3) = R(29) + 3244;
    R(11) = gm_u32(R(29) + 3220);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4012);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3232);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3244);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 792, R(11));
    gm_set_u32(sp + 796, R(10));
    gm_set_u32(sp + 800, R(9));
    gm_set_u32(sp + 804, R(8));
    gm_set_u32(sp + 808, R(7));
    gm_set_u32(sp + 812, R(6));
    gm_set_u32(sp + 816, R(5));
    gm_set_u32(sp + 820, R(4));
    gm_set_u32(sp + 824, R(0));
    BL(0x80B5E170u, hle_fn_4_3D540);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B5E180u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 816));
    R(12) = gm_u32(sp + 820);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 824);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 804);
    R(9) = gm_u32(sp + 808);
    R(8) = gm_u32(sp + 812);
    R(7) = gm_u32(sp + 792);
    R(6) = gm_u32(sp + 796);
    R(0) = gm_u32(sp + 800);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B5E1E0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3256;
    R(4) = R(29) + 3268;
    R(3) = R(29) + 3280;
    R(11) = gm_u32(R(29) + 3256);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4048);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3268);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3280);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 756, R(11));
    gm_set_u32(sp + 760, R(10));
    gm_set_u32(sp + 764, R(9));
    gm_set_u32(sp + 768, R(8));
    gm_set_u32(sp + 772, R(7));
    gm_set_u32(sp + 776, R(6));
    gm_set_u32(sp + 780, R(5));
    gm_set_u32(sp + 784, R(4));
    gm_set_u32(sp + 788, R(0));
    BL(0x80B5E23Cu, hle_fn_4_3D550);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B5E24Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 780));
    R(12) = gm_u32(sp + 784);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 788);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 768);
    R(9) = gm_u32(sp + 772);
    R(8) = gm_u32(sp + 776);
    R(7) = gm_u32(sp + 756);
    R(6) = gm_u32(sp + 760);
    R(0) = gm_u32(sp + 764);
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
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E2ACu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3292;
    R(4) = R(29) + 3304;
    R(3) = R(29) + 3316;
    R(11) = gm_u32(R(29) + 3292);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3304);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3316);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 720, R(11));
    gm_set_u32(sp + 724, R(10));
    gm_set_u32(sp + 728, R(9));
    gm_set_u32(sp + 732, R(8));
    gm_set_u32(sp + 736, R(7));
    gm_set_u32(sp + 740, R(6));
    gm_set_u32(sp + 744, R(5));
    gm_set_u32(sp + 748, R(4));
    gm_set_u32(sp + 752, R(0));
    BL(0x80B5E308u, hle_fn_4_3D560);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B5E318u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 744));
    R(12) = gm_u32(sp + 748);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 752);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 732);
    R(9) = gm_u32(sp + 736);
    R(8) = gm_u32(sp + 740);
    R(7) = gm_u32(sp + 720);
    R(6) = gm_u32(sp + 724);
    R(0) = gm_u32(sp + 728);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E378u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3328;
    R(4) = R(29) + 3340;
    R(3) = R(29) + 3352;
    R(11) = gm_u32(R(29) + 3328);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4124);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3340);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3352);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 684, R(11));
    gm_set_u32(sp + 688, R(10));
    gm_set_u32(sp + 692, R(9));
    gm_set_u32(sp + 696, R(8));
    gm_set_u32(sp + 700, R(7));
    gm_set_u32(sp + 704, R(6));
    gm_set_u32(sp + 708, R(5));
    gm_set_u32(sp + 712, R(4));
    gm_set_u32(sp + 716, R(0));
    BL(0x80B5E3D4u, hle_fn_4_3D570);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B5E3E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 708));
    R(12) = gm_u32(sp + 712);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 716);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 696);
    R(9) = gm_u32(sp + 700);
    R(8) = gm_u32(sp + 704);
    R(7) = gm_u32(sp + 684);
    R(6) = gm_u32(sp + 688);
    R(0) = gm_u32(sp + 692);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E444u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3364;
    R(4) = R(29) + 3376;
    R(3) = R(29) + 3388;
    R(11) = gm_u32(R(29) + 3364);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3376);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3388);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 648, R(11));
    gm_set_u32(sp + 652, R(10));
    gm_set_u32(sp + 656, R(9));
    gm_set_u32(sp + 660, R(8));
    gm_set_u32(sp + 664, R(7));
    gm_set_u32(sp + 668, R(6));
    gm_set_u32(sp + 672, R(5));
    gm_set_u32(sp + 676, R(4));
    gm_set_u32(sp + 680, R(0));
    BL(0x80B5E4A0u, hle_fn_4_3D580);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B5E4B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 672));
    R(12) = gm_u32(sp + 676);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 680);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 660);
    R(9) = gm_u32(sp + 664);
    R(8) = gm_u32(sp + 668);
    R(7) = gm_u32(sp + 648);
    R(6) = gm_u32(sp + 652);
    R(0) = gm_u32(sp + 656);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E510u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3400;
    R(4) = R(29) + 3412;
    R(3) = R(29) + 3424;
    R(11) = gm_u32(R(29) + 3400);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4192);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3412);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3424);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 612, R(11));
    gm_set_u32(sp + 616, R(10));
    gm_set_u32(sp + 620, R(9));
    gm_set_u32(sp + 624, R(8));
    gm_set_u32(sp + 628, R(7));
    gm_set_u32(sp + 632, R(6));
    gm_set_u32(sp + 636, R(5));
    gm_set_u32(sp + 640, R(4));
    gm_set_u32(sp + 644, R(0));
    BL(0x80B5E56Cu, hle_fn_4_3D590);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B5E57Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(25, gm_u32(sp + 636));
    R(12) = gm_u32(sp + 640);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 644);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 624);
    R(9) = gm_u32(sp + 628);
    R(8) = gm_u32(sp + 632);
    R(7) = gm_u32(sp + 612);
    R(6) = gm_u32(sp + 616);
    R(0) = gm_u32(sp + 620);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B5E5DCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3436;
    R(4) = R(29) + 3448;
    R(3) = R(29) + 3460;
    R(11) = gm_u32(R(29) + 3436);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4228);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3448);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3460);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 576, R(11));
    gm_set_u32(sp + 580, R(10));
    gm_set_u32(sp + 584, R(9));
    gm_set_u32(sp + 588, R(8));
    gm_set_u32(sp + 592, R(7));
    gm_set_u32(sp + 596, R(6));
    gm_set_u32(sp + 600, R(5));
    gm_set_u32(sp + 604, R(4));
    gm_set_u32(sp + 608, R(0));
    BL(0x80B5E638u, hle_fn_4_3D5A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B5E648u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(25, gm_u32(sp + 600));
    R(12) = gm_u32(sp + 604);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 608);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 588);
    R(9) = gm_u32(sp + 592);
    R(8) = gm_u32(sp + 596);
    R(7) = gm_u32(sp + 576);
    R(6) = gm_u32(sp + 580);
    R(0) = gm_u32(sp + 584);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B5E6A8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3472;
    R(4) = R(29) + 3484;
    R(3) = R(29) + 3496;
    R(11) = gm_u32(R(29) + 3472);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4264);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3484);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3496);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 540, R(11));
    gm_set_u32(sp + 544, R(10));
    gm_set_u32(sp + 548, R(9));
    gm_set_u32(sp + 552, R(8));
    gm_set_u32(sp + 556, R(7));
    gm_set_u32(sp + 560, R(6));
    gm_set_u32(sp + 564, R(5));
    gm_set_u32(sp + 568, R(4));
    gm_set_u32(sp + 572, R(0));
    BL(0x80B5E704u, hle_fn_4_3D5B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B5E714u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(25, gm_u32(sp + 564));
    R(12) = gm_u32(sp + 568);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 572);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 552);
    R(9) = gm_u32(sp + 556);
    R(8) = gm_u32(sp + 560);
    R(7) = gm_u32(sp + 540);
    R(6) = gm_u32(sp + 544);
    R(0) = gm_u32(sp + 548);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B5E774u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3508;
    R(4) = R(29) + 3520;
    R(3) = R(29) + 3532;
    R(11) = gm_u32(R(29) + 3508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4300);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3532);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 504, R(11));
    gm_set_u32(sp + 508, R(10));
    gm_set_u32(sp + 512, R(9));
    gm_set_u32(sp + 516, R(8));
    gm_set_u32(sp + 520, R(7));
    gm_set_u32(sp + 524, R(6));
    gm_set_u32(sp + 528, R(5));
    gm_set_u32(sp + 532, R(4));
    gm_set_u32(sp + 536, R(0));
    BL(0x80B5E7D0u, hle_fn_4_428A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80B5E7E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(25, gm_u32(sp + 528));
    R(12) = gm_u32(sp + 532);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 536);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 516);
    R(9) = gm_u32(sp + 520);
    R(8) = gm_u32(sp + 524);
    R(7) = gm_u32(sp + 504);
    R(6) = gm_u32(sp + 508);
    R(0) = gm_u32(sp + 512);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E840u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3544;
    R(4) = R(29) + 3556;
    R(3) = R(29) + 3568;
    R(11) = gm_u32(R(29) + 3544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4336);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3568);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 468, R(11));
    gm_set_u32(sp + 472, R(10));
    gm_set_u32(sp + 476, R(9));
    gm_set_u32(sp + 480, R(8));
    gm_set_u32(sp + 484, R(7));
    gm_set_u32(sp + 488, R(6));
    gm_set_u32(sp + 492, R(5));
    gm_set_u32(sp + 496, R(4));
    gm_set_u32(sp + 500, R(0));
    BL(0x80B5E89Cu, hle_fn_4_42890);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80B5E8ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(25, gm_u32(sp + 492));
    R(12) = gm_u32(sp + 496);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 500);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 480);
    R(9) = gm_u32(sp + 484);
    R(8) = gm_u32(sp + 488);
    R(7) = gm_u32(sp + 468);
    R(6) = gm_u32(sp + 472);
    R(0) = gm_u32(sp + 476);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E90Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3580;
    R(4) = R(29) + 3592;
    R(3) = R(29) + 3604;
    R(11) = gm_u32(R(29) + 3580);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4372);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3592);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3604);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 432, R(11));
    gm_set_u32(sp + 436, R(10));
    gm_set_u32(sp + 440, R(9));
    gm_set_u32(sp + 444, R(8));
    gm_set_u32(sp + 448, R(7));
    gm_set_u32(sp + 452, R(6));
    gm_set_u32(sp + 456, R(5));
    gm_set_u32(sp + 460, R(4));
    gm_set_u32(sp + 464, R(0));
    BL(0x80B5E968u, hle_fn_4_42880);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 716;
    BL(0x80B5E978u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 716;
    NV_R(25, gm_u32(sp + 456));
    R(12) = gm_u32(sp + 460);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 464);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 444);
    R(9) = gm_u32(sp + 448);
    R(8) = gm_u32(sp + 452);
    R(7) = gm_u32(sp + 432);
    R(6) = gm_u32(sp + 436);
    R(0) = gm_u32(sp + 440);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 716, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5E9D8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3616;
    R(4) = R(29) + 3628;
    R(3) = R(29) + 3640;
    R(11) = gm_u32(R(29) + 3616);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4412);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3628);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3640);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 396, R(11));
    gm_set_u32(sp + 400, R(10));
    gm_set_u32(sp + 404, R(9));
    gm_set_u32(sp + 408, R(8));
    gm_set_u32(sp + 412, R(7));
    gm_set_u32(sp + 416, R(6));
    gm_set_u32(sp + 420, R(5));
    gm_set_u32(sp + 424, R(4));
    gm_set_u32(sp + 428, R(0));
    BL(0x80B5EA34u, hle_fn_4_42870);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 780;
    BL(0x80B5EA44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 780;
    NV_R(25, gm_u32(sp + 420));
    R(12) = gm_u32(sp + 424);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 428);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 408);
    R(9) = gm_u32(sp + 412);
    R(8) = gm_u32(sp + 416);
    R(7) = gm_u32(sp + 396);
    R(6) = gm_u32(sp + 400);
    R(0) = gm_u32(sp + 404);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 780, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EAA4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3652;
    R(4) = R(29) + 3664;
    R(3) = R(29) + 3676;
    R(11) = gm_u32(R(29) + 3652);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4448);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3676);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 360, R(11));
    gm_set_u32(sp + 364, R(10));
    gm_set_u32(sp + 368, R(9));
    gm_set_u32(sp + 372, R(8));
    gm_set_u32(sp + 376, R(7));
    gm_set_u32(sp + 380, R(6));
    gm_set_u32(sp + 384, R(5));
    gm_set_u32(sp + 388, R(4));
    gm_set_u32(sp + 392, R(0));
    BL(0x80B5EB00u, hle_fn_4_3D5C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 844;
    BL(0x80B5EB10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 844;
    NV_R(25, gm_u32(sp + 384));
    R(12) = gm_u32(sp + 388);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 392);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 372);
    R(9) = gm_u32(sp + 376);
    R(8) = gm_u32(sp + 380);
    R(7) = gm_u32(sp + 360);
    R(6) = gm_u32(sp + 364);
    R(0) = gm_u32(sp + 368);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 844, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EB70u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3688;
    R(4) = R(29) + 3700;
    R(3) = R(29) + 3712;
    R(11) = gm_u32(R(29) + 3688);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4488);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3700);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3712);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 324, R(11));
    gm_set_u32(sp + 328, R(10));
    gm_set_u32(sp + 332, R(9));
    gm_set_u32(sp + 336, R(8));
    gm_set_u32(sp + 340, R(7));
    gm_set_u32(sp + 344, R(6));
    gm_set_u32(sp + 348, R(5));
    gm_set_u32(sp + 352, R(4));
    gm_set_u32(sp + 356, R(0));
    BL(0x80B5EBCCu, hle_fn_4_3D5D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 908;
    BL(0x80B5EBDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 908;
    NV_R(25, gm_u32(sp + 348));
    R(12) = gm_u32(sp + 352);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 356);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 336);
    R(9) = gm_u32(sp + 340);
    R(8) = gm_u32(sp + 344);
    R(7) = gm_u32(sp + 324);
    R(6) = gm_u32(sp + 328);
    R(0) = gm_u32(sp + 332);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 908, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EC3Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3724;
    R(4) = R(29) + 3736;
    R(3) = R(29) + 3748;
    R(11) = gm_u32(R(29) + 3724);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4528);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3736);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3748);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 288, R(11));
    gm_set_u32(sp + 292, R(10));
    gm_set_u32(sp + 296, R(9));
    gm_set_u32(sp + 300, R(8));
    gm_set_u32(sp + 304, R(7));
    gm_set_u32(sp + 308, R(6));
    gm_set_u32(sp + 312, R(5));
    gm_set_u32(sp + 316, R(4));
    gm_set_u32(sp + 320, R(0));
    BL(0x80B5EC98u, hle_fn_4_3D5E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 972;
    BL(0x80B5ECA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 972;
    NV_R(25, gm_u32(sp + 312));
    R(12) = gm_u32(sp + 316);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 320);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 300);
    R(9) = gm_u32(sp + 304);
    R(8) = gm_u32(sp + 308);
    R(7) = gm_u32(sp + 288);
    R(6) = gm_u32(sp + 292);
    R(0) = gm_u32(sp + 296);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 972, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5ED08u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3760;
    R(4) = R(29) + 3772;
    R(3) = R(29) + 3784;
    R(11) = gm_u32(R(29) + 3760);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4564);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3772);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3784);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 252, R(11));
    gm_set_u32(sp + 256, R(10));
    gm_set_u32(sp + 260, R(9));
    gm_set_u32(sp + 264, R(8));
    gm_set_u32(sp + 268, R(7));
    gm_set_u32(sp + 272, R(6));
    gm_set_u32(sp + 276, R(5));
    gm_set_u32(sp + 280, R(4));
    gm_set_u32(sp + 284, R(0));
    BL(0x80B5ED64u, hle_fn_4_3D5F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1036;
    BL(0x80B5ED74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1036;
    NV_R(25, gm_u32(sp + 276));
    R(12) = gm_u32(sp + 280);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 284);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 264);
    R(9) = gm_u32(sp + 268);
    R(8) = gm_u32(sp + 272);
    R(7) = gm_u32(sp + 252);
    R(6) = gm_u32(sp + 256);
    R(0) = gm_u32(sp + 260);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EDD4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3796;
    R(4) = R(29) + 3808;
    R(3) = R(29) + 3820;
    R(11) = gm_u32(R(29) + 3796);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4608);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3808);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3820);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B5EE30u, hle_fn_4_3D600);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1100;
    BL(0x80B5EE40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1100;
    NV_R(25, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 248);
    R(5) = R(28) + 1088;
    R(10) = gm_u32(sp + 228);
    R(9) = gm_u32(sp + 232);
    R(8) = gm_u32(sp + 236);
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1100, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EEA0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3832;
    R(4) = R(29) + 3844;
    R(3) = R(29) + 3856;
    R(11) = gm_u32(R(29) + 3832);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4648);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3844);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3856);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B5EEFCu, hle_fn_4_3D610);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1164;
    BL(0x80B5EF0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1164;
    NV_R(25, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 212);
    R(5) = R(28) + 1152;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1164, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5EF6Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3868;
    R(4) = R(29) + 3880;
    R(3) = R(29) + 3892;
    R(11) = gm_u32(R(29) + 3868);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4692);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3880);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3892);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B5EFC8u, hle_fn_4_3D620);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1228;
    BL(0x80B5EFD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1228;
    NV_R(26, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 176);
    R(5) = R(28) + 1216;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1228, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B5F038u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3904;
    R(4) = R(29) + 3916;
    R(3) = R(29) + 3928;
    R(11) = gm_u32(R(29) + 3904);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3916);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3928);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B5F094u, hle_fn_4_42860);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1292;
    BL(0x80B5F0A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1292;
    NV_R(27, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 1280;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1292, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5F104u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3940;
    R(4) = R(29) + 3952;
    R(3) = R(29) + 3964;
    R(11) = gm_u32(R(29) + 3940);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4772);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3952);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3964);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B5F160u, hle_fn_4_3D630);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1356;
    BL(0x80B5F170u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1356;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) - 3504;
    R(11) = gm_u32(sp + 104);
    R(5) = R(28) + 1344;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1356, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B5F1D0u, __register_global_object_80B1CAC0);
    R(11) = sp + 896;
}

/* 0x80B5F2B0: not read further (by use): no calls */
static void ebl_5f2b0(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B5F2C0: not read further (by use): no calls */
static void ebl_5f2c0(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B5F2D0: not read further (by use): no calls */
static void ebl_5f2d0(GM_CTX) {
    R(3) = D_80358304;
}

/* 0x80B5F2E0: not read further (by use): no calls */
static void ebl_5f2e0(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B5F2F0: not read further (by use): no calls */
static void ebl_5f2f0(GM_CTX) {
    R(3) = D_80358244;
}

/* 0x80B5F5E0: the profile's build (EN_BOSS_MORTON): new daEnBossMorton_c, its constructor inlined (the vtable 0x80B852F8) */
static void ebm_build(GM_CTX) {
    I2_FN(0x80B5F5E0u);
    R(3) = 3744;
    BL(0x80B5F5F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B5F608u, fn_800A88A0);
        R(4) = EBM_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBM_DATA_5948;
        gm_set_u32(R(31) + 3700, R(3));
        gm_set_u32(R(31) + 3704, R(31));
    }
    R(3) = R(31);
}

/* 0x80B5F640: not read further (by use): no calls */
static void ebm_5f640(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F650: not read further (by use): no calls */
static void ebm_5f650(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F660: not read further (by use): no calls */
static void ebm_5f660(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F670: not read further (by use): no calls */
static void ebm_5f670(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F680: not read further (by use): no calls */
static void ebm_5f680(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F690: not read further (by use): no calls */
static void ebm_5f690(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F6A0: not read further (by use): no calls */
static void ebm_5f6a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F6B0: not read further (by use): no calls */
static void ebm_5f6b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F6C0: not read further (by use): no calls */
static void ebm_5f6c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B5F6D0: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 172, + 176, + 180, + 258, + 840 */
static void ebm_5f6d0(GM_CTX) {
    I2_FN(0x80B5F6D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(31) + 3700;
    NV_R(29, EBM_PROFILE);
    NV_R(30, EBM_RO_5310);
    BL(0x80B5F708u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(5, R(30) + 332);
    R(3) = R(31);
    LFS(4, R(30) + 336);
    R(4) = R(31) + AC_POS_X;
    LFS(3, R(30) + 340);
    LFS(2, R(30) + 344);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(31) + AC_SCALE_X, 5);
    STFS(R(31) + AC_SCALE_Y, 5);
    STFS(R(31) + AC_SCALE_Z, 5);
    STFS(R(31) + 208, 4);
    STFS(R(31) + 212, 3);
    STFS(R(31) + 216, 4);
    STFS(R(31) + 800, 4);
    STFS(R(31) + 804, 3);
    STFS(R(31) + 792, 2);
    STFS(R(31) + 796, 3);
    STFS(R(31) + 808, 1);
    STFS(R(31) + 812, 0);
    BL(0x80B5F764u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5F77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    LFS(2, R(31) + AC_POS_X);
    R(0) = gm_u8(R(4) + R(0));
    LFS(1, R(31) + AC_POS_Y);
    R(0) = (int8_t)R(0);
    LFS(0, R(31) + AC_POS_Z);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    STFS(R(31) + 3728, 2);
    STFS(R(31) + 3732, 1);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    STFS(R(31) + 3736, 0);
    BL(0x80B5F7B4u, fn_800B30C0);
    LFS(1, R(30) + 348);
    R(9) = R(29) + 32;
    LFS(0, R(30) + 352);
    R(8) = R(29) + 80;
    R(7) = R(29) + 196;
    R(6) = R(29) + 296;
    R(0) = R(29) + 448;
    STFS(R(31) + 2112, 1);
    R(4) = R(31);
    R(3) = R(31) + 328;
    STFS(R(31) + 2116, 0);
    R(5) = R(30) + 100;
    gm_set_u32(R(31) + 1872, R(9));
    gm_set_u32(R(31) + 1876, R(8));
    gm_set_u32(R(31) + 1880, R(7));
    gm_set_u32(R(31) + 1884, R(6));
    gm_set_u32(R(31) + 1888, R(0));
    BL(0x80B5F7FCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80B5F804u, hle_ActivePhysics_AddToList);
    R(4) = R(31);
    R(3) = R(31) + 492;
    R(5) = R(30) + 16;
    R(6) = R(30) + 0;
    R(7) = R(30) + 32;
    BL(0x80B5F81Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 0;
    R(3) = R(30) + 148;
    R(4) = R(29) + 824;
    gm_set_u32(R(31) + 2800, R(3));
    R(3) = 1;
    gm_set_u32(R(31) + 3692, R(4));
    gm_set_u32(R(31) + 2772, R(0));
    gm_set_u32(R(31) + 2768, R(0));
}

/* 0x80B5F860: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void ebm_createModel_f860(GM_CTX) {
    I2_FN(0x80B5F860u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBM_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 944;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 964;
    R(3) = R(6) + 4;
    BL(0x80B5F89Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 964;
    BL(0x80B5F8ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B5F8D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B5F8D8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 972;
    BL(0x80B5F8E4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B5F904u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 980;
    BL(0x80B5F910u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B5F938u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B5F958u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 996;
    BL(0x80B5F964u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B5F988u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5F9A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B5F9B0u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1004;
    BL(0x80B5F9BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B5F9E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B5F9E8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1020;
    BL(0x80B5F9F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B5FA14u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B5FA30: daEnBossMorton_c::execute (vtable 0x80B852F8 + 0x20) */
static void ebm_execute(GM_CTX) {
    I2_FN(0x80B5FA30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B5FA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3708);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 3708, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80B5FA78u, hle_fn_4_43810);
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B5FA84u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B5FAA0: daEnBossMorton_c::deleteReady (vtable 0x80B852F8 + 0x38) */
static void ebm_deleteReady(GM_CTX) {
    hle_fn_4_43810(ctx, base); return;
}

/* 0x80B5FAB0: daEnBossMorton_c::doDelete (vtable 0x80B852F8 + 0x14) */
static void ebm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B5FAC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebm_calcModel_fac0(GM_CTX) {
    I2_FN(0x80B5FAC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBM_RO_5310);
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
    BL(0x80B5FB20u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B5FB34u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B5FB48u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 336);
    R(3) = sp + 88;
    LFS(2, R(31) + 340);
    FU(3) = FU(1);
    BL(0x80B5FB5Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B5FB6Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B5FB80u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 336);
    R(3) = sp + 40;
    LFS(2, R(31) + 356);
    FU(3) = FU(1);
    BL(0x80B5FB94u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B5FBA4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B5FBB8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B5FBC4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B5FBD0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B5FBDCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x80B5FBE4u, fn_800AA770);
}

/* 0x80B5FC00: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebm_calcModel_fc00(GM_CTX) {
    I2_FN(0x80B5FC00u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBM_RO_5310);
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
    BL(0x80B5FC60u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B5FC74u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B5FC88u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 336);
    R(3) = sp + 88;
    LFS(2, R(31) + 360);
    FU(3) = FU(1);
    BL(0x80B5FC9Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B5FCACu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B5FCC0u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 336);
    R(3) = sp + 40;
    LFS(2, R(31) + 364);
    FU(3) = FU(1);
    BL(0x80B5FCD4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B5FCE4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B5FCF8u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B5FD04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B5FD10u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B5FD1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x80B5FD24u, fn_800AA7B0);
}

/* 0x80B5FD40: not read further (by use): no calls */
static void ebm_5fd40(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B5FD50: not read further (by use): no calls */
static void ebm_5fd50(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B5FD60: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebm_5fd60(GM_CTX) {
    I2_FN(0x80B5FD60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B5FD84u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B5FD94u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B5FDA0u, hle_fn_8016F130);
}

/* 0x80B5FDC0: not read further (by use): calls BowserDamageKill */
static void ebm_5fdc0(GM_CTX) {
    I2_FN(0x80B5FDC0u);
    BL(0x80B5FDD0u, BowserDamageKill_80098D80);
    R(3) = 0x80430000u;
    R(0) = 2;
    R(3) = gm_u32(R(3) - 24816);
    gm_set_u32(R(3) + 352, R(0));
}

/* 0x80B5FDF0: not read further (by use): no calls; fields + 840 */
static void ebm_5fdf0(GM_CTX) {
    GM_FN(0x80B5FDF0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(5) = gm_u8(R(3) + 840);
    R(6) = EBM_RO_53F0;
    R(4) = D_8042C1A0;
    LFS(2, R(6) + 84);
    R(5) = gm_u8(R(4) + R(5));
    R(4) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int8_t)R(5);
    LFS(3, R(6) + 88);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(4, R(6) + 92);
    { uint32_t ea_ = (R(4) + 21632); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 360, 2);
    FS(0, F(0) - F(1));
    LFS(1, R(6) + 80);
    STFS(R(3) + 364, 3);
    FS(0, F(0) * F(1));
    STFS(R(3) + 368, 4);
    STFS(R(3) + 356, 0);
}

/* 0x80B5FE60: not read further (by use): no calls; fields + 1876 */
static void ebm_5fe60(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B70000u;
    LFS(0, F_1_53F0);
    R(5) = R(4) + 21488;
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

/* 0x80B5FEE0: not read further (by use): calls removeFromList__13ActivePhysicsFv; fields + 2110 */
static void ebm_5fee0(GM_CTX) {
    R(0) = gm_u8(R(3) + 2110);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 1948;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80B5FEF4: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_5fef4(GM_CTX) {
    return;
}

/* 0x80B5FF00: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1892 */
static void ebm_5ff00(GM_CTX) {
    I2_FN(0x80B5FF00u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(0) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(0) | 0x310u;
    LFS(2, R(3) + AC_POS_X);
    R(3) = 262;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B5FF44u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B5FF70: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebm_5ff70(GM_CTX) {
    I2_FN(0x80B5FF70u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B5FF94u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5FFACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B5FFC0: not read further (by use): no calls */
static void ebm_5ffc0(GM_CTX) {
    R(3) = EBM_RO_53F0;
    LFS(1, R(3) + 48);
}

/* 0x80B5FFD0: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, Actor_GetVec3WithValuesAdded; fields + 1892, + 1904 */
static void ebm_5ffd0(GM_CTX) {
    I2_FN(0x80B5FFD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B5FFF0u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1904);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        } else {
            BL(0x80B60014u, hle_search__7fBase_cFUi);
            NV_R(31, R(3));
        }
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80B6002Cu, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + 296);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B60044u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B60060: not read further (by use): calls rndInt__8dGameComFUl; fields + 96, + 916, + 2120 */
static void ebm_60060(GM_CTX) {
    I2_FN(0x80B60060u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B60088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803585C4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B600A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 2120, R(0));
    } else {
        R(3) = 3;
        BL(0x80B600BCu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 2;
        gm_set_u32(R(31) + 2120, R(0));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B600D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2120);
    STFS(R(31) + AC_ACCEL_Y, 1);
    if (CMPS(R(0), 1) > 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358144;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60104u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803581C4;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B60140: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebm_60140(GM_CTX) {
    R(4) = R(3);
    R(7) = EBM_RO_5310;
    LFS(1, R(7) + 340);
    R(5) = R(7) + 16;
    LFS(2, R(7) + 336);
    R(6) = R(7) + 0;
    LFS(0, R(7) + 376);
    R(7) = R(7) + 32;
    STFS(R(3) + 356, 2);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B60180: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebm_60180(GM_CTX) {
    R(4) = R(3);
    R(7) = EBM_RO_5310;
    LFS(0, R(7) + 380);
    R(5) = R(7) + 64;
    LFS(1, R(7) + 336);
    R(6) = R(7) + 48;
    STFS(R(3) + 356, 1);
    R(7) = R(7) + 88;
    STFS(R(3) + 360, 0);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 0);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B601C0: not read further (by use): calls getPlayer__9daPyMng_cFi, isFoot__5dBc_cFv, stunPlayer; fields + 841 */
static void ebm_601c0(GM_CTX) {
    I2_FN(0x80B601C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(26, 0);
    NV_R(28, R(25));
    NV_R(29, 0);
    NV_R(30, 100);
    NV_R(31, 1);
    for (;;) {
        gm_set_u32(R(28) + 3712, R(29));
        R(3) = R(26);
        BL(0x80B601F8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x80B6020Cu, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u8(R(27) + 841);
                R(0) = gm_u8(R(25) + 841);
                if (CMPU(R(3), R(0)) == 0) {
                    R(3) = R(27);
                    R(4) = 1;
                    BL(0x80B60230u, hle_stunPlayer);
                    gm_set_u32(R(25) + 3708, R(30));
                    gm_set_u32(R(28) + 3712, R(31));
                }
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80B60260: not read further (by use): calls getPlayer__9daPyMng_cFi, unstunPlayer; fields + 3712 */
static void ebm_60260(GM_CTX) {
    I2_FN(0x80B60260u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x80B60284u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 3712);
            if (CMPS(R(0), 0) != 0) {
                BL(0x80B6029Cu, hle_unstunPlayer);
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80B602D0: not read further (by use): no calls; fields + 1528 */
static void ebm_602d0(GM_CTX) {
    I2_FN(0x80B602D0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6031Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = 20;
    if (!CR_BIT(ctx, 2)) {
        R(3) = 40;
    }
}

/* 0x80B60350: not read further (by use): no calls */
static void ebm_60350(GM_CTX) {
    R(3) = 60;
}

/* 0x80B60360: not read further (by use): no calls */
static void ebm_60360(GM_CTX) {
    R(3) = EBM_RO_53F0;
    LFS(1, R(3) + 96);
}

/* 0x80B60370: not read further (by use): no calls */
static void ebm_60370(GM_CTX) {
    R(4) = EBM_RO_53F0;
    LFS(0, R(4) + 100);
    STFS(R(3) + 2764, 0);
}

/* 0x80B60390: not read further (by use): no calls; fields + 1528 */
static void ebm_60390(GM_CTX) {
    I2_FN(0x80B60390u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B603C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B603DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBM_RO_53F0;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBM_RO_53F0;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B60430: not read further (by use): no calls */
static void ebm_60430(GM_CTX) {
    R(4) = EBM_RO_53F0;
    LFS(2, R(4) + 64);
    LFS(1, R(4) + 68);
    LFS(0, R(4) + 72);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B60460: not read further (by use): no calls */
static void ebm_60460(GM_CTX) {
    R(3) = 30;
}

/* 0x80B60470: not read further (by use): no calls */
static void ebm_60470(GM_CTX) {
    R(3) = 8192;
}

/* 0x80B60480: not read further (by use): calls fn_800B30C0, getUnitType__5dBc_cFffUc; fields + 172, + 232, + 840, + 911, + 2112, + 2116, + 3732 */
static void ebm_60480(GM_CTX) {
    I2_FN(0x80B60480u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(4) = D_8042C1A0;
    FU(31) = FU(1);
    NV_R(30, EBM_RO_5310);
    NV_R(29, R(3));
    LFS(0, R(30) + 380);
    R(5) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 8, R(0));
    FS(3, F(1) - F(0));
    R(4) = gm_u8(R(4) + R(5));
    FS(0, F(0) + F(1));
    gm_set_u32(sp + 16, R(0));
    R(4) = (int8_t)R(4);
    { uint32_t ea_ = (R(30) + 368); FU(5) = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    gm_set_u32(sp + 20, R(4));
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(4, F(2) - F(5));
    LFS(2, R(3) + 172);
    FS(1, F(1) - F(5));
    FS(3, F(4) * F(3));
    FS(0, F(1) * F(0));
    FS(29, F(2) + F(3));
    FS(28, F(2) + F(0));
    BL(0x80B6052Cu, fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(30, F(0) + F(1));
    BL(0x80B60538u, fn_800B30C0);
    LFS(0, R(29) + 2116);
    R(0) = gm_u8(R(29) + 840);
    FS(0, F(0) + F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        if (!wm_fge(GM_PASS, 28, 30)) {
            skip_7 = 1;
        }
        if (!skip_7) {
            return;
        }
    }
    if (!skip_7) {
        if (wm_fle(GM_PASS, 28, 0)) {
            return;
        }
    }
    LFS(2, R(30) + 344);
    FU(1) = FU(29);
    LFS(0, R(29) + 3732);
    R(3) = gm_u8(R(29) + 911);
    FS(29, F(2) + F(0));
    FU(2) = FU(29);
    BL(0x80B60584u, hle_getUnitType__5dBc_cFffUc);
    FU(1) = FU(28);
    NV_R(31, R(3));
    FU(2) = FU(29);
    R(3) = gm_u8(R(29) + 911);
    BL(0x80B60598u, hle_getUnitType__5dBc_cFffUc);
    if (CMPU(R(31), R(3)) != 0) {
        LFS(1, R(30) + 332);
        LFS(0, R(29) + AC_SPEED_X);
        FS(1, F(1) + F(31));
        FS(1, F(1) / F(31));
        FS(0, F(0) * F(1));
        STFS(R(29) + AC_SPEED_X, 0);
    }
}

/* 0x80B60600: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebm_setAnim_600(GM_CTX) {
    I2_FN(0x80B60600u);
    gptr sp = gm_frame_sp;
    R(4) = EBM_DATA_525C;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B60624u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B60640u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60658u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B60670: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 232, + 244, + 2788, + 2792, + 2800, + 3100, + 3396 (by use) */
static void ebm_effect_670(GM_CTX) {
    I2_FN(0x80B60670u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(6) = 0x80B70000u;
    LFS(0, F_0_5460);
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(1, R(3) + AC_SPEED_X);
    LFS(3, R(3) + 2788);
    LFS(2, R(3) + 2792);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(0, F_5500);
    STFS(sp + 32, 3);
    STFS(sp + 12, 2);
    STFS(sp + 28, 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(3) + 2800);
        R(4) = gm_u32(R(4) + 40);
        if (CMPS(R(4), 0) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            R(12) = gm_u32(R(3) + 3100);
            R(6) = R(3) + 2788;
            R(5) = 0;
            R(7) = 0;
            R(12) = gm_u32(R(12) + 160);
            R(8) = 0;
            ctx->ctr = R(12);
            R(3) = R(3) + 3100;
            { ctx->lr = 0x80B606F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        if (CR_BIT(ctx, 0)) {
            R(4) = gm_u32(R(3) + 2800);
            R(0) = gm_u32(R(4) + 40);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(3) + 3100);
                R(6) = R(3) + 2788;
                R(4) = gm_u32(R(4) + 44);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 160);
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                R(3) = R(3) + 3100;
                { ctx->lr = 0x80B60730u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_SPEED_MAX_X);
        LFS(0, F_0_5460);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(30) + 2800);
            R(3) = gm_u32(R(3) + 48);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(30) + 2788;
                R(4) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B60774u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            }
        } else {
            R(3) = gm_u32(R(30) + 2800);
            R(0) = gm_u32(R(3) + 48);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(3) + 52);
                R(5) = R(30) + 2788;
                R(4) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B607A0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            }
        }
    }
    R(3) = gm_u32(R(30) + 2800);
    R(4) = gm_u32(R(3) + 56);
    if (CMPS(R(4), 0) != 0) {
        R(12) = gm_u32(R(30) + 3396);
        R(3) = R(30) + 3396;
        R(6) = R(30) + 2788;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 160);
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B607D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B607F0: not read further (by use): no calls; fields + 2776, + 2780 */
static void ebm_607f0(GM_CTX) {
    I2_FN(0x80B607F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(4) = EBM_DATA_5268;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + 2776);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, F_5500);
    R(5) = 0;
    LFS(1, R(3) + 2780);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 2804; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60840u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B60850: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void ebm_effect_850(GM_CTX) {
    I2_FN(0x80B60850u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(4) = 0x80B80000u;
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    LFS(0, F_5500);
    R(5) = sp + 8;
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(4) + 21108;
    STFS(sp + 12, 1);
    R(4) = 0;
    STFS(sp + 16, 0);
    BL(0x80B60894u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80B608B0: probably an effect created; calls querySomething__Q23m3d6fanm_cFv, fn_80168230, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 176 (by use) */
static void ebm_effect_8b0(GM_CTX) {
    I2_FN(0x80B608B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    LFS(1, F_54);
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B608D4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 1540;
        R(5) = sp + 8;
        R(4) = 7;
        BL(0x80B608ECu, hle_fn_80168230);
        LFS(1, R(31) + AC_POS_Y);
        R(3) = 0x80B70000u;
        LFS(0, F_5500);
        STFS(sp + 12, 1);
        R(3) = EBM_DATA_5288;
        R(5) = sp + 8;
        R(4) = 0;
        STFS(sp + 16, 0);
        R(6) = 0;
        R(7) = 0;
        BL(0x80B6091Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80B60930: not read further (by use): no calls; fields + 916, + 1348 */
static void ebm_60930(GM_CTX) {
    I2_FN(0x80B60930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B60958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBM_SID_BIGJUMP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60970u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1287;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6099Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1203;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B609B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1285;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B609D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B609F0: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebm_609f0(GM_CTX) {
    I2_FN(0x80B609F0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1394;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1393;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B60A70: not read further (by use): calls fn_800AB9F0, ebm_60480; fields + 1528 */
static void ebm_60a70(GM_CTX) {
    I2_FN(0x80B60A70u);
    NV_R(31, R(3));
    BL(0x80B60A90u, fn_800AB9F0);
    R(3) = gm_u32(R(31) + 1528);
    R(4) = 0x80B70000u;
    LFS(31, F_30);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(31, F_45);
    }
    FU(1) = FU(31);
    R(3) = R(31);
    BL(0x80B60AC8u, hle_fn_4_43A30);
}

/* 0x80B60AF0: a tail call to fn_800ABB80 (no StateID or vtable here refers to it) (by use) */
static void ebm_thunk_60af0(GM_CTX) {
    fn_800ABB80(ctx, base); return;
}

/* 0x80B60B00: a tail call to fn_800ABB90 (no StateID or vtable here refers to it) (by use) */
static void ebm_thunk_60b00(GM_CTX) {
    fn_800ABB90(ctx, base); return;
}

/* 0x80B60B10: not read further (by use): calls fn_800ABDB0, ebm_60480; fields + 1528 */
static void ebm_60b10(GM_CTX) {
    I2_FN(0x80B60B10u);
    NV_R(31, R(3));
    BL(0x80B60B30u, fn_800ABDB0);
    R(3) = gm_u32(R(31) + 1528);
    R(4) = 0x80B70000u;
    LFS(31, F_24);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(31, F_30);
    }
    FU(1) = FU(31);
    R(3) = R(31);
    BL(0x80B60B68u, hle_fn_4_43A30);
}

/* 0x80B60B90: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebm_thunk_60b90(GM_CTX) {
    fn_800ABF20(ctx, base); return;
}

/* 0x80B60BA0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA150, fn_800AA620, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540 */
static void ebm_60ba0(GM_CTX) {
    I2_FN(0x80B60BA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B60BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(31) + AC_SPEED_Y);
    R(3) = R(31);
    BL(0x80B60BDCu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B60BE4u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B60C00u, fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B60C0Cu, fn_800AA620);
    R(3) = R(31) + 492;
    BL(0x80B60C14u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = 0x80B70000u;
    LFS(1, F_0_5460);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + AC_SPEED_Y);
        if (wm_fle(GM_PASS, 0, 1)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBM_SID_AIRSPIN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B60C50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B60C70: not read further (by use): no calls; fields + 1280 */
static void ebm_60c70(GM_CTX) {
    R(4) = 0x80B70000u;
    R(0) = 10;
    LFS(0, F_0_5460);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B60C90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_60c90(GM_CTX) {
    return;
}

/* 0x80B60CA0: not read further (by use): no calls; fields + 96, + 256, + 1280 */
static void ebm_60ca0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) + 6544;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBM_SID_AIRWAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B60CD8: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_60cd8(GM_CTX) {
    return;
}

/* 0x80B60CE0: not read further (by use): no calls; fields + 1280 */
static void ebm_60ce0(GM_CTX) {
    R(0) = 5;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B60CF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_60cf0(GM_CTX) {
    return;
}

/* 0x80B60D00: not read further (by use): no calls; fields + 96, + 1280 */
static void ebm_60d00(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBM_SID_QUAKEFALL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B60D24: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_60d24(GM_CTX) {
    return;
}

/* 0x80B60D30: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebm_setAnim_d30(GM_CTX) {
    I2_FN(0x80B60D30u);
    gptr sp = gm_frame_sp;
    R(4) = EBM_DATA_5298;
    NV_R(31, EBM_RO_5310);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B60D60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B60D78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 336);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B60D88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 332);
    R(3) = R(30) + 1604;
    BL(0x80B60D94u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(2, R(31) + 336);
    LFS(1, R(31) + 404);
    LFS(0, R(31) + 408);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B60DD0: not read further (by use): no calls; fields + 96 */
static void ebm_60dd0(GM_CTX) {
    I2_FN(0x80B60DD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    STFS(R(31) + AC_ACCEL_Y, 1);
    LFS(0, F_M4);
    STFS(R(31) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B60E20: not read further (by use): calls HandleYSpeed, doSpriteMovement, ebm_607f0, checkFootEnm__5dBc_cFv, ebm_effect_850; fields + 96, + 1348, + 1540 */
static void ebm_60e20(GM_CTX) {
    I2_FN(0x80B60E20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B60E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B60E50u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B60E58u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B60E60u, hle_fn_4_43DA0);
    R(3) = R(31) + 492;
    BL(0x80B60E68u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_5460);
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x80B60E84u, hle_fn_4_43E00);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1290;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBM_SID_QUAKE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B60EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B60ED0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, ebm_601c0; fields + 1280, + 1348 (by use) */
static void ebm_setAnim_ed0(GM_CTX) {
    I2_FN(0x80B60ED0u);
    gptr sp = gm_frame_sp;
    R(4) = EBM_DATA_52A4;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B60EF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B60F10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_5460);
    R(4) = R(30) + 1604;
    BL(0x80B60F24u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1_545C);
    BL(0x80B60F34u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 21600);
    R(3) = 0x80430000u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = 0;
    R(5) = 1;
    R(6) = 0;
    STFS(R(30) + AC_SPEED_Y, 0);
    R(7) = 0;
    STFS(R(30) + AC_SPEED_Z, 0);
    R(3) = gm_u32(R(3) - 24568);
    BL(0x80B60F60u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
    R(3) = R(30);
    BL(0x80B60F68u, hle_fn_4_43770);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1205;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B60F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 60;
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B60FB0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_60fb0(GM_CTX) {
    return;
}

/* 0x80B60FC0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1280, + 1540 */
static void ebm_60fc0(GM_CTX) {
    I2_FN(0x80B60FC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B60FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B60FF0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B60FF8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B61000u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358284;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6103Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B61050: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 288, + 1280 */
static void ebm_61050(GM_CTX) {
    I2_FN(0x80B61050u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80B6106Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = 0x80B70000u;
    R(6) = gm_u32(R(31) + AC_PROPERTIES);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    LFS(1, F_0_3);
    R(4) = EBM_RO_5398;
    LFS(0, R(4) + R(0));
    R(5) = R(6) & 0xFFFFFDFFu;
    R(4) = 200;
    R(0) = 1;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    gm_set_u32(R(31) + AC_PROPERTIES, R(5));
    st16(base, (R(31) + 1280), R(4));
    STFS(R(31) + AC_ACCEL_F, 1);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B610C0: not read further (by use): no calls; fields + 288 */
static void ebm_610c0(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B610D0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, fn_800AAF80 ..; fields + 96, + 232, + 244, + 258, + 840, + 864, + 1280, + 1348 */
static void ebm_610d0(GM_CTX) {
    I2_FN(0x80B610D0u);
    NV_R(30, R(3));
    BL(0x80B610ECu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B610F4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B610FCu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B61104u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    NV_R(31, 0);
    R(4) = 0;
    BL(0x80B61128u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80B61138u, fn_800AAF80);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1298;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B61154u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(30) + AC_SPEED_X);
        NV_R(31, 1);
        LFS(0, R(30) + AC_SPEED_MAX_X);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(0) = gm_u8(R(30) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61190u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(31);
    R(3) = R(30);
    R(0) = R(0) | R(31);
    R(4) = rotl32(R(0), 1) & 0x1u;
    BL(0x80B611A4u, hle_fn_4_43C20);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B611B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 864);
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(30) + 2752));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(0) = R(3) + R(0);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBM_SID_SHELLATK_ED;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B61214u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(30) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B61230: not read further (by use): no calls; fields + 232, + 260 */
static void ebm_61230(GM_CTX) {
    GM_FN(0x80B61230u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 45;
    R(4) = R(0) ^ 0x80000000u;
    R(5) = 0x80B70000u;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80B70000u;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(5) + 21632); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    R(5) = 0;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    F(3) = frsp(F(0));
    LFS(0, R(4) + 21600);
    FS(1, F(1) - F(2));
    STFS(R(3) + 244, 0);
    st16(base, (R(3) + 260), R(5));
    FS(0, F(3) / F(1));
    STFS(R(3) + 284, 0);
}

/* 0x80B61290: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61290(GM_CTX) {
    return;
}

/* 0x80B612A0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, ebm_effect_670 ..; fields + 96, + 232, + 258, + 840, + 2752 */
static void ebm_612a0(GM_CTX) {
    I2_FN(0x80B612A0u);
    NV_R(31, R(3));
    BL(0x80B612B8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B612C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B612C8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B612D0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B612F0u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B6131Cu, hle_fn_4_43C20);
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 3584) < 0) {
        R(0) = 3584;
        st16(base, (R(31) + 2752), R(0));
    }
    LFS(0, R(31) + AC_SPEED_X);
    R(3) = EBM_RO_53F0;
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    FU(1) = FU(0) & ~0x8000000000000000ull;
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    LFS(0, R(3) + 60);
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_5460);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B61384u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6139Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80B613D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B613F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 840 (by use) */
static void ebm_setAnim_13f0(GM_CTX) {
    I2_FN(0x80B613F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBM_DATA_52B4;
    NV_R(31, EBM_RO_5310);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B61420u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B61438u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 336);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B61448u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 332);
    R(3) = R(30) + 1604;
    BL(0x80B61454u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61470u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 336);
    R(3) = R(30);
    LFS(0, R(31) + 420);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B614A4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B614BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(30) + 1940, R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x80B61500: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61500(GM_CTX) {
    return;
}

/* 0x80B61510: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540 */
static void ebm_61510(GM_CTX) {
    I2_FN(0x80B61510u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B61538u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B61540u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B61548u, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_3_7);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBM_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6157Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B61590: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. (by use) */
static void ebm_setAnim_1590(GM_CTX) {
    I2_FN(0x80B61590u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    R(4) = 0x80B70000u;
    { uint32_t ea_ = (R(4) + 21632); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    NV_R(30, 0x80B80000u);
    FS(31, F(0) - F(1));
    R(4) = R(30) + 21180;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B615E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B61600u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B61610u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(29) + 1604;
    LFS(1, F_1_545C);
    BL(0x80B61620u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 21180;
    BL(0x80B6162Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B6164Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1540;
    LFS(1, F_0_5460);
    R(4) = R(29) + 1708;
    BL(0x80B61660u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 21596);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B61670u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80B616A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_616a0(GM_CTX) {
    return;
}

/* 0x80B616B0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1540, + 1708 */
static void ebm_616b0(GM_CTX) {
    I2_FN(0x80B616B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B616D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B616ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B616F4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B616FCu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B61704u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBM_SID_DEMOFALLED;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B61734u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B61750: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348 (by use) */
static void ebm_setAnim_1750(GM_CTX) {
    I2_FN(0x80B61750u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 21196;
    NV_R(30, EBM_RO_5310);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B61784u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B6179Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 336);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B617ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 332);
    R(3) = R(29) + 1604;
    BL(0x80B617B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 21196;
    BL(0x80B617C4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B617E4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 336);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B617F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 332);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B61804u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 336);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(1, R(30) + 332);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6182Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1399;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61848u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    LFS(0, R(30) + 428);
    R(0) = 1;
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B61890: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61890(GM_CTX) {
    return;
}

/* 0x80B618A0: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1540, + 1708 */
static void ebm_618a0(GM_CTX) {
    I2_FN(0x80B618A0u);
    NV_R(31, EBM_RO_5310);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B618D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B618E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B618F0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B618F8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6190Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 392);
    R(3) = R(30) + 1604;
    BL(0x80B61918u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 332);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B61938u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1400;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B61954u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 432);
        R(3) = R(30) + 1604;
        BL(0x80B61964u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 332);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B61984u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1401;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B619A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B619A8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 336);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B619D8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B619E8u, fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B61A40: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 288, + 900 (by use) */
static void ebm_setAnim_1a40(GM_CTX) {
    I2_FN(0x80B61A40u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) + 21212;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B61A70u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B61A88u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(28) + 1540;
    LFS(1, F_0_5460);
    R(4) = R(28) + 1604;
    BL(0x80B61A9Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(28) + 1604;
    LFS(1, F_1_545C);
    BL(0x80B61AACu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1536;
    R(4) = R(29) + 21212;
    BL(0x80B61AB8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1704, R(3));
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1708;
    R(7) = 1;
    BL(0x80B61AD8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 21600);
    R(3) = R(28) + 1540;
    R(4) = R(28) + 1708;
    BL(0x80B61AE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 21596);
    R(3) = R(28) + 1708;
    R(4) = 0;
    BL(0x80B61AF8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(0) = 1;
    LFS(0, R(30) + 21600);
    R(3) = gm_u32(R(28) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(28) + AC_SPEED_X, 0);
    R(3) = R(3) | 0x3u;
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u32(R(28) + AC_PROPERTIES, R(4));
    gm_set_u32(R(28) + 900, R(3));
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B61B50: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61b50(GM_CTX) {
    return;
}

/* 0x80B61B60: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1540, + 1708 */
static void ebm_61b60(GM_CTX) {
    I2_FN(0x80B61B60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B61B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B61BA4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B61BACu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B61BB4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B61BD0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBM_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B61BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_106);
        BL(0x80B61C08u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1402;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B61C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B61C60: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void ebm_setAnim_1c60(GM_CTX) {
    I2_FN(0x80B61C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B61C8Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B61CA4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8_5468);
        R(4) = R(31) + 1604;
        BL(0x80B61CB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B61CC4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_5460);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B61D00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61d00(GM_CTX) {
    return;
}

/* 0x80B61D10: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebm_61d10(GM_CTX) {
    I2_FN(0x80B61D10u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B61D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B61D44u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B61D4Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B61D54u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5460);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B61D8Cu, fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B61D98u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBM_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B61DC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B61DE0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1876, + 2112, + 2116 (by use) */
static void ebm_setAnim_1de0(GM_CTX) {
    I2_FN(0x80B61DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBM_RO_5310);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 12);
        R(3) = R(3) + 1536;
        BL(0x80B61E28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B61E40u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 336);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B61E50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 332);
        R(3) = R(29) + 1604;
        BL(0x80B61E5Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B61E60u, fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B61E6Cu, fn_800B30C0);
    LFS(0, R(29) + 2116);
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 332);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 336);
    LFS(1, R(31) + 488);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 492);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
            skip_9 = 1;
        }
    }
    if (!skip_9) {
        LFS(0, R(31) + 492);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 496);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
                skip_9 = 1;
            }
        }
        if (!skip_9) {
            LFS(0, R(31) + 496);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 500);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 2);
                    skip_9 = 1;
                }
            }
            if (!skip_9) {
                NV_R(30, 3);
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 472;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 456;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 440;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 336);
    R(3) = R(29) + 1348;
    st16(base, (R(29) + 1280), R(0));
    R(4) = 1403;
    R(5) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B61F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B61FD0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebm_noop_61fd0(GM_CTX) {
    return;
}

/* 0x80B61FE0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebm_61fe0(GM_CTX) {
    I2_FN(0x80B61FE0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B62010u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B62018u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B62020u, hle_doSpriteMovement);
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6204Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_48);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B620A0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebm_620a0(GM_CTX) {
    I2_FN(0x80B620A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B620CCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBM_DATA_52EC;
    BL(0x80B620F0u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 21632); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B62138u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B62150u, hle_fn_80241AA0);
    }
}

/* 0x80B62170: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebm_sinit(GM_CTX) {
    I2_FN(0x80B62170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 608;
    NV_R(29, EBM_PROFILE);
    R(7) = EBM_RO_5310;
    R(12) = gm_u32(R(29) + 2984);
    LFS(4, R(7) + 332);
    R(3) = R(29) + 80;
    R(6) = R(29) + 2984;
    LFS(3, R(7) + 524);
    LFS(2, R(7) + 528);
    R(5) = R(29) + 2996;
    LFS(1, R(7) + 532);
    R(4) = R(29) + 3008;
    LFS(0, R(7) + 536);
    NV_R(18, 1211);
    R(11) = gm_u32(R(6) + 4);
    NV_R(20, R(29) + 824);
    NV_R(21, 1097);
    R(10) = gm_u32(R(6) + 8);
    R(9) = gm_u32(R(29) + 2996);
    NV_R(19, 1212);
    R(8) = gm_u32(R(5) + 4);
    NV_R(22, 1213);
    R(7) = gm_u32(R(5) + 8);
    NV_R(23, 1214);
    R(6) = gm_u32(R(29) + 3008);
    NV_R(24, 1202);
    R(5) = gm_u32(R(4) + 4);
    NV_R(31, 1204);
    R(0) = gm_u32(R(4) + 8);
    NV_R(27, 1206);
    NV_R(26, 1207);
    NV_R(25, 1208);
    R(4) = 1209;
    STFS(sp + 32, 4);
    NV_R(28, EBM_BSS_D6C8);
    NV_R(30, R(29) + 3488);
    STFS(sp + 36, 3);
    STFS(R(3) + 20, 4);
    STFS(R(3) + 24, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 2);
    STFS(R(3) + 28, 4);
    STFS(R(3) + 32, 2);
    STFS(sp + 16, 4);
    STFS(sp + 20, 1);
    STFS(R(3) + 36, 4);
    STFS(R(3) + 40, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 0);
    STFS(R(3) + 44, 4);
    STFS(R(3) + 48, 0);
    gm_set_u32(R(29) + 824, R(18));
    gm_set_u32(R(20) + 8, R(19));
    gm_set_u32(R(20) + 16, R(21));
    gm_set_u32(R(20) + 24, R(22));
    gm_set_u32(R(20) + 32, R(21));
    gm_set_u32(R(20) + 40, R(23));
    gm_set_u32(R(20) + 48, R(24));
    gm_set_u32(R(20) + 56, R(31));
    gm_set_u32(R(20) + 64, R(27));
    gm_set_u32(R(20) + 72, R(26));
    gm_set_u32(R(20) + 80, R(21));
    gm_set_u32(R(20) + 88, R(25));
    gm_set_u32(R(20) + 96, R(4));
    gm_set_u32(R(20) + 104, R(21));
    gm_set_u32(R(20) + 112, R(21));
    gm_set_u32(sp + 508, R(12));
    gm_set_u32(sp + 512, R(11));
    gm_set_u32(sp + 516, R(10));
    gm_set_u32(sp + 520, R(9));
    gm_set_u32(sp + 524, R(8));
    gm_set_u32(sp + 528, R(7));
    gm_set_u32(sp + 532, R(6));
    gm_set_u32(sp + 536, R(5));
    gm_set_u32(sp + 540, R(0));
    BL(0x80B622BCu, hle_fn_4_42BF0);
    NV_R(26, R(3));
    R(4) = R(30);
    R(3) = R(28) + 12;
    BL(0x80B622CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(11) = gm_u32(sp + 540);
    NV_R(30, EBM_DATA_5E00);
    R(10) = gm_u32(sp + 520);
    NV_R(31, 0x80B60000u);
    R(9) = gm_u32(sp + 524);
    R(4) = R(31) + 11792;
    R(8) = gm_u32(sp + 528);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 508);
    R(6) = gm_u32(sp + 512);
    R(0) = gm_u32(sp + 516);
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
    BL(0x80B62338u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3020;
    R(4) = R(29) + 3032;
    R(3) = R(29) + 3044;
    R(11) = gm_u32(R(29) + 3020);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3524);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3044);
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
    BL(0x80B62394u, hle_fn_4_42C00);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B623A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 504);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 484);
    R(9) = gm_u32(sp + 488);
    R(8) = gm_u32(sp + 492);
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B62404u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3056;
    R(4) = R(29) + 3068;
    R(3) = R(29) + 3080;
    R(11) = gm_u32(R(29) + 3056);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3560);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3068);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3080);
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
    BL(0x80B62460u, hle_fn_4_42C10);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B62470u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 468);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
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
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B624D0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3092;
    R(4) = R(29) + 3104;
    R(3) = R(29) + 3116;
    R(11) = gm_u32(R(29) + 3092);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3600);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3104);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3116);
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
    BL(0x80B6252Cu, hle_fn_4_42C20);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B6253Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 432);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6259Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3128;
    R(4) = R(29) + 3140;
    R(3) = R(29) + 3152;
    R(11) = gm_u32(R(29) + 3128);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3632);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3140);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3152);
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
    BL(0x80B625F8u, hle_fn_4_42C30);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B62608u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 396);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B62668u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3164;
    R(4) = R(29) + 3176;
    R(3) = R(29) + 3188;
    R(11) = gm_u32(R(29) + 3164);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3672);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3176);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3188);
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
    BL(0x80B626C4u, hle_fn_4_46460);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B626D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 360);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B62734u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3200;
    R(4) = R(29) + 3212;
    R(3) = R(29) + 3224;
    R(11) = gm_u32(R(29) + 3200);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3708);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3212);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3224);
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
    BL(0x80B62790u, hle_fn_4_46450);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B627A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(25, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 324);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B62800u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3236;
    R(4) = R(29) + 3248;
    R(3) = R(29) + 3260;
    R(11) = gm_u32(R(29) + 3236);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3740);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3248);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3260);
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
    BL(0x80B6285Cu, hle_fn_4_46440);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B6286Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(25, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 288);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B628CCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3272;
    R(4) = R(29) + 3284;
    R(3) = R(29) + 3296;
    R(11) = gm_u32(R(29) + 3272);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3776);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3284);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3296);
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
    BL(0x80B62928u, hle_fn_4_46430);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B62938u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(25, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 252);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B62998u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3308;
    R(4) = R(29) + 3320;
    R(3) = R(29) + 3332;
    R(11) = gm_u32(R(29) + 3308);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3812);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3320);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3332);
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
    BL(0x80B629F4u, hle_fn_4_42C40);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80B62A04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(25, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 216);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 196);
    R(9) = gm_u32(sp + 200);
    R(8) = gm_u32(sp + 204);
    R(7) = gm_u32(sp + 184);
    R(6) = gm_u32(sp + 188);
    R(0) = gm_u32(sp + 192);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B62A64u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3344;
    R(4) = R(29) + 3356;
    R(3) = R(29) + 3368;
    R(11) = gm_u32(R(29) + 3344);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3848);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3356);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3368);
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
    BL(0x80B62AC0u, hle_fn_4_42C50);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80B62AD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(25, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 180);
    R(5) = R(28) + 640;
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
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B62B30u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3380;
    R(4) = R(29) + 3392;
    R(3) = R(29) + 3404;
    R(11) = gm_u32(R(29) + 3380);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3888);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3392);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3404);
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
    BL(0x80B62B8Cu, hle_fn_4_46420);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 716;
    BL(0x80B62B9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 716;
    NV_R(26, gm_u32(sp + 136));
    R(12) = gm_u32(sp + 140);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 144);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 124);
    R(9) = gm_u32(sp + 128);
    R(8) = gm_u32(sp + 132);
    R(7) = gm_u32(sp + 112);
    R(6) = gm_u32(sp + 116);
    R(0) = gm_u32(sp + 120);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 716, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B62BFCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3416;
    R(4) = R(29) + 3428;
    R(3) = R(29) + 3440;
    R(11) = gm_u32(R(29) + 3416);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3928);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3428);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3440);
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
    BL(0x80B62C58u, hle_fn_4_42C60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 780;
    BL(0x80B62C68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 780;
    NV_R(27, gm_u32(sp + 100));
    R(12) = gm_u32(sp + 104);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 108);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 88);
    R(9) = gm_u32(sp + 92);
    R(8) = gm_u32(sp + 96);
    R(7) = gm_u32(sp + 76);
    R(6) = gm_u32(sp + 80);
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 780, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B62CC8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3452;
    R(4) = R(29) + 3464;
    R(3) = R(29) + 3476;
    R(11) = gm_u32(R(29) + 3452);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3972);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3464);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3476);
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
    BL(0x80B62D24u, hle_fn_4_42C70);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 844;
    BL(0x80B62D34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 844;
    NV_R(27, gm_u32(sp + 64));
    R(12) = gm_u32(sp + 68);
    R(4) = R(31) + 11792;
    R(11) = gm_u32(sp + 72);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 52);
    R(9) = gm_u32(sp + 56);
    R(8) = gm_u32(sp + 60);
    R(7) = gm_u32(sp + 40);
    R(6) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 844, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B62D94u, __register_global_object_80B1CAC0);
    R(11) = sp + 608;
}

/* 0x80B62E70: not read further (by use): no calls */
static void ebm_62e70(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B62E80: not read further (by use): no calls */
static void ebm_62e80(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B62E90: not read further (by use): no calls */
static void ebm_62e90(GM_CTX) {
    R(3) = D_80358204;
}

/* 0x80B62EA0: not read further (by use): no calls */
static void ebm_62ea0(GM_CTX) {
    R(3) = D_80358184;
}

/* 0x80B62EB0: not read further (by use): no calls */
static void ebm_62eb0(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B631A0: the profile's build (EN_BOSS_ROY): new daEnBossRoy_c, its constructor inlined (the vtable 0x80B86360) */
static void ebr_build(GM_CTX) {
    I2_FN(0x80B631A0u);
    R(3) = 4328;
    BL(0x80B631B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B631C8u, fn_800A88A0);
        R(4) = EBR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBR_DATA_69B8;
        gm_set_u32(R(31) + 3700, R(3));
        R(3) = R(31) + 3752;
        R(5) = D_80B21620;
        gm_set_u32(R(31) + 3704, R(31));
        R(4) = D_80B215E0;
        R(6) = 276;
        R(7) = 1;
        BL(0x80B63204u, __construct_array_802DC9A0);
        R(3) = R(31) + 4028;
        R(6) = 296;
        R(4) = D_80B26BB0;
        R(5) = D_80B1CF10;
        R(7) = 1;
        BL(0x80B63224u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80B63240: not read further (by use): no calls */
static void ebr_63240(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B63250: not read further (by use): no calls */
static void ebr_63250(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B63260: not read further (by use): no calls */
static void ebr_63260(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B63270: not read further (by use): no calls */
static void ebr_63270(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B63280: not read further (by use): no calls */
static void ebr_63280(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B63290: not read further (by use): no calls */
static void ebr_63290(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B632A0: not read further (by use): no calls */
static void ebr_632a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B632B0: not read further (by use): no calls */
static void ebr_632b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B632C0: not read further (by use): no calls */
static void ebr_632c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B632D0: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 258, + 840 */
static void ebr_632d0(GM_CTX) {
    I2_FN(0x80B632D0u);
    NV_R(31, EBR_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(30) + 3700;
    NV_R(29, EBR_RO_55C8);
    BL(0x80B63308u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(6, R(29) + 200);
    R(3) = R(30);
    LFS(5, R(29) + 204);
    R(4) = R(30) + AC_POS_X;
    LFS(3, R(29) + 212);
    LFS(4, R(29) + 208);
    LFS(2, F_80);
    LFS(1, F_256);
    LFS(0, R(29) + 216);
    STFS(R(30) + AC_SCALE_X, 6);
    STFS(R(30) + AC_SCALE_Y, 6);
    STFS(R(30) + AC_SCALE_Z, 6);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 2);
    STFS(R(30) + 812, 1);
    STFS(R(30) + 208, 5);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 5);
    BL(0x80B63368u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B63380u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x80B633A0u, fn_800B30C0);
    LFS(1, R(29) + 220);
    R(9) = R(31) + 32;
    LFS(0, R(29) + 224);
    R(8) = R(31) + 80;
    R(7) = R(31) + 196;
    R(6) = R(31) + 296;
    R(0) = R(31) + 448;
    STFS(R(30) + 2112, 1);
    R(4) = R(30);
    R(3) = R(30) + 328;
    STFS(R(30) + 2116, 0);
    R(5) = R(29) + 84;
    gm_set_u32(R(30) + 1872, R(9));
    gm_set_u32(R(30) + 1876, R(8));
    gm_set_u32(R(30) + 1880, R(7));
    gm_set_u32(R(30) + 1884, R(6));
    gm_set_u32(R(30) + 1888, R(0));
    BL(0x80B633E8u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(31) + 944;
    R(3) = R(30) + 328;
    LFS(1, R(4) + 104);
    LFS(0, R(4) + 100);
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 1);
    LFS(1, R(4) + 112);
    LFS(0, R(4) + 108);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 1);
    BL(0x80B63414u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(29) + 12;
    R(6) = R(29) + 0;
    R(7) = R(29) + 24;
    BL(0x80B6342Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 0;
    R(3) = R(29) + 124;
    R(4) = R(31) + 824;
    gm_set_u32(R(30) + 2800, R(3));
    R(3) = 1;
    gm_set_u32(R(30) + 3692, R(4));
    gm_set_u32(R(30) + 2772, R(0));
    gm_set_u32(R(30) + 2768, R(0));
}

/* 0x80B63470: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540 (by use) */
static void ebr_createModel_3470(GM_CTX) {
    I2_FN(0x80B63470u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBR_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 1080;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 1096;
    R(3) = R(6) + 4;
    BL(0x80B634ACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1096;
    BL(0x80B634BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 36;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B634E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B634E8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1100;
    BL(0x80B634F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 32;
    R(5) = sp + 28;
    gm_set_u32(sp + 32, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B63514u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1108;
    BL(0x80B63520u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B63544u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6355Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B6356Cu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1116;
    BL(0x80B63578u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B6359Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B635A4u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1128;
    BL(0x80B635B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B635D0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B635F0: daEnBossRoy_c::execute (vtable 0x80B86360 + 0x20) */
static void ebr_execute(GM_CTX) {
    I2_FN(0x80B635F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B63618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3732);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 3732, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80B63638u, hle_fn_4_47300);
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B63644u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B63660: daEnBossRoy_c::deleteReady (vtable 0x80B86360 + 0x38) */
static void ebr_deleteReady(GM_CTX) {
    hle_fn_4_47300(ctx, base); return;
}

/* 0x80B63670: daEnBossRoy_c::doDelete (vtable 0x80B86360 + 0x14) */
static void ebr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B63680: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebr_calcModel_3680(GM_CTX) {
    I2_FN(0x80B63680u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBR_RO_55C8);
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
    BL(0x80B636E0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B636F4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B63708u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 204);
    R(3) = sp + 88;
    LFS(2, R(31) + 208);
    FU(3) = FU(1);
    BL(0x80B6371Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B6372Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B63740u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 204);
    R(3) = sp + 40;
    LFS(2, R(31) + 228);
    FU(3) = FU(1);
    BL(0x80B63754u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B63764u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B63778u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B63784u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B63790u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B6379Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B637C0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebr_calcModel_37c0(GM_CTX) {
    I2_FN(0x80B637C0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBR_RO_55C8);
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
    BL(0x80B63820u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B63834u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B63848u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 204);
    R(3) = sp + 88;
    LFS(2, R(31) + 232);
    FU(3) = FU(1);
    BL(0x80B6385Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B6386Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B63880u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 204);
    R(3) = sp + 40;
    LFS(2, R(31) + 236);
    FU(3) = FU(1);
    BL(0x80B63894u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B638A4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B638B8u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B638C4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B638D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B638DCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B63900: not read further (by use): no calls */
static void ebr_63900(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B63910: not read further (by use): no calls */
static void ebr_63910(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B63920: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebr_63920(GM_CTX) {
    I2_FN(0x80B63920u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B63944u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B63954u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B63960u, hle_fn_8016F130);
}

/* 0x80B63980: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void ebr_63980(GM_CTX) {
    I2_FN(0x80B63980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B6399Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B639ACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B639B8u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EBR_DATA_6218;
    LFS(1, sp + 8);
    LFS(2, R(3) + 104);
    LFS(0, R(3) + 100);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 112);
    LFS(0, R(3) + 108);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B63A20: not read further (by use): no calls; fields + 1876 */
static void ebr_63a20(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B80000u;
    LFS(0, F_1_6218);
    R(5) = R(4) + 25112;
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

/* 0x80B63AA0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1892 */
static void ebr_63aa0(GM_CTX) {
    I2_FN(0x80B63AA0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(0) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(0) | 0x100u;
    LFS(2, R(3) + AC_POS_X);
    R(3) = 262;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B63AE4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B63B10: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebr_63b10(GM_CTX) {
    I2_FN(0x80B63B10u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B63B34u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B63B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B63B60: not read further (by use): no calls */
static void ebr_63b60(GM_CTX) {
    R(3) = EBR_DATA_6218;
    LFS(1, R(3) + 48);
}

/* 0x80B63B70: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, Actor_GetVec3WithValuesAdded; fields + 1892, + 1904 */
static void ebr_63b70(GM_CTX) {
    I2_FN(0x80B63B70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B63B90u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1904);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        } else {
            BL(0x80B63BB4u, hle_search__7fBase_cFUi);
            NV_R(31, R(3));
        }
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80B63BCCu, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + 296);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B63BE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B63C00: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebr_63c00(GM_CTX) {
    R(8) = EBR_DATA_6218;
    R(4) = R(3);
    LFS(1, R(8) + 104);
    R(7) = EBR_RO_55C8;
    LFS(0, R(8) + 100);
    R(5) = R(7) + 12;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 0;
    R(7) = R(7) + 24;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 112);
    LFS(0, R(8) + 108);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B63C50: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebr_63c50(GM_CTX) {
    R(8) = EBR_DATA_6218;
    R(4) = R(3);
    LFS(1, R(8) + 120);
    R(7) = EBR_RO_55C8;
    LFS(0, R(8) + 116);
    R(5) = R(7) + 48;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 36;
    R(7) = R(7) + 72;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 128);
    LFS(0, R(8) + 124);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B63CA0: not read further (by use): calls getPlayer__9daPyMng_cFi, isFoot__5dBc_cFv, stunPlayer; fields + 841 */
static void ebr_63ca0(GM_CTX) {
    I2_FN(0x80B63CA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(28, R(25));
    NV_R(26, 0);
    NV_R(30, EBR_DATA_6218);
    NV_R(29, 0);
    NV_R(31, 1);
    for (;;) {
        gm_set_u32(R(28) + 3736, R(29));
        R(3) = R(26);
        BL(0x80B63CDCu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x80B63CF0u, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u8(R(27) + 841);
                R(0) = gm_u8(R(25) + 841);
                if (CMPU(R(3), R(0)) == 0) {
                    R(3) = R(27);
                    R(4) = 1;
                    BL(0x80B63D14u, hle_stunPlayer);
                    R(0) = (int16_t)ld16(base, (R(30) + 52));
                    gm_set_u32(R(25) + 3732, R(0));
                    gm_set_u32(R(28) + 3736, R(31));
                }
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80B63D50: not read further (by use): calls getPlayer__9daPyMng_cFi, unstunPlayer; fields + 3736 */
static void ebr_63d50(GM_CTX) {
    I2_FN(0x80B63D50u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x80B63D74u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 3736);
            if (CMPS(R(0), 0) != 0) {
                BL(0x80B63D8Cu, hle_unstunPlayer);
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80B63DC0: not read further (by use): no calls; fields + 1528 */
static void ebr_63dc0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 3) > 0) {
        R(3) = EBR_DATA_6218;
        R(3) = (int16_t)ld16(base, (R(3) + 42));
        return;
    }
    R(3) = EBR_DATA_6218;
    R(3) = (int16_t)ld16(base, (R(3) + 44));
}

/* 0x80B63DF0: not read further (by use): no calls */
static void ebr_63df0(GM_CTX) {
    R(3) = EBR_DATA_6218;
    R(3) = (int16_t)ld16(base, (R(3) + 40));
}

/* 0x80B63E00: not read further (by use): no calls */
static void ebr_63e00(GM_CTX) {
    R(3) = EBR_DATA_6218;
    LFS(1, R(3) + 72);
}

/* 0x80B63E10: not read further (by use): no calls */
static void ebr_63e10(GM_CTX) {
    R(4) = EBR_DATA_6218;
    LFS(0, R(4) + 76);
    STFS(R(3) + 2764, 0);
}

/* 0x80B63E30: not read further (by use): no calls; fields + 1528 */
static void ebr_63e30(GM_CTX) {
    I2_FN(0x80B63E30u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B63E60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B63E7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBR_DATA_6218;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBR_DATA_6218;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B63ED0: not read further (by use): no calls */
static void ebr_63ed0(GM_CTX) {
    R(4) = EBR_DATA_6218;
    LFS(0, R(4) + 56);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 60);
    STFS(R(3) + FB_PARAM, 0);
    LFS(0, R(4) + 64);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B63F00: not read further (by use): no calls */
static void ebr_63f00(GM_CTX) {
    R(3) = EBR_DATA_6218;
    R(3) = (int16_t)ld16(base, (R(3) + 68));
}

/* 0x80B63F10: not read further (by use): no calls */
static void ebr_63f10(GM_CTX) {
    R(3) = EBR_DATA_6218;
    R(3) = (int16_t)ld16(base, (R(3) + 80));
}

/* 0x80B63F20: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebr_setAnim_3f20(GM_CTX) {
    I2_FN(0x80B63F20u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_62E0;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B63F44u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B63F60u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B63F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B63F90: not read further (by use): no calls; fields + 916, + 1348 */
static void ebr_63f90(GM_CTX) {
    I2_FN(0x80B63F90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B63FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBR_SID_BIGJUMP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B63FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1287;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B63FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1285;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6401Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B64030: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebr_64030(GM_CTX) {
    I2_FN(0x80B64030u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1322;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6407Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1321;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6409Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B640B0: not read further (by use): no calls; fields + 96 */
static void ebr_640b0(GM_CTX) {
    I2_FN(0x80B640B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B640D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    STFS(R(31) + AC_ACCEL_Y, 1);
    R(3) = R(31);
    gm_set_u32(R(31) + 2120, R(0));
    R(4) = D_80358204;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B640FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B64110: not read further (by use): calls fn_800AB7C0; fields + 96, + 916 */
static void ebr_64110(GM_CTX) {
    I2_FN(0x80B64110u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B64138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803585C4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1204);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B64174u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        STFS(R(31) + AC_ACCEL_Y, 1);
        R(3) = R(31);
        gm_set_u32(R(31) + 2120, R(0));
        R(4) = D_80358204;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6419Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80B641A8u, fn_800AB7C0);
    }
}

/* 0x80B641C0: not read further (by use): no calls; fields + 840 */
static void ebr_641c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = EBR_RO_55C8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(5) + 256);
    R(4) = R(5) + 248;
    LFS(0, R(5) + 260);
    LFS(2, R(4) + R(0));
    STFS(R(3) + 1976, 2);
    STFS(R(3) + 1980, 1);
    STFS(R(3) + 1984, 0);
    STFS(R(3) + 1988, 1);
}

/* 0x80B64200: not read further (by use): calls fn_800ABDB0; fields + 1348 */
static void ebr_64200(GM_CTX) {
    I2_FN(0x80B64200u);
    NV_R(31, R(3));
    BL(0x80B64218u, fn_800ABDB0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1115;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64234u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B64250: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebr_thunk_64250(GM_CTX) {
    fn_800ABF20(ctx, base); return;
}

/* 0x80B64260: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA150, fn_800AA620, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540 */
static void ebr_64260(GM_CTX) {
    I2_FN(0x80B64260u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(31) + AC_SPEED_Y);
    R(3) = R(31);
    BL(0x80B6429Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B642A4u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B642B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B642C0u, fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B642CCu, fn_800AA620);
    R(3) = R(31) + 492;
    BL(0x80B642D4u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = 0x80B70000u;
    LFS(1, F_0_5694);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + AC_SPEED_Y);
        if (wm_fle(GM_PASS, 0, 1)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBR_SID_AIRSPIN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B64310u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B64330: not read further (by use): no calls; fields + 1280 */
static void ebr_64330(GM_CTX) {
    R(4) = 0x80B70000u;
    R(0) = 10;
    LFS(0, F_0_5694);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B64350: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64350(GM_CTX) {
    return;
}

/* 0x80B64360: not read further (by use): no calls; fields + 96, + 256, + 1280 */
static void ebr_64360(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) + 6544;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBR_SID_AIRWAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B64398: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64398(GM_CTX) {
    return;
}

/* 0x80B643A0: not read further (by use): no calls; fields + 1280 */
static void ebr_643a0(GM_CTX) {
    R(0) = 5;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B643B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_643b0(GM_CTX) {
    return;
}

/* 0x80B643C0: not read further (by use): no calls; fields + 96, + 1280 */
static void ebr_643c0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBR_SID_QUAKEFALL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B643E4: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_643e4(GM_CTX) {
    return;
}

/* 0x80B643F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebr_setAnim_43f0(GM_CTX) {
    I2_FN(0x80B643F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_62EC;
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B64420u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B64438u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 204);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B64448u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 200);
    R(3) = R(30) + 1604;
    BL(0x80B64454u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(2, R(31) + 204);
    LFS(1, R(31) + 264);
    LFS(0, R(31) + 268);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B64490: not read further (by use): no calls; fields + 96 */
static void ebr_64490(GM_CTX) {
    I2_FN(0x80B64490u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B644B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    STFS(R(31) + AC_ACCEL_Y, 1);
    LFS(0, F_M4_56D8);
    STFS(R(31) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B644E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 172, + 176, + 180, + 1540, + 4028 */
static void ebr_644e0(GM_CTX) {
    I2_FN(0x80B644E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64510u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64518u, hle_doSpriteMovement);
    LFS(0, R(31) + AC_POS_Z);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 4028;
    LFS(2, R(31) + AC_POS_X);
    R(4) = EBR_DATA_62F8;
    STFS(sp + 8, 2);
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    R(8) = 0;
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(31) + 4028);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6455Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B64564u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBR_SID_QUAKE;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B64594u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B645B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, ebr_63ca0 ..; fields + 172, + 176, + 180, + 1280, + 1348 (by use) */
static void ebr_setAnim_45b0(GM_CTX) {
    I2_FN(0x80B645B0u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_6304;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B645D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B645F0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_5694);
    R(4) = R(30) + 1604;
    BL(0x80B64604u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1_5690);
    BL(0x80B64614u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 22164);
    R(3) = 0x80430000u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = 0;
    R(5) = 1;
    R(6) = 0;
    STFS(R(30) + AC_SPEED_Y, 0);
    R(7) = 0;
    STFS(R(30) + AC_SPEED_Z, 0);
    R(3) = gm_u32(R(3) - 24568);
    BL(0x80B64640u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
    R(3) = R(30);
    BL(0x80B64648u, hle_fn_4_47250);
    LFS(2, R(30) + AC_POS_Z);
    LFS(1, R(30) + AC_POS_Y);
    R(3) = EBR_DATA_AB64;
    LFS(0, R(30) + AC_POS_X);
    R(5) = sp + 12;
    STFS(sp + 12, 0);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    BL(0x80B6467Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1290;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1117;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B646B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = EBR_DATA_6218;
    R(0) = ld16(base, (R(3) + 54));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B646E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_646e0(GM_CTX) {
    return;
}

/* 0x80B646F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1280, + 1540 */
static void ebr_646f0(GM_CTX) {
    I2_FN(0x80B646F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64718u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64720u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64728u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B64730u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358284;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6476Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B64780: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 840 (by use) */
static void ebr_setAnim_4780(GM_CTX) {
    I2_FN(0x80B64780u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_6314;
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B647B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B647C8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 204);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B647D8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 200);
    R(3) = R(30) + 1604;
    BL(0x80B647E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64800u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 204);
    R(3) = R(30);
    LFS(1, R(31) + 260);
    R(4) = R(30) + AC_POS_X;
    LFS(0, R(31) + 276);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 0);
    BL(0x80B64828u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64840u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(30) + 1940, R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64878u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B64890: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64890(GM_CTX) {
    return;
}

/* 0x80B648A0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540 */
static void ebr_648a0(GM_CTX) {
    I2_FN(0x80B648A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B648C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B648D0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B648D8u, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_2_5_56E0);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBR_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6490Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B64920: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1888 (by use) */
static void ebr_setAnim_4920(GM_CTX) {
    I2_FN(0x80B64920u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 4);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B6494Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B64964u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0_5694);
        R(4) = R(31) + 1604;
        BL(0x80B64978u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_5690);
        BL(0x80B64988u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1404);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6499Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B649B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_649b0(GM_CTX) {
    return;
}

/* 0x80B649C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebr_649c0(GM_CTX) {
    I2_FN(0x80B649C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B649E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1500);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B649FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64A04u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64A0Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1404);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B64A28u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B64A44u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBR_SID_DEMOAWAKE_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B64A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B64A80: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebr_setAnim_4a80(GM_CTX) {
    I2_FN(0x80B64A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 8);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B64AACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B64AC4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0_5694);
        R(4) = R(31) + 1604;
        BL(0x80B64AD8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_5690);
        BL(0x80B64AE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B64B00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64b00(GM_CTX) {
    return;
}

/* 0x80B64B10: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebr_64b10(GM_CTX) {
    I2_FN(0x80B64B10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64B38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64B40u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64B48u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B64B50u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B64B80: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1888 (by use) */
static void ebr_setAnim_4b80(GM_CTX) {
    I2_FN(0x80B64B80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B64BACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B64BC4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0_5694);
        R(4) = R(31) + 1604;
        BL(0x80B64BD8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_5690);
        BL(0x80B64BE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1408);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B64C10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64c10(GM_CTX) {
    return;
}

/* 0x80B64C20: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebr_64c20(GM_CTX) {
    I2_FN(0x80B64C20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1504);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1368);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1408);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64C84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64C8Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64C94u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B64C9Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B64CB8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBR_SID_DEMOIKAKU_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B64CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B64CF0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebr_setAnim_4cf0(GM_CTX) {
    I2_FN(0x80B64CF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 16);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B64D28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B64D40u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 204);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B64D50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 200);
        R(3) = R(30) + 1604;
        BL(0x80B64D5Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    LFS(0, R(31) + 276);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80B64D80: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_64d80(GM_CTX) {
    return;
}

/* 0x80B64D90: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebr_64d90(GM_CTX) {
    I2_FN(0x80B64D90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B64DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B64DC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B64DC8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B64DD0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B64E00: not read further (by use): no calls */
static void ebr_64e00(GM_CTX) {
    R(3) = EBR_DATA_6218;
    LFS(1, R(3) + 84);
}

/* 0x80B64E10: not read further (by use): no calls */
static void ebr_64e10(GM_CTX) {
    R(3) = EBR_DATA_6218;
    LFS(1, R(3) + 88);
}

/* 0x80B64E20: not read further (by use): calls fn_800AD9D0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0; fields + 96, + 172, + 284, + 840, + 1280, + 3708, + 3712, + 3716 */
static void ebr_64e20(GM_CTX) {
    I2_FN(0x80B64E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B64E40u, fn_800AD9D0);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B64E4Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    BL(0x80B64E54u, fn_800B30C0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1572);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 3708, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1568);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(0, F(31) + F(1));
    R(3) = R(31);
    STFS(R(31) + 3724, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1572);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(3) = R(31);
    STFS(R(31) + 3712, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1568);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B64EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    FS(0, F(31) - F(1));
    R(3) = gm_u8(R(3) + R(8));
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = 0x43300000u;
    R(7) = 0x80B70000u;
    R(3) = (int8_t)R(3);
    R(6) = R(3) ^ 0x80000000u;
    STFS(R(31) + 3728, 0);
    R(4) = R(31) + R(0);
    { uint32_t ea_ = (R(7) + 22248); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(6));
    R(3) = 0x80B70000u;
    LFS(2, R(4) + 3724);
    gm_set_u32(sp + 8, R(5));
    LFS(1, R(31) + AC_POS_X);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(2) - F(1));
    FS(3, F(0) - F(3));
    LFS(0, R(3) + 22164);
    FS(1, F(3) * F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = R(8) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(0, F_0_1_56E4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, F_0_5694);
    R(3) = R(31) + R(0);
    LFS(1, R(3) + 3708);
    STFS(R(31) + AC_SPEED_MAX_X, 1);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_ACCEL_F, 0);
    LFS(0, R(31) + 3724);
    STFS(R(31) + 3716, 0);
    LFS(3, R(31) + 3708);
    for (;;) {
        LFS(0, R(31) + 3708);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3716);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3716, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3716);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3716, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    LFS(0, R(31) + 3728);
    STFS(R(31) + 3720, 0);
    LFS(3, R(31) + 3712);
    for (;;) {
        LFS(0, R(31) + 3712);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3720);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3720, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3720);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3720, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(0) = 1;
    R(3) = EBR_DATA_6218;
    R(3) = ld16(base, (R(3) + 96));
    st16(base, (R(31) + 1280), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B65050: a tail call to dGeomEnable (no StateID or vtable here refers to it) (by use) */
static void ebr_thunk_65050(GM_CTX) {
    dGeomEnable_800ADAF0(ctx, base); return;
}

/* 0x80B65060: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl ..; fields + 96, + 172, + 232, + 258, + 840, + 864, + 1280, + 2752 */
static void ebr_65060(GM_CTX) {
    I2_FN(0x80B65060u);
    NV_R(31, R(3));
    BL(0x80B65078u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B65080u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B65088u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B65090u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B650B0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B650BCu, checkHead__5dBc_cFUl_8006EF40);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B650E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B650F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = EBR_RO_56F0;
            R(3) = R(31) + AC_ANGLE_Z;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 128;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B651C8u, hle_SmoothRotation__FPsss);
            R(0) = gm_u8(R(31) + 840);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80B70000u;
                LFS(1, R(31) + AC_SPEED_X);
                LFS(0, F_0_5694);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    return;
                }
                R(3) = R(0) ^ 0x1u;
                R(0) = 1;
                gm_set_u8(R(31) + 840, (uint8_t)R(3));
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            R(3) = 0x80B70000u;
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, F_0_5694);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                return;
            }
            R(3) = R(0) ^ 0x1u;
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBR_SID_SHELLATK_ED;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B65240u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B65138u, hle_SmoothRotation__FPsss);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_10 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3716);
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_10 = 1;
        }
        if (!skip_10) {
            LFS(0, R(31) + 3712);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3720);
        if (wm_fle(GM_PASS, 1, 0)) {
            LFS(0, R(31) + 3708);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
        }
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 3;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B65260: not read further (by use): no calls; fields + 840 */
static void ebr_65260(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 3708);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80B65280: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65280(GM_CTX) {
    return;
}

/* 0x80B65290: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, SmoothRotation__FPsss; fields + 96, + 232, + 258, + 840, + 2752 */
static void ebr_65290(GM_CTX) {
    I2_FN(0x80B65290u);
    NV_R(31, R(3));
    BL(0x80B652A8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B652B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B652B8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B652CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B652D4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    R(3) = R(4) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2752), R(0));
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B65320u, hle_SmoothRotation__FPsss);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_X);
    R(4) = EBR_DATA_6218;
    LFS(0, F_0_5694);
    LFS(2, R(4) + 92);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B65364u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80B6539Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B653B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebr_setAnim_53b0(GM_CTX) {
    I2_FN(0x80B653B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(0) = 0x43300000u;
    R(4) = EBR_DATA_6218;
    { uint32_t ea_ = (R(5) + 22248); FU(1) = ld64(base, ea_); }
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    R(6) = (int16_t)ld16(base, (R(4) + 132));
    gm_set_u32(sp + 16, R(0));
    R(4) = EBR_DATA_631C;
    R(0) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80B65408u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B65420u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1604;
    BL(0x80B65430u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_5690);
    BL(0x80B65440u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80B65460: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65460(GM_CTX) {
    return;
}

/* 0x80B65470: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1540 */
static void ebr_65470(GM_CTX) {
    I2_FN(0x80B65470u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B65498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B654A0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B654A8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B654B0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBR_SID_DEMOFALLED;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B654E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B65500: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1348 (by use) */
static void ebr_setAnim_5500(GM_CTX) {
    I2_FN(0x80B65500u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_632C;
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B65530u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B65548u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 204);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B65558u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 200);
    R(3) = R(30) + 1604;
    BL(0x80B65564u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 204);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    LFS(1, R(31) + 200);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6558Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1325;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B655A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B655D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 300);
    R(0) = 1;
    STFS(R(30) + AC_POS_Z, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B65600: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65600(GM_CTX) {
    return;
}

/* 0x80B65610: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1540 */
static void ebr_65610(GM_CTX) {
    I2_FN(0x80B65610u);
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65654u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B6565Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B65664u, hle_doSpriteMovement);
    LFS(1, R(31) + 304);
    R(3) = R(30) + 1604;
    BL(0x80B65670u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 200);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B65690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1326;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B656ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 308);
        R(3) = R(30) + 1604;
        BL(0x80B656BCu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 200);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B656DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1327;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B656F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B65700u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 204);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B65730u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B65740u, fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B657A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 288, + 900 (by use) */
static void ebr_setAnim_57a0(GM_CTX) {
    I2_FN(0x80B657A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBR_DATA_633C;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B657C8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B657E0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_5694);
    R(4) = R(30) + 1604;
    BL(0x80B657F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1_5690);
    BL(0x80B65804u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(30) + AC_PROPERTIES);
    R(3) = R(30);
    LFS(0, R(31) + 22164);
    R(0) = gm_u32(R(30) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(0) = R(0) | 0x3u;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + AC_PROPERTIES, R(4));
    gm_set_u32(R(30) + 900, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65840u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B65860: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65860(GM_CTX) {
    return;
}

/* 0x80B65870: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1540 */
static void ebr_65870(GM_CTX) {
    I2_FN(0x80B65870u);
    NV_R(31, EBR_RO_55C8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B658A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B658ACu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B658B4u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B658BCu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 204);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B658D4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBR_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B658F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_11 = 1;
    }
    if (!skip_11) {
        LFS(1, R(31) + 312);
        R(3) = R(30) + 1604;
        BL(0x80B65908u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1328;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B6592Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_11 = 1;
        }
        if (!skip_11) {
            LFS(1, R(31) + 316);
            R(3) = R(30) + 1604;
            BL(0x80B6593Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1329;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B65960u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65974u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B65990: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void ebr_setAnim_5990(GM_CTX) {
    I2_FN(0x80B65990u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B659BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B659D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8_5708);
        R(4) = R(31) + 1604;
        BL(0x80B659E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B659F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_5694);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B65A30: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65a30(GM_CTX) {
    return;
}

/* 0x80B65A40: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebr_65a40(GM_CTX) {
    I2_FN(0x80B65A40u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B65A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B65A74u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B65A7Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B65A84u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5694);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B65ABCu, fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B65AC8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBR_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B65AF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B65B10: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1876, + 2112, + 2116 (by use) */
static void ebr_setAnim_5b10(GM_CTX) {
    I2_FN(0x80B65B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBR_RO_55C8);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1536;
        R(4) = EBR_DATA_634C;
        BL(0x80B65B5Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B65B74u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 204);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B65B84u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 200);
        R(3) = R(29) + 1604;
        BL(0x80B65B90u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B65B94u, fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B65BA0u, fn_800B30C0);
    LFS(0, R(29) + 2116);
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 200);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 204);
    LFS(1, R(31) + 376);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 380);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
            skip_12 = 1;
        }
    }
    if (!skip_12) {
        LFS(0, R(31) + 380);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 384);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
                skip_12 = 1;
            }
        }
        if (!skip_12) {
            LFS(0, R(31) + 384);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 388);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 2);
                    skip_12 = 1;
                }
            }
            if (!skip_12) {
                NV_R(30, 3);
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 360;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 344;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 328;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 204);
    R(3) = R(29) + 1348;
    st16(base, (R(29) + 1280), R(0));
    R(4) = 1330;
    R(5) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B65CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B65D00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebr_noop_65d00(GM_CTX) {
    return;
}

/* 0x80B65D10: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebr_65d10(GM_CTX) {
    I2_FN(0x80B65D10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B65D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B65D48u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B65D50u, hle_doSpriteMovement);
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B65D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_48_56FC);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B65DD0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebr_65dd0(GM_CTX) {
    I2_FN(0x80B65DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B65DFCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBR_DATA_6354;
    BL(0x80B65E20u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 22248); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B65E68u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B65E80u, hle_fn_80241AA0);
    }
}

/* 0x80B65EA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebr_sinit(GM_CTX) {
    I2_FN(0x80B65EA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 720;
    NV_R(28, EBR_BSS_DA48);
    R(0) = gm_u8(R(28) + 1088);
    NV_R(27, EBR_RO_55C8);
    LFS(4, R(27) + 200);
    NV_R(29, EBR_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(3, R(27) + 408);
    NV_R(26, R(29) + 80);
    LFS(2, R(27) + 260);
    LFS(1, R(27) + 412);
    NV_R(25, 1126);
    LFS(0, R(27) + 416);
    R(11) = R(29) + 824;
    R(10) = 1097;
    R(12) = 1127;
    R(9) = 1128;
    R(8) = 1129;
    R(7) = 1114;
    R(6) = 1116;
    R(5) = 1121;
    R(4) = 1122;
    R(3) = 1123;
    R(0) = 1124;
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(26) + 20, 4);
    STFS(R(26) + 24, 3);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(26) + 28, 4);
    STFS(R(26) + 32, 2);
    STFS(sp + 48, 4);
    STFS(sp + 52, 1);
    STFS(R(26) + 36, 4);
    STFS(R(26) + 40, 1);
    STFS(sp + 40, 4);
    STFS(sp + 44, 0);
    STFS(R(26) + 44, 4);
    STFS(R(26) + 48, 0);
    gm_set_u32(R(29) + 824, R(25));
    gm_set_u32(R(11) + 8, R(12));
    gm_set_u32(R(11) + 16, R(10));
    gm_set_u32(R(11) + 24, R(9));
    gm_set_u32(R(11) + 32, R(10));
    gm_set_u32(R(11) + 40, R(8));
    gm_set_u32(R(11) + 48, R(7));
    gm_set_u32(R(11) + 56, R(6));
    gm_set_u32(R(11) + 64, R(5));
    gm_set_u32(R(11) + 72, R(4));
    gm_set_u32(R(11) + 80, R(10));
    gm_set_u32(R(11) + 88, R(3));
    gm_set_u32(R(11) + 96, R(0));
    gm_set_u32(R(11) + 104, R(10));
    gm_set_u32(R(11) + 112, R(10));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(27) + 424);
        R(3) = R(29) + 944;
        LFS(4, R(27) + 204);
        R(0) = 1;
        LFS(3, R(27) + 420);
        LFS(2, R(27) + 392);
        LFS(0, R(27) + 428);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 100, 4);
        STFS(R(3) + 104, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 108, 2);
        STFS(R(3) + 112, 1);
        STFS(sp + 16, 4);
        STFS(sp + 20, 1);
        STFS(R(3) + 116, 4);
        STFS(R(3) + 120, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(R(3) + 124, 0);
        STFS(R(3) + 128, 1);
        gm_set_u8(R(28) + 1088, (uint8_t)R(0));
    }
    R(5) = R(29) + 3256;
    R(4) = R(29) + 3268;
    R(3) = R(29) + 3280;
    R(11) = gm_u32(R(29) + 3256);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 3868);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3268);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3280);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 648, R(11));
    gm_set_u32(sp + 652, R(10));
    gm_set_u32(sp + 656, R(9));
    gm_set_u32(sp + 660, R(8));
    gm_set_u32(sp + 664, R(7));
    gm_set_u32(sp + 668, R(6));
    gm_set_u32(sp + 672, R(5));
    gm_set_u32(sp + 676, R(4));
    gm_set_u32(sp + 680, R(0));
    BL(0x80B66058u, hle_fn_4_467F0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80B66068u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 672));
    R(12) = gm_u32(sp + 676);
    R(11) = gm_u32(sp + 680);
    NV_R(30, EBR_DATA_6FE4);
    R(10) = gm_u32(sp + 660);
    NV_R(31, 0x80B60000u);
    R(9) = gm_u32(sp + 664);
    R(4) = R(31) + 28176;
    R(8) = gm_u32(sp + 668);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 648);
    R(6) = gm_u32(sp + 652);
    R(0) = gm_u32(sp + 656);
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
    BL(0x80B660D4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3292;
    R(4) = R(29) + 3304;
    R(3) = R(29) + 3316;
    R(11) = gm_u32(R(29) + 3292);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3900);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3304);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3316);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 612, R(11));
    gm_set_u32(sp + 616, R(10));
    gm_set_u32(sp + 620, R(9));
    gm_set_u32(sp + 624, R(8));
    gm_set_u32(sp + 628, R(7));
    gm_set_u32(sp + 632, R(6));
    gm_set_u32(sp + 636, R(5));
    gm_set_u32(sp + 640, R(4));
    gm_set_u32(sp + 644, R(0));
    BL(0x80B66130u, hle_fn_4_46800);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B66140u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 636));
    R(12) = gm_u32(sp + 640);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 644);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 624);
    R(9) = gm_u32(sp + 628);
    R(8) = gm_u32(sp + 632);
    R(7) = gm_u32(sp + 612);
    R(6) = gm_u32(sp + 616);
    R(0) = gm_u32(sp + 620);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B661A0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3328;
    R(4) = R(29) + 3340;
    R(3) = R(29) + 3352;
    R(11) = gm_u32(R(29) + 3328);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3932);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3340);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3352);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 576, R(11));
    gm_set_u32(sp + 580, R(10));
    gm_set_u32(sp + 584, R(9));
    gm_set_u32(sp + 588, R(8));
    gm_set_u32(sp + 592, R(7));
    gm_set_u32(sp + 596, R(6));
    gm_set_u32(sp + 600, R(5));
    gm_set_u32(sp + 604, R(4));
    gm_set_u32(sp + 608, R(0));
    BL(0x80B661FCu, hle_fn_4_46810);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B6620Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 600));
    R(12) = gm_u32(sp + 604);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 608);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 588);
    R(9) = gm_u32(sp + 592);
    R(8) = gm_u32(sp + 596);
    R(7) = gm_u32(sp + 576);
    R(6) = gm_u32(sp + 580);
    R(0) = gm_u32(sp + 584);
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
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6626Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3364;
    R(4) = R(29) + 3376;
    R(3) = R(29) + 3388;
    R(11) = gm_u32(R(29) + 3364);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3968);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3376);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3388);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 540, R(11));
    gm_set_u32(sp + 544, R(10));
    gm_set_u32(sp + 548, R(9));
    gm_set_u32(sp + 552, R(8));
    gm_set_u32(sp + 556, R(7));
    gm_set_u32(sp + 560, R(6));
    gm_set_u32(sp + 564, R(5));
    gm_set_u32(sp + 568, R(4));
    gm_set_u32(sp + 572, R(0));
    BL(0x80B662C8u, hle_fn_4_46820);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B662D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 564));
    R(12) = gm_u32(sp + 568);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 572);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 552);
    R(9) = gm_u32(sp + 556);
    R(8) = gm_u32(sp + 560);
    R(7) = gm_u32(sp + 540);
    R(6) = gm_u32(sp + 544);
    R(0) = gm_u32(sp + 548);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66338u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3400;
    R(4) = R(29) + 3412;
    R(3) = R(29) + 3424;
    R(11) = gm_u32(R(29) + 3400);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4000);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3412);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3424);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 504, R(11));
    gm_set_u32(sp + 508, R(10));
    gm_set_u32(sp + 512, R(9));
    gm_set_u32(sp + 516, R(8));
    gm_set_u32(sp + 520, R(7));
    gm_set_u32(sp + 524, R(6));
    gm_set_u32(sp + 528, R(5));
    gm_set_u32(sp + 532, R(4));
    gm_set_u32(sp + 536, R(0));
    BL(0x80B66394u, hle_fn_4_4A490);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B663A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 528));
    R(12) = gm_u32(sp + 532);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 536);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 516);
    R(9) = gm_u32(sp + 520);
    R(8) = gm_u32(sp + 524);
    R(7) = gm_u32(sp + 504);
    R(6) = gm_u32(sp + 508);
    R(0) = gm_u32(sp + 512);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66404u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3436;
    R(4) = R(29) + 3448;
    R(3) = R(29) + 3460;
    R(11) = gm_u32(R(29) + 3436);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4032);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3448);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3460);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 468, R(11));
    gm_set_u32(sp + 472, R(10));
    gm_set_u32(sp + 476, R(9));
    gm_set_u32(sp + 480, R(8));
    gm_set_u32(sp + 484, R(7));
    gm_set_u32(sp + 488, R(6));
    gm_set_u32(sp + 492, R(5));
    gm_set_u32(sp + 496, R(4));
    gm_set_u32(sp + 500, R(0));
    BL(0x80B66460u, hle_fn_4_4A480);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B66470u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 492));
    R(12) = gm_u32(sp + 496);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 500);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 480);
    R(9) = gm_u32(sp + 484);
    R(8) = gm_u32(sp + 488);
    R(7) = gm_u32(sp + 468);
    R(6) = gm_u32(sp + 472);
    R(0) = gm_u32(sp + 476);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B664D0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3472;
    R(4) = R(29) + 3484;
    R(3) = R(29) + 3496;
    R(11) = gm_u32(R(29) + 3472);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4064);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3484);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3496);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 432, R(11));
    gm_set_u32(sp + 436, R(10));
    gm_set_u32(sp + 440, R(9));
    gm_set_u32(sp + 444, R(8));
    gm_set_u32(sp + 448, R(7));
    gm_set_u32(sp + 452, R(6));
    gm_set_u32(sp + 456, R(5));
    gm_set_u32(sp + 460, R(4));
    gm_set_u32(sp + 464, R(0));
    BL(0x80B6652Cu, hle_fn_4_4A470);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B6653Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(25, gm_u32(sp + 456));
    R(12) = gm_u32(sp + 460);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 464);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 444);
    R(9) = gm_u32(sp + 448);
    R(8) = gm_u32(sp + 452);
    R(7) = gm_u32(sp + 432);
    R(6) = gm_u32(sp + 436);
    R(0) = gm_u32(sp + 440);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B6659Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3508;
    R(4) = R(29) + 3520;
    R(3) = R(29) + 3532;
    R(11) = gm_u32(R(29) + 3508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4100);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3532);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 396, R(11));
    gm_set_u32(sp + 400, R(10));
    gm_set_u32(sp + 404, R(9));
    gm_set_u32(sp + 408, R(8));
    gm_set_u32(sp + 412, R(7));
    gm_set_u32(sp + 416, R(6));
    gm_set_u32(sp + 420, R(5));
    gm_set_u32(sp + 424, R(4));
    gm_set_u32(sp + 428, R(0));
    BL(0x80B665F8u, hle_fn_4_4A460);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B66608u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(25, gm_u32(sp + 420));
    R(12) = gm_u32(sp + 424);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 428);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 408);
    R(9) = gm_u32(sp + 412);
    R(8) = gm_u32(sp + 416);
    R(7) = gm_u32(sp + 396);
    R(6) = gm_u32(sp + 400);
    R(0) = gm_u32(sp + 404);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B66668u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3544;
    R(4) = R(29) + 3556;
    R(3) = R(29) + 3568;
    R(11) = gm_u32(R(29) + 3544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4140);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3568);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 360, R(11));
    gm_set_u32(sp + 364, R(10));
    gm_set_u32(sp + 368, R(9));
    gm_set_u32(sp + 372, R(8));
    gm_set_u32(sp + 376, R(7));
    gm_set_u32(sp + 380, R(6));
    gm_set_u32(sp + 384, R(5));
    gm_set_u32(sp + 388, R(4));
    gm_set_u32(sp + 392, R(0));
    BL(0x80B666C4u, hle_fn_4_4A450);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B666D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(25, gm_u32(sp + 384));
    R(12) = gm_u32(sp + 388);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 392);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 372);
    R(9) = gm_u32(sp + 376);
    R(8) = gm_u32(sp + 380);
    R(7) = gm_u32(sp + 360);
    R(6) = gm_u32(sp + 364);
    R(0) = gm_u32(sp + 368);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B66734u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3580;
    R(4) = R(29) + 3592;
    R(3) = R(29) + 3604;
    R(11) = gm_u32(R(29) + 3580);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4176);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3592);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3604);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 324, R(11));
    gm_set_u32(sp + 328, R(10));
    gm_set_u32(sp + 332, R(9));
    gm_set_u32(sp + 336, R(8));
    gm_set_u32(sp + 340, R(7));
    gm_set_u32(sp + 344, R(6));
    gm_set_u32(sp + 348, R(5));
    gm_set_u32(sp + 352, R(4));
    gm_set_u32(sp + 356, R(0));
    BL(0x80B66790u, hle_fn_4_4A440);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80B667A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(25, gm_u32(sp + 348));
    R(12) = gm_u32(sp + 352);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 356);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 336);
    R(9) = gm_u32(sp + 340);
    R(8) = gm_u32(sp + 344);
    R(7) = gm_u32(sp + 324);
    R(6) = gm_u32(sp + 328);
    R(0) = gm_u32(sp + 332);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66800u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3616;
    R(4) = R(29) + 3628;
    R(3) = R(29) + 3640;
    R(11) = gm_u32(R(29) + 3616);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4216);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3628);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3640);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 288, R(11));
    gm_set_u32(sp + 292, R(10));
    gm_set_u32(sp + 296, R(9));
    gm_set_u32(sp + 300, R(8));
    gm_set_u32(sp + 304, R(7));
    gm_set_u32(sp + 308, R(6));
    gm_set_u32(sp + 312, R(5));
    gm_set_u32(sp + 316, R(4));
    gm_set_u32(sp + 320, R(0));
    BL(0x80B6685Cu, hle_fn_4_46830);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80B6686Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(25, gm_u32(sp + 312));
    R(12) = gm_u32(sp + 316);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 320);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 300);
    R(9) = gm_u32(sp + 304);
    R(8) = gm_u32(sp + 308);
    R(7) = gm_u32(sp + 288);
    R(6) = gm_u32(sp + 292);
    R(0) = gm_u32(sp + 296);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B668CCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3652;
    R(4) = R(29) + 3664;
    R(3) = R(29) + 3676;
    R(11) = gm_u32(R(29) + 3652);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4248);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3676);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 252, R(11));
    gm_set_u32(sp + 256, R(10));
    gm_set_u32(sp + 260, R(9));
    gm_set_u32(sp + 264, R(8));
    gm_set_u32(sp + 268, R(7));
    gm_set_u32(sp + 272, R(6));
    gm_set_u32(sp + 276, R(5));
    gm_set_u32(sp + 280, R(4));
    gm_set_u32(sp + 284, R(0));
    BL(0x80B66928u, hle_fn_4_46840);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 716;
    BL(0x80B66938u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 716;
    NV_R(25, gm_u32(sp + 276));
    R(12) = gm_u32(sp + 280);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 284);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 264);
    R(9) = gm_u32(sp + 268);
    R(8) = gm_u32(sp + 272);
    R(7) = gm_u32(sp + 252);
    R(6) = gm_u32(sp + 256);
    R(0) = gm_u32(sp + 260);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 716, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66998u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3688;
    R(4) = R(29) + 3700;
    R(3) = R(29) + 3712;
    R(11) = gm_u32(R(29) + 3688);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4284);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3700);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3712);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B669F4u, hle_fn_4_4A430);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 780;
    BL(0x80B66A04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 780;
    NV_R(25, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 248);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 228);
    R(9) = gm_u32(sp + 232);
    R(8) = gm_u32(sp + 236);
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 780, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66A64u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3724;
    R(4) = R(29) + 3736;
    R(3) = R(29) + 3748;
    R(11) = gm_u32(R(29) + 3724);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4328);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3736);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3748);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B66AC0u, hle_fn_4_46850);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 844;
    BL(0x80B66AD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 844;
    NV_R(25, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 212);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 844, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66B30u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3760;
    R(4) = R(29) + 3772;
    R(3) = R(29) + 3784;
    R(11) = gm_u32(R(29) + 3760);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4368);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3772);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3784);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B66B8Cu, hle_fn_4_46860);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 908;
    BL(0x80B66B9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 908;
    NV_R(26, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 176);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 908, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B66BFCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3796;
    R(4) = R(29) + 3808;
    R(3) = R(29) + 3820;
    R(11) = gm_u32(R(29) + 3796);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4408);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3808);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3820);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B66C58u, hle_fn_4_4A420);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 972;
    BL(0x80B66C68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 972;
    NV_R(27, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 972, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B66CC8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3832;
    R(4) = R(29) + 3844;
    R(3) = R(29) + 3856;
    R(11) = gm_u32(R(29) + 3832);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4440);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3844);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3856);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B66D24u, hle_fn_4_46870);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1036;
    BL(0x80B66D34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1036;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) + 28176;
    R(11) = gm_u32(sp + 104);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B66D94u, __register_global_object_80B1CAC0);
    R(11) = sp + 720;
}

/* 0x80B66E70: not read further (by use): no calls */
static void ebr_66e70(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B66E80: not read further (by use): no calls */
static void ebr_66e80(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B66E90: not read further (by use): no calls */
static void ebr_66e90(GM_CTX) {
    R(3) = D_803587C4;
}

/* 0x80B66EA0: not read further (by use): no calls */
static void ebr_66ea0(GM_CTX) {
    R(3) = D_80358784;
}

/* 0x80B66EB0: not read further (by use): no calls */
static void ebr_66eb0(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B66EC0: not read further (by use): no calls */
static void ebr_66ec0(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B66ED0: not read further (by use): no calls */
static void ebr_66ed0(GM_CTX) {
    R(3) = D_80358204;
}

/* 0x80B66EE0: not read further (by use): no calls */
static void ebr_66ee0(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B671D0: the profile's build (EN_BOSS_WENDY): new daEnBossWendy_c, its constructor inlined (the vtable 0x80B87594) */
static void ebw_build(GM_CTX) {
    I2_FN(0x80B671D0u);
    R(3) = 3992;
    BL(0x80B671ECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B671FCu, fn_800A88A0);
        R(4) = EBW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBW_DATA_B2E8;
        NV_R(30, R(31) + 3708);
        gm_set_u32(R(31) + 3700, R(3));
        R(3) = R(30);
        gm_set_u32(R(31) + 3704, R(31));
        BL(0x80B67224u, hle___ct__Q23EGG6EffectFv);
        R(3) = EBW_DATA_7298;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80B67250: not read further (by use): no calls */
static void ebw_67250(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B67260: not read further (by use): no calls */
static void ebw_67260(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B67270: not read further (by use): no calls */
static void ebw_67270(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B67280: not read further (by use): no calls */
static void ebw_67280(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B67290: not read further (by use): no calls */
static void ebw_67290(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B672A0: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 258 */
static void ebw_672a0(GM_CTX) {
    I2_FN(0x80B672A0u);
    NV_R(31, EBW_RO_5810);
    NV_R(30, EBW_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(29) + 3700;
    BL(0x80B672D8u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(5, R(31) + 196);
    R(3) = R(29);
    LFS(2, R(31) + 208);
    R(4) = R(29) + AC_POS_X;
    LFS(4, R(31) + 200);
    LFS(3, R(31) + 204);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(29) + AC_SCALE_X, 5);
    STFS(R(29) + AC_SCALE_Y, 5);
    STFS(R(29) + AC_SCALE_Z, 5);
    STFS(R(29) + 800, 4);
    STFS(R(29) + 804, 3);
    STFS(R(29) + 792, 2);
    STFS(R(29) + 796, 2);
    STFS(R(29) + 808, 1);
    STFS(R(29) + 812, 0);
    BL(0x80B67328u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(31) + 200);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(3, R(31) + 212);
    R(4) = D_8042C1A4;
    LFS(2, R(31) + 216);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    LFS(0, R(31) + 220);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    STFS(R(29) + 2112, 3);
    STFS(R(29) + 2116, 2);
    STFS(R(29) + 208, 1);
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 1);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 32;
    R(5) = R(30) + 72;
    R(7) = R(30) + 188;
    R(6) = R(30) + 288;
    R(0) = R(30) + 440;
    gm_set_u32(R(29) + 1872, R(3));
    R(4) = R(29);
    R(3) = R(29) + 328;
    gm_set_u32(R(29) + 1876, R(5));
    R(5) = R(31) + 84;
    gm_set_u32(R(29) + 1880, R(7));
    gm_set_u32(R(29) + 1884, R(6));
    gm_set_u32(R(29) + 1888, R(0));
    BL(0x80B673B0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30) + 936;
    R(3) = R(29) + 328;
    LFS(1, R(4) + 92);
    LFS(0, R(4) + 88);
    STFS(R(29) + 356, 0);
    STFS(R(29) + 360, 1);
    LFS(1, R(4) + 100);
    LFS(0, R(4) + 96);
    STFS(R(29) + 364, 0);
    STFS(R(29) + 368, 1);
    BL(0x80B673DCu, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(31) + 12;
    R(6) = R(31) + 0;
    R(7) = R(31) + 24;
    BL(0x80B673F4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 0;
    R(3) = R(31) + 120;
    R(4) = R(30) + 816;
    gm_set_u32(R(29) + 2800, R(3));
    R(3) = 1;
    gm_set_u32(R(29) + 3692, R(4));
    gm_set_u32(R(29) + 2772, R(0));
    gm_set_u32(R(29) + 2768, R(0));
}

/* 0x80B67430: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void ebw_createModel_7430(GM_CTX) {
    I2_FN(0x80B67430u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBW_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 1112;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 1128;
    R(3) = R(6) + 4;
    BL(0x80B6746Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1128;
    BL(0x80B6747Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B674A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B674A8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1136;
    BL(0x80B674B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B674D4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1144;
    BL(0x80B674E0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B67508u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B67528u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1152;
    BL(0x80B67534u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B67558u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67570u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B67580u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1160;
    BL(0x80B6758Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B675B0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B675B8u, fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1172;
    BL(0x80B675C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B675E4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B67600: daEnBossWendy_c::execute (vtable 0x80B87594 + 0x20) */
static void ebw_execute(GM_CTX) {
    I2_FN(0x80B67600u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B67628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B67634u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B67650: daEnBossWendy_c::deleteReady (vtable 0x80B87594 + 0x38) */
static void ebw_deleteReady(GM_CTX) {
    return;
}

/* 0x80B67660: daEnBossWendy_c::doDelete (vtable 0x80B87594 + 0x14) */
static void ebw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B67670: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebw_calcModel_7670(GM_CTX) {
    I2_FN(0x80B67670u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBW_RO_5810);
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
    BL(0x80B676D0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B676E4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B676F8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 200);
    R(3) = sp + 88;
    LFS(2, R(31) + 224);
    FU(3) = FU(1);
    BL(0x80B6770Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B6771Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B67730u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 200);
    R(3) = sp + 40;
    LFS(2, R(31) + 228);
    FU(3) = FU(1);
    BL(0x80B67744u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B67754u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B67768u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B67774u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B67780u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B6778Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B677B0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebw_calcModel_77b0(GM_CTX) {
    I2_FN(0x80B677B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBW_RO_5810);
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
    BL(0x80B67810u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B67824u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B67838u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 200);
    R(3) = sp + 88;
    LFS(2, R(31) + 232);
    FU(3) = FU(1);
    BL(0x80B6784Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B6785Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B67870u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 200);
    R(3) = sp + 40;
    LFS(2, R(31) + 236);
    FU(3) = FU(1);
    BL(0x80B67884u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B67894u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B678A8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B678B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B678C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B678CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B678F0: not read further (by use): no calls */
static void ebw_678f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B67900: not read further (by use): no calls */
static void ebw_67900(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B67910: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebw_67910(GM_CTX) {
    I2_FN(0x80B67910u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B67934u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 19;
    BL(0x80B67944u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B67950u, hle_fn_8016F130);
}

/* 0x80B67970: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebw_67970(GM_CTX) {
    I2_FN(0x80B67970u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B6798Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B6799Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B679A8u, hle_fn_8016F130);
}

/* 0x80B679C0: not read further (by use): no calls; fields + 1876 */
static void ebw_679c0(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B80000u;
    LFS(0, F_1_2);
    R(5) = R(4) + 29704;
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

/* 0x80B67A40: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void ebw_67a40(GM_CTX) {
    I2_FN(0x80B67A40u);
    R(4) = 0;
    NV_R(31, 0);
    NV_R(30, -1);
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = 263;
        BL(0x80B67A78u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1332);
            NV_R(29, R(29) + 1);
            if (CMPU(R(0), R(30)) < 0) {
                NV_R(30, R(0));
                NV_R(31, R(3));
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 50) < 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(29), 3) >= 0) {
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
        return;
    }
}

/* 0x80B67AE0: not read further (by use): calls fn_800A9090, getCurrentFrame__Q23m3d6banm_cFv; fields + 916 */
static void ebw_67ae0(GM_CTX) {
    I2_FN(0x80B67AE0u);
    NV_R(31, R(3));
    BL(0x80B67AF8u, fn_800A9090);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67B1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBW_BSS_DF1C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1604;
        BL(0x80B67B4Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80B70000u;
        LFS(0, F_15);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = 0x80B70000u;
            LFS(0, F_52);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x80B67B90: not read further (by use): calls ebw_67a40, fn_2_B7570, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 840 */
static void ebw_67b90(GM_CTX) {
    I2_FN(0x80B67B90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B67BA8u, hle_fn_4_4AFF0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B67BB4u, hle_fn_2_B7570);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 256;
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
    BL(0x80B67BFCu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B67C30: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebw_67c30(GM_CTX) {
    I2_FN(0x80B67C30u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B67C54u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1328, R(0));
    }
}

/* 0x80B67C80: not read further (by use): no calls */
static void ebw_67c80(GM_CTX) {
    R(3) = EBW_DATA_7408;
    LFS(1, R(3) + 48);
}

/* 0x80B67C90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_67c90(GM_CTX) {
    return;
}

/* 0x80B67CA0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebw_67ca0(GM_CTX) {
    R(8) = EBW_DATA_7408;
    R(4) = R(3);
    LFS(1, R(8) + 92);
    R(7) = EBW_RO_5810;
    LFS(0, R(8) + 88);
    R(5) = R(7) + 12;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 0;
    R(7) = R(7) + 24;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 100);
    LFS(0, R(8) + 96);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B67CF0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebw_67cf0(GM_CTX) {
    R(8) = EBW_DATA_7408;
    R(4) = R(3);
    LFS(1, R(8) + 108);
    R(7) = EBW_RO_5810;
    LFS(0, R(8) + 104);
    R(5) = R(7) + 48;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 36;
    R(7) = R(7) + 72;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 116);
    LFS(0, R(8) + 112);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80B67D40: not read further (by use): no calls; fields + 1528 */
static void ebw_67d40(GM_CTX) {
    I2_FN(0x80B67D40u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B67D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBW_DATA_7408;
        R(3) = (int16_t)ld16(base, (R(3) + 42));
    } else {
        R(3) = EBW_DATA_7408;
        R(3) = (int16_t)ld16(base, (R(3) + 44));
    }
}

/* 0x80B67DE0: not read further (by use): no calls */
static void ebw_67de0(GM_CTX) {
    R(3) = EBW_DATA_7408;
    R(3) = (int16_t)ld16(base, (R(3) + 40));
}

/* 0x80B67DF0: not read further (by use): no calls */
static void ebw_67df0(GM_CTX) {
    R(3) = EBW_DATA_7408;
    LFS(1, R(3) + 68);
}

/* 0x80B67E00: not read further (by use): no calls */
static void ebw_67e00(GM_CTX) {
    R(4) = EBW_DATA_7408;
    LFS(0, R(4) + 72);
    STFS(R(3) + 2764, 0);
}

/* 0x80B67E20: not read further (by use): no calls; fields + 1528 */
static void ebw_67e20(GM_CTX) {
    I2_FN(0x80B67E20u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B67E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B67E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBW_DATA_7408;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBW_DATA_7408;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B67EC0: not read further (by use): no calls */
static void ebw_67ec0(GM_CTX) {
    R(4) = EBW_DATA_7408;
    LFS(0, R(4) + 52);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 56);
    STFS(R(3) + FB_PARAM, 0);
    LFS(0, R(4) + 60);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B67EF0: not read further (by use): no calls */
static void ebw_67ef0(GM_CTX) {
    R(3) = EBW_DATA_7408;
    R(3) = (int16_t)ld16(base, (R(3) + 64));
}

/* 0x80B67F00: not read further (by use): no calls */
static void ebw_67f00(GM_CTX) {
    R(3) = EBW_DATA_7408;
    R(3) = (int16_t)ld16(base, (R(3) + 76));
}

/* 0x80B67F10: probably an effect created; calls hle_fn_800E7880, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 176, + 2800 (by use) */
static void ebw_effect_7f10(GM_CTX) {
    I2_FN(0x80B67F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2800);
    R(0) = gm_u32(R(4) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(4) = EBW_DATA_7408;
        R(3) = sp + 8;
        R(5) = gm_u32(R(4) + 132);
        R(4) = R(31) + 1540;
        R(6) = D_80377DC8;
        BL(0x80B67F54u, hle_fn_800E7880);
        LFS(1, sp + 12);
        LFS(0, R(31) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(sp + 12, 0);
        }
        R(3) = 0x80B70000u;
        R(5) = sp + 8;
        LFS(0, F_5500_5908);
        R(4) = 0;
        STFS(sp + 16, 0);
        R(6) = 0;
        R(7) = 0;
        R(3) = gm_u32(R(31) + 2800);
        R(3) = gm_u32(R(3) + 8);
        BL(0x80B67F90u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80B67FB0: probably an effect created; calls fn_800AA7F0, hle_fn_800E7880, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 176, + 2800 (by use) */
static void ebw_effect_7fb0(GM_CTX) {
    I2_FN(0x80B67FB0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80B67FCCu, fn_800AA7F0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 2800);
        NV_R(31, gm_u32(R(3) + 60));
    } else {
        R(3) = gm_u32(R(30) + 2800);
        NV_R(31, gm_u32(R(3) + 64));
    }
    if (CMPS(R(31), 0) != 0) {
        R(4) = EBW_DATA_7408;
        R(3) = sp + 8;
        R(5) = gm_u32(R(4) + 132);
        R(4) = R(30) + 1540;
        R(6) = D_80377DC8;
        BL(0x80B68010u, hle_fn_800E7880);
        LFS(1, sp + 12);
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(sp + 12, 0);
        }
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_5500_5908);
        R(5) = sp + 8;
        STFS(sp + 16, 0);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B68048u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80B68060: not read further (by use): calls fn_800A9EC0, hle_fn_800E7880; fields + 176, + 212 */
static void ebw_68060(GM_CTX) {
    I2_FN(0x80B68060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B68078u, fn_800A9EC0);
    R(4) = EBW_DATA_7408;
    R(3) = sp + 8;
    R(5) = gm_u32(R(4) + 132);
    R(4) = R(31) + 1540;
    R(6) = D_80377DC8;
    BL(0x80B68098u, hle_fn_800E7880);
    LFS(2, sp + 12);
    LFS(1, R(31) + 212);
    LFS(0, R(31) + AC_POS_Y);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 1);
    }
}

/* 0x80B680D0: not read further (by use): calls fn_800A9F70, ebw_681d0, hle_fn_800E7880; fields + 176, + 212 */
static void ebw_680d0(GM_CTX) {
    I2_FN(0x80B680D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B680E8u, fn_800A9F70);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B680F4u, hle_fn_4_4B780);
    R(4) = EBW_DATA_7408;
    R(3) = sp + 8;
    R(5) = gm_u32(R(4) + 132);
    R(4) = R(31) + 1540;
    R(6) = D_80377DC8;
    BL(0x80B68114u, hle_fn_800E7880);
    LFS(2, sp + 12);
    LFS(1, R(31) + 212);
    LFS(0, R(31) + AC_POS_Y);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 1);
    }
}

/* 0x80B68150: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv; fields + 1348, + 1520 */
static void ebw_68150(GM_CTX) {
    I2_FN(0x80B68150u);
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B6816Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80B70000u;
    LFS(0, F_24_58DC);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = 0x80B70000u;
        LFS(0, F_110);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(5) = (int16_t)ld16(base, (R(31) + 1520));
            R(4) = 1365;
            R(12) = gm_u32(R(12) + 52);
            R(6) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B681B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B681D0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, ebw_681d0 */
static void ebw_681d0(GM_CTX) {
    I2_FN(0x80B681D0u);
    NV_R(30, R(3));
    R(3) = 263;
    BL(0x80B681F0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = D_8099A528;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68214u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80B68220u, hle_fn_4_4B780);
    }
}

/* 0x80B68240: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebw_setAnim_8240(GM_CTX) {
    I2_FN(0x80B68240u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7504;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B68264u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B68280u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68298u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B682B0: a tail call to fn_800A9FC0 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_682b0(GM_CTX) {
    fn_800A9FC0(ctx, base); return;
}

/* 0x80B682C0: not read further (by use): calls fn_800AB7C0; fields + 96, + 916 */
static void ebw_682c0(GM_CTX) {
    I2_FN(0x80B682C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B682E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBW_BSS_DEDC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358284;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6832Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80B68338u, fn_800AB7C0);
    }
}

/* 0x80B68350: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, fn_800AB9F0; fields + 96, + 840, + 1528, + 1876 (by use) */
static void ebw_setAnim_8350(GM_CTX) {
    I2_FN(0x80B68350u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7510;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B68378u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1704, R(3));
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1708;
    R(7) = 1;
    BL(0x80B68398u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(30) + 1708;
    BL(0x80B683ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1708;
    LFS(1, F_1_58D4);
    R(4) = 0;
    BL(0x80B683C0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30);
    BL(0x80B683C8u, fn_800AB9F0);
    R(3) = gm_u32(R(30) + 1528);
    NV_R(31, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B683E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B683FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = gm_u32(R(30) + 1876);
        R(4) = R(3) + 20;
    } else {
        R(3) = gm_u32(R(30) + 1876);
        R(4) = R(3) + 36;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    LFS(0, R(4) + 4);
    R(12) = gm_u32(R(12) + 1568);
    LFS(1, R(4) + 0);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68448u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80B70000u;
    LFS(0, sp + 20);
    R(4) = (int8_t)R(4);
    gm_set_u32(sp + 24, R(0));
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(3) + 22800); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    LFS(2, sp + 16);
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    STFS(R(30) + AC_SPEED_Y, 0);
    FS(0, F(3) - F(4));
    FS(0, F(0) * F(1));
    FS(0, F(2) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80B684B0: a tail call to fn_800ABB80 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_684b0(GM_CTX) {
    fn_800ABB80(ctx, base); return;
}

/* 0x80B684C0: not read further (by use): calls fn_800ABB90, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf; fields + 1708 */
static void ebw_684c0(GM_CTX) {
    I2_FN(0x80B684C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1708);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1708;
    { ctx->lr = 0x80B684E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B684F0u, fn_800ABB90);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B684FCu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B6851Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x80B68550: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, fn_800ABDB0 (by use) */
static void ebw_setAnim_8550(GM_CTX) {
    I2_FN(0x80B68550u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7518;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B68574u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1704, R(3));
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1708;
    R(7) = 1;
    BL(0x80B68594u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(31) + 1708;
    BL(0x80B685A8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1708;
    LFS(1, F_1_58D4);
    R(4) = 0;
    BL(0x80B685BCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x80B685C4u, fn_800ABDB0);
}

/* 0x80B685E0: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_685e0(GM_CTX) {
    fn_800ABF20(ctx, base); return;
}

/* 0x80B685F0: not read further (by use): calls fn_800ABF30, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf; fields + 1708 */
static void ebw_685f0(GM_CTX) {
    I2_FN(0x80B685F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1708);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1708;
    { ctx->lr = 0x80B68618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B68620u, fn_800ABF30);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B6862Cu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B6864Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x80B68680: a tail call to fn_800AA370 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_68680(GM_CTX) {
    fn_800AA370(ctx, base); return;
}

/* 0x80B68690: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, fn_800AC7A0, fn_800AB700; fields + 1348, + 1520 (by use) */
static void ebw_setAnim_8690(GM_CTX) {
    I2_FN(0x80B68690u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7520;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B686B4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1704, R(3));
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1708;
    R(7) = 1;
    BL(0x80B686D4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(31) + 1708;
    BL(0x80B686E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1708;
    LFS(1, F_1_58D4);
    R(4) = 0;
    BL(0x80B686FCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x80B68704u, fn_800AC7A0);
    R(3) = R(31);
    BL(0x80B6870Cu, fn_800AB700);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        R(4) = 1357;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68734u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B68750: not read further (by use): calls fn_800AC840 */
static void ebw_68750(GM_CTX) {
    I2_FN(0x80B68750u);
    NV_R(31, R(3));
    BL(0x80B68768u, fn_800AC840);
    R(3) = EBW_DATA_7408;
    LFS(1, R(3) + 92);
    LFS(0, R(3) + 88);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
}

/* 0x80B687A0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, hle_fn_800E7880, querySomething__Q23m3d6fanm_cFv, getCurrentFrame__Q23m3d6banm_cFv ..; fields + 96, + 176, + 840, + 864, + 1348, + 1520, + 1540, + 1708 */
static void ebw_687a0(GM_CTX) {
    I2_FN(0x80B687A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, EBW_RO_5810);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B687E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1708);
    R(3) = R(29) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B687F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80B687FCu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80B68804u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80B6880Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 200);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    NV_R(31, EBW_DATA_7408);
    R(3) = sp + 8;
    R(5) = gm_u32(R(31) + 132);
    R(4) = R(29) + 1540;
    R(6) = D_80377DC8;
    BL(0x80B6883Cu, hle_fn_800E7880);
    LFS(2, sp + 12);
    R(3) = R(29) + 1604;
    LFS(0, R(29) + AC_POS_Y);
    LFS(1, R(31) + 88);
    FS(0, F(2) - F(0));
    STFS(R(29) + 356, 1);
    LFS(1, R(30) + 272);
    STFS(R(29) + 360, 0);
    BL(0x80B68860u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1372);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6887Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1320);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(30) + 276);
    R(3) = R(29) + 1604;
    BL(0x80B6889Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1376);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B688B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1328);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B688CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 1604;
    BL(0x80B688D4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(30) + 200);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1300);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B688F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(30) + 280);
        R(3) = R(29) + 1604;
        FS(31, F(1) - F(0));
        BL(0x80B68904u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        if (wm_fle(GM_PASS, 1, 31)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1400);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68924u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(29);
    BL(0x80B6892Cu, fn_800AB700);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(5) = (int16_t)ld16(base, (R(29) + 1520));
        R(4) = 1357;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68954u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(29) + 1904);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 0);
    } else {
        BL(0x80B6896Cu, hle_search__7fBase_cFUi);
        NV_R(31, R(3));
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(29) + 864, R(0));
    }
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(29) + 1604;
            BL(0x80B68A40u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(29) + 1944);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(29) + 1944, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_803582C4;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B68A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80358384;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B68A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(29);
    R(4) = R(31);
    BL(0x80B689A4u, fn_800AA6A0);
    R(3) = R(29);
    BL(0x80B689ACu, fn_800AB700);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(29) + 840);
    R(4) = R(30) + 264;
    R(3) = R(29);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(31) + 4168, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1260);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B689DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1256);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B689F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1420);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68A04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(29) + 1904, R(0));
    R(3) = gm_u32(R(29) + 1880);
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(30) + 200);
        R(3) = R(29) + 1660;
        R(4) = 1;
        BL(0x80B68A2Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    }
    R(0) = 2;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B68AC0: a tail call to fn_800AD4F0 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_68ac0(GM_CTX) {
    fn_800AD4F0(ctx, base); return;
}

/* 0x80B68AD0: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, fn_800AA480, HandleYSpeed, doSpriteMovement, getDispCenterY__8dGameComFv, checkFootEnm__5dBc_cFv; fields + 96, + 176, + 236, + 258, + 260, + 916, + 1540, + 1752 */
static void ebw_68ad0(GM_CTX) {
    I2_FN(0x80B68AD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B68AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1752);
    R(3) = R(31) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B68B14u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1940);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(31);
            BL(0x80B68B30u, fn_800AA480);
            R(0) = 2;
            gm_set_u32(R(31) + 1940, R(0));
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358404;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358484;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) skip_13 = 1;
    }
    int skip_14 = 0;
    if (!skip_13) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_58D8);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 1940);
            if (CMPS(R(0), 2) != 0) {
                skip_14 = 1;
            }
        }
        if (!skip_14) {
            R(3) = R(31);
            BL(0x80B68BCCu, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B68BD4u, hle_doSpriteMovement);
            skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(3) = R(31);
        BL(0x80B68BE0u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B68BE8u, hle_doSpriteMovement);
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
        { ctx->lr = 0x80B68C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1348);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358404;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1340);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80B68CA4u, getDispCenterY__8dGameComFv_800B30E0);
    LFS(0, R(31) + AC_POS_Y);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(3) = R(31) + 492;
        BL(0x80B68CBCu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1380);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68CD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1332);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 2720);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 2720, R(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = EBW_RO_5930;
                LFS(0, R(3) + R(0));
                STFS(R(31) + AC_SPEED_Y, 0);
            } else {
                R(3) = 0x80B70000u;
                LFS(0, F_0_58D8);
                R(3) = R(31);
                STFS(R(31) + AC_SPEED_Y, 0);
                R(4) = EBW_BSS_E25C;
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B68D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80B68D50: a tail call to fn_800AD710 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_68d50(GM_CTX) {
    fn_800AD710(ctx, base); return;
}

/* 0x80B68D60: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 260, + 288, + 1280 */
static void ebw_68d60(GM_CTX) {
    I2_FN(0x80B68D60u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80B68D7Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 0x43300000u;
    R(5) = R(3) & 0xFFu;
    gm_set_u32(sp + 8, R(0));
    R(4) = D_8042C1A0;
    R(7) = 0x80B70000u;
    R(4) = gm_u8(R(4) + R(5));
    R(6) = 0x80B70000u;
    LFS(2, F_0_3_5940);
    R(5) = 0x80B80000u;
    R(4) = (int8_t)R(4);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(6) + 22800); FU(1) = ld64(base, ea_); }
    R(5) = R(5) + 29704;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(4) = 0;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = R(0) & 0xFFFFFDFFu;
    FS(1, F(0) - F(1));
    STFS(R(31) + AC_ACCEL_F, 2);
    LFS(0, R(5) + 140);
    FS(0, F(1) * F(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(4));
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    R(0) = gm_u32(R(5) + 144);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B68E10: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, fn_800AAF80; fields + 96, + 232, + 258, + 840, + 1280, + 1348, + 1520, + 2752 */
static void ebw_68e10(GM_CTX) {
    I2_FN(0x80B68E10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B68E28u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B68E30u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B68E38u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B68E40u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B68E60u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B68E70u, fn_800AAF80);
        R(3) = gm_u8(R(31) + 840);
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = 0x43300000u;
        R(5) = cntlzw(R(3));
        R(3) = 0x80B70000u;
        R(6) = rotl32(R(5), 27) & 0xFFu;
        R(4) = D_8042C1A0;
        R(4) = gm_u8(R(4) + R(6));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 8, R(0));
        R(7) = 0x80B80000u;
        R(0) = (int8_t)R(4);
        { uint32_t ea_ = (R(3) + 22800); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(7) = R(7) + 29704;
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        R(4) = 1297;
        gm_set_u8(R(31) + 840, (uint8_t)R(6));
        R(6) = 0;
        FS(1, F(0) - F(1));
        STFS(R(31) + AC_SPEED_X, 2);
        LFS(0, R(7) + 140);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B68EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B68F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = EBW_DATA_7408;
        R(0) = gm_u8(R(3) + 164);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1312);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68F70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(31) + 840);
            R(5) = D_8042C1A0;
            R(0) = gm_u8(R(5) + R(0));
            R(4) = EBW_BSS_DEDC;
            R(0) = (int8_t)R(0);
            R(0) = ((int32_t)R(0) * (int32_t)R(3));
            R(3) = R(31);
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBW_BSS_E29C;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B68FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B68FE0: not read further (by use): no calls; fields + 288 */
static void ebw_68fe0(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B68FF0: not read further (by use): no calls; fields + 260 */
static void ebw_68ff0(GM_CTX) {
    R(4) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_58D8);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + AC_ACCEL_F, 0);
}

/* 0x80B69010: not read further (by use): calls fn_4_5BC0, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 232, + 258, + 840, + 2752 */
static void ebw_69010(GM_CTX) {
    I2_FN(0x80B69010u);
    gptr sp = gm_frame_sp;
    R(5) = EBW_DATA_7408;
    R(4) = EBW_DATA_752C;
    NV_R(31, R(3));
    R(3) = R(3) + AC_SPEED_X;
    LFS(1, R(5) + 148);
    BL(0x80B69040u, hle_fn_4_5BC0);
    STFS(R(31) + AC_SPEED_X, 1);
    R(3) = R(31);
    BL(0x80B6904Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B69054u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B6905Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B6907Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u8(R(31) + 840);
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = 0x43300000u;
        R(5) = cntlzw(R(4));
        R(4) = 0x80B70000u;
        R(6) = rotl32(R(5), 27) & 0xFFu;
        R(3) = D_8042C1A0;
        R(5) = gm_u8(R(3) + R(6));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 8, R(0));
        R(3) = 0x80B80000u;
        R(0) = (int8_t)R(5);
        { uint32_t ea_ = (R(4) + 22800); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(3) = R(3) + 29704;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        gm_set_u8(R(31) + 840, (uint8_t)R(6));
        FS(1, F(0) - F(1));
        STFS(R(31) + AC_SPEED_X, 2);
        LFS(0, R(3) + 140);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = 0x43300000u;
    R(5) = 0x80B70000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = EBW_DATA_7408;
    { uint32_t ea_ = (R(5) + 22800); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(4) + 152);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(31) + 2752), R(0));
    R(3) = (int16_t)R(0);
    LFS(0, R(4) + 156);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 28);
    R(0) = (int16_t)R(4);
    if (CMPS(R(3), R(0)) < 0) {
        st16(base, (R(31) + 2752), R(4));
    }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69170u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69184u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69198u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + AC_SPEED_X);
    R(3) = EBW_DATA_7408;
    FU(1) = FU(0) & ~0x8000000000000000ull;
    LFS(0, R(3) + 160);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_58D8);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B691D0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B691E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 840);
        R(4) = D_8042C1A0;
        R(6) = (int16_t)ld16(base, (R(31) + 2752));
        R(4) = gm_u8(R(4) + R(0));
        R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        { uint32_t a_ = R(6); R(0) = 0x7FFFu - a_; ctx->xer_ca = 0x7FFFu >= a_; }
        R(4) = (int8_t)R(4);
        R(3) = ((int32_t)R(4) * (int32_t)R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        R(4) = (int16_t)R(3);
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(5), R(4)) <= 0) {
                R(0) = R(6) + R(5);
                if (CMPS(R(4), R(0)) <= 0) {
                    st16(base, (R(31) + AC_ANGLE_Y), R(4));
                    R(3) = R(31);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = EBW_BSS_DEDC;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B6924Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            if (CMPS(R(5), R(4)) > 0) {
                R(3) = 0x10000u;
                R(0) = R(3) - 32768;
                if (CMPS(R(4), R(0)) < 0) {
                    return;
                }
                R(0) = R(6) + R(5);
                if (CMPS(R(4), R(0)) > 0) {
                    return;
                }
            }
            st16(base, (R(31) + AC_ANGLE_Y), R(4));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = D_803585C4;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B69294u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B692B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_692b0(GM_CTX) {
    return;
}

/* 0x80B692C0: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, fn_800ADCE0 (by use) */
static void ebw_setAnim_92c0(GM_CTX) {
    I2_FN(0x80B692C0u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7530;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B692E4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1704, R(3));
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1708;
    R(7) = 1;
    BL(0x80B69304u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(31) + 1708;
    BL(0x80B69318u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1708;
    LFS(1, F_1_58D4);
    R(4) = 0;
    BL(0x80B6932Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x80B69334u, fn_800ADCE0);
}

/* 0x80B69350: not read further (by use): calls fn_800ADE40 */
static void ebw_69350(GM_CTX) {
    R(4) = EBW_DATA_7408;
    LFS(1, R(4) + 92);
    LFS(0, R(4) + 88);
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 1);
    fn_800ADE40(ctx, base); return;
}

/* 0x80B69370: not read further (by use): calls fn_800ADE50, querySomething__Q23m3d6fanm_cFv, hle_fn_800E7880; fields + 96, + 176, + 1708, + 1940 */
static void ebw_69370(GM_CTX) {
    I2_FN(0x80B69370u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1708);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1708;
    { ctx->lr = 0x80B6939Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B693A4u, fn_800ADE50);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_55);
    BL(0x80B693B4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1376);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B693D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(30) + 1940);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, EBW_DATA_7408);
            R(3) = sp + 8;
            R(5) = gm_u32(R(31) + 132);
            R(4) = R(30) + 1540;
            R(6) = D_80377DC8;
            BL(0x80B69404u, hle_fn_800E7880);
            LFS(2, sp + 12);
            LFS(0, R(30) + AC_POS_Y);
            LFS(1, R(31) + 88);
            FS(0, F(2) - F(0));
            STFS(R(30) + 356, 1);
            STFS(R(30) + 360, 0);
        }
    }
}

/* 0x80B69440: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1888 (by use) */
static void ebw_setAnim_9440(GM_CTX) {
    I2_FN(0x80B69440u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 4);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B6946Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B69484u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_5);
        R(4) = R(31) + 1604;
        BL(0x80B69498u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_58D4);
        BL(0x80B694A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1404);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B694BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B694D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_694d0(GM_CTX) {
    return;
}

/* 0x80B694E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebw_694e0(GM_CTX) {
    I2_FN(0x80B694E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1500);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6951Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B69524u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B6952Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1404);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69540u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B69548u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B69564u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBW_BSS_E01C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B69588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B695A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebw_setAnim_95a0(GM_CTX) {
    I2_FN(0x80B695A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 8);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B695CCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B695E4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0_58D8);
        R(4) = R(31) + 1604;
        BL(0x80B695F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_58D4);
        BL(0x80B69608u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B69620: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_69620(GM_CTX) {
    return;
}

/* 0x80B69630: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebw_69630(GM_CTX) {
    I2_FN(0x80B69630u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69658u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B69660u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B69668u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B69670u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B696A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, hle_fn_800E78E0, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1520, + 1888, + 3708 (by use) */
static void ebw_setAnim_96a0(GM_CTX) {
    I2_FN(0x80B696A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBW_RO_5810);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B696D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B696F0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 200);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B69700u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 196);
        R(3) = R(30) + 1604;
        BL(0x80B6970Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = sp + 12;
    R(4) = R(30) + 1540;
    R(5) = EBW_DATA_753C;
    R(6) = D_80377DC8;
    BL(0x80B69728u, hle_fn_800E78E0);
    R(12) = gm_u32(R(30) + 3708);
    R(3) = R(30) + 3708;
    R(6) = sp + 12;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EBW_DATA_7550;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1408);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1604;
    BL(0x80B69774u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1367;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6979Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 252);
    R(3) = R(30) + 1604;
    BL(0x80B697A8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1366;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B697D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B697F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_697f0(GM_CTX) {
    return;
}

/* 0x80B69800: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80170980 ..; fields + 96, + 1348, + 1520, + 1540, + 3708 */
static void ebw_69800(GM_CTX) {
    I2_FN(0x80B69800u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(12) = gm_u32(R(3) + 1540);
    NV_R(26, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(31, EBW_RO_5810);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69834u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(26) + FB_VTABLE);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 1504);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69848u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(26) + FB_VTABLE);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 1368);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6985Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26);
    BL(0x80B69864u, hle_HandleYSpeed);
    R(3) = R(26);
    BL(0x80B6986Cu, hle_doSpriteMovement);
    R(3) = R(26) + 1540;
    BL(0x80B69874u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = EBW_DATA_753C;
    BL(0x80B69888u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(26) + 1540;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 40;
    BL(0x80B698A8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(30, sp + 40);
    NV_R(27, 0);
    NV_R(29, R(30));
    NV_R(28, R(30));
    for (;;) {
        LFS(0, R(30) + 0);
        R(3) = sp + 24;
        LFS(1, R(30) + 16);
        LFS(2, R(30) + 32);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        STFS(sp + 24, 0);
        STFS(sp + 28, 1);
        STFS(sp + 32, 2);
        BL(0x80B698E4u, hle_fn_80170980);
        LFS(0, sp + 24);
        NV_R(27, R(27) + 1);
        STFS(R(29) + 0, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        LFS(0, sp + 28);
        NV_R(30, R(30) + 4);
        STFS(R(28) + 16, 0);
        NV_R(29, R(29) + 4);
        LFS(0, sp + 32);
        STFS(R(28) + 32, 0);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(26) + 3708);
    R(3) = R(26) + 3708;
    R(4) = sp + 40;
    R(12) = gm_u32(R(12) + 180);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6992Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26) + 492;
    BL(0x80B69934u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 200);
        STFS(R(26) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(26) + FB_VTABLE);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 1408);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 316);
    R(3) = R(26) + 1604;
    BL(0x80B69964u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(26) + 1348);
        R(3) = R(26) + 1348;
        R(5) = (int16_t)ld16(base, (R(26) + 1520));
        R(4) = 1367;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6998Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 252);
    R(3) = R(26) + 1604;
    BL(0x80B69998u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(26) + 1348);
        R(3) = R(26) + 1348;
        R(5) = (int16_t)ld16(base, (R(26) + 1520));
        R(4) = 1366;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B699C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(26) + 1604;
    BL(0x80B699C8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(26) + 3708);
        R(3) = R(26) + 3708;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B699E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBW_BSS_E09C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B69A00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 112;
}

/* 0x80B69A20: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebw_setAnim_9a20(GM_CTX) {
    I2_FN(0x80B69A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 16);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B69A4Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B69A64u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0_58D8);
        R(4) = R(31) + 1604;
        BL(0x80B69A78u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1_58D4);
        BL(0x80B69A88u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B69AA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_69aa0(GM_CTX) {
    return;
}

/* 0x80B69AB0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebw_69ab0(GM_CTX) {
    I2_FN(0x80B69AB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B69AE0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B69AE8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B69AF0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B69B20: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 258 (by use) */
static void ebw_setAnim_9b20(GM_CTX) {
    I2_FN(0x80B69B20u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 29912;
    NV_R(30, EBW_RO_5810);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B69B54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B69B6Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 200);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B69B7Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 196);
    R(3) = R(29) + 1604;
    BL(0x80B69B88u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 29912;
    BL(0x80B69B94u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    BL(0x80B69BB4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 200);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B69BC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 196);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B69BD4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 0;
    gm_set_u8(R(29) + 1074, (uint8_t)R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 200);
    R(3) = R(29);
    LFS(0, R(30) + 320);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80B69C10u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(4) = D_8042C1A4;
    R(3) = R(29);
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    gm_set_u32(R(29) + 1940, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B69C60: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_69c60(GM_CTX) {
    return;
}

/* 0x80B69C70: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540, + 1708 */
static void ebw_69c70(GM_CTX) {
    I2_FN(0x80B69C70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B69CB4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B69CBCu, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_2_5_5954);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBW_BSS_E0DC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B69CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B69D10: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. (by use) */
static void ebw_setAnim_9d10(GM_CTX) {
    I2_FN(0x80B69D10u);
    gptr sp = gm_frame_sp;
    R(4) = EBW_DATA_7408;
    NV_R(30, 0x80B80000u);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    LFS(31, R(4) + 172);
    R(4) = R(30) + 30044;
    BL(0x80B69D50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B69D68u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B69D78u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(29) + 1604;
    LFS(1, F_1_58D4);
    BL(0x80B69D88u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 30044;
    BL(0x80B69D94u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B69DB4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(29) + 1708;
    BL(0x80B69DC8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 22740);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B69DD8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80B69E00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_69e00(GM_CTX) {
    return;
}

/* 0x80B69E10: not read further (by use): calls HandleYSpeed, doSpriteMovement, getDispCenterY__8dGameComFv, checkFootEnm__5dBc_cFv; fields + 96, + 176, + 236, + 1540, + 1708 */
static void ebw_69e10(GM_CTX) {
    I2_FN(0x80B69E10u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B69E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B69E58u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B69E60u, hle_doSpriteMovement);
    NV_R(31, 0x80B70000u);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, F_0_58D8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        BL(0x80B69E78u, getDispCenterY__8dGameComFv_800B30E0);
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30) + 492;
            BL(0x80B69E8Cu, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(31) + 22744);
                STFS(R(30) + AC_SPEED_Y, 0);
                R(3) = R(30);
                R(4) = EBW_BSS_E11C;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B69EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80B69ED0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348, + 1520 (by use) */
static void ebw_setAnim_9ed0(GM_CTX) {
    I2_FN(0x80B69ED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 30060;
    NV_R(30, EBW_RO_5810);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B69F04u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B69F1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 200);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B69F2Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 196);
    R(3) = R(29) + 1604;
    BL(0x80B69F38u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 30060;
    BL(0x80B69F44u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B69F64u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 200);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B69F74u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 196);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B69F84u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 200);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(1, R(30) + 196);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69FACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(5) = (int16_t)ld16(base, (R(29) + 1520));
    R(4) = 1368;
    R(12) = gm_u32(R(12) + 48);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B69FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 328);
    R(0) = 1;
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B6A030: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6a030(GM_CTX) {
    return;
}

/* 0x80B6A040: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1520, + 1540, + 1708 */
static void ebw_6a040(GM_CTX) {
    I2_FN(0x80B6A040u);
    NV_R(31, EBW_RO_5810);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B6A074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B6A090u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B6A098u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 332);
    R(3) = R(30) + 1604;
    BL(0x80B6A0B8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 196);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1369;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 208);
        R(3) = R(30) + 1604;
        BL(0x80B6A108u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 196);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B6A128u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(5) = (int16_t)ld16(base, (R(30) + 1520));
            R(4) = 1370;
            R(12) = gm_u32(R(12) + 48);
            R(6) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B6A148u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B6A150u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 200);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B6A180u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B6A190u, fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B6A1F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 288, + 900 (by use) */
static void ebw_setAnim_a1f0(GM_CTX) {
    I2_FN(0x80B6A1F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) + 30076;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B6A220u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B6A238u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(28) + 1540;
    LFS(1, F_0_58D8);
    R(4) = R(28) + 1604;
    BL(0x80B6A24Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(28) + 1604;
    LFS(1, F_1_58D4);
    BL(0x80B6A25Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1536;
    R(4) = R(29) + 30076;
    BL(0x80B6A268u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1704, R(3));
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1708;
    R(7) = 1;
    BL(0x80B6A288u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 22744);
    R(3) = R(28) + 1540;
    R(4) = R(28) + 1708;
    BL(0x80B6A298u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 22740);
    R(3) = R(28) + 1708;
    R(4) = 0;
    BL(0x80B6A2A8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(3) = R(28);
    LFS(0, R(30) + 22744);
    R(0) = gm_u32(R(28) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(28) + AC_SPEED_X, 0);
    R(0) = R(0) | 0x3u;
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u32(R(28) + AC_PROPERTIES, R(4));
    gm_set_u32(R(28) + 900, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A2E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B6A310: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6a310(GM_CTX) {
    return;
}

/* 0x80B6A320: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1520, + 1540, + 1708 */
static void ebw_6a320(GM_CTX) {
    I2_FN(0x80B6A320u);
    NV_R(31, EBW_RO_5810);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B6A354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B6A370u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B6A378u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A38Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    BL(0x80B6A394u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 200);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B6A3ACu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBW_BSS_E19C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A3D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 336);
    R(3) = R(30) + 1604;
    BL(0x80B6A3E0u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1371;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A408u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 340);
    R(3) = R(30) + 1604;
    BL(0x80B6A418u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1372;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B6A460: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void ebw_setAnim_a460(GM_CTX) {
    I2_FN(0x80B6A460u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B6A48Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B6A4A4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8_5968);
        R(4) = R(31) + 1604;
        BL(0x80B6A4B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B6A4C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_58D8);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B6A500: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6a500(GM_CTX) {
    return;
}

/* 0x80B6A510: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebw_6a510(GM_CTX) {
    I2_FN(0x80B6A510u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B6A53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B6A544u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B6A54Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B6A554u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_58D8);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A57Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B6A58Cu, fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B6A598u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBW_BSS_E1DC;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B6A5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B6A5E0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1520, + 1876, + 2112, + 2116 (by use) */
static void ebw_setAnim_a5e0(GM_CTX) {
    I2_FN(0x80B6A5E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBW_RO_5810);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1536;
        R(4) = EBW_DATA_7518;
        BL(0x80B6A62Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B6A644u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 200);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B6A654u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 196);
        R(3) = R(29) + 1604;
        BL(0x80B6A660u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B6A664u, fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B6A670u, fn_800B30C0);
    LFS(0, R(29) + 2116);
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 196);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 200);
    LFS(1, R(31) + 400);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 404);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
            skip_15 = 1;
        }
    }
    if (!skip_15) {
        LFS(0, R(31) + 404);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 408);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
                skip_15 = 1;
            }
        }
        if (!skip_15) {
            LFS(0, R(31) + 408);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 412);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 2);
                    skip_15 = 1;
                }
            }
            if (!skip_15) {
                NV_R(30, 3);
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A74Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 384;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 368;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 352;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 200);
    R(3) = R(29) + 1348;
    st16(base, (R(29) + 1280), R(0));
    R(4) = 1373;
    R(6) = 0;
    R(5) = (int16_t)ld16(base, (R(29) + 1520));
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6A7A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B6A7D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6a7d0(GM_CTX) {
    return;
}

/* 0x80B6A7E0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebw_6a7e0(GM_CTX) {
    I2_FN(0x80B6A7E0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B6A818u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B6A820u, hle_doSpriteMovement);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6A834u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_48_58E0);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B6A8A0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebw_6a8a0(GM_CTX) {
    I2_FN(0x80B6A8A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B6A8CCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBW_DATA_758C;
    BL(0x80B6A8F0u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 22800); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B6A938u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B6A950u, hle_fn_80241AA0);
    }
}

/* 0x80B6A970: not read further (by use): calls ebw_6ba10, __ct__12dStateBase_cFPCc, __register_global_object, ebw_6ba00, ebw_6b9f0, ebw_6b9e0 .. */
static void ebw_6a970(GM_CTX) {
    I2_FN(0x80B6A970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 736;
    NV_R(28, EBW_BSS_DE90);
    R(0) = gm_u8(R(28) + 1088);
    NV_R(30, EBW_RO_5810);
    LFS(4, R(30) + 196);
    NV_R(29, EBW_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(3, R(30) + 312);
    NV_R(27, R(29) + 72);
    LFS(2, R(30) + 320);
    LFS(1, R(30) + 432);
    NV_R(26, 1163);
    LFS(0, R(30) + 436);
    R(12) = R(29) + 816;
    R(9) = 1097;
    NV_R(25, 1164);
    R(11) = 1165;
    R(10) = 1166;
    R(8) = 1167;
    R(7) = 1156;
    R(6) = 1157;
    R(5) = 1158;
    R(4) = 1159;
    R(3) = 1160;
    R(0) = 1161;
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(27) + 20, 4);
    STFS(R(27) + 24, 3);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(27) + 28, 4);
    STFS(R(27) + 32, 2);
    STFS(sp + 48, 4);
    STFS(sp + 52, 1);
    STFS(R(27) + 36, 4);
    STFS(R(27) + 40, 1);
    STFS(sp + 40, 4);
    STFS(sp + 44, 0);
    STFS(R(27) + 44, 4);
    STFS(R(27) + 48, 0);
    gm_set_u32(R(29) + 816, R(26));
    gm_set_u32(R(12) + 8, R(25));
    gm_set_u32(R(12) + 16, R(11));
    gm_set_u32(R(12) + 24, R(10));
    gm_set_u32(R(12) + 32, R(9));
    gm_set_u32(R(12) + 40, R(8));
    gm_set_u32(R(12) + 48, R(7));
    gm_set_u32(R(12) + 56, R(6));
    gm_set_u32(R(12) + 64, R(5));
    gm_set_u32(R(12) + 72, R(4));
    gm_set_u32(R(12) + 80, R(9));
    gm_set_u32(R(12) + 88, R(3));
    gm_set_u32(R(12) + 96, R(0));
    gm_set_u32(R(12) + 104, R(9));
    gm_set_u32(R(12) + 112, R(9));
    if (CR_BIT(ctx, 2)) {
        LFS(4, R(30) + 200);
        R(3) = R(29) + 936;
        LFS(1, R(30) + 344);
        R(0) = 1;
        LFS(3, R(30) + 440);
        LFS(2, R(30) + 240);
        LFS(0, R(30) + 204);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 88, 4);
        STFS(R(3) + 92, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 3);
        STFS(R(3) + 96, 2);
        STFS(R(3) + 100, 3);
        STFS(sp + 16, 4);
        STFS(sp + 20, 1);
        STFS(R(3) + 104, 4);
        STFS(R(3) + 108, 1);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(R(3) + 112, 1);
        STFS(R(3) + 116, 1);
        STFS(sp + 684, 4);
        STFS(sp + 688, 4);
        STFS(sp + 692, 0);
        STFS(R(3) + 120, 4);
        STFS(R(3) + 124, 4);
        STFS(R(3) + 128, 0);
        gm_set_u8(R(28) + 1088, (uint8_t)R(0));
    }
    R(5) = R(29) + 3264;
    R(4) = R(29) + 3276;
    R(3) = R(29) + 3288;
    R(11) = gm_u32(R(29) + 3264);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 3876);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3276);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3288);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 648, R(11));
    gm_set_u32(sp + 652, R(10));
    gm_set_u32(sp + 656, R(9));
    gm_set_u32(sp + 660, R(8));
    gm_set_u32(sp + 664, R(7));
    gm_set_u32(sp + 668, R(6));
    gm_set_u32(sp + 672, R(5));
    gm_set_u32(sp + 676, R(4));
    gm_set_u32(sp + 680, R(0));
    BL(0x80B6AB44u, hle_fn_4_4EFC0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80B6AB54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 672));
    R(12) = gm_u32(sp + 676);
    R(11) = gm_u32(sp + 680);
    NV_R(30, EBW_DATA_820C);
    R(10) = gm_u32(sp + 660);
    NV_R(31, 0x80B70000u);
    R(9) = gm_u32(sp + 664);
    R(4) = R(31) - 18176;
    R(8) = gm_u32(sp + 668);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 648);
    R(6) = gm_u32(sp + 652);
    R(0) = gm_u32(sp + 656);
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
    BL(0x80B6ABC0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3300;
    R(4) = R(29) + 3312;
    R(3) = R(29) + 3324;
    R(11) = gm_u32(R(29) + 3300);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3912);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3312);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3324);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 612, R(11));
    gm_set_u32(sp + 616, R(10));
    gm_set_u32(sp + 620, R(9));
    gm_set_u32(sp + 624, R(8));
    gm_set_u32(sp + 628, R(7));
    gm_set_u32(sp + 632, R(6));
    gm_set_u32(sp + 636, R(5));
    gm_set_u32(sp + 640, R(4));
    gm_set_u32(sp + 644, R(0));
    BL(0x80B6AC1Cu, hle_fn_4_4EFB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B6AC2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 636));
    R(12) = gm_u32(sp + 640);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 644);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 624);
    R(9) = gm_u32(sp + 628);
    R(8) = gm_u32(sp + 632);
    R(7) = gm_u32(sp + 612);
    R(6) = gm_u32(sp + 616);
    R(0) = gm_u32(sp + 620);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B6AC8Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3336;
    R(4) = R(29) + 3348;
    R(3) = R(29) + 3360;
    R(11) = gm_u32(R(29) + 3336);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3952);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3348);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3360);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 576, R(11));
    gm_set_u32(sp + 580, R(10));
    gm_set_u32(sp + 584, R(9));
    gm_set_u32(sp + 588, R(8));
    gm_set_u32(sp + 592, R(7));
    gm_set_u32(sp + 596, R(6));
    gm_set_u32(sp + 600, R(5));
    gm_set_u32(sp + 604, R(4));
    gm_set_u32(sp + 608, R(0));
    BL(0x80B6ACE8u, hle_fn_4_4EFA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B6ACF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 600));
    R(12) = gm_u32(sp + 604);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 608);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 588);
    R(9) = gm_u32(sp + 592);
    R(8) = gm_u32(sp + 596);
    R(7) = gm_u32(sp + 576);
    R(6) = gm_u32(sp + 580);
    R(0) = gm_u32(sp + 584);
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
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6AD58u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3372;
    R(4) = R(29) + 3384;
    R(3) = R(29) + 3396;
    R(11) = gm_u32(R(29) + 3372);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3984);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3384);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3396);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 540, R(11));
    gm_set_u32(sp + 544, R(10));
    gm_set_u32(sp + 548, R(9));
    gm_set_u32(sp + 552, R(8));
    gm_set_u32(sp + 556, R(7));
    gm_set_u32(sp + 560, R(6));
    gm_set_u32(sp + 564, R(5));
    gm_set_u32(sp + 568, R(4));
    gm_set_u32(sp + 572, R(0));
    BL(0x80B6ADB4u, hle_fn_4_4EF90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B6ADC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 564));
    R(12) = gm_u32(sp + 568);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 572);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 552);
    R(9) = gm_u32(sp + 556);
    R(8) = gm_u32(sp + 560);
    R(7) = gm_u32(sp + 540);
    R(6) = gm_u32(sp + 544);
    R(0) = gm_u32(sp + 548);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6AE24u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3408;
    R(4) = R(29) + 3420;
    R(3) = R(29) + 3432;
    R(11) = gm_u32(R(29) + 3408);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4016);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3420);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3432);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 504, R(11));
    gm_set_u32(sp + 508, R(10));
    gm_set_u32(sp + 512, R(9));
    gm_set_u32(sp + 516, R(8));
    gm_set_u32(sp + 520, R(7));
    gm_set_u32(sp + 524, R(6));
    gm_set_u32(sp + 528, R(5));
    gm_set_u32(sp + 532, R(4));
    gm_set_u32(sp + 536, R(0));
    BL(0x80B6AE80u, hle_fn_4_4EF80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B6AE90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 528));
    R(12) = gm_u32(sp + 532);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 536);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 516);
    R(9) = gm_u32(sp + 520);
    R(8) = gm_u32(sp + 524);
    R(7) = gm_u32(sp + 504);
    R(6) = gm_u32(sp + 508);
    R(0) = gm_u32(sp + 512);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6AEF0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3444;
    R(4) = R(29) + 3456;
    R(3) = R(29) + 3468;
    R(11) = gm_u32(R(29) + 3444);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4052);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3456);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3468);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 468, R(11));
    gm_set_u32(sp + 472, R(10));
    gm_set_u32(sp + 476, R(9));
    gm_set_u32(sp + 480, R(8));
    gm_set_u32(sp + 484, R(7));
    gm_set_u32(sp + 488, R(6));
    gm_set_u32(sp + 492, R(5));
    gm_set_u32(sp + 496, R(4));
    gm_set_u32(sp + 500, R(0));
    BL(0x80B6AF4Cu, hle_fn_4_4EF70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B6AF5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 492));
    R(12) = gm_u32(sp + 496);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 500);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 480);
    R(9) = gm_u32(sp + 484);
    R(8) = gm_u32(sp + 488);
    R(7) = gm_u32(sp + 468);
    R(6) = gm_u32(sp + 472);
    R(0) = gm_u32(sp + 476);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6AFBCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3480;
    R(4) = R(29) + 3492;
    R(3) = R(29) + 3504;
    R(11) = gm_u32(R(29) + 3480);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3492);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3504);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 432, R(11));
    gm_set_u32(sp + 436, R(10));
    gm_set_u32(sp + 440, R(9));
    gm_set_u32(sp + 444, R(8));
    gm_set_u32(sp + 448, R(7));
    gm_set_u32(sp + 452, R(6));
    gm_set_u32(sp + 456, R(5));
    gm_set_u32(sp + 460, R(4));
    gm_set_u32(sp + 464, R(0));
    BL(0x80B6B018u, hle_fn_4_4EF60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B6B028u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(25, gm_u32(sp + 456));
    R(12) = gm_u32(sp + 460);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 464);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 444);
    R(9) = gm_u32(sp + 448);
    R(8) = gm_u32(sp + 452);
    R(7) = gm_u32(sp + 432);
    R(6) = gm_u32(sp + 436);
    R(0) = gm_u32(sp + 440);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B6B088u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3516;
    R(4) = R(29) + 3528;
    R(3) = R(29) + 3540;
    R(11) = gm_u32(R(29) + 3516);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4128);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3528);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3540);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 396, R(11));
    gm_set_u32(sp + 400, R(10));
    gm_set_u32(sp + 404, R(9));
    gm_set_u32(sp + 408, R(8));
    gm_set_u32(sp + 412, R(7));
    gm_set_u32(sp + 416, R(6));
    gm_set_u32(sp + 420, R(5));
    gm_set_u32(sp + 424, R(4));
    gm_set_u32(sp + 428, R(0));
    BL(0x80B6B0E4u, hle_fn_4_4EF50);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B6B0F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(25, gm_u32(sp + 420));
    R(12) = gm_u32(sp + 424);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 428);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 408);
    R(9) = gm_u32(sp + 412);
    R(8) = gm_u32(sp + 416);
    R(7) = gm_u32(sp + 396);
    R(6) = gm_u32(sp + 400);
    R(0) = gm_u32(sp + 404);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B6B154u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3552;
    R(4) = R(29) + 3564;
    R(3) = R(29) + 3576;
    R(11) = gm_u32(R(29) + 3552);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4168);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3564);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3576);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 360, R(11));
    gm_set_u32(sp + 364, R(10));
    gm_set_u32(sp + 368, R(9));
    gm_set_u32(sp + 372, R(8));
    gm_set_u32(sp + 376, R(7));
    gm_set_u32(sp + 380, R(6));
    gm_set_u32(sp + 384, R(5));
    gm_set_u32(sp + 388, R(4));
    gm_set_u32(sp + 392, R(0));
    BL(0x80B6B1B0u, hle_fn_4_4EF40);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B6B1C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(25, gm_u32(sp + 384));
    R(12) = gm_u32(sp + 388);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 392);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 372);
    R(9) = gm_u32(sp + 376);
    R(8) = gm_u32(sp + 380);
    R(7) = gm_u32(sp + 360);
    R(6) = gm_u32(sp + 364);
    R(0) = gm_u32(sp + 368);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B6B220u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3588;
    R(4) = R(29) + 3600;
    R(3) = R(29) + 3612;
    R(11) = gm_u32(R(29) + 3588);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4208);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3600);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3612);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 324, R(11));
    gm_set_u32(sp + 328, R(10));
    gm_set_u32(sp + 332, R(9));
    gm_set_u32(sp + 336, R(8));
    gm_set_u32(sp + 340, R(7));
    gm_set_u32(sp + 344, R(6));
    gm_set_u32(sp + 348, R(5));
    gm_set_u32(sp + 352, R(4));
    gm_set_u32(sp + 356, R(0));
    BL(0x80B6B27Cu, hle_fn_4_4A800);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80B6B28Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(25, gm_u32(sp + 348));
    R(12) = gm_u32(sp + 352);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 356);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 336);
    R(9) = gm_u32(sp + 340);
    R(8) = gm_u32(sp + 344);
    R(7) = gm_u32(sp + 324);
    R(6) = gm_u32(sp + 328);
    R(0) = gm_u32(sp + 332);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B2ECu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3624;
    R(4) = R(29) + 3636;
    R(3) = R(29) + 3648;
    R(11) = gm_u32(R(29) + 3624);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4244);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3636);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3648);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 288, R(11));
    gm_set_u32(sp + 292, R(10));
    gm_set_u32(sp + 296, R(9));
    gm_set_u32(sp + 300, R(8));
    gm_set_u32(sp + 304, R(7));
    gm_set_u32(sp + 308, R(6));
    gm_set_u32(sp + 312, R(5));
    gm_set_u32(sp + 316, R(4));
    gm_set_u32(sp + 320, R(0));
    BL(0x80B6B348u, hle_fn_4_4A810);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80B6B358u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(25, gm_u32(sp + 312));
    R(12) = gm_u32(sp + 316);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 320);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 300);
    R(9) = gm_u32(sp + 304);
    R(8) = gm_u32(sp + 308);
    R(7) = gm_u32(sp + 288);
    R(6) = gm_u32(sp + 292);
    R(0) = gm_u32(sp + 296);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B3B8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3660;
    R(4) = R(29) + 3672;
    R(3) = R(29) + 3684;
    R(11) = gm_u32(R(29) + 3660);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4280);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3672);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3684);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 252, R(11));
    gm_set_u32(sp + 256, R(10));
    gm_set_u32(sp + 260, R(9));
    gm_set_u32(sp + 264, R(8));
    gm_set_u32(sp + 268, R(7));
    gm_set_u32(sp + 272, R(6));
    gm_set_u32(sp + 276, R(5));
    gm_set_u32(sp + 280, R(4));
    gm_set_u32(sp + 284, R(0));
    BL(0x80B6B414u, hle_fn_4_4EF30);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 716;
    BL(0x80B6B424u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 716;
    NV_R(25, gm_u32(sp + 276));
    R(12) = gm_u32(sp + 280);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 284);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 264);
    R(9) = gm_u32(sp + 268);
    R(8) = gm_u32(sp + 272);
    R(7) = gm_u32(sp + 252);
    R(6) = gm_u32(sp + 256);
    R(0) = gm_u32(sp + 260);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 716, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B484u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3696;
    R(4) = R(29) + 3708;
    R(3) = R(29) + 3720;
    R(11) = gm_u32(R(29) + 3696);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4320);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3708);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3720);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B6B4E0u, hle_fn_4_4A820);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 780;
    BL(0x80B6B4F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 780;
    NV_R(25, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 248);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 228);
    R(9) = gm_u32(sp + 232);
    R(8) = gm_u32(sp + 236);
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 780, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B550u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3732;
    R(4) = R(29) + 3744;
    R(3) = R(29) + 3756;
    R(11) = gm_u32(R(29) + 3732);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4364);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3744);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3756);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B6B5ACu, hle_fn_4_4A830);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 844;
    BL(0x80B6B5BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 844;
    NV_R(25, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 212);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 844, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B61Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3768;
    R(4) = R(29) + 3780;
    R(3) = R(29) + 3792;
    R(11) = gm_u32(R(29) + 3768);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4408);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3792);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B6B678u, hle_fn_4_4EF20);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 908;
    BL(0x80B6B688u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 908;
    NV_R(26, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 176);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 908, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B6B6E8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3804;
    R(4) = R(29) + 3816;
    R(3) = R(29) + 3828;
    R(11) = gm_u32(R(29) + 3804);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4448);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3816);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3828);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B6B744u, hle_fn_4_4EF10);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 972;
    BL(0x80B6B754u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 972;
    NV_R(27, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 972, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B6B7B4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3840;
    R(4) = R(29) + 3852;
    R(3) = R(29) + 3864;
    R(11) = gm_u32(R(29) + 3840);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4484);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3864);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B6B810u, hle_fn_4_4A840);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1036;
    BL(0x80B6B820u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1036;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) - 18176;
    R(11) = gm_u32(sp + 104);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B6B880u, __register_global_object_80B1CAC0);
    R(11) = sp + 736;
}

/* 0x80B6B960: not read further (by use): no calls */
static void ebw_6b960(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B6B970: not read further (by use): no calls */
static void ebw_6b970(GM_CTX) {
    R(3) = D_80358544;
}

/* 0x80B6B980: not read further (by use): no calls */
static void ebw_6b980(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B6B990: not read further (by use): no calls */
static void ebw_6b990(GM_CTX) {
    R(3) = D_803587C4;
}

/* 0x80B6B9A0: not read further (by use): no calls */
static void ebw_6b9a0(GM_CTX) {
    R(3) = D_80358784;
}

/* 0x80B6B9B0: not read further (by use): no calls */
static void ebw_6b9b0(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B6B9C0: not read further (by use): no calls */
static void ebw_6b9c0(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B6B9D0: not read further (by use): no calls */
static void ebw_6b9d0(GM_CTX) {
    R(3) = D_80358204;
}

/* 0x80B6B9E0: not read further (by use): no calls */
static void ebw_6b9e0(GM_CTX) {
    R(3) = D_80358184;
}

/* 0x80B6B9F0: not read further (by use): no calls */
static void ebw_6b9f0(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B6BA00: not read further (by use): no calls */
static void ebw_6ba00(GM_CTX) {
    R(3) = D_803585C4;
}

/* 0x80B6BA10: not read further (by use): no calls */
static void ebw_6ba10(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B6BD00: not read further (by use): calls getMesRes__10dMessage_cFv, getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb; fields + 516, + 520 */
static void ebw_6bd00(GM_CTX) {
    I2_FN(0x80B6BD00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(26, R(3));
    NV_R(25, EBW_RO_5A68);
    BL(0x80B6BD24u, hle_getMesRes__10dMessage_cFv);
    NV_R(31, R(25) + 0);
    NV_R(30, R(25) + 16);
    NV_R(29, R(25) + 32);
    NV_R(23, PY_PLAYER_TYPE);
    NV_R(24, PY_REST);
    NV_R(28, 0);
    NV_R(25, 0x80430000u);
    for (;;) {
        NV_R(27, gm_u32(R(31) + 0));
        R(3) = R(27);
        BL(0x80B6BD54u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(30) + 0);
        R(5) = gm_u32(R(23) + R(3));
        R(3) = sp + 8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(25) - 9296;
        R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(6) = 1;
        R(7) = gm_u32(R(24) + R(5));
        R(5) = R(26) + R(0);
        gm_set_u32(sp + 8, R(7));
        R(5) = gm_u32(R(5) + 412);
        BL(0x80B6BD88u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        R(0) = gm_u32(R(29) + 0);
        R(3) = sp + 8;
        R(4) = R(25) - 9296;
        R(6) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(26) + R(0);
        R(5) = gm_u32(R(5) + 412);
        BL(0x80B6BDA8u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        if (CMPS(R(27), 0) == 0) {
            R(5) = gm_u32(R(26) + 516);
            R(3) = sp + 8;
            R(4) = R(25) - 9296;
            R(6) = 1;
            BL(0x80B6BDC4u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
            R(5) = gm_u32(R(26) + 520);
            R(3) = sp + 8;
            R(4) = R(25) - 9296;
            R(6) = 1;
            BL(0x80B6BDD8u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80B6BE10: not read further (by use): calls getMesRes__10dMessage_cFv, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie, IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e, isStartPointKinokoHouseStar__6dWmLibFv, isStartPointKinokoHouseRed__6dWmLibFv, isKoopaShipAnchor__6dWmLibFv; fields + 412, + 416, + 420, + 424, + 428 */
static void ebw_6be10(GM_CTX) {
    I2_FN(0x80B6BE10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(30, R(3));
    BL(0x80B6BE2Cu, hle_getMesRes__10dMessage_cFv);
    R(5) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(29, gm_u32(INFO_P));
    NV_R(27, gm_u8(R(4) + 12));
    NV_R(31, R(3));
    NV_R(28, gm_u8(R(4) + 13));
    if (CMPU(R(27), 0x9u) >= 0) {
        NV_R(27, 9);
    }
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    R(4) = R(31);
    R(3) = R(30) + R(0);
    R(5) = 102;
    R(3) = gm_u32(R(3) + 524);
    R(6) = 31;
    R(7) = 0;
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 416);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80B6BE8Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(27) & 0xFFu;
    R(4) = R(31);
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 948, R(0));
    R(5) = 102;
    R(6) = 32;
    R(3) = gm_u32(R(30) + 420);
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80B6BEB4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(30) + 412);
    R(4) = R(31);
    R(5) = 102;
    R(6) = 41;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80B6BED0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = R(28) - 20;
    cr_cmp_u(ctx, 0, R(0), 0x14u);
    int skip_16 = 0;
    if (CR_BIT(ctx, 1)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = EBW_DATA_82AC;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x80B6BEF4u: {
            R(6) = 36;
            skip_17 = 1;
            break;
        }
        case 0x80B6BEFCu: {
            R(6) = 35;
            skip_17 = 1;
            break;
        }
        case 0x80B6BF04u: {
            R(0) = R(27) & 0xFFu;
            if (CMPU(R(0), 0x7u) != 0) {
                R(6) = 34;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(6) = 26;
            skip_17 = 1;
            break;
        }
        case 0x80B6BF20u: {
            R(4) = R(28);
            R(3) = R(27) & 0xFFu;
            R(5) = 128;
            BL(0x80B6BF30u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 24;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(4) = R(28);
            R(3) = R(27) & 0xFFu;
            R(5) = 512;
            BL(0x80B6BF50u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 25;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(6) = 39;
            skip_17 = 1;
            break;
        }
        case 0x80B6BF68u: {
            BL(0x80B6BF6Cu, hle_isStartPointKinokoHouseStar__6dWmLibFv);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 25;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            BL(0x80B6BF80u, hle_isStartPointKinokoHouseRed__6dWmLibFv);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 39;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(6) = 24;
            skip_17 = 1;
            break;
        }
        case 0x80B6BF98u: {
            R(6) = 27;
            skip_17 = 1;
            break;
        }
        case 0x80B6BFA0u: {
            R(6) = 37;
            skip_17 = 1;
            break;
        }
        case 0x80B6BFA8u: {
            R(6) = 23;
            skip_17 = 1;
            break;
        }
        case 0x80B6BFB0u: {
            R(6) = 38;
            skip_17 = 1;
            break;
        }
        case 0x80B6BFB8u: {
            BL(0x80B6BFBCu, hle_isKoopaShipAnchor__6dWmLibFv);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 28;
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(6) = 38;
            skip_17 = 1;
            break;
        }
        case 0x80B6BFD4u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    if (!skip_17) {
        R(0) = R(28) + 1;
        gm_set_u32(R(29) + 952, R(0));
        R(4) = R(31);
        R(5) = 102;
        R(3) = gm_u32(R(30) + 428);
        R(6) = 33;
        R(7) = 0;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 428);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80B6C00Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + 424);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(11) = sp + 32;
        return;
    }
    R(3) = gm_u32(R(30) + 428);
    R(4) = R(31);
    R(5) = 102;
    R(7) = 0;
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 424);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 424);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80B6C05Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(11) = sp + 32;
}

/* 0x80B6C080: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void ebw_initLayout(GM_CTX) {
    I2_FN(0x80B6C080u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u8(R(3) + 736);
    NV_R(28, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, EBW_DATA_8278);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(4) = R(29) + 2036;
    R(5) = 0;
    BL(0x80B6C0C0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    R(12) = gm_u32(R(28) + FB_PROF_NAME);
    R(3) = R(28);
    R(4) = R(29) + 2056;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6C0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    R(4) = R(29) + 368;
    R(5) = 8;
    BL(0x80B6C0FCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(28);
    R(4) = R(29) + 512;
    R(6) = 15;
    R(5) = EBW_RO_5A98;
    BL(0x80B6C114u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(28);
    BL(0x80B6C11Cu, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(28) + 408, R(3));
    R(3) = R(28);
    R(4) = R(29) + 648;
    R(5) = EBW_RO_5AD8;
    R(6) = 200;
    R(7) = 6;
    BL(0x80B6C13Cu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(28);
    R(4) = R(29) + 1056;
    R(5) = R(28) + 412;
    R(6) = 28;
    BL(0x80B6C150u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    BL(0x80B6C154u, hle_getMesRes__10dMessage_cFv);
    NV_R(31, R(3));
    NV_R(30, R(28) + 52);
    NV_R(27, 13);
    for (;;) {
        R(3) = gm_u32(R(30) + 412);
        R(4) = R(31);
        R(5) = 102;
        R(6) = 42;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80B6C17Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(27), 22) > 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    R(4) = R(29) + 1560;
    R(5) = R(28) + 524;
    R(6) = 34;
    BL(0x80B6C1A0u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(28);
    R(4) = R(29) + 1960;
    R(5) = R(28) + 660;
    R(6) = 19;
    BL(0x80B6C1B4u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(28);
    BL(0x80B6C1BCu, hle_fn_4_4F2B0);
    R(4) = gm_u32(R(28) + 408);
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(28) + 732);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(28) + 732);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(28) + 524);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(INFO_P));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 528);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 532);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 536);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 540);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(28) + 544);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 548);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 552);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 556);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 560);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 564);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    NV_R(29, gm_u32(R(30) + 1000));
    if (CMPS(R(29), 10) >= 0) {
        NV_R(29, R(29) - 10);
    }
    R(3) = gm_u32(R(28) + 412);
    NV_R(31, 0x80430000u);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 416);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 420);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 424);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 428);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    int skip_18 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_18 = 1;
    }
    int skip_19 = 0;
    if (!skip_18) {
        R(0) = gm_u32(R(30) + 996);
        if (CMPS(R(0), 0) != 0) {
            skip_18 = 1;
        }
        if (!skip_18) {
            if (CMPS(R(29), 5) >= 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                R(3) = gm_u32(R(28) + 656);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(3) = gm_u32(R(28) + 512);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(3) = gm_u32(R(28) + 420);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(3) = gm_u32(R(28) + 424);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                BL(0x80B6C3A4u, hle_getMesRes__10dMessage_cFv);
                NV_R(27, R(3));
                R(3) = gm_u32(R(28) + 416);
                R(4) = R(27);
                R(5) = 102;
                R(6) = 31;
                R(7) = 0;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80B6C3C4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
                R(0) = R(29) + 1;
                gm_set_u32(R(30) + 952, R(0));
                R(4) = R(27);
                R(5) = 102;
                R(3) = gm_u32(R(28) + 428);
                R(6) = 33;
                R(7) = 0;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80B6C3E8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
                R(0) = gm_u32(R(31) - 24704);
                R(0) = R(0) & 0x20u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(28) + 564);
                    R(0) = gm_u8(R(3) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(3) + 187, (uint8_t)R(0));
                    skip_19 = 1;
                }
                if (!skip_19) {
                    R(3) = gm_u32(R(28) + 560);
                    R(0) = gm_u8(R(3) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(3) + 187, (uint8_t)R(0));
                    skip_19 = 1;
                }
            }
        }
    }
    if (!skip_19) {
        R(4) = gm_u32(R(28) + 656);
        R(3) = R(28);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(28) + 512);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        BL(0x80B6C44Cu, hle_fn_4_4F3C0);
    }
    R(4) = 1;
    NV_R(29, 0);
    gm_set_u8(R(28) + 736, (uint8_t)R(4));
    R(3) = 0x80430000u;
    gm_set_u32(R(28) + 740, R(29));
    R(0) = gm_u8(DSCCRSIN_C_M_ISDISPOFF);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23848);
        BL(0x80B6C47Cu, AllWarningEnd__17dWarningManager_cFb_8010E490);
        gm_set_u8(R(28) + 738, (uint8_t)R(29));
    } else {
        gm_set_u8(R(28) + 738, (uint8_t)R(4));
    }
    R(0) = 0;
    gm_set_u8(R(28) + 739, (uint8_t)R(0));
    R(3) = R(28);
    BL(0x80B6C498u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(28);
    R(4) = 14;
    R(5) = 0;
    BL(0x80B6C4A8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 380;
    gm_set_u32(R(28) + 772, R(0));
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x80B6C4D0: not read further (by use): calls ebw_6c5d0, startSystemSe__11SndAudioMgrFUiUl, __ptmf_scall; fields + 388, + 736, + 738, + 739, + 740 */
static void ebw_6c4d0(GM_CTX) {
    I2_FN(0x80B6C4D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 736);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 738);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x80B6C504u, hle_fn_4_4FB80);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u8(R(31) + 739);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(31) + 388);
            R(3) = 0x80B70000u;
            LFS(0, F_80_5B50);
            R(3) = gm_u32(R(4) + 40);
            LFS(1, R(3) + 8);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(3) = 0x80430000u;
                R(4) = 939;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x80B6C560u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(0) = 1;
                gm_set_u8(R(31) + 739, (uint8_t)R(0));
            }
        }
    }
    R(0) = gm_u32(R(31) + 740);
    R(4) = EBW_RO_5AF0;
    R(3) = R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80B6C584u, __ptmf_scall_802DCBFC);
}

/* 0x80B6C5A0: not read further (by use): calls fn_80006EA0; fields + 736, + 738 */
static void ebw_6c5a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 736);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 738);
    if (CMPS(R(0), 0) == 0) return;
    hle_fn_80006EA0(ctx, base); return;
}

/* 0x80B6C5BC: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6c5bc(GM_CTX) {
    return;
}

/* 0x80B6C5C0: a tail call to free__Q23m2d13EmbedLayout_cFv (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_6c5c0(GM_CTX) {
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80B6C5D0: not read further (by use): calls PlayerEnterCheck__8dGameComFi, fn_8010E600 */
static void ebw_6c5d0(GM_CTX) {
    I2_FN(0x80B6C5D0u);
    NV_R(30, DINFO_C_M_STARTGAMEINFO);
    R(0) = gm_u32(R(30) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 740);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23488);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6C634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = ld16(base, (SCENE_HALF));
    if (CMPU(R(0), 0x2EEu) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24704);
    R(0) = R(3) & 0x40000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x80000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 8);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(30) + 13);
                if (CMPU(R(0), 0x29u) != 0) {
                    NV_R(28, 0);
                    NV_R(29, 0);
                    NV_R(30, 0x80430000u);
                    NV_R(31, 0x80370000u);
                    for (;;) {
                        R(0) = gm_u32(R(30) - 24536);
                        R(3) = R(0) + R(29);
                        R(3) = gm_u32(R(3) + 4);
                        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B6C6C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = R(31) + 6256;
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B6C6D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(28);
                            BL(0x80B6C6E4u, PlayerEnterCheck__8dGameComFi_800B4710);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = 0x80430000u;
                                R(4) = R(28);
                                R(3) = gm_u32(R(3) - 23848);
                                BL(0x80B6C6FCu, fn_8010E600);
                                R(3) = 1;
                                return;
                            }
                        }
                        NV_R(28, R(28) + 1);
                        NV_R(29, R(29) + 4);
                        if (CMPS(R(28), 4) >= 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80B6C740: not read further (by use): calls _Z8WpadShiti */
static void ebw_6c740(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
    R(3) = 0;
    _Z8WpadShiti_8016F640(ctx, base); return;
}

/* 0x80B6C750: not read further (by use): no calls; fields + 756, + 760 */
static void ebw_6c750(GM_CTX) {
    R(0) = 2;
    R(6) = R(3);
    R(5) = PY_PLAYER_ENTRY;
    R(7) = EBW_RO_5B58;
    R(9) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(10) = gm_u32(R(6) + 756);
            if (CMPS(R(10), 1) > 0) {
                R(0) = rotl32(R(10), 2) & 0xFFFFFFFCu;
                R(8) = R(7) + R(0);
                for (;;) {
                    R(0) = gm_u32(R(8) + 0);
                    { uint32_t a_ = R(10); R(10) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(10) < a_; }
                    CR0(ctx, R(10));
                    R(8) = R(8) - 4;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    R(4) = gm_u32(R(4) + 524);
                    R(0) = gm_u8(R(4) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(4) + 187, (uint8_t)R(0));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                }
            } else {
                R(0) = gm_u32(R(7) + 0);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = R(3) + R(0);
                R(4) = gm_u32(R(4) + 524);
                R(0) = gm_u8(R(4) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + 187, (uint8_t)R(0));
            }
        }
        R(0) = gm_u32(R(5) + 4);
        R(7) = R(7) + 20;
        if (CMPS(R(0), 0) != 0) {
            R(10) = gm_u32(R(6) + 760);
            if (CMPS(R(10), 1) > 0) {
                R(0) = rotl32(R(10), 2) & 0xFFFFFFFCu;
                R(8) = R(7) + R(0);
                for (;;) {
                    R(0) = gm_u32(R(8) + 0);
                    { uint32_t a_ = R(10); R(10) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(10) < a_; }
                    CR0(ctx, R(10));
                    R(8) = R(8) - 4;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    R(4) = gm_u32(R(4) + 524);
                    R(0) = gm_u8(R(4) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(4) + 187, (uint8_t)R(0));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                }
            } else {
                R(0) = gm_u32(R(7) + 0);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = R(3) + R(0);
                R(4) = gm_u32(R(4) + 524);
                R(0) = gm_u8(R(4) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + 187, (uint8_t)R(0));
            }
        }
        R(5) = R(5) + 8;
        R(6) = R(6) + 8;
        R(7) = R(7) + 20;
        R(9) = R(9) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80B6C870: not read further (by use): calls getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e, resetAnim__Q23m2d13EmbedLayout_cFib, enableNonLoopAnim__Q23m2d13EmbedLayout_cFib, getMesRes__10dMessage_cFv, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie, fn_802AE3D0 ..; fields + 8, + 504, + 508, + 648, + 652, + 692, + 728 */
static void ebw_6c870(GM_CTX) {
    I2_FN(0x80B6C870u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(20, R(3));
    R(0) = 2;
    R(6) = sp + 120;
    R(5) = R(20);
    NV_R(29, EBW_RO_5A68);
    R(7) = sp + 72;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(5) + 660);
        R(3) = gm_u32(R(5) + 712);
        LFS(5, R(4) + 44);
        LFS(2, R(3) + 44);
        R(0) = gm_u8(R(4) + 187);
        LFS(4, R(4) + 48);
        LFS(3, R(4) + 52);
        R(0) = R(0) & 0xFEu;
        LFS(1, R(3) + 48);
        LFS(0, R(3) + 52);
        STFS(R(6) + 0, 5);
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(5) + 712);
        STFS(R(7) + 0, 2);
        R(0) = gm_u8(R(3) + 187);
        STFS(R(6) + 4, 4);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(5) + 664);
        STFS(R(7) + 4, 1);
        R(3) = gm_u32(R(5) + 716);
        STFS(R(6) + 8, 3);
        LFS(5, R(4) + 44);
        STFS(R(7) + 8, 0);
        LFS(2, R(3) + 44);
        R(0) = gm_u8(R(4) + 187);
        LFS(4, R(4) + 48);
        STFS(R(6) + 12, 5);
        R(0) = R(0) & 0xFEu;
        LFS(3, R(4) + 52);
        STFS(R(6) + 16, 4);
        LFS(1, R(3) + 48);
        LFS(0, R(3) + 52);
        STFS(R(7) + 12, 2);
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(5) + 716);
        R(5) = R(5) + 8;
        STFS(R(7) + 16, 1);
        R(0) = gm_u8(R(3) + 187);
        STFS(R(6) + 20, 3);
        R(6) = R(6) + 24;
        R(0) = R(0) & 0xFEu;
        STFS(R(7) + 20, 0);
        R(7) = R(7) + 24;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) != 0) {
        NV_R(25, R(20));
        NV_R(26, PY_PLAYER_ENTRY);
        NV_R(28, R(29) + 0);
        NV_R(27, sp + 120);
        NV_R(24, sp + 72);
        NV_R(31, R(26));
        NV_R(30, R(29) + 320);
        NV_R(23, 0);
        NV_R(22, 0);
        NV_R(21, 0);
        for (;;) {
            NV_R(19, gm_u32(R(28) + 0));
            R(3) = R(19);
            BL(0x80B6C9A8u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = rotl32(R(19), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(31) + R(0));
            R(3) = gm_u32(R(30) + R(3));
            if (CMPS(R(0), 0) != 0) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                LFS(2, R(27) + 0);
                R(4) = R(20) + R(0);
                LFS(1, R(27) + 4);
                R(3) = gm_u32(R(4) + 660);
                NV_R(23, R(23) + 1);
                LFS(0, R(27) + 8);
                NV_R(27, R(27) + 12);
                STFS(R(3) + 44, 2);
                STFS(R(3) + 48, 1);
                STFS(R(3) + 52, 0);
                R(3) = gm_u32(R(4) + 660);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
            }
            R(0) = gm_u32(R(26) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(25) + 712);
                NV_R(22, R(22) + 1);
                LFS(0, R(24) + 0);
                STFS(R(3) + 44, 0);
                LFS(0, R(24) + 4);
                STFS(R(3) + 48, 0);
                LFS(0, R(24) + 8);
                NV_R(24, R(24) + 12);
                STFS(R(3) + 52, 0);
                R(3) = gm_u32(R(25) + 712);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
            }
            NV_R(21, R(21) + 1);
            NV_R(26, R(26) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
            NV_R(25, R(25) + 4);
            NV_R(28, R(28) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = rotl32(R(23), 2) & 0xFFFFFFFCu;
        R(3) = R(29) + 336;
        R(4) = gm_u32(R(3) + R(0));
        R(0) = rotl32(R(22), 2) & 0xFFFFFFFCu;
        R(3) = R(29) + 356;
        gm_set_u32(R(20) + 752, R(23));
        R(0) = gm_u32(R(3) + R(0));
        R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(20) + 728);
        R(3) = R(20) + R(3);
        R(7) = gm_u32(R(3) + 660);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = R(20) + R(0);
        R(4) = gm_u32(R(5) + 44);
        R(3) = gm_u32(R(5) + 48);
        R(0) = gm_u32(R(5) + 52);
        R(5) = gm_u32(R(6) + 660);
        R(6) = gm_u32(R(20) + 692);
        LFS(0, R(7) + 44);
        STFS(R(6) + 44, 0);
        LFS(0, R(7) + 48);
        STFS(R(6) + 48, 0);
        LFS(0, R(7) + 52);
        STFS(R(6) + 52, 0);
        gm_set_u32(sp + 60, R(3));
        R(3) = gm_u32(R(20) + 728);
        LFS(2, R(5) + 44);
        gm_set_u32(sp + 64, R(0));
        LFS(1, sp + 60);
        STFS(R(3) + 44, 2);
        LFS(0, sp + 64);
        gm_set_u32(sp + 56, R(4));
        STFS(R(3) + 48, 1);
        STFS(sp + 56, 2);
        STFS(R(3) + 52, 0);
    }
    R(3) = R(20);
    R(4) = 1;
    R(5) = 0;
    BL(0x80B6CAF8u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(20);
    R(4) = 3;
    R(5) = 0;
    BL(0x80B6CB08u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    NV_R(19, 4);
    for (;;) {
        R(3) = R(20);
        R(4) = R(19);
        R(5) = 0;
        BL(0x80B6CB1Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(19, R(19) + 1);
        if (CMPS(R(19), 7) > 0) break;
        GM_LOOP();
    }
    R(3) = R(20);
    R(4) = 0;
    R(5) = 0;
    BL(0x80B6CB38u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    NV_R(21, 1);
    gm_set_u8(R(20) + 737, (uint8_t)R(21));
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        BL(0x80B6CB58u, hle_getMesRes__10dMessage_cFv);
        NV_R(19, R(3));
        R(3) = gm_u32(R(20) + 504);
        R(4) = R(19);
        R(5) = 102;
        R(6) = 45;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80B6CB78u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(20) + 508);
        R(4) = R(19);
        R(5) = 102;
        R(6) = 45;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80B6CB94u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(4) = gm_u32(R(20) + 504);
        R(3) = sp + 40;
        LFS(1, R(4) + 76);
        LFS(0, R(4) + 80);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        BL(0x80B6CBB0u, fn_802AE3D0);
        LFS(1, sp + 48);
        R(3) = R(20);
        LFS(0, sp + 40);
        R(4) = 1;
        R(7) = gm_u32(R(20) + 504);
        R(5) = 0;
        FS(1, F(1) - F(0));
        LFS(0, sp + 8);
        R(0) = gm_u32(R(7) + 44);
        gm_set_u32(sp + 28, R(0));
        FS(1, F(0) - F(1));
        LFS(0, R(29) + 376);
        R(6) = gm_u32(R(7) + 48);
        R(0) = gm_u32(R(7) + 52);
        FS(3, F(1) * F(0));
        LFS(0, sp + 28);
        gm_set_u32(sp + 32, R(6));
        FS(2, F(0) + F(3));
        gm_set_u32(sp + 36, R(0));
        LFS(1, sp + 32);
        STFS(R(7) + 44, 2);
        LFS(0, sp + 36);
        STFS(R(7) + 48, 1);
        STFS(R(7) + 52, 0);
        R(6) = gm_u32(R(20) + 508);
        STFS(sp + 28, 2);
        STFS(R(6) + 44, 2);
        STFS(R(6) + 48, 1);
        STFS(R(6) + 52, 0);
        R(7) = gm_u32(R(20) + 648);
        R(0) = gm_u32(R(7) + 44);
        gm_set_u32(sp + 16, R(0));
        R(6) = gm_u32(R(7) + 48);
        LFS(0, sp + 16);
        R(0) = gm_u32(R(7) + 52);
        FS(2, F(0) + F(3));
        gm_set_u32(sp + 20, R(6));
        gm_set_u32(sp + 24, R(0));
        LFS(1, sp + 20);
        STFS(R(7) + 44, 2);
        LFS(0, sp + 24);
        STFS(R(7) + 48, 1);
        STFS(R(7) + 52, 0);
        R(6) = gm_u32(R(20) + 652);
        STFS(sp + 16, 2);
        STFS(R(6) + 44, 2);
        STFS(R(6) + 48, 1);
        STFS(R(6) + 52, 0);
        BL(0x80B6CC74u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(20) + 739, (uint8_t)R(0));
        gm_set_u32(R(20) + 740, R(21));
    } else {
        R(0) = 2;
        gm_set_u32(R(20) + 740, R(0));
    }
    R(0) = 2;
    R(4) = R(20) + 44;
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 524);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 528);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 532);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 536);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 544);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 548);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 552);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 556);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(4) + 560);
        R(4) = R(4) + 40;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(20);
    BL(0x80B6CD48u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(20) + FB_PROF_NAME);
    R(3) = R(20);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6CD5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 224;
}

/* 0x80B6CD80: not read further (by use): calls isAnimOn__Q23m2d13EmbedLayout_cFi */
static void ebw_6cd80(GM_CTX) {
    I2_FN(0x80B6CD80u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80B6CD9Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(31) + 740, R(0));
    }
}

/* 0x80B6CDC0: not read further (by use): calls isAnimOn__Q23m2d13EmbedLayout_cFi */
static void ebw_6cdc0(GM_CTX) {
    I2_FN(0x80B6CDC0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80B6CDDCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = -1;
    gm_set_u32(R(31) + 756, R(0));
    R(3) = DINFO_C_M_STARTGAMEINFO;
    gm_set_u32(R(31) + 760, R(0));
    gm_set_u32(R(31) + 764, R(0));
    gm_set_u32(R(31) + 768, R(0));
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 13);
        if (CMPU(R(0), 0x29u) != 0) {
            R(0) = 3;
            gm_set_u32(R(31) + 740, R(0));
            return;
        }
    }
    R(0) = 6;
    gm_set_u32(R(31) + 740, R(0));
}

/* 0x80B6CE40: not read further (by use): calls enableNonLoopAnim__Q23m2d13EmbedLayout_cFib, ebw_6c750, execAnimations__Q23m2d13EmbedLayout_cFv, ebw_6c740; fields + 8, + 772 */
static void ebw_6ce40(GM_CTX) {
    I2_FN(0x80B6CE40u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24704);
    R(0) = R(4) & 0x80000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x40000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 772);
            R(7) = 0;
            if (CMPS(R(0), 0) != 0) {
                R(6) = 0x80350000u;
                { uint32_t ea_ = R(6) + 20048; R(0) = ld32(base, ea_); R(6) = ea_; }
                R(5) = 0x80430000u;
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(R(5) - 24536);
                    R(4) = gm_u32(R(4) + 4);
                    R(0) = gm_u32(R(4) + 80);
                    if (CMPS(R(0), 0) < 0) {
                        return;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    gm_set_u32(R(3) + 756, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(7) = 1;
                    }
                }
                R(0) = gm_u32(R(6) + 4);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(R(5) - 24536);
                    R(4) = gm_u32(R(4) + 8);
                    R(0) = gm_u32(R(4) + 80);
                    if (CMPS(R(0), 0) < 0) {
                        return;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    gm_set_u32(R(3) + 760, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(7) = 1;
                    }
                }
                R(0) = gm_u32(R(6) + 8);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(R(5) - 24536);
                    R(4) = gm_u32(R(4) + 12);
                    R(0) = gm_u32(R(4) + 80);
                    if (CMPS(R(0), 0) < 0) {
                        return;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    gm_set_u32(R(3) + 764, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(7) = 1;
                    }
                }
                R(0) = gm_u32(R(6) + 12);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(R(5) - 24536);
                    R(4) = gm_u32(R(4) + 16);
                    R(0) = gm_u32(R(4) + 80);
                    if (CMPS(R(0), 0) < 0) {
                        return;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    gm_set_u32(R(3) + 768, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(7) = 1;
                    }
                }
            }
            if (CMPS(R(7), 0) != 0) {
                R(3) = R(31);
                R(4) = 3;
                R(5) = 0;
                BL(0x80B6CF70u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                R(3) = R(31);
                BL(0x80B6CF78u, hle_fn_4_4FD00);
                R(3) = R(31);
                BL(0x80B6CF80u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
                R(12) = gm_u32(R(31) + FB_PROF_NAME);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B6CF94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 4;
                gm_set_u32(R(31) + 740, R(0));
                return;
            }
            R(3) = R(31);
            BL(0x80B6CFA8u, hle_fn_4_4FCF0);
            R(0) = 7;
            gm_set_u32(R(31) + 740, R(0));
            return;
        }
    }
    R(3) = R(31);
    BL(0x80B6CE74u, hle_fn_4_4FCF0);
    R(0) = 7;
    gm_set_u32(R(31) + 740, R(0));
}

/* 0x80B6CFD0: not read further (by use): calls isAnimOn__Q23m2d13EmbedLayout_cFi, enableNonLoopAnim__Q23m2d13EmbedLayout_cFib */
static void ebw_6cfd0(GM_CTX) {
    I2_FN(0x80B6CFD0u);
    R(4) = -1;
    NV_R(29, R(3));
    BL(0x80B6CFF4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, 0);
        NV_R(31, PY_PLAYER_ENTRY);
        for (;;) {
            R(0) = gm_u32(R(31) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29);
                R(4) = R(30) + 4;
                R(5) = 0;
                BL(0x80B6D024u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        R(0) = 5;
        gm_set_u32(R(29) + 740, R(0));
    }
}

/* 0x80B6D060: not read further (by use): calls isAnimOn__Q23m2d13EmbedLayout_cFi, ebw_6c740 */
static void ebw_6d060(GM_CTX) {
    I2_FN(0x80B6D060u);
    R(4) = -1;
    NV_R(31, R(3));
    BL(0x80B6D07Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80B6D08Cu, hle_fn_4_4FCF0);
        R(0) = 7;
        gm_set_u32(R(31) + 740, R(0));
    }
}

/* 0x80B6D0B0: not read further (by use): calls isAnimOn__Q23m2d13EmbedLayout_cFi, ebw_6c740 */
static void ebw_6d0b0(GM_CTX) {
    I2_FN(0x80B6D0B0u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80B6D0CCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80B6D0DCu, hle_fn_4_4FCF0);
        R(0) = 7;
        gm_set_u32(R(31) + 740, R(0));
    }
}

/* 0x80B6D100: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6d100(GM_CTX) {
    return;
}

/* 0x80B6D110: not read further (by use): calls __register_global_object */
static void ebw_6d110(GM_CTX) {
    I2_FN(0x80B6D110u);
    gptr sp = gm_frame_sp;
    R(5) = EBW_RO_5A68;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 380);
    R(6) = EBW_DATA_8288;
    LFS(1, R(5) + 384);
    LFS(0, R(5) + 388);
    R(0) = gm_u32(OBJ_INIT_12);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_EBW_6D1A0;
    R(5) = EBW_BSS_E2D8;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80B6D174u, __register_global_object_80B1CAC0);
    R(4) = 0x80430000u;
    R(3) = 0x80B90000u;
    R(0) = gm_u32(OBJ_INIT_G);
    gm_set_u32(EBW_BSS_E2E4, R(0));
}

/* 0x80B6D1A0: not read further (by use): calls __destroy_arr */
static void ebw_6d1a0(GM_CTX) {
    R(3) = EBW_DATA_8288;
    R(5) = 36;
    R(4) = FN_EBW_6D1C0;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80B6D1C0: not read further (by use): calls __dl__FPv */
static void ebw_6d1c0(GM_CTX) {
    I2_FN(0x80B6D1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B6D1E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80B6D200: not read further (by use): no calls */
static void ebw_6d200(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    LFS(0, F_0_5BF8);
    R(0) = 0;
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(R(3) + 36, 0);
    gm_set_u8(R(3) + 41, (uint8_t)R(0));
}

/* 0x80B6D250: not read further (by use): no calls; fields + 41 */
static void ebw_6d250(GM_CTX) {
    GM_FN(0x80B6D250u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 41);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80B70000u;
        R(0) = 1;
        LFS(0, F_0_5BF8);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 12, 0);
        STFS(R(3) + 16, 0);
        STFS(R(3) + 20, 0);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 44, 1);
        STFS(R(3) + 48, 2);
        STFS(R(3) + 52, 3);
        STFS(R(3) + 56, 4);
        gm_set_u8(R(3) + 41, (uint8_t)R(0));
    }
}

/* 0x80B6D2C0: not read further (by use): no calls */
static void ebw_6d2c0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    LFS(0, F_0_5BF8);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(R(3) + 36, 0);
}

/* 0x80B6D310: not read further (by use): calls fn_80160AE0, PSVECMag; fields + 0, + 4, + 8, + 12, + 16, + 20, + 36, + 44 */
static void ebw_6d310(GM_CTX) {
    I2_FN(0x80B6D310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = R(31);
    LFS(0, R(3) + 20);
    LFS(2, R(3) + 16);
    LFS(1, R(3) + 12);
    STFS(sp + 32, 1);
    LFS(1, R(3) + 44);
    STFS(sp + 36, 2);
    LFS(2, R(3) + 48);
    LFS(3, R(3) + 52);
    R(3) = R(3) + 12;
    STFS(sp + 40, 0);
    BL(0x80B6D354u, hle_fn_80160AE0);
    LFS(2, R(31) + 20);
    R(3) = sp + 8;
    LFS(1, sp + 40);
    LFS(0, R(31) + FB_PROF_NAME);
    FS(4, F(2) - F(1));
    LFS(3, R(31) + 16);
    FS(6, F(2) - F(0));
    LFS(1, sp + 36);
    LFS(0, R(31) + FB_PARAM);
    FS(5, F(3) - F(1));
    FS(3, F(3) - F(0));
    LFS(2, R(31) + 12);
    LFS(1, sp + 32);
    LFS(0, R(31) + 0);
    FS(1, F(2) - F(1));
    STFS(R(31) + 28, 5);
    FS(0, F(2) - F(0));
    STFS(R(31) + 24, 1);
    STFS(R(31) + 32, 4);
    STFS(sp + 20, 1);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    STFS(sp + 16, 6);
    BL(0x80B6D3BCu, PSVECMag_801C14C0);
    LFS(2, R(31) + 36);
    LFS(0, R(31) + 56);
    FS(0, F(2) * F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 40, (uint8_t)R(0));
    }
}

/* 0x80B6D400: not read further (by use): calls ebw_thunk_6ddb0 */
static void ebw_6d400(GM_CTX) {
    I2_FN(0x80B6D400u);
    R(6) = 0x80B70000u;
    R(5) = 0;
    R(0) = -1;
    LFS(0, F_0_5C00);
    R(6) = EBW_DATA_8DD4;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(3) + FB_PROF_NAME, R(4));
    STFS(R(3) + 28, 0);
    STFS(R(3) + 32, 0);
    gm_set_u8(R(3) + 80, (uint8_t)R(5));
    gm_set_u32(R(3) + 92, R(0));
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 20, R(5));
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 24, R(5));
    BL(0x80B6D458u, hle_fn_4_51360);
    R(3) = R(31);
}

/* 0x80B6D470: not read further (by use): calls fn_80106200, __dl__FPv */
static void ebw_6d470(GM_CTX) {
    I2_FN(0x80B6D470u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        R(4) = EBW_DATA_8DD4;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(31, 0);
        for (;;) {
            R(3) = R(28) + R(31);
            R(3) = gm_u32(R(3) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 1;
                BL(0x80B6D4C8u, hle_fn_80106200);
            }
            R(3) = R(28) + R(31);
            R(3) = gm_u32(R(3) + 20);
            if (CMPS(R(3), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + 8);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B6D4F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 2) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x80B6D510u, __dl__FPv_802B9280);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80B6D540: not read further (by use): calls ebw_6dc50; fields + 44 */
static void ebw_6d540(GM_CTX) {
    I2_FN(0x80B6D540u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80B6D55Cu, hle_fn_4_51200);
    R(3) = 0x80B70000u;
    R(4) = 13;
    LFS(0, F_0_5C00);
    R(0) = -1;
    gm_set_u32(R(31) + 36, R(4));
    st16(base, (R(31) + 44), R(0));
    STFS(R(31) + 48, 0);
}

/* 0x80B6D590: not read further (by use): calls ebw_6dd90, fn_800F69F0, fn_800F6AB0, fn_2_18B0B0, fn_80105410, ebw_6e110 ..; fields + 8, + 12, + 36, + 52 */
static void ebw_6d590(GM_CTX) {
    I2_FN(0x80B6D590u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = EBW_RO_5C00;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 36);
    NV_R(31, gm_u32(WCAMERA_P));
    if (CMPU(R(0), 0x10u) > 0) {
        R(3) = R(30);
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = EBW_DATA_8D90;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80B6D5E8u: {
        R(4) = R(29);
        R(3) = sp + 56;
        R(5) = 0;
        BL(0x80B6D5F8u, hle_fn_4_51340);
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        R(5) = EBW_DATA_8AF4;
        LFS(3, R(3) + 1624);
        R(4) = sp + 56;
        LFS(1, R(5) + 568);
        R(7) = D_80377DE0;
        LFS(0, R(5) + 572);
        FS(2, F(1) * F(3));
        R(6) = (int16_t)ld16(base, (R(5) + 564));
        LFS(1, R(5) + 560);
        FS(3, F(0) * F(3));
        R(5) = 0;
        BL(0x80B6D634u, hle_fn_800F69F0);
        R(0) = 2;
        gm_set_u32(R(29) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D640u: {
        R(3) = gm_u32(R(3) + 8);
        BL(0x80B6D648u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(0) = 13;
        gm_set_u32(R(29) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D65Cu: {
        R(3) = gm_u32(R(3) + 8);
        R(4) = 0;
        LFS(1, R(5) + 4);
        LFS(2, R(5) + 8);
        LFS(3, R(5) + 0);
        BL(0x80B6D674u, hle_fn_2_18B0B0);
        R(0) = 15;
        gm_set_u32(R(29) + 36, R(0));
        R(4) = gm_u32(R(29) + FB_PROF_NAME);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        R(6) = R(4) + 420;
        R(4) = 75;
        R(7) = EBW_DATA_8D80;
        R(5) = 0;
        R(8) = 1;
        R(9) = 1;
        BL(0x80B6D6A8u, hle_fn_80105410);
        gm_set_u32(R(29) + 92, R(3));
        R(3) = R(30);
        return;
    }
    case 0x80B6D6B0u: {
        R(4) = EBW_DATA_8AF4;
        R(4) = (int16_t)ld16(base, (R(4) + 530));
        BL(0x80B6D6C0u, hle_fn_4_516C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(3) = 644;
        R(4) = 0;
        BL(0x80B6D6D4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(0, R(3) + 172);
        R(6) = 2;
        STFS(R(29) + 56, 0);
        R(5) = R(29) + 56;
        R(4) = 0;
        R(0) = 14;
        LFS(0, R(3) + 176);
        STFS(R(29) + 60, 0);
        LFS(0, R(3) + 180);
        STFS(R(29) + 64, 0);
        gm_set_u32(R(31) + 1540, R(6));
        gm_set_u32(R(31) + 1524, R(5));
        gm_set_u32(R(31) + 1520, R(4));
        gm_set_u8(R(31) + 1572, (uint8_t)R(4));
        gm_set_u32(R(31) + 1544, R(4));
        gm_set_u32(R(29) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D718u: {
        R(3) = gm_u32(R(3) + 8);
        R(4) = 0;
        BL(0x80B6D724u, hle_fn_2_18B210);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1524);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(29);
                R(4) = 70;
                BL(0x80B6D744u, hle_fn_4_516C0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 12;
                    gm_set_u32(R(29) + 36, R(0));
                    R(0) = 7;
                    R(3) = R(29) + 56;
                    gm_set_u32(R(31) + 1540, R(0));
                    R(0) = 0;
                    gm_set_u32(R(31) + 1524, R(3));
                    gm_set_u32(R(31) + 1520, R(0));
                    gm_set_u8(R(31) + 1572, (uint8_t)R(0));
                    gm_set_u32(R(31) + 1544, R(0));
                }
            }
        }
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        R(0) = gm_u8(R(3) + 292);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(4) = 0;
        BL(0x80B6D78Cu, hle_fn_2_18B210);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(3) = R(29);
        BL(0x80B6D79Cu, hle_fn_4_51700);
        R(3) = 0;
        BL(0x80B6D7A4u, hle_fn_2_170980);
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        R(0) = 0;
        gm_set_u8(R(3) + 292, (uint8_t)R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D7B4u: {
        NV_R(28, 0x80B90000u);
        NV_R(31, R(28) - 29964);
        R(4) = (int16_t)ld16(base, (R(31) + 524));
        BL(0x80B6D7C4u, hle_fn_4_516C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        LFS(1, R(28) - 29964);
        R(3) = sp + 68;
        LFS(0, R(31) + 4);
        R(4) = gm_u32(R(29) + 12);
        FS(1, F(1) + F(0));
        BL(0x80B6D7E4u, hle_fn_80106B40);
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        LFS(2, sp + 76);
        LFS(0, R(3) + 180);
        LFS(1, sp + 68);
        FS(2, F(2) - F(0));
        LFS(0, R(3) + 172);
        LFS(3, sp + 72);
        FS(1, F(1) - F(0));
        LFS(0, R(3) + 176);
        STFS(sp + 52, 2);
        FS(0, F(3) - F(0));
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        BL(0x80B6D81Cu, hle_fn_801611C0);
        R(5) = gm_u32(R(29) + FB_PROF_NAME);
        R(4) = (int16_t)R(3);
        R(3) = (int16_t)ld16(base, (R(31) + 526));
        R(0) = 6;
        R(5) = (int16_t)ld16(base, (R(5) + 258));
        R(4) = R(4) - R(5);
        gm_set_u32(R(29) + 36, R(0));
        R(0) = divw((int32_t)R(4), (int32_t)R(3));
        st16(base, (R(29) + 52), R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D844u: {
        R(4) = EBW_DATA_8AF4;
        R(4) = (int16_t)ld16(base, (R(4) + 526));
        BL(0x80B6D854u, hle_fn_4_516C0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 7;
            gm_set_u32(R(29) + 36, R(0));
        }
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        R(5) = 1;
        R(4) = (int16_t)ld16(base, (R(29) + 52));
        BL(0x80B6D874u, hle_fn_800F64C0);
        R(3) = R(30);
        return;
    }
    case 0x80B6D878u: {
        R(4) = EBW_DATA_8AF4;
        R(4) = (int16_t)ld16(base, (R(4) + 532));
        BL(0x80B6D888u, hle_fn_4_516C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(0) = 8;
        gm_set_u32(R(29) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6D89Cu: {
        R(4) = EBW_DATA_8AF4;
        R(4) = (int16_t)ld16(base, (R(4) + 526));
        R(0) = rotl32(R(4), 1) & 0x1u;
        R(0) = R(0) + R(4);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        BL(0x80B6D8B8u, hle_fn_4_516C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(0) = 9;
        gm_set_u32(R(29) + 36, R(0));
        R(3) = 644;
        R(4) = 0;
        BL(0x80B6D8D4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(0, R(3) + 172);
        R(6) = 2;
        STFS(R(29) + 56, 0);
        R(5) = R(29) + 56;
        R(0) = 0;
        R(4) = 1;
        LFS(0, R(3) + 176);
        STFS(R(29) + 60, 0);
        LFS(0, R(3) + 180);
        STFS(R(29) + 64, 0);
        gm_set_u32(R(31) + 1540, R(6));
        gm_set_u32(R(31) + 1524, R(5));
        gm_set_u32(R(31) + 1520, R(0));
        gm_set_u8(R(31) + 1572, (uint8_t)R(0));
        gm_set_u32(R(31) + 1544, R(0));
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        BL(0x80B6D918u, hle_fn_2_18B000);
        R(3) = R(30);
        return;
    }
    case 0x80B6D91Cu: {
        R(4) = 0;
        BL(0x80B6D924u, hle_fn_4_51220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 10;
            gm_set_u32(R(29) + 36, R(0));
            R(3) = gm_u32(R(29) + FB_PROF_NAME);
            R(4) = 1;
            BL(0x80B6D940u, hle_fn_2_18B000);
        }
        R(3) = 644;
        R(4) = 0;
        BL(0x80B6D94Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(5) = gm_u32(R(29) + FB_PROF_NAME);
        R(4) = R(29) + 68;
        LFS(5, R(3) + 180);
        LFS(4, R(3) + 176);
        LFS(3, R(3) + 172);
        R(3) = R(5);
        LFS(2, R(5) + 180);
        LFS(1, R(5) + 176);
        LFS(0, R(5) + 172);
        FS(2, F(5) - F(2));
        FS(1, F(4) - F(1));
        STFS(sp + 32, 3);
        FS(0, F(3) - F(0));
        STFS(sp + 36, 4);
        STFS(sp + 40, 5);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
        STFS(R(29) + 68, 0);
        STFS(R(29) + 72, 1);
        STFS(R(29) + 76, 2);
        BL(0x80B6D9A4u, hle_fn_800F6410);
        R(3) = R(30);
        return;
    }
    case 0x80B6D9A8u: {
        R(3) = 644;
        R(4) = 0;
        BL(0x80B6D9B4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(3, R(3) + 180);
        LFS(1, R(3) + 176);
        R(8) = EBW_DATA_8AF4;
        LFS(0, R(3) + 172);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        R(7) = R(29) + 68;
        LFS(2, R(8) + 548);
        R(5) = 0;
        STFS(sp + 12, 1);
        LFS(0, R(8) + 552);
        STFS(sp + 16, 3);
        R(6) = (int16_t)ld16(base, (R(8) + 544));
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        LFS(1, R(8) + 540);
        LFS(3, R(3) + 1624);
        FS(2, F(2) * F(3));
        FS(3, F(0) * F(3));
        BL(0x80B6DA04u, hle_fn_800F69F0);
        R(0) = 11;
        gm_set_u32(R(29) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6DA10u: {
        R(3) = gm_u32(R(3) + 8);
        BL(0x80B6DA18u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(0) = 12;
        gm_set_u32(R(29) + 36, R(0));
        R(4) = gm_u32(R(29) + FB_PROF_NAME);
        R(5) = 0;
        R(3) = 7;
        R(0) = R(29) + 56;
        gm_set_u8(R(4) + 292, (uint8_t)R(5));
        gm_set_u32(R(31) + 1540, R(3));
        gm_set_u32(R(31) + 1524, R(0));
        gm_set_u32(R(31) + 1520, R(5));
        gm_set_u8(R(31) + 1572, (uint8_t)R(5));
        gm_set_u32(R(31) + 1544, R(5));
        R(3) = R(30);
        return;
    }
    case 0x80B6DA54u: {
        R(0) = gm_u32(R(31) + 1524);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            return;
        }
        R(0) = 16;
        gm_set_u32(R(3) + 36, R(0));
        R(3) = R(30);
        return;
    }
    case 0x80B6DA6Cu: {
        NV_R(30, 1);
    }
    case 0x80B6DA70u: {
        R(3) = R(30);
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80B6DAA0: not read further (by use): calls fn_2_18B0B0, fn_80105410; fields + 8, + 44 */
static void ebw_6daa0(GM_CTX) {
    I2_FN(0x80B6DAA0u);
    R(4) = 1;
    R(5) = EBW_RO_5C00;
    LFS(1, R(5) + 4);
    NV_R(31, R(3));
    LFS(2, R(5) + 8);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    LFS(3, R(5) + 0);
    BL(0x80B6DAD4u, hle_fn_2_18B0B0);
    R(4) = gm_u32(R(31) + FB_PROF_NAME);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(6) = R(4) + 420;
    R(4) = 76;
    R(7) = EBW_DATA_8D80;
    R(5) = 0;
    R(8) = 1;
    R(9) = 1;
    BL(0x80B6DB00u, hle_fn_80105410);
    R(0) = -1;
    gm_set_u32(R(31) + 92, R(3));
    st16(base, (R(31) + 44), R(0));
}

/* 0x80B6DB20: not read further (by use): calls ebw_6e110 */
static void ebw_6db20(GM_CTX) {
    R(4) = EBW_DATA_8AF4;
    R(4) = (int16_t)ld16(base, (R(4) + 636));
    hle_fn_4_516C0(ctx, base); return;
}

/* 0x80B6DB30: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6db30(GM_CTX) {
    return;
}

/* 0x80B6DB40: not read further (by use): calls ebw_6e110, fn_2_18B0B0, fn_80105410; fields + 8 */
static void ebw_6db40(GM_CTX) {
    I2_FN(0x80B6DB40u);
    R(4) = EBW_DATA_8AF4;
    NV_R(31, EBW_RO_5C00);
    NV_R(30, R(3));
    R(4) = (int16_t)ld16(base, (R(4) + 638));
    BL(0x80B6DB70u, hle_fn_4_516C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + FB_PROF_NAME);
        R(4) = 2;
        LFS(1, R(31) + 4);
        LFS(2, R(31) + 8);
        LFS(3, R(31) + 0);
        BL(0x80B6DB90u, hle_fn_2_18B0B0);
        R(4) = gm_u32(R(30) + FB_PROF_NAME);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        R(6) = R(4) + 420;
        R(4) = 77;
        R(7) = EBW_DATA_8D80;
        R(5) = 0;
        R(8) = 1;
        R(9) = 1;
        BL(0x80B6DBBCu, hle_fn_80105410);
        gm_set_u32(R(30) + 92, R(3));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80B6DBF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6dbf0(GM_CTX) {
    return;
}

/* 0x80B6DC00: not read further (by use): calls fn_2_18B210, ebw_6e150; fields + 8 */
static void ebw_6dc00(GM_CTX) {
    I2_FN(0x80B6DC00u);
    R(4) = 2;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    BL(0x80B6DC20u, hle_fn_2_18B210);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B6DC30u, hle_fn_4_51700);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80B6DC50: not read further (by use): calls fn_80103DB0 */
static void ebw_6dc50(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = -1;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 20);
    hle_fn_80103DB0(ctx, base); return;
}

/* 0x80B6DC70: not read further (by use): calls fn_80103B40, fn_80103C80, fn_801C1650, sqrt__Q23EGG7Math_f_Ff, fn_800F6410; fields + 8 */
static void ebw_6dc70(GM_CTX) {
    I2_FN(0x80B6DC70u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    NV_R(29, R(3));
    R(3) = R(3) + R(0);
    NV_R(31, gm_u32(R(3) + 20));
    R(3) = R(31);
    BL(0x80B6DCA0u, hle_fn_80103B40);
    R(5) = gm_u32(R(29) + FB_PROF_NAME);
    NV_R(30, R(3));
    R(4) = R(31);
    R(3) = sp + 20;
    LFS(0, R(5) + 180);
    LFS(1, R(5) + 176);
    LFS(2, R(5) + 172);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    BL(0x80B6DCCCu, hle_fn_80103C80);
    R(5) = gm_u32(R(29) + FB_PROF_NAME);
    R(3) = sp + 44;
    LFS(0, sp + 20);
    R(4) = sp + 32;
    STFS(R(5) + 172, 0);
    LFS(0, sp + 24);
    STFS(R(5) + 176, 0);
    LFS(0, sp + 28);
    STFS(R(5) + 180, 0);
    R(5) = gm_u32(R(29) + FB_PROF_NAME);
    LFS(0, R(5) + 180);
    LFS(1, R(5) + 176);
    LFS(2, R(5) + 172);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x80B6DD10u, fn_801C1650);
    BL(0x80B6DD14u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80B70000u;
    LFS(0, F_0_5C00);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, sp + 40);
        R(4) = R(29) + 68;
        LFS(0, sp + 52);
        LFS(3, sp + 36);
        FS(4, F(1) - F(0));
        LFS(2, sp + 48);
        LFS(1, sp + 32);
        LFS(0, sp + 44);
        FS(2, F(3) - F(2));
        STFS(sp + 16, 4);
        FS(0, F(1) - F(0));
        R(3) = gm_u32(R(29) + FB_PROF_NAME);
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(R(29) + 68, 0);
        STFS(R(29) + 72, 2);
        STFS(R(29) + 76, 4);
        BL(0x80B6DD6Cu, hle_fn_800F6410);
    }
    R(3) = R(30);
}

/* 0x80B6DD90: not read further (by use): calls fn_80106B40 */
static void ebw_6dd90(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = 0x80B70000u;
    R(4) = R(4) + R(0);
    LFS(1, F_0_5C00);
    R(4) = gm_u32(R(4) + 12);
    hle_fn_80106B40(ctx, base); return;
}

/* 0x80B6DDB0: a tail call to fn_4_51370 (no StateID or vtable here refers to it) (by use) */
static void ebw_thunk_6ddb0(GM_CTX) {
    hle_fn_4_51370(ctx, base); return;
}

/* 0x80B6DDC0: not read further (by use): calls ebw_6de80, ebw_6e040 */
static void ebw_6ddc0(GM_CTX) {
    I2_FN(0x80B6DDC0u);
    R(7) = 0x80B90000u;
    NV_R(28, R(3));
    R(0) = gm_u8(EBW_BSS_E300);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B90000u;
        R(4) = 0x80B90000u;
        R(5) = 0x80B90000u;
        R(6) = gm_u32(EBW_DATA_8AA8);
        R(0) = 1;
        R(4) = gm_u32(R(4) - 30020);
        R(3) = R(5) - 7432;
        gm_set_u32(EBW_BSS_E2F8, R(6));
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u8(R(7) - 7424, (uint8_t)R(0));
    }
    NV_R(30, R(28));
    NV_R(31, EBW_BSS_E2F8);
    NV_R(29, 0);
    for (;;) {
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80B6DE38u, hle_fn_4_51430);
        R(5) = gm_u32(R(30) + 12);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80B6DE48u, hle_fn_4_515F0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80B6DE80: not read further (by use): calls fn_80100530, __nw__FUl, fn_80105FD0, fn_801006E0, fn_80106D10, fn_80106280 .. */
static void ebw_6de80(GM_CTX) {
    I2_FN(0x80B6DE80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(6) = 0x80430000u;
    NV_R(28, R(5));
    NV_R(29, gm_u32(AWMMAP_P));
    NV_R(27, R(3));
    NV_R(31, R(4));
    R(4) = R(28);
    R(3) = R(29);
    R(5) = 0;
    BL(0x80B6DEB8u, hle_fn_80100530);
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 96);
        NV_R(30, R(30) + 1);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + R(0);
            continue;
        }
        R(3) = 0;
    }
    if (CMPS(R(30), 2) > 0) {
        R(3) = 24;
        BL(0x80B6DEF4u, __nw__FUl_802B9210);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(5) = EBW_DATA_8AF4;
            R(4) = R(30) - 2;
            R(6) = R(5) + R(0);
            R(5) = gm_u32(R(5) + 508);
            LFS(1, R(6) + 20);
            BL(0x80B6DF20u, hle_fn_80105FD0);
            R(0) = R(3);
        }
        R(4) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(3) = R(29);
        NV_R(30, R(27) + R(4));
        R(5) = 0;
        gm_set_u32(R(30) + 12, R(0));
        R(4) = R(28);
        BL(0x80B6DF40u, hle_fn_80100530);
        R(0) = gm_u32(R(3) + 8);
        NV_R(31, R(3));
        R(3) = R(29);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(31) + R(0);
        } else {
            R(4) = 0;
        }
        R(5) = sp + 8;
        BL(0x80B6DF68u, hle_fn_801006E0);
        R(3) = gm_u32(R(30) + 12);
        R(4) = sp + 8;
        BL(0x80B6DF74u, hle_fn_80106D10);
        R(0) = gm_u32(R(31) + 96);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, R(31) + R(0));
        } else {
            NV_R(31, 0);
        }
        NV_R(28, 0);
        for (;;) {
            if (CMPS(R(31), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(31) + 8);
            R(3) = R(29);
            if (CMPS(R(0), 0) != 0) {
                R(4) = R(31) + R(0);
            } else {
                R(4) = 0;
            }
            R(5) = sp + 8;
            BL(0x80B6DFB8u, hle_fn_801006E0);
            R(0) = gm_u32(R(31) + 96);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(31) + R(0);
            } else {
                R(0) = 0;
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(30) + 12);
                R(4) = R(28);
                NV_R(28, R(28) + 1);
                R(5) = sp + 8;
                BL(0x80B6DFECu, hle_fn_80106280);
            } else {
                R(3) = gm_u32(R(30) + 12);
                R(4) = sp + 8;
                BL(0x80B6DFFCu, hle_fn_80106D30);
            }
            R(0) = gm_u32(R(31) + 96);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, R(31) + R(0));
                continue;
            }
            NV_R(31, 0);
        }
        R(3) = gm_u32(R(30) + 12);
        BL(0x80B6E024u, hle_fn_801062B0);
    }
    R(11) = sp + 48;
}

/* 0x80B6E040: not read further (by use): calls __nw__FUl, fn_80103AC0, fn_80103D40 */
static void ebw_6e040(GM_CTX) {
    I2_FN(0x80B6E040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = 56;
    BL(0x80B6E06Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B6E078u, hle_fn_80103AC0);
    }
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(7) = 0x80B90000u;
    R(8) = R(29) + R(0);
    R(5) = 0x80370000u;
    gm_set_u32(R(8) + 20, R(3));
    R(6) = R(7) - 29964;
    R(3) = R(5) + 32200;
    R(4) = sp + 8;
    LFS(0, R(6) + 16);
    LFS(6, F_5_8AF4);
    FU(0) = fctiw_bits(F(0), 1);
    LFS(5, R(6) + 4);
    LFS(4, R(6) + 8);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    LFS(3, R(6) + 12);
    R(0) = gm_u32(sp + 52);
    LFS(2, R(5) + 32200);
    LFS(1, R(3) + 4);
    LFS(0, R(3) + 8);
    gm_set_u32(sp + 8, R(31));
    STFS(sp + 12, 6);
    STFS(sp + 16, 5);
    STFS(sp + 20, 4);
    gm_set_u32(sp + 24, R(0));
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    R(3) = gm_u32(R(8) + 20);
    BL(0x80B6E0F0u, hle_fn_80103D40);
}

/* 0x80B6E110: not read further (by use): no calls; fields + 44 */
static void ebw_6e110(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + 44));
    if (CMPS(R(0), -1) == 0) {
        st16(base, (R(3) + 44), R(4));
    }
    R(4) = (int16_t)ld16(base, (R(3) + 44));
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 44), R(0));
    } else {
        R(0) = -1;
        st16(base, (R(3) + 44), R(0));
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80B6E150: not read further (by use): calls endSound__14dWmSeManager_cFi; fields + 92 */
static void ebw_6e150(GM_CTX) {
    I2_FN(0x80B6E150u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 92);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        BL(0x80B6E17Cu, hle_endSound__14dWmSeManager_cFi);
        R(0) = -1;
        gm_set_u32(R(31) + 92, R(0));
    }
}

/* 0x80B6E1A0: not read further (by use): calls __register_global_object */
static void ebw_6e1a0(GM_CTX) {
    I2_FN(0x80B6E1A0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(0) = gm_u32(OBJ_INIT_12);
    R(6) = EBW_DATA_8AD0;
    NV_R(31, EBW_RO_5C00);
    R(4) = FN_EBW_6E620;
    LFS(2, R(31) + 12);
    NV_R(30, EBW_BSS_E2E8);
    LFS(1, R(31) + 16);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 20);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 488, 2);
    STFS(sp + 492, 1);
    STFS(sp + 496, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80B6E210u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(30) + 25);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 0);
        R(3) = EBW_DATA_8AF4;
        STFS(sp + 476, 0);
        STFS(sp + 480, 0);
        STFS(sp + 484, 0);
        STFS(R(3) + 28, 0);
        STFS(R(3) + 32, 0);
        STFS(R(3) + 36, 0);
        STFS(sp + 464, 0);
        STFS(sp + 468, 0);
        STFS(sp + 472, 0);
        STFS(R(3) + 40, 0);
        STFS(R(3) + 44, 0);
        STFS(R(3) + 48, 0);
        STFS(sp + 452, 0);
        STFS(sp + 456, 0);
        STFS(sp + 460, 0);
        STFS(R(3) + 52, 0);
        STFS(R(3) + 56, 0);
        STFS(R(3) + 60, 0);
        STFS(sp + 440, 0);
        STFS(sp + 444, 0);
        STFS(sp + 448, 0);
        STFS(R(3) + 64, 0);
        STFS(R(3) + 68, 0);
        STFS(R(3) + 72, 0);
        STFS(sp + 428, 0);
        STFS(sp + 432, 0);
        STFS(sp + 436, 0);
        STFS(R(3) + 76, 0);
        STFS(R(3) + 80, 0);
        STFS(R(3) + 84, 0);
        STFS(sp + 416, 0);
        STFS(sp + 420, 0);
        STFS(sp + 424, 0);
        STFS(R(3) + 88, 0);
        STFS(R(3) + 92, 0);
        STFS(R(3) + 96, 0);
        STFS(sp + 404, 0);
        STFS(sp + 408, 0);
        STFS(sp + 412, 0);
        STFS(R(3) + 100, 0);
        STFS(R(3) + 104, 0);
        STFS(R(3) + 108, 0);
        STFS(sp + 392, 0);
        STFS(sp + 396, 0);
        STFS(sp + 400, 0);
        STFS(R(3) + 112, 0);
        STFS(R(3) + 116, 0);
        STFS(R(3) + 120, 0);
        STFS(sp + 380, 0);
        STFS(sp + 384, 0);
        STFS(sp + 388, 0);
        STFS(R(3) + 124, 0);
        STFS(R(3) + 128, 0);
        STFS(R(3) + 132, 0);
        STFS(sp + 368, 0);
        STFS(sp + 372, 0);
        STFS(sp + 376, 0);
        STFS(R(3) + 136, 0);
        STFS(R(3) + 140, 0);
        STFS(R(3) + 144, 0);
        STFS(sp + 356, 0);
        STFS(sp + 360, 0);
        STFS(sp + 364, 0);
        STFS(R(3) + 148, 0);
        STFS(R(3) + 152, 0);
        STFS(R(3) + 156, 0);
        STFS(sp + 344, 0);
        STFS(sp + 348, 0);
        STFS(sp + 352, 0);
        STFS(R(3) + 160, 0);
        STFS(R(3) + 164, 0);
        STFS(R(3) + 168, 0);
        STFS(sp + 332, 0);
        STFS(sp + 336, 0);
        STFS(sp + 340, 0);
        STFS(R(3) + 172, 0);
        STFS(R(3) + 176, 0);
        STFS(R(3) + 180, 0);
        STFS(sp + 320, 0);
        STFS(sp + 324, 0);
        STFS(sp + 328, 0);
        STFS(R(3) + 184, 0);
        STFS(R(3) + 188, 0);
        STFS(R(3) + 192, 0);
        STFS(sp + 308, 0);
        STFS(sp + 312, 0);
        STFS(sp + 316, 0);
        STFS(R(3) + 196, 0);
        STFS(R(3) + 200, 0);
        STFS(R(3) + 204, 0);
        STFS(sp + 296, 0);
        STFS(sp + 300, 0);
        STFS(sp + 304, 0);
        STFS(R(3) + 208, 0);
        STFS(R(3) + 212, 0);
        STFS(R(3) + 216, 0);
        STFS(sp + 284, 0);
        STFS(sp + 288, 0);
        STFS(sp + 292, 0);
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
        STFS(sp + 272, 0);
        STFS(sp + 276, 0);
        STFS(sp + 280, 0);
        STFS(R(3) + 232, 0);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        STFS(sp + 260, 0);
        STFS(sp + 264, 0);
        STFS(sp + 268, 0);
        STFS(R(3) + 244, 0);
        STFS(R(3) + 248, 0);
        STFS(R(3) + 252, 0);
        STFS(sp + 248, 0);
        STFS(sp + 252, 0);
        STFS(sp + 256, 0);
        STFS(R(3) + 256, 0);
        STFS(R(3) + 260, 0);
        STFS(R(3) + 264, 0);
        STFS(sp + 236, 0);
        STFS(sp + 240, 0);
        STFS(sp + 244, 0);
        STFS(R(3) + 268, 0);
        STFS(R(3) + 272, 0);
        STFS(R(3) + 276, 0);
        STFS(sp + 224, 0);
        STFS(sp + 228, 0);
        STFS(sp + 232, 0);
        STFS(R(3) + 280, 0);
        STFS(R(3) + 284, 0);
        STFS(R(3) + 288, 0);
        STFS(sp + 212, 0);
        STFS(sp + 216, 0);
        STFS(sp + 220, 0);
        STFS(R(3) + 292, 0);
        STFS(R(3) + 296, 0);
        STFS(R(3) + 300, 0);
        STFS(sp + 200, 0);
        STFS(sp + 204, 0);
        STFS(sp + 208, 0);
        STFS(R(3) + 304, 0);
        STFS(R(3) + 308, 0);
        STFS(R(3) + 312, 0);
        STFS(sp + 188, 0);
        STFS(sp + 192, 0);
        STFS(sp + 196, 0);
        STFS(R(3) + 316, 0);
        STFS(R(3) + 320, 0);
        STFS(R(3) + 324, 0);
        STFS(sp + 176, 0);
        STFS(sp + 180, 0);
        STFS(sp + 184, 0);
        STFS(R(3) + 328, 0);
        STFS(R(3) + 332, 0);
        STFS(R(3) + 336, 0);
        STFS(sp + 164, 0);
        STFS(sp + 168, 0);
        STFS(sp + 172, 0);
        STFS(R(3) + 340, 0);
        STFS(R(3) + 344, 0);
        STFS(R(3) + 348, 0);
        STFS(sp + 152, 0);
        R(0) = 1;
        STFS(sp + 156, 0);
        STFS(sp + 160, 0);
        STFS(R(3) + 352, 0);
        STFS(R(3) + 356, 0);
        STFS(R(3) + 360, 0);
        STFS(sp + 140, 0);
        STFS(sp + 144, 0);
        STFS(sp + 148, 0);
        STFS(R(3) + 364, 0);
        STFS(R(3) + 368, 0);
        STFS(R(3) + 372, 0);
        STFS(sp + 128, 0);
        STFS(sp + 132, 0);
        STFS(sp + 136, 0);
        STFS(R(3) + 376, 0);
        STFS(R(3) + 380, 0);
        STFS(R(3) + 384, 0);
        STFS(sp + 116, 0);
        STFS(sp + 120, 0);
        STFS(sp + 124, 0);
        STFS(R(3) + 388, 0);
        STFS(R(3) + 392, 0);
        STFS(R(3) + 396, 0);
        STFS(sp + 104, 0);
        STFS(sp + 108, 0);
        STFS(sp + 112, 0);
        STFS(R(3) + 400, 0);
        STFS(R(3) + 404, 0);
        STFS(R(3) + 408, 0);
        STFS(sp + 92, 0);
        STFS(sp + 96, 0);
        STFS(sp + 100, 0);
        STFS(R(3) + 412, 0);
        STFS(R(3) + 416, 0);
        STFS(R(3) + 420, 0);
        STFS(sp + 80, 0);
        STFS(sp + 84, 0);
        STFS(sp + 88, 0);
        STFS(R(3) + 424, 0);
        STFS(R(3) + 428, 0);
        STFS(R(3) + 432, 0);
        STFS(sp + 68, 0);
        STFS(sp + 72, 0);
        STFS(sp + 76, 0);
        STFS(R(3) + 436, 0);
        STFS(R(3) + 440, 0);
        STFS(R(3) + 444, 0);
        STFS(sp + 56, 0);
        STFS(sp + 60, 0);
        STFS(sp + 64, 0);
        STFS(R(3) + 448, 0);
        STFS(R(3) + 452, 0);
        STFS(R(3) + 456, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
        STFS(sp + 52, 0);
        STFS(R(3) + 460, 0);
        STFS(R(3) + 464, 0);
        STFS(R(3) + 468, 0);
        STFS(sp + 32, 0);
        STFS(sp + 36, 0);
        STFS(sp + 40, 0);
        STFS(R(3) + 472, 0);
        STFS(R(3) + 476, 0);
        STFS(R(3) + 480, 0);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        STFS(R(3) + 484, 0);
        STFS(R(3) + 488, 0);
        STFS(R(3) + 492, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 496, 0);
        STFS(R(3) + 500, 0);
        STFS(R(3) + 504, 0);
        gm_set_u8(R(30) + 25, (uint8_t)R(0));
    }
}

/* 0x80B6E620: not read further (by use): calls __destroy_arr */
static void ebw_6e620(GM_CTX) {
    R(3) = EBW_DATA_8AD0;
    R(5) = 36;
    R(4) = FN_EBW_6D1C0;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80B6E640: not read further (by use): calls ebw_72710 */
static void ebw_6e640(GM_CTX) {
    I2_FN(0x80B6E640u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80B6E65Cu, hle_fn_4_55CC0);
    R(3) = R(31);
    R(4) = EBW_DATA_90C0;
    gm_set_u32(R(31) + FB_PARAM, R(4));
}

/* 0x80B6E680: not read further (by use): calls ebw_72890, __dl__FPv */
static void ebw_6e680(GM_CTX) {
    I2_FN(0x80B6E680u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B6E6ACu, hle_fn_4_55E40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B6E6BCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B6E6E0: not read further (by use): calls fn_800F1040; fields + 60, + 64, + 68 */
static void ebw_6e6e0(GM_CTX) {
    I2_FN(0x80B6E6E0u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    R(6) = gm_u32(AWMMAP_P);
    R(4) = R(30) + 60;
    NV_R(31, gm_u32(INFO_P));
    R(0) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(6) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B6E720u, fn_800F1040);
    R(0) = gm_u32(R(31) + 96);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80B90000u;
        LFS(0, EBW_BSS_E328);
        R(3) = R(3) - 7384;
        STFS(R(30) + 36, 0);
        LFS(0, R(3) + 4);
        STFS(R(30) + 40, 0);
        LFS(0, R(3) + 8);
        STFS(R(30) + 44, 0);
    } else {
        LFS(2, R(30) + 60);
        LFS(1, R(30) + 64);
        LFS(0, R(30) + 68);
        STFS(R(30) + 36, 2);
        STFS(R(30) + 40, 1);
        STFS(R(30) + 44, 0);
    }
}

/* 0x80B6E780: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6e780(GM_CTX) {
    return;
}

/* 0x80B6E790: not read further (by use): no calls */
static void ebw_6e790(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(4) + 172);
    STFS(R(3) + 12, 0);
    LFS(0, R(4) + 176);
    STFS(R(3) + 16, 0);
    LFS(0, R(4) + 180);
    STFS(R(3) + 20, 0);
}

/* 0x80B6E7C0: not read further (by use): no calls */
static void ebw_6e7c0(GM_CTX) {
    R(3) = 6;
}

/* 0x80B6E7D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_6e7d0(GM_CTX) {
    return;
}

/* 0x80B6E7E0: not read further (by use): calls ebw_72710 */
static void ebw_6e7e0(GM_CTX) {
    I2_FN(0x80B6E7E0u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80B6E7FCu, hle_fn_4_55CC0);
    R(3) = R(31);
    R(4) = EBW_DATA_9038;
    gm_set_u32(R(31) + FB_PARAM, R(4));
}

/* 0x80B6E820: not read further (by use): calls ebw_72890, __dl__FPv */
static void ebw_6e820(GM_CTX) {
    I2_FN(0x80B6E820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B6E84Cu, hle_fn_4_55E40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B6E85Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B6E880: not read further (by use): calls fn_800F1040, fn_800F1160, ebw_6d250, fn_800F57A0, fn_800F10B0, fn_800F10D0 ..; fields + 4, + 60, + 64, + 68, + 72, + 76, + 80 */
static void ebw_6e880(GM_CTX) {
    I2_FN(0x80B6E880u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(AWMMAP_P));
    NV_R(27, R(3));
    NV_R(28, gm_u32(INFO_P));
    R(4) = R(27) + 60;
    R(0) = gm_u32(R(30) + 13196);
    NV_R(29, 5);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B6E8C4u, fn_800F1040);
    R(0) = gm_u32(R(30) + 13196);
    R(4) = R(27) + 72;
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B6E8DCu, fn_800F1160);
    R(3) = 0x80B70000u;
    LFS(7, R(27) + 64);
    R(5) = R(3) + 23584;
    LFS(6, R(27) + 68);
    LFS(8, R(27) + 60);
    R(4) = 0x80430000u;
    LFS(2, F_M140);
    R(3) = R(27) + 124;
    LFS(1, R(27) + 72);
    FS(3, F(8) + F(2));
    LFS(0, R(5) + 4);
    LFS(4, R(27) + 76);
    FS(0, F(1) + F(0));
    LFS(5, R(27) + 80);
    STFS(R(27) + 84, 3);
    LFS(1, R(5) + 8);
    STFS(R(27) + 100, 4);
    LFS(2, R(5) + 12);
    STFS(R(27) + 88, 7);
    LFS(3, R(5) + 16);
    STFS(R(27) + 92, 6);
    LFS(4, R(5) + 20);
    STFS(R(27) + 104, 5);
    STFS(R(27) + FB_VTABLE, 0);
    STFS(R(27) + 36, 8);
    STFS(R(27) + 40, 7);
    STFS(R(27) + 44, 6);
    R(4) = gm_u32(R(4) - 24160);
    NV_R(31, gm_u32(R(4) + 556));
    BL(0x80B6E954u, hle_fn_4_50800);
    R(0) = gm_u32(R(28) + 96);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(27) + FB_PARAM);
        R(4) = R(27);
        R(3) = sp + 20;
        R(12) = gm_u32(R(12) + 120);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6EC28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 20);
        R(3) = 0x80B90000u;
        STFS(R(27) + 36, 0);
        R(0) = 6;
        LFS(0, sp + 24);
        STFS(R(27) + 40, 0);
        LFS(0, sp + 28);
        STFS(R(27) + 44, 0);
        gm_set_u32(EBW_DATA_917C, R(0));
        R(11) = sp + 80;
        return;
    }
    R(3) = 0x10000u;
    R(5) = gm_u32(R(30) + 13196);
    R(0) = R(3) + 25880;
    R(4) = R(31);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    NV_R(28, 0);
    R(5) = 4;
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80B6E988u, hle_fn_800F57A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_20 = 0;
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 13196);
        R(4) = 0;
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(30) + R(0);
        R(3) = R(3) + 416;
        BL(0x80B6E9A8u, fn_800F10B0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(30) + 13196);
            R(4) = 1;
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x80B6E9C8u, fn_800F10B0);
            if (CMPS(R(3), 0) == 0) {
                skip_20 = 1;
            }
        }
        if (!skip_20) {
            NV_R(29, 0);
            skip_21 = 1;
        }
    }
    if (!skip_21) {
        R(3) = 0x10000u;
        R(5) = gm_u32(R(30) + 13196);
        R(0) = R(3) + 25880;
        R(4) = R(31);
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(5) = 8;
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80B6E9FCu, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 13196);
            R(4) = 2;
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x80B6EA1Cu, fn_800F10B0);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 2);
                skip_21 = 1;
            }
        }
        if (!skip_21) {
            R(3) = 0x10000u;
            R(5) = gm_u32(R(30) + 13196);
            R(0) = R(3) + 25880;
            R(4) = R(31);
            R(0) = ((int32_t)R(5) * (int32_t)R(0));
            R(5) = 16;
            R(3) = R(30) + R(0);
            R(3) = R(3) + 13204;
            BL(0x80B6EA50u, hle_fn_800F57A0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 13196);
                R(4) = 3;
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(30) + R(0);
                R(3) = R(3) + 416;
                BL(0x80B6EA70u, fn_800F10B0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(29, 3);
                    skip_21 = 1;
                }
            }
            if (!skip_21) {
                R(3) = 0x10000u;
                R(5) = gm_u32(R(30) + 13196);
                R(0) = R(3) + 25880;
                R(4) = R(31);
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(5) = 32;
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80B6EAA4u, hle_fn_800F57A0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(30) + 13196);
                    R(4) = 4;
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x80B6EAC4u, fn_800F10B0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(29, 4);
                    }
                }
            }
        }
    }
    if (CMPS(R(29), 5) != 0) {
        R(0) = gm_u32(R(30) + 13196);
        R(4) = R(29);
        R(5) = sp + 44;
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(30) + R(0);
        R(3) = R(3) + 416;
        BL(0x80B6EAF4u, fn_800F10D0);
        LFS(0, sp + 44);
        R(3) = R(27);
        STFS(R(27) + 36, 0);
        NV_R(28, 1);
        LFS(0, sp + 48);
        STFS(R(27) + 40, 0);
        LFS(0, sp + 52);
        STFS(R(27) + 44, 0);
        R(12) = gm_u32(R(27) + FB_PARAM);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6EB24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(29, 0x80430000u);
    R(3) = gm_u32(AWMPLAYER_P);
    BL(0x80B6EB30u, hle_fn_2_19A230);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        R(9) = 0x80B90000u;
        LFS(0, F_0_5C18);
        R(7) = 0x80B90000u;
        R(5) = 0x80B90000u;
        R(8) = R(9) - 7384;
        R(6) = R(7) - 7372;
        R(3) = 0x80B90000u;
        R(4) = R(5) - 7360;
        R(0) = 1;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(EBW_BSS_E328, 0);
        STFS(R(8) + 4, 0);
        STFS(R(8) + 8, 0);
        STFS(EBW_BSS_E334, 0);
        STFS(R(6) + 4, 0);
        STFS(R(6) + 8, 0);
        STFS(EBW_BSS_E340, 0);
        STFS(R(4) + 4, 0);
        STFS(R(4) + 8, 0);
        gm_set_u32(EBW_DATA_917C, R(0));
        R(11) = sp + 80;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(11) = sp + 80;
        return;
    }
    R(3) = gm_u32(R(29) - 24160);
    R(4) = R(31);
    BL(0x80B6EBACu, hle_fn_2_19A390);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(27) + 60);
        LFS(1, R(27) + 64);
        LFS(0, R(27) + 68);
        STFS(R(27) + 36, 2);
        STFS(R(27) + 40, 1);
        STFS(R(27) + 44, 0);
    } else {
        R(12) = gm_u32(R(27) + FB_PARAM);
        R(4) = R(27);
        R(3) = sp + 32;
        R(12) = gm_u32(R(12) + 120);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6EBE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 32);
        STFS(R(27) + 36, 0);
        LFS(0, sp + 36);
        STFS(R(27) + 40, 0);
        LFS(0, sp + 40);
        STFS(R(27) + 44, 0);
    }
    R(3) = 0x80B90000u;
    R(0) = 4;
    gm_set_u32(EBW_DATA_917C, R(0));
    R(11) = sp + 80;
}

/* 0x80B6EC70: not read further (by use): calls ebw_6d310, ebw_72ba0; fields + 4, + 36, + 40, + 44, + 84, + 96, + 148, + 152 */
static void ebw_6ec70(GM_CTX) {
    I2_FN(0x80B6EC70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24160);
    LFS(1, R(3) + 44);
    LFS(5, R(4) + 172);
    LFS(0, R(3) + 84);
    LFS(2, R(3) + 40);
    cr_fcmp(ctx, 0, F(0), F(5));
    LFS(3, R(3) + 36);
    LFS(4, R(4) + 180);
    LFS(0, R(4) + 176);
    STFS(sp + 68, 3);
    STFS(sp + 12, 2);
    STFS(sp + 28, 1);
    STFS(sp + 56, 5);
    STFS(sp + 60, 0);
    STFS(sp + 64, 4);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 96);
        if (wm_fle(GM_PASS, 5, 0)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(4) + 184);
        LFS(2, R(3) + 84);
        LFS(0, R(4) + 192);
        LFS(1, R(4) + 188);
        cr_fcmp(ctx, 0, F(2), F(3));
        STFS(sp + 44, 3);
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
        if (CR_BIT(ctx, 1)) {
            LFS(1, sp + 56);
            LFS(0, R(3) + 36);
            FS(1, F(1) - F(2));
            FS(0, F(0) + F(1));
            STFS(R(3) + 36, 0);
        } else {
            LFS(2, R(3) + 96);
            cr_fcmp(ctx, 0, F(2), F(3));
            if (CR_BIT(ctx, 0)) {
                LFS(1, sp + 56);
                LFS(0, R(3) + 36);
                FS(1, F(1) - F(2));
                FS(0, F(0) + F(1));
                STFS(R(3) + 36, 0);
            } else {
                LFS(1, sp + 56);
                LFS(0, R(3) + 36);
                FS(1, F(1) - F(3));
                FS(0, F(0) + F(1));
                STFS(R(3) + 36, 0);
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 128);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6ED74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(4) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6ED8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 124;
    BL(0x80B6ED94u, hle_fn_4_508C0);
    LFS(5, R(31) + 156);
    R(3) = R(31);
    LFS(4, R(31) + 152);
    R(4) = 1;
    LFS(3, R(31) + 148);
    LFS(2, R(31) + 36);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 44);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(4));
    STFS(sp + 32, 3);
    FS(0, F(0) + F(5));
    R(5) = gm_u8(R(31) + 164);
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(R(31) + 36, 2);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 44, 0);
    BL(0x80B6EDE0u, hle_fn_4_56150);
    LFS(2, R(31) + 36);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 44);
    STFS(R(31) + 12, 2);
    STFS(R(31) + 16, 1);
    STFS(R(31) + 20, 0);
}

/* 0x80B6EE10: not read further (by use): no calls; fields + 4, + 36, + 40, + 44 */
static void ebw_6ee10(GM_CTX) {
    I2_FN(0x80B6EE10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = R(31);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(5) = R(31) + 12;
    LFS(0, R(3) + 44);
    R(12) = gm_u32(R(12) + 112);
    LFS(1, R(3) + 40);
    LFS(2, R(3) + 36);
    R(3) = sp + 44;
    STFS(sp + 56, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6EE58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 44);
    R(4) = R(31);
    STFS(R(31) + 12, 0);
    R(3) = sp + 32;
    R(5) = R(31) + 36;
    LFS(0, sp + 48);
    STFS(R(31) + 16, 0);
    LFS(0, sp + 52);
    STFS(R(31) + 20, 0);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6EE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 32);
    STFS(R(31) + 36, 0);
    LFS(0, sp + 36);
    STFS(R(31) + 40, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 44, 0);
}

/* 0x80B6EEC0: not read further (by use): no calls; fields + 0 */
static void ebw_6eec0(GM_CTX) {
    LFS(0, R(5) + 8);
    LFS(1, R(5) + 4);
    LFS(2, R(5) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
    LFS(0, R(4) + 72);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 0, 0);
    }
    LFS(1, R(3) + 0);
    LFS(0, R(4) + 60);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + 0, 0);
}

/* 0x80B6EF00: not read further (by use): no calls */
static void ebw_6ef00(GM_CTX) {
    GM_FN(0x80B6EF00u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    R(0) = gm_u32(R(3) + 576);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    LFS(2, R(3) + 172);
    STFS(sp + 32, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 5) == 0) {
            R(3) = 0x80B90000u;
            R(0) = gm_u32(EBW_DATA_917C);
            if (CMPS(R(0), 1) != 0) {
                R(3) = 1;
                return;
            }
            R(3) = 6;
            return;
        }
        R(3) = 6;
        return;
    }
    R(3) = 0x80B90000u;
    R(0) = gm_u32(EBW_DATA_917C);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 6;
        return;
    }
    R(3) = 0;
}

/* 0x80B6EF80: not read further (by use): no calls; fields + 84, + 96 */
static void ebw_6ef80(GM_CTX) {
    LFS(1, R(5) + 0);
    R(0) = 6;
    LFS(0, R(4) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 1;
    } else {
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
        }
    }
    LFS(1, R(4) + 0);
    LFS(0, R(3) + 84);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(1, R(5) + 0);
        LFS(0, R(3) + 96);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(0);
            return;
        }
    }
    R(0) = 6;
    R(3) = R(0);
}

/* 0x80B6EFD0: not read further (by use): no calls; fields + 4, + 36, + 40, + 44 */
static void ebw_6efd0(GM_CTX) {
    I2_FN(0x80B6EFD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(3, F_0_5C18);
    R(7) = gm_u32(AWMPLAYER_P);
    R(6) = 0x80B90000u;
    LFS(2, R(3) + 36);
    R(5) = R(6) - 7360;
    LFS(4, R(7) + 180);
    LFS(0, R(7) + 192);
    FS(2, F(2) + F(3));
    LFS(1, R(3) + 40);
    FS(7, F(4) - F(0));
    LFS(0, R(3) + 44);
    LFS(5, R(7) + 176);
    FS(1, F(1) + F(3));
    LFS(6, R(7) + 172);
    FS(0, F(0) + F(7));
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 0);
    LFS(2, EBW_BSS_E340);
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(3));
    STFS(sp + 20, 6);
    FS(0, F(0) + F(7));
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 16, 7);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(EBW_BSS_E340, 2);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 76);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B6F080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B6F090: not read further (by use): calls fn_800FA150, PSVECMag; fields + 4, + 36, + 40, + 60, + 220, + 224, + 228, + 268 */
static void ebw_6f090(GM_CTX) {
    I2_FN(0x80B6F090u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(5));
    NV_R(29, R(3));
    LFS(0, R(5) + 0);
    STFS(R(3) + 296, 0);
    LFS(0, R(5) + 4);
    STFS(R(3) + 300, 0);
    LFS(0, R(5) + 8);
    STFS(R(3) + 304, 0);
    LFS(0, R(6) + 0);
    STFS(R(3) + 308, 0);
    LFS(0, R(6) + 4);
    STFS(R(3) + 312, 0);
    LFS(0, R(6) + 8);
    STFS(R(3) + 316, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 0);
        LFS(0, R(6) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80370000u;
            LFS(0, D_80377DC8);
            R(4) = R(4) + 32200;
            STFS(R(3) + 268, 0);
            LFS(0, R(4) + 4);
            STFS(R(3) + 272, 0);
            LFS(0, R(4) + 8);
            STFS(R(3) + 276, 0);
            return;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80370000u;
        LFS(0, D_80377DC8);
        R(4) = R(4) + 32200;
        STFS(R(3) + 268, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 272, 0);
        LFS(0, R(4) + 8);
        STFS(R(3) + 276, 0);
    }
    R(4) = 0x80B90000u;
    R(0) = gm_u32(EBW_DATA_917C);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(5) + 0);
        LFS(0, R(3) + 36);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
    }
    if (CMPS(R(0), 1) == 0) {
        LFS(1, R(5) + 0);
        LFS(0, R(3) + 36);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + FB_PARAM);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(6);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6F1ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(29) + 320, (uint8_t)R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80B70000u);
        R(3) = R(30);
        LFS(0, F_0_5C18);
        STFS(sp + 56, 0);
        STFS(sp + 60, 0);
        STFS(sp + 64, 0);
        STFS(R(29) + 196, 0);
        STFS(R(29) + 200, 0);
        STFS(R(29) + 204, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
        STFS(sp + 52, 0);
        STFS(R(29) + AC_SCALE_X, 0);
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        BL(0x80B6F1F8u, hle_fn_800FA150);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(30) + 0);
            LFS(0, R(29) + 60);
            if (wm_fge(GM_PASS, 1, 0)) {
                LFS(0, R(29) + 36);
                FS(31, F(1) - F(0));
            } else {
                FS(31, F(1) - F(0));
            }
            LFS(1, R(30) + 4);
            LFS(0, R(29) + 40);
            FS(30, F(1) - F(0));
        } else {
            LFS(31, R(31) + 23576);
            FU(30) = FU(31);
        }
        NV_R(31, 0x80B70000u);
        F(3) = frsp(F(31));
        LFS(4, F_0_5C18);
        F(2) = frsp(F(30));
        LFS(0, R(29) + AC_SCALE_Z);
        R(0) = 1;
        LFS(1, R(29) + AC_SCALE_Y);
        FS(5, F(4) - F(0));
        LFS(0, R(29) + AC_SCALE_X);
        STFS(R(29) + 208, 3);
        FS(1, F(2) - F(1));
        FS(0, F(3) - F(0));
        R(3) = sp + 8;
        STFS(R(29) + 212, 2);
        STFS(R(29) + 216, 4);
        gm_set_u8(R(29) + AC_SPEED_MAX_Y, (uint8_t)R(0));
        STFS(sp + 32, 31);
        STFS(sp + 36, 30);
        STFS(sp + 40, 4);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 5);
        BL(0x80B6F298u, PSVECMag_801C14C0);
        F(4) = frsp(F(31));
        LFS(6, R(31) + 23576);
        LFS(5, R(29) + AC_SPEED_F);
        F(2) = frsp(F(30));
        LFS(0, R(29) + AC_ACCEL_Y);
        FS(4, F(5) + F(4));
        FS(0, F(0) + F(6));
        LFS(3, R(29) + AC_MAX_SPEED_F);
        STFS(R(29) + AC_SPEED_MAX_X, 1);
        FS(1, F(3) + F(2));
        STFS(sp + 20, 31);
        STFS(sp + 24, 30);
        STFS(sp + 28, 6);
        STFS(R(29) + AC_SPEED_F, 4);
        STFS(R(29) + AC_MAX_SPEED_F, 1);
        STFS(R(29) + AC_ACCEL_Y, 0);
    }
}

/* 0x80B6F310: not read further (by use): calls ebw_72ba0; fields + 4, + 12, + 16, + 20, + 120, + 308, + 312, + 316 */
static void ebw_6f310(GM_CTX) {
    I2_FN(0x80B6F310u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 8;
        R(5) = 1;
        BL(0x80B6F350u, hle_fn_4_56150);
    }
    R(12) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(30);
    R(4) = R(30) + 296;
    R(5) = R(30) + 308;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6F36Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 320, (uint8_t)R(3));
    if (!CR_BIT(ctx, 2)) {
        FU(1) = FU(31) & ~0x8000000000000000ull;
        LFS(4, R(31) + 0);
        LFS(2, R(30) + 316);
        LFS(0, R(30) + 20);
        F(7) = frsp(F(1));
        LFS(1, R(30) + 312);
        FS(5, F(2) - F(0));
        LFS(0, R(30) + 16);
        LFS(3, R(31) + 4);
        FS(6, F(1) - F(0));
        LFS(1, R(30) + 308);
        LFS(0, R(30) + 12);
        LFS(2, R(31) + 8);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_MAX_FALL_SPEED, 7);
        STFS(R(30) + AC_ACCEL_F, 4);
        STFS(R(30) + AC_PROPERTIES, 3);
        STFS(R(30) + AC_VISIBLE, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 6);
        STFS(sp + 16, 5);
        STFS(R(30) + AC_LAST_POS_X, 0);
        STFS(R(30) + AC_LAST_POS_Y, 6);
        STFS(R(30) + 192, 5);
    }
}

/* 0x80B6F400: not read further (by use): calls fn_800F9F10, fn_800F9CD0, ebw_72ba0, ebw_72bd0; fields + 36, + 60, + 72, + 120, + 184, + 188, + 192, + 196 */
static void ebw_6f400(GM_CTX) {
    I2_FN(0x80B6F400u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 320);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    NV_R(31, 0x80B70000u);
    LFS(0, R(3) + 280);
    LFS(1, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = sp + 56;
    R(4) = sp + 44;
    BL(0x80B6F450u, hle_fn_800F9F10);
    R(3) = sp + 32;
    R(4) = R(30) + 308;
    BL(0x80B6F45Cu, hle_fn_800F9CD0);
    R(3) = 0x80B70000u;
    FU(2) = FU(31) & ~0x8000000000000000ull;
    LFS(1, R(30) + AC_MAX_FALL_SPEED);
    R(4) = 0;
    LFS(0, F_1_5C1C);
    F(5) = frsp(F(2));
    LFS(4, R(30) + 192);
    FS(6, F(0) / F(1));
    LFS(3, R(30) + AC_LAST_POS_Y);
    LFS(2, R(30) + AC_LAST_POS_X);
    LFS(1, R(30) + AC_LAST_POS_X);
    LFS(0, R(31) + 23576);
    FS(4, F(4) * F(5));
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    STFS(sp + 28, 4);
    FS(4, F(4) * F(6));
    FS(5, F(3) * F(6));
    STFS(sp + 20, 2);
    FS(2, F(2) * F(6));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 24, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    STFS(R(30) + 196, 2);
    STFS(R(30) + 200, 5);
    STFS(R(30) + 204, 4);
    int skip_22 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(30) + 36);
        LFS(0, R(30) + 60);
        if (wm_fle(GM_PASS, 1, 0)) skip_22 = 1;
    }
    int skip_26 = 0;
    if (!skip_22) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_LAST_POS_X);
        LFS(0, F_0_5C18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_26 = 1;
        }
        if (!skip_26) {
            LFS(1, R(30) + 36);
            LFS(0, R(30) + 72);
            if (!wm_fge(GM_PASS, 1, 0)) {
                skip_26 = 1;
            }
        }
    }
    if (!skip_26) {
        R(3) = 0x80B70000u;
        R(4) = 1;
        LFS(0, F_0_5C18);
        STFS(R(30) + 196, 0);
    }
    R(3) = 0x80B70000u;
    LFS(1, R(30) + AC_LAST_POS_X);
    LFS(0, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_23 = 0;
    if (CR_BIT(ctx, 1)) {
        LFS(1, sp + 32);
        LFS(0, sp + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_23 = 1;
    }
    int skip_27 = 0;
    if (!skip_23) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_LAST_POS_X);
        LFS(0, F_0_5C18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_27 = 1;
        }
        if (!skip_27) {
            LFS(1, sp + 32);
            LFS(0, sp + 56);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                skip_27 = 1;
            }
        }
    }
    if (!skip_27) {
        R(3) = 0x80B70000u;
        R(4) = 1;
        LFS(0, F_0_5C18);
        STFS(R(30) + 196, 0);
    }
    R(0) = gm_u32(R(30) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5C18);
        STFS(R(30) + 204, 0);
        STFS(R(30) + 200, 0);
    }
    R(0) = gm_u32(R(30) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    int skip_28 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(4), 0x1u) == 0) {
            R(3) = 0x80B70000u;
            LFS(0, R(30) + AC_LAST_POS_Y);
            LFS(1, F_0_5C18);
            cr_fcmp(ctx, 0, F(0), F(1));
            int skip_24 = 0;
            if (!CR_BIT(ctx, 1)) {
                LFS(0, R(30) + 192);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 0)) skip_24 = 1;
            }
            int skip_25 = 0;
            if (!skip_24) {
                LFS(1, sp + 36);
                LFS(0, sp + 60);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) skip_25 = 1;
            }
            if (!skip_25) {
                R(3) = 0x80B70000u;
                LFS(0, R(30) + AC_LAST_POS_Y);
                LFS(1, F_0_5C18);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, R(30) + 192);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        skip_28 = 1;
                    }
                }
                if (!skip_28) {
                    LFS(1, sp + 36);
                    LFS(0, sp + 48);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_28 = 1;
                    }
                }
            }
            if (!skip_28) {
                R(3) = R(30);
                R(4) = 8;
                R(5) = 0;
                BL(0x80B6F614u, hle_fn_4_56150);
                R(3) = R(30);
                R(4) = 8;
                R(5) = 0;
                BL(0x80B6F624u, hle_fn_4_56180);
            }
        }
    }
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, R(30) + 196);
    LFS(3, R(30) + AC_MAX_SPEED_F);
    FS(4, F(1) + F(0));
    LFS(2, R(30) + 200);
    LFS(1, R(30) + AC_ACCEL_Y);
    LFS(0, R(30) + 204);
    FS(2, F(3) + F(2));
    STFS(R(30) + AC_SPEED_F, 4);
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_MAX_SPEED_F, 2);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80B6F680: not read further (by use): calls PSVECMag, ebw_72ba0; fields + 248, + 268, + 272, + 276 */
static void ebw_6f680(GM_CTX) {
    I2_FN(0x80B6F680u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(31, 0x80B70000u);
    LFS(3, F_0_5C18);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_ACCEL_Y);
    LFS(1, R(3) + AC_MAX_SPEED_F);
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(3) + AC_SPEED_F);
    FU(5) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SCALE_X, 3);
    FU(6) = FU(0) ^ 0x8000000000000000ull;
    F(0) = frsp(F(4));
    F(1) = frsp(F(5));
    STFS(R(3) + AC_SCALE_Y, 3);
    F(2) = frsp(F(6));
    STFS(R(3) + AC_SCALE_Z, 3);
    FS(8, F(0) - F(3));
    FS(7, F(1) - F(3));
    STFS(R(3) + 212, 1);
    FS(1, F(2) - F(3));
    STFS(R(3) + 208, 2);
    STFS(R(3) + 216, 0);
    gm_set_u8(R(3) + AC_SPEED_MAX_Y, (uint8_t)R(0));
    R(3) = sp + 8;
    STFS(sp + 56, 3);
    STFS(sp + 60, 3);
    STFS(sp + 64, 3);
    STFS(sp + 44, 6);
    STFS(sp + 48, 5);
    STFS(sp + 52, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 7);
    STFS(sp + 16, 8);
    BL(0x80B6F71Cu, PSVECMag_801C14C0);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    R(3) = R(30);
    R(5) = gm_u8(R(30) + AC_SPEED_MAX_Y);
    R(4) = 4;
    BL(0x80B6F730u, hle_fn_4_56150);
    LFS(0, R(31) + 23576);
    STFS(R(30) + AC_SPEED_F, 0);
    STFS(R(30) + AC_MAX_SPEED_F, 0);
    STFS(R(30) + AC_ACCEL_Y, 0);
    STFS(R(30) + 196, 0);
    STFS(R(30) + 200, 0);
    STFS(R(30) + 204, 0);
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    STFS(sp + 40, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
}

/* 0x80B6F780: not read further (by use): calls fn_800FA150, fn_800F9F10, fn_800F9CD0; fields + 60, + 72, + 120 */
static void ebw_6f780(GM_CTX) {
    I2_FN(0x80B6F780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = R(30);
    BL(0x80B6F7C0u, hle_fn_800FA150);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(30) + 0);
        LFS(0, R(29) + 60);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(29) + 72);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = sp + 32;
    R(4) = sp + 20;
    BL(0x80B6F7F0u, hle_fn_800F9F10);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B6F7FCu, hle_fn_800F9CD0);
    LFS(1, R(31) + 0);
    LFS(0, R(30) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, sp + 8);
        LFS(0, sp + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    LFS(1, sp + 8);
    LFS(0, sp + 32);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80B6F860: not read further (by use): no calls; fields + 12, + 16, + 20, + 60, + 72 */
static void ebw_6f860(GM_CTX) {
    LFS(3, R(3) + 60);
    R(6) = 0x80B70000u;
    LFS(1, R(3) + 12);
    LFS(0, F_0_5C18);
    FS(1, F(3) - F(1));
    STFS(R(4) + 0, 1);
    LFS(4, R(3) + 72);
    LFS(3, R(3) + 12);
    LFS(1, R(5) + 8);
    FS(4, F(4) - F(3));
    FS(3, F(1) + F(2));
    STFS(R(5) + 0, 4);
    LFS(1, R(3) + 20);
    FS(1, F(3) - F(1));
    STFS(R(5) + 8, 1);
    LFS(3, R(4) + 8);
    LFS(1, R(3) + 20);
    FS(3, F(3) - F(2));
    LFS(2, R(4) + 4);
    FS(1, F(3) - F(1));
    STFS(R(4) + 8, 1);
    LFS(1, R(3) + 16);
    FS(1, F(2) - F(1));
    STFS(R(4) + 4, 1);
    LFS(2, R(5) + 4);
    LFS(1, R(3) + 16);
    FS(1, F(2) - F(1));
    STFS(R(5) + 4, 1);
    LFS(1, R(4) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(4) + 8, 0);
    }
    R(3) = 0x80B70000u;
    LFS(1, R(5) + 8);
    LFS(0, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(5) + 8, 0);
}

/* 0x80B6F900: not read further (by use): no calls */
static void ebw_6f900(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(0, R(4) + 8);
    LFS(1, F_0_5C18);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(4) + 8, 1);
    R(3) = 0x80B70000u;
    LFS(1, F_0_5C18);
    LFS(0, R(5) + 8);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    STFS(R(5) + 8, 1);
}

/* 0x80B6F950: not read further (by use): no calls */
static void ebw_6f950(GM_CTX) {
    I2_FN(0x80B6F950u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(5) = sp + 8;
    R(6) = gm_u32(R(6) - 24160);
    LFS(0, R(6) + 180);
    LFS(1, R(6) + 176);
    LFS(2, R(6) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(12) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B6F990u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B6F9A0: not read further (by use): no calls */
static void ebw_6f9a0(GM_CTX) {
    R(7) = 0x80B90000u;
    LFS(1, R(5) + 0);
    R(6) = R(7) - 7384;
    LFS(3, EBW_BSS_E328);
    LFS(0, R(6) + 8);
    LFS(2, R(6) + 4);
    STFS(R(3) + FB_PARAM, 2);
    STFS(R(3) + 0, 3);
    STFS(R(3) + FB_PROF_NAME, 0);
    LFS(0, R(4) + 60);
    if (wm_fle(GM_PASS, 0, 1)) {
        LFS(0, R(4) + 72);
        if (wm_fle(GM_PASS, 1, 0)) {
            STFS(R(3) + 0, 1);
            return;
        }
    }
    LFS(1, R(5) + 0);
    LFS(0, R(4) + 60);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 0, 0);
        return;
    }
    LFS(0, R(4) + 72);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 0, 0);
}

/* 0x80B6FA20: not read further (by use): calls PSVECMag; fields + 36, + 72, + 84, + 96, + 120, + 136, + 140, + 144 */
static void ebw_6fa20(GM_CTX) {
    I2_FN(0x80B6FA20u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(5) = gm_u32(R(5) - 24160);
    LFS(0, R(3) + 84);
    LFS(2, R(5) + 172);
    LFS(1, R(5) + 180);
    cr_fcmp(ctx, 0, F(0), F(2));
    LFS(0, R(5) + 176);
    STFS(sp + 104, 2);
    STFS(sp + 108, 0);
    STFS(sp + 112, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 96);
        if (wm_fle(GM_PASS, 2, 0)) {
            NV_R(30, 1);
        }
    }
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    if (CMPS(R(4), 0) != 0) {
        if (CMPS(R(4), 1) == 0) {
            LFS(0, sp + 104);
            R(4) = EBW_RO_5C20;
            LFS(2, R(3) + 72);
            LFS(1, R(4) + 4);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 1)) {
                FU(2) = FU(0);
            }
            LFS(0, R(3) + 36);
            NV_R(31, 0x80B70000u);
            LFS(3, F_0_5C18);
            R(0) = 1;
            FS(31, F(2) - F(0));
            LFS(2, R(3) + 144);
            LFS(1, R(3) + 140);
            LFS(0, R(3) + 136);
            FS(2, F(3) - F(2));
            STFS(R(3) + 124, 31);
            FS(1, F(3) - F(1));
            STFS(R(3) + 128, 3);
            FS(0, F(31) - F(0));
            STFS(R(3) + 132, 3);
            gm_set_u8(R(3) + 164, (uint8_t)R(0));
            R(3) = sp + 8;
            STFS(sp + 56, 31);
            STFS(sp + 60, 3);
            STFS(sp + 64, 3);
            STFS(sp + 8, 0);
            STFS(sp + 12, 1);
            STFS(sp + 16, 2);
            BL(0x80B6FC2Cu, PSVECMag_801C14C0);
            STFS(R(29) + 160, 1);
            R(4) = 0x80B90000u;
            LFS(0, R(31) + 23576);
            R(3) = R(4) - 7372;
            STFS(EBW_BSS_E334, 31);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            STFS(R(3) + 4, 0);
            STFS(R(3) + 8, 0);
            STFS(sp + 44, 31);
            STFS(sp + 48, 0);
            STFS(sp + 52, 0);
            STFS(sp + 32, 0);
            STFS(sp + 36, 0);
            STFS(sp + 40, 0);
            STFS(R(29) + 136, 0);
            STFS(R(29) + 140, 0);
            STFS(R(29) + 144, 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(4) - 7372);
                STFS(R(29) + 136, 0);
                LFS(0, R(3) + 4);
                STFS(R(29) + 140, 0);
                LFS(0, R(3) + 8);
                STFS(R(29) + 144, 0);
            }
            R(3) = 0x80B90000u;
            R(0) = 1;
            gm_set_u32(EBW_DATA_917C, R(0));
            return;
        }
        return;
    }
    R(4) = 0x80B70000u;
    LFS(0, sp + 104);
    LFS(1, F_M140);
    LFS(2, R(3) + 60);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(0) - F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(3) + 36);
    NV_R(31, 0x80B70000u);
    LFS(3, F_0_5C18);
    R(0) = 1;
    FS(31, F(2) - F(0));
    LFS(2, R(3) + 144);
    LFS(1, R(3) + 140);
    LFS(0, R(3) + 136);
    FS(2, F(3) - F(2));
    STFS(R(3) + 124, 31);
    FS(1, F(3) - F(1));
    STFS(R(3) + 128, 3);
    FS(0, F(31) - F(0));
    STFS(R(3) + 132, 3);
    gm_set_u8(R(3) + 164, (uint8_t)R(0));
    R(3) = sp + 20;
    STFS(sp + 92, 31);
    STFS(sp + 96, 3);
    STFS(sp + 100, 3);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    BL(0x80B6FB34u, PSVECMag_801C14C0);
    LFS(0, R(31) + 23576);
    R(4) = 0x80B90000u;
    STFS(R(29) + 160, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = R(4) - 7372;
    STFS(R(29) + 136, 0);
    STFS(R(29) + 140, 0);
    STFS(R(29) + 144, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 68, 31);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(EBW_BSS_E334, 31);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + 136, 31);
        LFS(0, R(3) + 4);
        STFS(R(29) + 140, 0);
        LFS(0, R(3) + 8);
        STFS(R(29) + 144, 0);
    }
    R(3) = 0x80B90000u;
    R(0) = 0;
    gm_set_u32(EBW_DATA_917C, R(0));
}

/* 0x80B6FCC0: not read further (by use): calls fn_800F1040, fn_800F1160, fn_801002C0, fn_80100200, ebw_73820, fn_800F57A0 ..; fields + 0, + 4, + 8 */
static void ebw_6fcc0(GM_CTX) {
    I2_FN(0x80B6FCC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(6) = 0x80430000u;
    NV_R(29, R(4));
    NV_R(31, gm_u32(AWMMAP_P));
    NV_R(28, R(3));
    NV_R(30, R(5));
    R(4) = sp + 104;
    R(0) = gm_u32(R(31) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B6FD00u, fn_800F1040);
    R(0) = gm_u32(R(31) + 13196);
    R(4) = sp + 92;
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B6FD18u, fn_800F1160);
    LFS(0, sp + 104);
    NV_R(26, 0);
    STFS(R(28) + 0, 0);
    NV_R(27, 0);
    LFS(0, sp + 108);
    STFS(R(28) + FB_PARAM, 0);
    LFS(0, sp + 112);
    STFS(R(28) + FB_PROF_NAME, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 16);
        R(3) = R(3) - 1;
        if (CMPS(R(26), R(3)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 12);
        R(3) = R(31);
        R(4) = R(0) + R(27);
        BL(0x80B6FD4Cu, hle_fn_801002C0);
        R(4) = R(26) + 1;
        NV_R(25, R(3));
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(30) + 12);
        R(0) = R(0) + R(4);
        R(3) = R(31);
        R(4) = R(5) + R(0);
        BL(0x80B6FD6Cu, hle_fn_801002C0);
        NV_R(24, R(3));
        R(4) = R(31);
        R(5) = R(25);
        R(3) = sp + 56;
        BL(0x80B6FD80u, hle_fn_80100200);
        LFS(0, sp + 64);
        R(4) = R(31);
        LFS(1, sp + 60);
        R(5) = R(24);
        LFS(2, sp + 56);
        R(3) = sp + 44;
        STFS(sp + 80, 2);
        STFS(sp + 84, 1);
        STFS(sp + 88, 0);
        BL(0x80B6FDA8u, hle_fn_80100200);
        LFS(4, sp + 44);
        R(3) = R(29);
        LFS(0, sp + 80);
        R(4) = R(30);
        LFS(2, sp + 52);
        R(5) = R(26);
        FS(1, F(4) - F(0));
        LFS(0, R(28) + 0);
        LFS(3, sp + 48);
        R(6) = 128;
        STFS(sp + 68, 4);
        FS(0, F(0) + F(1));
        STFS(sp + 72, 3);
        STFS(sp + 76, 2);
        STFS(R(28) + 0, 0);
        BL(0x80B6FDE8u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, sp + 76);
            LFS(2, sp + 88);
            LFS(1, sp + 72);
            LFS(0, sp + 84);
            FS(3, F(3) - F(2));
            LFS(2, R(28) + FB_PROF_NAME);
            FS(1, F(1) - F(0));
            LFS(0, R(28) + FB_PARAM);
            FS(2, F(2) + F(3));
            FS(0, F(0) + F(1));
            STFS(R(28) + FB_PROF_NAME, 2);
            STFS(R(28) + FB_PARAM, 0);
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(26);
        R(6) = 0x400000u;
        BL(0x80B6FE34u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 72);
            LFS(1, sp + 84);
            LFS(0, R(28) + FB_PARAM);
            FS(1, F(2) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(28) + FB_PARAM, 0);
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(26);
        R(6) = 0x80000000u;
        BL(0x80B6FE68u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 76);
            LFS(1, sp + 88);
            LFS(0, R(28) + FB_PROF_NAME);
            FS(1, F(2) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(28) + FB_PROF_NAME, 0);
        }
        NV_R(27, R(27) + 5);
        NV_R(26, R(26) + 1);
    }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(30) + 12);
    R(0) = R(0) + R(3);
    R(3) = R(31);
    R(4) = R(4) + R(0);
    BL(0x80B6FEB8u, hle_fn_801002C0);
    R(4) = 0x10000u;
    R(5) = gm_u32(R(31) + 13196);
    R(0) = R(4) + 25880;
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(4) = R(3);
    R(5) = 16384;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80B6FEDCu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 0x80B70000u);
        NV_R(30, 0x80B70000u);
        LFS(3, F_0_5C18);
        R(0) = 1;
        LFS(4, F_M300);
        R(3) = sp + 8;
        LFS(2, R(29) + 360);
        LFS(1, R(29) + 356);
        LFS(0, R(29) + 352);
        FS(2, F(4) - F(2));
        STFS(R(29) + 340, 3);
        FS(1, F(3) - F(1));
        FS(0, F(3) - F(0));
        STFS(R(29) + 344, 3);
        STFS(R(29) + 348, 4);
        gm_set_u8(R(29) + 380, (uint8_t)R(0));
        STFS(sp + 32, 3);
        STFS(sp + 36, 3);
        STFS(sp + 40, 4);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x80B6FF40u, PSVECMag_801C14C0);
        LFS(0, R(30) + 23576);
        R(3) = R(29);
        LFS(2, R(31) + 23728);
        R(4) = 2;
        STFS(R(29) + 376, 1);
        R(5) = 1;
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 2);
        STFS(R(29) + 352, 0);
        STFS(R(29) + 356, 0);
        STFS(R(29) + 360, 2);
        BL(0x80B6FF74u, hle_fn_4_560F0);
    }
    LFS(2, sp + 104);
    R(3) = EBW_RO_5C20;
    LFS(0, R(28) + 0);
    LFS(1, R(3) + 4);
    FS(1, F(2) - F(1));
    FS(1, F(0) - F(1));
    STFS(R(28) + 0, 1);
    LFS(0, sp + 92);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(28) + 0, 0);
    }
    R(11) = sp + 160;
}

/* 0x80B6FFC0: not read further (by use): no calls */
static void ebw_6ffc0(GM_CTX) {
    if (CMPS(R(4), 5) == 0) {
        R(5) = 0x80B90000u;
        R(0) = gm_u32(EBW_DATA_917C);
        if (CMPS(R(0), 1) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 4) == 0) {
        R(5) = 0x80B90000u;
        R(0) = gm_u32(EBW_DATA_917C);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPU(R(4), 0x3u) > 0) {
        if (CMPS(R(4), 4) == 0) {
            LFS(1, R(3) + 36);
            LFS(0, R(3) + 60);
            if (!wm_fle(GM_PASS, 1, 0)) {
                R(3) = 0;
                return;
            }
            R(3) = 1;
            return;
        }
        if (CMPS(R(4), 5) == 0) {
            LFS(1, R(3) + 36);
            LFS(0, R(3) + 72);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80B70050: not read further (by use): calls ebw_73050; fields + 8 */
static void ebw_70050(GM_CTX) {
    I2_FN(0x80B70050u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(8));
    NV_R(30, R(7));
    NV_R(29, R(6));
    NV_R(28, R(3));
    LFS(0, R(4) + 44);
    LFS(1, R(4) + 40);
    LFS(2, R(4) + 36);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
    LFS(0, R(6) + 8);
    STFS(R(3) + FB_PROF_NAME, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(29);
        R(6) = R(30);
        R(7) = R(31);
        R(3) = sp + 8;
        BL(0x80B700B8u, hle_fn_4_56600);
        LFS(0, sp + 8);
        STFS(R(28) + 0, 0);
        LFS(0, sp + 12);
        STFS(R(28) + FB_PARAM, 0);
        LFS(0, sp + 16);
        STFS(R(28) + FB_PROF_NAME, 0);
        LFS(0, R(29) + 8);
        STFS(R(28) + FB_PROF_NAME, 0);
    }
    LFS(2, R(31) + 8);
    LFS(1, R(30) + 8);
    LFS(0, R(28) + FB_PROF_NAME);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + FB_PROF_NAME, 0);
}

/* 0x80B70110: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_70110(GM_CTX) {
    return;
}

/* 0x80B70120: not read further (by use): calls ebw_72710 */
static void ebw_70120(GM_CTX) {
    I2_FN(0x80B70120u);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80B7013Cu, hle_fn_4_55CC0);
    R(3) = R(31);
    R(4) = EBW_DATA_8FB0;
    gm_set_u32(R(31) + FB_PARAM, R(4));
}

/* 0x80B70160: not read further (by use): calls ebw_72890, __dl__FPv */
static void ebw_70160(GM_CTX) {
    I2_FN(0x80B70160u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B7018Cu, hle_fn_4_55E40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B7019Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B701C0: not read further (by use): calls fn_800F1040, fn_800F1160, fn_800F57A0, fn_800F10B0, fn_800F10D0, fn_2_19A230 ..; fields + 4, + 60, + 64, + 68, + 72, + 76, + 80 */
static void ebw_701c0(GM_CTX) {
    I2_FN(0x80B701C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(AWMMAP_P));
    NV_R(27, R(3));
    NV_R(29, gm_u32(INFO_P));
    R(4) = R(27) + 60;
    R(0) = gm_u32(R(30) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B70200u, fn_800F1040);
    R(0) = gm_u32(R(30) + 13196);
    R(4) = R(27) + 72;
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B70218u, fn_800F1160);
    R(5) = 0x80B70000u;
    LFS(6, R(27) + 60);
    R(4) = R(5) + 23608;
    LFS(5, R(27) + 64);
    LFS(4, R(27) + 68);
    R(3) = 0x80430000u;
    LFS(2, F_130);
    NV_R(28, 0x80B90000u);
    LFS(1, R(27) + 80);
    R(0) = 4;
    FS(3, F(4) + F(2));
    LFS(0, R(4) + 4);
    LFS(2, R(27) + 72);
    FS(0, F(1) + F(0));
    LFS(1, R(27) + 76);
    STFS(R(27) + 84, 6);
    STFS(R(27) + 88, 5);
    STFS(R(27) + 92, 3);
    STFS(R(27) + FB_VTABLE, 2);
    STFS(R(27) + 100, 1);
    STFS(R(27) + 104, 0);
    STFS(R(27) + 36, 6);
    STFS(R(27) + 40, 5);
    STFS(R(27) + 44, 4);
    R(5) = gm_u32(AWMPLAYER_P);
    LFS(0, R(5) + 180);
    LFS(1, R(5) + 176);
    LFS(2, R(5) + 172);
    STFS(sp + 80, 2);
    gm_set_u32(EBW_DATA_917C, R(0));
    R(0) = gm_u32(R(29) + 96);
    STFS(sp + 12, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 28, 0);
    int skip_31 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_31 = 1;
    }
    int skip_32 = 0;
    if (!skip_31) {
        R(3) = 0x10000u;
        R(4) = gm_u32(R(30) + 13196);
        R(0) = R(3) + 25880;
        NV_R(31, gm_u32(R(5) + 556));
        R(0) = ((int32_t)R(4) * (int32_t)R(0));
        NV_R(29, 5);
        R(4) = R(31);
        NV_R(28, 0);
        R(5) = 4;
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80B702D4u, hle_fn_800F57A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_29 = 0;
        int skip_30 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 13196);
            R(4) = 0;
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x80B702F4u, fn_800F10B0);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(30) + 13196);
                R(4) = 1;
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(30) + R(0);
                R(3) = R(3) + 416;
                BL(0x80B70314u, fn_800F10B0);
                if (CMPS(R(3), 0) == 0) {
                    skip_29 = 1;
                }
            }
            if (!skip_29) {
                NV_R(29, 0);
                skip_30 = 1;
            }
        }
        if (!skip_30) {
            R(3) = 0x10000u;
            R(5) = gm_u32(R(30) + 13196);
            R(0) = R(3) + 25880;
            R(4) = R(31);
            R(0) = ((int32_t)R(5) * (int32_t)R(0));
            R(5) = 8;
            R(3) = R(30) + R(0);
            R(3) = R(3) + 13204;
            BL(0x80B70348u, hle_fn_800F57A0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 13196);
                R(4) = 2;
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(30) + R(0);
                R(3) = R(3) + 416;
                BL(0x80B70368u, fn_800F10B0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(29, 2);
                    skip_30 = 1;
                }
            }
            if (!skip_30) {
                R(3) = 0x10000u;
                R(5) = gm_u32(R(30) + 13196);
                R(0) = R(3) + 25880;
                R(4) = R(31);
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(5) = 16;
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80B7039Cu, hle_fn_800F57A0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(30) + 13196);
                    R(4) = 3;
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x80B703BCu, fn_800F10B0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(29, 3);
                        skip_30 = 1;
                    }
                }
                if (!skip_30) {
                    R(3) = 0x10000u;
                    R(5) = gm_u32(R(30) + 13196);
                    R(0) = R(3) + 25880;
                    R(4) = R(31);
                    R(0) = ((int32_t)R(5) * (int32_t)R(0));
                    R(5) = 32;
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80B703F0u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u32(R(30) + 13196);
                        R(4) = 4;
                        R(0) = ((int32_t)R(0) * 3064);
                        R(3) = R(30) + R(0);
                        R(3) = R(3) + 416;
                        BL(0x80B70410u, fn_800F10B0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(29, 4);
                        }
                    }
                }
            }
        }
        if (CMPS(R(29), 5) != 0) {
            R(0) = gm_u32(R(30) + 13196);
            R(4) = R(29);
            R(5) = sp + 68;
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x80B70440u, fn_800F10D0);
            LFS(0, sp + 68);
            R(3) = R(27);
            STFS(R(27) + 36, 0);
            NV_R(28, 1);
            LFS(0, sp + 72);
            STFS(R(27) + 40, 0);
            LFS(0, sp + 76);
            STFS(R(27) + 44, 0);
            R(12) = gm_u32(R(27) + FB_PARAM);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B70470u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, 0x80430000u);
        R(3) = gm_u32(AWMPLAYER_P);
        BL(0x80B7047Cu, hle_fn_2_19A230);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80B70000u;
            R(9) = 0x80B90000u;
            LFS(0, F_0_5C18);
            R(7) = 0x80B90000u;
            R(5) = 0x80B90000u;
            R(8) = R(9) - 7384;
            R(6) = R(7) - 7372;
            R(3) = 0x80B90000u;
            R(4) = R(5) - 7360;
            R(0) = 5;
            STFS(sp + 32, 0);
            STFS(sp + 36, 0);
            STFS(sp + 40, 0);
            STFS(EBW_BSS_E328, 0);
            STFS(R(8) + 4, 0);
            STFS(R(8) + 8, 0);
            STFS(EBW_BSS_E334, 0);
            STFS(R(6) + 4, 0);
            STFS(R(6) + 8, 0);
            STFS(EBW_BSS_E340, 0);
            STFS(R(4) + 4, 0);
            STFS(R(4) + 8, 0);
            gm_set_u32(EBW_DATA_917C, R(0));
            skip_32 = 1;
        }
        if (!skip_32) {
            if (CMPS(R(28), 0) != 0) {
                skip_32 = 1;
            }
            if (!skip_32) {
                R(3) = gm_u32(R(29) - 24160);
                R(4) = R(31);
                BL(0x80B704F8u, hle_fn_2_19A390);
                if (CMPS(R(3), 0) != 0) {
                    LFS(2, R(27) + 60);
                    LFS(1, R(27) + 64);
                    LFS(0, R(27) + 68);
                    STFS(R(27) + 36, 2);
                    STFS(R(27) + 40, 1);
                    STFS(R(27) + 44, 0);
                    skip_32 = 1;
                }
                if (!skip_32) {
                    R(12) = gm_u32(R(27) + FB_PARAM);
                    R(4) = R(27);
                    R(3) = sp + 56;
                    R(12) = gm_u32(R(12) + 120);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B70534u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(0, sp + 56);
                    STFS(R(27) + 36, 0);
                    LFS(0, sp + 60);
                    STFS(R(27) + 40, 0);
                    LFS(0, sp + 64);
                    STFS(R(27) + 44, 0);
                    skip_32 = 1;
                }
            }
        }
    }
    if (!skip_32) {
        R(12) = gm_u32(R(27) + FB_PARAM);
        R(4) = R(27);
        R(3) = sp + 44;
        R(12) = gm_u32(R(12) + 120);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B70568u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 44);
        R(0) = 6;
        STFS(R(27) + 36, 0);
        LFS(0, sp + 48);
        STFS(R(27) + 40, 0);
        LFS(0, sp + 52);
        STFS(R(27) + 44, 0);
        gm_set_u32(R(28) - 28292, R(0));
    }
    R(3) = R(27) + 124;
    R(4) = EBW_RO_5C38;
    LFS(1, R(4) + 8);
    LFS(2, R(4) + 12);
    LFS(3, R(4) + 16);
    LFS(4, R(4) + 20);
    BL(0x80B705A8u, hle_fn_4_50800);
    R(11) = sp + 128;
}

/* 0x80B705C0: not read further (by use): calls ebw_6d310, ebw_72ba0; fields + 4, + 36, + 40, + 44, + 92, + 104, + 148, + 152 */
static void ebw_705c0(GM_CTX) {
    I2_FN(0x80B705C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24160);
    LFS(1, R(3) + 44);
    LFS(4, R(4) + 180);
    LFS(0, R(3) + 104);
    LFS(2, R(3) + 40);
    cr_fcmp(ctx, 0, F(0), F(4));
    LFS(3, R(3) + 36);
    LFS(5, R(4) + 176);
    LFS(0, R(4) + 172);
    STFS(sp + 68, 3);
    STFS(sp + 12, 2);
    STFS(sp + 28, 1);
    STFS(sp + 56, 0);
    STFS(sp + 60, 5);
    STFS(sp + 64, 4);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 92);
        if (wm_fle(GM_PASS, 4, 0)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        LFS(1, sp + 64);
        LFS(0, R(4) + 192);
        LFS(2, sp + 60);
        FS(3, F(1) - F(0));
        LFS(1, R(4) + 188);
        LFS(0, R(3) + 44);
        FS(4, F(2) - F(1));
        LFS(2, sp + 56);
        LFS(1, R(4) + 184);
        FS(0, F(0) + F(3));
        STFS(sp + 48, 4);
        FS(1, F(2) - F(1));
        STFS(sp + 52, 3);
        STFS(sp + 44, 1);
        STFS(R(3) + 44, 0);
    }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 128);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B7068Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(4) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B706A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 124;
    BL(0x80B706ACu, hle_fn_4_508C0);
    LFS(5, R(31) + 156);
    R(3) = R(31);
    LFS(4, R(31) + 152);
    R(4) = 1;
    LFS(3, R(31) + 148);
    LFS(2, R(31) + 36);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 44);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(4));
    STFS(sp + 32, 3);
    FS(0, F(0) + F(5));
    R(5) = gm_u8(R(31) + 164);
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(R(31) + 36, 2);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 44, 0);
    BL(0x80B706F8u, hle_fn_4_56150);
    LFS(2, R(31) + 36);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 44);
    STFS(R(31) + 12, 2);
    STFS(R(31) + 16, 1);
    STFS(R(31) + 20, 0);
}

/* 0x80B70730: not read further (by use): no calls; fields + 4, + 36, + 40, + 44 */
static void ebw_70730(GM_CTX) {
    I2_FN(0x80B70730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = R(31);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(5) = R(31) + 36;
    LFS(0, R(3) + 44);
    R(12) = gm_u32(R(12) + 112);
    LFS(1, R(3) + 40);
    LFS(2, R(3) + 36);
    R(3) = sp + 44;
    STFS(sp + 56, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B70778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 44);
    R(4) = R(31);
    STFS(R(31) + 36, 0);
    R(3) = sp + 32;
    R(5) = R(31) + 12;
    LFS(0, sp + 48);
    STFS(R(31) + 40, 0);
    LFS(0, sp + 52);
    STFS(R(31) + 44, 0);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B707ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 32);
    STFS(R(31) + 12, 0);
    LFS(0, sp + 36);
    STFS(R(31) + 16, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 20, 0);
}

/* 0x80B707E0: not read further (by use): no calls; fields + 8 */
static void ebw_707e0(GM_CTX) {
    LFS(1, R(5) + 8);
    LFS(0, R(5) + 4);
    LFS(2, R(5) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 1);
    LFS(0, R(4) + 68);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 8, 0);
    }
    LFS(1, R(3) + 8);
    LFS(0, R(4) + 80);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + 8, 0);
}

/* 0x80B70820: not read further (by use): no calls */
static void ebw_70820(GM_CTX) {
    GM_FN(0x80B70820u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    R(0) = gm_u32(R(3) + 576);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    LFS(2, R(3) + 172);
    STFS(sp + 32, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) == 0) {
            R(3) = 0x80B90000u;
            R(0) = gm_u32(EBW_DATA_917C);
            if (CMPS(R(0), 5) != 0) {
                R(3) = 5;
                return;
            }
            R(3) = 6;
            return;
        }
        R(3) = 6;
        return;
    }
    R(3) = 0x80B90000u;
    R(0) = gm_u32(EBW_DATA_917C);
    if (CMPS(R(0), 4) == 0) {
        R(3) = 6;
        return;
    }
    R(3) = 4;
}

/* 0x80B708A0: not read further (by use): no calls; fields + 92, + 104 */
static void ebw_708a0(GM_CTX) {
    LFS(1, R(5) + 8);
    R(0) = 6;
    LFS(0, R(4) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 4;
    } else {
        if (CR_BIT(ctx, 0)) {
            R(0) = 5;
        }
    }
    LFS(1, R(4) + 8);
    LFS(0, R(3) + 92);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, R(5) + 0);
        LFS(0, R(3) + 104);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(0);
            return;
        }
    }
    R(0) = 6;
    R(3) = R(0);
}

/* 0x80B708F0: not read further (by use): no calls; fields + 4, + 36, + 40, + 44 */
static void ebw_708f0(GM_CTX) {
    I2_FN(0x80B708F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(3, F_0_5C18);
    R(7) = gm_u32(AWMPLAYER_P);
    R(6) = 0x80B90000u;
    LFS(1, R(3) + 40);
    R(5) = R(6) - 7360;
    LFS(6, R(7) + 172);
    LFS(0, R(7) + 184);
    FS(1, F(1) + F(3));
    LFS(4, R(7) + 180);
    FS(7, F(6) - F(0));
    LFS(2, R(3) + 36);
    LFS(0, R(3) + 44);
    LFS(5, R(7) + 176);
    FS(2, F(2) + F(7));
    STFS(sp + 20, 6);
    FS(0, F(0) + F(3));
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 0);
    LFS(2, EBW_BSS_E340);
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    FS(2, F(2) + F(7));
    FS(1, F(1) + F(3));
    STFS(sp + 24, 5);
    FS(0, F(0) + F(3));
    STFS(sp + 28, 4);
    STFS(sp + 8, 7);
    STFS(sp + 16, 3);
    STFS(sp + 12, 3);
    STFS(EBW_BSS_E340, 2);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 76);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B709A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B709B0: not read further (by use): calls fn_800FA1D0, PSVECMag; fields + 4, + 36, + 40, + 44, + 68, + 208, + 212, + 216 */
static void ebw_709b0(GM_CTX) {
    I2_FN(0x80B709B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    LFS(0, R(5) + 0);
    STFS(R(3) + 296, 0);
    LFS(0, R(5) + 4);
    STFS(R(3) + 300, 0);
    LFS(0, R(5) + 8);
    STFS(R(3) + 304, 0);
    LFS(0, R(6) + 0);
    STFS(R(3) + 308, 0);
    LFS(0, R(6) + 4);
    STFS(R(3) + 312, 0);
    LFS(0, R(6) + 8);
    STFS(R(3) + 316, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 8);
        LFS(0, R(6) + 8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80370000u;
            LFS(0, D_80377DC8);
            R(4) = R(4) + 32200;
            STFS(R(3) + 268, 0);
            LFS(0, R(4) + 4);
            STFS(R(3) + 272, 0);
            LFS(0, R(4) + 8);
            STFS(R(3) + 276, 0);
            return;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80370000u;
        LFS(0, D_80377DC8);
        R(4) = R(4) + 32200;
        STFS(R(3) + 268, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 272, 0);
        LFS(0, R(4) + 8);
        STFS(R(3) + 276, 0);
    }
    R(4) = 0x80B90000u;
    R(0) = gm_u32(EBW_DATA_917C);
    if (CMPS(R(0), 5) == 0) {
        LFS(1, R(5) + 8);
        LFS(0, R(3) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
    }
    if (CMPS(R(0), 4) == 0) {
        LFS(1, R(5) + 8);
        LFS(0, R(3) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            return;
        }
    }
    LFS(1, R(5) + 0);
    R(0) = 0;
    LFS(0, R(6) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_33 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 4);
        LFS(0, R(6) + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(5) + 8);
            LFS(0, R(6) + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) skip_33 = 1;
        }
    }
    if (!skip_33) {
        R(0) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_34 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_PARAM);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B70B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        gm_set_u8(R(29) + 320, (uint8_t)R(3));
        if (!CR_BIT(ctx, 2)) {
            skip_34 = 1;
        }
        if (!skip_34) {
            return;
        }
    }
    if (!skip_34) {
        R(0) = 1;
        gm_set_u8(R(3) + 320, (uint8_t)R(0));
    }
    R(4) = 0x80B70000u;
    R(3) = R(30);
    LFS(31, F_0_5C18);
    STFS(sp + 80, 31);
    FU(30) = FU(31);
    STFS(sp + 84, 31);
    STFS(sp + 88, 31);
    STFS(R(29) + 196, 31);
    STFS(R(29) + 200, 31);
    STFS(R(29) + 204, 31);
    STFS(sp + 68, 31);
    STFS(sp + 72, 31);
    STFS(sp + 76, 31);
    STFS(R(29) + AC_SCALE_X, 31);
    STFS(R(29) + AC_SCALE_Y, 31);
    STFS(R(29) + AC_SCALE_Z, 31);
    BL(0x80B70B6Cu, hle_fn_800FA1D0);
    if (CMPS(R(3), 0) == 0) {
        LFS(3, R(30) + 4);
        LFS(2, R(29) + 40);
        LFS(1, R(30) + 8);
        LFS(0, R(29) + 68);
        FS(31, F(3) - F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(29) + 44);
            FS(30, F(1) - F(0));
        } else {
            FS(30, F(1) - F(0));
        }
    }
    LFS(1, R(30) + 0);
    R(0) = 0;
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 4);
        LFS(0, R(31) + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 8);
            LFS(0, R(31) + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    if (CMPS(R(0), 0) != 0) {
        LFS(4, R(30) + 0);
        F(2) = frsp(F(30));
        LFS(1, R(29) + 36);
        F(3) = frsp(F(31));
        LFS(0, R(29) + AC_SCALE_Z);
        R(0) = 1;
        FS(4, F(4) - F(1));
        LFS(1, R(29) + AC_SCALE_Y);
        FS(5, F(2) - F(0));
        LFS(0, R(29) + AC_SCALE_X);
        R(3) = sp + 20;
        STFS(R(29) + 208, 4);
        FS(1, F(3) - F(1));
        STFS(R(29) + 212, 3);
        FS(0, F(4) - F(0));
        STFS(R(29) + 216, 2);
        gm_set_u8(R(29) + AC_SPEED_MAX_Y, (uint8_t)R(0));
        STFS(sp + 56, 4);
        STFS(sp + 60, 31);
        STFS(sp + 64, 30);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 5);
        BL(0x80B70C40u, PSVECMag_801C14C0);
        STFS(R(29) + AC_SPEED_MAX_X, 1);
    } else {
        F(2) = frsp(F(30));
        LFS(0, R(29) + AC_SCALE_Z);
        F(3) = frsp(F(31));
        R(3) = 0x80B70000u;
        LFS(4, F_0_5C18);
        R(0) = 1;
        LFS(1, R(29) + AC_SCALE_Y);
        FS(5, F(2) - F(0));
        LFS(0, R(29) + AC_SCALE_X);
        R(3) = sp + 8;
        STFS(R(29) + 208, 4);
        FS(1, F(3) - F(1));
        FS(0, F(4) - F(0));
        STFS(R(29) + 212, 3);
        STFS(R(29) + 216, 2);
        gm_set_u8(R(29) + AC_SPEED_MAX_Y, (uint8_t)R(0));
        STFS(sp + 44, 4);
        STFS(sp + 48, 31);
        STFS(sp + 52, 30);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 5);
        BL(0x80B70CA4u, PSVECMag_801C14C0);
        STFS(R(29) + AC_SPEED_MAX_X, 1);
    }
    LFS(5, R(29) + 216);
    LFS(4, R(29) + 212);
    LFS(3, R(29) + 208);
    LFS(2, R(29) + AC_SPEED_F);
    LFS(1, R(29) + AC_MAX_SPEED_F);
    LFS(0, R(29) + AC_ACCEL_Y);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(4));
    STFS(sp + 32, 3);
    FS(0, F(0) + F(5));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(R(29) + AC_SPEED_F, 2);
    STFS(R(29) + AC_MAX_SPEED_F, 1);
    STFS(R(29) + AC_ACCEL_Y, 0);
}

/* 0x80B70D10: not read further (by use): calls ebw_72ba0; fields + 4, + 12, + 16, + 20, + 120, + 308, + 312, + 316 */
static void ebw_70d10(GM_CTX) {
    I2_FN(0x80B70D10u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 8;
        R(5) = 1;
        BL(0x80B70D50u, hle_fn_4_56150);
    }
    R(12) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(30);
    R(4) = R(30) + 296;
    R(5) = R(30) + 308;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B70D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 320, (uint8_t)R(3));
    if (!CR_BIT(ctx, 2)) {
        FU(1) = FU(31) & ~0x8000000000000000ull;
        R(0) = 0;
        LFS(2, R(30) + 316);
        LFS(0, R(30) + 20);
        F(7) = frsp(F(1));
        LFS(1, R(30) + 312);
        FS(5, F(2) - F(0));
        LFS(0, R(30) + 16);
        LFS(4, R(31) + 0);
        FS(6, F(1) - F(0));
        LFS(1, R(30) + 308);
        LFS(0, R(30) + 12);
        LFS(3, R(31) + 4);
        FS(0, F(1) - F(0));
        LFS(2, R(31) + 8);
        STFS(R(30) + AC_MAX_FALL_SPEED, 7);
        STFS(R(30) + AC_ACCEL_F, 4);
        STFS(R(30) + AC_PROPERTIES, 3);
        STFS(R(30) + AC_VISIBLE, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 6);
        STFS(sp + 16, 5);
        STFS(R(30) + AC_LAST_POS_X, 0);
        STFS(R(30) + AC_LAST_POS_Y, 6);
        STFS(R(30) + 192, 5);
        gm_set_u8(R(30) + 646, (uint8_t)R(0));
        gm_set_u8(R(30) + 645, (uint8_t)R(0));
    }
}

/* 0x80B70E10: not read further (by use): calls fn_800F9F10, fn_800F9CD0, ebw_72ba0, ebw_72bd0; fields + 44, + 68, + 80, + 120, + 184, + 188, + 192, + 196 */
static void ebw_70e10(GM_CTX) {
    I2_FN(0x80B70E10u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 320);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    NV_R(30, 0x80B70000u);
    LFS(0, R(3) + 280);
    LFS(1, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = sp + 56;
    R(4) = sp + 44;
    BL(0x80B70E60u, hle_fn_800F9F10);
    R(3) = sp + 32;
    R(4) = R(31) + 308;
    BL(0x80B70E6Cu, hle_fn_800F9CD0);
    R(3) = 0x80B70000u;
    FU(2) = FU(31) & ~0x8000000000000000ull;
    LFS(1, R(31) + AC_MAX_FALL_SPEED);
    R(4) = 0;
    LFS(0, F_1_5C1C);
    F(5) = frsp(F(2));
    LFS(4, R(31) + 192);
    FS(6, F(0) / F(1));
    LFS(3, R(31) + AC_LAST_POS_Y);
    LFS(2, R(31) + AC_LAST_POS_X);
    LFS(1, R(31) + 192);
    LFS(0, R(30) + 23576);
    FS(4, F(4) * F(5));
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    STFS(sp + 28, 4);
    FS(4, F(4) * F(6));
    FS(5, F(3) * F(6));
    STFS(sp + 20, 2);
    FS(2, F(2) * F(6));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 24, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    STFS(R(31) + 196, 2);
    STFS(R(31) + 200, 5);
    STFS(R(31) + 204, 4);
    int skip_35 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + 44);
        LFS(0, R(31) + 80);
        if (wm_fle(GM_PASS, 1, 0)) skip_35 = 1;
    }
    int skip_37 = 0;
    if (!skip_35) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + 192);
        LFS(0, F_0_5C18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_37 = 1;
        }
        if (!skip_37) {
            LFS(1, R(31) + 44);
            LFS(0, R(31) + 68);
            if (!wm_fge(GM_PASS, 1, 0)) {
                skip_37 = 1;
            }
        }
    }
    if (!skip_37) {
        R(3) = 0x80B70000u;
        R(4) = 1;
        LFS(0, F_0_5C18);
        STFS(R(31) + 204, 0);
    }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + 192);
    LFS(0, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_36 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(1, sp + 36);
        LFS(0, sp + 60);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_36 = 1;
    }
    int skip_38 = 0;
    if (!skip_36) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + 192);
        LFS(0, F_0_5C18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_38 = 1;
        }
        if (!skip_38) {
            LFS(1, sp + 36);
            LFS(0, sp + 48);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                skip_38 = 1;
            }
        }
    }
    if (!skip_38) {
        R(3) = 0x80B70000u;
        R(4) = 1;
        LFS(0, F_0_5C18);
        STFS(R(31) + 204, 0);
    }
    R(0) = gm_u32(R(31) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_5C18);
        STFS(R(31) + 196, 0);
        STFS(R(31) + 200, 0);
    }
    R(0) = gm_u32(R(31) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(4), 0x1u) == 0) {
            R(0) = gm_u8(R(31) + 645);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_40 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80B70000u;
                LFS(1, R(31) + AC_LAST_POS_X);
                LFS(0, F_0_5C18);
                cr_fcmp(ctx, 0, F(1), F(0));
                int skip_39 = 0;
                if (CR_BIT(ctx, 1)) {
                    LFS(1, sp + 32);
                    LFS(0, sp + 44);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        skip_39 = 1;
                    }
                }
                if (!skip_39) {
                    R(3) = 0x80B70000u;
                    LFS(1, R(31) + AC_LAST_POS_X);
                    LFS(0, F_0_5C18);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, sp + 32);
                        LFS(0, sp + 56);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            skip_39 = 1;
                        }
                    }
                    if (!skip_39) {
                        R(3) = 0x80B70000u;
                        LFS(0, R(31) + AC_LAST_POS_X);
                        LFS(1, F_0_5C18);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 2)) {
                            skip_40 = 1;
                        }
                    }
                }
                if (!skip_40) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 645, (uint8_t)R(0));
                }
            }
            R(0) = gm_u8(R(31) + 646);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_42 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80B70000u;
                LFS(1, R(31) + AC_LAST_POS_Y);
                LFS(0, F_0_5C18);
                cr_fcmp(ctx, 0, F(1), F(0));
                int skip_41 = 0;
                if (CR_BIT(ctx, 1)) {
                    LFS(1, sp + 36);
                    LFS(0, sp + 60);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        skip_41 = 1;
                    }
                }
                if (!skip_41) {
                    R(3) = 0x80B70000u;
                    LFS(1, R(31) + AC_LAST_POS_Y);
                    LFS(0, F_0_5C18);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, sp + 36);
                        LFS(0, sp + 60);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            skip_41 = 1;
                        }
                    }
                    if (!skip_41) {
                        R(3) = 0x80B70000u;
                        LFS(0, R(31) + AC_LAST_POS_Y);
                        LFS(1, F_0_5C18);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 2)) {
                            skip_42 = 1;
                        }
                    }
                }
                if (!skip_42) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 646, (uint8_t)R(0));
                }
            }
            R(0) = gm_u8(R(31) + 645);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(31) + 646);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 8;
                    R(5) = 0;
                    BL(0x80B710BCu, hle_fn_4_56150);
                    R(3) = R(31);
                    R(4) = 8;
                    R(5) = 0;
                    BL(0x80B710CCu, hle_fn_4_56180);
                }
            }
        }
    }
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, R(31) + 196);
    LFS(3, R(31) + AC_MAX_SPEED_F);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 200);
    LFS(1, R(31) + AC_ACCEL_Y);
    LFS(0, R(31) + 204);
    FS(2, F(3) + F(2));
    STFS(R(31) + AC_SPEED_F, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_MAX_SPEED_F, 2);
    STFS(R(31) + AC_ACCEL_Y, 0);
}

/* 0x80B71120: not read further (by use): calls PSVECMag, ebw_72ba0; fields + 248, + 268, + 272, + 276 */
static void ebw_71120(GM_CTX) {
    I2_FN(0x80B71120u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(31, 0x80B70000u);
    LFS(3, F_0_5C18);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_ACCEL_Y);
    LFS(1, R(3) + AC_MAX_SPEED_F);
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(3) + AC_SPEED_F);
    FU(5) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SCALE_X, 3);
    FU(6) = FU(0) ^ 0x8000000000000000ull;
    F(0) = frsp(F(4));
    F(1) = frsp(F(5));
    STFS(R(3) + AC_SCALE_Y, 3);
    F(2) = frsp(F(6));
    STFS(R(3) + AC_SCALE_Z, 3);
    FS(8, F(0) - F(3));
    FS(7, F(1) - F(3));
    STFS(R(3) + 212, 1);
    FS(1, F(2) - F(3));
    STFS(R(3) + 208, 2);
    STFS(R(3) + 216, 0);
    gm_set_u8(R(3) + AC_SPEED_MAX_Y, (uint8_t)R(0));
    R(3) = sp + 8;
    STFS(sp + 56, 3);
    STFS(sp + 60, 3);
    STFS(sp + 64, 3);
    STFS(sp + 44, 6);
    STFS(sp + 48, 5);
    STFS(sp + 52, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 7);
    STFS(sp + 16, 8);
    BL(0x80B711BCu, PSVECMag_801C14C0);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    R(3) = R(30);
    R(5) = gm_u8(R(30) + AC_SPEED_MAX_Y);
    R(4) = 4;
    BL(0x80B711D0u, hle_fn_4_56150);
    LFS(0, R(31) + 23576);
    STFS(R(30) + AC_SPEED_F, 0);
    STFS(R(30) + AC_MAX_SPEED_F, 0);
    STFS(R(30) + AC_ACCEL_Y, 0);
    STFS(R(30) + 196, 0);
    STFS(R(30) + 200, 0);
    STFS(R(30) + 204, 0);
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    STFS(sp + 40, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
}

/* 0x80B71220: not read further (by use): no calls; fields + 12, + 16, + 20, + 68, + 80 */
static void ebw_71220(GM_CTX) {
    LFS(2, R(4) + 0);
    LFS(0, R(3) + 12);
    FS(2, F(2) + F(1));
    FS(0, F(2) - F(0));
    STFS(R(4) + 0, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(3) + 12);
    FS(1, F(2) - F(1));
    LFS(2, R(5) + 8);
    FS(0, F(1) - F(0));
    STFS(R(5) + 0, 0);
    LFS(0, R(3) + 80);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        FU(2) = FU(0);
    }
    STFS(R(5) + 8, 2);
    R(6) = 0x80B70000u;
    F(2) = frsp(F(2));
    LFS(0, F_0_5C18);
    LFS(1, R(3) + 20);
    FS(1, F(2) - F(1));
    STFS(R(5) + 8, 1);
    LFS(3, R(3) + 68);
    LFS(1, R(3) + 20);
    LFS(2, R(4) + 4);
    FS(1, F(3) - F(1));
    STFS(R(4) + 8, 1);
    LFS(1, R(3) + 16);
    FS(1, F(2) - F(1));
    STFS(R(4) + 4, 1);
    LFS(2, R(5) + 4);
    LFS(1, R(3) + 16);
    FS(1, F(2) - F(1));
    STFS(R(5) + 4, 1);
    LFS(1, R(4) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(4) + 8, 0);
    }
    R(3) = 0x80B70000u;
    LFS(1, R(5) + 8);
    LFS(0, F_0_5C18);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(5) + 8, 0);
}

/* 0x80B712E0: not read further (by use): no calls */
static void ebw_712e0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(0, R(4) + 0);
    LFS(1, F_0_5C18);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    STFS(R(4) + 0, 1);
    R(3) = 0x80B70000u;
    LFS(1, F_0_5C18);
    LFS(0, R(5) + 0);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(5) + 0, 1);
}

/* 0x80B71330: not read further (by use): calls fn_800FA1D0, fn_800F9F10, fn_800F9CD0; fields + 68, + 80, + 120 */
static void ebw_71330(GM_CTX) {
    I2_FN(0x80B71330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = R(30);
    BL(0x80B71370u, hle_fn_800FA1D0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(30) + 8);
        LFS(0, R(29) + 68);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, R(29) + 80);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = sp + 32;
    R(4) = sp + 20;
    BL(0x80B713A0u, hle_fn_800F9F10);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B713ACu, hle_fn_800F9CD0);
    LFS(1, R(31) + 8);
    LFS(0, R(30) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, sp + 12);
        LFS(0, sp + 24);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    LFS(1, sp + 12);
    LFS(0, sp + 36);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80B71410: not read further (by use): calls fn_80100200 */
static void ebw_71410(GM_CTX) {
    I2_FN(0x80B71410u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(AWMPLAYER_P);
    R(5) = 0x80430000u;
    R(4) = gm_u32(AWMMAP_P);
    R(5) = gm_u32(R(3) + 556);
    R(3) = sp + 8;
    BL(0x80B71448u, hle_fn_80100200);
    LFS(0, sp + 16);
    R(4) = R(31);
    LFS(1, sp + 12);
    R(3) = R(30);
    LFS(2, sp + 8);
    R(5) = sp + 20;
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(31) + 4);
    R(12) = gm_u32(R(12) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B7147Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B714A0: not read further (by use): no calls */
static void ebw_714a0(GM_CTX) {
    R(7) = 0x80B90000u;
    LFS(1, R(5) + 8);
    R(6) = R(7) - 7384;
    LFS(3, EBW_BSS_E328);
    LFS(0, R(6) + 8);
    LFS(2, R(6) + 4);
    STFS(R(3) + FB_PARAM, 2);
    STFS(R(3) + 0, 3);
    STFS(R(3) + FB_PROF_NAME, 0);
    LFS(0, R(4) + 80);
    if (wm_fle(GM_PASS, 0, 1)) {
        LFS(0, R(4) + 68);
        if (wm_fle(GM_PASS, 1, 0)) {
            STFS(R(3) + 8, 1);
            return;
        }
    }
    LFS(1, R(5) + 8);
    LFS(0, R(4) + 80);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 8, 0);
        return;
    }
    LFS(0, R(4) + 68);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 8, 0);
}

/* 0x80B71520: not read further (by use): calls PSVECMag; fields + 44, + 80, + 92, + 104, + 120, + 136, + 140, + 144 */
static void ebw_71520(GM_CTX) {
    I2_FN(0x80B71520u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(5) = gm_u32(R(5) - 24160);
    LFS(0, R(3) + 92);
    LFS(1, R(5) + 180);
    LFS(2, R(5) + 176);
    cr_fcmp(ctx, 0, F(0), F(1));
    LFS(0, R(5) + 172);
    STFS(sp + 104, 0);
    STFS(sp + 108, 2);
    STFS(sp + 112, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 104);
        if (wm_fge(GM_PASS, 1, 0)) {
            NV_R(30, 1);
        }
    }
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    if (CMPS(R(4), 4) != 0) {
        if (CMPS(R(4), 5) == 0) {
            R(4) = 0x80B70000u;
            LFS(0, sp + 112);
            LFS(1, F_130);
            LFS(2, R(3) + 80);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            FS(0, F(0) - F(1));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
            LFS(0, R(3) + 44);
            NV_R(31, 0x80B70000u);
            LFS(3, F_0_5C18);
            R(0) = 1;
            FS(31, F(2) - F(0));
            LFS(2, R(3) + 144);
            LFS(1, R(3) + 140);
            LFS(0, R(3) + 136);
            STFS(R(3) + 124, 3);
            FS(2, F(31) - F(2));
            FS(1, F(3) - F(1));
            STFS(R(3) + 128, 3);
            FS(0, F(3) - F(0));
            STFS(R(3) + 132, 31);
            gm_set_u8(R(3) + 164, (uint8_t)R(0));
            R(3) = sp + 8;
            STFS(sp + 56, 3);
            STFS(sp + 60, 3);
            STFS(sp + 64, 31);
            STFS(sp + 8, 0);
            STFS(sp + 12, 1);
            STFS(sp + 16, 2);
            BL(0x80B7172Cu, PSVECMag_801C14C0);
            LFS(0, R(31) + 23576);
            R(4) = 0x80B90000u;
            STFS(R(29) + 160, 1);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            R(3) = R(4) - 7372;
            STFS(R(29) + 136, 0);
            STFS(R(29) + 140, 0);
            STFS(R(29) + 144, 0);
            STFS(sp + 44, 0);
            STFS(sp + 48, 0);
            STFS(sp + 52, 0);
            STFS(sp + 32, 0);
            STFS(sp + 36, 0);
            STFS(sp + 40, 31);
            STFS(EBW_BSS_E334, 0);
            STFS(R(3) + 4, 0);
            STFS(R(3) + 8, 31);
            if (CR_BIT(ctx, 2)) {
                STFS(R(29) + 136, 0);
                LFS(0, R(3) + 4);
                STFS(R(29) + 140, 0);
                LFS(0, R(3) + 8);
                STFS(R(29) + 144, 0);
            }
            R(3) = 0x80B90000u;
            R(0) = 5;
            gm_set_u32(EBW_DATA_917C, R(0));
            return;
        }
        return;
    }
    LFS(0, sp + 112);
    R(4) = EBW_RO_5C38;
    LFS(2, R(3) + 68);
    LFS(1, R(4) + 4);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(0) + F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(0);
    }
    LFS(0, R(3) + 44);
    NV_R(31, 0x80B70000u);
    LFS(3, F_0_5C18);
    R(0) = 1;
    FS(31, F(2) - F(0));
    LFS(2, R(3) + 144);
    LFS(1, R(3) + 140);
    LFS(0, R(3) + 136);
    STFS(R(3) + 124, 3);
    FS(2, F(31) - F(2));
    FS(1, F(3) - F(1));
    STFS(R(3) + 128, 3);
    FS(0, F(3) - F(0));
    STFS(R(3) + 132, 31);
    gm_set_u8(R(3) + 164, (uint8_t)R(0));
    R(3) = sp + 20;
    STFS(sp + 92, 3);
    STFS(sp + 96, 3);
    STFS(sp + 100, 31);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    BL(0x80B71638u, PSVECMag_801C14C0);
    LFS(0, R(31) + 23576);
    R(4) = 0x80B90000u;
    STFS(R(29) + 160, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = R(4) - 7372;
    STFS(R(29) + 136, 0);
    STFS(R(29) + 140, 0);
    STFS(R(29) + 144, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 31);
    STFS(EBW_BSS_E334, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 31);
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + 136, 0);
        LFS(0, R(3) + 4);
        STFS(R(29) + 140, 0);
        LFS(0, R(3) + 8);
        STFS(R(29) + 144, 0);
    }
    R(3) = 0x80B90000u;
    R(0) = 4;
    gm_set_u32(EBW_DATA_917C, R(0));
}

/* 0x80B717C0: not read further (by use): calls fn_800F1040, fn_800F1160, fn_801002C0, fn_80100200, ebw_73820, fn_800F57A0 ..; fields + 0, + 4, + 8 */
static void ebw_717c0(GM_CTX) {
    I2_FN(0x80B717C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(6) = 0x80430000u;
    NV_R(29, R(4));
    NV_R(31, gm_u32(AWMMAP_P));
    NV_R(28, R(3));
    NV_R(30, R(5));
    R(4) = sp + 104;
    R(0) = gm_u32(R(31) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B71800u, fn_800F1040);
    R(0) = gm_u32(R(31) + 13196);
    R(4) = sp + 92;
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B71818u, fn_800F1160);
    LFS(0, sp + 104);
    NV_R(26, 0);
    STFS(R(28) + 0, 0);
    NV_R(27, 0);
    LFS(0, sp + 108);
    STFS(R(28) + FB_PARAM, 0);
    LFS(0, sp + 112);
    STFS(R(28) + FB_PROF_NAME, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 16);
        R(3) = R(3) - 1;
        if (CMPS(R(26), R(3)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 12);
        R(3) = R(31);
        R(4) = R(0) + R(27);
        BL(0x80B7184Cu, hle_fn_801002C0);
        R(4) = R(26) + 1;
        NV_R(25, R(3));
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(30) + 12);
        R(0) = R(0) + R(4);
        R(3) = R(31);
        R(4) = R(5) + R(0);
        BL(0x80B7186Cu, hle_fn_801002C0);
        NV_R(24, R(3));
        R(4) = R(31);
        R(5) = R(25);
        R(3) = sp + 56;
        BL(0x80B71880u, hle_fn_80100200);
        LFS(0, sp + 64);
        R(4) = R(31);
        LFS(1, sp + 60);
        R(5) = R(24);
        LFS(2, sp + 56);
        R(3) = sp + 44;
        STFS(sp + 80, 2);
        STFS(sp + 84, 1);
        STFS(sp + 88, 0);
        BL(0x80B718A8u, hle_fn_80100200);
        LFS(2, sp + 52);
        LFS(0, sp + 88);
        LFS(3, sp + 48);
        FS(1, F(2) - F(0));
        LFS(0, R(28) + FB_PROF_NAME);
        LFS(4, sp + 44);
        STFS(sp + 68, 4);
        FS(0, F(0) + F(1));
        STFS(sp + 72, 3);
        STFS(R(28) + FB_PROF_NAME, 0);
        R(0) = gm_u32(R(29) + 8);
        STFS(sp + 76, 2);
        if (CMPS(R(0), 4) == 0) {
            LFS(1, sp + 84);
            LFS(0, R(28) + FB_PARAM);
            FS(1, F(3) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(28) + FB_PARAM, 0);
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(26);
        R(6) = 128;
        BL(0x80B71908u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, sp + 68);
            LFS(2, sp + 80);
            LFS(1, sp + 72);
            LFS(0, sp + 84);
            FS(3, F(3) - F(2));
            LFS(2, R(28) + 0);
            FS(1, F(1) - F(0));
            LFS(0, R(28) + FB_PARAM);
            FS(2, F(2) + F(3));
            FS(0, F(0) + F(1));
            STFS(R(28) + 0, 2);
            STFS(R(28) + FB_PARAM, 0);
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(26);
        R(6) = 0x400000u;
        BL(0x80B71954u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 72);
            LFS(1, sp + 84);
            LFS(0, R(28) + FB_PARAM);
            FS(1, F(2) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(28) + FB_PARAM, 0);
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(26);
        R(6) = 0x80000000u;
        BL(0x80B71988u, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 68);
            LFS(1, sp + 80);
            LFS(0, R(28) + 0);
            FS(1, F(2) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(28) + 0, 0);
        }
        NV_R(27, R(27) + 5);
        NV_R(26, R(26) + 1);
    }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(30) + 12);
    R(0) = R(0) + R(3);
    R(3) = R(31);
    R(4) = R(4) + R(0);
    BL(0x80B719D8u, hle_fn_801002C0);
    R(4) = 0x10000u;
    R(5) = gm_u32(R(31) + 13196);
    R(0) = R(4) + 25880;
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(4) = R(3);
    R(5) = 16384;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80B719FCu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 0x80B70000u);
        NV_R(30, 0x80B70000u);
        LFS(3, F_0_5C18);
        R(0) = 1;
        LFS(4, F_M300);
        R(3) = sp + 8;
        LFS(2, R(29) + 360);
        LFS(1, R(29) + 356);
        LFS(0, R(29) + 352);
        FS(2, F(4) - F(2));
        STFS(R(29) + 340, 3);
        FS(1, F(3) - F(1));
        FS(0, F(3) - F(0));
        STFS(R(29) + 344, 3);
        STFS(R(29) + 348, 4);
        gm_set_u8(R(29) + 380, (uint8_t)R(0));
        STFS(sp + 32, 3);
        STFS(sp + 36, 3);
        STFS(sp + 40, 4);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x80B71A60u, PSVECMag_801C14C0);
        LFS(0, R(30) + 23576);
        R(3) = R(29);
        LFS(2, R(31) + 23728);
        R(4) = 2;
        STFS(R(29) + 376, 1);
        R(5) = 1;
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 2);
        STFS(R(29) + 352, 0);
        STFS(R(29) + 356, 0);
        STFS(R(29) + 360, 2);
        BL(0x80B71A94u, hle_fn_4_560F0);
    }
    LFS(2, R(29) + 68);
    R(3) = EBW_RO_5C38;
    LFS(0, R(28) + FB_PROF_NAME);
    LFS(1, R(3) + 4);
    FS(1, F(2) - F(1));
    FS(1, F(0) - F(1));
    STFS(R(28) + FB_PROF_NAME, 1);
    LFS(0, sp + 100);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(28) + FB_PROF_NAME, 0);
    }
    R(11) = sp + 160;
}

/* 0x80B71AE0: not read further (by use): no calls */
static void ebw_71ae0(GM_CTX) {
    if (CMPS(R(4), 2) == 0) {
        R(5) = 0x80B90000u;
        R(0) = gm_u32(EBW_DATA_917C);
        if (CMPS(R(0), 4) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 3) == 0) {
        R(5) = 0x80B90000u;
        R(0) = gm_u32(EBW_DATA_917C);
        if (CMPS(R(0), 5) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 4) != 0) {
        if (CMPS(R(4), 5) != 0) {
            if (CMPU(R(4), 0x1u) > 0) {
                if (CMPS(R(4), 2) == 0) {
                    LFS(1, R(3) + 44);
                    LFS(0, R(3) + 68);
                    if (!wm_fge(GM_PASS, 1, 0)) {
                        R(3) = 0;
                        return;
                    }
                    R(3) = 1;
                    return;
                }
                if (CMPS(R(4), 3) == 0) {
                    LFS(1, R(3) + 44);
                    LFS(0, R(3) + 80);
                    if (wm_fle(GM_PASS, 1, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x80B71B80: not read further (by use): calls ebw_73050; fields + 0 */
static void ebw_71b80(GM_CTX) {
    I2_FN(0x80B71B80u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(8));
    NV_R(30, R(7));
    NV_R(29, R(6));
    NV_R(28, R(3));
    LFS(0, R(4) + 44);
    LFS(1, R(4) + 40);
    LFS(2, R(4) + 36);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
    LFS(0, R(6) + 0);
    STFS(R(3) + 0, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(29);
        R(6) = R(30);
        R(7) = R(31);
        R(3) = sp + 8;
        BL(0x80B71BE8u, hle_fn_4_56600);
        LFS(0, sp + 8);
        STFS(R(28) + 0, 0);
        LFS(0, sp + 12);
        STFS(R(28) + FB_PARAM, 0);
        LFS(0, sp + 16);
        STFS(R(28) + FB_PROF_NAME, 0);
        LFS(0, R(29) + 0);
        STFS(R(28) + 0, 0);
    }
    LFS(2, R(31) + 0);
    LFS(1, R(30) + 0);
    LFS(0, R(28) + 0);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + 0, 0);
}

/* 0x80B71C40: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_71c40(GM_CTX) {
    return;
}

/* 0x80B71C50: not read further (by use): calls ebw_72710 */
static void ebw_71c50(GM_CTX) {
    I2_FN(0x80B71C50u);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x80B71C6Cu, hle_fn_4_55CC0);
    R(3) = R(31);
    R(4) = EBW_DATA_8F28;
    gm_set_u32(R(31) + FB_PARAM, R(4));
}

/* 0x80B71C90: not read further (by use): calls ebw_72890, __dl__FPv */
static void ebw_71c90(GM_CTX) {
    I2_FN(0x80B71C90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B71CBCu, hle_fn_4_55E40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B71CCCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B71CF0: not read further (by use): calls fn_800F1040; fields + 60, + 64, + 68 */
static void ebw_71cf0(GM_CTX) {
    I2_FN(0x80B71CF0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(AWMMAP_P);
    R(4) = R(31) + 60;
    R(0) = gm_u32(R(3) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x80B71D24u, fn_800F1040);
    LFS(2, R(31) + 60);
    LFS(1, R(31) + 64);
    LFS(0, R(31) + 68);
    STFS(R(31) + 36, 2);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 44, 0);
}

/* 0x80B71D50: not read further (by use): no calls; fields + 36, + 40, + 44 */
static void ebw_71d50(GM_CTX) {
    LFS(2, R(3) + 36);
    LFS(1, R(3) + 40);
    LFS(0, R(3) + 44);
    STFS(R(3) + 12, 2);
    STFS(R(3) + 16, 1);
    STFS(R(3) + 20, 0);
}

/* 0x80B71D70: not read further (by use): no calls */
static void ebw_71d70(GM_CTX) {
    R(3) = 6;
}

/* 0x80B71D80: not read further (by use): no calls */
static void ebw_71d80(GM_CTX) {
    R(6) = 0x80370000u;
    LFS(0, D_80377DC8);
    R(3) = R(6) + 32200;
    STFS(R(4) + 0, 0);
    LFS(0, R(3) + 4);
    STFS(R(4) + 4, 0);
    LFS(0, R(3) + 8);
    STFS(R(4) + 8, 0);
    LFS(0, D_80377DC8);
    STFS(R(5) + 0, 0);
    LFS(0, R(3) + 4);
    STFS(R(5) + 4, 0);
    LFS(0, R(3) + 8);
    STFS(R(5) + 8, 0);
}

/* 0x80B71DC0: not read further (by use): no calls */
static void ebw_71dc0(GM_CTX) {
    R(3) = 1;
}

/* 0x80B71DD0: not read further (by use): calls fn_800F1040 */
static void ebw_71dd0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = R(3);
    R(3) = gm_u32(AWMMAP_P);
    R(0) = gm_u32(R(3) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    fn_800F1040(ctx, base); return;
}

/* 0x80B71DF0: not read further (by use): calls ebw_72710 */
static void ebw_71df0(GM_CTX) {
    I2_FN(0x80B71DF0u);
    R(4) = 5;
    NV_R(31, R(3));
    BL(0x80B71E0Cu, hle_fn_4_55CC0);
    R(3) = R(31);
    R(4) = EBW_DATA_8EA0;
    gm_set_u32(R(31) + FB_PARAM, R(4));
}

/* 0x80B71E30: not read further (by use): calls ebw_72890, __dl__FPv */
static void ebw_71e30(GM_CTX) {
    I2_FN(0x80B71E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B71E5Cu, hle_fn_4_55E40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B71E6Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B71E90: not read further (by use): no calls */
static void ebw_71e90(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(4) + 172);
    STFS(R(3) + 36, 0);
    LFS(0, R(4) + 176);
    STFS(R(3) + 40, 0);
    LFS(0, R(4) + 180);
    STFS(R(3) + 44, 0);
}

/* 0x80B71EC0: not read further (by use): no calls */
static void ebw_71ec0(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(4) + 172);
    STFS(R(3) + 12, 0);
    LFS(0, R(4) + 176);
    STFS(R(3) + 16, 0);
    LFS(0, R(4) + 180);
    STFS(R(3) + 20, 0);
}

/* 0x80B71EF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_71ef0(GM_CTX) {
    return;
}

/* 0x80B71F00: not read further (by use): no calls */
static void ebw_71f00(GM_CTX) {
    R(3) = 6;
}

/* 0x80B71F10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_71f10(GM_CTX) {
    return;
}

/* 0x80B71F20: not read further (by use): calls ebw_70120 */
static void ebw_71f20(GM_CTX) {
    I2_FN(0x80B71F20u);
    NV_R(31, R(3));
    BL(0x80B71F38u, hle_fn_4_536D0);
    R(0) = 4;
    R(3) = EBW_DATA_8E18;
    gm_set_u32(R(31) + FB_PARAM, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + FB_PROF_NAME, R(0));
}

/* 0x80B71F70: not read further (by use): calls ebw_70160, __dl__FPv */
static void ebw_71f70(GM_CTX) {
    I2_FN(0x80B71F70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B71F9Cu, hle_fn_4_53710);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B71FACu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80B71FD0: not read further (by use): calls ebw_701c0, IsCourseFirstOmoteClear__6dWmLibFiii, PSVECMag, fn_2_199480, GetCourseTypeFromCourseNo__6dWmLibFi; fields + 36, + 40, + 44, + 136, + 140, + 144 */
static void ebw_71fd0(GM_CTX) {
    I2_FN(0x80B71FD0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x80B71FF4u, hle_fn_4_53770);
    R(3) = 7;
    R(4) = 37;
    R(5) = -1;
    BL(0x80B72004u, hle_IsCourseFirstOmoteClear__6dWmLibFiii);
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0x80B70000u);
        NV_R(29, 0x80B70000u);
        LFS(0, F_130);
        R(0) = 1;
        LFS(3, F_0_5C18);
        R(3) = sp + 20;
        FU(4) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, R(28) + 140);
        LFS(0, R(28) + 136);
        FS(5, F(3) - F(1));
        LFS(2, R(28) + 144);
        F(1) = frsp(F(4));
        STFS(R(28) + 124, 3);
        FS(0, F(3) - F(0));
        STFS(R(28) + 128, 3);
        FS(2, F(1) - F(2));
        STFS(R(28) + 132, 1);
        gm_set_u8(R(28) + 164, (uint8_t)R(0));
        STFS(sp + 80, 3);
        STFS(sp + 84, 3);
        STFS(sp + 88, 4);
        STFS(sp + 20, 0);
        STFS(sp + 24, 5);
        STFS(sp + 28, 2);
        BL(0x80B72070u, PSVECMag_801C14C0);
        LFS(0, R(30) + 23608);
        R(3) = 0x80B90000u;
        LFS(2, R(29) + 23576);
        R(0) = 5;
        FU(3) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(28) + 160, 1);
        STFS(R(28) + 136, 2);
        F(0) = frsp(F(3));
        STFS(R(28) + 140, 2);
        STFS(R(28) + 144, 0);
        STFS(sp + 68, 2);
        STFS(sp + 72, 2);
        STFS(sp + 76, 3);
        gm_set_u32(EBW_DATA_917C, R(0));
    }
    NV_R(29, 0x80430000u);
    R(3) = gm_u32(AWMPLAYER_P);
    BL(0x80B720B4u, hle_fn_2_199480);
    BL(0x80B720B8u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPS(R(3), 3) == 0) {
        NV_R(30, 0x80B70000u);
        NV_R(31, 0x80B70000u);
        LFS(0, F_130);
        R(0) = 1;
        LFS(3, F_0_5C18);
        R(3) = sp + 8;
        FU(4) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, R(28) + 140);
        LFS(0, R(28) + 136);
        FS(5, F(3) - F(1));
        LFS(2, R(28) + 144);
        F(1) = frsp(F(4));
        STFS(R(28) + 124, 3);
        FS(0, F(3) - F(0));
        STFS(R(28) + 128, 3);
        FS(2, F(1) - F(2));
        STFS(R(28) + 132, 1);
        gm_set_u8(R(28) + 164, (uint8_t)R(0));
        STFS(sp + 56, 3);
        STFS(sp + 60, 3);
        STFS(sp + 64, 4);
        STFS(sp + 8, 0);
        STFS(sp + 12, 5);
        STFS(sp + 16, 2);
        BL(0x80B72124u, PSVECMag_801C14C0);
        LFS(0, R(30) + 23608);
        R(3) = 0x80B90000u;
        LFS(3, R(31) + 23576);
        R(0) = 5;
        FU(4) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(28) + 160, 1);
        STFS(R(28) + 136, 3);
        F(0) = frsp(F(4));
        STFS(R(28) + 140, 3);
        STFS(R(28) + 144, 0);
        gm_set_u32(EBW_DATA_917C, R(0));
        R(3) = gm_u32(R(29) - 24160);
        STFS(sp + 44, 3);
        R(0) = gm_u32(R(3) + 556);
        gm_set_u32(R(3) + 560, R(0));
        LFS(7, R(28) + 144);
        LFS(6, R(28) + 140);
        LFS(5, R(28) + 136);
        LFS(2, R(28) + 36);
        LFS(1, R(28) + 40);
        LFS(0, R(28) + 44);
        FS(2, F(2) + F(5));
        FS(1, F(1) + F(6));
        STFS(sp + 48, 3);
        FS(0, F(0) + F(7));
        STFS(sp + 52, 4);
        STFS(sp + 32, 5);
        STFS(sp + 36, 6);
        STFS(sp + 40, 7);
        STFS(R(28) + 36, 2);
        STFS(R(28) + 40, 1);
        STFS(R(28) + 44, 0);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    LFS(0, R(3) + 180);
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 176);
    STFS(R(28) + 40, 1);
    NV_R(31, gm_u32(sp + 124));
    NV_R(30, gm_u32(sp + 120));
    NV_R(29, gm_u32(sp + 116));
    NV_R(28, gm_u32(sp + 112));
    STFS(sp + 92, 2);
    STFS(sp + 96, 1);
    STFS(sp + 100, 0);
}

/* 0x80B721F0: not read further (by use): calls ebw_72bd0, ebw_72a10 */
static void ebw_721f0(GM_CTX) {
    I2_FN(0x80B721F0u);
    R(4) = 32;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80B72210u, hle_fn_4_56180);
    R(3) = R(31);
    BL(0x80B72218u, hle_fn_4_55FC0);
    R(3) = R(31);
    R(4) = 32;
    R(5) = 1;
    BL(0x80B72228u, hle_fn_4_56180);
}

/* 0x80B72240: not read further (by use): calls ebw_705c0, ebw_72cf0, checkWalkPlayers__12daWmPlayer_cFv, fn_80100200; fields + 40 */
static void ebw_72240(GM_CTX) {
    I2_FN(0x80B72240u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    R(4) = gm_u32(AWMPLAYER_P);
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    STFS(sp + 44, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    BL(0x80B7227Cu, hle_fn_4_53B70);
    R(3) = R(30);
    BL(0x80B72284u, hle_fn_4_562A0);
    LFS(0, R(30) + 40);
    FS(0, F(0) + F(1));
    STFS(R(30) + 40, 0);
    BL(0x80B72294u, hle_checkWalkPlayers__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(31) - 24160);
        R(3) = 0x80430000u;
        R(4) = gm_u32(AWMMAP_P);
        R(3) = sp + 32;
        R(5) = gm_u32(R(5) + 556);
        BL(0x80B722B4u, hle_fn_80100200);
        LFS(0, sp + 36);
        STFS(R(30) + 40, 0);
    }
}

/* 0x80B722E0: not read further (by use): no calls; fields + 4, + 36, + 40, + 44 */
static void ebw_722e0(GM_CTX) {
    I2_FN(0x80B722E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = R(31);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(5) = R(31) + 36;
    LFS(0, R(3) + 44);
    R(12) = gm_u32(R(12) + 112);
    LFS(1, R(3) + 40);
    LFS(2, R(3) + 36);
    R(3) = sp + 32;
    STFS(sp + 44, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B72328u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 32);
    STFS(R(31) + 36, 0);
    LFS(0, sp + 36);
    STFS(R(31) + 40, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 44, 0);
}

/* 0x80B72360: not read further (by use): calls ebw_707e0; fields + 4 */
static void ebw_72360(GM_CTX) {
    I2_FN(0x80B72360u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(0, R(5) + 8);
    LFS(1, R(5) + 4);
    LFS(2, R(5) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
    R(3) = sp + 8;
    BL(0x80B7239Cu, hle_fn_4_53D90);
    LFS(0, sp + 8);
    STFS(R(30) + 0, 0);
    LFS(1, sp + 12);
    STFS(R(30) + FB_PARAM, 1);
    LFS(0, sp + 16);
    STFS(R(30) + FB_PROF_NAME, 0);
    LFS(0, R(31) + 64);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + FB_PARAM, 0);
    }
    LFS(1, R(30) + FB_PARAM);
    LFS(0, R(31) + 76);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + FB_PARAM, 0);
    }
}

/* 0x80B723F0: not read further (by use): no calls */
static void ebw_723f0(GM_CTX) {
    I2_FN(0x80B723F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(12) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B72420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 4);
    R(4) = R(31);
    R(3) = R(30);
    R(5) = sp + 8;
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B7243Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B72460: not read further (by use): no calls */
static void ebw_72460(GM_CTX) {
    R(5) = 0x80370000u;
    R(4) = R(5) + 32200;
    LFS(2, D_80377DC8);
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B72490: not read further (by use): no calls */
static void ebw_72490(GM_CTX) {
    LFS(0, R(5) + 8);
    LFS(1, R(5) + 4);
    LFS(2, R(5) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B724B0: not read further (by use): no calls */
static void ebw_724b0(GM_CTX) {
    LFS(0, R(4) + 80);
    LFS(1, R(4) + 76);
    LFS(2, R(4) + 72);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B724D0: not read further (by use): no calls */
static void ebw_724d0(GM_CTX) {
    LFS(0, R(4) + 68);
    LFS(1, R(4) + 64);
    LFS(2, R(4) + 60);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B724F0: not read further (by use): calls ebw_6d2c0 */
static void ebw_724f0(GM_CTX) {
    R(3) = R(3) + 208;
    hle_fn_4_50870(ctx, base); return;
}

/* 0x80B72500: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72500(GM_CTX) {
    return;
}

/* 0x80B72510: not read further (by use): no calls */
static void ebw_72510(GM_CTX) {
    R(3) = 6;
}

/* 0x80B72520: not read further (by use): no calls */
static void ebw_72520(GM_CTX) {
    R(5) = 0x80370000u;
    R(4) = R(5) + 32200;
    LFS(2, D_80377DC8);
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B72550: not read further (by use): no calls */
static void ebw_72550(GM_CTX) {
    LFS(0, R(5) + 8);
    LFS(1, R(5) + 4);
    LFS(2, R(5) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B72570: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72570(GM_CTX) {
    return;
}

/* 0x80B72580: not read further (by use): no calls */
static void ebw_72580(GM_CTX) {
    R(3) = 1;
}

/* 0x80B72590: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72590(GM_CTX) {
    return;
}

/* 0x80B725A0: not read further (by use): no calls */
static void ebw_725a0(GM_CTX) {
    LFS(0, R(6) + 8);
    LFS(1, R(6) + 4);
    LFS(2, R(6) + 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B725C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_725c0(GM_CTX) {
    return;
}

/* 0x80B725D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_725d0(GM_CTX) {
    return;
}

/* 0x80B725E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_725e0(GM_CTX) {
    return;
}

/* 0x80B725F0: not read further (by use): no calls */
static void ebw_725f0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B72600: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72600(GM_CTX) {
    return;
}

/* 0x80B72610: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72610(GM_CTX) {
    return;
}

/* 0x80B72620: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72620(GM_CTX) {
    return;
}

/* 0x80B72630: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72630(GM_CTX) {
    return;
}

/* 0x80B72640: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72640(GM_CTX) {
    return;
}

/* 0x80B72650: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72650(GM_CTX) {
    return;
}

/* 0x80B72660: not read further (by use): calls __register_global_object */
static void ebw_72660(GM_CTX) {
    I2_FN(0x80B72660u);
    gptr sp = gm_frame_sp;
    R(5) = EBW_RO_5C18;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 56);
    R(6) = EBW_DATA_8DF0;
    LFS(1, R(5) + 60);
    LFS(0, R(5) + 64);
    R(0) = gm_u32(OBJ_INIT_12);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_EBW_726F0;
    R(5) = EBW_BSS_E308;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80B726C4u, __register_global_object_80B1CAC0);
    R(4) = 0x80430000u;
    R(3) = 0x80B90000u;
    R(0) = gm_u32(OBJ_INIT_G);
    gm_set_u32(EBW_BSS_E314, R(0));
}

/* 0x80B726F0: not read further (by use): calls __destroy_arr */
static void ebw_726f0(GM_CTX) {
    R(3) = EBW_DATA_8DF0;
    R(5) = 36;
    R(4) = FN_EBW_6D1C0;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80B72710: not read further (by use): calls ebw_6d200, __construct_array, ebw_6d250 */
static void ebw_72710(GM_CTX) {
    I2_FN(0x80B72710u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(5) = EBW_DATA_9180;
    NV_R(29, EBW_RO_5C60);
    NV_R(28, R(3));
    LFS(0, R(29) + 44);
    gm_set_u32(R(3) + FB_PARAM, R(5));
    gm_set_u32(R(3) + FB_PROF_NAME, R(4));
    STFS(sp + 56, 0);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(sp + 44, 0);
    STFS(sp + 48, 0);
    STFS(sp + 52, 0);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 0);
    STFS(R(3) + 44, 0);
    gm_set_u32(R(3) + 112, R(0));
    gm_set_u32(R(3) + 116, R(0));
    gm_set_u32(R(3) + 120, R(0));
    R(3) = R(3) + 124;
    BL(0x80B72794u, hle_fn_4_507B0);
    LFS(0, R(29) + 44);
    R(3) = R(28) + 208;
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    STFS(sp + 40, 0);
    STFS(R(28) + AC_LAST_POS_X, 0);
    STFS(R(28) + AC_LAST_POS_Y, 0);
    STFS(R(28) + 192, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(R(28) + 196, 0);
    STFS(R(28) + 200, 0);
    STFS(R(28) + 204, 0);
    BL(0x80B727D0u, hle_fn_4_507B0);
    LFS(0, R(29) + 44);
    R(3) = R(28) + 340;
    STFS(R(28) + AC_MAX_FALL_SPEED, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(R(28) + AC_ACCEL_F, 0);
    STFS(R(28) + AC_PROPERTIES, 0);
    STFS(R(28) + AC_VISIBLE, 0);
    BL(0x80B727F8u, hle_fn_4_507B0);
    LFS(0, R(29) + 48);
    NV_R(30, 0x80B20000u);
    NV_R(31, 0x80B20000u);
    STFS(R(28) + 400, 0);
    R(3) = R(28) + 444;
    R(4) = R(30) + 5584;
    R(5) = R(31) - 13472;
    R(6) = 12;
    R(7) = 8;
    BL(0x80B72820u, __construct_array_802DC9A0);
    R(3) = R(28) + 540;
    R(4) = R(30) + 5584;
    R(5) = R(31) - 13472;
    R(6) = 12;
    R(7) = 8;
    BL(0x80B72838u, __construct_array_802DC9A0);
    LFS(1, R(29) + 52);
    R(3) = R(28) + 340;
    LFS(2, R(29) + 56);
    LFS(3, R(29) + 60);
    LFS(4, R(29) + 44);
    BL(0x80B72850u, hle_fn_4_50800);
    LFS(1, R(29) + 52);
    R(3) = R(28) + 208;
    LFS(2, R(29) + 64);
    LFS(3, R(29) + 60);
    LFS(4, R(29) + 44);
    BL(0x80B72868u, hle_fn_4_50800);
    NV_R(31, gm_u32(sp + 92));
    R(3) = R(28);
}

/* 0x80B72890: not read further (by use): calls __destroy_arr, __dl__FPv */
static void ebw_72890(GM_CTX) {
    I2_FN(0x80B72890u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80B20000u);
        R(5) = 12;
        R(4) = R(31) - 13472;
        R(6) = 8;
        R(3) = R(3) + 540;
        BL(0x80B728D0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 444;
        R(4) = R(31) - 13472;
        R(5) = 12;
        R(6) = 8;
        BL(0x80B728E4u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80B728F4u, __dl__FPv_802B9280);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B72920: not read further (by use): calls ebw_73760, ebw_72bd0; fields + 4, + 36, + 40, + 44 */
static void ebw_72920(GM_CTX) {
    I2_FN(0x80B72920u);
    NV_R(31, R(3));
    BL(0x80B72938u, hle_fn_4_56D10);
    R(3) = R(31);
    R(4) = 32;
    R(5) = 1;
    BL(0x80B72948u, hle_fn_4_56180);
    R(3) = R(31);
    R(4) = 16;
    R(5) = 1;
    BL(0x80B72958u, hle_fn_4_56180);
    R(3) = R(31);
    R(4) = 1;
    R(5) = 1;
    BL(0x80B72968u, hle_fn_4_56180);
    R(3) = R(31);
    R(4) = 2;
    R(5) = 1;
    BL(0x80B72978u, hle_fn_4_56180);
    R(3) = R(31);
    R(4) = 4;
    R(5) = 1;
    BL(0x80B72988u, hle_fn_4_56180);
    R(3) = R(31);
    R(4) = 8;
    R(5) = 0;
    BL(0x80B72998u, hle_fn_4_56180);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B729ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 36);
    R(3) = R(31);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 44);
    STFS(R(31) + 12, 2);
    STFS(R(31) + 16, 1);
    STFS(R(31) + 20, 0);
    STFS(R(31) + 48, 2);
    STFS(R(31) + 52, 1);
    STFS(R(31) + 56, 0);
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(12) = gm_u32(R(12) + 64);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B729E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B72A00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72a00(GM_CTX) {
    return;
}

/* 0x80B72A10: not read further (by use): no calls; fields + 4, + 112, + 120 */
static void ebw_72a10(GM_CTX) {
    I2_FN(0x80B72A10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 112);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(12) + 100);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B72A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_PARAM);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 68);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B72A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_PARAM);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B72A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B72A90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebw_noop_72a90(GM_CTX) {
    return;
}

/* 0x80B72AA0: not read further (by use): no calls; fields + 12, + 16, + 20 */
static void ebw_72aa0(GM_CTX) {
    LFS(2, R(3) + 12);
    LFS(1, R(3) + 16);
    LFS(0, R(3) + 20);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 1);
    STFS(R(3) + 32, 0);
}

/* 0x80B72AC0: not read further (by use): calls ebw_72c00, ebw_73080, ebw_73270, ebw_731d0, ebw_732b0; fields + 4, + 120 */
static void ebw_72ac0(GM_CTX) {
    I2_FN(0x80B72AC0u);
    NV_R(31, R(3));
    BL(0x80B72AD8u, hle_fn_4_561B0);
    R(0) = gm_u32(R(31) + 120);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80B72AECu, hle_fn_4_56630);
    }
    R(3) = R(31);
    BL(0x80B72AF4u, hle_fn_4_56820);
    R(0) = gm_u32(R(31) + 120);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80B72B08u, hle_fn_4_56780);
    }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B72B1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B72B24u, hle_fn_4_56860);
    R(0) = 0;
    gm_set_u8(R(31) + 108, (uint8_t)R(0));
}

/* 0x80B72B40: not read further (by use): no calls; fields + 112 */
static void ebw_72b40(GM_CTX) {
    if (CMPS(R(4), 1) == 0) {
        R(0) = gm_u32(R(3) + 112);
        R(6) = 0;
        gm_set_u32(R(3) + 336, R(6));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPU(R(5), 0x1u) == 0) {
                R(0) = 1;
                gm_set_u32(R(3) + 336, R(0));
            }
        }
    }
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(3) + 112);
        R(0) = R(0) | R(4);
        gm_set_u32(R(3) + 112, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 112);
    R(0) = R(0) & ~R(4);
    gm_set_u32(R(3) + 112, R(0));
}

/* 0x80B72BA0: not read further (by use): no calls; fields + 116 */
static void ebw_72ba0(GM_CTX) {
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(3) + 116);
        R(0) = R(0) | R(4);
        gm_set_u32(R(3) + 116, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 116);
    R(0) = R(0) & ~R(4);
    gm_set_u32(R(3) + 116, R(0));
}

/* 0x80B72BD0: not read further (by use): no calls; fields + 120 */
static void ebw_72bd0(GM_CTX) {
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(3) + 120);
        R(0) = R(0) | R(4);
        gm_set_u32(R(3) + 120, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & ~R(4);
    gm_set_u32(R(3) + 120, R(0));
}

/* 0x80B72C00: not read further (by use): no calls; fields + 4, + 112, + 336 */
static void ebw_72c00(GM_CTX) {
    I2_FN(0x80B72C00u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 112);
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    int skip_43 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(5) & 0x80u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_43 = 1;
        }
    }
    if (!skip_43) {
        R(4) = gm_u32(R(3) + 336);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 336, R(0));
            skip_43 = 1;
        }
        if (!skip_43) {
            R(12) = gm_u32(R(31) + FB_PARAM);
            R(0) = R(5) & 0x80u;
            R(0) = cntlzw(R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 72);
            R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B72C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u32(R(31) + 112);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_PARAM);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 76);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B72C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B72CA0: not read further (by use): calls ebw_72cf0; fields + 40 */
static void ebw_72ca0(GM_CTX) {
    I2_FN(0x80B72CA0u);
    NV_R(31, R(3));
    BL(0x80B72CB8u, hle_fn_4_562A0);
    LFS(0, R(31) + 40);
    R(3) = EBW_BSS_E340;
    FS(0, F(0) + F(1));
    STFS(R(31) + 40, 0);
    LFS(0, R(3) + 4);
    FS(0, F(0) + F(1));
    STFS(R(3) + 4, 0);
}

/* 0x80B72CF0: not read further (by use): calls FUN_80915600__11dCsSeqMng_cFv, GetCutName__11dCsSeqMng_cFv, fn_80100200, fn_801C1650, sqrt__Q23EGG7Math_f_Ff; fields + 400 */
static void ebw_72cf0(GM_CTX) {
    I2_FN(0x80B72CF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    NV_R(30, 0x80430000u);
    NV_R(28, R(3));
    NV_R(29, gm_u32(AWMPLAYER_P));
    R(3) = gm_u32(CSSEQMNG_P);
    BL(0x80B72D2Cu, hle_FUN_80915600__11dCsSeqMng_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_45 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) - 24148);
        BL(0x80B72D3Cu, hle_GetCutName__11dCsSeqMng_cFv);
        if (CMPS(R(3), 68) != 0) skip_45 = 1;
    }
    if (!skip_45) {
        R(0) = gm_u32(R(29) + 560);
        R(5) = gm_u32(R(29) + 556);
        if (CMPS(R(5), R(0)) == 0) {
            R(3) = 0x80B70000u;
            LFS(1, F_0_5C8C);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        int skip_44 = 0;
        if (!CR_BIT(ctx, 0)) {
            if (CMPS(R(0), 0) >= 0) skip_44 = 1;
        }
        if (!skip_44) {
            R(3) = 0x80B70000u;
            LFS(1, F_0_5C8C);
            return;
        }
        NV_R(31, 0x80430000u);
        R(3) = sp + 20;
        R(4) = gm_u32(AWMMAP_P);
        BL(0x80B72D8Cu, hle_fn_80100200);
        LFS(2, sp + 20);
        R(3) = sp + 8;
        LFS(1, sp + 24);
        LFS(0, sp + 28);
        STFS(sp + 92, 2);
        R(4) = gm_u32(R(31) - 24180);
        STFS(sp + 96, 1);
        R(5) = gm_u32(R(29) + 560);
        STFS(sp + 100, 0);
        BL(0x80B72DB4u, hle_fn_80100200);
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        LFS(0, sp + 16);
        STFS(sp + 80, 2);
        STFS(sp + 84, 1);
        STFS(sp + 88, 0);
    } else {
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(30) - 24160);
        LFS(1, F_9999);
        LFS(0, R(28) + 400);
        LFS(6, R(4) + 612);
        LFS(5, R(4) + 616);
        cr_fcmp(ctx, 0, F(1), F(0));
        LFS(4, R(4) + 620);
        LFS(3, R(4) + 508);
        LFS(2, R(4) + 512);
        LFS(1, R(4) + 516);
        STFS(sp + 92, 6);
        STFS(sp + 96, 5);
        STFS(sp + 100, 4);
        STFS(sp + 80, 3);
        STFS(sp + 84, 2);
        STFS(sp + 88, 1);
        if (!CR_BIT(ctx, 2)) {
            FS(0, F(5) + F(0));
            STFS(sp + 84, 0);
        }
    }
    NV_R(31, 0x80B70000u);
    LFS(1, sp + 100);
    LFS(0, F_0_5C8C);
    R(3) = sp + 68;
    LFS(2, sp + 92);
    R(4) = sp + 56;
    LFS(3, sp + 88);
    LFS(4, sp + 80);
    STFS(sp + 68, 2);
    STFS(sp + 76, 1);
    STFS(sp + 56, 4);
    STFS(sp + 64, 3);
    STFS(sp + 72, 0);
    STFS(sp + 60, 0);
    LFS(1, R(29) + 180);
    LFS(2, R(29) + 172);
    STFS(sp + 44, 2);
    STFS(sp + 52, 1);
    STFS(sp + 48, 0);
    LFS(1, R(29) + 192);
    LFS(2, R(29) + 184);
    STFS(sp + 32, 2);
    STFS(sp + 40, 1);
    STFS(sp + 36, 0);
    BL(0x80B72E84u, fn_801C1650);
    BL(0x80B72E88u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(31) = FU(1);
    R(3) = sp + 44;
    R(4) = sp + 32;
    BL(0x80B72E98u, fn_801C1650);
    BL(0x80B72E9Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, R(31) + 23692);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(29) + 176);
        LFS(0, R(29) + 188);
        FS(1, F(1) - F(0));
        return;
    }
    LFS(2, sp + 84);
    LFS(0, sp + 96);
    FS(0, F(2) - F(0));
    FS(0, F(1) * F(0));
    FS(1, F(0) / F(31));
}

/* 0x80B72F00: not read further (by use): no calls; fields + 36, + 40, + 44 */
static void ebw_72f00(GM_CTX) {
    R(6) = R(3) + R(4);
    R(0) = gm_u8(R(6) + 636);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = ((int32_t)R(4) * 12);
    LFS(2, R(5) + 0);
    LFS(1, R(5) + 4);
    R(0) = 1;
    LFS(0, R(5) + 8);
    R(4) = R(3) + R(4);
    STFS(R(4) + 444, 2);
    STFS(R(4) + 448, 1);
    STFS(R(4) + 452, 0);
    LFS(0, R(3) + 36);
    STFS(R(4) + 540, 0);
    LFS(0, R(3) + 40);
    STFS(R(4) + 544, 0);
    LFS(0, R(3) + 44);
    STFS(R(4) + 548, 0);
    gm_set_u8(R(6) + 636, (uint8_t)R(0));
}

/* 0x80B72F60: not read further (by use): calls ebw_73050; fields + 4 */
static void ebw_72f60(GM_CTX) {
    I2_FN(0x80B72F60u);
    gptr sp = gm_frame_sp;
    R(8) = R(5);
    NV_R(31, R(3) + R(4));
    NV_R(30, R(3));
    R(3) = R(4);
    R(0) = gm_u8(R(31) + 636);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    if (CMPS(R(4), 0) != 0) {
        if (CMPS(R(4), 7) != 0) {
            if (CMPS(R(4), 4) == 0) {
                R(0) = ((int32_t)R(4) * 12);
                R(4) = R(30);
                R(7) = R(8);
                R(3) = sp + 8;
                R(6) = R(30) + R(0);
                R(5) = R(6) + 540;
                R(6) = R(6) + 444;
                BL(0x80B73010u, hle_fn_4_56600);
                LFS(0, sp + 8);
                STFS(R(30) + 36, 0);
                LFS(0, sp + 12);
                STFS(R(30) + 40, 0);
                LFS(0, sp + 16);
                STFS(R(30) + 44, 0);
            }
            R(0) = 0;
            gm_set_u8(R(31) + 636, (uint8_t)R(0));
            return;
        }
    }
    R(0) = ((int32_t)R(4) * 12);
    R(12) = gm_u32(R(30) + FB_PARAM);
    R(5) = R(3);
    R(12) = gm_u32(R(12) + 80);
    R(4) = R(30);
    R(7) = R(30) + R(0);
    R(6) = R(7) + 540;
    R(3) = sp + 20;
    R(7) = R(7) + 444;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B72FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 20);
    STFS(R(30) + 36, 0);
    LFS(0, sp + 24);
    STFS(R(30) + 40, 0);
    LFS(0, sp + 28);
    STFS(R(30) + 44, 0);
    R(0) = 0;
    gm_set_u8(R(31) + 636, (uint8_t)R(0));
}

/* 0x80B73050: not read further (by use): no calls */
static void ebw_73050(GM_CTX) {
    LFS(1, R(7) + 4);
    LFS(0, R(6) + 4);
    LFS(2, R(5) + 4);
    FS(0, F(1) - F(0));
    LFS(1, R(4) + 44);
    LFS(3, R(4) + 36);
    STFS(R(3) + 0, 3);
    FS(0, F(2) + F(0));
    STFS(R(3) + FB_PROF_NAME, 1);
    STFS(R(3) + FB_PARAM, 0);
}

/* 0x80B73080: not read further (by use): calls PSVECMag, ebw_6d310, ebw_72ba0; fields + 12, + 16, + 20, + 112, + 352, + 356, + 360, + 380 */
static void ebw_73080(GM_CTX) {
    I2_FN(0x80B73080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 112);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80B70000u;
        R(4) = 0x80B70000u;
        LFS(3, F_0_5C8C);
        R(0) = 1;
        LFS(4, F_M300);
        LFS(2, R(3) + 360);
        LFS(1, R(3) + 356);
        LFS(0, R(3) + 352);
        FS(2, F(4) - F(2));
        STFS(R(3) + 340, 3);
        FS(1, F(3) - F(1));
        FS(0, F(3) - F(0));
        STFS(R(3) + 344, 3);
        STFS(R(3) + 348, 4);
        gm_set_u8(R(3) + 380, (uint8_t)R(0));
        R(3) = sp + 20;
        STFS(sp + 56, 3);
        STFS(sp + 60, 3);
        STFS(sp + 64, 4);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
        BL(0x80B730FCu, PSVECMag_801C14C0);
        STFS(R(31) + 376, 1);
    } else {
        R(4) = 0x80B70000u;
        R(0) = 1;
        LFS(3, F_0_5C8C);
        LFS(2, R(3) + 360);
        LFS(1, R(3) + 356);
        LFS(0, R(3) + 352);
        FS(2, F(3) - F(2));
        STFS(R(3) + 340, 3);
        FS(1, F(3) - F(1));
        FS(0, F(3) - F(0));
        STFS(R(3) + 344, 3);
        STFS(R(3) + 348, 3);
        gm_set_u8(R(3) + 380, (uint8_t)R(0));
        R(3) = sp + 8;
        STFS(sp + 44, 3);
        STFS(sp + 48, 3);
        STFS(sp + 52, 3);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x80B73158u, PSVECMag_801C14C0);
        STFS(R(31) + 376, 1);
    }
    R(3) = R(31) + 340;
    BL(0x80B73164u, hle_fn_4_508C0);
    R(5) = gm_u8(R(31) + 380);
    R(3) = R(31);
    R(4) = 2;
    BL(0x80B73174u, hle_fn_4_56150);
    LFS(5, R(31) + 360);
    LFS(4, R(31) + 356);
    LFS(3, R(31) + 352);
    LFS(2, R(31) + 12);
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 20);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(4));
    STFS(sp + 32, 3);
    FS(0, F(0) + F(5));
    STFS(R(31) + 12, 2);
    STFS(R(31) + 16, 1);
    STFS(R(31) + 20, 0);
    NV_R(31, gm_u32(sp + 76));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
}

/* 0x80B731D0: not read further (by use): calls ebw_72ba0, ebw_6d310; fields + 36, + 40, + 44, + 196, + 200, + 204, + 232, + 236 */
static void ebw_731d0(GM_CTX) {
    I2_FN(0x80B731D0u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + AC_SPEED_MAX_Y);
    BL(0x80B731F0u, hle_fn_4_56150);
    R(3) = R(31) + 208;
    BL(0x80B731F8u, hle_fn_4_508C0);
    LFS(5, R(31) + AC_SPEED_Z);
    LFS(4, R(31) + AC_SPEED_Y);
    LFS(3, R(31) + AC_SPEED_X);
    LFS(2, R(31) + 204);
    LFS(1, R(31) + 200);
    FS(6, F(5) + F(2));
    LFS(0, R(31) + 196);
    FS(7, F(4) + F(1));
    LFS(1, R(31) + 40);
    FS(8, F(3) + F(0));
    LFS(2, R(31) + 36);
    LFS(0, R(31) + 44);
    FS(1, F(1) + F(7));
    FS(2, F(2) + F(8));
    STFS(sp + 20, 3);
    FS(0, F(0) + F(6));
    STFS(R(31) + 36, 2);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 44, 0);
    NV_R(31, gm_u32(sp + 44));
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    STFS(sp + 8, 8);
    STFS(sp + 12, 7);
    STFS(sp + 16, 6);
}

/* 0x80B73270: not read further (by use): no calls; fields + 24, + 28, + 32, + 112 */
static void ebw_73270(GM_CTX) {
    R(0) = gm_u32(R(3) + 112);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 24);
        STFS(R(3) + 12, 0);
    }
    R(0) = gm_u32(R(3) + 112);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    LFS(1, R(3) + 32);
    LFS(0, R(3) + 28);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 16, 0);
}

/* 0x80B732B0: not read further (by use): no calls; fields + 12, + 16, + 20, + 48, + 52, + 56, + 120 */
static void ebw_732b0(GM_CTX) {
    GM_FN(0x80B732B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80B70000u;
        R(5) = EBW_RO_5CB0;
        LFS(1, F_1_5C9C);
        LFS(4, R(5) + 36);
        LFS(0, R(3) + 20);
        FS(5, F(1) - F(4));
        LFS(1, R(3) + 56);
        FS(7, F(0) * F(4));
        LFS(3, R(3) + 52);
        LFS(2, R(3) + 48);
        FS(6, F(1) * F(5));
        LFS(1, R(3) + 16);
        FS(3, F(3) * F(5));
        LFS(0, R(3) + 12);
        FS(2, F(2) * F(5));
        FS(1, F(1) * F(4));
        FS(0, F(0) * F(4));
        STFS(sp + 32, 2);
        FS(4, F(6) + F(7));
        FS(5, F(3) + F(1));
        STFS(sp + 36, 3);
        FS(2, F(2) + F(0));
        STFS(sp + 40, 6);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 7);
        STFS(sp + 8, 2);
        STFS(sp + 12, 5);
        STFS(sp + 16, 4);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 5);
        STFS(R(3) + 20, 4);
    }
    LFS(2, R(3) + 12);
    LFS(1, R(3) + 16);
    LFS(0, R(3) + 20);
    STFS(R(3) + 48, 2);
    STFS(R(3) + 52, 1);
    STFS(R(3) + 56, 0);
}

/* 0x80B73370: not read further (by use): calls ebw_73760, ebw_72a10; fields + 4 */
static void ebw_73370(GM_CTX) {
    I2_FN(0x80B73370u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80B73390u, hle_fn_4_56D10);
    R(12) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = sp + 8;
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B733ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x80B90000u;
    LFS(2, sp + 8);
    R(4) = R(5) - 7384;
    LFS(1, sp + 12);
    LFS(0, sp + 16);
    R(3) = R(30);
    STFS(EBW_BSS_E328, 2);
    STFS(R(4) + 4, 1);
    STFS(R(4) + 8, 0);
    BL(0x80B733D4u, hle_fn_4_55FC0);
}

/* 0x80B733F0: not read further (by use): no calls; fields + 4 */
static void ebw_733f0(GM_CTX) {
    I2_FN(0x80B733F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_PARAM);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B73414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 400, 1);
}

/* 0x80B73430: not read further (by use): no calls; fields + 4 */
static void ebw_73430(GM_CTX) {
    I2_FN(0x80B73430u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_PARAM);
    R(12) = gm_u32(R(12) + 132);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B73454u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_PARAM);
    R(4) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B7346Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B73480: not read further (by use): no calls */
static void ebw_73480(GM_CTX) {
    R(0) = R(4) + 0xE0000000u;
    if (CMPU(R(0), 0x0u) != 0) {
        R(0) = R(4) + 0xC0000000u;
        if (CMPU(R(0), 0x0u) == 0) {
            R(3) = 32;
            return;
        }
        if (CMPS(R(4), 128) == 0) {
            R(3) = 1;
            return;
        }
        R(0) = R(4) + 0xFFC00000u;
        if (CMPU(R(0), 0x0u) == 0) {
            R(3) = 16;
            return;
        }
        R(0) = R(4) + 0x80000000u;
        if (CMPU(R(0), 0x0u) == 0) {
            R(3) = 128;
            return;
        }
        R(3) = 256;
        return;
    }
    R(3) = 64;
}

/* 0x80B734F0: not read further (by use): calls ebw_73480 */
static void ebw_734f0(GM_CTX) {
    I2_FN(0x80B734F0u);
    BL(0x80B73500u, hle_fn_4_56A30);
    R(0) = 0;
    R(4) = 1;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = 1;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = 2;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 2;
        return;
    }
    R(0) = 3;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 3;
        return;
    }
    R(0) = 4;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 4;
        return;
    }
    R(0) = 5;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 5;
        return;
    }
    R(0) = 6;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 6;
        return;
    }
    R(0) = 7;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 7;
        return;
    }
    R(3) = 8;
}

/* 0x80B735E0: not read further (by use): no calls; fields + 4 */
static void ebw_735e0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_PARAM);
    R(12) = gm_u32(R(12) + 88);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B735F0: not read further (by use): calls ebw_73760, fn_801002C0, fn_80100200, ebw_73820; fields + 400 */
static void ebw_735f0(GM_CTX) {
    I2_FN(0x80B735F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(29, gm_u32(AWMMAP_P));
    NV_R(24, R(4));
    NV_R(25, R(5));
    BL(0x80B7361Cu, hle_fn_4_56D10);
    R(3) = 0x80B70000u;
    NV_R(28, 0);
    LFS(0, F_0_5C8C);
    NV_R(30, 0);
    STFS(R(31) + 400, 0);
    for (;;) {
        R(3) = gm_u32(R(24) + 16);
        R(0) = R(3) - 1;
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(24) + 12);
        R(3) = R(29);
        R(4) = R(0) + R(30);
        BL(0x80B73644u, hle_fn_801002C0);
        R(4) = R(28) + 1;
        NV_R(27, R(3));
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(24) + 12);
        R(0) = R(0) + R(4);
        R(3) = R(29);
        R(4) = R(5) + R(0);
        BL(0x80B73664u, hle_fn_801002C0);
        NV_R(26, R(3));
        R(4) = R(29);
        R(5) = R(27);
        R(3) = sp + 20;
        BL(0x80B73678u, hle_fn_80100200);
        LFS(0, sp + 28);
        R(4) = R(29);
        LFS(1, sp + 24);
        R(5) = R(26);
        LFS(2, sp + 20);
        R(3) = sp + 8;
        STFS(sp + 44, 2);
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
        BL(0x80B736A0u, hle_fn_80100200);
        LFS(0, sp + 16);
        R(3) = R(31);
        LFS(1, sp + 12);
        R(4) = R(24);
        LFS(2, sp + 8);
        R(5) = R(28);
        STFS(sp + 32, 2);
        R(6) = 0x400000u;
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x80B736CCu, hle_fn_4_56DD0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 36);
            LFS(1, sp + 48);
            LFS(0, R(31) + 400);
            FS(1, F(2) - F(1));
            FS(0, F(0) + F(1));
            STFS(R(31) + 400, 0);
        }
        NV_R(30, R(30) + 5);
        NV_R(28, R(28) + 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
    R(0) = 1;
    if (!CR_BIT(ctx, 2)) {
        R(0) = -1;
    }
    R(3) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x80B70000u;
    gm_set_u32(sp + 60, R(3));
    { uint32_t ea_ = (R(4) + 23720); FU(2) = ld64(base, ea_); }
    R(11) = sp + 96;
    gm_set_u32(sp + 56, R(0));
    LFS(0, R(31) + 400);
    { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}

/* 0x80B73760: not read further (by use): no calls */
static void ebw_73760(GM_CTX) {
    R(5) = 0x80370000u;
    R(0) = 4;
    R(11) = 0;
    R(8) = R(3);
    R(9) = R(3);
    R(4) = R(5) + 32200;
    R(7) = -1;
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(8) + 404, R(7));
        R(10) = R(3) + R(11);
        R(11) = R(11) + 1;
        gm_set_u8(R(10) + 436, (uint8_t)R(6));
        LFS(0, R(5) + 32200);
        STFS(R(9) + 444, 0);
        LFS(0, R(4) + 4);
        STFS(R(9) + 448, 0);
        LFS(0, R(4) + 8);
        STFS(R(9) + 452, 0);
        LFS(0, R(5) + 32200);
        STFS(R(9) + 540, 0);
        LFS(0, R(4) + 4);
        STFS(R(9) + 544, 0);
        LFS(0, R(4) + 8);
        STFS(R(9) + 548, 0);
        gm_set_u8(R(10) + 636, (uint8_t)R(6));
        R(10) = R(3) + R(11);
        R(11) = R(11) + 1;
        gm_set_u32(R(8) + 408, R(7));
        R(8) = R(8) + 8;
        gm_set_u8(R(10) + 436, (uint8_t)R(6));
        LFS(0, R(5) + 32200);
        STFS(R(9) + 456, 0);
        LFS(0, R(4) + 4);
        STFS(R(9) + 460, 0);
        LFS(0, R(4) + 8);
        STFS(R(9) + 464, 0);
        LFS(0, R(5) + 32200);
        STFS(R(9) + 552, 0);
        LFS(0, R(4) + 4);
        STFS(R(9) + 556, 0);
        LFS(0, R(4) + 8);
        STFS(R(9) + 560, 0);
        R(9) = R(9) + 24;
        gm_set_u8(R(10) + 636, (uint8_t)R(6));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80B73820: not read further (by use): calls ebw_73480, ebw_734f0, fn_801002C0, fn_800F57A0, fn_800F9970 */
static void ebw_73820(GM_CTX) {
    I2_FN(0x80B73820u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(7) = 0x80430000u;
    NV_R(27, R(6));
    NV_R(29, gm_u32(AWMMAP_P));
    NV_R(26, R(4));
    NV_R(25, R(3));
    NV_R(28, R(5));
    R(4) = R(27);
    BL(0x80B73854u, hle_fn_4_56A30);
    R(3) = R(25);
    R(4) = R(27);
    BL(0x80B73860u, hle_fn_4_56AA0);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(26) + 12);
    R(0) = R(0) + R(28);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(4) + R(0);
    BL(0x80B7387Cu, hle_fn_801002C0);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    NV_R(30, R(25) + R(0));
    R(0) = gm_u32(R(30) + 404);
    if (CMPS(R(28), R(0)) == 0) {
        R(4) = R(25) + R(31);
        R(0) = 0;
        gm_set_u8(R(4) + 436, (uint8_t)R(0));
    }
    NV_R(31, R(25) + R(31));
    R(0) = gm_u8(R(31) + 436);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x10000u;
        R(5) = gm_u32(R(29) + 13196);
        R(0) = R(4) + 25880;
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(4) = R(3);
        R(5) = R(27);
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80B738D0u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, R(28) + 1);
            R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
            NV_R(25, R(0) + R(28));
            for (;;) {
                R(0) = gm_u32(R(26) + 16);
                if (CMPS(R(28), R(0)) >= 0) break;
                GM_LOOP();
                R(0) = gm_u32(R(26) + 12);
                R(3) = R(0) + R(25);
                BL(0x80B738F4u, hle_fn_800F9970);
                if (CMPS(R(3), 1) != 0) {
                    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
                    R(4) = gm_u32(R(26) + 12);
                    R(0) = R(0) + R(28);
                    R(3) = R(29);
                    R(4) = R(4) + R(0);
                    BL(0x80B73914u, hle_fn_801002C0);
                    R(4) = 0x10000u;
                    R(5) = gm_u32(R(29) + 13196);
                    R(0) = R(4) + 25880;
                    R(0) = ((int32_t)R(5) * (int32_t)R(0));
                    R(4) = R(3);
                    R(5) = R(27);
                    R(3) = R(29) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80B73938u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) == 0) break;
                    R(0) = 1;
                    gm_set_u8(R(31) + 436, (uint8_t)R(0));
                    gm_set_u32(R(30) + 404, R(28));
                    break;
                }
                NV_R(25, R(25) + 5);
                NV_R(28, R(28) + 1);
            }
        }
    }
    R(11) = sp + 48;
    R(3) = gm_u8(R(31) + 436);
}

/* 0x80B73980: not read further (by use): no calls */
static void ebw_73980(GM_CTX) {
    R(3) = 6;
}

/* 0x80B73990: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebw_sinit(GM_CTX) {
    I2_FN(0x80B73990u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(0) = gm_u32(OBJ_INIT_12);
    R(6) = EBW_DATA_9158;
    NV_R(31, EBW_RO_5C60);
    R(4) = FN_EBW_73A60;
    LFS(2, R(31) + 124);
    NV_R(30, EBW_BSS_E318);
    LFS(1, R(31) + 128);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 132);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80B73A00u, __register_global_object_80B1CAC0);
    LFS(0, R(31) + 44);
    R(5) = R(30) + 16;
    R(4) = R(30) + 28;
    R(3) = R(30) + 40;
    R(6) = 0x80430000u;
    STFS(R(30) + 16, 0);
    R(0) = gm_u32(OBJ_INIT_G);
    STFS(R(5) + 4, 0);
    STFS(R(5) + 8, 0);
    STFS(R(30) + 28, 0);
    STFS(R(4) + 4, 0);
    STFS(R(4) + 8, 0);
    STFS(R(30) + 40, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    gm_set_u32(R(30) + 12, R(0));
}

/* 0x80B73A60: not read further (by use): calls __destroy_arr */
static void ebw_73a60(GM_CTX) {
    R(3) = EBW_DATA_9158;
    R(5) = 36;
    R(4) = FN_EBW_6D1C0;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void z5_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=boss05) */
GM_HLE_INT (fn_4_3D4B0, A(0), EBL_SIZE) { ebl_build(GM_PASS); }
GM_HLE_INT (fn_4_3D530, A(0), EBL_SIZE) { ebl_59f80(GM_PASS); }
GM_HLE_INT (fn_4_3D540, A(0), EBL_SIZE) { ebl_59f90(GM_PASS); }
GM_HLE_INT (fn_4_3D550, A(0), EBL_SIZE) { ebl_59fa0(GM_PASS); }
GM_HLE_INT (fn_4_3D560, A(0), EBL_SIZE) { ebl_59fb0(GM_PASS); }
GM_HLE_INT (fn_4_3D570, A(0), EBL_SIZE) { ebl_59fc0(GM_PASS); }
GM_HLE_INT (fn_4_3D580, A(0), EBL_SIZE) { ebl_59fd0(GM_PASS); }
GM_HLE_INT (fn_4_3D590, A(0), EBL_SIZE) { ebl_59fe0(GM_PASS); }
GM_HLE_INT (fn_4_3D5A0, A(0), EBL_SIZE) { ebl_59ff0(GM_PASS); }
GM_HLE_INT (fn_4_3D5B0, A(0), EBL_SIZE) { ebl_5a000(GM_PASS); }
GM_HLE_INT (fn_4_3D5C0, A(0), EBL_SIZE) { ebl_5a010(GM_PASS); }
GM_HLE_INT (fn_4_3D5D0, A(0), EBL_SIZE) { ebl_5a020(GM_PASS); }
GM_HLE_INT (fn_4_3D5E0, A(0), EBL_SIZE) { ebl_5a030(GM_PASS); }
GM_HLE_INT (fn_4_3D5F0, A(0), EBL_SIZE) { ebl_5a040(GM_PASS); }
GM_HLE_INT (fn_4_3D600, A(0), EBL_SIZE) { ebl_5a050(GM_PASS); }
GM_HLE_INT (fn_4_3D610, A(0), EBL_SIZE) { ebl_5a060(GM_PASS); }
GM_HLE_INT (fn_4_3D620, A(0), EBL_SIZE) { ebl_5a070(GM_PASS); }
GM_HLE_INT (fn_4_3D630, A(0), EBL_SIZE) { ebl_5a080(GM_PASS); }
GM_HLE_VOID(fn_4_3D640, A(0), EBL_SIZE) { ebl_5a090(GM_PASS); }
GM_HLE_VOID(fn_4_3D7F0, A(0), EBL_SIZE) { ebl_createModel_a240(GM_PASS); }
GM_HLE_INT (fn_4_3D9C0, A(0), EBL_SIZE) { ebl_execute(GM_PASS); }
GM_HLE_VOID(fn_4_3DA10, A(0), EBL_SIZE) { ebl_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_3DA20, A(0), EBL_SIZE) { ebl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_3DA30, A(0), EBL_SIZE) { ebl_calcModel_a480(GM_PASS); }
GM_HLE_VOID(fn_4_3DB70, A(0), EBL_SIZE) { ebl_calcModel_a5c0(GM_PASS); }
GM_HLE_VOID(fn_4_3DCB0, A(0), EBL_SIZE) { ebl_5a700(GM_PASS); }
GM_HLE_VOID(fn_4_3DCC0, A(0), EBL_SIZE) { ebl_5a710(GM_PASS); }
GM_HLE_VOID(fn_4_3DCD0, A(0), EBL_SIZE) { ebl_5a720(GM_PASS); }
GM_HLE_VOID(fn_4_3DD30, A(0), EBL_SIZE) { ebl_5a780(GM_PASS); }
GM_HLE_VOID(fn_4_3DDD0, A(0), EBL_SIZE) { ebl_noop_5a820(GM_PASS); }
GM_HLE_INT (fn_4_3DDE0, A(0), EBL_SIZE) { ebl_5a830(GM_PASS); }
GM_HLE_VOID(fn_4_3DE50, A(0), EBL_SIZE) { ebl_5a8a0(GM_PASS); }
GM_HLE_VOID(fn_4_3DEA0, A(0), EBL_SIZE) { ebl_5a8f0(GM_PASS); }
GM_HLE_VOID(fn_4_3DEB0, A(0), EBL_SIZE) { ebl_5a900(GM_PASS); }
GM_HLE_INT (fn_4_3DEC0, A(0), EBL_SIZE) { ebl_5a910(GM_PASS); }
GM_HLE_INT (fn_4_3DED0, A(0), EBL_SIZE) { ebl_5a920(GM_PASS); }
GM_HLE_INT (fn_4_3DEE0, A(0), EBL_SIZE) { ebl_5a930(GM_PASS); }
GM_HLE_VOID(fn_4_3DEF0, A(0), EBL_SIZE) { ebl_5a940(GM_PASS); }
GM_HLE_VOID(fn_4_3DF40, A(0), EBL_SIZE) { ebl_5a990(GM_PASS); }
GM_HLE_INT (fn_4_3DF90, A(0), EBL_SIZE) { ebl_5a9e0(GM_PASS); }
GM_HLE_VOID(fn_4_3E030, A(0), EBL_SIZE) { ebl_5aa80(GM_PASS); }
GM_HLE_VOID(fn_4_3E0B0, A(0), EBL_SIZE) { ebl_5ab00(GM_PASS); }
GM_HLE_INT (fn_4_3E140, A(0), EBL_SIZE) { ebl_5ab90(GM_PASS); }
GM_HLE_VOID(fn_4_3E150, A(0), EBL_SIZE) { ebl_5aba0(GM_PASS); }
GM_HLE_VOID(fn_4_3E160, A(0), EBL_SIZE) { ebl_5abb0(GM_PASS); }
GM_HLE_INT (fn_4_3E180, A(0), EBL_SIZE) { ebl_5abd0(GM_PASS); }
GM_HLE_INT (fn_4_3E270, A(0), EBL_SIZE) { ebl_5acc0(GM_PASS); }
GM_HLE_INT (fn_4_3E280, A(0), EBL_SIZE) { ebl_5acd0(GM_PASS); }
GM_HLE_VOID(fn_4_3E310, A(0), EBL_SIZE) { ebl_5ad60(GM_PASS); }
GM_HLE_VOID(fn_4_3E370, A(0), EBL_SIZE) { ebl_5adc0(GM_PASS); }
GM_HLE_VOID(fn_4_3E380, A(0), EBL_SIZE) { ebl_5add0(GM_PASS); }
GM_HLE_INT (fn_4_3E3B0, A(0), EBL_SIZE) { ebl_5ae00(GM_PASS); }
GM_HLE_INT (fn_4_3E3C0, A(0), EBL_SIZE) { ebl_5ae10(GM_PASS); }
GM_HLE_VOID(fn_4_3E3D0, A(0), EBL_SIZE) { ebl_5ae20(GM_PASS); }
GM_HLE_VOID(fn_4_3E470, A(0), EBL_SIZE) { ebl_setAnim_aec0(GM_PASS); }
GM_HLE_VOID(fn_4_3E4E0, A(0), EBL_SIZE) { ebl_5af30(GM_PASS); }
GM_HLE_VOID(fn_4_3E4F0, A(0), EBL_SIZE) { ebl_5af40(GM_PASS); }
GM_HLE_VOID(fn_4_3E500, A(0), EBL_SIZE) { ebl_setAnim_af50(GM_PASS); }
GM_HLE_VOID(fn_4_3E5A0, A(0), EBL_SIZE) { ebl_noop_5aff0(GM_PASS); }
GM_HLE_VOID(fn_4_3E5B0, A(0), EBL_SIZE) { ebl_5b000(GM_PASS); }
GM_HLE_VOID(fn_4_3E690, A(0), EBL_SIZE) { ebl_setAnim_b0e0(GM_PASS); }
GM_HLE_VOID(fn_4_3E790, A(0), EBL_SIZE) { ebl_noop_5b1e0(GM_PASS); }
GM_HLE_VOID(fn_4_3E7A0, A(0), EBL_SIZE) { ebl_5b1f0(GM_PASS); }
GM_HLE_VOID(fn_4_3E880, A(0), EBL_SIZE) { ebl_setAnim_b2d0(GM_PASS); }
GM_HLE_VOID(fn_4_3E990, A(0), EBL_SIZE) { ebl_noop_5b3e0(GM_PASS); }
GM_HLE_VOID(fn_4_3E9A0, A(0), EBL_SIZE) { ebl_5b3f0(GM_PASS); }
GM_HLE_VOID(fn_4_3EAA0, A(0), EBL_SIZE) { ebl_setAnim_b4f0(GM_PASS); }
GM_HLE_VOID(fn_4_3EBB0, A(0), EBL_SIZE) { ebl_noop_5b600(GM_PASS); }
GM_HLE_VOID(fn_4_3EBC0, A(0), EBL_SIZE) { ebl_5b610(GM_PASS); }
GM_HLE_VOID(fn_4_3ED70, A(0), EBL_SIZE) { ebl_setAnim_b7c0(GM_PASS); }
GM_HLE_VOID(fn_4_3EE10, A(0), EBL_SIZE) { ebl_noop_5b860(GM_PASS); }
GM_HLE_VOID(fn_4_3EE20, A(0), EBL_SIZE) { ebl_5b870(GM_PASS); }
GM_HLE_VOID(fn_4_3F040, A(0), EBL_SIZE) { ebl_setAnim_ba90(GM_PASS); }
GM_HLE_VOID(fn_4_3F150, A(0), EBL_SIZE) { ebl_noop_5bba0(GM_PASS); }
GM_HLE_VOID(fn_4_3F160, A(0), EBL_SIZE) { ebl_5bbb0(GM_PASS); }
GM_HLE_VOID(fn_4_3F310, A(0), EBL_SIZE) { ebl_setAnim_bd60(GM_PASS); }
GM_HLE_VOID(fn_4_3F440, A(0), EBL_SIZE) { ebl_noop_5be90(GM_PASS); }
GM_HLE_VOID(fn_4_3F450, A(0), EBL_SIZE) { ebl_5bea0(GM_PASS); }
GM_HLE_VOID(fn_4_3F570, A(0), EBL_SIZE) { ebl_setAnim_bfc0(GM_PASS); }
GM_HLE_VOID(fn_4_3F610, A(0), EBL_SIZE) { ebl_noop_5c060(GM_PASS); }
GM_HLE_VOID(fn_4_3F620, A(0), EBL_SIZE) { ebl_5c070(GM_PASS); }
GM_HLE_VOID(fn_4_3F750, A(0), EBL_SIZE) { ebl_setAnim_c1a0(GM_PASS); }
GM_HLE_VOID(fn_4_3F7E0, A(0), EBL_SIZE) { ebl_noop_5c230(GM_PASS); }
GM_HLE_VOID(fn_4_3F7F0, A(0), EBL_SIZE) { ebl_5c240(GM_PASS); }
GM_HLE_VOID(fn_4_3F8A0, A(0), EBL_SIZE) { ebl_setAnim_c2f0(GM_PASS); }
GM_HLE_VOID(fn_4_3F960, A(0), EBL_SIZE) { ebl_noop_5c3b0(GM_PASS); }
GM_HLE_VOID(fn_4_3F970, A(0), EBL_SIZE) { ebl_5c3c0(GM_PASS); }
GM_HLE_VOID(fn_4_3FA10, A(0), EBL_SIZE) { ebl_5c460(GM_PASS); }
GM_HLE_VOID(fn_4_3FA50, A(0), EBL_SIZE) { ebl_noop_5c4a0(GM_PASS); }
GM_HLE_VOID(fn_4_3FA60, A(0), EBL_SIZE) { ebl_5c4b0(GM_PASS); }
GM_HLE_INT (fn_4_3FC60, A(0), EBL_SIZE) { ebl_5c6b0(GM_PASS); }
GM_HLE_VOID(fn_4_3FCA0, A(0), EBL_SIZE) { ebl_5c6f0(GM_PASS); }
GM_HLE_VOID(fn_4_3FCE0, A(0), EBL_SIZE) { ebl_noop_5c730(GM_PASS); }
GM_HLE_VOID(fn_4_3FCF0, A(0), EBL_SIZE) { ebl_5c740(GM_PASS); }
GM_HLE_VOID(fn_4_3FE50, A(0), EBL_SIZE) { ebl_setAnim_c8a0(GM_PASS); }
GM_HLE_VOID(fn_4_3FED0, A(0), EBL_SIZE) { ebl_noop_5c920(GM_PASS); }
GM_HLE_VOID(fn_4_3FEE0, A(0), EBL_SIZE) { ebl_5c930(GM_PASS); }
GM_HLE_VOID(fn_4_3FF80, A(0), EBL_SIZE) { ebl_5c9d0(GM_PASS); }
GM_HLE_VOID(fn_4_3FFD0, A(0), EBL_SIZE) { ebl_noop_5ca20(GM_PASS); }
GM_HLE_VOID(fn_4_3FFE0, A(0), EBL_SIZE) { ebl_5ca30(GM_PASS); }
GM_HLE_VOID(fn_4_40130, A(0), EBL_SIZE) { ebl_setAnim_cb80(GM_PASS); }
GM_HLE_VOID(fn_4_40250, A(0), EBL_SIZE) { ebl_noop_5cca0(GM_PASS); }
GM_HLE_VOID(fn_4_40260, A(0), EBL_SIZE) { ebl_5ccb0(GM_PASS); }
GM_HLE_VOID(fn_4_402E0, A(0), EBL_SIZE) { ebl_setAnim_cd30(GM_PASS); }
GM_HLE_VOID(fn_4_403F0, A(0), EBL_SIZE) { ebl_noop_5ce40(GM_PASS); }
GM_HLE_VOID(fn_4_40400, A(0), EBL_SIZE) { ebl_5ce50(GM_PASS); }
GM_HLE_VOID(fn_4_404A0, A(0), EBL_SIZE) { ebl_setAnim_cef0(GM_PASS); }
GM_HLE_VOID(fn_4_405E0, A(0), EBL_SIZE) { ebl_noop_5d030(GM_PASS); }
GM_HLE_VOID(fn_4_405F0, A(0), EBL_SIZE) { ebl_5d040(GM_PASS); }
GM_HLE_VOID(fn_4_40790, A(0), EBL_SIZE) { ebl_setAnim_d1e0(GM_PASS); }
GM_HLE_VOID(fn_4_408A0, A(0), EBL_SIZE) { ebl_noop_5d2f0(GM_PASS); }
GM_HLE_VOID(fn_4_408B0, A(0), EBL_SIZE) { ebl_5d300(GM_PASS); }
GM_HLE_VOID(fn_4_409E0, A(0), EBL_SIZE) { ebl_setAnim_d430(GM_PASS); }
GM_HLE_VOID(fn_4_40A80, A(0), EBL_SIZE) { ebl_noop_5d4d0(GM_PASS); }
GM_HLE_VOID(fn_4_40A90, A(0), EBL_SIZE) { ebl_5d4e0(GM_PASS); }
GM_HLE_VOID(fn_4_40B60, A(0), EBL_SIZE) { ebl_setAnim_d5b0(GM_PASS); }
GM_HLE_VOID(fn_4_40D40, A(0), EBL_SIZE) { ebl_noop_5d790(GM_PASS); }
GM_HLE_VOID(fn_4_40D50, A(0), EBL_SIZE) { ebl_5d7a0(GM_PASS); }
GM_HLE_VOID(fn_4_40E10, A(0), EBL_SIZE) { ebl_5d860(GM_PASS); }
GM_HLE_VOID(fn_4_41040, A(0), EBL_SIZE) { ebl_thunk_5da90(GM_PASS); }
GM_HLE_VOID(fn_4_41050, A(0), EBL_SIZE) { ebl_5daa0(GM_PASS); }
GM_HLE_VOID(fn_4_41250, A(0), EBL_SIZE) { ebl_5dca0(GM_PASS); }
GM_HLE_VOID(fn_4_41270, A(0), EBL_SIZE) { ebl_noop_5dcc0(GM_PASS); }
GM_HLE_VOID(fn_4_41280, A(0), EBL_SIZE) { ebl_5dcd0(GM_PASS); }
GM_HLE_VOID(fn_4_413A0, A(0), EBL_SIZE) { ebl_5ddf0(GM_PASS); }
GM_HLE_VOID(fn_4_41470, A(0), EBL_SIZE) { ebl_5dec0(GM_PASS); }
GM_HLE_INT (fn_4_41480, A(0), EBL_SIZE) { ebl_5ded0(GM_PASS); }
GM_HLE_VOID(fn_4_41490, A(0), EBL_SIZE) { ebl_sinit(GM_PASS); }
GM_HLE_INT (fn_4_42860, A(0), EBL_SIZE) { ebl_5f2b0(GM_PASS); }
GM_HLE_INT (fn_4_42870, A(0), EBL_SIZE) { ebl_5f2c0(GM_PASS); }
GM_HLE_INT (fn_4_42880, A(0), EBL_SIZE) { ebl_5f2d0(GM_PASS); }
GM_HLE_INT (fn_4_42890, A(0), EBL_SIZE) { ebl_5f2e0(GM_PASS); }
GM_HLE_INT (fn_4_428A0, A(0), EBL_SIZE) { ebl_5f2f0(GM_PASS); }
GM_HLE_INT (fn_4_42B90, A(0), EBM_SIZE) { ebm_build(GM_PASS); }
GM_HLE_INT (fn_4_42BF0, A(0), EBM_SIZE) { ebm_5f640(GM_PASS); }
GM_HLE_INT (fn_4_42C00, A(0), EBM_SIZE) { ebm_5f650(GM_PASS); }
GM_HLE_INT (fn_4_42C10, A(0), EBM_SIZE) { ebm_5f660(GM_PASS); }
GM_HLE_INT (fn_4_42C20, A(0), EBM_SIZE) { ebm_5f670(GM_PASS); }
GM_HLE_INT (fn_4_42C30, A(0), EBM_SIZE) { ebm_5f680(GM_PASS); }
GM_HLE_INT (fn_4_42C40, A(0), EBM_SIZE) { ebm_5f690(GM_PASS); }
GM_HLE_INT (fn_4_42C50, A(0), EBM_SIZE) { ebm_5f6a0(GM_PASS); }
GM_HLE_INT (fn_4_42C60, A(0), EBM_SIZE) { ebm_5f6b0(GM_PASS); }
GM_HLE_INT (fn_4_42C70, A(0), EBM_SIZE) { ebm_5f6c0(GM_PASS); }
GM_HLE_VOID(fn_4_42C80, A(0), EBM_SIZE) { ebm_5f6d0(GM_PASS); }
GM_HLE_VOID(fn_4_42E10, A(0), EBM_SIZE) { ebm_createModel_f860(GM_PASS); }
GM_HLE_INT (fn_4_42FE0, A(0), EBM_SIZE) { ebm_execute(GM_PASS); }
GM_HLE_VOID(fn_4_43050, A(0), EBM_SIZE) { ebm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_43060, A(0), EBM_SIZE) { ebm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_43070, A(0), EBM_SIZE) { ebm_calcModel_fac0(GM_PASS); }
GM_HLE_VOID(fn_4_431B0, A(0), EBM_SIZE) { ebm_calcModel_fc00(GM_PASS); }
GM_HLE_VOID(fn_4_432F0, A(0), EBM_SIZE) { ebm_5fd40(GM_PASS); }
GM_HLE_VOID(fn_4_43300, A(0), EBM_SIZE) { ebm_5fd50(GM_PASS); }
GM_HLE_VOID(fn_4_43310, A(0), EBM_SIZE) { ebm_5fd60(GM_PASS); }
GM_HLE_VOID(fn_4_43370, A(0), EBM_SIZE) { ebm_5fdc0(GM_PASS); }
GM_HLE_VOID(fn_4_433A0, A(0), EBM_SIZE) { ebm_5fdf0(GM_PASS); }
GM_HLE_VOID(fn_4_43410, A(0), EBM_SIZE) { ebm_5fe60(GM_PASS); }
GM_HLE_VOID(fn_4_43490, A(0), EBM_SIZE) { ebm_5fee0(GM_PASS); }
GM_HLE_VOID(fn_4_434A4, A(0), EBM_SIZE) { ebm_noop_5fef4(GM_PASS); }
GM_HLE_INT (fn_4_434B0, A(0), EBM_SIZE) { ebm_5ff00(GM_PASS); }
GM_HLE_VOID(fn_4_43520, A(0), EBM_SIZE) { ebm_5ff70(GM_PASS); }
GM_HLE_VOID(fn_4_43570, A(0), EBM_SIZE) { ebm_5ffc0(GM_PASS); }
GM_HLE_VOID(fn_4_43580, A(0), EBM_SIZE) { ebm_5ffd0(GM_PASS); }
GM_HLE_VOID(fn_4_43610, A(0), EBM_SIZE) { ebm_60060(GM_PASS); }
GM_HLE_VOID(fn_4_436F0, A(0), EBM_SIZE) { ebm_60140(GM_PASS); }
GM_HLE_VOID(fn_4_43730, A(0), EBM_SIZE) { ebm_60180(GM_PASS); }
GM_HLE_VOID(fn_4_43770, A(0), EBM_SIZE) { ebm_601c0(GM_PASS); }
GM_HLE_VOID(fn_4_43810, A(0), EBM_SIZE) { ebm_60260(GM_PASS); }
GM_HLE_INT (fn_4_43880, A(0), EBM_SIZE) { ebm_602d0(GM_PASS); }
GM_HLE_INT (fn_4_43900, A(0), EBM_SIZE) { ebm_60350(GM_PASS); }
GM_HLE_VOID(fn_4_43910, A(0), EBM_SIZE) { ebm_60360(GM_PASS); }
GM_HLE_VOID(fn_4_43920, A(0), EBM_SIZE) { ebm_60370(GM_PASS); }
GM_HLE_VOID(fn_4_43940, A(0), EBM_SIZE) { ebm_60390(GM_PASS); }
GM_HLE_VOID(fn_4_439E0, A(0), EBM_SIZE) { ebm_60430(GM_PASS); }
GM_HLE_INT (fn_4_43A10, A(0), EBM_SIZE) { ebm_60460(GM_PASS); }
GM_HLE_INT (fn_4_43A20, A(0), EBM_SIZE) { ebm_60470(GM_PASS); }
GM_HLE_VOID(fn_4_43A30, A(0), EBM_SIZE) { ebm_60480(GM_PASS); }
GM_HLE_VOID(fn_4_43BB0, A(0), EBM_SIZE) { ebm_setAnim_600(GM_PASS); }
GM_HLE_VOID(fn_4_43C20, A(0), EBM_SIZE) { ebm_effect_670(GM_PASS); }
GM_HLE_VOID(fn_4_43DA0, A(0), EBM_SIZE) { ebm_607f0(GM_PASS); }
GM_HLE_VOID(fn_4_43E00, A(0), EBM_SIZE) { ebm_effect_850(GM_PASS); }
GM_HLE_VOID(fn_4_43E60, A(0), EBM_SIZE) { ebm_effect_8b0(GM_PASS); }
GM_HLE_VOID(fn_4_43EE0, A(0), EBM_SIZE) { ebm_60930(GM_PASS); }
GM_HLE_VOID(fn_4_43FA0, A(0), EBM_SIZE) { ebm_609f0(GM_PASS); }
GM_HLE_VOID(fn_4_44020, A(0), EBM_SIZE) { ebm_60a70(GM_PASS); }
GM_HLE_VOID(fn_4_440A0, A(0), EBM_SIZE) { ebm_thunk_60af0(GM_PASS); }
GM_HLE_VOID(fn_4_440B0, A(0), EBM_SIZE) { ebm_thunk_60b00(GM_PASS); }
GM_HLE_VOID(fn_4_440C0, A(0), EBM_SIZE) { ebm_60b10(GM_PASS); }
GM_HLE_VOID(fn_4_44140, A(0), EBM_SIZE) { ebm_thunk_60b90(GM_PASS); }
GM_HLE_VOID(fn_4_44150, A(0), EBM_SIZE) { ebm_60ba0(GM_PASS); }
GM_HLE_VOID(fn_4_44220, A(0), EBM_SIZE) { ebm_60c70(GM_PASS); }
GM_HLE_VOID(fn_4_44240, A(0), EBM_SIZE) { ebm_noop_60c90(GM_PASS); }
GM_HLE_VOID(fn_4_44250, A(0), EBM_SIZE) { ebm_60ca0(GM_PASS); }
GM_HLE_VOID(fn_4_44288, A(0), EBM_SIZE) { ebm_noop_60cd8(GM_PASS); }
GM_HLE_VOID(fn_4_44290, A(0), EBM_SIZE) { ebm_60ce0(GM_PASS); }
GM_HLE_VOID(fn_4_442A0, A(0), EBM_SIZE) { ebm_noop_60cf0(GM_PASS); }
GM_HLE_VOID(fn_4_442B0, A(0), EBM_SIZE) { ebm_60d00(GM_PASS); }
GM_HLE_VOID(fn_4_442D4, A(0), EBM_SIZE) { ebm_noop_60d24(GM_PASS); }
GM_HLE_VOID(fn_4_442E0, A(0), EBM_SIZE) { ebm_setAnim_d30(GM_PASS); }
GM_HLE_VOID(fn_4_44380, A(0), EBM_SIZE) { ebm_60dd0(GM_PASS); }
GM_HLE_VOID(fn_4_443D0, A(0), EBM_SIZE) { ebm_60e20(GM_PASS); }
GM_HLE_VOID(fn_4_44480, A(0), EBM_SIZE) { ebm_setAnim_ed0(GM_PASS); }
GM_HLE_VOID(fn_4_44560, A(0), EBM_SIZE) { ebm_noop_60fb0(GM_PASS); }
GM_HLE_VOID(fn_4_44570, A(0), EBM_SIZE) { ebm_60fc0(GM_PASS); }
GM_HLE_VOID(fn_4_44600, A(0), EBM_SIZE) { ebm_61050(GM_PASS); }
GM_HLE_VOID(fn_4_44670, A(0), EBM_SIZE) { ebm_610c0(GM_PASS); }
GM_HLE_VOID(fn_4_44680, A(0), EBM_SIZE) { ebm_610d0(GM_PASS); }
GM_HLE_VOID(fn_4_447E0, A(0), EBM_SIZE) { ebm_61230(GM_PASS); }
GM_HLE_VOID(fn_4_44840, A(0), EBM_SIZE) { ebm_noop_61290(GM_PASS); }
GM_HLE_VOID(fn_4_44850, A(0), EBM_SIZE) { ebm_612a0(GM_PASS); }
GM_HLE_VOID(fn_4_449A0, A(0), EBM_SIZE) { ebm_setAnim_13f0(GM_PASS); }
GM_HLE_VOID(fn_4_44AB0, A(0), EBM_SIZE) { ebm_noop_61500(GM_PASS); }
GM_HLE_VOID(fn_4_44AC0, A(0), EBM_SIZE) { ebm_61510(GM_PASS); }
GM_HLE_VOID(fn_4_44B40, A(0), EBM_SIZE) { ebm_setAnim_1590(GM_PASS); }
GM_HLE_VOID(fn_4_44C50, A(0), EBM_SIZE) { ebm_noop_616a0(GM_PASS); }
GM_HLE_VOID(fn_4_44C60, A(0), EBM_SIZE) { ebm_616b0(GM_PASS); }
GM_HLE_VOID(fn_4_44D00, A(0), EBM_SIZE) { ebm_setAnim_1750(GM_PASS); }
GM_HLE_VOID(fn_4_44E40, A(0), EBM_SIZE) { ebm_noop_61890(GM_PASS); }
GM_HLE_VOID(fn_4_44E50, A(0), EBM_SIZE) { ebm_618a0(GM_PASS); }
GM_HLE_VOID(fn_4_44FF0, A(0), EBM_SIZE) { ebm_setAnim_1a40(GM_PASS); }
GM_HLE_VOID(fn_4_45100, A(0), EBM_SIZE) { ebm_noop_61b50(GM_PASS); }
GM_HLE_VOID(fn_4_45110, A(0), EBM_SIZE) { ebm_61b60(GM_PASS); }
GM_HLE_VOID(fn_4_45210, A(0), EBM_SIZE) { ebm_setAnim_1c60(GM_PASS); }
GM_HLE_VOID(fn_4_452B0, A(0), EBM_SIZE) { ebm_noop_61d00(GM_PASS); }
GM_HLE_VOID(fn_4_452C0, A(0), EBM_SIZE) { ebm_61d10(GM_PASS); }
GM_HLE_VOID(fn_4_45390, A(0), EBM_SIZE) { ebm_setAnim_1de0(GM_PASS); }
GM_HLE_VOID(fn_4_45580, A(0), EBM_SIZE) { ebm_noop_61fd0(GM_PASS); }
GM_HLE_VOID(fn_4_45590, A(0), EBM_SIZE) { ebm_61fe0(GM_PASS); }
GM_HLE_VOID(fn_4_45650, A(0), EBM_SIZE) { ebm_620a0(GM_PASS); }
GM_HLE_VOID(fn_4_45720, A(0), EBM_SIZE) { ebm_sinit(GM_PASS); }
GM_HLE_INT (fn_4_46420, A(0), EBM_SIZE) { ebm_62e70(GM_PASS); }
GM_HLE_INT (fn_4_46430, A(0), EBM_SIZE) { ebm_62e80(GM_PASS); }
GM_HLE_INT (fn_4_46440, A(0), EBM_SIZE) { ebm_62e90(GM_PASS); }
GM_HLE_INT (fn_4_46450, A(0), EBM_SIZE) { ebm_62ea0(GM_PASS); }
GM_HLE_INT (fn_4_46460, A(0), EBM_SIZE) { ebm_62eb0(GM_PASS); }
GM_HLE_INT (fn_4_46750, A(0), EBR_SIZE) { ebr_build(GM_PASS); }
GM_HLE_INT (fn_4_467F0, A(0), EBR_SIZE) { ebr_63240(GM_PASS); }
GM_HLE_INT (fn_4_46800, A(0), EBR_SIZE) { ebr_63250(GM_PASS); }
GM_HLE_INT (fn_4_46810, A(0), EBR_SIZE) { ebr_63260(GM_PASS); }
GM_HLE_INT (fn_4_46820, A(0), EBR_SIZE) { ebr_63270(GM_PASS); }
GM_HLE_INT (fn_4_46830, A(0), EBR_SIZE) { ebr_63280(GM_PASS); }
GM_HLE_INT (fn_4_46840, A(0), EBR_SIZE) { ebr_63290(GM_PASS); }
GM_HLE_INT (fn_4_46850, A(0), EBR_SIZE) { ebr_632a0(GM_PASS); }
GM_HLE_INT (fn_4_46860, A(0), EBR_SIZE) { ebr_632b0(GM_PASS); }
GM_HLE_INT (fn_4_46870, A(0), EBR_SIZE) { ebr_632c0(GM_PASS); }
GM_HLE_VOID(fn_4_46880, A(0), EBR_SIZE) { ebr_632d0(GM_PASS); }
GM_HLE_VOID(fn_4_46A20, A(0), EBR_SIZE) { ebr_createModel_3470(GM_PASS); }
GM_HLE_INT (fn_4_46BA0, A(0), EBR_SIZE) { ebr_execute(GM_PASS); }
GM_HLE_VOID(fn_4_46C10, A(0), EBR_SIZE) { ebr_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_46C20, A(0), EBR_SIZE) { ebr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_46C30, A(0), EBR_SIZE) { ebr_calcModel_3680(GM_PASS); }
GM_HLE_VOID(fn_4_46D70, A(0), EBR_SIZE) { ebr_calcModel_37c0(GM_PASS); }
GM_HLE_VOID(fn_4_46EB0, A(0), EBR_SIZE) { ebr_63900(GM_PASS); }
GM_HLE_VOID(fn_4_46EC0, A(0), EBR_SIZE) { ebr_63910(GM_PASS); }
GM_HLE_VOID(fn_4_46ED0, A(0), EBR_SIZE) { ebr_63920(GM_PASS); }
GM_HLE_VOID(fn_4_46F30, A(0), EBR_SIZE) { ebr_63980(GM_PASS); }
GM_HLE_VOID(fn_4_46FD0, A(0), EBR_SIZE) { ebr_63a20(GM_PASS); }
GM_HLE_INT (fn_4_47050, A(0), EBR_SIZE) { ebr_63aa0(GM_PASS); }
GM_HLE_VOID(fn_4_470C0, A(0), EBR_SIZE) { ebr_63b10(GM_PASS); }
GM_HLE_VOID(fn_4_47110, A(0), EBR_SIZE) { ebr_63b60(GM_PASS); }
GM_HLE_VOID(fn_4_47120, A(0), EBR_SIZE) { ebr_63b70(GM_PASS); }
GM_HLE_VOID(fn_4_471B0, A(0), EBR_SIZE) { ebr_63c00(GM_PASS); }
GM_HLE_VOID(fn_4_47200, A(0), EBR_SIZE) { ebr_63c50(GM_PASS); }
GM_HLE_VOID(fn_4_47250, A(0), EBR_SIZE) { ebr_63ca0(GM_PASS); }
GM_HLE_VOID(fn_4_47300, A(0), EBR_SIZE) { ebr_63d50(GM_PASS); }
GM_HLE_INT (fn_4_47370, A(0), EBR_SIZE) { ebr_63dc0(GM_PASS); }
GM_HLE_INT (fn_4_473A0, A(0), EBR_SIZE) { ebr_63df0(GM_PASS); }
GM_HLE_VOID(fn_4_473B0, A(0), EBR_SIZE) { ebr_63e00(GM_PASS); }
GM_HLE_VOID(fn_4_473C0, A(0), EBR_SIZE) { ebr_63e10(GM_PASS); }
GM_HLE_VOID(fn_4_473E0, A(0), EBR_SIZE) { ebr_63e30(GM_PASS); }
GM_HLE_VOID(fn_4_47480, A(0), EBR_SIZE) { ebr_63ed0(GM_PASS); }
GM_HLE_INT (fn_4_474B0, A(0), EBR_SIZE) { ebr_63f00(GM_PASS); }
GM_HLE_INT (fn_4_474C0, A(0), EBR_SIZE) { ebr_63f10(GM_PASS); }
GM_HLE_VOID(fn_4_474D0, A(0), EBR_SIZE) { ebr_setAnim_3f20(GM_PASS); }
GM_HLE_VOID(fn_4_47540, A(0), EBR_SIZE) { ebr_63f90(GM_PASS); }
GM_HLE_VOID(fn_4_475E0, A(0), EBR_SIZE) { ebr_64030(GM_PASS); }
GM_HLE_VOID(fn_4_47660, A(0), EBR_SIZE) { ebr_640b0(GM_PASS); }
GM_HLE_VOID(fn_4_476C0, A(0), EBR_SIZE) { ebr_64110(GM_PASS); }
GM_HLE_VOID(fn_4_47770, A(0), EBR_SIZE) { ebr_641c0(GM_PASS); }
GM_HLE_VOID(fn_4_477B0, A(0), EBR_SIZE) { ebr_64200(GM_PASS); }
GM_HLE_VOID(fn_4_47800, A(0), EBR_SIZE) { ebr_thunk_64250(GM_PASS); }
GM_HLE_VOID(fn_4_47810, A(0), EBR_SIZE) { ebr_64260(GM_PASS); }
GM_HLE_VOID(fn_4_478E0, A(0), EBR_SIZE) { ebr_64330(GM_PASS); }
GM_HLE_VOID(fn_4_47900, A(0), EBR_SIZE) { ebr_noop_64350(GM_PASS); }
GM_HLE_VOID(fn_4_47910, A(0), EBR_SIZE) { ebr_64360(GM_PASS); }
GM_HLE_VOID(fn_4_47948, A(0), EBR_SIZE) { ebr_noop_64398(GM_PASS); }
GM_HLE_VOID(fn_4_47950, A(0), EBR_SIZE) { ebr_643a0(GM_PASS); }
GM_HLE_VOID(fn_4_47960, A(0), EBR_SIZE) { ebr_noop_643b0(GM_PASS); }
GM_HLE_VOID(fn_4_47970, A(0), EBR_SIZE) { ebr_643c0(GM_PASS); }
GM_HLE_VOID(fn_4_47994, A(0), EBR_SIZE) { ebr_noop_643e4(GM_PASS); }
GM_HLE_VOID(fn_4_479A0, A(0), EBR_SIZE) { ebr_setAnim_43f0(GM_PASS); }
GM_HLE_VOID(fn_4_47A40, A(0), EBR_SIZE) { ebr_64490(GM_PASS); }
GM_HLE_VOID(fn_4_47A90, A(0), EBR_SIZE) { ebr_644e0(GM_PASS); }
GM_HLE_VOID(fn_4_47B60, A(0), EBR_SIZE) { ebr_setAnim_45b0(GM_PASS); }
GM_HLE_VOID(fn_4_47C90, A(0), EBR_SIZE) { ebr_noop_646e0(GM_PASS); }
GM_HLE_VOID(fn_4_47CA0, A(0), EBR_SIZE) { ebr_646f0(GM_PASS); }
GM_HLE_VOID(fn_4_47D30, A(0), EBR_SIZE) { ebr_setAnim_4780(GM_PASS); }
GM_HLE_VOID(fn_4_47E40, A(0), EBR_SIZE) { ebr_noop_64890(GM_PASS); }
GM_HLE_VOID(fn_4_47E50, A(0), EBR_SIZE) { ebr_648a0(GM_PASS); }
GM_HLE_VOID(fn_4_47ED0, A(0), EBR_SIZE) { ebr_setAnim_4920(GM_PASS); }
GM_HLE_VOID(fn_4_47F60, A(0), EBR_SIZE) { ebr_noop_649b0(GM_PASS); }
GM_HLE_VOID(fn_4_47F70, A(0), EBR_SIZE) { ebr_649c0(GM_PASS); }
GM_HLE_VOID(fn_4_48030, A(0), EBR_SIZE) { ebr_setAnim_4a80(GM_PASS); }
GM_HLE_VOID(fn_4_480B0, A(0), EBR_SIZE) { ebr_noop_64b00(GM_PASS); }
GM_HLE_VOID(fn_4_480C0, A(0), EBR_SIZE) { ebr_64b10(GM_PASS); }
GM_HLE_VOID(fn_4_48130, A(0), EBR_SIZE) { ebr_setAnim_4b80(GM_PASS); }
GM_HLE_VOID(fn_4_481C0, A(0), EBR_SIZE) { ebr_noop_64c10(GM_PASS); }
GM_HLE_VOID(fn_4_481D0, A(0), EBR_SIZE) { ebr_64c20(GM_PASS); }
GM_HLE_VOID(fn_4_482A0, A(0), EBR_SIZE) { ebr_setAnim_4cf0(GM_PASS); }
GM_HLE_VOID(fn_4_48330, A(0), EBR_SIZE) { ebr_noop_64d80(GM_PASS); }
GM_HLE_VOID(fn_4_48340, A(0), EBR_SIZE) { ebr_64d90(GM_PASS); }
GM_HLE_VOID(fn_4_483B0, A(0), EBR_SIZE) { ebr_64e00(GM_PASS); }
GM_HLE_VOID(fn_4_483C0, A(0), EBR_SIZE) { ebr_64e10(GM_PASS); }
GM_HLE_VOID(fn_4_483D0, A(0), EBR_SIZE) { ebr_64e20(GM_PASS); }
GM_HLE_VOID(fn_4_48600, A(0), EBR_SIZE) { ebr_thunk_65050(GM_PASS); }
GM_HLE_VOID(fn_4_48610, A(0), EBR_SIZE) { ebr_65060(GM_PASS); }
GM_HLE_VOID(fn_4_48810, A(0), EBR_SIZE) { ebr_65260(GM_PASS); }
GM_HLE_VOID(fn_4_48830, A(0), EBR_SIZE) { ebr_noop_65280(GM_PASS); }
GM_HLE_VOID(fn_4_48840, A(0), EBR_SIZE) { ebr_65290(GM_PASS); }
GM_HLE_VOID(fn_4_48960, A(0), EBR_SIZE) { ebr_setAnim_53b0(GM_PASS); }
GM_HLE_VOID(fn_4_48A10, A(0), EBR_SIZE) { ebr_noop_65460(GM_PASS); }
GM_HLE_VOID(fn_4_48A20, A(0), EBR_SIZE) { ebr_65470(GM_PASS); }
GM_HLE_VOID(fn_4_48AB0, A(0), EBR_SIZE) { ebr_setAnim_5500(GM_PASS); }
GM_HLE_VOID(fn_4_48BB0, A(0), EBR_SIZE) { ebr_noop_65600(GM_PASS); }
GM_HLE_VOID(fn_4_48BC0, A(0), EBR_SIZE) { ebr_65610(GM_PASS); }
GM_HLE_VOID(fn_4_48D50, A(0), EBR_SIZE) { ebr_setAnim_57a0(GM_PASS); }
GM_HLE_VOID(fn_4_48E10, A(0), EBR_SIZE) { ebr_noop_65860(GM_PASS); }
GM_HLE_VOID(fn_4_48E20, A(0), EBR_SIZE) { ebr_65870(GM_PASS); }
GM_HLE_VOID(fn_4_48F40, A(0), EBR_SIZE) { ebr_setAnim_5990(GM_PASS); }
GM_HLE_VOID(fn_4_48FE0, A(0), EBR_SIZE) { ebr_noop_65a30(GM_PASS); }
GM_HLE_VOID(fn_4_48FF0, A(0), EBR_SIZE) { ebr_65a40(GM_PASS); }
GM_HLE_VOID(fn_4_490C0, A(0), EBR_SIZE) { ebr_setAnim_5b10(GM_PASS); }
GM_HLE_VOID(fn_4_492B0, A(0), EBR_SIZE) { ebr_noop_65d00(GM_PASS); }
GM_HLE_VOID(fn_4_492C0, A(0), EBR_SIZE) { ebr_65d10(GM_PASS); }
GM_HLE_VOID(fn_4_49380, A(0), EBR_SIZE) { ebr_65dd0(GM_PASS); }
GM_HLE_VOID(fn_4_49450, A(0), EBR_SIZE) { ebr_sinit(GM_PASS); }
GM_HLE_INT (fn_4_4A420, A(0), EBR_SIZE) { ebr_66e70(GM_PASS); }
GM_HLE_INT (fn_4_4A430, A(0), EBR_SIZE) { ebr_66e80(GM_PASS); }
GM_HLE_INT (fn_4_4A440, A(0), EBR_SIZE) { ebr_66e90(GM_PASS); }
GM_HLE_INT (fn_4_4A450, A(0), EBR_SIZE) { ebr_66ea0(GM_PASS); }
GM_HLE_INT (fn_4_4A460, A(0), EBR_SIZE) { ebr_66eb0(GM_PASS); }
GM_HLE_INT (fn_4_4A470, A(0), EBR_SIZE) { ebr_66ec0(GM_PASS); }
GM_HLE_INT (fn_4_4A480, A(0), EBR_SIZE) { ebr_66ed0(GM_PASS); }
GM_HLE_INT (fn_4_4A490, A(0), EBR_SIZE) { ebr_66ee0(GM_PASS); }
GM_HLE_INT (fn_4_4A780, A(0), EBW_SIZE) { ebw_build(GM_PASS); }
GM_HLE_INT (fn_4_4A800, A(0), EBW_SIZE) { ebw_67250(GM_PASS); }
GM_HLE_INT (fn_4_4A810, A(0), EBW_SIZE) { ebw_67260(GM_PASS); }
GM_HLE_INT (fn_4_4A820, A(0), EBW_SIZE) { ebw_67270(GM_PASS); }
GM_HLE_INT (fn_4_4A830, A(0), EBW_SIZE) { ebw_67280(GM_PASS); }
GM_HLE_INT (fn_4_4A840, A(0), EBW_SIZE) { ebw_67290(GM_PASS); }
GM_HLE_VOID(fn_4_4A850, A(0), EBW_SIZE) { ebw_672a0(GM_PASS); }
GM_HLE_VOID(fn_4_4A9E0, A(0), EBW_SIZE) { ebw_createModel_7430(GM_PASS); }
GM_HLE_INT (fn_4_4ABB0, A(0), EBW_SIZE) { z5_selftest(GM_PASS); ebw_execute(GM_PASS); }
GM_HLE_VOID(fn_4_4AC00, A(0), EBW_SIZE) { ebw_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_4AC10, A(0), EBW_SIZE) { ebw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_4AC20, A(0), EBW_SIZE) { ebw_calcModel_7670(GM_PASS); }
GM_HLE_VOID(fn_4_4AD60, A(0), EBW_SIZE) { ebw_calcModel_77b0(GM_PASS); }
GM_HLE_VOID(fn_4_4AEA0, A(0), EBW_SIZE) { ebw_678f0(GM_PASS); }
GM_HLE_VOID(fn_4_4AEB0, A(0), EBW_SIZE) { ebw_67900(GM_PASS); }
GM_HLE_VOID(fn_4_4AEC0, A(0), EBW_SIZE) { ebw_67910(GM_PASS); }
GM_HLE_VOID(fn_4_4AF20, A(0), EBW_SIZE) { ebw_67970(GM_PASS); }
GM_HLE_VOID(fn_4_4AF70, A(0), EBW_SIZE) { ebw_679c0(GM_PASS); }
GM_HLE_VOID(fn_4_4AFF0, A(0), EBW_SIZE) { ebw_67a40(GM_PASS); }
GM_HLE_INT (fn_4_4B090, A(0), EBW_SIZE) { ebw_67ae0(GM_PASS); }
GM_HLE_INT (fn_4_4B140, A(0), EBW_SIZE) { ebw_67b90(GM_PASS); }
GM_HLE_VOID(fn_4_4B1E0, A(0), EBW_SIZE) { ebw_67c30(GM_PASS); }
GM_HLE_VOID(fn_4_4B230, A(0), EBW_SIZE) { ebw_67c80(GM_PASS); }
GM_HLE_VOID(fn_4_4B240, A(0), EBW_SIZE) { ebw_noop_67c90(GM_PASS); }
GM_HLE_VOID(fn_4_4B250, A(0), EBW_SIZE) { ebw_67ca0(GM_PASS); }
GM_HLE_VOID(fn_4_4B2A0, A(0), EBW_SIZE) { ebw_67cf0(GM_PASS); }
GM_HLE_INT (fn_4_4B2F0, A(0), EBW_SIZE) { ebw_67d40(GM_PASS); }
GM_HLE_INT (fn_4_4B390, A(0), EBW_SIZE) { ebw_67de0(GM_PASS); }
GM_HLE_VOID(fn_4_4B3A0, A(0), EBW_SIZE) { ebw_67df0(GM_PASS); }
GM_HLE_VOID(fn_4_4B3B0, A(0), EBW_SIZE) { ebw_67e00(GM_PASS); }
GM_HLE_VOID(fn_4_4B3D0, A(0), EBW_SIZE) { ebw_67e20(GM_PASS); }
GM_HLE_VOID(fn_4_4B470, A(0), EBW_SIZE) { ebw_67ec0(GM_PASS); }
GM_HLE_INT (fn_4_4B4A0, A(0), EBW_SIZE) { ebw_67ef0(GM_PASS); }
GM_HLE_INT (fn_4_4B4B0, A(0), EBW_SIZE) { ebw_67f00(GM_PASS); }
GM_HLE_VOID(fn_4_4B4C0, A(0), EBW_SIZE) { ebw_effect_7f10(GM_PASS); }
GM_HLE_VOID(fn_4_4B560, A(0), EBW_SIZE) { ebw_effect_7fb0(GM_PASS); }
GM_HLE_VOID(fn_4_4B610, A(0), EBW_SIZE) { ebw_68060(GM_PASS); }
GM_HLE_VOID(fn_4_4B680, A(0), EBW_SIZE) { ebw_680d0(GM_PASS); }
GM_HLE_VOID(fn_4_4B700, A(0), EBW_SIZE) { ebw_68150(GM_PASS); }
GM_HLE_VOID(fn_4_4B780, A(0), EBW_SIZE) { ebw_681d0(GM_PASS); }
GM_HLE_VOID(fn_4_4B7F0, A(0), EBW_SIZE) { ebw_setAnim_8240(GM_PASS); }
GM_HLE_VOID(fn_4_4B860, A(0), EBW_SIZE) { ebw_thunk_682b0(GM_PASS); }
GM_HLE_VOID(fn_4_4B870, A(0), EBW_SIZE) { ebw_682c0(GM_PASS); }
GM_HLE_VOID(fn_4_4B900, A(0), EBW_SIZE) { ebw_setAnim_8350(GM_PASS); }
GM_HLE_VOID(fn_4_4BA60, A(0), EBW_SIZE) { ebw_thunk_684b0(GM_PASS); }
GM_HLE_VOID(fn_4_4BA70, A(0), EBW_SIZE) { ebw_684c0(GM_PASS); }
GM_HLE_VOID(fn_4_4BB00, A(0), EBW_SIZE) { ebw_setAnim_8550(GM_PASS); }
GM_HLE_VOID(fn_4_4BB90, A(0), EBW_SIZE) { ebw_thunk_685e0(GM_PASS); }
GM_HLE_VOID(fn_4_4BBA0, A(0), EBW_SIZE) { ebw_685f0(GM_PASS); }
GM_HLE_VOID(fn_4_4BC30, A(0), EBW_SIZE) { ebw_thunk_68680(GM_PASS); }
GM_HLE_VOID(fn_4_4BC40, A(0), EBW_SIZE) { ebw_setAnim_8690(GM_PASS); }
GM_HLE_VOID(fn_4_4BD00, A(0), EBW_SIZE) { ebw_68750(GM_PASS); }
GM_HLE_VOID(fn_4_4BD50, A(0), EBW_SIZE) { ebw_687a0(GM_PASS); }
GM_HLE_VOID(fn_4_4C070, A(0), EBW_SIZE) { ebw_thunk_68ac0(GM_PASS); }
GM_HLE_VOID(fn_4_4C080, A(0), EBW_SIZE) { ebw_68ad0(GM_PASS); }
GM_HLE_VOID(fn_4_4C300, A(0), EBW_SIZE) { ebw_thunk_68d50(GM_PASS); }
GM_HLE_VOID(fn_4_4C310, A(0), EBW_SIZE) { ebw_68d60(GM_PASS); }
GM_HLE_VOID(fn_4_4C3C0, A(0), EBW_SIZE) { ebw_68e10(GM_PASS); }
GM_HLE_VOID(fn_4_4C590, A(0), EBW_SIZE) { ebw_68fe0(GM_PASS); }
GM_HLE_VOID(fn_4_4C5A0, A(0), EBW_SIZE) { ebw_68ff0(GM_PASS); }
GM_HLE_VOID(fn_4_4C5C0, A(0), EBW_SIZE) { ebw_69010(GM_PASS); }
GM_HLE_VOID(fn_4_4C860, A(0), EBW_SIZE) { ebw_noop_692b0(GM_PASS); }
GM_HLE_VOID(fn_4_4C870, A(0), EBW_SIZE) { ebw_setAnim_92c0(GM_PASS); }
GM_HLE_VOID(fn_4_4C900, A(0), EBW_SIZE) { ebw_69350(GM_PASS); }
GM_HLE_VOID(fn_4_4C920, A(0), EBW_SIZE) { ebw_69370(GM_PASS); }
GM_HLE_VOID(fn_4_4C9F0, A(0), EBW_SIZE) { ebw_setAnim_9440(GM_PASS); }
GM_HLE_VOID(fn_4_4CA80, A(0), EBW_SIZE) { ebw_noop_694d0(GM_PASS); }
GM_HLE_VOID(fn_4_4CA90, A(0), EBW_SIZE) { ebw_694e0(GM_PASS); }
GM_HLE_VOID(fn_4_4CB50, A(0), EBW_SIZE) { ebw_setAnim_95a0(GM_PASS); }
GM_HLE_VOID(fn_4_4CBD0, A(0), EBW_SIZE) { ebw_noop_69620(GM_PASS); }
GM_HLE_VOID(fn_4_4CBE0, A(0), EBW_SIZE) { ebw_69630(GM_PASS); }
GM_HLE_VOID(fn_4_4CC50, A(0), EBW_SIZE) { ebw_setAnim_96a0(GM_PASS); }
GM_HLE_VOID(fn_4_4CDA0, A(0), EBW_SIZE) { ebw_noop_697f0(GM_PASS); }
GM_HLE_VOID(fn_4_4CDB0, A(0), EBW_SIZE) { ebw_69800(GM_PASS); }
GM_HLE_VOID(fn_4_4CFD0, A(0), EBW_SIZE) { ebw_setAnim_9a20(GM_PASS); }
GM_HLE_VOID(fn_4_4D050, A(0), EBW_SIZE) { ebw_noop_69aa0(GM_PASS); }
GM_HLE_VOID(fn_4_4D060, A(0), EBW_SIZE) { ebw_69ab0(GM_PASS); }
GM_HLE_VOID(fn_4_4D0D0, A(0), EBW_SIZE) { ebw_setAnim_9b20(GM_PASS); }
GM_HLE_VOID(fn_4_4D210, A(0), EBW_SIZE) { ebw_noop_69c60(GM_PASS); }
GM_HLE_VOID(fn_4_4D220, A(0), EBW_SIZE) { ebw_69c70(GM_PASS); }
GM_HLE_VOID(fn_4_4D2C0, A(0), EBW_SIZE) { ebw_setAnim_9d10(GM_PASS); }
GM_HLE_VOID(fn_4_4D3B0, A(0), EBW_SIZE) { ebw_noop_69e00(GM_PASS); }
GM_HLE_VOID(fn_4_4D3C0, A(0), EBW_SIZE) { ebw_69e10(GM_PASS); }
GM_HLE_VOID(fn_4_4D480, A(0), EBW_SIZE) { ebw_setAnim_9ed0(GM_PASS); }
GM_HLE_VOID(fn_4_4D5E0, A(0), EBW_SIZE) { ebw_noop_6a030(GM_PASS); }
GM_HLE_VOID(fn_4_4D5F0, A(0), EBW_SIZE) { ebw_6a040(GM_PASS); }
GM_HLE_VOID(fn_4_4D7A0, A(0), EBW_SIZE) { ebw_setAnim_a1f0(GM_PASS); }
GM_HLE_VOID(fn_4_4D8C0, A(0), EBW_SIZE) { ebw_noop_6a310(GM_PASS); }
GM_HLE_VOID(fn_4_4D8D0, A(0), EBW_SIZE) { ebw_6a320(GM_PASS); }
GM_HLE_VOID(fn_4_4DA10, A(0), EBW_SIZE) { ebw_setAnim_a460(GM_PASS); }
GM_HLE_VOID(fn_4_4DAB0, A(0), EBW_SIZE) { ebw_noop_6a500(GM_PASS); }
GM_HLE_VOID(fn_4_4DAC0, A(0), EBW_SIZE) { ebw_6a510(GM_PASS); }
GM_HLE_VOID(fn_4_4DB90, A(0), EBW_SIZE) { ebw_setAnim_a5e0(GM_PASS); }
GM_HLE_VOID(fn_4_4DD80, A(0), EBW_SIZE) { ebw_noop_6a7d0(GM_PASS); }
GM_HLE_VOID(fn_4_4DD90, A(0), EBW_SIZE) { ebw_6a7e0(GM_PASS); }
GM_HLE_VOID(fn_4_4DE50, A(0), EBW_SIZE) { ebw_6a8a0(GM_PASS); }
GM_HLE_VOID(fn_4_4DF20, A(0), EBW_SIZE) { ebw_6a970(GM_PASS); }
GM_HLE_INT (fn_4_4EF10, A(0), EBW_SIZE) { ebw_6b960(GM_PASS); }
GM_HLE_INT (fn_4_4EF20, A(0), EBW_SIZE) { ebw_6b970(GM_PASS); }
GM_HLE_INT (fn_4_4EF30, A(0), EBW_SIZE) { ebw_6b980(GM_PASS); }
GM_HLE_INT (fn_4_4EF40, A(0), EBW_SIZE) { ebw_6b990(GM_PASS); }
GM_HLE_INT (fn_4_4EF50, A(0), EBW_SIZE) { ebw_6b9a0(GM_PASS); }
GM_HLE_INT (fn_4_4EF60, A(0), EBW_SIZE) { ebw_6b9b0(GM_PASS); }
GM_HLE_INT (fn_4_4EF70, A(0), EBW_SIZE) { ebw_6b9c0(GM_PASS); }
GM_HLE_INT (fn_4_4EF80, A(0), EBW_SIZE) { ebw_6b9d0(GM_PASS); }
GM_HLE_INT (fn_4_4EF90, A(0), EBW_SIZE) { ebw_6b9e0(GM_PASS); }
GM_HLE_INT (fn_4_4EFA0, A(0), EBW_SIZE) { ebw_6b9f0(GM_PASS); }
GM_HLE_INT (fn_4_4EFB0, A(0), EBW_SIZE) { ebw_6ba00(GM_PASS); }
GM_HLE_INT (fn_4_4EFC0, A(0), EBW_SIZE) { ebw_6ba10(GM_PASS); }
GM_HLE_VOID(fn_4_4F2B0, A(0), EBW_SIZE) { ebw_6bd00(GM_PASS); }
GM_HLE_VOID(fn_4_4F3C0, A(0), EBW_SIZE) { ebw_6be10(GM_PASS); }
GM_HLE_VOID(fn_4_4F630, A(0), EBW_SIZE) { ebw_initLayout(GM_PASS); }
GM_HLE_VOID(fn_4_4FA80, A(0), EBW_SIZE) { ebw_6c4d0(GM_PASS); }
GM_HLE_VOID(fn_4_4FB50, A(0), EBW_SIZE) { ebw_6c5a0(GM_PASS); }
GM_HLE_VOID(fn_4_4FB6C, A(0), EBW_SIZE) { ebw_noop_6c5bc(GM_PASS); }
GM_HLE_VOID(fn_4_4FB70, A(0), EBW_SIZE) { ebw_thunk_6c5c0(GM_PASS); }
GM_HLE_INT (fn_4_4FB80, A(0), EBW_SIZE) { ebw_6c5d0(GM_PASS); }
GM_HLE_VOID(fn_4_4FCF0, A(0), EBW_SIZE) { ebw_6c740(GM_PASS); }
GM_HLE_VOID(fn_4_4FD00, A(0), EBW_SIZE) { ebw_6c750(GM_PASS); }
GM_HLE_VOID(fn_4_4FE20, A(0), EBW_SIZE) { ebw_6c870(GM_PASS); }
GM_HLE_VOID(fn_4_50330, A(0), EBW_SIZE) { ebw_6cd80(GM_PASS); }
GM_HLE_VOID(fn_4_50370, A(0), EBW_SIZE) { ebw_6cdc0(GM_PASS); }
GM_HLE_VOID(fn_4_503F0, A(0), EBW_SIZE) { ebw_6ce40(GM_PASS); }
GM_HLE_VOID(fn_4_50580, A(0), EBW_SIZE) { ebw_6cfd0(GM_PASS); }
GM_HLE_VOID(fn_4_50610, A(0), EBW_SIZE) { ebw_6d060(GM_PASS); }
GM_HLE_VOID(fn_4_50660, A(0), EBW_SIZE) { ebw_6d0b0(GM_PASS); }
GM_HLE_VOID(fn_4_506B0, A(0), EBW_SIZE) { ebw_noop_6d100(GM_PASS); }
GM_HLE_VOID(fn_4_506C0, A(0), EBW_SIZE) { ebw_6d110(GM_PASS); }
GM_HLE_VOID(fn_4_50750, A(0), EBW_SIZE) { ebw_6d1a0(GM_PASS); }
GM_HLE_INT (fn_4_50770, A(0), EBW_SIZE) { ebw_6d1c0(GM_PASS); }
GM_HLE_VOID(fn_4_507B0, A(0), EBW_SIZE) { ebw_6d200(GM_PASS); }
GM_HLE_VOID(fn_4_50800, A(0), EBW_SIZE) { ebw_6d250(GM_PASS); }
GM_HLE_VOID(fn_4_50870, A(0), EBW_SIZE) { ebw_6d2c0(GM_PASS); }
GM_HLE_VOID(fn_4_508C0, A(0), EBW_SIZE) { ebw_6d310(GM_PASS); }
GM_HLE_INT (fn_4_509B0, A(0), EBW_SIZE) { ebw_6d400(GM_PASS); }
GM_HLE_INT (fn_4_50A20, A(0), EBW_SIZE) { ebw_6d470(GM_PASS); }
GM_HLE_VOID(fn_4_50AF0, A(0), EBW_SIZE) { ebw_6d540(GM_PASS); }
GM_HLE_INT (fn_4_50B40, A(0), EBW_SIZE) { ebw_6d590(GM_PASS); }
GM_HLE_VOID(fn_4_51050, A(0), EBW_SIZE) { ebw_6daa0(GM_PASS); }
GM_HLE_VOID(fn_4_510D0, A(0), EBW_SIZE) { ebw_6db20(GM_PASS); }
GM_HLE_VOID(fn_4_510E0, A(0), EBW_SIZE) { ebw_noop_6db30(GM_PASS); }
GM_HLE_INT (fn_4_510F0, A(0), EBW_SIZE) { ebw_6db40(GM_PASS); }
GM_HLE_VOID(fn_4_511A0, A(0), EBW_SIZE) { ebw_noop_6dbf0(GM_PASS); }
GM_HLE_INT (fn_4_511B0, A(0), EBW_SIZE) { ebw_6dc00(GM_PASS); }
GM_HLE_VOID(fn_4_51200, A(0), EBW_SIZE) { ebw_6dc50(GM_PASS); }
GM_HLE_INT (fn_4_51220, A(0), EBW_SIZE) { ebw_6dc70(GM_PASS); }
GM_HLE_VOID(fn_4_51340, A(0), EBW_SIZE) { ebw_6dd90(GM_PASS); }
GM_HLE_VOID(fn_4_51360, A(0), EBW_SIZE) { ebw_thunk_6ddb0(GM_PASS); }
GM_HLE_VOID(fn_4_51370, A(0), EBW_SIZE) { ebw_6ddc0(GM_PASS); }
GM_HLE_VOID(fn_4_51430, A(0), EBW_SIZE) { ebw_6de80(GM_PASS); }
GM_HLE_VOID(fn_4_515F0, A(0), EBW_SIZE) { ebw_6e040(GM_PASS); }
GM_HLE_INT (fn_4_516C0, A(0), EBW_SIZE) { ebw_6e110(GM_PASS); }
GM_HLE_VOID(fn_4_51700, A(0), EBW_SIZE) { ebw_6e150(GM_PASS); }
GM_HLE_VOID(fn_4_51750, A(0), EBW_SIZE) { ebw_6e1a0(GM_PASS); }
GM_HLE_VOID(fn_4_51BD0, A(0), EBW_SIZE) { ebw_6e620(GM_PASS); }
GM_HLE_VOID(fn_4_51BF0, A(0), EBW_SIZE) { ebw_6e640(GM_PASS); }
GM_HLE_INT (fn_4_51C30, A(0), EBW_SIZE) { ebw_6e680(GM_PASS); }
GM_HLE_VOID(fn_4_51C90, A(0), EBW_SIZE) { ebw_6e6e0(GM_PASS); }
GM_HLE_VOID(fn_4_51D30, A(0), EBW_SIZE) { ebw_noop_6e780(GM_PASS); }
GM_HLE_VOID(fn_4_51D40, A(0), EBW_SIZE) { ebw_6e790(GM_PASS); }
GM_HLE_INT (fn_4_51D70, A(0), EBW_SIZE) { ebw_6e7c0(GM_PASS); }
GM_HLE_VOID(fn_4_51D80, A(0), EBW_SIZE) { ebw_noop_6e7d0(GM_PASS); }
GM_HLE_VOID(fn_4_51D90, A(0), EBW_SIZE) { ebw_6e7e0(GM_PASS); }
GM_HLE_INT (fn_4_51DD0, A(0), EBW_SIZE) { ebw_6e820(GM_PASS); }
GM_HLE_VOID(fn_4_51E30, A(0), EBW_SIZE) { ebw_6e880(GM_PASS); }
GM_HLE_VOID(fn_4_52220, A(0), EBW_SIZE) { ebw_6ec70(GM_PASS); }
GM_HLE_VOID(fn_4_523C0, A(0), EBW_SIZE) { ebw_6ee10(GM_PASS); }
GM_HLE_VOID(fn_4_52470, A(0), EBW_SIZE) { ebw_6eec0(GM_PASS); }
GM_HLE_INT (fn_4_524B0, A(0), EBW_SIZE) { ebw_6ef00(GM_PASS); }
GM_HLE_INT (fn_4_52530, A(0), EBW_SIZE) { ebw_6ef80(GM_PASS); }
GM_HLE_VOID(fn_4_52580, A(0), EBW_SIZE) { ebw_6efd0(GM_PASS); }
GM_HLE_VOID(fn_4_52640, A(0), EBW_SIZE) { ebw_6f090(GM_PASS); }
GM_HLE_VOID(fn_4_528C0, A(0), EBW_SIZE) { ebw_6f310(GM_PASS); }
GM_HLE_VOID(fn_4_529B0, A(0), EBW_SIZE) { ebw_6f400(GM_PASS); }
GM_HLE_VOID(fn_4_52C30, A(0), EBW_SIZE) { ebw_6f680(GM_PASS); }
GM_HLE_INT (fn_4_52D30, A(0), EBW_SIZE) { ebw_6f780(GM_PASS); }
GM_HLE_VOID(fn_4_52E10, A(0), EBW_SIZE) { ebw_6f860(GM_PASS); }
GM_HLE_VOID(fn_4_52EB0, A(0), EBW_SIZE) { ebw_6f900(GM_PASS); }
GM_HLE_VOID(fn_4_52F00, A(0), EBW_SIZE) { ebw_6f950(GM_PASS); }
GM_HLE_VOID(fn_4_52F50, A(0), EBW_SIZE) { ebw_6f9a0(GM_PASS); }
GM_HLE_VOID(fn_4_52FD0, A(0), EBW_SIZE) { ebw_6fa20(GM_PASS); }
GM_HLE_VOID(fn_4_53270, A(0), EBW_SIZE) { ebw_6fcc0(GM_PASS); }
GM_HLE_INT (fn_4_53570, A(0), EBW_SIZE) { ebw_6ffc0(GM_PASS); }
GM_HLE_VOID(fn_4_53600, A(0), EBW_SIZE) { ebw_70050(GM_PASS); }
GM_HLE_VOID(fn_4_536C0, A(0), EBW_SIZE) { ebw_noop_70110(GM_PASS); }
GM_HLE_VOID(fn_4_536D0, A(0), EBW_SIZE) { ebw_70120(GM_PASS); }
GM_HLE_INT (fn_4_53710, A(0), EBW_SIZE) { ebw_70160(GM_PASS); }
GM_HLE_VOID(fn_4_53770, A(0), EBW_SIZE) { ebw_701c0(GM_PASS); }
GM_HLE_VOID(fn_4_53B70, A(0), EBW_SIZE) { ebw_705c0(GM_PASS); }
GM_HLE_VOID(fn_4_53CE0, A(0), EBW_SIZE) { ebw_70730(GM_PASS); }
GM_HLE_VOID(fn_4_53D90, A(0), EBW_SIZE) { ebw_707e0(GM_PASS); }
GM_HLE_INT (fn_4_53DD0, A(0), EBW_SIZE) { ebw_70820(GM_PASS); }
GM_HLE_INT (fn_4_53E50, A(0), EBW_SIZE) { ebw_708a0(GM_PASS); }
GM_HLE_VOID(fn_4_53EA0, A(0), EBW_SIZE) { ebw_708f0(GM_PASS); }
GM_HLE_VOID(fn_4_53F60, A(0), EBW_SIZE) { ebw_709b0(GM_PASS); }
GM_HLE_VOID(fn_4_542C0, A(0), EBW_SIZE) { ebw_70d10(GM_PASS); }
GM_HLE_VOID(fn_4_543C0, A(0), EBW_SIZE) { ebw_70e10(GM_PASS); }
GM_HLE_VOID(fn_4_546D0, A(0), EBW_SIZE) { ebw_71120(GM_PASS); }
GM_HLE_VOID(fn_4_547D0, A(0), EBW_SIZE) { ebw_71220(GM_PASS); }
GM_HLE_VOID(fn_4_54890, A(0), EBW_SIZE) { ebw_712e0(GM_PASS); }
GM_HLE_INT (fn_4_548E0, A(0), EBW_SIZE) { ebw_71330(GM_PASS); }
GM_HLE_VOID(fn_4_549C0, A(0), EBW_SIZE) { ebw_71410(GM_PASS); }
GM_HLE_VOID(fn_4_54A50, A(0), EBW_SIZE) { ebw_714a0(GM_PASS); }
GM_HLE_VOID(fn_4_54AD0, A(0), EBW_SIZE) { ebw_71520(GM_PASS); }
GM_HLE_VOID(fn_4_54D70, A(0), EBW_SIZE) { ebw_717c0(GM_PASS); }
GM_HLE_INT (fn_4_55090, A(0), EBW_SIZE) { ebw_71ae0(GM_PASS); }
GM_HLE_VOID(fn_4_55130, A(0), EBW_SIZE) { ebw_71b80(GM_PASS); }
GM_HLE_VOID(fn_4_551F0, A(0), EBW_SIZE) { ebw_noop_71c40(GM_PASS); }
GM_HLE_VOID(fn_4_55200, A(0), EBW_SIZE) { ebw_71c50(GM_PASS); }
GM_HLE_INT (fn_4_55240, A(0), EBW_SIZE) { ebw_71c90(GM_PASS); }
GM_HLE_VOID(fn_4_552A0, A(0), EBW_SIZE) { ebw_71cf0(GM_PASS); }
GM_HLE_VOID(fn_4_55300, A(0), EBW_SIZE) { ebw_71d50(GM_PASS); }
GM_HLE_INT (fn_4_55320, A(0), EBW_SIZE) { ebw_71d70(GM_PASS); }
GM_HLE_VOID(fn_4_55330, A(0), EBW_SIZE) { ebw_71d80(GM_PASS); }
GM_HLE_INT (fn_4_55370, A(0), EBW_SIZE) { ebw_71dc0(GM_PASS); }
GM_HLE_VOID(fn_4_55380, A(0), EBW_SIZE) { ebw_71dd0(GM_PASS); }
GM_HLE_VOID(fn_4_553A0, A(0), EBW_SIZE) { ebw_71df0(GM_PASS); }
GM_HLE_INT (fn_4_553E0, A(0), EBW_SIZE) { ebw_71e30(GM_PASS); }
GM_HLE_VOID(fn_4_55440, A(0), EBW_SIZE) { ebw_71e90(GM_PASS); }
GM_HLE_VOID(fn_4_55470, A(0), EBW_SIZE) { ebw_71ec0(GM_PASS); }
GM_HLE_VOID(fn_4_554A0, A(0), EBW_SIZE) { ebw_noop_71ef0(GM_PASS); }
GM_HLE_INT (fn_4_554B0, A(0), EBW_SIZE) { ebw_71f00(GM_PASS); }
GM_HLE_VOID(fn_4_554C0, A(0), EBW_SIZE) { ebw_noop_71f10(GM_PASS); }
GM_HLE_VOID(fn_4_554D0, A(0), EBW_SIZE) { ebw_71f20(GM_PASS); }
GM_HLE_INT (fn_4_55520, A(0), EBW_SIZE) { ebw_71f70(GM_PASS); }
GM_HLE_VOID(fn_4_55580, A(0), EBW_SIZE) { ebw_71fd0(GM_PASS); }
GM_HLE_VOID(fn_4_557A0, A(0), EBW_SIZE) { ebw_721f0(GM_PASS); }
GM_HLE_VOID(fn_4_557F0, A(0), EBW_SIZE) { ebw_72240(GM_PASS); }
GM_HLE_VOID(fn_4_55890, A(0), EBW_SIZE) { ebw_722e0(GM_PASS); }
GM_HLE_VOID(fn_4_55910, A(0), EBW_SIZE) { ebw_72360(GM_PASS); }
GM_HLE_VOID(fn_4_559A0, A(0), EBW_SIZE) { ebw_723f0(GM_PASS); }
GM_HLE_VOID(fn_4_55A10, A(0), EBW_SIZE) { ebw_72460(GM_PASS); }
GM_HLE_VOID(fn_4_55A40, A(0), EBW_SIZE) { ebw_72490(GM_PASS); }
GM_HLE_VOID(fn_4_55A60, A(0), EBW_SIZE) { ebw_724b0(GM_PASS); }
GM_HLE_VOID(fn_4_55A80, A(0), EBW_SIZE) { ebw_724d0(GM_PASS); }
GM_HLE_VOID(fn_4_55AA0, A(0), EBW_SIZE) { ebw_724f0(GM_PASS); }
GM_HLE_VOID(fn_4_55AB0, A(0), EBW_SIZE) { ebw_noop_72500(GM_PASS); }
GM_HLE_INT (fn_4_55AC0, A(0), EBW_SIZE) { ebw_72510(GM_PASS); }
GM_HLE_VOID(fn_4_55AD0, A(0), EBW_SIZE) { ebw_72520(GM_PASS); }
GM_HLE_VOID(fn_4_55B00, A(0), EBW_SIZE) { ebw_72550(GM_PASS); }
GM_HLE_VOID(fn_4_55B20, A(0), EBW_SIZE) { ebw_noop_72570(GM_PASS); }
GM_HLE_INT (fn_4_55B30, A(0), EBW_SIZE) { ebw_72580(GM_PASS); }
GM_HLE_VOID(fn_4_55B40, A(0), EBW_SIZE) { ebw_noop_72590(GM_PASS); }
GM_HLE_VOID(fn_4_55B50, A(0), EBW_SIZE) { ebw_725a0(GM_PASS); }
GM_HLE_VOID(fn_4_55B70, A(0), EBW_SIZE) { ebw_noop_725c0(GM_PASS); }
GM_HLE_VOID(fn_4_55B80, A(0), EBW_SIZE) { ebw_noop_725d0(GM_PASS); }
GM_HLE_VOID(fn_4_55B90, A(0), EBW_SIZE) { ebw_noop_725e0(GM_PASS); }
GM_HLE_INT (fn_4_55BA0, A(0), EBW_SIZE) { ebw_725f0(GM_PASS); }
GM_HLE_VOID(fn_4_55BB0, A(0), EBW_SIZE) { ebw_noop_72600(GM_PASS); }
GM_HLE_VOID(fn_4_55BC0, A(0), EBW_SIZE) { ebw_noop_72610(GM_PASS); }
GM_HLE_VOID(fn_4_55BD0, A(0), EBW_SIZE) { ebw_noop_72620(GM_PASS); }
GM_HLE_VOID(fn_4_55BE0, A(0), EBW_SIZE) { ebw_noop_72630(GM_PASS); }
GM_HLE_VOID(fn_4_55BF0, A(0), EBW_SIZE) { ebw_noop_72640(GM_PASS); }
GM_HLE_VOID(fn_4_55C00, A(0), EBW_SIZE) { ebw_noop_72650(GM_PASS); }
GM_HLE_VOID(fn_4_55C10, A(0), EBW_SIZE) { ebw_72660(GM_PASS); }
GM_HLE_VOID(fn_4_55CA0, A(0), EBW_SIZE) { ebw_726f0(GM_PASS); }
GM_HLE_INT (fn_4_55CC0, A(0), EBW_SIZE) { ebw_72710(GM_PASS); }
GM_HLE_INT (fn_4_55E40, A(0), EBW_SIZE) { ebw_72890(GM_PASS); }
GM_HLE_VOID(fn_4_55ED0, A(0), EBW_SIZE) { ebw_72920(GM_PASS); }
GM_HLE_VOID(fn_4_55FB0, A(0), EBW_SIZE) { ebw_noop_72a00(GM_PASS); }
GM_HLE_VOID(fn_4_55FC0, A(0), EBW_SIZE) { ebw_72a10(GM_PASS); }
GM_HLE_VOID(fn_4_56040, A(0), EBW_SIZE) { ebw_noop_72a90(GM_PASS); }
GM_HLE_VOID(fn_4_56050, A(0), EBW_SIZE) { ebw_72aa0(GM_PASS); }
GM_HLE_VOID(fn_4_56070, A(0), EBW_SIZE) { ebw_72ac0(GM_PASS); }
GM_HLE_VOID(fn_4_560F0, A(0), EBW_SIZE) { ebw_72b40(GM_PASS); }
GM_HLE_VOID(fn_4_56150, A(0), EBW_SIZE) { ebw_72ba0(GM_PASS); }
GM_HLE_VOID(fn_4_56180, A(0), EBW_SIZE) { ebw_72bd0(GM_PASS); }
GM_HLE_VOID(fn_4_561B0, A(0), EBW_SIZE) { ebw_72c00(GM_PASS); }
GM_HLE_VOID(fn_4_56250, A(0), EBW_SIZE) { ebw_72ca0(GM_PASS); }
GM_HLE_VOID(fn_4_562A0, A(0), EBW_SIZE) { ebw_72cf0(GM_PASS); }
GM_HLE_VOID(fn_4_564B0, A(0), EBW_SIZE) { ebw_72f00(GM_PASS); }
GM_HLE_VOID(fn_4_56510, A(0), EBW_SIZE) { ebw_72f60(GM_PASS); }
GM_HLE_VOID(fn_4_56600, A(0), EBW_SIZE) { ebw_73050(GM_PASS); }
GM_HLE_VOID(fn_4_56630, A(0), EBW_SIZE) { ebw_73080(GM_PASS); }
GM_HLE_VOID(fn_4_56780, A(0), EBW_SIZE) { ebw_731d0(GM_PASS); }
GM_HLE_VOID(fn_4_56820, A(0), EBW_SIZE) { ebw_73270(GM_PASS); }
GM_HLE_VOID(fn_4_56860, A(0), EBW_SIZE) { ebw_732b0(GM_PASS); }
GM_HLE_VOID(fn_4_56920, A(0), EBW_SIZE) { ebw_73370(GM_PASS); }
GM_HLE_VOID(fn_4_569A0, A(0), EBW_SIZE) { ebw_733f0(GM_PASS); }
GM_HLE_VOID(fn_4_569E0, A(0), EBW_SIZE) { ebw_73430(GM_PASS); }
GM_HLE_INT (fn_4_56A30, A(0), EBW_SIZE) { ebw_73480(GM_PASS); }
GM_HLE_INT (fn_4_56AA0, A(0), EBW_SIZE) { ebw_734f0(GM_PASS); }
GM_HLE_VOID(fn_4_56B90, A(0), EBW_SIZE) { ebw_735e0(GM_PASS); }
GM_HLE_VOID(fn_4_56BA0, A(0), EBW_SIZE) { ebw_735f0(GM_PASS); }
GM_HLE_VOID(fn_4_56D10, A(0), EBW_SIZE) { ebw_73760(GM_PASS); }
GM_HLE_INT (fn_4_56DD0, A(0), EBW_SIZE) { ebw_73820(GM_PASS); }
GM_HLE_INT (fn_4_56F30, A(0), EBW_SIZE) { ebw_73980(GM_PASS); }
GM_HLE_VOID(fn_4_56F40, A(0), EBW_SIZE) { ebw_sinit(GM_PASS); }
GM_HLE_VOID(fn_4_57010, A(0), EBW_SIZE) { ebw_73a60(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=boss05)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_boss-05.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define Z5_SCRATCH          0x80380000u
#define Z5_SCRATCH_LEN      0x2000
#define Z5_S_PTR            (Z5_SCRATCH + 0x1FF0)
#define Z5_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define Z5_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define Z5_LOWMEM_LEN       0x20000
static const gm_test_t z5_tests[] = {
    GM_TEST(fn_4_3D530, 0, ""), GM_TEST(fn_4_3D540, 0, ""), GM_TEST(fn_4_3D550, 0, ""), GM_TEST(fn_4_3D560, 0, ""),
    GM_TEST(fn_4_3D570, 0, ""), GM_TEST(fn_4_3D580, 0, ""), GM_TEST(fn_4_3D590, 0, ""), GM_TEST(fn_4_3D5A0, 0, ""),
    GM_TEST(fn_4_3D5B0, 0, ""), GM_TEST(fn_4_3D5C0, 0, ""), GM_TEST(fn_4_3D5D0, 0, ""), GM_TEST(fn_4_3D5E0, 0, ""),
    GM_TEST(fn_4_3D5F0, 0, ""), GM_TEST(fn_4_3D600, 0, ""), GM_TEST(fn_4_3D610, 0, ""), GM_TEST(fn_4_3D620, 0, ""),
    GM_TEST(fn_4_3D630, 0, ""), GM_TEST(fn_4_3DA10, 0, ""), GM_TEST(fn_4_3DA20, 0, ""), GM_TEST(fn_4_3DDD0, 0, ""),
    GM_TEST(fn_4_3DEA0, 0, ""), GM_TEST(fn_4_3DEB0, 0, ""), GM_TEST(fn_4_3DEC0, 0, ""), GM_TEST(fn_4_3DED0, 0, ""),
    GM_TEST(fn_4_3DEE0, 0, ""), GM_TEST(fn_4_3E140, 0, ""), GM_TEST(fn_4_3E150, 0, ""), GM_TEST(fn_4_3E160, 0, "P"),
    GM_TEST(fn_4_3E270, 0, ""), GM_TEST(fn_4_3E310, 0, "iP"), GM_TEST(fn_4_3E370, 0, ""), GM_TEST(fn_4_3E380, 0, "P"),
    GM_TEST(fn_4_3E3B0, 0, ""), GM_TEST(fn_4_3E3C0, 0, ""), GM_TEST(fn_4_3E4E0, 0, ""), GM_TEST(fn_4_3E4F0, 0, ""),
    GM_TEST(fn_4_3E5A0, 0, ""), GM_TEST(fn_4_3E790, 0, ""), GM_TEST(fn_4_3E990, 0, ""), GM_TEST(fn_4_3EBB0, 0, ""),
    GM_TEST(fn_4_3EE10, 0, ""), GM_TEST(fn_4_3F150, 0, ""), GM_TEST(fn_4_3F440, 0, ""), GM_TEST(fn_4_3F610, 0, ""),
    GM_TEST(fn_4_3F7E0, 0, ""), GM_TEST(fn_4_3F960, 0, ""), GM_TEST(fn_4_3FA50, 0, ""), GM_TEST(fn_4_3FCE0, 0, ""),
    GM_TEST(fn_4_3FED0, 0, ""), GM_TEST(fn_4_3FFD0, 0, ""), GM_TEST(fn_4_40250, 0, ""), GM_TEST(fn_4_403F0, 0, ""),
    GM_TEST(fn_4_405E0, 0, ""), GM_TEST(fn_4_408A0, 0, ""), GM_TEST(fn_4_40A80, 0, ""), GM_TEST(fn_4_40D40, 0, ""),
    GM_TEST(fn_4_41250, 0, "P"), GM_TEST(fn_4_41270, 0, ""), GM_TEST(fn_4_41470, 0, ""), GM_TEST(fn_4_41480, 0, ""),
    GM_TEST(fn_4_42860, 0, ""), GM_TEST(fn_4_42870, 0, ""), GM_TEST(fn_4_42880, 0, ""), GM_TEST(fn_4_42890, 0, ""),
    GM_TEST(fn_4_428A0, 0, ""), GM_TEST(fn_4_42BF0, 0, ""), GM_TEST(fn_4_42C00, 0, ""), GM_TEST(fn_4_42C10, 0, ""),
    GM_TEST(fn_4_42C20, 0, ""), GM_TEST(fn_4_42C30, 0, ""), GM_TEST(fn_4_42C40, 0, ""), GM_TEST(fn_4_42C50, 0, ""),
    GM_TEST(fn_4_42C60, 0, ""), GM_TEST(fn_4_42C70, 0, ""), GM_TEST(fn_4_43060, 0, ""), GM_TEST(fn_4_43410, 0, "iP"),
    GM_TEST(fn_4_434A4, 0, ""), GM_TEST(fn_4_43570, 0, ""), GM_TEST(fn_4_43900, 0, ""), GM_TEST(fn_4_43910, 0, ""),
    GM_TEST(fn_4_43920, 0, "P"), GM_TEST(fn_4_439E0, 0, "P"), GM_TEST(fn_4_43A10, 0, ""), GM_TEST(fn_4_43A20, 0, ""),
    GM_TEST(fn_4_44240, 0, ""), GM_TEST(fn_4_44288, 0, ""), GM_TEST(fn_4_442A0, 0, ""), GM_TEST(fn_4_442D4, 0, ""),
    GM_TEST(fn_4_44560, 0, ""), GM_TEST(fn_4_44670, 0, ""), GM_TEST(fn_4_44840, 0, ""), GM_TEST(fn_4_44AB0, 0, ""),
    GM_TEST(fn_4_44C50, 0, ""), GM_TEST(fn_4_44E40, 0, ""), GM_TEST(fn_4_45100, 0, ""), GM_TEST(fn_4_452B0, 0, ""),
    GM_TEST(fn_4_45580, 0, ""), GM_TEST(fn_4_46420, 0, ""), GM_TEST(fn_4_46430, 0, ""), GM_TEST(fn_4_46440, 0, ""),
    GM_TEST(fn_4_46450, 0, ""), GM_TEST(fn_4_46460, 0, ""), GM_TEST(fn_4_467F0, 0, ""), GM_TEST(fn_4_46800, 0, ""),
    GM_TEST(fn_4_46810, 0, ""), GM_TEST(fn_4_46820, 0, ""), GM_TEST(fn_4_46830, 0, ""), GM_TEST(fn_4_46840, 0, ""),
    GM_TEST(fn_4_46850, 0, ""), GM_TEST(fn_4_46860, 0, ""), GM_TEST(fn_4_46870, 0, ""), GM_TEST(fn_4_46C20, 0, ""),
    GM_TEST(fn_4_46FD0, 0, "iP"), GM_TEST(fn_4_47110, 0, ""), GM_TEST(fn_4_47370, 0, ""), GM_TEST(fn_4_473A0, 0, ""),
    GM_TEST(fn_4_473B0, 0, ""), GM_TEST(fn_4_473C0, 0, "P"), GM_TEST(fn_4_47480, 0, "P"), GM_TEST(fn_4_474B0, 0, ""),
    GM_TEST(fn_4_474C0, 0, ""), GM_TEST(fn_4_47770, 0, "iP"), GM_TEST(fn_4_47900, 0, ""), GM_TEST(fn_4_47948, 0, ""),
    GM_TEST(fn_4_47960, 0, ""), GM_TEST(fn_4_47994, 0, ""), GM_TEST(fn_4_47C90, 0, ""), GM_TEST(fn_4_47E40, 0, ""),
    GM_TEST(fn_4_47F60, 0, ""), GM_TEST(fn_4_480B0, 0, ""), GM_TEST(fn_4_481C0, 0, ""), GM_TEST(fn_4_48330, 0, ""),
    GM_TEST(fn_4_483B0, 0, ""), GM_TEST(fn_4_483C0, 0, ""), GM_TEST(fn_4_48810, 0, "P"), GM_TEST(fn_4_48830, 0, ""),
    GM_TEST(fn_4_48A10, 0, ""), GM_TEST(fn_4_48BB0, 0, ""), GM_TEST(fn_4_48E10, 0, ""), GM_TEST(fn_4_48FE0, 0, ""),
    GM_TEST(fn_4_492B0, 0, ""), GM_TEST(fn_4_4A420, 0, ""), GM_TEST(fn_4_4A430, 0, ""), GM_TEST(fn_4_4A440, 0, ""),
    GM_TEST(fn_4_4A450, 0, ""), GM_TEST(fn_4_4A460, 0, ""), GM_TEST(fn_4_4A470, 0, ""), GM_TEST(fn_4_4A480, 0, ""),
    GM_TEST(fn_4_4A490, 0, ""), GM_TEST(fn_4_4A800, 0, ""), GM_TEST(fn_4_4A810, 0, ""), GM_TEST(fn_4_4A820, 0, ""),
    GM_TEST(fn_4_4A830, 0, ""), GM_TEST(fn_4_4A840, 0, ""), GM_TEST(fn_4_4AC00, 0, ""), GM_TEST(fn_4_4AC10, 0, ""),
    GM_TEST(fn_4_4AF70, 0, "iP"), GM_TEST(fn_4_4B230, 0, ""), GM_TEST(fn_4_4B240, 0, ""), GM_TEST(fn_4_4B390, 0, ""),
    GM_TEST(fn_4_4B3A0, 0, ""), GM_TEST(fn_4_4B3B0, 0, "P"), GM_TEST(fn_4_4B470, 0, "P"), GM_TEST(fn_4_4B4A0, 0, ""),
    GM_TEST(fn_4_4B4B0, 0, ""), GM_TEST(fn_4_4C590, 0, ""), GM_TEST(fn_4_4C860, 0, ""), GM_TEST(fn_4_4CA80, 0, ""),
    GM_TEST(fn_4_4CBD0, 0, ""), GM_TEST(fn_4_4CDA0, 0, ""), GM_TEST(fn_4_4D050, 0, ""), GM_TEST(fn_4_4D210, 0, ""),
    GM_TEST(fn_4_4D3B0, 0, ""), GM_TEST(fn_4_4D5E0, 0, ""), GM_TEST(fn_4_4D8C0, 0, ""), GM_TEST(fn_4_4DAB0, 0, ""),
    GM_TEST(fn_4_4DD80, 0, ""), GM_TEST(fn_4_4EF10, 0, ""), GM_TEST(fn_4_4EF20, 0, ""), GM_TEST(fn_4_4EF30, 0, ""),
    GM_TEST(fn_4_4EF40, 0, ""), GM_TEST(fn_4_4EF50, 0, ""), GM_TEST(fn_4_4EF60, 0, ""), GM_TEST(fn_4_4EF70, 0, ""),
    GM_TEST(fn_4_4EF80, 0, ""), GM_TEST(fn_4_4EF90, 0, ""), GM_TEST(fn_4_4EFA0, 0, ""), GM_TEST(fn_4_4EFB0, 0, ""),
    GM_TEST(fn_4_4EFC0, 0, ""), GM_TEST(fn_4_4FB6C, 0, ""), GM_TEST(fn_4_506B0, 0, ""), GM_TEST(fn_4_510E0, 0, ""),
    GM_TEST(fn_4_511A0, 0, ""), GM_TEST(fn_4_51D30, 0, ""), GM_TEST(fn_4_51D40, 0, "P"), GM_TEST(fn_4_51D70, 0, ""),
    GM_TEST(fn_4_51D80, 0, ""), GM_TEST(fn_4_52470, 0, "PP"), GM_TEST(fn_4_52530, 0, "PP"), GM_TEST(fn_4_52E10, 0, "PP"),
    GM_TEST(fn_4_52EB0, 0, "PP"), GM_TEST(fn_4_52F50, 0, "PP"), GM_TEST(fn_4_53570, 0, "ii"), GM_TEST(fn_4_536C0, 0, ""),
    GM_TEST(fn_4_53D90, 0, "PP"), GM_TEST(fn_4_53E50, 0, "PP"), GM_TEST(fn_4_547D0, 0, "PP"), GM_TEST(fn_4_54890, 0, "PP"),
    GM_TEST(fn_4_54A50, 0, "PP"), GM_TEST(fn_4_55090, 0, "ii"), GM_TEST(fn_4_551F0, 0, ""), GM_TEST(fn_4_55300, 0, ""),
    GM_TEST(fn_4_55320, 0, ""), GM_TEST(fn_4_55330, 0, "ii"), GM_TEST(fn_4_55370, 0, ""), GM_TEST(fn_4_55440, 0, "P"),
    GM_TEST(fn_4_55470, 0, "P"), GM_TEST(fn_4_554A0, 0, ""), GM_TEST(fn_4_554B0, 0, ""), GM_TEST(fn_4_554C0, 0, ""),
    GM_TEST(fn_4_55A10, 0, "Pi"), GM_TEST(fn_4_55A40, 0, "iP"), GM_TEST(fn_4_55A60, 0, "P"), GM_TEST(fn_4_55A80, 0, "P"),
    GM_TEST(fn_4_55AB0, 0, ""), GM_TEST(fn_4_55AC0, 0, ""), GM_TEST(fn_4_55AD0, 0, "Pi"), GM_TEST(fn_4_55B00, 0, "iP"),
    GM_TEST(fn_4_55B20, 0, ""), GM_TEST(fn_4_55B30, 0, ""), GM_TEST(fn_4_55B40, 0, ""), GM_TEST(fn_4_55B50, 0, ""),
    GM_TEST(fn_4_55B70, 0, ""), GM_TEST(fn_4_55B80, 0, ""), GM_TEST(fn_4_55B90, 0, ""), GM_TEST(fn_4_55BA0, 0, ""),
    GM_TEST(fn_4_55BB0, 0, ""), GM_TEST(fn_4_55BC0, 0, ""), GM_TEST(fn_4_55BD0, 0, ""), GM_TEST(fn_4_55BE0, 0, ""),
    GM_TEST(fn_4_55BF0, 0, ""), GM_TEST(fn_4_55C00, 0, ""), GM_TEST(fn_4_55FB0, 0, ""), GM_TEST(fn_4_56040, 0, ""),
    GM_TEST(fn_4_56050, 0, ""), GM_TEST(fn_4_560F0, 0, "ii"), GM_TEST(fn_4_56150, 0, "ii"), GM_TEST(fn_4_56180, 0, "ii"),
    GM_TEST(fn_4_564B0, 0, "iP"), GM_TEST(fn_4_56600, 0, "PP"), GM_TEST(fn_4_56820, 0, ""), GM_TEST(fn_4_56A30, 0, "i"),
    GM_TEST(fn_4_56F30, 0, ""),
};
static void z5_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < Z5_SCRATCH_LEN; a += 4)
        gm_set_u32(Z5_SCRATCH + a, gm_rand() % 2 ? Z5_SCRATCH + (gm_rand() % Z5_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t z5_arg(char k) {
    if (k == 'P') return Z5_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void z5_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("boss05")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { Z5_SCRATCH, Z5_SCRATCH_LEN, Z5_LOWMEM, Z5_LOWMEM_LEN };
    const gm_selftest_t t = { "boss05", z5_tests, (int)(sizeof z5_tests / sizeof *z5_tests), 300, r, 2, z5_randomize, z5_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
