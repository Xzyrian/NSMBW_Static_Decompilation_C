/* gm_en_08.c - d_enemiesNP's enemy units (linked 0x80A15F40-0x80A26ABF), the profiles built at
 * 0x80A15F40-0x80A24A70: daEnHelpos_c (EN_HELPOS), daEnHimanBros_c (EN_HIMANBROS), daEnHnswich_c
 * (EN_HNSWICH, EN_PSWICH, EN_QSWICH, EN_BIG_HNSWICH, EN_BOSS_KOOPA_SWITCH,
 * EN_BOSS_KOOPA_BIG_SWITCH), daEnIbaramushi_c (EN_IBARAMUSHI), daEnIceBros_c (EN_ICEBROS),
 * daEnIcicle_c (EN_ICICLE), daEnIgaKuribo_c (EN_IGA_KURIBO), daEnIgaPuku_c (EN_IGAPUKU): the
 * game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-08.md). Functions
 * that were in gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnHelpos_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's
 * headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts "probably"
 * is a reading of its calls and fields, not of every branch; "not read further" lists what a
 * function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EH_SIZE             1320        /* daEnHelpos_c */
#define EN_SIZE             1864        /* daEnHimanBros_c */
#define ENH_SIZE            2224        /* daEnHnswich_c */
#define EI_SIZE             3760        /* daEnIbaramushi_c */
#define ENI_SIZE            2128        /* daEnIceBros_c */
#define EI2_SIZE            1576        /* daEnIcicle_c */
#define EIK_SIZE            1944        /* daEnIgaKuribo_c */
#define EI3_SIZE            2120        /* daEnIgaPuku_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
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
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define D_80302414          0x80302414u /* (by use) */
#define D_80302738          0x80302738u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80352BF4          0x80352BF4u /* (by use) */
#define D_80352CB4          0x80352CB4u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358B60          0x80358B60u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_8042A000          0x8042A000u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C2DC          0x8042C2DCu /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_80A20850          0x80A20850u /* (by use) */
#define D_80A24720          0x80A24720u /* (by use) */
#define D_80A26770          0x80A26770u /* (by use) */
#define EFFACTORMNG_P       0x80429EE8u /* dEffActorMng_c::m_instance */
#define EH_VTABLE           0x80AEE1C4u /* daEnHelpos_c's vtable */
#define EI2_BSS_6108        0x80B16108u /* (daEnIcicle_c's bss, by use) */
#define EI2_DATA_03D8       0x80AF03D8u /* (daEnIcicle_c's data, by use) */
#define EI2_DATA_5DC0       0x80AD5DC0u /* (daEnIcicle_c's data, by use) */
#define EI2_DATA_FEC0       0x80AEFEC0u /* (daEnIcicle_c's data, by use) */
#define EI2_DATA_FED8       0x80AEFED8u /* (daEnIcicle_c's data, by use) */
#define EI2_DATA_FEE0       0x80AEFEE0u /* (daEnIcicle_c's data, by use) */
#define EI2_DATA_FEF4       0x80AEFEF4u /* (daEnIcicle_c's data, by use) */
#define EI2_PROFILE         0x80AEFE18u /* the profile EN_ICICLE (its build first) and the unit's data after it */
#define EI2_RO_0EB8         0x80AD0EB8u /* (daEnIcicle_c's rodata, by use) */
#define EI2_RO_0F48         0x80AD0F48u /* (daEnIcicle_c's rodata, by use) */
#define EI2_SID_DOWNMOVE    0x80B162D8u /* daEnIcicle_c StateID_DownMove (sFStateID_c, its static init) */
#define EI2_SID_DOWNWAIT    0x80B16258u /* daEnIcicle_c StateID_DownWait (sFStateID_c, its static init) */
#define EI2_SID_PARENTCHILDDEL 0x80B16158u /* daEnIcicle_c StateID_ParentChildDel (sFStateID_c, its static init) */
#define EI2_SID_PARENTCREATEWAIT 0x80B16198u /* daEnIcicle_c StateID_ParentCreateWait (sFStateID_c, its static init) */
#define EI2_SID_PARENTDEL   0x80B161D8u /* daEnIcicle_c StateID_ParentDel (sFStateID_c, its static init) */
#define EI2_SID_PARENTWAIT  0x80B16118u /* daEnIcicle_c StateID_ParentWait (sFStateID_c, its static init) */
#define EI2_SID_VIBRATION   0x80B16298u /* daEnIcicle_c StateID_Vibration (sFStateID_c, its static init) */
#define EI2_VTABLE          0x80AEFF08u /* daEnIcicle_c's vtable */
#define EI3_BSS_64C8        0x80B164C8u /* (daEnIgaPuku_c's bss, by use) */
#define EI3_DATA_099C       0x80AF099Cu /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_09BC       0x80AF09BCu /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_09D0       0x80AF09D0u /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_09E4       0x80AF09E4u /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_0DD4       0x80AF0DD4u /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_0E08       0x80AF0E08u /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_0E3C       0x80AF0E3Cu /* (daEnIgaPuku_c's data, by use) */
#define EI3_DATA_5DC0       0x80AD5DC0u /* (daEnIgaPuku_c's data, by use) */
#define EI3_PROFILE         0x80AF0990u /* the profile EN_IGAPUKU (its build first) and the unit's data after it */
#define EI3_RO_1028         0x80AD1028u /* (daEnIgaPuku_c's rodata, by use) */
#define EI3_RO_1050         0x80AD1050u /* (daEnIgaPuku_c's rodata, by use) */
#define EI3_RO_1060         0x80AD1060u /* (daEnIgaPuku_c's rodata, by use) */
#define EI3_RO_10A8         0x80AD10A8u /* (daEnIgaPuku_c's rodata, by use) */
#define EI3_RO_10EC         0x80AD10ECu /* (daEnIgaPuku_c's rodata, by use) */
#define EI3_SID_JUMP        0x80B16598u /* daEnIgaPuku_c StateID_Jump (sFStateID_c, its static init) */
#define EI3_SID_JUMPREADY   0x80B16558u /* daEnIgaPuku_c StateID_JumpReady (sFStateID_c, its static init) */
#define EI3_SID_SWIM        0x80B164D8u /* daEnIgaPuku_c StateID_Swim (sFStateID_c, its static init) */
#define EI3_SID_TURN        0x80B16518u /* daEnIgaPuku_c StateID_Turn (sFStateID_c, its static init) */
#define EI3_VTABLE          0x80AF09F0u /* daEnIgaPuku_c's vtable */
#define EIK_BSS_6308        0x80B16308u /* (daEnIgaKuribo_c's bss, by use) */
#define EIK_DATA_0440       0x80AF0440u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_0450       0x80AF0450u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_0480       0x80AF0480u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_0924       0x80AF0924u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_0958       0x80AF0958u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_5DC0       0x80AD5DC0u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_DATA_8198       0x80AD8198u /* (daEnIgaKuribo_c's data, by use) */
#define EIK_PROFILE         0x80AF0410u /* the profile EN_IGA_KURIBO (its build first) and the unit's data after it */
#define EIK_RO_0F78         0x80AD0F78u /* (daEnIgaKuribo_c's rodata, by use) */
#define EIK_SID_IGATURN     0x80B16458u /* daEnIgaKuribo_c StateID_IgaTurn (sFStateID_c, its static init) */
#define EIK_SID_IGAWALK     0x80B16418u /* daEnIgaKuribo_c StateID_IgaWalk (sFStateID_c, its static init) */
#define EIK_SID_JUMP        0x80B163D8u /* daEnIgaKuribo_c StateID_Jump (sFStateID_c, its static init) */
#define EIK_SID_KYORO       0x80B16358u /* daEnIgaKuribo_c StateID_Kyoro (sFStateID_c, its static init) */
#define EIK_SID_KYOROST     0x80B16318u /* daEnIgaKuribo_c StateID_KyoroSt (sFStateID_c, its static init) */
#define EIK_SID_SLEEP       0x80B16398u /* daEnIgaKuribo_c StateID_Sleep (sFStateID_c, its static init) */
#define EIK_VTABLE          0x80AF0488u /* daEnIgaKuribo_c's vtable */
#define EI_BSS_5F78         0x80B15F78u /* (daEnIbaramushi_c's bss, by use) */
#define EI_DATA_5DC0        0x80AD5DC0u /* (daEnIbaramushi_c's data, by use) */
#define EI_DATA_F55C        0x80AEF55Cu /* (daEnIbaramushi_c's data, by use) */
#define EI_DATA_F570        0x80AEF570u /* (daEnIbaramushi_c's data, by use) */
#define EI_DATA_F818        0x80AEF818u /* (daEnIbaramushi_c's data, by use) */
#define EI_DATA_F9C4        0x80AEF9C4u /* (daEnIbaramushi_c's data, by use) */
#define EI_DATA_F9F8        0x80AEF9F8u /* (daEnIbaramushi_c's data, by use) */
#define EI_PROFILE          0x80AEF310u /* the profile EN_IBARAMUSHI (its build first) and the unit's data after it */
#define EI_RO_0AD0          0x80AD0AD0u /* (daEnIbaramushi_c's rodata, by use) */
#define EI_RO_0AF0          0x80AD0AF0u /* (daEnIbaramushi_c's rodata, by use) */
#define EI_RO_0C80          0x80AD0C80u /* (daEnIbaramushi_c's rodata, by use) */
#define EI_RO_0DB8          0x80AD0DB8u /* (daEnIbaramushi_c's rodata, by use) */
#define EI_RO_0DE0          0x80AD0DE0u /* (daEnIbaramushi_c's rodata, by use) */
#define EI_SID_DIEFUMIFALL  0x80B16048u /* daEnIbaramushi_c StateID_DieFumiFall (sFStateID_c, its static init) */
#define EI_SID_WAIT         0x80B15F88u /* daEnIbaramushi_c StateID_Wait (sFStateID_c, its static init) */
#define EI_SID_WALK         0x80B15FC8u /* daEnIbaramushi_c StateID_Walk (sFStateID_c, its static init) */
#define EI_VTABLE           0x80AEF598u /* daEnIbaramushi_c's vtable */
#define ENH_BSS_5D78        0x80B15D78u /* (daEnHnswich_c's bss, by use) */
#define ENH_DATA_5DC0       0x80AD5DC0u /* (daEnHnswich_c's data, by use) */
#define ENH_DATA_ED3C       0x80AEED3Cu /* (daEnHnswich_c's data, by use) */
#define ENH_DATA_ED4C       0x80AEED4Cu /* (daEnHnswich_c's data, by use) */
#define ENH_DATA_ED5C       0x80AEED5Cu /* (daEnHnswich_c's data, by use) */
#define ENH_DATA_EFF0       0x80AEEFF0u /* (daEnHnswich_c's data, by use) */
#define ENH_DATA_F2DC       0x80AEF2DCu /* (daEnHnswich_c's data, by use) */
#define ENH_PROFILE         0x80AEEB68u /* the profile EN_HNSWICH (its build first) and the unit's data after it */
#define ENH_RO_09C8         0x80AD09C8u /* (daEnHnswich_c's rodata, by use) */
#define ENH_RO_09EC         0x80AD09ECu /* (daEnHnswich_c's rodata, by use) */
#define ENH_RO_0A20         0x80AD0A20u /* (daEnHnswich_c's rodata, by use) */
#define ENH_RO_0AAC         0x80AD0AACu /* (daEnHnswich_c's rodata, by use) */
#define ENH_SID_DEL         0x80B15F48u /* daEnHnswich_c StateID_Del (sFStateID_c, its static init) */
#define ENH_SID_DELWAIT     0x80B15E48u /* daEnHnswich_c StateID_DelWait (sFStateID_c, its static init) */
#define ENH_SID_MVOFF       0x80B15EC8u /* daEnHnswich_c StateID_MvOff (sFStateID_c, its static init) */
#define ENH_SID_PUSHON      0x80B15E08u /* daEnHnswich_c StateID_PushOn (sFStateID_c, its static init) */
#define ENH_SID_PUSHRESERVE 0x80B15DC8u /* daEnHnswich_c StateID_PushReserve (sFStateID_c, its static init) */
#define ENH_SID_PUSHWAIT    0x80B15E88u /* daEnHnswich_c StateID_PushWait (sFStateID_c, its static init) */
#define ENH_SID_TIMERDEL    0x80B15F08u /* daEnHnswich_c StateID_TimerDel (sFStateID_c, its static init) */
#define ENH_SID_WAIT        0x80B15D88u /* daEnHnswich_c StateID_Wait (sFStateID_c, its static init) */
#define ENH_VTABLE          0x80AEED70u /* daEnHnswich_c's vtable */
#define ENI_BSS_60C8        0x80B160C8u /* (daEnIceBros_c's bss, by use) */
#define ENI_DATA_5DC0       0x80AD5DC0u /* (daEnIceBros_c's data, by use) */
#define ENI_DATA_FA3C       0x80AEFA3Cu /* (daEnIceBros_c's data, by use) */
#define ENI_DATA_FDE0       0x80AEFDE0u /* (daEnIceBros_c's data, by use) */
#define ENI_PROFILE         0x80AEFA30u /* the profile EN_ICEBROS (its build first) and the unit's data after it */
#define ENI_RO_0E60         0x80AD0E60u /* (daEnIceBros_c's rodata, by use) */
#define ENI_RO_0E70         0x80AD0E70u /* (daEnIceBros_c's rodata, by use) */
#define ENI_RO_0E80         0x80AD0E80u /* (daEnIceBros_c's rodata, by use) */
#define ENI_SID_JUMPATTACK  0x80B160D8u /* daEnIceBros_c StateID_JumpAttack (sFStateID_c, its static init) */
#define ENI_VTABLE          0x80AEFA44u /* daEnIceBros_c's vtable */
#define EN_BSS_5AB8         0x80B15AB8u /* (daEnHimanBros_c's bss, by use) */
#define EN_DATA_5DC0        0x80AD5DC0u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E468        0x80AEE468u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E490        0x80AEE490u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E4B8        0x80AEE4B8u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E4C0        0x80AEE4C0u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E4D4        0x80AEE4D4u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E4E8        0x80AEE4E8u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E500        0x80AEE500u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E510        0x80AEE510u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E518        0x80AEE518u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E520        0x80AEE520u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E52C        0x80AEE52Cu /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E540        0x80AEE540u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_E550        0x80AEE550u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_EB00        0x80AEEB00u /* (daEnHimanBros_c's data, by use) */
#define EN_DATA_EB34        0x80AEEB34u /* (daEnHimanBros_c's data, by use) */
#define EN_PROFILE          0x80AEE448u /* the profile EN_HIMANBROS (its build first) and the unit's data after it */
#define EN_RO_08A8          0x80AD08A8u /* (daEnHimanBros_c's rodata, by use) */
#define EN_SID_ATTACK       0x80B15AC8u /* daEnHimanBros_c StateID_Attack (sFStateID_c, its static init) */
#define EN_SID_ATTACKED     0x80B15B08u /* daEnHimanBros_c StateID_AttackEd (sFStateID_c, its static init) */
#define EN_SID_JUMPATTACK   0x80B15B88u /* daEnHimanBros_c StateID_JumpAttack (sFStateID_c, its static init) */
#define EN_SID_JUMPATTACK_ED 0x80B15BC8u /* daEnHimanBros_c StateID_JumpAttack_Ed (sFStateID_c, its static init) */
#define EN_SID_JUMP_ST      0x80B15B48u /* daEnHimanBros_c StateID_Jump_St (sFStateID_c, its static init) */
#define EN_SID_QUAKE        0x80B15C08u /* daEnHimanBros_c StateID_Quake (sFStateID_c, its static init) */
#define EN_SID_QUAKE_ED     0x80B15C48u /* daEnHimanBros_c StateID_Quake_Ed (sFStateID_c, its static init) */
#define EN_SID_TURN         0x80B15CC8u /* daEnHimanBros_c StateID_Turn (sFStateID_c, its static init) */
#define EN_SID_WALK         0x80B15C88u /* daEnHimanBros_c StateID_Walk (sFStateID_c, its static init) */
#define EN_VTABLE           0x80AEE558u /* daEnHimanBros_c's vtable */
#define FN_EI_1E020         0x80A1E020u /* ei_1e020 (a function pointer) */
#define F_0                 0x80AD0928u /* 0f */
#define F_0_00390625        0x80AD0B04u /* 0.00390625f */
#define F_0_00390625_1000   0x80AD1000u /* 0.00390625f */
#define F_0_1074            0x80AD1074u /* 0f */
#define F_0_5               0x80AD08A0u /* 0.5f */
#define F_0_5_980           0x80AD0980u /* 0.5f */
#define F_0_5_C1C4          0x8042C1C4u /* 0.5f */
#define F_0_5_FC4           0x80AD0FC4u /* 0.5f */
#define F_0_9               0x80AD097Cu /* 0.9f */
#define F_0_A50             0x80AD0A50u /* 0f */
#define F_0_B00             0x80AD0B00u /* 0f */
#define F_0_E78             0x80AD0E78u /* 0f */
#define F_0_F2C             0x80AD0F2Cu /* 0f */
#define F_0_FD8             0x80AD0FD8u /* 0f */
#define F_1                 0x80AD0924u /* 1f */
#define F_10                0x80AD108Cu /* 10f */
#define F_11                0x80AD09ACu /* 11f */
#define F_128               0x80AD0E24u /* 128f */
#define F_1280              0x80AD1004u /* 1280f */
#define F_15                0x80AD0D90u /* 15f */
#define F_16                0x80AD092Cu /* 16f */
#define F_16_10A4           0x80AD10A4u /* 16f */
#define F_16_D9C            0x80AD0D9Cu /* 16f */
#define F_16_E6C            0x80AD0E6Cu /* 16f */
#define F_1_3               0x80AD1094u /* 1.3f */
#define F_1_A60             0x80AD0A60u /* 1f */
#define F_1_AD0             0x80AD0AD0u /* 1f */
#define F_1_B08             0x80AD0B08u /* 1f */
#define F_1_F28             0x80AD0F28u /* 1f */
#define F_2                 0x80AD0A84u /* 2f */
#define F_24                0x80AD0EB0u /* 24f */
#define F_2_D40             0x80AD0D40u /* 2f */
#define F_2_E68             0x80AD0E68u /* 2f */
#define F_2_FE4             0x80AD0FE4u /* 2f */
#define F_3                 0x80AD1080u /* 3f */
#define F_3_9               0x8042C2D4u /* 3.9f */
#define F_4                 0x80AD0D30u /* 4f */
#define F_4_10C0            0x80AD10C0u /* 4f */
#define F_4_875             0x80AD10CCu /* 4.875f */
#define F_5500              0x80AD0978u /* 5500f */
#define F_5500_AA8          0x80AD0AA8u /* 5500f */
#define F_5500_FE8          0x80AD0FE8u /* 5500f */
#define F_5_5               0x80AD09B0u /* 5.5f */
#define F_5_75              0x80AD09BCu /* 5.75f */
#define F_6                 0x80AD0930u /* 6f */
#define F_6016              0x80AD1090u /* 6016f */
#define F_64                0x80AD0D94u /* 64f */
#define F_64_EC0            0x80AD0EC0u /* 64f */
#define F_6500              0x80AD0DF8u /* 6500f */
#define F_6500_1088         0x80AD1088u /* 6500f */
#define F_8                 0x80AD0A54u /* 8f */
#define F_8_D98             0x80AD0D98u /* 8f */
#define F_8_FDC             0x80AD0FDCu /* 8f */
#define F_96                0x80AD1060u /* 96f */
#define F_M0_24375          0x8042C2D0u /* -0.24375f */
#define F_M2                0x80AD0A7Cu /* -2f */
#define F_M3                0x80AD0A80u /* -3f */
#define F_M4                0x8042C2D8u /* -4f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x80A15F40: the profile's build (EN_HELPOS): new daEnHelpos_c, its constructor inlined (the vtable 0x80AEE1C4) */
static void eh_build(GM_CTX) {
    I2_FN(0x80A15F40u);
    R(3) = 1320;
    BL(0x80A15F58u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A15F68u, hle___ct__5dEn_cFv);
        R(3) = EH_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80A15F90: daEnHelpos_c::create (vtable 0x80AEE1C4 + 0x8) */
static void eh_create(GM_CTX) {
    R(3) = 1;
}

/* 0x80A15FA0: not read further (by use): calls outOfZone__13dStageActor_cF7Point3dPfUc, Delete__7fBase_cFv; fields + 792, + 796, + 800, + 804, + 841 */
static void eh_15fa0(GM_CTX) {
    I2_FN(0x80A15FA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = sp + 8;
    LFS(1, F_0_5);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    LFS(0, R(3) + 800);
    STFS(sp + 8, 0);
    LFS(0, R(3) + 804);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 792);
    FS(0, F(1) * F(0));
    STFS(sp + 16, 0);
    LFS(0, R(3) + 796);
    FS(0, F(1) * F(0));
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    BL(0x80A15FF4u, hle_outOfZone__13dStageActor_cF7Point3dPfUc);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A16004u, hle_Delete__7fBase_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A16020: daEnHelpos_c::dtor (vtable 0x80AEE1C4 + 0x48) */
static void eh_dtor(GM_CTX) {
    I2_FN(0x80A16020u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A1604Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A1605Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A16080: the profile's build (EN_HIMANBROS): new daEnHimanBros_c, its constructor inlined (the vtable 0x80AEE558) */
static void en_build(GM_CTX) {
    I2_FN(0x80A16080u);
    R(3) = 1864;
    BL(0x80A160A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A160B0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EN_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A160C4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A160D4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A160E0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1496;
        R(4) = EN_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A160F4u, hle___ct__13ActivePhysicsFv);
        gm_set_u32(R(30) + 1676, R(31));
        R(0) = -1;
        gm_set_u32(R(30) + 1680, R(0));
        gm_set_u32(R(30) + 1856, R(31));
    }
    R(3) = R(30);
}

/* 0x80A16130: daEnHimanBros_c::create (vtable 0x80AEE558 + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x80A16130u);
    gptr sp = gm_frame_sp;
    NV_R(29, EN_RO_08A8);
    NV_R(28, R(3));
    BL(0x80A1615Cu, hle_fn_3_734E0);
    R(8) = 0x10000u;
    NV_R(30, 0);
    R(0) = R(8) - 32768;
    R(3) = 1;
    R(5) = -32768;
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = R(28);
    R(3) = R(28) + 492;
    gm_set_u32(R(28) + 1472, R(5));
    R(5) = R(28) + 1468;
    R(7) = R(28) + 1484;
    R(6) = 0;
    gm_set_u32(R(28) + 1476, R(0));
    gm_set_u32(R(28) + 1480, R(30));
    gm_set_u32(R(28) + 1484, R(30));
    gm_set_u32(R(28) + 1488, R(8));
    gm_set_u32(R(28) + 1492, R(8));
    BL(0x80A161A4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = R(29) + 28;
    BL(0x80A161B4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(28) + 328;
    BL(0x80A161BCu, hle_ActivePhysics_AddToList);
    R(4) = R(28);
    R(3) = R(28) + 1496;
    R(5) = R(29) + 64;
    BL(0x80A161CCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(28) + 1496;
    BL(0x80A161D4u, hle_ActivePhysics_AddToList);
    NV_R(31, 2);
    gm_set_u32(R(28) + 1276, R(31));
    R(3) = R(28);
    R(4) = R(28) + AC_POS_X;
    gm_set_u8(R(28) + 877, (uint8_t)R(30));
    BL(0x80A161ECu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(2, R(29) + 124);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(1, R(29) + 128);
    LFS(0, R(29) + 132);
    R(4) = D_8042C1A4;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    LFS(5, R(28) + AC_POS_X);
    LFS(4, R(28) + AC_POS_Y);
    LFS(3, R(28) + AC_POS_Z);
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    gm_set_u8(R(28) + 1672, (uint8_t)R(3));
    R(3) = 2;
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
    gm_set_u32(R(28) + 1296, R(31));
    STFS(R(28) + 1748, 5);
    STFS(R(28) + 1752, 4);
    STFS(R(28) + 1756, 3);
    STFS(R(28) + AC_SCALE_X, 2);
    STFS(R(28) + AC_SCALE_Y, 2);
    STFS(R(28) + AC_SCALE_Z, 2);
    STFS(R(28) + 208, 1);
    STFS(R(28) + 212, 0);
    STFS(R(28) + 216, 1);
    STFS(R(28) + 800, 1);
    STFS(R(28) + 804, 0);
    BL(0x80A16258u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 1;
    gm_set_u32(R(28) + 1664, R(0));
    R(3) = R(28);
    BL(0x80A16268u, hle_fn_3_738D0);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EN_SID_WALK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A16284u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A162B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void en_createModel_62b0(GM_CTX) {
    I2_FN(0x80A162B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EN_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A162F0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 80;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 100;
    R(3) = R(3) + 4;
    BL(0x80A16308u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 100;
    BL(0x80A16318u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A1633Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A16344u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 112;
    BL(0x80A16350u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A16370u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80A16378u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A163A0: daEnHimanBros_c::execute (vtable 0x80AEE558 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x80A163A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A163C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1728);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_Y);
    R(0) = gm_u32(R(31) + 1680);
    FS(3, F(1) - F(0));
    LFS(2, F_6);
    LFS(1, R(31) + 1724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(2) + F(3));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    if (CR_BIT(ctx, 1)) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 1680, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A16414u, hle_fn_3_74050);
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A16420u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A16440: daEnHimanBros_c::postExecute (vtable 0x80AEE558 + 0x28) */
static void en_postExecute(GM_CTX) {
    I2_FN(0x80A16440u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1496;
        BL(0x80A1646Cu, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A16478u, hle_afterExecute__5dEn_cFi);
}

/* 0x80A16490: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 212, + 256, + 258, + 260 (by use) */
static void en_calcModel_6490(GM_CTX) {
    I2_FN(0x80A16490u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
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
    BL(0x80A164E8u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A164FCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A16510u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 212);
    LFS(1, F_0);
    R(3) = sp + 88;
    FU(3) = FU(1);
    BL(0x80A16528u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A16538u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A1654Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 212);
    R(3) = sp + 40;
    LFS(1, R(31) + 2344);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A16564u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A16574u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A16588u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A16594u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A165A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A165ACu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A165D0: daEnHimanBros_c::draw (vtable 0x80AEE558 + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x80A165D0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A165ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A16600: daEnHimanBros_c::deleteReady (vtable 0x80AEE558 + 0x38) */
static void en_deleteReady(GM_CTX) {
    return;
}

/* 0x80A16610: daEnHimanBros_c::doDelete (vtable 0x80AEE558 + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x80A16610u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1680);
    if (CMPS(R(0), 0) > 0) {
        BL(0x80A16634u, hle_fn_3_74050);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A16648u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A16660: daEnHimanBros_c::removeCc (vtable 0x80AEE558 + 0x98) */
static void en_removeCc(GM_CTX) {
    I2_FN(0x80A16660u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A1667Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1496;
    BL(0x80A16684u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A166A0: not read further (by use): calls en_16c60, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void en_166a0(GM_CTX) {
    I2_FN(0x80A166A0u);
    R(4) = R(3) + 1712;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A166C0u, hle_fn_3_73E90);
    R(3) = R(31);
    R(4) = R(31) + 1724;
    R(5) = 9;
    BL(0x80A166D0u, hle_fn_3_73E90);
    R(3) = R(31);
    R(4) = R(31) + 1688;
    R(5) = 13;
    BL(0x80A166E0u, hle_fn_3_73E90);
    R(3) = R(31);
    R(4) = R(31) + 1700;
    R(5) = 16;
    BL(0x80A166F0u, hle_fn_3_73E90);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1760;
    R(4) = 4;
    BL(0x80A16700u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1808;
    R(4) = 8;
    BL(0x80A16710u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80A16730: not read further (by use): calls en_16bb0, fn_2_F4780 */
static void en_16730(GM_CTX) {
    I2_FN(0x80A16730u);
    NV_R(31, R(3));
    BL(0x80A16748u, hle_fn_3_73DE0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 840);
        R(0) = ((int32_t)R(0) * 48);
        R(4) = R(31) + R(0);
        R(4) = R(4) + 1760;
        BL(0x80A16764u, hle_fn_2_F4780);
    }
}

/* 0x80A16780: daEnHimanBros_c::Normal_VsPlHitCheck (vtable 0x80AEE558 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A16780u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A167B4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A167CCu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0);
        R(3) = R(28);
        STFS(sp + 8, 0);
        R(4) = R(31);
        R(5) = sp + 8;
        R(6) = DEN_C_STATEID_DIEFUMI;
        STFS(sp + 12, 0);
        R(7) = 1;
        BL(0x80A16804u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        return;
    }
    if (CMPS(R(3), 3) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80A16820u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
    }
}

/* 0x80A16840: daEnHimanBros_c::Normal_VsYoshiHitCheck (vtable 0x80AEE558 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A16840u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A16874u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A1688Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x80A168A4u, fn_800A0FB0);
    }
}

/* 0x80A168D0: daEnHimanBros_c::setDamage (vtable 0x80AEE558 + 0x220; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_setDamage(GM_CTX) {
    I2_FN(0x80A168D0u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A16908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(3, R(30) + AC_POS_X);
        LFS(2, R(30) + 208);
        LFS(1, R(31) + 172);
        LFS(0, R(31) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80A1692Cu, hle_fn_80064A30);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(4) = D_8042C1A4;
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(3) = 1;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80A16970: daEnHimanBros_c::hitCallback_HipAttk (vtable 0x80AEE558 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A16970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, gm_u32(R(5) + 4));
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    LFS(3, R(27) + 172);
    LFS(2, R(27) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A169A8u, hle_fn_80064A30);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    NV_R(26, R(3) & 0xFFu);
    R(3) = R(31);
    R(4) = R(27) + 172;
    R(12) = gm_u32(R(12) + 524);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A169C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 344);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A169D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80AD0000u;
    { uint32_t ea_ = R(8) + 2360; R(28) = ld32(base, ea_); R(8) = ea_; }
    R(6) = 0x80430000u;
    NV_R(29, gm_u32(R(8) + 4));
    R(5) = 0x80430000u;
    NV_R(30, gm_u32(R(8) + 8));
    R(4) = 0x80430000u;
    R(12) = gm_u32(R(8) + 12);
    R(0) = rotl32(R(26), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    R(11) = gm_u32(R(8) + 16);
    R(10) = gm_u32(R(8) + 20);
    R(3) = R(27);
    R(9) = gm_u32(R(8) + 24);
    R(8) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 8, R(28));
    LFS(3, R(7) + R(0));
    gm_set_u32(sp + 12, R(29));
    LFS(2, F_3_9);
    gm_set_u32(sp + 16, R(30));
    LFS(1, F_M4);
    gm_set_u32(sp + 20, R(12));
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(sp + 28, R(10));
    gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80A16A5Cu, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
    R(4) = R(3);
    R(3) = R(31) + 1296;
    BL(0x80A16A68u, getComboScore__10dEnCombo_cFi_8009F710);
    R(12) = gm_u32(R(27) + 96);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u8(sp + 36, (uint8_t)R(26));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A16A84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(3) + 0);
    R(7) = 1;
    LFS(2, sp + 12);
    R(0) = R(26) & 0xFFu;
    LFS(3, sp + 8);
    R(11) = sp + 64;
    LFS(1, sp + 16);
    R(3) = 1;
    LFS(0, sp + 20);
    R(6) = gm_u32(sp + 24);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    gm_set_u8(R(31) + 1074, (uint8_t)R(7));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(6));
    gm_set_u32(R(31) + 1064, R(5));
    gm_set_u32(R(31) + 1068, R(4));
    gm_set_u8(R(31) + 1072, (uint8_t)R(0));
    gm_set_u8(R(31) + 1073, (uint8_t)R(8));
    gm_set_u8(sp + 37, (uint8_t)R(8));
}

/* 0x80A16B00: not read further (by use): no calls; fields + 176, + 792, + 796 */
static void en_16b00(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    R(5) = EN_RO_08A8;
    LFS(0, R(5) + 180);
    LFS(2, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(0, F(2) - F(0));
    LFS(1, R(3) + AC_POS_Y);
    FS(6, F(2) - F(3));
    LFS(4, R(4) + 56);
    LFS(5, R(4) + 64);
    LFS(3, R(5) + 176);
    LFS(2, R(3) + 796);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(5, F(4) + F(5));
    LFS(7, R(3) + 792);
    FS(2, F(3) * F(2));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(5) + 132);
    FS(1, F(1) + F(2));
    FS(0, F(6) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + 172);
    FS(0, F(1) + F(7));
    cr_fcmp(ctx, 0, F(0), F(4));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(1) - F(7));
    cr_fcmp(ctx, 0, F(0), F(5));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A16BB0: not read further (by use): calls search__7fBase_cFUi; fields + 1676, + 1856 */
static void en_16bb0(GM_CTX) {
    I2_FN(0x80A16BB0u);
    R(0) = gm_u32(R(3) + 1676);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 1856);
        BL(0x80A16BD0u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 1044);
            if (CMPS(R(0), 0) == 0) {
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A16C00: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 840 */
static void en_16c00(GM_CTX) {
    I2_FN(0x80A16C00u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, gm_u8(R(3) + 840));
    R(0) = ((int32_t)R(31) * 48);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 1760;
    BL(0x80A16C28u, hle_fn_8016F130);
    R(4) = R(31);
    R(5) = sp + 8;
    R(3) = 117;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A16C40u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A16C60: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void en_16c60(GM_CTX) {
    I2_FN(0x80A16C60u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 1348;
    NV_R(31, R(4));
    R(4) = R(5);
    R(5) = sp + 8;
    BL(0x80A16C84u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80A16C90u, hle_fn_8016F130);
}

/* 0x80A16CB0: not read further (by use): calls rndInt__8dGameComFUl; fields + 96, + 1664, + 1668 */
static void en_16cb0(GM_CTX) {
    I2_FN(0x80A16CB0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1664);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1664, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 2;
        BL(0x80A16CDCu, rndInt__8dGameComFUl_800B2EE0);
        if (CMPU(R(3), 0x1u) == 0) {
            R(0) = 2;
            gm_set_u32(R(31) + 1668, R(0));
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 1668, R(0));
        }
        R(3) = 2;
        BL(0x80A16D00u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1664, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1668, R(0));
    }
    R(3) = gm_u32(R(31) + 1668);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_JUMP_ST;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A16D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A16D60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A16D80: not read further (by use): calls getPlayer__9daPyMng_cFi, isFoot__5dBc_cFv, stunPlayer; fields + 841 */
static void en_16d80(GM_CTX) {
    I2_FN(0x80A16D80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(26, 0);
    NV_R(29, 0);
    NV_R(30, 120);
    NV_R(31, 1);
    for (;;) {
        NV_R(28, R(25) + R(26));
        R(3) = R(26);
        gm_set_u8(R(28) + 1684, (uint8_t)R(29));
        BL(0x80A16DB8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x80A16DCCu, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u8(R(27) + 841);
                R(0) = gm_u8(R(25) + 841);
                if (CMPU(R(3), R(0)) == 0) {
                    R(3) = R(27);
                    R(4) = 0;
                    BL(0x80A16DF0u, hle_stunPlayer);
                    gm_set_u32(R(25) + 1680, R(30));
                    gm_set_u8(R(28) + 1684, (uint8_t)R(31));
                }
            }
        }
        NV_R(26, R(26) + 1);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A16E20: not read further (by use): calls getPlayer__9daPyMng_cFi, unstunPlayer */
static void en_16e20(GM_CTX) {
    I2_FN(0x80A16E20u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x80A16E44u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30) + R(31);
            R(0) = gm_u8(R(4) + 1684);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                BL(0x80A16E60u, hle_unstunPlayer);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80A16E90: daEnHimanBros_c::createIceActor (vtable 0x80AEE558 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_createIceActor(GM_CTX) {
    I2_FN(0x80A16E90u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = EN_RO_08A8;
    LFS(3, R(7) + 196);
    R(4) = R(7) + 184;
    LFS(2, R(7) + 192);
    R(0) = gm_u8(R(3) + 840);
    LFS(6, R(3) + AC_POS_Z);
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(0) = 4097;
    LFS(0, R(4) + R(5));
    FS(5, F(4) - F(2));
    gm_set_u32(sp + 40, R(6));
    R(4) = sp + 32;
    FS(4, F(1) + F(0));
    LFS(2, R(7) + 200);
    gm_set_u32(sp + 36, R(6));
    LFS(1, R(7) + 204);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 128);
    R(3) = R(3) + 1156;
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
    BL(0x80A16F84u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A16FA0u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A16FC0: daEnHimanBros_c::setIceAnm (vtable 0x80AEE558 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_setIceAnm(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_0);
    R(4) = EN_DATA_E4B8;
    R(5) = 0;
    hle_fn_3_74480(ctx, base); return;
}

/* 0x80A16FE0: daEnHimanBros_c::hitCallback_Ice (vtable 0x80AEE558 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A16FE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(5) + 4);
        R(4) = 0x80AD0000u;
        LFS(0, F_0);
        LFS(1, R(5) + 232);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        }
        R(12) = gm_u32(R(5) + 96);
        R(3) = R(5);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A17044u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u8(R(3) + 0);
        R(0) = 0;
        R(3) = R(31);
        R(5) = (int8_t)R(5);
        gm_set_u32(R(31) + 1204, R(5));
        R(4) = D_80358004;
        gm_set_u32(R(31) + 1856, R(0));
        gm_set_u32(R(31) + 1676, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A17078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A17090: daEnHimanBros_c::returnState_Ice (vtable 0x80AEE558 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_returnState_Ice(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EN_SID_WALK;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A170B0: daEnHimanBros_c::setEatTongue (vtable 0x80AEE558 + 0x80) */
static void en_setEatTongue(GM_CTX) {
    I2_FN(0x80A170B0u);
    NV_R(31, R(3));
    BL(0x80A170C8u, hle_eatIn__5dEn_cFv);
    R(3) = R(31);
    BL(0x80A170D0u, hle_fn_3_73DE0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A170DCu, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A170F0: probably an effect created; calls isFoot__5dBc_cFv, getFootAttr__5dBc_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void en_effect_70f0(GM_CTX) {
    I2_FN(0x80A170F0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(0, F_0_9);
    NV_R(31, R(3));
    LFS(3, R(4) + 4);
    R(3) = R(3) + 492;
    LFS(2, R(4) + 0);
    LFS(1, F_5500);
    STFS(sp + 20, 2);
    STFS(sp + 24, 3);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A1713Cu, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 492;
        BL(0x80A1714Cu, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0xCu) == 0) {
            R(5) = sp + 20;
            R(3) = EN_DATA_E4C0;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A17174u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        } else {
            R(5) = sp + 20;
            R(3) = EN_DATA_E4D4;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A17194u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
}

/* 0x80A171B0: probably an effect created; calls getFootAttr__5dBc_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 176, + 1712 (by use) */
static void en_effect_71b0(GM_CTX) {
    I2_FN(0x80A171B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_0_5_980);
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1712);
    R(3) = R(3) + 492;
    LFS(1, F_5500);
    STFS(sp + 20, 2);
    STFS(sp + 24, 3);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A171F4u, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0xCu) == 0) {
        R(5) = sp + 20;
        R(3) = EN_DATA_E4E8;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80A1721Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(5) = sp + 20;
        R(3) = EN_DATA_E500;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80A1723Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80A17250: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void en_setAnim_7250(GM_CTX) {
    I2_FN(0x80A17250u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A17280u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A17298u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A172A8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1);
    BL(0x80A172B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A172E0: daEnHimanBros_c::initializeState_Walk (its StateID's, sinit) */
static void en_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A172E0u);
    NV_R(31, EN_RO_08A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A17314u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_TURN;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1732Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 232);
        R(3) = R(30);
        R(5) = 0;
        R(4) = EN_DATA_E4B8;
        BL(0x80A1734Cu, hle_fn_3_74480);
        R(3) = 15;
        BL(0x80A17354u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 48;
        gm_set_u32(R(30) + 1660, R(0));
    }
    R(0) = gm_u8(R(30) + 1672);
    R(3) = R(31) + 224;
    LFS(0, R(31) + 128);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(0, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80A17390: daEnHimanBros_c::finalizeState_Walk (its StateID's, sinit) */
static void en_finalizeState_Walk(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SPEED_X);
    LFS(0, F_0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 1672, (uint8_t)R(0));
        return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 1672, (uint8_t)R(0));
}

/* 0x80A173C0: daEnHimanBros_c::executeState_Walk (its StateID's, sinit) */
static void en_executeState_Walk(GM_CTX) {
    I2_FN(0x80A173C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_08A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A173F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A173FCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A17404u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80A1740Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 128);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A17428u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(30) + AC_POS_X);
        LFS(1, R(30) + 1748);
        LFS(0, R(31) + 236);
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        if (!wm_fge(GM_PASS, 1, 0)) skip_1 = 1;
    }
    if (!skip_1) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    LFS(1, R(31) + 240);
    R(3) = R(30) + 1412;
    BL(0x80A1746Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(30) + 1692);
        R(3) = R(30);
        LFS(1, R(30) + 1688);
        R(4) = sp + 8;
        LFS(0, R(31) + 208);
        STFS(sp + 8, 1);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        BL(0x80A17498u, hle_fn_3_74320);
    } else {
        LFS(1, R(31) + 244);
        R(3) = R(30) + 1412;
        BL(0x80A174A8u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(30) + 1704);
            R(3) = R(30);
            LFS(1, R(30) + 1700);
            R(4) = sp + 8;
            LFS(0, R(31) + 208);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            STFS(sp + 16, 0);
            BL(0x80A174D4u, hle_fn_3_74320);
        }
    }
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80A174E0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_TURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A17508u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1751Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30);
    BL(0x80A17528u, hle_fn_3_73D30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 1660);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 1660, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A17548u, hle_fn_3_73EE0);
        }
    }
}

/* 0x80A17560: daEnHimanBros_c::initializeState_Turn (its StateID's, sinit) */
static void en_initializeState_Turn(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = gm_u8(R(3) + 840);
    LFS(0, F_0);
    R(0) = 1;
    R(4) = R(5) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80A17590: daEnHimanBros_c::finalizeState_Turn (its StateID's, sinit) */
static void en_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x80A175A0: daEnHimanBros_c::executeState_Turn (its StateID's, sinit) */
static void en_executeState_Turn(GM_CTX) {
    I2_FN(0x80A175A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_08A8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A175D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A175E0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A175E8u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80A175F0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 128);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    LFS(1, R(31) + 240);
    R(3) = R(29) + 1412;
    BL(0x80A1760Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(29) + 1692);
        R(3) = R(29);
        LFS(1, R(29) + 1688);
        R(4) = sp + 8;
        LFS(0, R(31) + 208);
        STFS(sp + 8, 1);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        BL(0x80A17638u, hle_fn_3_74320);
    } else {
        LFS(1, R(31) + 244);
        R(3) = R(29) + 1412;
        BL(0x80A17648u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(29) + 1704);
            R(3) = R(29);
            LFS(1, R(29) + 1700);
            R(4) = sp + 8;
            LFS(0, R(31) + 208);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            STFS(sp + 16, 0);
            BL(0x80A17674u, hle_fn_3_74320);
        }
    }
    R(0) = gm_u8(R(29) + 840);
    R(6) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = D_8042C1A8;
    R(3) = D_8042C1A4;
    R(0) = (int16_t)ld16(base, (R(4) + R(5)));
    NV_R(30, (int16_t)ld16(base, (R(3) + R(5))));
    R(0) = R(6) + R(0);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    R(3) = R(30);
    BL(0x80A176A8u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x80A176B4u, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = EN_SID_WALK;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A176DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A17700: daEnHimanBros_c::initializeState_Attack (its StateID's, sinit) */
static void en_initializeState_Attack(GM_CTX) {
    I2_FN(0x80A17700u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    R(5) = EN_DATA_E468;
    NV_R(31, R(3));
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80AD0000u;
    R(6) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 2464); FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(4) = gm_u32(R(5) + R(0));
    R(5) = 1;
    FS(1, F(0) - F(1));
    BL(0x80A17754u, hle_fn_3_74480);
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A17790: daEnHimanBros_c::finalizeState_Attack (its StateID's, sinit) */
static void en_finalizeState_Attack(GM_CTX) {
    return;
}

/* 0x80A177A0: daEnHimanBros_c::executeState_Attack (its StateID's, sinit) */
static void en_executeState_Attack(GM_CTX) {
    I2_FN(0x80A177A0u);
    NV_R(31, R(3));
    NV_R(29, EN_RO_08A8);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A177DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A8;
    R(3) = R(29) + 108;
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(4) + R(5)));
    NV_R(28, (int16_t)ld16(base, (R(3) + R(5))));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7u) != 0; R(0) = (v_ >> 3); }
    R(0) = R(6) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(3) = R(28);
    BL(0x80A17810u, abs_802DE514);
    NV_R(30, R(3));
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    BL(0x80A1781Cu, abs_802DE514);
    if (CMPS(R(3), R(30)) >= 0) {
        st16(base, (R(31) + AC_ANGLE_Y), R(28));
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x80A178BCu, hle_fn_3_73DE0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(29) + 244);
                R(3) = R(31) + 1412;
                BL(0x80A178D4u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
                R(0) = 1;
                gm_set_u32(R(30) + 1044, R(0));
                R(3) = 0;
                R(0) = 3;
                gm_set_u32(R(31) + 1676, R(3));
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            R(3) = 0;
            R(0) = 3;
            gm_set_u32(R(31) + 1856, R(3));
            gm_set_u32(R(31) + 1676, R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31) + 1412;
            BL(0x80A17918u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, R(29) + 256);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EN_SID_ATTACKED;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A17944u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    LFS(1, R(29) + 232);
    R(3) = R(31) + 1412;
    BL(0x80A17854u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(31) + 1676);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x80A17870u, hle_fn_3_73E30);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 0);
        R(4) = 1;
        gm_set_u32(R(3) + 1040, R(0));
        R(0) = 2;
        R(3) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1856, R(3));
        gm_set_u32(R(31) + 1676, R(4));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(3) = 0;
    R(0) = 3;
    gm_set_u32(R(31) + 1856, R(3));
    gm_set_u32(R(31) + 1676, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A17970: daEnHimanBros_c::initializeState_AttackEd (its StateID's, sinit) */
static void en_initializeState_AttackEd(GM_CTX) {
    return;
}

/* 0x80A17980: daEnHimanBros_c::finalizeState_AttackEd (its StateID's, sinit) */
static void en_finalizeState_AttackEd(GM_CTX) {
    return;
}

/* 0x80A17990: daEnHimanBros_c::executeState_AttackEd (its StateID's, sinit) */
static void en_executeState_AttackEd(GM_CTX) {
    I2_FN(0x80A17990u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A179BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    NV_R(31, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(4) = 0x80430000u;
        R(0) = (int16_t)ld16(base, (D_8042C1A4));
        R(3) = R(3) - 512;
        st16(base, (R(30) + AC_ANGLE_Y), R(3));
        R(3) = (int16_t)R(3);
        R(4) = (int16_t)ld16(base, (R(4) - 15964));
        if (CMPS(R(3), R(0)) > 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            st16(base, (R(30) + AC_ANGLE_Y), R(4));
            NV_R(31, 1);
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = D_8042C1A4;
        R(4) = R(4) + 512;
        R(3) = (int16_t)ld16(base, (R(3) + 2));
        R(0) = (int16_t)R(4);
        st16(base, (R(30) + AC_ANGLE_Y), R(4));
        if (CMPS(R(0), R(3)) >= 0) {
            st16(base, (R(30) + AC_ANGLE_Y), R(3));
            NV_R(31, 1);
        }
    }
    R(3) = R(30) + 1412;
    BL(0x80A17A30u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_WALK;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A17A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A17A80: daEnHimanBros_c::initializeState_Jump_St (its StateID's, sinit) */
static void en_initializeState_Jump_St(GM_CTX) {
    I2_FN(0x80A17A80u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(5) = 0x80AD0000u;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 2464); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = EN_DATA_E510;
    R(5) = 1;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(31, R(3));
    FS(1, F(0) - F(1));
    BL(0x80A17AC8u, hle_fn_3_74480);
    R(3) = 0x80AD0000u;
    LFS(0, F_0);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
}

/* 0x80A17AF0: daEnHimanBros_c::finalizeState_Jump_St (its StateID's, sinit) */
static void en_finalizeState_Jump_St(GM_CTX) {
    return;
}

/* 0x80A17B00: daEnHimanBros_c::executeState_Jump_St (its StateID's, sinit) */
static void en_executeState_Jump_St(GM_CTX) {
    I2_FN(0x80A17B00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A17B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, F_11);
    BL(0x80A17B38u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A17B48u, hle_fn_3_743E0);
    }
    R(0) = gm_u32(R(31) + 1668);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1412;
        LFS(1, F_16);
        BL(0x80A17B64u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80A17B74u, hle_fn_3_73E30);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(31) + 0);
                R(0) = 1;
                gm_set_u32(R(3) + 1040, R(4));
                R(3) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1856, R(3));
                gm_set_u32(R(31) + 1676, R(0));
            }
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80A17B9Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1668);
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_QUAKE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A17BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_JUMPATTACK;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A17BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A17C00: daEnHimanBros_c::initializeState_JumpAttack (its StateID's, sinit) */
static void en_initializeState_JumpAttack(GM_CTX) {
    I2_FN(0x80A17C00u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    R(5) = EN_DATA_E490;
    NV_R(31, R(3));
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80AD0000u;
    R(6) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 2464); FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(4) = gm_u32(R(5) + R(0));
    R(5) = 1;
    FS(1, F(0) - F(1));
    BL(0x80A17C54u, hle_fn_3_74480);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, F_0);
    R(0) = 1;
    LFS(0, F_5_5);
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 1);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A17C90: daEnHimanBros_c::finalizeState_JumpAttack (its StateID's, sinit) */
static void en_finalizeState_JumpAttack(GM_CTX) {
    return;
}

/* 0x80A17CA0: daEnHimanBros_c::executeState_JumpAttack (its StateID's, sinit) */
static void en_executeState_JumpAttack(GM_CTX) {
    I2_FN(0x80A17CA0u);
    NV_R(31, R(3));
    NV_R(29, EN_RO_08A8);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A17CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A17CE4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A17CECu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    NV_R(28, 0);
    BL(0x80A17CF8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 128);
        NV_R(28, 1);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            return;
        }
    }
    if (!skip_3) {
        R(0) = gm_u8(R(31) + 840);
        R(4) = D_8042C1A8;
        R(3) = R(29) + 108;
        R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(0) = (int16_t)ld16(base, (R(4) + R(5)));
        NV_R(28, (int16_t)ld16(base, (R(3) + R(5))));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7u) != 0; R(0) = (v_ >> 3); }
        R(0) = R(6) + R(0);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(3) = R(28);
        BL(0x80A17D58u, abs_802DE514);
        NV_R(30, R(3));
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        BL(0x80A17D64u, abs_802DE514);
        if (CMPS(R(3), R(30)) >= 0) {
            st16(base, (R(31) + AC_ANGLE_Y), R(28));
        }
        R(3) = R(31);
        BL(0x80A17D78u, hle_fn_3_73DE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(29) + 268);
            R(3) = R(31) + 1412;
            BL(0x80A17D90u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = 1;
            gm_set_u32(R(30) + 1044, R(0));
            R(3) = 0;
            R(0) = 2;
            gm_set_u32(R(31) + 1676, R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1676, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(4) = 0x80430000u;
        R(0) = (int16_t)ld16(base, (D_8042C1A4));
        R(3) = R(3) - 512;
        st16(base, (R(31) + AC_ANGLE_Y), R(3));
        R(3) = (int16_t)R(3);
        R(4) = (int16_t)ld16(base, (R(4) - 15964));
        if (CMPS(R(3), R(0)) > 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            st16(base, (R(31) + AC_ANGLE_Y), R(4));
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(3) = D_8042C1A4;
        R(4) = R(4) + 512;
        R(3) = (int16_t)ld16(base, (R(3) + 2));
        R(0) = (int16_t)R(4);
        st16(base, (R(31) + AC_ANGLE_Y), R(4));
        if (CMPS(R(0), R(3)) >= 0) {
            st16(base, (R(31) + AC_ANGLE_Y), R(3));
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_JUMPATTACK_ED;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A17E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A17E70: daEnHimanBros_c::initializeState_JumpAttack_Ed (its StateID's, sinit) */
static void en_initializeState_JumpAttack_Ed(GM_CTX) {
    I2_FN(0x80A17E70u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 0x80AD0000u;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 2464); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = EN_DATA_E518;
    R(5) = 1;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(31, R(3));
    FS(1, F(0) - F(1));
    BL(0x80A17EB8u, hle_fn_3_74480);
    R(3) = 0x80AD0000u;
    LFS(0, F_0);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
}

/* 0x80A17EE0: daEnHimanBros_c::finalizeState_JumpAttack_Ed (its StateID's, sinit) */
static void en_finalizeState_JumpAttack_Ed(GM_CTX) {
    return;
}

/* 0x80A17EF0: daEnHimanBros_c::executeState_JumpAttack_Ed (its StateID's, sinit) */
static void en_executeState_JumpAttack_Ed(GM_CTX) {
    I2_FN(0x80A17EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_08A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A17F24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 272);
    R(3) = R(30) + 1412;
    BL(0x80A17F30u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 216);
        STFS(sp + 20, 1);
        R(3) = EN_DATA_E500;
        LFS(0, R(31) + 208);
        R(5) = sp + 8;
        STFS(sp + 24, 1);
        R(7) = sp + 20;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 28, 1);
        LFS(2, R(30) + AC_POS_Y);
        LFS(1, R(30) + 1712);
        STFS(sp + 8, 1);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        BL(0x80A17F7Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(3) = R(30) + 1412;
    BL(0x80A17F84u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_WALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A17FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A17FC0: daEnHimanBros_c::initializeState_Quake (its StateID's, sinit) */
static void en_initializeState_Quake(GM_CTX) {
    I2_FN(0x80A17FC0u);
    R(5) = 1;
    R(4) = EN_DATA_E520;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0);
    NV_R(30, R(3));
    BL(0x80A17FF0u, hle_fn_3_74480);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + 2344);
    LFS(0, F_5_75);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A18030: daEnHimanBros_c::finalizeState_Quake (its StateID's, sinit) */
static void en_finalizeState_Quake(GM_CTX) {
    return;
}

/* 0x80A18040: daEnHimanBros_c::executeState_Quake (its StateID's, sinit) */
static void en_executeState_Quake(GM_CTX) {
    I2_FN(0x80A18040u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A1806Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A18074u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A1807Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    NV_R(31, 0);
    BL(0x80A18088u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        NV_R(31, 1);
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EN_SID_QUAKE_ED;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1816Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    if (CMPS(R(31), 0) == 0) {
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, F_0);
    R(3) = R(30);
    R(4) = EN_DATA_E52C;
    R(5) = 0;
    BL(0x80A180DCu, hle_fn_3_74480);
    R(3) = R(30);
    BL(0x80A180E4u, hle_fn_3_743E0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x80A180F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 494;
    R(6) = 0;
    BL(0x80A1810Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 24568);
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A18128u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
    R(3) = R(30);
    BL(0x80A18130u, hle_fn_3_73FB0);
    R(3) = 60;
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A18190: daEnHimanBros_c::initializeState_Quake_Ed (its StateID's, sinit) */
static void en_initializeState_Quake_Ed(GM_CTX) {
    I2_FN(0x80A18190u);
    R(5) = 1;
    R(4) = EN_DATA_E540;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0);
    NV_R(30, R(3));
    BL(0x80A181C0u, hle_fn_3_74480);
    LFS(0, R(31) + 2344);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A181F0: daEnHimanBros_c::finalizeState_Quake_Ed (its StateID's, sinit) */
static void en_finalizeState_Quake_Ed(GM_CTX) {
    return;
}

/* 0x80A18200: daEnHimanBros_c::executeState_Quake_Ed (its StateID's, sinit) */
static void en_executeState_Quake_Ed(GM_CTX) {
    I2_FN(0x80A18200u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A18228u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x80A18230u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_WALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A18254u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A18270: daEnHimanBros_c::initializeState_DieFumi (vtable 0x80AEE558 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A18270u);
    R(5) = 0x80AD0000u;
    R(4) = EN_DATA_E550;
    LFS(1, F_0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A1829Cu, hle_fn_3_74480);
    R(0) = 12743;
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    R(3) = R(31);
    BL(0x80A182ACu, dieFumi_Begin__5dEn_cFv_800A1470);
}

/* 0x80A182C0: daEnHimanBros_c::finalizeState_DieFumi (vtable 0x80AEE558 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A182D0: daEnHimanBros_c::executeState_DieFumi (vtable 0x80AEE558 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A182D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A182F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A18300u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x80A18320: daEnHimanBros_c::initializeState_DieFall (vtable 0x80AEE558 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A18320u);
    R(5) = 0x80AD0000u;
    R(4) = EN_DATA_E550;
    LFS(1, F_0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A1834Cu, hle_fn_3_74480);
    R(3) = R(31);
    BL(0x80A18354u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A18370: daEnHimanBros_c::finalizeState_DieFall (vtable 0x80AEE558 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A18380: daEnHimanBros_c::executeState_DieFall (vtable 0x80AEE558 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A18380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A183A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A183B0u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80A183D0: daEnHimanBros_c::finalUpdate (vtable 0x80AEE558 + 0x5C) */
static void en_finalUpdate(GM_CTX) {
    I2_FN(0x80A183D0u);
    NV_R(31, R(3));
    BL(0x80A183E8u, hle_fn_3_736C0);
    R(3) = R(31);
    BL(0x80A183F0u, hle_fn_3_738D0);
    R(3) = R(31);
    BL(0x80A183F8u, hle_fn_3_73960);
}

/* 0x80A18410: daEnHimanBros_c::reviveCc (vtable 0x80AEE558 + 0x9C) */
static void en_reviveCc(GM_CTX) {
    I2_FN(0x80A18410u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A1842Cu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1496;
    BL(0x80A18434u, hle_ActivePhysics_AddToList);
}

/* 0x80A18450: daEnHimanBros_c::dtor (vtable 0x80AEE558 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x80A18450u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1496;
        BL(0x80A18480u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A18490u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A1849Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A184A8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A184B4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A184C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A184E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x80A184E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(29, EN_PROFILE);
    R(3) = R(29) + 936;
    NV_R(26, gm_u32(R(29) + 936));
    R(6) = R(29) + 948;
    R(5) = R(29) + 960;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EN_BSS_5AB8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1336;
    R(10) = gm_u32(R(29) + 948);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 960);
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
    BL(0x80A18564u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 392));
    NV_R(31, EN_DATA_EB34);
    R(12) = gm_u32(sp + 396);
    NV_R(30, 0x80A20000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(30) - 29328;
    R(10) = gm_u32(sp + 380);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x80A185CCu, __register_global_object_809A2E40);
    R(3) = R(29) + 972;
    R(6) = R(29) + 984;
    R(5) = R(29) + 996;
    NV_R(26, gm_u32(R(29) + 972));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 984);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 996);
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
    BL(0x80A1862Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x80A18688u, __register_global_object_809A2E40);
    R(3) = R(29) + 1008;
    R(6) = R(29) + 1020;
    R(5) = R(29) + 1032;
    NV_R(26, gm_u32(R(29) + 1008));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1404;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1020);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1032);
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
    BL(0x80A186E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x80A18744u, __register_global_object_809A2E40);
    R(3) = R(29) + 1044;
    R(6) = R(29) + 1056;
    R(5) = R(29) + 1068;
    NV_R(26, gm_u32(R(29) + 1044));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1056);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1068);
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
    BL(0x80A187A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80A18800u, __register_global_object_809A2E40);
    R(3) = R(29) + 1080;
    R(6) = R(29) + 1092;
    R(5) = R(29) + 1104;
    NV_R(26, gm_u32(R(29) + 1080));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1476;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1092);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1104);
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
    BL(0x80A18860u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x80A188BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1116;
    R(6) = R(29) + 1128;
    R(5) = R(29) + 1140;
    NV_R(26, gm_u32(R(29) + 1116));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1128);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1140);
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
    BL(0x80A1891Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A18978u, __register_global_object_809A2E40);
    R(3) = R(29) + 1152;
    R(6) = R(29) + 1164;
    R(5) = R(29) + 1176;
    NV_R(26, gm_u32(R(29) + 1152));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1548;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1164);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1176);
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
    BL(0x80A189D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A18A34u, __register_global_object_809A2E40);
    R(3) = R(29) + 1188;
    R(6) = R(29) + 1200;
    R(5) = R(29) + 1212;
    NV_R(26, gm_u32(R(29) + 1188));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1584;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1200);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1212);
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
    BL(0x80A18A94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A18AF0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1224;
    R(6) = R(29) + 1236;
    R(5) = R(29) + 1248;
    NV_R(26, gm_u32(R(29) + 1224));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1236);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1248);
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
    BL(0x80A18B50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 29328;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 528, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A18BACu, __register_global_object_809A2E40);
    R(5) = R(29) + 1260;
    R(4) = R(29) + 1272;
    R(3) = R(29) + 1284;
    R(11) = gm_u32(R(29) + 1260);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1648);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1272);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1284);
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
    BL(0x80A18C08u, hle_fn_3_76070);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80A18C18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EN_DATA_EB00);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A20000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 29232;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 576;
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
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A18C84u, __register_global_object_809A2E40);
    R(5) = R(29) + 1296;
    R(4) = R(29) + 1308;
    R(3) = R(29) + 1320;
    R(11) = gm_u32(R(29) + 1296);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1684);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1308);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1320);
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
    BL(0x80A18CE0u, hle_fn_3_76060);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80A18CF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 29232;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 640;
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
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A18D50u, __register_global_object_809A2E40);
    R(11) = sp + 432;
}

/* 0x80A18E30: not read further (by use): no calls */
static void en_18e30(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A18E40: not read further (by use): no calls */
static void en_18e40(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x80A19130: the profile's build (EN_HNSWICH): new daEnHnswich_c, its constructor inlined (the vtable 0x80AEED70) */
static void enh_build(GM_CTX) {
    I2_FN(0x80A19130u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A19154u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A19164u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A19178u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A19188u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19194u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A191BCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A191E0u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A191FCu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A19210u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A19240: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AEEFF0) (by use) */
static void enh_stateIfEFF0_dtor(GM_CTX) {
    I2_FN(0x80A19240u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A19270u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A19280u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A192A0: the profile's build (EN_PSWICH): new daEnHnswich_c, as 0x80A19130's (the same code) */
static void enh_build_pswich(GM_CTX) {
    I2_FN(0x80A192A0u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A192C4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A192D4u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A192E8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A192F8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19304u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A1932Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A19350u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A1936Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A19380u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A193B0: the profile's build (EN_QSWICH): new daEnHnswich_c, as 0x80A19130's (the same code) */
static void enh_build_qswich(GM_CTX) {
    I2_FN(0x80A193B0u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A193D4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A193E4u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A193F8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A19408u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19414u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A1943Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A19460u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A1947Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A19490u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A194C0: the profile's build (EN_BIG_HNSWICH): new daEnHnswich_c, as 0x80A19130's (the same code) */
static void enh_build_hnswich(GM_CTX) {
    I2_FN(0x80A194C0u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A194E4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A194F4u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A19508u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A19518u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19524u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A1954Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A19570u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A1958Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A195A0u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A195D0: the profile's build (EN_BOSS_KOOPA_SWITCH): new daEnHnswich_c, as 0x80A19130's (the same code) */
static void enh_build_switch_95d0(GM_CTX) {
    I2_FN(0x80A195D0u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A195F4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A19604u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A19618u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A19628u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19634u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A1965Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A19680u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A1969Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A196B0u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A196E0: the profile's build (EN_BOSS_KOOPA_BIG_SWITCH): new daEnHnswich_c, as 0x80A19130's (the same code) */
static void enh_build_switch_96e0(GM_CTX) {
    I2_FN(0x80A196E0u);
    gptr sp = gm_frame_sp;
    R(3) = 2224;
    BL(0x80A19704u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A19714u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A19728u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A19738u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A19744u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A1976Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A19790u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1556);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1552, R(30));
        BL(0x80A197ACu, hle___ct__Q23EGG6EffectFv);
        R(3) = R(29) + 1876;
        R(4) = ENH_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A197C0u, hle___ct__9dBg_ctr_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A197F0: daEnHnswich_c::create (vtable 0x80AEED70 + 0x8) */
static void enh_create(GM_CTX) {
    I2_FN(0x80A197F0u);
    R(4) = 0x80430000u;
    NV_R(31, ENH_RO_09C8);
    NV_R(28, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    NV_R(30, gm_u32(SCSTAGE_P));
    R(4) = 0;
    cr_cmp_u(ctx, 0, R(0), 0x49u);
    gm_set_u32(R(3) + 2188, R(4));
    gm_set_u32(R(3) + 2180, R(4));
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2188, R(0));
        gm_set_u32(R(3) + 2180, R(0));
        skip_5 = 1;
    }
    if (!skip_5) {
        if (CMPU(R(0), 0x4Au) == 0) {
            R(0) = 2;
            gm_set_u32(R(3) + 2188, R(0));
            gm_set_u32(R(3) + 2180, R(0));
            skip_5 = 1;
        }
        if (!skip_5) {
            if (CMPU(R(0), 0x4Bu) == 0) {
                R(0) = 3;
                gm_set_u32(R(3) + 2188, R(0));
                gm_set_u32(R(3) + 2180, R(4));
                skip_5 = 1;
            }
            if (!skip_5) {
                if (CMPU(R(0), 0x4Cu) == 0) {
                    R(0) = 4;
                    gm_set_u32(R(3) + 2188, R(0));
                    gm_set_u32(R(3) + 2180, R(4));
                }
            }
        }
    }
    R(3) = R(28);
    BL(0x80A19894u, hle_fn_3_770E0);
    R(8) = gm_u32(R(28) + FB_PARAM);
    R(3) = 2;
    LFS(2, R(28) + AC_POS_X);
    LFS(1, R(28) + AC_POS_Y);
    R(0) = rotl32(R(8), 2) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(28) + AC_POS_Z);
    STFS(R(28) + 2116, 2);
    STFS(R(28) + 2120, 1);
    STFS(R(28) + 2124, 0);
    gm_set_u32(R(28) + 2148, R(3));
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = DINFO_C_M_STARTGAMEINFO;
        R(4) = gm_u32(R(4) - 24120);
        R(0) = gm_u32(R(3) + 8);
        R(3) = gm_u8(R(4) + 4620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
        R(0) = gm_u8(R(4) + 4621);
        if (CR_BIT(ctx, 2)) {
            if (CMPU(R(3), 0x5u) == 0) {
                if (CMPU(R(0), 0x5u) == 0) {
                    skip_6 = 1;
                }
            }
        }
        if (!skip_6) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24708);
            R(0) = gm_u32(R(3) + 2804);
            if (CMPS(R(0), 0) < 0) {
                R(3) = 2;
                return;
            }
        }
    }
    R(0) = R(8) & 0xFu;
    gm_set_u32(R(28) + 2164, R(0));
    if (CMPU(R(0), 0x2u) >= 0) {
        R(0) = 1;
        gm_set_u32(R(28) + 2164, R(0));
    }
    R(9) = gm_u32(R(28) + 2180);
    R(7) = rotl32(R(8), 24) & 0xFu;
    R(6) = rotl32(R(8), 20) & 0xFu;
    R(5) = rotl32(R(8), 4) & 0x1u;
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    R(3) = rotl32(R(8), 16) & 0xFu;
    R(0) = rotl32(R(8), 1) & 0x1u;
    R(4) = 54;
    gm_set_u32(R(28) + 2168, R(7));
    R(7) = rotl32(R(8), 28) & 0xFu;
    NV_R(29, rotl32(R(8), 12) & 0xFu);
    gm_set_u32(R(28) + 2176, R(6));
    gm_set_u32(R(28) + 2184, R(5));
    gm_set_u32(R(28) + 2172, R(4));
    st16(base, (R(28) + 2160), R(3));
    gm_set_u32(R(28) + 2156, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(8), 8) & 0x7u;
        gm_set_u32(R(28) + 2192, R(0));
    } else {
        if (CMPU(R(9), 0x2u) == 0) {
            R(0) = rotl32(R(8), 8) & 0x7u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 3;
                gm_set_u32(R(28) + 2180, R(0));
            }
        }
    }
    R(0) = ld16(base, (R(28) + 2160));
    LFS(1, R(31) + 136);
    LFS(0, R(31) + 140);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(28) + 800, 1);
    STFS(R(28) + 804, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 2164);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(28) + AC_POS_Y);
            LFS(0, R(31) + 144);
            FS(0, F(1) + F(0));
            STFS(R(28) + AC_POS_Y, 0);
        } else {
            LFS(1, R(28) + AC_POS_Y);
            R(0) = -32768;
            LFS(0, R(31) + 144);
            st16(base, (R(28) + AC_ANGLE_Z), R(0));
            FS(0, F(1) - F(0));
            STFS(R(28) + AC_POS_Y, 0);
        }
        LFS(0, R(31) + 148);
        STFS(R(28) + 792, 0);
        STFS(R(28) + 796, 0);
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(28) + 2172, R(0));
    }
    if (CMPS(R(7), 0) != 0) {
        LFS(1, R(28) + AC_POS_X);
        LFS(0, R(31) + 140);
        FS(0, F(1) + F(0));
        STFS(R(28) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(28) + 2168);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u8(R(30) + 4622);
        R(3) = gm_u32(R(3) - 24784);
        LFS(1, R(28) + 2116);
        LFS(2, R(28) + 2120);
        BL(0x80A19A3Cu, RestoreObjectState_800B0FD0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = 2;
            R(4) = gm_u32(R(4) - 25324);
            R(0) = gm_u8(R(4) + 0);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
            return;
        }
    }
    R(0) = gm_u32(R(28) + 2180);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_7 = 1;
    }
    int skip_8 = 0;
    if (!skip_7) {
        if (CMPS(R(29), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(28) + 2140, R(0));
            skip_8 = 1;
        }
        if (!skip_8) {
            R(0) = 1;
            gm_set_u32(R(28) + 2140, R(0));
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        R(0) = 0;
        gm_set_u32(R(28) + 2140, R(0));
    }
    R(0) = ld16(base, (R(28) + 2160));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(28) + 2164);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(1, R(28) + AC_POS_X);
            R(0) = -32768;
            LFS(2, R(31) + 152);
            LFS(0, R(28) + AC_POS_Y);
            FS(1, F(1) - F(2));
            st16(base, (R(28) + AC_ANGLE_Z), R(0));
            FS(0, F(0) + F(2));
            STFS(R(28) + AC_POS_X, 1);
            STFS(R(28) + AC_POS_Y, 0);
        } else {
            LFS(1, R(28) + AC_POS_Y);
            LFS(0, R(31) + 152);
            FS(0, F(1) - F(0));
            STFS(R(28) + AC_POS_Y, 0);
        }
    }
    R(3) = D_80429D18;
    R(3) = gm_u8(R(3) + 1);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(28) + 2206), R(0));
    } else {
        R(0) = 0;
        st16(base, (R(28) + 2206), R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u8(R(3) - 25320);
    if (CMPS(R(3), 0) != 0) {
        R(5) = R(3) - 1;
        R(4) = 1;
        R(3) = 0;
        BL(0x80A19B2Cu, hle___shl2i);
        R(6) = 0x80430000u;
        R(7) = ~(R(4) | R(4));
        R(4) = R(6) - 25312;
        R(0) = gm_u32(D_80429D20);
        R(5) = gm_u32(R(4) + 4);
        R(3) = ~(R(3) | R(3));
        R(0) = R(0) & R(3);
        gm_set_u32(D_80429D20, R(0));
        R(0) = R(5) & R(7);
        gm_set_u32(R(4) + 4, R(0));
    }
    R(3) = R(28);
    BL(0x80A19B5Cu, hle_fn_3_77960);
    R(3) = R(28) + 1876;
    BL(0x80A19B64u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(28);
    BL(0x80A19B6Cu, hle_fn_3_77B40);
    R(0) = -1;
    gm_set_u8(R(28) + 2216, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80A19BA0: daEnHnswich_c::execute (vtable 0x80AEED70 + 0x20) */
static void enh_execute(GM_CTX) {
    I2_FN(0x80A19BA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 1);
    R(0) = gm_u8(R(3) + 852);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1876;
        BL(0x80A19BD0u, hle_release__9dBg_ctr_cFv);
        R(5) = gm_u8(R(31) + 852);
        R(4) = 1;
        R(3) = 0;
        R(5) = R(5) - 1;
        BL(0x80A19BE4u, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24456);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) & R(3);
        R(3) = R(5) & R(4);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
            gm_set_u8(R(31) + AC_VISIBLE, (uint8_t)R(30));
        } else {
            R(0) = 1;
            gm_set_u8(R(31) + AC_VISIBLE, (uint8_t)R(0));
            R(3) = R(31) + 1876;
            BL(0x80A19C20u, hle_entry__9dBg_ctr_cFv);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A19C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1876;
        BL(0x80A19C44u, hle_calc__9dBg_ctr_cFv);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A19C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENH_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A19C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2222);
        if (CMPS(R(0), 0) == 0) {
            R(0) = ld16(base, (R(31) + 2160));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A19CA4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            }
        } else {
            R(3) = R(31);
            BL(0x80A19CB0u, hle_GetObjectParent);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(3) + 2272);
                STFS(R(31) + AC_POS_X, 0);
                LFS(0, R(3) + 2276);
                STFS(R(31) + AC_POS_Y, 0);
                LFS(0, R(3) + 2280);
                STFS(R(31) + AC_POS_Z, 0);
                LFS(0, R(3) + 2296);
                STFS(R(31) + AC_SCALE_X, 0);
                STFS(R(31) + AC_SCALE_Y, 0);
                STFS(R(31) + AC_SCALE_Z, 0);
            }
        }
    }
    R(0) = -1;
    R(4) = 0;
    st16(base, (R(31) + 2208), R(4));
    R(3) = R(31);
    gm_set_u8(R(31) + 2215, (uint8_t)R(0));
    gm_set_u8(R(31) + 2217, (uint8_t)R(0));
    gm_set_u8(R(31) + 2218, (uint8_t)R(0));
    gm_set_u8(R(31) + 2219, (uint8_t)R(0));
    gm_set_u8(R(31) + 2220, (uint8_t)R(0));
    st16(base, (R(31) + 2204), R(4));
    BL(0x80A19D0Cu, hle_fn_3_77F10);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A19D30: daEnHnswich_c::draw (vtable 0x80AEED70 + 0x2C) */
static void enh_draw(GM_CTX) {
    I2_FN(0x80A19D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENH_RO_09C8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2221);
    if (CMPS(R(0), 0) == 0) {
        LFS(3, R(3) + 180);
        LFS(2, R(3) + 176);
        LFS(1, R(3) + 172);
        R(3) = R(3) + 124;
        BL(0x80A19D70u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = R(30) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A19D84u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, (R(30) + AC_ANGLE_X));
        R(3) = R(30) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A19D98u, hle_applyRotationX__4mMtxFPs);
        LFS(1, R(31) + 136);
        R(3) = sp + 72;
        LFS(2, R(31) + 140);
        FU(3) = FU(1);
        BL(0x80A19DACu, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 72;
        R(5) = R(3);
        BL(0x80A19DBCu, PSMTXConcat_801C0540);
        R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
        R(3) = R(30) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A19DD0u, hle_applyRotationZ__4mMtxFPs);
        LFS(1, R(31) + 136);
        R(3) = sp + 24;
        LFS(2, R(31) + 156);
        FU(3) = FU(1);
        BL(0x80A19DE4u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 24;
        R(5) = R(3);
        BL(0x80A19DF4u, PSMTXConcat_801C0540);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 124;
        BL(0x80A19E00u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1348;
        R(4) = R(30) + AC_SCALE_X;
        BL(0x80A19E0Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1348;
        R(4) = 0;
        BL(0x80A19E18u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A19E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1348;
        R(5) = sp + 120;
        R(4) = 0;
        BL(0x80A19E3Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 164);
        LFS(1, sp + 148);
        LFS(0, sp + 132);
        STFS(R(30) + 2128, 0);
        STFS(R(30) + 2132, 1);
        STFS(R(30) + 2136, 2);
    }
    NV_R(31, gm_u32(sp + 172));
    R(3) = 1;
}

/* 0x80A19E70: daEnHnswich_c::postDraw (vtable 0x80AEED70 + 0x34) */
static void enh_postDraw(GM_CTX) {
    afterDraw__13dStageActor_cFi_800645E0(ctx, base); return;
}

/* 0x80A19E80: daEnHnswich_c::doDelete (vtable 0x80AEED70 + 0x14) */
static void enh_doDelete(GM_CTX) {
    I2_FN(0x80A19E80u);
    R(3) = R(3) + 1876;
    BL(0x80A19E94u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A19EB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 2188 (by use) */
static void enh_createModel_9eb0(GM_CTX) {
    I2_FN(0x80A19EB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(29, R(3));
    NV_R(30, ENH_PROFILE);
    NV_R(31, ENH_RO_09C8);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80A19EF4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(29) + 2188);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(30) + 96;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(30) + 160;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x80A19F1Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 2188);
    R(4) = R(30) + 224;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A19F38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(29) + 2188);
    R(5) = R(31) + 160;
    NV_R(26, R(3));
    R(4) = sp + 32;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 32, R(3));
    R(6) = gm_u32(R(5) + R(0));
    R(3) = R(29) + 1348;
    R(5) = R(29) + 1316;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A19F68u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A19F70u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 2188);
    R(4) = R(30) + 336;
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A19F88u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(27, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(26));
    R(5) = sp + 24;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A19FACu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(29) + 2188);
    if (CMPU(R(0), 0x4u) != 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + 356;
        R(4) = gm_u32(R(3) + R(0));
        R(3) = R(29) + 1344;
        BL(0x80A19FCCu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(28, R(3));
        R(3) = R(29) + 1468;
        R(4) = sp + 20;
        gm_set_u32(sp + 20, R(26));
        R(5) = sp + 16;
        R(6) = R(29) + 1316;
        R(7) = 0;
        R(8) = 1;
        BL(0x80A19FF4u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        gm_set_u32(sp + 44, R(28));
        R(3) = R(29) + 1468;
        R(4) = R(29) + 1348;
        R(5) = sp + 44;
        R(6) = 0;
        R(7) = 1;
        BL(0x80A1A010u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        LFS(1, R(31) + 152);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1468;
        BL(0x80A1A020u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
    R(0) = gm_u32(R(29) + 2188);
    if (CMPU(R(0), 0x4u) == 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + 252;
        R(4) = gm_u32(R(3) + R(0));
        R(3) = R(29) + 1344;
        BL(0x80A1A040u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(30, R(3));
        R(3) = R(29) + 1512;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(26));
        R(5) = sp + 8;
        R(6) = R(29) + 1316;
        R(7) = 0;
        R(8) = 1;
        BL(0x80A1A068u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1512;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1A080u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(sp + 40, R(30));
        R(3) = R(29) + 1512;
        R(4) = R(29) + 1348;
        R(5) = sp + 40;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A1A09Cu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        LFS(1, R(31) + 136);
        R(3) = R(29) + 1512;
        R(4) = 0;
        BL(0x80A1A0ACu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    }
    R(3) = R(29) + 1316;
    BL(0x80A1A0B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    gm_set_u32(sp + 36, R(27));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 36;
    R(6) = 1;
    BL(0x80A1A0CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 152);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x80A1A0DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(11) = sp + 80;
}

/* 0x80A1A100: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii; fields + 2188 (by use) */
static void enh_setAnim_a100(GM_CTX) {
    I2_FN(0x80A1A100u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, ENH_PROFILE);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 2188);
        R(4) = R(31) + 336;
        R(3) = R(3) + 1344;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x80A1A148u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    } else {
        R(0) = gm_u32(R(29) + 2188);
        R(4) = R(31) + 428;
        R(3) = R(3) + 1344;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x80A1A164u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    }
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80A1A17Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_A60);
    R(4) = R(29) + 1412;
    BL(0x80A1A190u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 2188);
    if (CMPU(R(0), 0x4u) != 0) {
        if (CMPS(R(30), 0) == 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + 356;
            R(4) = gm_u32(R(3) + R(0));
            R(3) = R(29) + 1344;
            BL(0x80A1A1B8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        } else {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + 448;
            R(4) = gm_u32(R(3) + R(0));
            R(3) = R(29) + 1344;
            BL(0x80A1A1D0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        }
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1468;
        R(4) = R(29) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 1;
        BL(0x80A1A1ECu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1348;
        LFS(1, F_1_A60);
        R(4) = R(29) + 1468;
        BL(0x80A1A200u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        gm_set_u32(R(29) + 2144, R(30));
    }
}

/* 0x80A1A220: not read further (by use): calls HurtMarioBecauseOfBeingSquashed; fields + 916, + 2164, + 2208 */
static void enh_1a220(GM_CTX) {
    I2_FN(0x80A1A220u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1A26Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(0) = (int8_t)R(31);
    if (CMPS(R(0), -1) == 0) {
        NV_R(31, 0);
    }
    R(0) = gm_u8(R(29) + 908);
    NV_R(30, 0);
    if (CMPU(R(0), 0x2u) == 0) {
        NV_R(30, 1);
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1A2A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(28) + 2214, (uint8_t)R(0));
    } else {
        gm_set_u8(R(28) + 2214, (uint8_t)R(31));
    }
    R(0) = (int8_t)R(31);
    gm_set_u8(R(28) + 2215, (uint8_t)R(31));
    R(4) = R(28) + R(0);
    R(3) = 1;
    gm_set_u8(R(4) + 2217, (uint8_t)R(30));
    R(0) = gm_u32(R(28) + 2164);
    st16(base, (R(28) + 2208), R(3));
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 916;
        LFS(0, F_M2);
        STFS(R(29) + 236, 0);
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1A304u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = ENH_SID_PUSHWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1A31Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = R(28);
            R(5) = 2;
            BL(0x80A1A33Cu, hle_HurtMarioBecauseOfBeingSquashed);
        }
    }
}

/* 0x80A1A360: not read further (by use): no calls; fields + 2164, + 2208 */
static void enh_1a360(GM_CTX) {
    I2_FN(0x80A1A360u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1A3ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 908);
    NV_R(30, 0);
    NV_R(31, gm_u8(R(3) + 0));
    if (CMPU(R(0), 0x2u) == 0) {
        NV_R(30, 1);
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1A3D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(28) + 2214, (uint8_t)R(0));
    } else {
        gm_set_u8(R(28) + 2214, (uint8_t)R(31));
    }
    R(0) = (int8_t)R(31);
    gm_set_u8(R(28) + 2215, (uint8_t)R(31));
    R(4) = R(28) + R(0);
    R(3) = 1;
    gm_set_u8(R(4) + 2217, (uint8_t)R(30));
    R(0) = gm_u32(R(28) + 2164);
    st16(base, (R(28) + 2208), R(3));
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_M2);
        STFS(R(29) + 236, 0);
    }
}

/* 0x80A1A440: not read further (by use): no calls; fields + 4 */
static void enh_1a440(GM_CTX) {
    I2_FN(0x80A1A440u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = 0x80AD0000u;
                LFS(0, F_2);
                STFS(R(31) + 236, 0);
            }
            return;
        }
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1A484u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(30) + R(0);
    R(0) = ld16(base, (R(4) + 2196));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u32(R(30) + 2164);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 1;
        R(3) = 0x80AD0000u;
        st16(base, (R(4) + 2196), R(0));
        LFS(0, F_M3);
        STFS(R(31) + 236, 0);
        return;
    }
    R(0) = 1;
    st16(base, (R(4) + 2196), R(0));
    st16(base, (R(30) + 2204), R(0));
}

/* 0x80A1A500: not read further (by use): calls getPlayer__9daPyMng_cFi, getYoshi__9daPyMng_cFi */
static void enh_1a500(GM_CTX) {
    I2_FN(0x80A1A500u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, 0);
    NV_R(29, R(27));
    NV_R(30, 0x80AD0000u);
    NV_R(31, 0x80AD0000u);
    for (;;) {
        R(3) = R(27) + R(28);
        R(0) = gm_u8(R(3) + 2217);
        R(3) = (int8_t)R(0);
        if (CMPS(R(3), -1) != 0) {
            R(0) = ld16(base, (R(29) + 2196));
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(28);
                    BL(0x80A1A558u, hle_getPlayer__9daPyMng_cFi);
                } else {
                    R(3) = R(28);
                    BL(0x80A1A564u, hle_getYoshi__9daPyMng_cFi);
                }
                R(12) = gm_u32(R(3) + 96);
                R(4) = 1;
                LFS(1, R(30) + 2696);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 1020);
                R(6) = 0;
                LFS(2, R(31) + 2640);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1A588u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 2);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A1A5B0: daEnHnswich_c::block_hit_init (vtable 0x80AEED70 + 0x64) */
static void enh_block_hit_init(GM_CTX) {
    R(0) = gm_u32(R(3) + 2184);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80AD0000u;
    LFS(0, F_2);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A1A5D0: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d; fields + 911, + 2188 */
static void enh_1a5d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 2188);
    R(4) = ENH_RO_09C8;
    if (CMPU(R(0), 0x4u) == 0) {
        LFS(3, R(4) + 196);
        LFS(2, R(4) + 200);
        LFS(1, R(4) + 204);
        LFS(0, R(4) + 136);
        STFS(R(3) + 1832, 3);
        STFS(R(3) + 1840, 2);
        STFS(R(3) + 1836, 1);
        STFS(R(3) + 1844, 0);
    } else {
        LFS(3, R(4) + 156);
        LFS(2, R(4) + 140);
        LFS(1, R(4) + 144);
        LFS(0, R(4) + 136);
        STFS(R(3) + 1832, 3);
        STFS(R(3) + 1840, 2);
        STFS(R(3) + 1836, 1);
        STFS(R(3) + 1844, 0);
    }
    R(7) = gm_u8(R(3) + 911);
    R(4) = R(3);
    R(5) = R(3) + 1832;
    R(8) = R(3) + 2104;
    R(6) = 3;
    R(3) = R(3) + 1876;
    hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d(ctx, base); return;
}

/* 0x80A1A650: not read further (by use): no calls; fields + 96, + 2208, + 2210, + 2215 */
static void enh_1a650(GM_CTX) {
    R(0) = ld16(base, (R(3) + 2208));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2215);
        gm_set_u8(R(3) + 2216, (uint8_t)R(0));
        R(4) = ENH_SID_PUSHRESERVE;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(0) = 0;
    st16(base, (R(3) + 2210), R(0));
}

/* 0x80A1A690: not read further (by use): no calls; fields + 96, + 2208, + 2215 */
static void enh_1a690(GM_CTX) {
    R(0) = ld16(base, (R(3) + 2208));
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 2215);
    gm_set_u8(R(3) + 2216, (uint8_t)R(0));
    R(4) = ENH_SID_PUSHON;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A1A6BC: (empty; no StateID or vtable here refers to it) (by use) */
static void enh_noop_1a6bc(GM_CTX) {
    return;
}

/* 0x80A1A6C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 2164, + 2184 */
static void enh_1a6c0(GM_CTX) {
    I2_FN(0x80A1A6C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2164);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 2184);
        if (CMPS(R(0), 0) != 0) {
            BL(0x80A1A6F0u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80A1A6F8u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80A1A700u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80AD0000u;
                LFS(0, F_0_A50);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
        }
    }
}

/* 0x80A1A730: not read further (by use): calls ActivePhysics_InitWithStruct, enh_1a5d0, entry__9dBg_ctr_cFv; fields + 1860, + 1864, + 1868, + 1872, + 2164, + 2188 */
static void enh_1a730(GM_CTX) {
    I2_FN(0x80A1A730u);
    NV_R(31, ENH_RO_09C8);
    NV_R(30, R(3));
    LFS(31, R(31) + 152);
    R(4) = R(30);
    LFS(1, R(31) + 136);
    R(5) = R(31) + 100;
    LFS(0, R(31) + 140);
    STFS(R(3) + AC_SCALE_X, 31);
    STFS(R(3) + AC_SCALE_Y, 31);
    STFS(R(3) + AC_SCALE_Z, 31);
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 1);
    R(3) = R(3) + 328;
    BL(0x80A1A78Cu, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + 2188);
    if (CMPU(R(0), 0x4u) == 0) {
        LFS(1, R(31) + 144);
        LFS(2, R(31) + 20);
        LFS(0, R(31) + 200);
        STFS(R(30) + 1860, 2);
        STFS(R(30) + 1864, 1);
        STFS(R(30) + 1868, 0);
        STFS(R(30) + 1872, 1);
    } else {
        LFS(0, R(31) + 140);
        LFS(1, R(31) + 4);
        STFS(R(30) + 1860, 1);
        STFS(R(30) + 1864, 0);
        STFS(R(30) + 1868, 0);
        STFS(R(30) + 1872, 0);
    }
    R(0) = gm_u32(R(30) + 2188);
    LFS(3, R(30) + 1860);
    LFS(2, R(30) + 1864);
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    LFS(1, R(30) + 1868);
    LFS(0, R(30) + 1872);
    STFS(R(30) + 356, 3);
    STFS(R(30) + 360, 2);
    STFS(R(30) + 364, 1);
    STFS(R(30) + 368, 0);
    STFS(R(30) + 2104, 31);
    STFS(R(30) + 2108, 31);
    STFS(R(30) + 2112, 31);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2164);
        R(4) = R(31) + 72;
        R(3) = R(31) + 80;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        R(0) = gm_u32(R(3) + R(0));
        gm_set_u32(R(30) + 1848, R(4));
        gm_set_u32(R(30) + 1852, R(0));
    } else {
        R(0) = gm_u32(R(30) + 2164);
        R(4) = R(31) + 56;
        R(3) = R(31) + 64;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        R(0) = gm_u32(R(3) + R(0));
        gm_set_u32(R(30) + 1848, R(4));
        gm_set_u32(R(30) + 1852, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1856, R(0));
    R(3) = R(30);
    BL(0x80A1A85Cu, hle_fn_3_77800);
    R(3) = R(30) + 1876;
    BL(0x80A1A864u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80A1A890: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d; fields + 911, + 2164, + 2188 */
static void enh_1a890(GM_CTX) {
    R(0) = gm_u32(R(3) + 2164);
    R(4) = ENH_RO_09C8;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_9 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_9 = 1;
    }
    int skip_10 = 0;
    if (!skip_9) {
        R(0) = gm_u32(R(3) + 2188);
        if (CMPU(R(0), 0x4u) == 0) {
            LFS(0, R(4) + 208);
            STFS(R(3) + 1836, 0);
            skip_10 = 1;
        }
        if (!skip_10) {
            LFS(0, R(4) + 212);
            STFS(R(3) + 1836, 0);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u32(R(3) + 2188);
            if (CMPU(R(0), 0x4u) == 0) {
                LFS(0, R(4) + 216);
                STFS(R(3) + 1836, 0);
            } else {
                LFS(0, R(4) + 140);
                STFS(R(3) + 1836, 0);
            }
        }
    }
    R(7) = gm_u8(R(3) + 911);
    R(4) = R(3);
    R(5) = R(3) + 1832;
    R(8) = R(3) + 2104;
    R(6) = 3;
    R(3) = R(3) + 1876;
    hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d(ctx, base); return;
}

/* 0x80A1A910: not read further (by use): calls setCurrentFrame__Q23m3d6fanm_cFf, setFrameForEntry__Q23m3d11anmTexSrt_cFfi, getEntryField28__Q23m3d11anmTexSrt_cFi, enh_1a890; fields + 96, + 2172, + 2176, + 2188 */
static void enh_1a910(GM_CTX) {
    I2_FN(0x80A1A910u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2176);
    if (CMPS(R(0), 0) == 0) {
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
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 2172);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 2;
                return;
            }
            R(0) = gm_u32(R(3) + 2188);
            if (CMPU(R(0), 0x4u) == 0) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                NV_R(30, ENH_RO_09EC);
                R(3) = R(3) + 1412;
                LFS(1, R(30) + R(0));
                BL(0x80A1A99Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                R(0) = gm_u32(R(31) + 2188);
                R(3) = R(31) + 1468;
                R(4) = 0;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(30) + R(0));
                BL(0x80A1A9B4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
            } else {
                LFS(1, R(3) + 1452);
                R(3) = R(3) + 1412;
                BL(0x80A1A9C4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                R(3) = R(31) + 1468;
                R(4) = 0;
                BL(0x80A1A9D0u, getEntryField28__Q23m3d11anmTexSrt_cFi_80167B80);
                R(3) = R(31) + 1468;
                R(4) = 0;
                BL(0x80A1A9DCu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
            }
            R(3) = R(31);
            BL(0x80A1A9E4u, hle_fn_3_77AC0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENH_SID_PUSHWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1AA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(4) = ENH_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1AA1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(4) = R(5) - 25312;
    R(0) = gm_u32(D_80429D20);
    R(5) = gm_u32(R(6) + 0);
    R(6) = gm_u32(R(6) + 4);
    R(4) = gm_u32(R(4) + 4);
    R(6) = R(6) | R(5);
    R(6) = cntlzw(R(6));
    R(6) = rotl32(R(6), 27) & 0x7FFFFFFu;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (v_ >> 31); }
    R(4) = R(6) & R(4);
    R(0) = R(5) & R(0);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2172);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 2;
            return;
        }
        R(0) = gm_u32(R(3) + 2188);
        if (CMPU(R(0), 0x4u) == 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(30, ENH_RO_09EC);
            R(3) = R(3) + 1412;
            LFS(1, R(30) + R(0));
            BL(0x80A1AA98u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = gm_u32(R(31) + 2188);
            R(3) = R(31) + 1468;
            R(4) = 0;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(1, R(30) + R(0));
            BL(0x80A1AAB0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
        } else {
            LFS(1, R(3) + 1452);
            R(3) = R(3) + 1412;
            BL(0x80A1AAC0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(3) = R(31) + 1468;
            R(4) = 0;
            BL(0x80A1AACCu, getEntryField28__Q23m3d11anmTexSrt_cFi_80167B80);
            R(3) = R(31) + 1468;
            R(4) = 0;
            BL(0x80A1AAD8u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
        }
        R(3) = R(31);
        BL(0x80A1AAE0u, hle_fn_3_77AC0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_PUSHWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1AAFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = ENH_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1AB18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A1AB40: not read further (by use): no calls; fields + 1348, + 1468, + 2188 */
static void enh_1ab40(GM_CTX) {
    I2_FN(0x80A1AB40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A1AB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2188);
    if (CMPU(R(0), 0x4u) != 0) {
        R(12) = gm_u32(R(31) + 1468);
        R(3) = R(31) + 1468;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1AB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A1ABA0: daEnHnswich_c::initializeState_Wait (its StateID's, sinit) */
static void enh_initializeState_Wait(GM_CTX) {
    I2_FN(0x80A1ABA0u);
    R(5) = ENH_RO_09C8;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2184);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(5) + 136);
        R(4) = R(31);
        LFS(1, R(5) + 220);
        R(5) = R(5) + 88;
        STFS(R(3) + 276, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(R(3) + 232, 0);
        STFS(R(3) + 236, 0);
        R(3) = R(3) + 492;
        BL(0x80A1ABF4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(0) = gm_u32(R(31) + 2188);
    if (CMPU(R(0), 0x4u) != 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A1AC0Cu, hle_fn_3_77330);
    }
}

/* 0x80A1AC20: daEnHnswich_c::finalizeState_Wait (its StateID's, sinit) */
static void enh_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A1AC30: daEnHnswich_c::executeState_Wait (its StateID's, sinit) */
static void enh_executeState_Wait(GM_CTX) {
    I2_FN(0x80A1AC30u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2188);
    if (CMPU(R(0), 0x4u) == 0) {
        { uint32_t ea_ = R(3) + 1512; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1AC60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 2164);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A1AC74u, hle_fn_3_77880);
        R(0) = gm_u32(R(31) + 2184);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(3) = R(31);
        BL(0x80A1AC88u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80A1AC90u, hle_doSpriteMovement);
        R(3) = R(31) + 492;
        BL(0x80A1AC98u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_A50);
        STFS(R(31) + AC_SPEED_Y, 0);
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31);
        BL(0x80A1ACC0u, hle_fn_3_778C0);
    }
}

/* 0x80A1ACE0: not read further (by use): no calls; fields + 1556, + 2148, + 2164, + 2188 */
static void enh_1ace0(GM_CTX) {
    I2_FN(0x80A1ACE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2148);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
            st16(base, sp + 16, R(4));
            st16(base, sp + 18, R(4));
            st16(base, sp + 20, R(4));
            R(0) = gm_u32(R(3) + 2164);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = -32768;
                st16(base, sp + 16, R(4));
                st16(base, sp + 18, R(4));
                st16(base, sp + 20, R(0));
            }
            R(0) = gm_u32(R(3) + 2188);
            if (CMPU(R(0), 0x4u) == 0) {
                R(12) = gm_u32(R(3) + 1556);
                R(4) = ENH_DATA_ED3C;
                R(6) = R(3) + 2128;
                R(12) = gm_u32(R(12) + 160);
                R(7) = sp + 16;
                R(5) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                R(3) = R(3) + 1556;
                { ctx->lr = 0x80A1AD6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(3) + 1556);
                R(4) = ENH_DATA_ED4C;
                R(6) = R(3) + 2128;
                R(12) = gm_u32(R(12) + 160);
                R(7) = sp + 16;
                R(5) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                R(3) = R(3) + 1556;
                { ctx->lr = 0x80A1AD9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = 1;
            gm_set_u32(R(31) + 2148, R(0));
        } else {
            if (CMPS(R(0), 1) == 0) {
                R(4) = 0;
                st16(base, sp + 8, R(4));
                st16(base, sp + 10, R(4));
                st16(base, sp + 12, R(4));
                R(0) = gm_u32(R(3) + 2164);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(0) = -32768;
                    st16(base, sp + 8, R(4));
                    st16(base, sp + 10, R(4));
                    st16(base, sp + 12, R(0));
                }
                R(12) = gm_u32(R(3) + 1556);
                R(4) = R(3) + 2128;
                R(5) = sp + 8;
                R(6) = 0;
                R(12) = gm_u32(R(12) + 176);
                ctx->ctr = R(12);
                R(3) = R(3) + 1556;
                { ctx->lr = 0x80A1ADFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(0) = 2;
                    gm_set_u32(R(31) + 2148, R(0));
                }
            }
        }
    }
}

/* 0x80A1AE20: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 2164 (by use) */
static void enh_effect_ae20(GM_CTX) {
    I2_FN(0x80A1AE20u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 2164);
    if (CMPU(R(0), 0x1u) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_8);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    R(4) = 0x80AD0000u;
    LFS(0, F_5500_AA8);
    R(3) = ENH_DATA_ED5C;
    STFS(sp + 16, 0);
    R(5) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A1AE88u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A1AEA0: daEnHnswich_c::initializeState_PushReserve (its StateID's, sinit) */
static void enh_initializeState_PushReserve(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 2152, R(0));
}

/* 0x80A1AEB0: daEnHnswich_c::finalizeState_PushReserve (its StateID's, sinit) */
static void enh_finalizeState_PushReserve(GM_CTX) {
    return;
}

/* 0x80A1AEC0: daEnHnswich_c::executeState_PushReserve (its StateID's, sinit) */
static void enh_executeState_PushReserve(GM_CTX) {
    R(4) = gm_u32(R(3) + 2152);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2152, R(0));
    }
    R(0) = gm_u32(R(3) + 2152);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + 96);
    R(4) = ENH_SID_PUSHON;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A1AEF8: (empty; no StateID or vtable here refers to it) (by use) */
static void enh_noop_1aef8(GM_CTX) {
    return;
}

/* 0x80A1AF00: daEnHnswich_c::initializeState_PushOn (its StateID's, sinit) */
static void enh_initializeState_PushOn(GM_CTX) {
    I2_FN(0x80A1AF00u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2188);
    if (CMPU(R(0), 0x4u) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A1AF38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 651;
        R(6) = 0;
        BL(0x80A1AF4Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A1AF64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 650;
        R(6) = 0;
        BL(0x80A1AF78u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(3) = R(30);
    BL(0x80A1AF80u, hle_fn_3_77AC0);
    R(3) = gm_u32(R(30) + 2188);
    R(0) = 0;
    st16(base, (R(30) + 2210), R(0));
    cr_cmp_u(ctx, 0, R(3), 0x3u);
    gm_set_u32(R(30) + 2148, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u8(R(30) + 2216);
        R(3) = 0x80430000u;
        R(7) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(4) = R(30);
        R(3) = gm_u32(R(3) - 24496);
        R(6) = (int8_t)R(6);
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        R(5) = 6;
        BL(0x80A1AFC4u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        return;
    }
    if (CMPU(R(3), 0x4u) == 0) {
        R(6) = gm_u8(R(30) + 2216);
        R(3) = 0x80430000u;
        R(7) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(4) = R(30);
        R(3) = gm_u32(R(3) - 24496);
        R(6) = (int8_t)R(6);
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        R(5) = 7;
        BL(0x80A1AFFCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    }
}

/* 0x80A1B020: daEnHnswich_c::finalizeState_PushOn (its StateID's, sinit) */
static void enh_finalizeState_PushOn(GM_CTX) {
    return;
}

/* 0x80A1B030: daEnHnswich_c::executeState_PushOn (its StateID's, sinit) */
static void enh_executeState_PushOn(GM_CTX) {
    I2_FN(0x80A1B030u);
    NV_R(30, R(3));
    BL(0x80A1B050u, hle_fn_3_778F0);
    R(3) = R(30);
    BL(0x80A1B058u, hle_fn_3_77D70);
    R(3) = R(30) + 1412;
    BL(0x80A1B060u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(0) = gm_u32(R(30) + 2188);
    R(3) = ENH_RO_09EC;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    if (!wm_fge(GM_PASS, 1, 0)) {
        return;
    }
    R(0) = gm_u32(R(30) + 2168);
    NV_R(31, 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(6) = 0x80430000u;
        R(4) = gm_u32(SCSTAGE_P);
        R(5) = 1;
        R(3) = gm_u32(D_80429F30);
        R(4) = gm_u8(R(4) + 4622);
        LFS(1, R(30) + 2116);
        LFS(2, R(30) + 2120);
        BL(0x80A1B0B4u, StoreObjectState_800B1100);
    }
    R(0) = gm_u32(R(30) + 2180);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_13 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        NV_R(29, gm_u32(D_8042A000));
        NV_R(31, 1);
        int skip_11 = 0;
        int skip_12 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) == 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                if (CMPU(R(0), 0x3u) == 0) {
                    skip_12 = 1;
                }
                if (!skip_12) {
                    skip_13 = 1;
                }
            }
        }
        if (!skip_13) {
            if (!skip_12) {
                if (!skip_11) {
                    R(0) = gm_u32(R(30) + 2172);
                    R(3) = R(29);
                    R(4) = 0;
                    R(5) = ((int32_t)R(0) * 10);
                    BL(0x80A1B0FCu, hle_fn_800D8800);
                } else {
                    R(0) = gm_u32(R(30) + 2172);
                    R(3) = R(29);
                    R(4) = 1;
                    R(5) = ((int32_t)R(0) * 10);
                    BL(0x80A1B114u, hle_fn_800D8800);
                }
            } else {
                R(0) = gm_u32(R(30) + 2172);
                R(3) = R(29);
                R(4) = 0;
                R(5) = ((int32_t)R(0) * 10);
                BL(0x80A1B12Cu, hle_fn_800D8800);
                R(0) = gm_u32(R(30) + 2172);
                R(3) = R(29);
                R(4) = 1;
                R(5) = ((int32_t)R(0) * 10);
                BL(0x80A1B140u, hle_fn_800D8800);
            }
        }
    }
    R(0) = gm_u8(R(30) + 853);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80430000u;
        R(0) = gm_u8(R(30) + 2214);
        R(3) = gm_u32(SWITCHFLAGMNG_P);
        gm_set_u8(R(3) + 1736, (uint8_t)R(0));
        R(0) = gm_u32(R(30) + 2176);
        if (CMPS(R(0), 0) != 0) {
            R(4) = ld16(base, (R(30) + 2206));
            R(6) = 0;
            R(0) = gm_u32(R(30) + 2172);
            R(7) = 0;
            R(3) = gm_u32(R(5) - 24456);
            R(4) = R(4) & 0xFFu;
            R(8) = gm_u32(R(30) + 2140);
            R(5) = R(0) & 0xFFu;
            R(9) = gm_u32(R(30) + 2156);
            BL(0x80A1B190u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        } else {
            R(4) = ld16(base, (R(30) + 2206));
            R(6) = 1;
            R(0) = gm_u32(R(30) + 2172);
            R(7) = 0;
            R(3) = gm_u32(R(5) - 24456);
            R(4) = R(4) & 0xFFu;
            R(8) = gm_u32(R(30) + 2140);
            R(5) = R(0) & 0xFFu;
            R(9) = gm_u32(R(30) + 2156);
            BL(0x80A1B1BCu, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        R(0) = gm_u32(R(30) + 2172);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(0) = gm_u32(R(30) + 2156);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 8;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x80A1B208u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
    }
    R(0) = gm_u32(R(30) + 2172);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_DELWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1B230u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(30) + 2168);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_DELWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1B25Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENH_SID_PUSHWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1B27Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A1B2A0: daEnHnswich_c::initializeState_DelWait (its StateID's, sinit) */
static void enh_initializeState_DelWait(GM_CTX) {
    R(0) = 8;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80A1B2B0: daEnHnswich_c::finalizeState_DelWait (its StateID's, sinit) */
static void enh_finalizeState_DelWait(GM_CTX) {
    return;
}

/* 0x80A1B2C0: daEnHnswich_c::executeState_DelWait (its StateID's, sinit) */
static void enh_executeState_DelWait(GM_CTX) {
    I2_FN(0x80A1B2C0u);
    NV_R(31, R(3));
    BL(0x80A1B2D8u, hle_fn_3_778F0);
    R(3) = R(31);
    BL(0x80A1B2E0u, hle_fn_3_77D70);
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1412;
        BL(0x80A1B2F4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 2168);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = ENH_SID_TIMERDEL;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1B324u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = gm_u32(R(31) + 2188);
                R(0) = R(3) - 3;
                if (CMPU(R(0), 0x1u) <= 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = ENH_SID_DEL;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A1B354u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(3) = R(31);
                    R(4) = 1;
                    BL(0x80A1B364u, hle_Delete__13dStageActor_cFUc);
                }
            }
        }
    }
}

/* 0x80A1B380: daEnHnswich_c::initializeState_Del (its StateID's, sinit) */
static void enh_initializeState_Del(GM_CTX) {
    I2_FN(0x80A1B380u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(0));
    R(3) = R(3) + 328;
    BL(0x80A1B3A4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1876;
    BL(0x80A1B3ACu, hle_release__9dBg_ctr_cFv);
}

/* 0x80A1B3C0: daEnHnswich_c::finalizeState_Del (its StateID's, sinit) */
static void enh_finalizeState_Del(GM_CTX) {
    return;
}

/* 0x80A1B3D0: daEnHnswich_c::executeState_Del (its StateID's, sinit) */
static void enh_executeState_Del(GM_CTX) {
    return;
}

/* 0x80A1B3E0: daEnHnswich_c::initializeState_TimerDel (its StateID's, sinit) */
static void enh_initializeState_TimerDel(GM_CTX) {
    I2_FN(0x80A1B3E0u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(0));
    R(3) = R(3) + 328;
    BL(0x80A1B404u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1876;
    BL(0x80A1B40Cu, hle_release__9dBg_ctr_cFv);
}

/* 0x80A1B420: daEnHnswich_c::finalizeState_TimerDel (its StateID's, sinit) */
static void enh_finalizeState_TimerDel(GM_CTX) {
    return;
}

/* 0x80A1B430: daEnHnswich_c::executeState_TimerDel (its StateID's, sinit) */
static void enh_executeState_TimerDel(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + 856);
    R(4) = gm_u32(R(4) - 24456);
    R(6) = gm_u32(R(3) + 860);
    R(0) = gm_u32(R(4) + 0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x80A1B460: (empty; no StateID or vtable here refers to it) (by use) */
static void enh_noop_1b460(GM_CTX) {
    return;
}

/* 0x80A1B470: daEnHnswich_c::initializeState_PushWait (its StateID's, sinit) */
static void enh_initializeState_PushWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2184);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = R(3);
    R(5) = ENH_RO_0A20;
    R(6) = 0;
    R(7) = 0;
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80A1B498: (empty; no StateID or vtable here refers to it) (by use) */
static void enh_noop_1b498(GM_CTX) {
    return;
}

/* 0x80A1B4A0: daEnHnswich_c::finalizeState_PushWait (its StateID's, sinit) */
static void enh_finalizeState_PushWait(GM_CTX) {
    return;
}

/* 0x80A1B4B0: daEnHnswich_c::executeState_PushWait (its StateID's, sinit) */
static void enh_executeState_PushWait(GM_CTX) {
    I2_FN(0x80A1B4B0u);
    NV_R(31, R(3));
    BL(0x80A1B4C8u, hle_fn_3_778F0);
    R(3) = R(31);
    BL(0x80A1B4D0u, hle_fn_3_77D70);
    R(0) = gm_u8(R(31) + 853);
    cr_cmp_s(ctx, 1, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 6)) {
        R(0) = gm_u32(R(31) + 2176);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(31) + 856);
            R(3) = gm_u32(R(3) - 24456);
            R(6) = gm_u32(R(31) + 860);
            R(0) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(3) + 4);
            R(0) = R(5) & R(0);
            R(4) = R(6) & R(4);
            R(0) = R(4) | R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            if (!CR_BIT(ctx, 6)) {
                R(0) = ld16(base, (R(31) + 2206));
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                R(4) = R(0) & 0xFFu;
                R(8) = 0;
                R(9) = 0;
                BL(0x80A1B534u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENH_SID_MVOFF;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1B550u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(31) + 856);
        R(3) = gm_u32(R(3) - 24456);
        R(6) = gm_u32(R(31) + 860);
        R(0) = gm_u32(R(3) + 0);
        R(4) = gm_u32(R(3) + 4);
        R(0) = R(5) & R(0);
        R(4) = R(6) & R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        if (!CR_BIT(ctx, 6)) {
            R(0) = ld16(base, (R(31) + 2206));
            R(5) = 0;
            R(6) = 1;
            R(7) = 0;
            R(4) = R(0) & 0xFFu;
            R(8) = 0;
            R(9) = 0;
            BL(0x80A1B5A0u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_MVOFF;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1B5BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24576);
    BL(0x80A1B5CCu, hle_fn_800D87D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 1412;
        BL(0x80A1B5DCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENH_SID_MVOFF;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1B600u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A1B620: daEnHnswich_c::initializeState_MvOff (its StateID's, sinit) */
static void enh_initializeState_MvOff(GM_CTX) {
    I2_FN(0x80A1B620u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2192);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 328;
        BL(0x80A1B64Cu, hle_ActivePhysics_AddToList);
        R(0) = gm_u32(R(30) + 2188);
        R(3) = 0;
        st16(base, (R(30) + 2196), R(3));
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        st16(base, (R(30) + 2198), R(3));
        st16(base, (R(30) + 2200), R(3));
        st16(base, (R(30) + 2202), R(3));
        st16(base, (R(30) + 2212), R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u8(R(30) + 1464, (uint8_t)R(0));
            R(3) = R(30) + 1468;
            R(4) = 3;
            R(5) = 0;
            BL(0x80A1B688u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
            return;
        }
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A1B6A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 652;
        R(6) = 0;
        BL(0x80A1B6B4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(30);
        R(4) = 1;
        BL(0x80A1B6C0u, hle_fn_3_77330);
        R(3) = R(30);
        BL(0x80A1B6C8u, hle_fn_3_78050);
        return;
    }
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = ENH_RO_0AAC;
    R(0) = ld16(base, (R(4) + R(0)));
    st16(base, (R(3) + 2212), R(0));
}

/* 0x80A1B700: daEnHnswich_c::finalizeState_MvOff (its StateID's, sinit) */
static void enh_finalizeState_MvOff(GM_CTX) {
    I2_FN(0x80A1B700u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A1B71Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31);
    BL(0x80A1B724u, hle_fn_3_77800);
    R(0) = gm_u8(R(31) + 2221);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1876;
        BL(0x80A1B738u, hle_entry__9dBg_ctr_cFv);
    }
}

/* 0x80A1B750: daEnHnswich_c::executeState_MvOff (its StateID's, sinit) */
static void enh_executeState_MvOff(GM_CTX) {
    I2_FN(0x80A1B750u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A1B76Cu, hle_fn_3_778F0);
    R(3) = ld16(base, (R(30) + 2212));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(30) + 2212), R(0));
    }
    R(0) = ld16(base, (R(30) + 2212));
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(30) + 2221);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30) + 328;
            BL(0x80A1B7A0u, hle_ActivePhysics_AddToList);
        }
        R(0) = gm_u32(R(30) + 2188);
        R(3) = 0;
        st16(base, (R(30) + 2196), R(3));
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        st16(base, (R(30) + 2198), R(3));
        st16(base, (R(30) + 2200), R(3));
        st16(base, (R(30) + 2202), R(3));
        st16(base, (R(30) + 2212), R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u8(R(30) + 1464, (uint8_t)R(0));
            R(3) = R(30) + 1468;
            R(4) = 3;
            R(5) = 0;
            BL(0x80A1B7DCu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
        } else {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x80A1B7F4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 652;
            R(6) = 0;
            BL(0x80A1B808u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = R(30);
            R(4) = 1;
            BL(0x80A1B814u, hle_fn_3_77330);
            R(3) = R(30);
            BL(0x80A1B81Cu, hle_fn_3_78050);
        }
    }
    R(0) = ld16(base, (R(30) + 2212));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x80A1B830u, hle_fn_3_77730);
        R(0) = ld16(base, (R(30) + 2204));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x80A1B844u, hle_fn_3_77D70);
            R(3) = R(30) + 1412;
            BL(0x80A1B84Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 2188);
                if (CMPU(R(0), 0x4u) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(30) + 1464, (uint8_t)R(0));
                    R(3) = R(30) + 1468;
                    R(4) = 1;
                    R(5) = 0;
                    BL(0x80A1B878u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
                }
                R(0) = -1;
                gm_set_u8(R(30) + 2214, (uint8_t)R(0));
                R(3) = R(30);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = ENH_SID_WAIT;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1B89Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A1B8C0: daEnHnswich_c::isQuakeDamage (vtable 0x80AEED70 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80A1B8D0: daEnHnswich_c::dtor (vtable 0x80AEED70 + 0x48) */
static void enh_dtor(GM_CTX) {
    I2_FN(0x80A1B8D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1876;
    BL(0x80A1B900u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x614u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A1B914u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30) + 1512;
    R(4) = -1;
    BL(0x80A1B920u, hle___dt__Q23m3d8anmClr_cFv);
    R(3) = R(30) + 1468;
    R(4) = -1;
    BL(0x80A1B92Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A1B93Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(30) + 1348;
    R(4) = -1;
    BL(0x80A1B948u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    R(4) = -1;
    BL(0x80A1B954u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80A1B960u, hle___dt__5dEn_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80A1B970u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80A1B990: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enh_sinit(GM_CTX) {
    I2_FN(0x80A1B990u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, ENH_PROFILE);
    R(3) = R(29) + 1368;
    NV_R(27, gm_u32(R(29) + 1368));
    R(6) = R(29) + 1380;
    R(5) = R(29) + 1392;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENH_BSS_5D78);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1656;
    R(10) = gm_u32(R(29) + 1380);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1392);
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
    BL(0x80A1BA14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, ENH_DATA_F2DC);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80A20000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 16448;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80A1BA7Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1404;
    R(6) = R(29) + 1416;
    R(5) = R(29) + 1428;
    NV_R(27, gm_u32(R(29) + 1404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1684;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1428);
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
    BL(0x80A1BADCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x80A1BB38u, __register_global_object_809A2E40);
    R(3) = R(29) + 1440;
    R(6) = R(29) + 1452;
    R(5) = R(29) + 1464;
    NV_R(27, gm_u32(R(29) + 1440));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1720;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1452);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1464);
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
    BL(0x80A1BB98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A1BBF4u, __register_global_object_809A2E40);
    R(3) = R(29) + 1476;
    R(6) = R(29) + 1488;
    R(5) = R(29) + 1500;
    NV_R(27, gm_u32(R(29) + 1476));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1752;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1488);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1500);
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
    BL(0x80A1BC54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A1BCB0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1512;
    R(6) = R(29) + 1524;
    R(5) = R(29) + 1536;
    NV_R(27, gm_u32(R(29) + 1512));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1524);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1536);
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
    BL(0x80A1BD10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A1BD6Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1548;
    R(6) = R(29) + 1560;
    R(5) = R(29) + 1572;
    NV_R(27, gm_u32(R(29) + 1548));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1560);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1572);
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
    BL(0x80A1BDCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80A1BE28u, __register_global_object_809A2E40);
    R(3) = R(29) + 1584;
    R(6) = R(29) + 1596;
    R(5) = R(29) + 1608;
    NV_R(27, gm_u32(R(29) + 1584));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1596);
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
    BL(0x80A1BE88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 16448;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80A1BEE4u, __register_global_object_809A2E40);
    R(3) = R(29) + 1620;
    R(6) = R(29) + 1632;
    R(5) = R(29) + 1644;
    NV_R(27, gm_u32(R(29) + 1620));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1880;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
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
    BL(0x80A1BF44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 16448;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A1BFA0u, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80A1C140: the profile's build (EN_IBARAMUSHI): new daEnIbaramushi_c, its constructor inlined (the vtable 0x80AEF598) */
static void ei_build(GM_CTX) {
    I2_FN(0x80A1C140u);
    gptr sp = gm_frame_sp;
    R(3) = 3760;
    BL(0x80A1C164u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A1C174u, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = EI_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x80A1C188u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80A1C198u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(28) + 1412);
        R(3) = R(31);
        BL(0x80A1C1A4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EI_DATA_5DC0;
        gm_set_u32(R(31) + 0, R(3));
        NV_R(30, D_803295D8);
        gm_set_u32(R(28) + 1468, R(30));
        R(3) = R(28) + 1480;
        gm_set_u32(R(28) + 1472, R(29));
        gm_set_u32(R(28) + 1476, R(29));
        BL(0x80A1C1CCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(28) + 1468, R(3));
        R(3) = R(28) + 1524;
        gm_set_u32(R(28) + 1508, R(29));
        gm_set_u32(R(28) + 1512, R(30));
        gm_set_u32(R(28) + 1516, R(29));
        gm_set_u32(R(28) + 1520, R(29));
        BL(0x80A1C1F0u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x809D0000u);
        R(3) = D_80329578;
        gm_set_u32(R(28) + 1512, R(3));
        NV_R(30, 0x809A0000u);
        R(4) = R(31) + 10544;
        gm_set_u32(R(28) + 1552, R(29));
        R(3) = R(28) + 1576;
        R(5) = R(30) + 12000;
        R(6) = 12;
        R(7) = 8;
        BL(0x80A1C220u, __construct_array_802DC9A0);
        R(3) = R(28) + 1672;
        R(4) = R(31) + 10544;
        R(5) = R(30) + 12000;
        R(6) = 12;
        R(7) = 2;
        BL(0x80A1C238u, __construct_array_802DC9A0);
        NV_R(30, 0x80090000u);
        NV_R(31, 0x80090000u);
        R(3) = R(28) + 1716;
        R(6) = 164;
        R(4) = R(30) - 15872;
        R(5) = R(31) - 15776;
        R(7) = 10;
        BL(0x80A1C258u, __construct_array_802DC9A0);
        R(3) = R(28) + 3356;
        R(4) = R(30) - 15872;
        R(5) = R(31) - 15776;
        R(6) = 164;
        R(7) = 2;
        BL(0x80A1C270u, __construct_array_802DC9A0);
        R(3) = EI_DATA_F818;
        gm_set_u32(R(28) + 3700, R(3));
        gm_set_u32(R(28) + 3704, R(28));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80A1C2B0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AEF818) (by use) */
static void ei_stateIfF818_dtor(GM_CTX) {
    I2_FN(0x80A1C2B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80A1C2D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A1C2F0: not read further (by use): no calls */
static void ei_1c2f0(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_0_B00);
    STFS(R(3) + FB_PARAM, 0);
    gm_set_u8(R(3) + 10, (uint8_t)R(0));
}

/* 0x80A1C310: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 0, + 8, + 10 */
static void ei_1c310(GM_CTX) {
    I2_FN(0x80A1C310u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 10);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            NV_R(31, gm_u32(R(3) + 0));
            R(4) = sp + 8;
            NV_R(30, (int16_t)ld16(base, (R(3) + 8)));
            st16(base, sp + 8, R(30));
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            R(3) = 0x80AD0000u;
            LFS(0, F_0_00390625);
            FS(1, F(0) * F(1));
            BL(0x80A1C3BCu, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = 0x80AD0000u;
            LFS(0, R(31) + 0);
            LFS(2, F_1_B08);
            FS(0, F(2) + F(0));
            FS(0, F(0) - F(1));
            STFS(R(29) + FB_PARAM, 0);
            R(0) = (int16_t)ld16(base, (R(31) + 4));
            NV_R(30, R(30) + R(0));
            st16(base, (R(29) + FB_PROF_NAME), R(30));
            return;
        }
        return;
    }
    NV_R(30, gm_u32(R(3) + 0));
    R(4) = sp + 10;
    NV_R(31, (int16_t)ld16(base, (R(3) + 8)));
    st16(base, sp + 10, R(31));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80A1C368u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 0);
    FS(0, F(1) * F(0));
    STFS(R(29) + FB_PARAM, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 4));
    NV_R(31, R(31) + R(0));
    st16(base, (R(29) + FB_PROF_NAME), R(31));
    R(0) = (int16_t)R(31);
    if (CMPS(R(0), 16384) < 0) {
        return;
    }
    R(0) = 2;
    gm_set_u8(R(29) + 10, (uint8_t)R(0));
}

/* 0x80A1C400: not read further (by use): no calls; fields + 8 */
static void ei_1c400(GM_CTX) {
    R(0) = 1;
    R(4) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    gm_set_u8(R(3) + 10, (uint8_t)R(0));
    R(5) = EI_RO_0AF0;
    R(4) = R(5) + R(4);
    gm_set_u32(R(3) + 0, R(4));
    R(0) = (int16_t)ld16(base, (R(4) + 4));
    st16(base, (R(3) + FB_PROF_NAME), R(0));
}

/* 0x80A1C430: not read further (by use): calls createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc; fields + 4 */
static void ei_1c430(GM_CTX) {
    I2_FN(0x80A1C430u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(6) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(5) + 3743);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 4;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(3) = 0x80AD0000u;
        { uint32_t ea_ = (R(3) + 3384); FU(2) = ld64(base, ea_); }
        R(3) = 0x80AD0000u;
        gm_set_u32(sp + 12, R(4));
        R(0) = 1;
        LFS(0, F_4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        gm_set_u8(R(5) + 3738, (uint8_t)R(0));
        FS(1, F(1) - F(2));
        gm_set_u8(R(5) + 3742, (uint8_t)R(4));
        FS(0, F(0) + F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        gm_set_u8(R(5) + 3743, (uint8_t)R(0));
        R(3) = gm_u8(R(5) + 3753);
        gm_set_u8(R(5) + 3754, (uint8_t)R(3));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(5) + 3753, (uint8_t)R(0));
            R(3) = 0x80430000u;
            R(4) = R(5) + 1564;
            LFS(1, R(5) + 1564);
            LFS(0, R(6) + 172);
            R(3) = gm_u32(R(3) - 25280);
            cr_fcmp(ctx, 0, F(1), F(0));
            R(0) = ctx->cr;
            R(6) = 1;
            R(5) = rotl32(R(0), 1) & 0x1u;
            R(7) = 0;
            BL(0x80A1C4DCu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
        }
    }
}

/* 0x80A1C4F0: not read further (by use): calls fn_8013AAA0, ei_1c430 */
static void ei_1c4f0(GM_CTX) {
    I2_FN(0x80A1C4F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(27, R(3));
    FU(31) = FU(1);
    NV_R(28, R(4));
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    NV_R(30, 0);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1C534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x80A1C544u, hle_fn_8013AAA0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 64;
            return;
        }
    }
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_B00);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        NV_R(30, 1);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C57Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29);
            BL(0x80A1C58Cu, hle_fn_8013AAA0);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80AD0000u;
                LFS(2, R(3) + 180);
                LFS(0, F_2_D40);
                LFS(4, R(3) + 172);
                FS(1, F(0) * F(31));
                LFS(3, R(3) + 176);
                LFS(0, R(31) + 2816);
                STFS(sp + 20, 4);
                FS(1, F(3) - F(1));
                STFS(sp + 28, 2);
                STFS(R(3) + 176, 1);
                STFS(R(3) + 180, 2);
                STFS(sp + 24, 1);
                STFS(R(3) + 236, 0);
            }
        } else {
            R(3) = R(29);
            BL(0x80A1C5D8u, hle_fn_8013AAA0);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, R(3));
            }
            R(3) = 0x80AD0000u;
            LFS(2, R(29) + 180);
            LFS(0, F_2_D40);
            R(3) = 0x80AD0000u;
            LFS(4, R(29) + 172);
            FS(1, F(0) * F(31));
            LFS(3, R(29) + 176);
            LFS(0, F_0_B00);
            STFS(sp + 8, 4);
            FS(1, F(3) - F(1));
            STFS(sp + 16, 2);
            STFS(R(29) + 176, 1);
            STFS(R(29) + 180, 2);
            STFS(sp + 12, 1);
            STFS(R(29) + 236, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x80A1C634u, hle_fn_3_79660);
    }
    R(3) = R(30);
    R(11) = sp + 64;
}

/* 0x80A1C660: not read further (by use): calls fn_80096300, ei_1c4f0; fields + 4, + 24, + 112, + 161 */
static void ei_1c660(GM_CTX) {
    I2_FN(0x80A1C660u);
    NV_R(31, R(3));
    NV_R(28, R(4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    NV_R(29, gm_u32(R(4) + 4));
    R(0) = gm_u8(R(30) + 1074);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(29) + 908);
    if (CMPU(R(0), 0x3u) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 228);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(31) + 161, (uint8_t)R(0));
            return;
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 244);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C704u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(30) + 176);
        BL(0x80A1C718u, hle_fn_80096300);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 232);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 24);
            gm_set_u32(R(30) + 1076, R(0));
            R(0) = gm_u8(R(31) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(31) + 161, (uint8_t)R(0));
            return;
        }
        LFS(1, R(31) + 112);
        R(3) = R(31);
        R(4) = R(28);
        BL(0x80A1C76Cu, hle_fn_3_79720);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(31) + 161, (uint8_t)R(0));
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C798u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0x4u) >= 0) {
            return;
        }
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(30) + R(0);
        R(0) = ld16(base, (R(3) + 1284));
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = 5;
        st16(base, (R(3) + 1284), R(0));
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(30) + 96);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 248);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C7DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x2u) != 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 240);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1C804u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 24);
            gm_set_u32(R(30) + 1076, R(0));
            R(0) = gm_u8(R(31) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(31) + 161, (uint8_t)R(0));
        }
    }
}

/* 0x80A1C840: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ei_createModel_c840(GM_CTX) {
    I2_FN(0x80A1C840u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EI_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A1C880u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 540;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 564;
    R(3) = R(3) + 4;
    BL(0x80A1C898u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 564;
    BL(0x80A1C8A8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 32;
    R(5) = R(29) + 1316;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A1C8CCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A1C8D4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 576;
    BL(0x80A1C8E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A1C900u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1344;
    NV_R(30, gm_u32(EI_RO_0C80));
    R(4) = R(30);
    BL(0x80A1C914u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1468;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A1C938u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = R(30);
    R(3) = R(29) + 1344;
    BL(0x80A1C944u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1512;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A1C968u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1316;
    BL(0x80A1C970u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = -1;
    gm_set_u8(R(29) + 3751, (uint8_t)R(0));
}

/* 0x80A1C9A0: not read further (by use): calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii; fields + 1348 */
static void ei_1c9a0(GM_CTX) {
    I2_FN(0x80A1C9A0u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = EI_RO_0C80;
    NV_R(31, gm_u32(R(6) + R(0)));
    NV_R(30, R(5));
    NV_R(29, R(3));
    gm_set_u8(R(3) + 3751, (uint8_t)R(4));
    R(4) = R(31);
    R(3) = R(3) + 1344;
    BL(0x80A1C9E0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(7) = R(30);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80A1C9FCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1CA14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(31);
    R(3) = R(29) + 1344;
    BL(0x80A1CA20u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(30);
    R(3) = R(29) + 1512;
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A1CA3Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1512;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1CA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A1CA70: not read further (by use): no calls; fields + 1512, + 3751 */
static void ei_1ca70(GM_CTX) {
    I2_FN(0x80A1CA70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3751);
    R(0) = (int8_t)R(0);
    if (CMPU(R(0), 0x3u) < 0) {
        { uint32_t ea_ = R(3) + 1468; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1CAA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1512);
        R(3) = R(31) + 1512;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1CAB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A1CAD0: not read further (by use): calls ei_1ca70, isEntryAnimationDone__Q23m3d11anmTexPat_cFv, isEntryAnimationDone__Q23m3d11anmTexSrt_cFi, ei_1c9a0, fn_80166D10, sub80167a80__Q23m3d11anmTexSrt_cFv; fields + 3750, + 3751 */
static void ei_1cad0(GM_CTX) {
    I2_FN(0x80A1CAD0u);
    NV_R(31, R(3));
    BL(0x80A1CAE8u, hle_fn_3_79CA0);
    R(0) = gm_u8(R(31) + 3750);
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = gm_u8(R(31) + 3751);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x3u) < 0) {
            R(3) = R(31) + 1468;
            R(4) = 0;
            BL(0x80A1CB10u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1512;
            R(4) = 0;
            BL(0x80A1CB24u, hle_isEntryAnimationDone__Q23m3d11anmTexSrt_cFi);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31);
            R(4) = 2;
            R(5) = 0;
            BL(0x80A1CB3Cu, hle_fn_3_79BD0);
            return;
        }
        R(3) = R(31);
        R(4) = 2;
        R(5) = 0;
        BL(0x80A1CB50u, hle_fn_3_79BD0);
        return;
    }
    R(0) = gm_u8(R(31) + 3751);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(31) + 1468;
        R(4) = 0;
        BL(0x80A1CB6Cu, fn_80166D10);
        R(3) = R(31) + 1512;
        R(4) = 0;
        BL(0x80A1CB78u, sub80167a80__Q23m3d11anmTexSrt_cFv_80167940);
        R(0) = -1;
        gm_set_u8(R(31) + 3751, (uint8_t)R(0));
    }
}

/* 0x80A1CBA0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void ei_1cba0(GM_CTX) {
    I2_FN(0x80A1CBA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(30, EI_RO_0AD0);
    R(3) = R(3) + 328;
    R(4) = R(24);
    R(5) = R(30) + 464;
    BL(0x80A1CBD0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(24) + 328;
    BL(0x80A1CBD8u, hle_ActivePhysics_AddToList);
    NV_R(29, R(24) + 1716);
    NV_R(28, R(24) + 3356);
    NV_R(31, 1);
    for (;;) {
        NV_R(27, R(29));
        NV_R(26, R(29) + 820);
        NV_R(25, R(29) + 492);
        for (;;) {
            R(3) = R(27);
            R(4) = R(24);
            R(5) = R(30) + 500;
            BL(0x80A1CC00u, hle_ActivePhysics_InitWithStruct);
            R(0) = ld16(base, (R(27) + 56));
            R(3) = R(27);
            R(0) = R(0) | 0x100u;
            st16(base, (R(27) + 56), R(0));
            BL(0x80A1CC14u, hle_ActivePhysics_AddToList);
            NV_R(27, R(27) + 164);
            if (CMPU(R(27), R(25)) >= 0) break;
            GM_LOOP();
        }
        for (;;) {
            R(3) = R(27);
            R(4) = R(24);
            R(5) = R(30) + 536;
            BL(0x80A1CC30u, hle_ActivePhysics_InitWithStruct);
            gm_set_u32(R(27) + 24, R(31));
            R(3) = R(27);
            BL(0x80A1CC3Cu, hle_ActivePhysics_AddToList);
            NV_R(27, R(27) + 164);
            if (CMPU(R(27), R(26)) >= 0) break;
            GM_LOOP();
        }
        NV_R(29, R(29) + 820);
        if (CMPU(R(29), R(28)) >= 0) break;
        GM_LOOP();
    }
    NV_R(25, R(24) + 3356);
    NV_R(26, R(24) + 3684);
    for (;;) {
        R(3) = R(25);
        R(4) = R(24);
        R(5) = R(30) + 572;
        BL(0x80A1CC6Cu, hle_ActivePhysics_InitWithStruct);
        R(0) = ld16(base, (R(25) + 56));
        R(0) = R(0) | 0x100u;
        st16(base, (R(25) + 56), R(0));
        NV_R(25, R(25) + 164);
        if (CMPU(R(25), R(26)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A1CCA0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 4 */
static void ei_1cca0(GM_CTX) {
    I2_FN(0x80A1CCA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x3u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
            return;
        }
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
            return;
        }
        return;
    }
    R(4) = R(3) + 172;
    BL(0x80A1CCDCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
}

/* 0x80A1CD10: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, PSMTXConcat ..; fields + 172, + 176, + 180, + 220, + 224, + 228, + 256, + 258 (by use) */
static void ei_calcModel_cd10(GM_CTX) {
    I2_FN(0x80A1CD10u);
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
    BL(0x80A1CD64u, hle_fn_80064AF0);
    LFS(1, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(3, sp + 48);
    BL(0x80A1CD78u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A1CD8Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A1CDA0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A1CDB4u, hle_applyRotationZ__4mMtxFPs);
    LFS(2, R(31) + 1704);
    R(3) = sp + 56;
    LFS(1, R(31) + 1700);
    FU(3) = FU(2) ^ 0x8000000000000000ull;
    LFS(0, R(31) + 1696);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    BL(0x80A1CDD4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80A1CDE4u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A1CDF0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(0, R(31) + AC_SCALE_Z);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + AC_SCALE_Y);
    R(4) = sp + 28;
    LFS(2, R(31) + AC_SCALE_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(0, R(31) + 1708);
    FS(0, F(2) * F(0));
    STFS(sp + 28, 0);
    LFS(0, R(31) + 1712);
    FS(0, F(1) * F(0));
    STFS(sp + 32, 0);
    BL(0x80A1CE2Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A1CE38u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A1CE50: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, PSMTXMultVec; fields + 172, + 176, + 180, + 1564, + 1568, + 1572 */
static void ei_1ce50(GM_CTX) {
    I2_FN(0x80A1CE50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(24, R(3));
    NV_R(31, EI_RO_0AD0);
    R(3) = R(3) + 1348;
    BL(0x80A1CE88u, hle_fn_80168400);
    LFS(30, R(31) + 664);
    NV_R(30, R(31) + 632);
    LFS(31, R(31) + 48);
    NV_R(31, R(24) + 1576);
    NV_R(29, R(24) + 1672);
    NV_R(28, R(24) + 1696);
    for (;;) {
        NV_R(27, R(30));
        NV_R(26, R(31));
        NV_R(25, 0);
        for (;;) {
            R(4) = gm_u32(R(27) + 0);
            R(3) = R(24) + 1348;
            NV_R(27, R(27) + 4);
            R(5) = sp + 32;
            BL(0x80A1CEC0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            R(4) = R(26);
            R(3) = sp + 32;
            NV_R(26, R(26) + 12);
            BL(0x80A1CED0u, hle_fn_8016F130);
            if (CMPS(R(25), 3) == 0) {
                STFS(sp + 20, 30);
                R(5) = R(29);
                R(3) = sp + 32;
                R(4) = sp + 20;
                STFS(sp + 24, 31);
                STFS(sp + 28, 31);
                BL(0x80A1CEF4u, PSMTXMultVec_801C1160);
            }
            NV_R(25, R(25) + 1);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(29, R(29) + 12);
        NV_R(31, R(31) + 48);
        cr_cmp_u(ctx, 0, R(29), R(28));
        NV_R(30, R(30) + 16);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(24) + 1348;
    R(5) = sp + 32;
    R(4) = 21;
    BL(0x80A1CF24u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 32;
    R(4) = R(24) + 1564;
    BL(0x80A1CF30u, hle_fn_8016F130);
    LFS(1, R(24) + 1572);
    LFS(0, R(24) + AC_POS_Z);
    LFS(2, R(24) + 1568);
    FS(3, F(1) - F(0));
    LFS(0, R(24) + AC_POS_Y);
    LFS(1, R(24) + 1564);
    FS(2, F(2) - F(0));
    LFS(0, R(24) + AC_POS_X);
    STFS(R(24) + 216, 3);
    FS(0, F(1) - F(0));
    STFS(R(24) + 212, 2);
    STFS(R(24) + 208, 0);
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 112;
    STFS(sp + 16, 3);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
}

/* 0x80A1CFA0: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv; fields + 220, + 840 */
static void ei_1cfa0(GM_CTX) {
    I2_FN(0x80A1CFA0u);
    FU(31) = FU(1);
    NV_R(31, EI_RO_0AD0);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A1CFD4u, hle_getUpdateRate__Q23m3d6banm_cFv);
    LFS(2, R(31) + 48);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (!CR_BIT(ctx, 2)) {
        FS(2, F(31) / F(1));
        LFS(1, R(31) + 680);
        LFS(0, R(30) + AC_SCALE_X);
        FS(0, F(1) * F(0));
        FS(2, F(0) / F(2));
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = R(31) + 672;
    LFS(0, R(31) + 48);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(1, R(3) + R(0));
    STFS(R(30) + AC_SPEED_Z, 0);
    FS(0, F(2) * F(1));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80A1D040: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv */
static void ei_1d040(GM_CTX) {
    I2_FN(0x80A1D040u);
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A1D068u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_0_B00);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        FS(0, F(31) / F(1));
    }
    STFS(R(31) + 3708, 0);
}

/* 0x80A1D0A0: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv; fields + 3708 */
static void ei_1d0a0(GM_CTX) {
    I2_FN(0x80A1D0A0u);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_B00);
    NV_R(31, R(3));
    LFS(31, R(3) + 3708);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(3) + 1412;
        BL(0x80A1D0D8u, hle_getUpdateRate__Q23m3d6banm_cFv);
        FS(31, F(31) - F(1));
        R(3) = 1;
        STFS(R(31) + 3708, 31);
    } else {
        R(3) = 0;
    }
}

/* 0x80A1D110: not read further (by use): no calls; fields + 172, + 176, + 1564, + 1568 */
static void ei_1d110(GM_CTX) {
    LFS(3, R(3) + 1564);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + 1568);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 360, 0);
}

/* 0x80A1D140: not read further (by use): no calls; fields + 172, + 176 */
static void ei_1d140(GM_CTX) {
    I2_FN(0x80A1D140u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80AD0000u;
    R(7) = 0x80AD0000u;
    R(5) = R(7) + 3452;
    R(9) = R(3) + 1576;
    R(8) = R(5) + 12;
    { uint32_t ea_ = (R(4) + 3464); FU(7) = ld64(base, ea_); }
    R(10) = R(3) + 1716;
    R(0) = R(9) + 96;
    R(5) = 0x43300000u;
    for (;;) {
        NV_R(31, R(10));
        R(11) = R(9);
        R(12) = R(7) + 3452;
        R(10) = R(10) + 820;
        NV_R(30, R(31) + 820);
        for (;;) {
            NV_R(28, gm_u32(R(12) + 0));
            NV_R(29, R(11));
            gm_set_u32(sp + 8, R(5));
            NV_R(27, 1);
            R(4) = R(28) ^ 0x80000000u;
            R(11) = R(11) + 12;
            gm_set_u32(sp + 12, R(4));
            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
            FS(8, F(0) - F(7));
            for (;;) {
                R(6) = R(28) - R(27);
                R(4) = R(27) ^ 0x80000000u;
                R(6) = R(6) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(6));
                R(6) = R(31);
                NV_R(31, R(31) + 164);
                gm_set_u32(sp + 8, R(5));
                cr_cmp_u(ctx, 0, R(31), R(30));
                LFS(5, R(29) + 0);
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                gm_set_u32(sp + 20, R(4));
                FS(0, F(0) - F(7));
                LFS(4, R(11) + 0);
                gm_set_u32(sp + 16, R(5));
                LFS(3, R(29) + 4);
                FS(9, F(0) / F(8));
                { uint32_t ea_ = sp + 16; FU(6) = ld64(base, ea_); }
                LFS(2, R(11) + 4);
                LFS(0, R(3) + 172);
                LFS(1, R(3) + 176);
                FS(6, F(6) - F(7));
                FS(5, F(9) * F(5));
                FS(3, F(9) * F(3));
                FS(6, F(6) / F(8));
                FS(4, F(6) * F(4));
                FS(2, F(6) * F(2));
                FS(4, F(5) + F(4));
                FS(2, F(3) + F(2));
                FS(0, F(4) - F(0));
                FS(1, F(2) - F(1));
                STFS(R(6) + 28, 0);
                STFS(R(6) + 32, 1);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, R(27) + 1);
                    if (CMPS(R(27), R(28)) <= 0) { GM_LOOP(); continue; }
                }
                break;
            }
            if (CMPU(R(31), R(30)) != 0) {
                R(12) = R(12) + 4;
                if (CMPU(R(12), R(8)) < 0) { GM_LOOP(); continue; }
            }
            break;
        }
        R(9) = R(9) + 48;
        if (CMPU(R(9), R(0)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A1D280: not read further (by use): no calls; fields + 172, + 176 */
static void ei_1d280(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = R(3) + 1672;
    LFS(2, F_15);
    R(0) = R(3) + 1696;
    R(6) = R(3) + 3356;
    for (;;) {
        LFS(4, R(5) + 4);
        R(4) = R(6);
        LFS(3, R(3) + 176);
        R(6) = R(6) + 164;
        LFS(1, R(5) + 0);
        R(5) = R(5) + 12;
        LFS(0, R(3) + 172);
        FS(3, F(4) - F(3));
        cr_cmp_u(ctx, 0, R(5), R(0));
        FS(0, F(1) - F(0));
        FS(1, F(2) + F(3));
        STFS(R(4) + 28, 0);
        STFS(R(4) + 32, 1);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A1D2E0: not read further (by use): calls ei_1d110, ei_1d140, ei_1d280 */
static void ei_1d2e0(GM_CTX) {
    I2_FN(0x80A1D2E0u);
    NV_R(31, R(3));
    BL(0x80A1D2F8u, hle_fn_3_7A340);
    R(3) = R(31);
    BL(0x80A1D300u, hle_fn_3_7A370);
    R(3) = R(31);
    BL(0x80A1D308u, hle_fn_3_7A4B0);
}

/* 0x80A1D320: not read further (by use): calls removeFromList__13ActivePhysicsFv */
static void ei_1d320(GM_CTX) {
    I2_FN(0x80A1D320u);
    NV_R(31, R(3) + 3356);
    NV_R(30, R(3) + 3684);
    for (;;) {
        R(3) = R(31);
        BL(0x80A1D344u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80A1D370: daEnIbaramushi_c::removeCc (vtable 0x80AEF598 + 0x98) */
static void ei_removeCc(GM_CTX) {
    I2_FN(0x80A1D370u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(3) = R(3) + 328;
    BL(0x80A1D390u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, R(27) + 1716);
    NV_R(30, R(27) + 3356);
    for (;;) {
        NV_R(29, R(31));
        NV_R(28, R(31) + 820);
        for (;;) {
            R(3) = R(29);
            BL(0x80A1D3A8u, hle_removeFromList__13ActivePhysicsFv);
            NV_R(29, R(29) + 164);
            if (CMPU(R(29), R(28)) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 820);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    BL(0x80A1D3C8u, hle_fn_3_7A550);
    R(11) = sp + 32;
}

/* 0x80A1D3E0: daEnIbaramushi_c::reviveCc (vtable 0x80AEF598 + 0x9C) */
static void ei_reviveCc(GM_CTX) {
    I2_FN(0x80A1D3E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(3) = R(3) + 328;
    BL(0x80A1D400u, hle_ActivePhysics_AddToList);
    NV_R(31, R(27) + 1716);
    NV_R(30, R(27) + 3356);
    for (;;) {
        NV_R(29, R(31));
        NV_R(28, R(31) + 820);
        for (;;) {
            R(3) = R(29);
            BL(0x80A1D418u, hle_ActivePhysics_AddToList);
            NV_R(29, R(29) + 164);
            if (CMPU(R(29), R(28)) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 820);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    NV_R(28, gm_u8(R(27) + 3752));
    NV_R(29, R(27) + 3356);
    NV_R(30, R(27) + 3684);
    for (;;) {
        R(0) = R(28) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A1D44Cu, hle_ActivePhysics_AddToList);
        }
        NV_R(29, R(29) + 164);
        NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
        if (CMPU(R(29), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A1D480: not read further (by use): calls clear__13ActivePhysicsFv */
static void ei_1d480(GM_CTX) {
    I2_FN(0x80A1D480u);
    NV_R(31, R(3) + 1716);
    NV_R(30, R(3) + 3356);
    for (;;) {
        NV_R(29, R(31));
        NV_R(28, R(31) + 820);
        for (;;) {
            R(3) = R(29);
            BL(0x80A1D4B4u, hle_clear__13ActivePhysicsFv);
            NV_R(29, R(29) + 164);
            if (CMPU(R(29), R(28)) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 820);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80A1D4F0: not read further (by use): calls clear__13ActivePhysicsFv */
static void ei_1d4f0(GM_CTX) {
    I2_FN(0x80A1D4F0u);
    NV_R(31, R(3) + 3356);
    NV_R(30, R(3) + 3684);
    for (;;) {
        R(3) = R(31);
        BL(0x80A1D514u, hle_clear__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80A1D540: not read further (by use): no calls; fields + 220, + 840, + 1612, + 1660 */
static void ei_1d540(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = gm_u8(R(3) + 840);
    LFS(1, F_64);
    LFS(0, R(3) + AC_SCALE_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(3) + 1612);
    FS(0, F(1) * F(0));
    LFS(1, R(3) + 1660);
    if (CR_BIT(ctx, 2)) {
        if (wm_fge(GM_PASS, 2, 1)) {
            FS(1, F(2) + F(0));
            return;
        }
        FS(1, F(1) + F(0));
        return;
    }
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        FS(1, F(2) - F(0));
        return;
    }
    FS(1, F(1) - F(0));
}

/* 0x80A1D5A0: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 911 */
static void ei_1d5a0(GM_CTX) {
    I2_FN(0x80A1D5A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(0, R(4) + 4);
    NV_R(31, EI_RO_0AD0);
    NV_R(26, R(3));
    LFS(29, R(31) + 712);
    NV_R(27, R(4));
    LFS(31, R(31) + 716);
    NV_R(30, 0);
    FS(28, F(29) + F(0));
    LFS(30, R(31) + 608);
    for (;;) {
        LFS(0, R(27) + 0);
        NV_R(29, 0);
        LFS(27, R(31) + 48);
        NV_R(28, 0);
        FS(26, F(0) - F(30));
        for (;;) {
            if (CMPS(R(28), 0) != 0) break;
            GM_LOOP();
            if (wm_fge(GM_PASS, 27, 29)) {
                FU(27) = FU(29);
                NV_R(28, 1);
            }
            FS(1, F(26) + F(27));
            R(3) = gm_u8(R(26) + 911);
            FU(2) = FU(28);
            BL(0x80A1D648u, hle_getUnitType__5dBc_cFffUc);
            if (CMPS(R(3), 0) != 0) {
                if (CMPU(R(3), 0x2u) != 0) {
                    if (CMPU(R(3), 0x2000u) != 0) {
                        NV_R(29, 1);
                        break;
                    }
                }
            }
            FS(27, F(27) + F(31));
        }
        if (CMPS(R(29), 0) == 0) {
            R(3) = R(30);
        } else {
            NV_R(30, R(30) + 1);
            FS(28, F(28) + F(31));
            if (CMPS(R(30), 2) < 0) { GM_LOOP(); continue; }
            R(3) = R(30);
        }
        R(11) = sp + 32;
        return;
    }
}

/* 0x80A1D6E0: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 911 */
static void ei_1d6e0(GM_CTX) {
    I2_FN(0x80A1D6E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(0, R(4) + 4);
    NV_R(31, EI_RO_0AD0);
    NV_R(27, R(3));
    LFS(29, R(31) + 712);
    NV_R(28, R(4));
    LFS(31, R(31) + 716);
    NV_R(30, 0);
    FS(28, F(0) - F(29));
    LFS(30, R(31) + 608);
    for (;;) {
        LFS(0, R(28) + 0);
        NV_R(29, 0);
        LFS(27, R(31) + 48);
        FS(26, F(0) - F(30));
        for (;;) {
            if (CMPS(R(29), 0) != 0) break;
            GM_LOOP();
            if (wm_fge(GM_PASS, 27, 29)) {
                FU(27) = FU(29);
                NV_R(29, 1);
            }
            FS(1, F(26) + F(27));
            R(3) = gm_u8(R(27) + 911);
            FU(2) = FU(28);
            BL(0x80A1D784u, hle_getUnitType__5dBc_cFffUc);
            R(0) = R(3) & 0x2000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x801Du;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(11) = sp + 32;
                    return;
                }
            }
            FS(27, F(27) + F(31));
        }
        NV_R(30, R(30) - 1);
        FS(28, F(28) - F(31));
        if (CMPS(R(30), -2) <= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(11) = sp + 32;
}

/* 0x80A1D810: not read further (by use): calls ei_1d540, ei_1d5a0, ei_1d6e0 */
static void ei_1d810(GM_CTX) {
    I2_FN(0x80A1D810u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    BL(0x80A1D830u, hle_fn_3_7A770);
    STFS(sp + 8, 1);
    R(3) = R(31);
    R(4) = sp + 8;
    STFS(sp + 12, 31);
    BL(0x80A1D844u, hle_fn_3_7A7D0);
    if (CMPS(R(3), 0) <= 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80A1D858u, hle_fn_3_7A910);
    }
}

/* 0x80A1D870: not read further (by use): calls ei_1d810; fields + 176, + 840, + 3745, + 3747 */
static void ei_1d870(GM_CTX) {
    I2_FN(0x80A1D870u);
    NV_R(31, EI_RO_0AD0);
    R(4) = R(31) + 720;
    NV_R(29, R(3));
    NV_R(30, gm_u8(R(3) + 3747));
    R(5) = gm_u8(R(3) + 3745);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(4) + R(0));
    R(5) = R(5) + 1;
    R(0) = R(5) & 0x1u;
    gm_set_u8(R(3) + 3745, (uint8_t)R(0));
    FS(31, F(1) + F(0));
    FU(1) = FU(31);
    BL(0x80A1D8CCu, hle_fn_3_7AA40);
    R(0) = R(3) + 1;
    if (CMPU(R(0), 0x2u) > 0) {
        R(3) = gm_u8(R(29) + 840);
        R(4) = rotl32(R(30), 1) & 0xFFFFFFFEu;
        R(0) = R(31) + 732;
        R(0) = R(0) + R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = gm_u8(R(3) + R(0));
        gm_set_u8(R(29) + 3748, (uint8_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(29) + 840, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(29) + 840, (uint8_t)R(0));
        }
        R(3) = 0;
        return;
    }
    R(4) = R(31) + 740;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    R(0) = gm_u8(R(4) + R(30));
    STFS(R(29) + AC_POS_Y, 31);
    gm_set_u8(R(29) + 3746, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), -1) == 0) {
            R(0) = 2;
            gm_set_u8(R(29) + 3747, (uint8_t)R(0));
            R(3) = 1;
            return;
        }
        R(0) = 0;
        gm_set_u8(R(29) + 3747, (uint8_t)R(0));
        R(3) = 1;
        return;
    }
    R(0) = 1;
    gm_set_u8(R(29) + 3747, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80A1D980: not read further (by use): calls ei_1d810; fields + 176, + 840, + 3748 */
static void ei_1d980(GM_CTX) {
    I2_FN(0x80A1D980u);
    R(5) = EI_RO_0DB8;
    NV_R(31, R(3));
    NV_R(30, gm_u8(R(3) + 3748));
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    LFS(1, R(3) + AC_POS_Y);
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(6);
    LFS(0, R(4) + R(0));
    FS(31, F(1) + F(0));
    FU(1) = FU(31);
    BL(0x80A1D9D0u, hle_fn_3_7AA40);
    R(0) = R(3) + 1;
    if (CMPU(R(0), 0x2u) > 0) {
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
        }
        R(3) = 0;
        return;
    }
    R(0) = rotl32(R(30), 1) & 0xFFFFFFFEu;
    R(5) = EI_RO_0DE0;
    R(4) = gm_u8(R(31) + 840);
    R(0) = R(5) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    R(0) = gm_u8(R(4) + R(0));
    STFS(R(31) + AC_POS_Y, 31);
    gm_set_u8(R(31) + 3746, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), -1) == 0) {
            R(0) = 2;
            gm_set_u8(R(31) + 3747, (uint8_t)R(0));
            R(3) = 1;
            return;
        }
        R(0) = 0;
        gm_set_u8(R(31) + 3747, (uint8_t)R(0));
        R(3) = 1;
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 3747, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80A1DA80: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 3728 */
static void ei_1da80(GM_CTX) {
    I2_FN(0x80A1DA80u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(30, EI_RO_0AD0);
    NV_R(28, R(3));
    NV_R(29, (int16_t)ld16(base, (R(3) + 3728)));
    st16(base, sp + 10, R(29));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 52);
    FS(1, F(0) * F(1));
    BL(0x80A1DAC4u, hle_SinFIdx__Q24nw4r4mathFf);
    NV_R(31, R(30) + 0);
    R(3) = rotl32(R(29), 1) & 0xFFFFFFFEu;
    LFS(0, R(31) + 12);
    R(0) = R(3) - 16384;
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(28) + 3716, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 52);
    FS(1, F(0) * F(1));
    BL(0x80A1DAF4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(3, R(30) + 56);
    LFS(0, R(31) + 20);
    LFS(2, R(31) + 16);
    FS(5, F(0) - F(3));
    { uint32_t ea_ = (R(30) + 800); FU(0) = ld64(base, ea_); }
    FS(4, F(2) - F(3));
    LFS(2, R(30) + 796);
    F(5) = F(5) * F(0);
    FS(4, F(4) * F(2));
    F(5) = frsp(F(5));
    FS(2, F(4) * F(1));
    FS(0, F(5) * F(1));
    FS(1, F(4) + F(2));
    FS(0, F(5) + F(0));
    FS(1, F(3) + F(1));
    FS(0, F(3) + F(0));
    STFS(R(28) + 3720, 1);
    STFS(R(28) + 3724, 0);
}

/* 0x80A1DB60: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198290; fields + 3754 */
static void ei_1db60(GM_CTX) {
    I2_FN(0x80A1DB60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = R(3);
    R(5) = gm_u8(R(3) + 3754);
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(6) + 172;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) | R(5);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x80A1DB9Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(6) = (int16_t)R(31);
    R(4) = 481;
    R(7) = 0;
    BL(0x80A1DBB4u, fn_80198290);
}

/* 0x80A1DBD0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172 */
static void ei_1dbd0(GM_CTX) {
    I2_FN(0x80A1DBD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(30, F_0_B00);
    NV_R(31, 0);
    FU(31) = FU(30);
    NV_R(30, R(3));
    for (;;) {
        R(4) = R(31);
        R(3) = R(30) + 1348;
        R(5) = sp + 24;
        BL(0x80A1DC18u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 24;
        R(4) = sp + 8;
        BL(0x80A1DC24u, hle_fn_8016F130);
        LFS(1, sp + 8);
        LFS(0, R(30) + AC_POS_X);
        FS(1, F(1) - F(0));
        cr_fcmp(ctx, 0, F(1), F(31));
        if (CR_BIT(ctx, 0)) {
            FU(1) = FU(1) ^ 0x8000000000000000ull;
        }
        cr_fcmp(ctx, 0, F(1), F(30));
        if (CR_BIT(ctx, 1)) {
            FU(30) = FU(1);
        }
        NV_R(31, R(31) + 1);
        if (CMPU(R(31), 0x16u) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0x80AD0000u;
    LFS(0, F_16_D9C);
    cr_fcmp(ctx, 0, F(30), F(0));
    R(0) = ctx->cr;
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(0) = rotl32(R(0), 1) & 0x1u;
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    R(0) = cntlzw(R(0));
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A1DCA0: daEnIbaramushi_c::poisonSplashEffect (vtable 0x80AEF598 + 0xD0) */
static void ei_poisonSplashEffect(GM_CTX) {
    I2_FN(0x80A1DCA0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x80A1DCD0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 643;
    R(6) = 0;
    BL(0x80A1DCE4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(0, R(30) + 0);
    R(4) = 0x80AD0000u;
    STFS(sp + 16, 0);
    R(3) = R(29);
    LFS(0, F_6500);
    LFS(1, R(30) + 4);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A1DD08u, hle_fn_3_7AE00);
    if (CMPS(R(3), 0) != 0) {
        R(5) = sp + 16;
        R(3) = EI_DATA_F55C;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A1DD2Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 0x80430000u;
        LFS(1, R(30) + 0);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 21;
        LFS(2, R(30) + 4);
        BL(0x80A1DD44u, hle_setWaterInWave__5dBg_cFffUc);
    } else {
        R(5) = sp + 16;
        R(3) = EI_DATA_F570;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A1DD64u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 0x80430000u;
        LFS(1, R(30) + 0);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 23;
        LFS(2, R(30) + 4);
        BL(0x80A1DD7Cu, hle_setWaterInWave__5dBg_cFffUc);
    }
}

/* 0x80A1DDA0: daEnIbaramushi_c::createIceActor (vtable 0x80AEF598 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_createIceActor(GM_CTX) {
    I2_FN(0x80A1DDA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 736;
    NV_R(25, R(3));
    NV_R(28, EI_RO_0AD0);
    R(3) = sp + 152;
    R(4) = FN_EI_1E020;
    R(5) = D_809AE280;
    R(6) = 60;
    R(7) = 9;
    BL(0x80A1DE10u, __construct_array_802DC9A0);
    LFS(31, R(28) + 48);
    LFS(29, R(28) + 608);
    NV_R(29, D_80358B60);
    R(0) = 4096;
    gm_set_u32(sp + 152, R(0));
    FS(1, F(29) * F(31));
    LFS(0, R(29) + 8);
    LFS(5, R(25) + 1572);
    NV_R(26, R(28) + 812);
    R(3) = 0x100000u;
    LFS(4, R(25) + 1568);
    FS(2, F(1) / F(0));
    LFS(3, R(28) + 824);
    LFS(1, R(28) + 624);
    NV_R(27, sp + 152);
    LFS(6, R(25) + 1564);
    NV_R(30, R(26) + 6);
    LFS(0, R(28) + 828);
    FS(5, F(5) - F(31));
    FS(3, F(4) - F(3));
    STFS(sp + 156, 6);
    FS(1, F(1) + F(2));
    LFS(27, R(28) + 832);
    STFS(sp + 160, 3);
    LFS(26, R(28) + 836);
    STFS(sp + 164, 5);
    NV_R(31, R(3) + 4096);
    LFS(28, R(28) + 56);
    STFS(sp + 168, 0);
    STFS(sp + 172, 0);
    STFS(sp + 176, 1);
    for (;;) {
        FS(31, F(31) + F(28));
        { uint32_t ea_ = R(27) + 60; st32(base, ea_, R(31)); R(27) = ea_; }
        R(4) = gm_u8(R(26) + 0);
        R(3) = R(25) + 1348;
        R(5) = sp + 104;
        BL(0x80A1DEA8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 104;
        R(4) = R(27) + 4;
        BL(0x80A1DEB4u, hle_fn_8016F130);
        FS(1, F(29) * F(31));
        LFS(0, R(29) + 8);
        NV_R(26, R(26) + 1);
        LFS(2, R(27) + 8);
        cr_cmp_u(ctx, 0, R(26), R(30));
        FS(0, F(1) / F(0));
        FS(1, F(2) - F(27));
        FS(2, F(26) + F(0));
        STFS(R(27) + 8, 1);
        LFS(0, R(27) + 12);
        FS(0, F(0) - F(31));
        STFS(R(27) + 12, 0);
        STFS(R(27) + 16, 26);
        STFS(R(27) + 20, 26);
        STFS(R(27) + 24, 2);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(26, R(28) + 820);
    R(3) = 0x100000u;
    LFS(27, R(28) + 844);
    LFS(28, R(28) + 608);
    NV_R(29, R(26) + 2);
    LFS(29, R(28) + 624);
    NV_R(31, D_80358B60);
    LFS(30, R(28) + 848);
    NV_R(30, R(3) + 4096);
    LFS(26, R(28) + 56);
    for (;;) {
        { uint32_t ea_ = R(27) + 60; st32(base, ea_, R(30)); R(27) = ea_; }
        FS(31, F(31) + F(26));
        R(3) = R(25) + 1348;
        R(5) = sp + 56;
        R(4) = gm_u8(R(26) + 0);
        BL(0x80A1DF38u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, R(28) + 48);
        R(3) = sp + 8;
        LFS(1, R(28) + 840);
        FU(3) = FU(2);
        BL(0x80A1DF4Cu, PSMTXTrans_801C0BD0);
        R(3) = sp + 56;
        R(4) = sp + 8;
        R(5) = R(3);
        BL(0x80A1DF5Cu, PSMTXConcat_801C0540);
        R(3) = sp + 56;
        R(4) = R(27) + 4;
        BL(0x80A1DF68u, hle_fn_8016F130);
        FS(1, F(28) * F(31));
        LFS(0, R(31) + 8);
        NV_R(26, R(26) + 1);
        LFS(2, R(27) + 8);
        cr_cmp_u(ctx, 0, R(26), R(29));
        FS(0, F(1) / F(0));
        FS(1, F(2) - F(27));
        FS(2, F(29) + F(0));
        STFS(R(27) + 8, 1);
        LFS(0, R(27) + 12);
        FS(0, F(0) - F(31));
        STFS(R(27) + 12, 0);
        STFS(R(27) + 16, 30);
        STFS(R(27) + 20, 30);
        STFS(R(27) + 24, 2);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(25) + 1156;
    R(4) = sp + 152;
    R(5) = 9;
    BL(0x80A1DFB8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(28, R(3));
    R(3) = sp + 152;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 9;
    BL(0x80A1DFD4u, __destroy_arr_802DCA98);
    { uint32_t ea_ = (uint32_t)sp + 824; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(28);
    { uint32_t ea_ = (uint32_t)sp + 816; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 808; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 800; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 792; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 784; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 776; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 768; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 760; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 752; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 744; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 736; ctx->f[26].u = ld64(base, ea_); }
    R(11) = sp + 736;
}

/* 0x80A1E020: not read further (by use): no calls */
static void ei_1e020(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_B00);
    STFS(R(3) + 28, 0);
    STFS(R(3) + 32, 0);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 0);
    STFS(R(3) + 44, 0);
    STFS(R(3) + 48, 0);
    STFS(R(3) + 52, 0);
    STFS(R(3) + 56, 0);
}

/* 0x80A1E050: not read further (by use): no calls; fields + 172, + 176, + 180, + 1564, + 1568, + 1572 */
static void ei_1e050(GM_CTX) {
    GM_FN(0x80A1E050u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(5, R(3) + 1572);
    LFS(1, R(3) + AC_POS_Z);
    LFS(4, R(3) + 1568);
    FS(6, F(5) - F(1));
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, F_0_B00);
    FS(7, F(4) - F(0));
    LFS(0, F_128);
    LFS(3, R(3) + 1564);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 12, 7);
    FS(2, F(3) - F(2));
    STFS(sp + 16, 6);
    STFS(sp + 8, 2);
    STFS(R(3) + 1696, 2);
    STFS(R(3) + 1700, 7);
    STFS(R(3) + 1704, 6);
    STFS(R(3) + AC_POS_X, 3);
    STFS(R(3) + AC_POS_Y, 4);
    STFS(R(3) + AC_POS_Z, 5);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
}

/* 0x80A1E0D0: daEnIbaramushi_c::create (vtable 0x80AEF598 + 0x8) */
static void ei_create(GM_CTX) {
    I2_FN(0x80A1E0D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    NV_R(30, EI_RO_0AD0);
    NV_R(29, R(3));
    LFS(0, R(30) + 856);
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = R(3) + 1156;
    BL(0x80A1E110u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(3) = R(29);
    BL(0x80A1E118u, hle_fn_3_79A70);
    R(3) = R(30) + 0;
    LFS(4, R(30) + 48);
    LFS(7, R(3) + 4);
    NV_R(31, 0);
    LFS(6, R(30) + 0);
    R(3) = R(29);
    LFS(5, R(30) + 56);
    LFS(3, R(30) + 860);
    LFS(2, R(30) + 708);
    LFS(1, R(30) + 864);
    LFS(0, R(30) + 852);
    STFS(R(29) + AC_SCALE_X, 6);
    STFS(R(29) + AC_SCALE_Y, 7);
    STFS(R(29) + AC_SCALE_Z, 5);
    STFS(R(29) + AC_SPEED_MAX_X, 4);
    STFS(R(29) + AC_SPEED_MAX_Y, 3);
    STFS(R(29) + 252, 4);
    STFS(R(29) + 800, 4);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    gm_set_u8(R(29) + 877, (uint8_t)R(31));
    BL(0x80A1E174u, hle_fn_3_7ACB0);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 3700;
    BL(0x80A1E180u, hle_fn_8016A000);
    LFS(1, R(30) + 48);
    R(3) = R(29);
    LFS(0, R(30) + 56);
    STFS(R(29) + 1696, 1);
    STFS(R(29) + 1700, 1);
    STFS(R(29) + 1704, 1);
    STFS(R(29) + 1708, 0);
    STFS(R(29) + 1712, 0);
    BL(0x80A1E1A4u, hle_fn_3_79DD0);
    R(3) = R(29);
    BL(0x80A1E1ACu, hle_fn_3_79ED0);
    R(3) = R(29) + 3684;
    BL(0x80A1E1B4u, hle_fn_3_79520);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(4) = 10;
    gm_set_u8(R(29) + 3738, (uint8_t)R(31));
    R(3) = R(29);
    R(5) = rotl32(R(0), 28) & 0x1u;
    R(0) = R(5) + 1;
    gm_set_u8(R(29) + 3753, (uint8_t)R(4));
    gm_set_u8(R(29) + 3754, (uint8_t)R(4));
    gm_set_u8(R(29) + 3749, (uint8_t)R(0));
    gm_set_u8(R(29) + 3750, (uint8_t)R(0));
    BL(0x80A1E1E0u, hle_fn_3_79D00);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EI_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A1E204u, hle_fn_3_7A510);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A1E230: daEnIbaramushi_c::execute (vtable 0x80AEF598 + 0x20) */
static void ei_execute(GM_CTX) {
    I2_FN(0x80A1E230u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A1E24Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A1E25Cu, hle_fn_3_7A6B0);
        R(3) = R(31);
        BL(0x80A1E264u, hle_fn_3_7A720);
        R(3) = 1;
        return;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(3) = R(5) + 2768;
    LFS(1, F_1_AD0);
    LFS(2, R(3) + 4);
    R(3) = R(31) + 916;
    LFS(0, F_1_B08);
    STFS(R(31) + AC_SCALE_X, 1);
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 3744);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t a_ = R(0); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            st16(base, (R(31) + 3728), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + 3728));
            R(0) = (int16_t)ld16(base, (R(31) + 3730));
            R(0) = R(3) + R(0);
            st16(base, (R(31) + 3728), R(0));
        }
        gm_set_u8(R(31) + 3744, (uint8_t)R(4));
        R(3) = R(31);
        BL(0x80A1E2E0u, hle_fn_3_7ACB0);
    }
    R(3) = gm_u8(R(31) + 3743);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 3743, (uint8_t)R(0));
    }
    R(3) = R(31);
    BL(0x80A1E2FCu, hle_fn_3_7A510);
    R(0) = 0;
    gm_set_u8(R(31) + 3738, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x80A1E30Cu, hle_fn_3_7A6B0);
    R(3) = R(31);
    BL(0x80A1E314u, hle_fn_3_7A720);
    R(3) = 1;
}

/* 0x80A1E330: daEnIbaramushi_c::draw (vtable 0x80AEF598 + 0x2C) */
static void ei_draw(GM_CTX) {
    I2_FN(0x80A1E330u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A1E360: daEnIbaramushi_c::doDelete (vtable 0x80AEF598 + 0x14) */
static void ei_doDelete(GM_CTX) {
    I2_FN(0x80A1E360u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A1E390: daEnIbaramushi_c::finalUpdate (vtable 0x80AEF598 + 0x5C) */
static void ei_finalUpdate(GM_CTX) {
    hle_fn_3_79F40(ctx, base); return;
}

/* 0x80A1E3A0: daEnIbaramushi_c::Normal_VsPlHitCheck (vtable 0x80AEF598 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A1E3A0u);
    gptr sp = gm_frame_sp;
    R(0) = R(3) + 328;
    cr_cmp_u(ctx, 0, R(0), R(4));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
        BL(0x80A1E3E0u, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 224);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1E3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x80A1E410u, hle_fn_3_79660);
                return;
            }
            R(3) = R(28);
            R(4) = R(29);
            R(5) = R(30);
            BL(0x80A1E424u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
            return;
        }
        if (CMPS(R(3), 1) == 0) {
            LFS(0, R(28) + AC_SPEED_Y);
            LFS(1, R(28) + AC_SPEED_X);
            R(3) = R(28);
            STFS(sp + 8, 1);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = DEN_C_STATEID_DIEFUMI;
            STFS(sp + 12, 0);
            R(7) = 1;
            BL(0x80A1E45Cu, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
            return;
        }
        if (CMPS(R(3), 3) != 0) {
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80A1E478u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
        return;
    }
    BL(0x80A1E480u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x80A1E4A0: daEnIbaramushi_c::Normal_VsYoshiHitCheck (vtable 0x80AEF598 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A1E4A0u);
    gptr sp = gm_frame_sp;
    R(0) = R(3) + 328;
    cr_cmp_u(ctx, 0, R(0), R(4));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
        BL(0x80A1E4E0u, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(5) = R(30);
            BL(0x80A1E4F8u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
            return;
        }
        if (CMPS(R(3), 1) != 0) {
            return;
        }
        LFS(0, R(28) + AC_SPEED_Y);
        LFS(1, R(28) + AC_SPEED_X);
        R(3) = R(28);
        STFS(sp + 8, 1);
        R(4) = R(31);
        R(5) = sp + 8;
        R(6) = DEN_C_STATEID_DIEFUMI;
        STFS(sp + 12, 0);
        R(7) = 1;
        BL(0x80A1E530u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        return;
    }
    BL(0x80A1E538u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
}

/* 0x80A1E560: daEnIbaramushi_c::hitCallback_Slip (vtable 0x80AEF598 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80A1E570: daEnIbaramushi_c::hitCallback_WireNet (vtable 0x80AEF598 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_WireNet(GM_CTX) {
    R(3) = 0;
}

/* 0x80A1E580: daEnIbaramushi_c::hitCallback_Spin (vtable 0x80AEF598 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_Spin(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A1E590: daEnIbaramushi_c::hitCallback_HipAttk (vtable 0x80AEF598 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_HipAttk(GM_CTX) {
    R(0) = R(3) + 328;
    if (CMPU(R(0), R(4)) == 0) {
        collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150(ctx, base); return;
    }
    R(3) = 0;
}

/* 0x80A1E5B0: daEnIbaramushi_c::hitCallback_PenguinSlide (vtable 0x80AEF598 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x80A1E5B0u);
    R(6) = 0;
    R(0) = R(3) + 328;
    if (CMPU(R(0), R(4)) == 0) {
        BL(0x80A1E5D0u, collisionCatA_PenguinMario__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FCC0);
        R(6) = 1;
    }
    R(3) = R(6);
}

/* 0x80A1E5F0: daEnIbaramushi_c::hitCallback_Cannon (vtable 0x80AEF598 + 0x128; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_Cannon(GM_CTX) {
    I2_FN(0x80A1E5F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = R(3) + 328;
    NV_R(26, R(3));
    cr_cmp_u(ctx, 0, R(0), R(4));
    NV_R(27, R(4));
    NV_R(28, R(5));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(26);
        R(3) = sp + 20;
        BL(0x80A1E630u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(1, sp + 20);
        NV_R(30, 0);
        LFS(0, F_4);
        NV_R(31, 0x80430000u);
        LFS(2, sp + 28);
        FS(0, F(1) - F(0));
        LFS(1, sp + 24);
        STFS(sp + 12, 1);
        LFS(31, F_8_D98);
        STFS(sp + 20, 0);
        STFS(sp + 8, 0);
        STFS(sp + 16, 2);
        for (;;) {
            LFS(0, sp + 20);
            NV_R(29, 0);
            STFS(sp + 8, 0);
            for (;;) {
                R(3) = gm_u32(R(31) - 25280);
                R(4) = sp + 8;
                R(5) = 5;
                R(6) = 0;
                BL(0x80A1E688u, fn_80066740);
                LFS(0, sp + 8);
                NV_R(29, R(29) + 1);
                cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
                FS(0, F(0) + F(31));
                STFS(sp + 8, 0);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            LFS(0, sp + 12);
            NV_R(30, R(30) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
            FS(0, F(0) + F(31));
            STFS(sp + 12, 0);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(28);
        BL(0x80A1E6C8u, collisionCat11_PipeCannon__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F9D0);
    } else {
        R(3) = 1;
    }
    R(11) = sp + 64;
}

/* 0x80A1E6F0: daEnIbaramushi_c::block_hit_init (vtable 0x80AEF598 + 0x64) */
static void ei_block_hit_init(GM_CTX) {
    return;
}

/* 0x80A1E700: daEnIbaramushi_c::hitCallback_Shell (vtable 0x80AEF598 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A1E700u);
    R(6) = 0;
    R(0) = R(3) + 328;
    if (CMPU(R(0), R(4)) == 0) {
        BL(0x80A1E720u, collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700);
        R(6) = 1;
    }
    R(3) = R(6);
}

/* 0x80A1E740: daEnIbaramushi_c::hitCallback_Fire (vtable 0x80AEF598 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A1E740u);
    R(0) = R(3) + 328;
    if (CMPU(R(0), R(4)) == 0) {
        BL(0x80A1E75Cu, collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A08D0);
    } else {
        BL(0x80A1E764u, fn_80097E50);
    }
    R(3) = 1;
}

/* 0x80A1E780: daEnIbaramushi_c::isQuakeDamage (vtable 0x80AEF598 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_isQuakeDamage(GM_CTX) {
    I2_FN(0x80A1E780u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E7B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A1E7E0: daEnIbaramushi_c::initializeState_Wait (its StateID's, sinit) */
static void ei_initializeState_Wait(GM_CTX) {
    I2_FN(0x80A1E7E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_0AD0);
    R(5) = R(31) + 392;
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 3745);
    R(0) = gm_u8(R(3) + 3748);
    R(3) = R(3) + 1344;
    R(6) = ((int32_t)R(4) * 20);
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(6);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A1E824u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A1E83Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 56);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A1E84Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = R(31) + 0;
    R(3) = R(30) + 1412;
    LFS(1, R(4) + 8);
    BL(0x80A1E85Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E870u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 48);
    R(3) = R(30) + 1412;
    BL(0x80A1E87Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(0) = 3;
    gm_set_u8(R(30) + 3752, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A1E8A0u, hle_fn_3_79F40);
    R(3) = R(30);
    BL(0x80A1E8A8u, hle_fn_3_7A080);
}

/* 0x80A1E8C0: daEnIbaramushi_c::finalizeState_Wait (its StateID's, sinit) */
static void ei_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A1E8D0: daEnIbaramushi_c::executeState_Wait (its StateID's, sinit) */
static void ei_executeState_Wait(GM_CTX) {
    I2_FN(0x80A1E8D0u);
    NV_R(31, R(3));
    BL(0x80A1E8E8u, hle_fn_3_79D00);
    R(0) = gm_u8(R(31) + 3738);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 3744);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + 3745);
            R(3) = 16;
            gm_set_u8(R(31) + 3744, (uint8_t)R(3));
            R(3) = 2048;
            if (CMPS(R(0), 0) != 0) {
                R(3) = -2048;
            }
            st16(base, (R(31) + 3730), R(3));
            R(3) = R(31);
            R(4) = 0;
            R(5) = 1;
            BL(0x80A1E930u, hle_fn_3_79BD0);
            R(3) = R(31);
            BL(0x80A1E938u, hle_fn_3_7AD90);
        }
    }
    R(3) = gm_u8(R(31) + 3742);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 3742, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x80A1E954u, hle_fn_3_79F40);
        R(3) = R(31);
        BL(0x80A1E95Cu, hle_fn_3_7A080);
        return;
    }
    R(3) = R(31) + 1412;
    R(4) = EI_RO_0AD0;
    LFS(1, R(4) + 8);
    BL(0x80A1E974u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 1412;
    BL(0x80A1E97Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A1E98Cu, hle_fn_3_7ABB0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EI_SID_WALK;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1E9B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1412;
        LFS(1, F_0_B00);
        BL(0x80A1E9C4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(3) = R(31);
        BL(0x80A1E9CCu, hle_fn_3_79F40);
        R(3) = R(31);
        BL(0x80A1E9D4u, hle_fn_3_7A080);
        return;
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1E9ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A1E9F4u, hle_fn_3_79F40);
    R(3) = R(31);
    BL(0x80A1E9FCu, hle_fn_3_7A080);
}

/* 0x80A1EA10: daEnIbaramushi_c::initializeState_Walk (its StateID's, sinit) */
static void ei_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A1EA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EI_RO_0AD0);
    R(0) = gm_u8(R(3) + 840);
    R(7) = R(30) + 104;
    R(4) = gm_u8(R(3) + 3745);
    R(5) = gm_u8(R(3) + 3746);
    R(8) = ((int32_t)R(0) * 144);
    R(0) = gm_u8(R(3) + 3747);
    R(6) = ((int32_t)R(4) * 72);
    R(4) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = R(7) + R(8);
    R(5) = ((int32_t)R(5) * 24);
    R(0) = R(6) + R(0);
    R(0) = R(5) + R(0);
    R(5) = R(4) + R(0);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = R(5) + 4;
    gm_set_u32(R(3) + 1556, R(5));
    R(3) = R(3) + 1344;
    BL(0x80A1EA80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A1EA98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 56);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80A1EAA8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 56);
    R(3) = R(31) + 1412;
    BL(0x80A1EAB4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1EAC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 48);
    R(3) = R(31) + 1412;
    BL(0x80A1EAD4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(5) = R(30) + 80;
    R(4) = 0;
    LFS(31, R(5) + 0);
    R(5) = R(5) + 4;
    R(0) = gm_u8(R(31) + 3749);
    R(3) = R(31);
    FU(1) = FU(31);
    gm_set_u8(R(31) + 3739, (uint8_t)R(4));
    gm_set_u8(R(31) + 3740, (uint8_t)R(4));
    gm_set_u8(R(31) + 3750, (uint8_t)R(0));
    gm_set_u32(R(31) + 1560, R(5));
    BL(0x80A1EB04u, hle_fn_3_7A1D0);
    FU(1) = FU(31);
    R(3) = R(31);
    BL(0x80A1EB10u, hle_fn_3_7A270);
    R(3) = gm_u8(R(31) + 840);
    R(4) = R(30) + 72;
    R(5) = gm_u8(R(31) + 3745);
    R(0) = 1;
    R(6) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(3) = gm_u8(R(31) + 3752);
    R(4) = R(4) + R(6);
    R(4) = gm_u8(R(5) + R(4));
    R(6) = R(31) + 3356;
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = ~(R(0) | R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = R(3) & R(0);
    gm_set_u8(R(31) + 3752, (uint8_t)R(0));
    R(4) = ((int32_t)R(4) * 164);
    R(3) = R(6) + R(4);
    BL(0x80A1EB54u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31);
    BL(0x80A1EB5Cu, hle_fn_3_79F40);
    R(3) = R(31);
    BL(0x80A1EB64u, hle_fn_3_7A080);
}

/* 0x80A1EB90: daEnIbaramushi_c::finalizeState_Walk (its StateID's, sinit) */
static void ei_finalizeState_Walk(GM_CTX) {
    R(0) = gm_u8(R(3) + 3749);
    gm_set_u8(R(3) + 3750, (uint8_t)R(0));
}

/* 0x80A1EBA0: daEnIbaramushi_c::executeState_Walk (its StateID's, sinit) */
static void ei_executeState_Walk(GM_CTX) {
    I2_FN(0x80A1EBA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(23, R(3));
    NV_R(25, EI_BSS_5F78);
    NV_R(26, EI_RO_0AD0);
    BL(0x80A1EBECu, hle_fn_3_79D00);
    R(0) = gm_u8(R(23) + 3738);
    NV_R(24, gm_u8(R(23) + 3750));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(23) + 3744);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(23) + 3745);
            R(3) = 16;
            gm_set_u8(R(23) + 3744, (uint8_t)R(3));
            R(5) = 2048;
            if (CMPS(R(0), 0) != 0) {
                R(5) = -2048;
            }
            R(3) = R(26) + 80;
            R(4) = gm_u32(R(23) + 1560);
            R(0) = R(3) + 8;
            if (CMPU(R(4), R(0)) == 0) {
                R(5) = (uint32_t)-(int32_t)R(5);
            }
            R(3) = R(26) + 80;
            R(4) = gm_u32(R(23) + 1560);
            R(0) = R(3) + 8;
            st16(base, (R(23) + 3730), R(5));
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u8(R(23) + 3739);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(23) + 3712);
                    R(3) = R(23) + 1412;
                    BL(0x80A1EC6Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 0;
                    gm_set_u8(R(23) + 3739, (uint8_t)R(0));
                }
                R(3) = gm_u8(R(23) + 3745);
                R(4) = 3;
                R(0) = gm_u8(R(23) + 840);
                R(3) = R(3) + 1;
                gm_set_u8(R(23) + 1464, (uint8_t)R(4));
                R(3) = R(3) & 0x1u;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u8(R(23) + 3745, (uint8_t)R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(23) + 840, (uint8_t)R(0));
                } else {
                    R(0) = 0;
                    gm_set_u8(R(23) + 840, (uint8_t)R(0));
                }
                R(3) = gm_u8(R(23) + 840);
                R(4) = R(26) + 104;
                R(0) = gm_u8(R(23) + 3745);
                R(9) = R(26) + 80;
                R(5) = ((int32_t)R(3) * 144);
                R(7) = gm_u8(R(23) + 3747);
                R(8) = gm_u8(R(23) + 3746);
                R(3) = R(23);
                gm_set_u8(R(23) + 3747, (uint8_t)R(8));
                R(6) = ((int32_t)R(0) * 72);
                R(0) = R(4) + R(5);
                gm_set_u8(R(23) + 3746, (uint8_t)R(7));
                R(4) = rotl32(R(8), 3) & 0xFFFFFFF8u;
                R(5) = ((int32_t)R(7) * 24);
                R(0) = R(6) + R(0);
                R(0) = R(5) + R(0);
                R(4) = R(4) + R(0);
                R(0) = R(4) + 4;
                gm_set_u32(R(23) + 1556, R(0));
                { uint32_t ea_ = R(9) + 4; F(1) = ctx->ps1[1] = ldfs(base, ea_); R(9) = ea_; }
                gm_set_u32(R(23) + 1560, R(9));
                BL(0x80A1ED04u, hle_fn_3_7A1D0);
                R(3) = gm_u8(R(23) + 840);
                R(6) = 1;
                R(0) = R(26) + 72;
                R(4) = gm_u8(R(23) + 3745);
                R(5) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                R(3) = gm_u8(R(23) + 3752);
                R(0) = R(0) + R(5);
                gm_set_u8(R(23) + 3740, (uint8_t)R(6));
                R(4) = gm_u8(R(4) + R(0));
                R(5) = R(23) + 3356;
                { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(6) << s_; }
                R(0) = ~(R(0) | R(0));
                R(0) = R(0) & 0xFFu;
                R(0) = R(3) & R(0);
                gm_set_u8(R(23) + 3752, (uint8_t)R(0));
                R(4) = ((int32_t)R(4) * 164);
                R(3) = R(5) + R(4);
                BL(0x80A1ED4Cu, hle_removeFromList__13ActivePhysicsFv);
            } else {
                NV_R(24, 2);
                gm_set_u8(R(23) + 3750, (uint8_t)R(24));
            }
            R(3) = R(23);
            R(4) = 0;
            R(5) = 1;
            BL(0x80A1ED68u, hle_fn_3_79BD0);
            R(3) = R(23);
            BL(0x80A1ED70u, hle_fn_3_7AD90);
        }
    }
    R(3) = gm_u8(R(23) + 3742);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(23) + 3742, (uint8_t)R(0));
        R(3) = R(23);
        BL(0x80A1ED8Cu, hle_fn_3_79F40);
        R(3) = R(23);
        BL(0x80A1ED94u, hle_fn_3_7A080);
        R(11) = sp + 96;
        return;
    }
    LFS(29, R(26) + 48);
    NV_R(31, R(26) + 80);
    LFS(31, R(26) + 872);
    NV_R(20, R(25) + 324);
    LFS(30, R(26) + 868);
    NV_R(30, R(26) + 72);
    NV_R(22, 0);
    NV_R(27, 3);
    NV_R(28, 1);
    NV_R(29, 0x80430000u);
    NV_R(21, 0x80AF0000u);
    for (;;) {
        R(0) = gm_u8(R(23) + 3739);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(23);
            BL(0x80A1EDD8u, hle_fn_3_7A2D0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(23) + 1560);
                R(0) = R(31) + 8;
                if (CMPU(R(3), R(0)) == 0) {
                    R(3) = R(23) + 1412;
                    BL(0x80A1EDF8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                    STFS(R(23) + 3712, 1);
                    R(3) = R(23);
                    STFS(R(23) + AC_SPEED_X, 29);
                    gm_set_u8(R(23) + 3752, (uint8_t)R(27));
                    R(12) = gm_u32(R(23) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 156);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A1EE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u8(R(23) + 3739, (uint8_t)R(28));
                    R(3) = sp + 16;
                    R(4) = R(23) + AC_POS_X;
                    NV_R(19, gm_u32(R(29) - 25252));
                    BL(0x80A1EE2Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(19);
                    R(5) = sp + 16;
                    R(4) = 482;
                    R(6) = 0;
                    BL(0x80A1EE40u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                    R(3) = gm_u8(R(23) + 840);
                    R(0) = gm_u8(R(25) + 320);
                    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(4) = gm_u8(R(23) + 3745);
                    R(3) = R(30) + R(3);
                    R(0) = (int8_t)R(0);
                    CR0(ctx, R(0));
                    R(0) = gm_u8(R(4) + R(3));
                    R(0) = ((int32_t)R(0) * 12);
                    R(3) = R(23) + R(0);
                    LFS(0, R(3) + 1676);
                    LFS(1, R(3) + 1680);
                    LFS(2, R(3) + 1672);
                    FS(0, F(0) - F(30));
                    STFS(sp + 24, 2);
                    STFS(sp + 32, 1);
                    STFS(sp + 28, 0);
                    if (CR_BIT(ctx, 2)) {
                        STFS(R(25) + 324, 31);
                        STFS(R(20) + 4, 31);
                        STFS(R(20) + 8, 31);
                        gm_set_u8(R(25) + 320, (uint8_t)R(28));
                    }
                    R(3) = R(21) - 2684;
                    R(5) = sp + 24;
                    R(7) = R(25) + 324;
                    R(4) = 0;
                    R(6) = 0;
                    BL(0x80A1EEACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                }
            }
        }
        R(3) = R(23);
        BL(0x80A1EEB4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(23) + 1412;
        BL(0x80A1EEBCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_14 = 0;
        if (CR_BIT(ctx, 2)) {
            skip_14 = 1;
        }
        int skip_15 = 0;
        if (!skip_14) {
            NV_R(19, gm_u32(R(23) + 1560));
            R(0) = R(31) + 8;
            if (CMPU(R(19), R(0)) < 0) {
                R(4) = gm_u32(R(23) + 1556);
                R(3) = R(23) + 1344;
                R(0) = R(4) + 4;
                gm_set_u32(R(23) + 1556, R(0));
                R(4) = gm_u32(R(4) + 0);
                BL(0x80A1EEECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 12, R(3));
                R(3) = R(23) + 1412;
                R(4) = R(23) + 1348;
                R(5) = sp + 12;
                R(6) = 1;
                BL(0x80A1EF04u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, R(26) + 56);
                R(3) = R(23) + 1348;
                R(4) = R(23) + 1412;
                BL(0x80A1EF14u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                LFS(1, R(26) + 56);
                R(3) = R(23) + 1412;
                BL(0x80A1EF20u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(12) = gm_u32(R(23) + 1348);
                R(3) = R(23) + 1348;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1EF34u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(23) + 3740);
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, R(26) + 48);
                    R(3) = R(23) + 1412;
                    BL(0x80A1EF4Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                }
                LFS(28, R(19) + 0);
                R(0) = R(19) + 4;
                R(3) = R(23);
                FU(1) = FU(28);
                gm_set_u32(R(23) + 1560, R(0));
                BL(0x80A1EF64u, hle_fn_3_7A1D0);
                FU(1) = FU(28);
                R(3) = R(23);
                BL(0x80A1EF70u, hle_fn_3_7A270);
                R(0) = gm_u8(R(23) + 3740);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(23);
                    BL(0x80A1EF84u, hle_fn_3_7A2D0);
                }
                gm_set_u8(R(23) + 3740, (uint8_t)R(22));
                R(3) = R(23);
                BL(0x80A1EF90u, hle_fn_3_79F40);
                R(3) = R(23);
                BL(0x80A1EF98u, hle_fn_3_7A080);
                skip_15 = 1;
            }
            if (!skip_15) {
                R(3) = R(23);
                BL(0x80A1EFA4u, hle_fn_3_7AAA0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(23) + 840);
                    R(7) = R(26) + 104;
                    R(4) = gm_u8(R(23) + 3745);
                    R(3) = R(23) + 1344;
                    R(8) = ((int32_t)R(0) * 144);
                    R(5) = gm_u8(R(23) + 3746);
                    R(0) = gm_u8(R(23) + 3747);
                    R(6) = ((int32_t)R(4) * 72);
                    R(4) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                    R(0) = R(7) + R(8);
                    R(5) = ((int32_t)R(5) * 24);
                    R(0) = R(6) + R(0);
                    R(0) = R(5) + R(0);
                    R(5) = R(4) + R(0);
                    R(4) = gm_u32(R(4) + R(0));
                    R(5) = R(5) + 4;
                    gm_set_u32(R(23) + 1556, R(5));
                    BL(0x80A1EFF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 8, R(3));
                    R(3) = R(23) + 1412;
                    R(4) = R(23) + 1348;
                    R(5) = sp + 8;
                    R(6) = 1;
                    BL(0x80A1F00Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                    LFS(1, R(26) + 56);
                    R(3) = R(23) + 1348;
                    R(4) = R(23) + 1412;
                    BL(0x80A1F01Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    LFS(1, R(26) + 56);
                    R(3) = R(23) + 1412;
                    BL(0x80A1F028u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    R(12) = gm_u32(R(23) + 1348);
                    R(3) = R(23) + 1348;
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A1F03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(1, R(26) + 48);
                    R(3) = R(23) + 1412;
                    BL(0x80A1F048u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = gm_u8(R(23) + 3749);
                    R(4) = 0;
                    gm_set_u8(R(23) + 3739, (uint8_t)R(4));
                    R(5) = R(31) + 4;
                    R(3) = R(23);
                    gm_set_u8(R(23) + 3740, (uint8_t)R(4));
                    gm_set_u8(R(23) + 3750, (uint8_t)R(0));
                    LFS(28, R(31) + 0);
                    FU(1) = FU(28);
                    gm_set_u32(R(23) + 1560, R(5));
                    BL(0x80A1F074u, hle_fn_3_7A1D0);
                    FU(1) = FU(28);
                    R(3) = R(23);
                    BL(0x80A1F080u, hle_fn_3_7A270);
                    R(3) = gm_u8(R(23) + 840);
                    R(4) = R(26) + 72;
                    R(5) = gm_u8(R(23) + 3745);
                    R(0) = 1;
                    R(6) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(3) = gm_u8(R(23) + 3752);
                    R(4) = R(4) + R(6);
                    R(4) = gm_u8(R(5) + R(4));
                    R(6) = R(23) + 3356;
                    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
                    R(0) = ~(R(0) | R(0));
                    R(0) = R(0) & 0xFFu;
                    R(0) = R(3) & R(0);
                    gm_set_u8(R(23) + 3752, (uint8_t)R(0));
                    R(4) = ((int32_t)R(4) * 164);
                    R(3) = R(6) + R(4);
                    BL(0x80A1F0C4u, hle_removeFromList__13ActivePhysicsFv);
                    R(3) = R(23);
                    BL(0x80A1F0CCu, hle_fn_3_79F40);
                    R(3) = R(23);
                    BL(0x80A1F0D4u, hle_fn_3_7A080);
                    break;
                }
                R(12) = gm_u32(R(23) + FB_VTABLE);
                R(3) = R(23);
                R(4) = R(25) + 16;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A1F0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                break;
            }
        }
        if (!skip_15) {
            R(12) = gm_u32(R(23) + 1348);
            R(3) = R(23) + 1348;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1F108u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(23);
            BL(0x80A1F110u, hle_fn_3_79F40);
            R(3) = R(23);
            BL(0x80A1F118u, hle_fn_3_7A080);
        }
        { uint32_t a_ = R(24); R(24) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(24) < a_; }
        CR0(ctx, R(24));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(11) = sp + 96;
}

/* 0x80A1F160: daEnIbaramushi_c::initializeState_DieFumi (vtable 0x80AEF598 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A1F160u);
    NV_R(31, R(3));
    BL(0x80A1F178u, hle_fn_3_7B280);
    R(3) = R(31) + 3684;
    R(4) = 1;
    BL(0x80A1F184u, hle_fn_3_79630);
    R(3) = R(31);
    R(4) = 1;
    R(5) = 0;
    BL(0x80A1F194u, hle_fn_3_79BD0);
    R(3) = R(31);
    BL(0x80A1F19Cu, dieFumi_Begin__5dEn_cFv_800A1470);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x80A1F1C0: daEnIbaramushi_c::finalizeState_DieFumi (vtable 0x80AEF598 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x80A1F1D0: daEnIbaramushi_c::executeState_DieFumi (vtable 0x80AEF598 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A1F1D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_0AD0);
    NV_R(28, R(3));
    BL(0x80A1F1FCu, hle_fn_3_79D00);
    NV_R(30, (int16_t)ld16(base, (R(28) + 3736)));
    R(3) = R(28);
    R(4) = (int16_t)ld16(base, (R(28) + AC_ANGLE_X));
    NV_R(29, R(30));
    NV_R(30, R(30) + 4096);
    R(0) = R(4) + 768;
    st16(base, (R(28) + 3736), R(30));
    st16(base, (R(28) + AC_ANGLE_X), R(0));
    BL(0x80A1F220u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80A1F228u, hle_doSpriteMovement);
    LFS(1, R(31) + 56);
    R(3) = R(28);
    R(4) = R(28) + AC_POS_X;
    BL(0x80A1F238u, hle_DoStuffAndMarkDead);
    R(3) = R(28) + 3684;
    BL(0x80A1F240u, hle_fn_3_79540);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 52);
    FS(1, F(0) * F(1));
    BL(0x80A1F258u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 876);
    R(0) = (int16_t)R(30);
    CR0(ctx, R(0));
    LFS(0, R(31) + 56);
    FS(2, F(2) * F(1));
    FS(1, F(0) + F(2));
    FS(0, F(0) - F(2));
    STFS(R(28) + 1708, 1);
    STFS(R(28) + 1712, 0);
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(29), 0) < 0) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EI_SID_DIEFUMIFALL;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1F2A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A1F2C0: daEnIbaramushi_c::initializeState_DieFumiFall (its StateID's, sinit) */
static void ei_initializeState_DieFumiFall(GM_CTX) {
    return;
}

/* 0x80A1F2D0: daEnIbaramushi_c::finalizeState_DieFumiFall (its StateID's, sinit) */
static void ei_finalizeState_DieFumiFall(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A1F2E0: daEnIbaramushi_c::executeState_DieFumiFall (its StateID's, sinit) */
static void ei_executeState_DieFumiFall(GM_CTX) {
    I2_FN(0x80A1F2E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_0AD0);
    NV_R(29, R(3));
    BL(0x80A1F308u, hle_fn_3_79D00);
    NV_R(30, (int16_t)ld16(base, (R(29) + 3736)));
    R(3) = R(29);
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    NV_R(30, R(30) + 2048);
    st16(base, (R(29) + 3736), R(30));
    R(0) = R(4) + 768;
    st16(base, (R(29) + AC_ANGLE_X), R(0));
    BL(0x80A1F328u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A1F330u, hle_doSpriteMovement);
    LFS(1, R(31) + 56);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x80A1F340u, hle_DoStuffAndMarkDead);
    R(3) = R(29) + 3684;
    BL(0x80A1F348u, hle_fn_3_79540);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 52);
    FS(1, F(0) * F(1));
    BL(0x80A1F360u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 880);
    LFS(0, R(31) + 56);
    FS(2, F(2) * F(1));
    FS(1, F(0) + F(2));
    FS(0, F(0) - F(2));
    STFS(R(29) + 1708, 1);
    STFS(R(29) + 1712, 0);
}

/* 0x80A1F3A0: daEnIbaramushi_c::initializeState_DieFall (vtable 0x80AEF598 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A1F3A0u);
    NV_R(31, R(3));
    BL(0x80A1F3B8u, hle_fn_3_7B280);
    R(3) = R(31) + 3684;
    R(4) = 0;
    BL(0x80A1F3C4u, hle_fn_3_79630);
    R(0) = 1;
    gm_set_u8(R(31) + 3741, (uint8_t)R(0));
    R(3) = R(31);
    R(4) = 1;
    R(5) = 0;
    BL(0x80A1F3DCu, hle_fn_3_79BD0);
    R(3) = R(31);
    BL(0x80A1F3E4u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x80A1F400: daEnIbaramushi_c::finalizeState_DieFall (vtable 0x80AEF598 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A1F410: daEnIbaramushi_c::executeState_DieFall (vtable 0x80AEF598 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A1F410u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_0AD0);
    NV_R(30, R(3));
    BL(0x80A1F434u, hle_fn_3_79D00);
    R(3) = R(30);
    BL(0x80A1F43Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A1F444u, hle_doSpriteMovement);
    LFS(1, R(31) + 56);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80A1F454u, hle_DoStuffAndMarkDead);
    R(3) = R(30) + 3684;
    BL(0x80A1F45Cu, hle_fn_3_79540);
    R(4) = (int16_t)ld16(base, (R(30) + 3734));
    R(3) = sp + 8;
    R(4) = R(4) + 4096;
    st16(base, (R(30) + 3734), R(4));
    st16(base, sp + 8, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 52);
    FS(1, F(0) * F(1));
    BL(0x80A1F480u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 884);
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(30) + 3732), R(0));
}

/* 0x80A1F4B0: not read further (by use): calls PSMTXCopy, applyRotationY__4mMtxFPs, PSMTXTrans, PSMTXConcat, PSMTXScale; fields + 4 */
static void ei_1f4b0(GM_CTX) {
    I2_FN(0x80A1F4B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x15u);
    NV_R(31, EI_RO_0AD0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t a_ = sp; R(4) = a_ + 0x1F8u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x80A1F4F8u, PSMTXCopy_801C0500);
        }
        R(3) = gm_u32(R(28) + FB_PARAM);
        R(0) = gm_u8(R(3) + 3741);
        if (CMPS(R(0), 0) != 0) {
            R(0) = (int16_t)ld16(base, (R(3) + 3732));
            R(3) = sp + 504;
            st16(base, sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x80A1F51Cu, hle_applyRotationY__4mMtxFPs);
        }
        LFS(1, R(31) + 48);
        R(3) = sp + 312;
        R(4) = gm_u32(R(28) + FB_PARAM);
        FU(3) = FU(1);
        LFS(2, R(4) + 3716);
        BL(0x80A1F534u, PSMTXTrans_801C0BD0);
        R(3) = sp + 504;
        R(4) = sp + 312;
        R(5) = R(3);
        BL(0x80A1F544u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(28) + FB_PARAM);
        R(3) = sp + 264;
        LFS(1, R(31) + 56);
        LFS(3, R(4) + 3720);
        LFS(2, R(4) + 3724);
        BL(0x80A1F55Cu, PSMTXScale_801C0C60);
        R(3) = sp + 504;
        R(4) = sp + 264;
        R(5) = R(3);
        BL(0x80A1F56Cu, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(30) + 0);
        R(3) = sp + 504;
        BL(0x80A1F578u, PSMTXCopy_801C0500);
        return;
    }
    R(3) = R(31) + 448;
    R(6) = R(3) + 16;
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(4), R(0)) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x1C8u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(5) + 0);
                BL(0x80A1F5A4u, PSMTXCopy_801C0500);
            }
            LFS(2, R(31) + 48);
            R(3) = sp + 216;
            R(4) = gm_u32(R(28) + FB_PARAM);
            FU(3) = FU(2);
            LFS(1, R(4) + 3688);
            BL(0x80A1F5BCu, PSMTXTrans_801C0BD0);
            R(3) = sp + 456;
            R(4) = sp + 216;
            R(5) = R(3);
            BL(0x80A1F5CCu, PSMTXConcat_801C0540);
            R(4) = gm_u32(R(30) + 0);
            R(3) = sp + 456;
            BL(0x80A1F5D8u, PSMTXCopy_801C0500);
        } else {
            R(3) = R(3) + 1;
            if (CMPU(R(3), R(6)) < 0) { GM_LOOP(); continue; }
        }
        R(3) = gm_u32(R(28) + FB_PARAM);
        R(0) = gm_u8(R(3) + 3741);
        if (CMPS(R(0), 0) != 0) {
            if (CMPU(R(29), 0x1u) == 0) {
                { uint32_t a_ = sp; R(4) = a_ + 0x198u; ctx->xer_ca = R(4) < a_; }
                CR0(ctx, R(4));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(30) + 0);
                    BL(0x80A1F610u, PSMTXCopy_801C0500);
                }
                LFS(2, R(31) + 48);
                R(3) = sp + 168;
                LFS(1, R(31) + 888);
                FU(3) = FU(2);
                BL(0x80A1F624u, PSMTXTrans_801C0BD0);
                R(3) = sp + 408;
                R(4) = sp + 168;
                R(5) = R(3);
                BL(0x80A1F634u, PSMTXConcat_801C0540);
                R(5) = gm_u32(R(28) + FB_PARAM);
                R(3) = sp + 408;
                R(4) = sp + 12;
                R(0) = (int16_t)ld16(base, (R(5) + 3732));
                st16(base, sp + 12, R(0));
                BL(0x80A1F64Cu, hle_applyRotationY__4mMtxFPs);
                LFS(2, R(31) + 48);
                R(3) = sp + 120;
                LFS(1, R(31) + 892);
                FU(3) = FU(2);
                BL(0x80A1F660u, PSMTXTrans_801C0BD0);
                R(3) = sp + 408;
                R(4) = sp + 120;
                R(5) = R(3);
                BL(0x80A1F670u, PSMTXConcat_801C0540);
                R(4) = gm_u32(R(30) + 0);
                R(3) = sp + 408;
                BL(0x80A1F67Cu, PSMTXCopy_801C0500);
            } else {
                if (CMPU(R(29), 0xBu) == 0) {
                    { uint32_t a_ = sp; R(4) = a_ + 0x168u; ctx->xer_ca = R(4) < a_; }
                    CR0(ctx, R(4));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(30) + 0);
                        BL(0x80A1F698u, PSMTXCopy_801C0500);
                    }
                    LFS(2, R(31) + 48);
                    R(3) = sp + 72;
                    LFS(1, R(31) + 888);
                    FU(3) = FU(2);
                    BL(0x80A1F6ACu, PSMTXTrans_801C0BD0);
                    R(3) = sp + 360;
                    R(4) = sp + 72;
                    R(5) = R(3);
                    BL(0x80A1F6BCu, PSMTXConcat_801C0540);
                    R(5) = gm_u32(R(28) + FB_PARAM);
                    R(3) = sp + 360;
                    R(4) = sp + 8;
                    R(0) = (int16_t)ld16(base, (R(5) + 3732));
                    st16(base, sp + 8, R(0));
                    BL(0x80A1F6D4u, hle_applyRotationY__4mMtxFPs);
                    LFS(2, R(31) + 48);
                    R(3) = sp + 24;
                    LFS(1, R(31) + 892);
                    FU(3) = FU(2);
                    BL(0x80A1F6E8u, PSMTXTrans_801C0BD0);
                    R(3) = sp + 360;
                    R(4) = sp + 24;
                    R(5) = R(3);
                    BL(0x80A1F6F8u, PSMTXConcat_801C0540);
                    R(4) = gm_u32(R(30) + 0);
                    R(3) = sp + 360;
                    BL(0x80A1F704u, PSMTXCopy_801C0500);
                }
            }
        }
        return;
    }
}

/* 0x80A1F730: daEnIbaramushi_c::dtor (vtable 0x80AEF598 + 0x48) */
static void ei_dtor(GM_CTX) {
    I2_FN(0x80A1F730u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80090000u);
        R(5) = 164;
        R(4) = R(31) - 15776;
        R(6) = 2;
        R(3) = R(3) + 3356;
        BL(0x80A1F770u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1716;
        R(4) = R(31) - 15776;
        R(5) = 164;
        R(6) = 10;
        BL(0x80A1F784u, __destroy_arr_802DCA98);
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 1672;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 2;
        BL(0x80A1F79Cu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1576;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 8;
        BL(0x80A1F7B0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1512;
        R(4) = -1;
        BL(0x80A1F7BCu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1468;
        R(4) = -1;
        BL(0x80A1F7C8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A1F7D8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A1F7E4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A1F7F0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A1F7FCu, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80A1F80Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A1F830: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ei_sinit(GM_CTX) {
    I2_FN(0x80A1F830u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(27, EI_PROFILE);
    R(3) = R(27) + 1360;
    NV_R(24, gm_u32(R(27) + 1360));
    R(6) = R(27) + 1372;
    R(5) = R(27) + 1384;
    R(12) = gm_u32(R(3) + 4);
    NV_R(26, EI_BSS_5F78);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(27) + 1540;
    R(10) = gm_u32(R(27) + 1372);
    R(3) = R(26) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1384);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(24));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A1F8B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(24, gm_u32(sp + 176));
    NV_R(28, EI_DATA_F9F8);
    R(12) = gm_u32(sp + 180);
    NV_R(29, 0x80A20000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(29) - 944;
    R(10) = gm_u32(sp + 164);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(26) + 16, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A1F91Cu, __register_global_object_809A2E40);
    R(3) = R(27) + 1396;
    R(6) = R(27) + 1408;
    R(5) = R(27) + 1420;
    NV_R(24, gm_u32(R(27) + 1396));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1572;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 1408);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1420);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(24));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A1F97Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(29) - 944;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(26) + 80, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A1F9D8u, __register_global_object_809A2E40);
    R(5) = R(27) + 1432;
    R(4) = R(27) + 1444;
    R(3) = R(27) + 1456;
    R(11) = gm_u32(R(27) + 1432);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 1604);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1444);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1456);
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
    BL(0x80A1FA34u, hle_fn_3_7CF50);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 140;
    BL(0x80A1FA44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 140;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, EI_DATA_F9C4);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80A20000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) - 848;
    R(8) = gm_u32(sp + 100);
    R(5) = R(26) + 128;
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80A1FAB0u, __register_global_object_809A2E40);
    R(3) = R(27) + 1468;
    R(6) = R(27) + 1480;
    R(5) = R(27) + 1492;
    NV_R(25, gm_u32(R(27) + 1468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 1480);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1492);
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
    BL(0x80A1FB10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(29) - 944;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(26) + 208, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A1FB6Cu, __register_global_object_809A2E40);
    R(5) = R(27) + 1504;
    R(4) = R(27) + 1516;
    R(3) = R(27) + 1528;
    R(11) = gm_u32(R(27) + 1504);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1680);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1516);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1528);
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
    BL(0x80A1FBC8u, hle_fn_3_7CF40);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = R(26) + 268;
    BL(0x80A1FBD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 268;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 848;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 256;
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
    gm_set_u32(R(26) + 268, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A1FC38u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* 0x80A1FD10: not read further (by use): no calls */
static void ei_1fd10(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A1FD20: not read further (by use): no calls */
static void ei_1fd20(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x80A20010: the profile's build (EN_ICEBROS): new daEnIceBros_c, its constructor inlined (the vtable 0x80AEFA44) */
static void eni_build(GM_CTX) {
    I2_FN(0x80A20010u);
    R(3) = 2128;
    BL(0x80A20030u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A20040u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80302414;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A20054u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A20064u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A20070u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENI_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A2009Cu, hle___ct__12mAllocator_cFv);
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
        BL(0x80A200D4u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = ENI_VTABLE;
        R(0) = 3;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
        gm_set_u32(R(30) + 2124, R(0));
    }
    R(3) = R(30);
}

/* 0x80A20130: not read further (by use): no calls; fields + 176, + 792, + 796 */
static void eni_20130(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = 0x80AD0000u;
    LFS(2, F_16_E6C);
    LFS(3, R(6) + 60);
    LFS(4, R(6) + 68);
    FS(0, F(3) - F(2));
    LFS(1, R(3) + AC_POS_Y);
    FS(7, F(3) - F(4));
    LFS(5, R(6) + 56);
    LFS(6, R(6) + 64);
    LFS(4, F_2_E68);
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

/* 0x80A201D0: not read further (by use): no calls; fields + 1812 */
static void eni_201d0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1812);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = ENI_RO_0E70;
    LFS(0, F_0_E78);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A20200: not read further (by use): calls rndInt__8dGameComFUl */
static void eni_20200(GM_CTX) {
    I2_FN(0x80A20200u);
    NV_R(31, R(3));
    R(3) = 8;
    BL(0x80A2021Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = ENI_RO_0E80;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(31) + 1760, R(0));
}

/* 0x80A20250: daEnIceBros_c::hitCallback_Ice (vtable 0x80AEFA44 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void eni_hitCallback_Ice(GM_CTX) {
    R(6) = gm_u32(R(5) + 4);
    R(0) = ld16(base, (R(6) + 8));
    if (CMPU(R(0), 0x76u) == 0) {
        R(6) = gm_u32(R(6) + 988);
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(6), R(0)) == 0) {
            R(3) = 1;
            return;
        }
    }
    hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics(ctx, base); return;
}

/* 0x80A2027C: (empty; no StateID or vtable here refers to it) (by use) */
static void eni_noop_2027c(GM_CTX) {
    return;
}

/* 0x80A20280: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 0, + 840, + 911 */
static void eni_20280(GM_CTX) {
    I2_FN(0x80A20280u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A202A0u, hle_fn_8016F130);
    R(0) = gm_u8(R(31) + 840);
    R(5) = sp + 8;
    R(7) = gm_u8(R(31) + 911);
    R(3) = 118;
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(6) = 0;
    R(4) = (rotl32(R(7), 0) & 0x3u) | (R(4) & ~0x3u);
    R(7) = 0;
    BL(0x80A202C4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(3) + 988, R(0));
    }
}

/* 0x80A202F0: not read further (by use): calls isFoot__5dBc_cFv, rndInt__8dGameComFUl; fields + 96, + 2124 */
static void eni_202f0(GM_CTX) {
    I2_FN(0x80A202F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2124);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 2124, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 2;
        gm_set_u32(R(3) + 1776, R(0));
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80352BF4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20334u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(3) + 492;
    BL(0x80A20340u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENI_SID_JUMPATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20364u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 3;
        BL(0x80A2036Cu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 2;
        gm_set_u32(R(31) + 2124, R(0));
    }
}

/* 0x80A20390: daEnIceBros_c::initializeState_JumpAttack (its StateID's, sinit) */
static void eni_initializeState_JumpAttack(GM_CTX) {
    I2_FN(0x80A20390u);
    gptr sp = gm_frame_sp;
    R(4) = ENI_DATA_FA3C;
    NV_R(31, ENI_RO_0E60);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A203C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A203D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 64);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A203E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1412;
    BL(0x80A203F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 24);
    R(0) = 1;
    LFS(0, R(31) + 72);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A20430: daEnIceBros_c::finalizeState_JumpAttack (its StateID's, sinit) */
static void eni_finalizeState_JumpAttack(GM_CTX) {
    return;
}

/* 0x80A20440: daEnIceBros_c::executeState_JumpAttack (its StateID's, sinit) */
static void eni_executeState_JumpAttack(GM_CTX) {
    I2_FN(0x80A20440u);
    NV_R(31, ENI_RO_0E60);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A2047Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30);
            BL(0x80A20508u, hle_HandleYSpeed);
            LFS(1, R(30) + AC_SPEED_Y);
            LFS(0, R(31) + 24);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(30) + AC_SPEED_Y, 0);
            }
            R(3) = R(30);
            BL(0x80A20524u, hle_doSpriteMovement);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 716);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A20538u; ppc_call_indirect(ctx, base, ctx->ctr); }
            FU(31) = FU(1);
            R(3) = R(30) + 1412;
            BL(0x80A20544u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            cr_fcmp(ctx, 0, F(1), F(31));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 752);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A20560u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 3;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30);
            BL(0x80A20574u, hle_HandleYSpeed);
            R(3) = R(30);
            BL(0x80A2057Cu, hle_doSpriteMovement);
            R(3) = R(30) + 492;
            BL(0x80A20584u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(31) + 24);
                STFS(R(30) + AC_SPEED_Y, 0);
                R(3) = R(30);
                R(4) = D_80352CB4;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A205B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80A204A4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A204ACu, hle_doSpriteMovement);
    R(3) = R(30) + 1412;
    BL(0x80A204B4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 76);
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(1, R(31) + 24);
        R(3) = R(30) + 1412;
        BL(0x80A204D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    LFS(0, R(30) + AC_SPEED_Y);
    LFS(1, R(31) + 68);
    if (!wm_fle(GM_PASS, 0, 1)) {
        return;
    }
    R(3) = R(30) + 1412;
    BL(0x80A204ECu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 24);
    R(0) = 2;
    STFS(R(30) + AC_SPEED_Y, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A205D0: not read further (by use): no calls */
static void eni_205d0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_24);
}

/* 0x80A205E0: a tail call to fn_3_7D4B0 (no StateID or vtable here refers to it) (by use) */
static void eni_thunk_205e0(GM_CTX) {
    hle_fn_3_7D4B0(ctx, base); return;
}

/* 0x80A205F0: (empty; no StateID or vtable here refers to it) (by use) */
static void eni_noop_205f0(GM_CTX) {
    return;
}

/* 0x80A20600: not read further (by use): no calls */
static void eni_20600(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 1764, R(0));
}

/* 0x80A20610: not read further (by use): calls rndInt__8dGameComFUl */
static void eni_20610(GM_CTX) {
    I2_FN(0x80A20610u);
    NV_R(31, R(3));
    R(3) = 50;
    BL(0x80A2062Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 50;
    gm_set_u32(R(31) + 1756, R(0));
}

/* 0x80A20650: (empty; no StateID or vtable here refers to it) (by use) */
static void eni_noop_20650(GM_CTX) {
    return;
}

/* 0x80A20660: not read further (by use): no calls */
static void eni_20660(GM_CTX) {
    R(3) = 3;
}

/* 0x80A20670: daEnIceBros_c::dtor (vtable 0x80AEFA44 + 0x48) */
static void eni_dtor(GM_CTX) {
    I2_FN(0x80A20670u);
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
            BL(0x80A206B8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A206CCu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80A206D8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A206E8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A206F4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A20700u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A2070Cu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A2071Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A20740: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eni_sinit(GM_CTX) {
    I2_FN(0x80A20740u);
    gptr sp = gm_frame_sp;
    R(7) = ENI_PROFILE;
    R(3) = R(7) + 872;
    R(6) = R(7) + 884;
    R(5) = R(7) + 896;
    R(4) = R(7) + 908;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 872));
    R(10) = gm_u32(R(7) + 884);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 24792;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 896);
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
    BL(0x80A207C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 24792;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, ENI_DATA_FDE0);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A20850;
    R(9) = gm_u32(sp + 24);
    R(5) = ENI_BSS_60C8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 24792, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A20830u, __register_global_object_809A2E40);
}

/* 0x80A209D0: the profile's build (EN_ICICLE): new daEnIcicle_c, its constructor inlined (the vtable 0x80AEFF08) */
static void ei2_build(GM_CTX) {
    I2_FN(0x80A209D0u);
    R(3) = 1576;
    BL(0x80A209F0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A20A00u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1320;
        R(4) = EI2_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A20A14u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A20A24u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A20A30u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EI2_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A20A58u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A20A90: daEnIcicle_c::create (vtable 0x80AEFF08 + 0x8) */
static void ei2_create(GM_CTX) {
    I2_FN(0x80A20A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, EI2_BSS_6108);
    NV_R(29, EI2_RO_0EB8);
    NV_R(28, R(3));
    R(5) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 1516, R(31));
    R(0) = rotl32(R(5), 4) & 0xFu;
    CR0(ctx, R(0));
    R(4) = R(5) & 0xFu;
    gm_set_u32(R(3) + 1552, R(4));
    gm_set_u32(R(3) + 1556, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 1560, R(31));
        R(4) = 0;
        BL(0x80A20AECu, hle_fn_3_7E630);
        st16(base, (R(28) + 1280), R(31));
        R(3) = R(28);
        R(4) = R(30) + 16;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(0) = rotl32(R(5), 8) & 0xFu;
    gm_set_u32(R(3) + 1560, R(0));
    BL(0x80A20B18u, hle_fn_3_7E2C0);
    R(0) = gm_u32(R(28) + 1560);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(29) + 112);
        R(3) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(4) = R(30) + 336;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(29) + 116);
        R(3) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(4) = R(30) + 272;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(28) + 1552);
    LFS(0, R(29) + 120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(28) + 792, 0);
    STFS(R(28) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(28);
        R(3) = R(28) + 328;
        R(5) = R(29) + 40;
        BL(0x80A20BA0u, hle_ActivePhysics_InitWithStruct);
        LFS(3, R(29) + 124);
        R(0) = 3;
        LFS(2, R(29) + 128);
        R(4) = R(28);
        LFS(1, R(29) + 132);
        R(3) = R(28) + 492;
        LFS(0, R(29) + 112);
        R(5) = R(29) + 16;
        gm_set_u8(R(28) + 486, (uint8_t)R(0));
        R(6) = 0;
        R(7) = 0;
        STFS(R(28) + 392, 3);
        STFS(R(28) + 396, 2);
        STFS(R(28) + 400, 1);
        STFS(R(28) + 404, 0);
        BL(0x80A20BE0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = R(29) + 76;
    BL(0x80A20BF4u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(29) + 124);
    R(0) = 3;
    LFS(2, R(29) + 128);
    R(4) = R(28);
    LFS(1, R(29) + 132);
    R(3) = R(28) + 492;
    LFS(0, R(29) + 112);
    R(5) = R(29) + 28;
    gm_set_u8(R(28) + 486, (uint8_t)R(0));
    R(6) = 0;
    R(7) = 0;
    STFS(R(28) + 392, 3);
    STFS(R(28) + 396, 2);
    STFS(R(28) + 400, 1);
    STFS(R(28) + 404, 0);
    BL(0x80A20C34u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A20C60: daEnIcicle_c::execute (vtable 0x80AEFF08 + 0x20) */
static void ei2_execute(GM_CTX) {
    I2_FN(0x80A20C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A20C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1556);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1472);
        R(3) = R(31) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A20CB4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A20CD0: daEnIcicle_c::draw (vtable 0x80AEFF08 + 0x2C) */
static void ei2_draw(GM_CTX) {
    I2_FN(0x80A20CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1556);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(3) + 180);
        R(4) = sp + 20;
        LFS(1, R(3) + 176);
        R(5) = 1;
        LFS(2, R(3) + 172);
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        st16(base, sp + 20, R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        st16(base, sp + 22, R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        st16(base, sp + 24, R(0));
        LFS(0, R(3) + 1544);
        R(3) = sp + 28;
        FS(0, F(2) + F(0));
        STFS(sp + 28, 0);
        BL(0x80A20D3Cu, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = R(31) + 124;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x80A20D50u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 22);
        R(3) = R(31) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A20D64u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 20);
        R(3) = R(31) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A20D78u, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 24);
        R(3) = R(31) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A20D8Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1352;
        R(4) = R(31) + 124;
        BL(0x80A20D98u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1352;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80A20DA4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1352;
        R(4) = 0;
        BL(0x80A20DB0u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(31) + 1352;
        R(5) = sp + 40;
        R(4) = 1;
        BL(0x80A20DC0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 84);
        R(3) = R(31) + 1352;
        LFS(1, sp + 68);
        LFS(0, sp + 52);
        STFS(R(31) + 1532, 0);
        STFS(R(31) + 1536, 1);
        STFS(R(31) + 1540, 2);
        R(12) = gm_u32(R(31) + 1352);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x80A20E10: daEnIcicle_c::doDelete (vtable 0x80AEFF08 + 0x14) */
static void ei2_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A20E20: daEnIcicle_c::setDeathInfo_Quake (vtable 0x80AEFF08 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_setDeathInfo_Quake(GM_CTX) {
    if (CMPS(R(4), 1) != 0) return;
    R(0) = gm_u32(R(3) + 1556);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EI2_SID_PARENTDEL;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = EI2_SID_DOWNMOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A20E64: (empty; no StateID or vtable here refers to it) (by use) */
static void ei2_noop_20e64(GM_CTX) {
    return;
}

/* 0x80A20E70: not read further (by use): no calls */
static void ei2_20e70(GM_CTX) {
    I2_FN(0x80A20E70u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A20ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A20EF0: daEnIcicle_c::Normal_VsPlHitCheck (vtable 0x80AEFF08 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A20EF0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A20F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A20F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A20F70: daEnIcicle_c::hitCallback_Slip (vtable 0x80AEFF08 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80A20F70u);
    R(4) = R(5);
    BL(0x80A20F84u, hle_fn_3_7E0A0);
    R(3) = 1;
}

/* 0x80A20FA0: daEnIcicle_c::hitCallback_Shell (vtable 0x80AEFF08 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A20FA0u);
    R(6) = gm_u32(R(5) + 4);
    R(0) = ld16(base, (R(6) + 8));
    if (CMPU(R(0), 0x1A2u) == 0) {
        BL(0x80A20FC0u, hle_fn_3_7E690);
        R(3) = 1;
    } else {
        BL(0x80A20FCCu, collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700);
    }
}

/* 0x80A20FE0: daEnIcicle_c::hitCallback_HipAttk (vtable 0x80AEFF08 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A20FE0u);
    R(4) = R(5);
    BL(0x80A20FF4u, hle_fn_3_7E0A0);
    R(3) = 1;
}

/* 0x80A21010: daEnIcicle_c::hitCallback_YoshiHipAttk (vtable 0x80AEFF08 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A21010u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A21048u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A21074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A21090: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1552 (by use) */
static void ei2_createModel_1090(GM_CTX) {
    I2_FN(0x80A21090u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1320;
    NV_R(30, EI2_PROFILE);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A210D4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 132;
    R(3) = R(3) + 4;
    BL(0x80A210ECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(31) + 1552);
    R(4) = R(30) + 56;
    gm_set_u32(R(31) + 1348, R(3));
    R(3) = R(31) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A21108u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(28, R(3));
    R(3) = R(31) + 1352;
    R(4) = sp + 24;
    R(5) = R(31) + 1320;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2112Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1352;
    BL(0x80A21134u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(31) + 1552);
    R(4) = R(30) + 88;
    R(3) = R(31) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A2114Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 1416;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(28));
    R(5) = sp + 16;
    R(6) = R(31) + 1320;
    R(7) = 0;
    BL(0x80A21170u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(29));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x80A21188u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, 0x80AD0000u);
    R(3) = R(31) + 1352;
    LFS(1, F_1_F28);
    R(4) = R(31) + 1416;
    BL(0x80A2119Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(31) + 1552);
    R(4) = R(30) + 96;
    R(3) = R(31) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A211B4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 1472;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(28));
    R(5) = sp + 8;
    R(6) = R(31) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A211DCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(30));
    R(3) = R(31) + 1472;
    R(4) = R(31) + 1352;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A211F8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(29) + 3880);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 1472;
    BL(0x80A21208u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1472;
    LFS(1, F_0_F2C);
    R(4) = 0;
    BL(0x80A2121Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(31) + 1320;
    BL(0x80A21224u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A21250: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1552 (by use) */
static void ei2_setAnim_1250(GM_CTX) {
    I2_FN(0x80A21250u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1552);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(5) = EI2_DATA_FEC0;
        R(3) = R(3) + 1348;
        R(4) = gm_u32(R(5) + R(31));
        BL(0x80A21294u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    } else {
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(5) = EI2_DATA_FED8;
        R(3) = R(3) + 1348;
        R(4) = gm_u32(R(5) + R(31));
        BL(0x80A212B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    }
    gm_set_u32(sp + 8, R(3));
    R(4) = EI2_RO_0F48;
    R(3) = R(29) + 1416;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    BL(0x80A212D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1352;
    LFS(1, F_1_F28);
    R(4) = R(29) + 1416;
    BL(0x80A212E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 3880);
    R(3) = R(29) + 1416;
    BL(0x80A212F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 1568, R(30));
}

/* 0x80A21310: not read further (by use): calls fn_800944C0 */
static void ei2_21310(GM_CTX) {
    R(3) = R(3) + 1532;
    fn_800944C0(ctx, base); return;
}

/* 0x80A21320: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void ei2_21320(GM_CTX) {
    I2_FN(0x80A21320u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(31, F_64_EC0);
    NV_R(31, 0x80430000u);
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u8(R(31) - 25432);
        R(0) = R(30) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A21370u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                LFS(2, R(3) + 172);
                LFS(0, R(28) + AC_POS_X);
                LFS(1, R(3) + 176);
                FS(3, F(2) - F(0));
                STFS(sp + 16, 2);
                LFS(0, R(3) + 180);
                STFS(sp + 24, 0);
                FU(2) = FU(3) & ~0x8000000000000000ull;
                STFS(sp + 20, 1);
                F(0) = frsp(F(2));
                STFS(sp + 8, 0);
                if (wm_fle(GM_PASS, 0, 31)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A21400: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 4, + 911 */
static void ei2_21400(GM_CTX) {
    I2_FN(0x80A21400u);
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = rotl32(R(4), 24) & 0xFF000000u;
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(3) | 0x10000000u;
    R(8) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(5) = R(3) | R(0);
    R(6) = R(31) + AC_POS_X;
    R(3) = 339;
    BL(0x80A2143Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1516, R(0));
    }
}

/* 0x80A21460: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, fn_80092830, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv; fields + 172, + 176, + 180, + 1552 (by use) */
static void ei2_effect_1460(GM_CTX) {
    I2_FN(0x80A21460u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI2_RO_0EB8);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    R(0) = gm_u32(R(3) + 1552);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 152);
        LFS(0, R(31) + 156);
        FS(1, F(2) - F(1));
        FS(0, F(2) - F(0));
        STFS(sp + 44, 1);
        STFS(sp + 32, 0);
    } else {
        LFS(1, R(31) + 160);
        LFS(0, R(31) + 164);
        FS(1, F(2) - F(1));
        FS(0, F(2) - F(0));
        STFS(sp + 44, 1);
        STFS(sp + 32, 0);
    }
    LFS(0, R(31) + 168);
    STFS(sp + 16, 0);
    R(3) = EI2_DATA_FEE0;
    R(5) = sp + 28;
    R(7) = sp + 16;
    STFS(sp + 20, 0);
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 24, 0);
    BL(0x80A21514u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = sp + 28;
    R(3) = EI2_DATA_FEF4;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A21530u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 0x80430000u;
    R(4) = sp + 40;
    R(3) = gm_u32(R(3) - 24856);
    R(5) = 3;
    R(6) = -1;
    BL(0x80A21548u, fn_80092830);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    BL(0x80A2155Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 730;
    R(6) = 0;
    BL(0x80A21570u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(0, R(31) + 116);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_Y, 0);
    BL(0x80A21580u, hle_Delete__7fBase_cFv);
}

/* 0x80A215A0: daEnIcicle_c::initializeState_ParentWait (its StateID's, sinit) */
static void ei2_initializeState_ParentWait(GM_CTX) {
    return;
}

/* 0x80A215B0: daEnIcicle_c::finalizeState_ParentWait (its StateID's, sinit) */
static void ei2_finalizeState_ParentWait(GM_CTX) {
    return;
}

/* 0x80A215C0: daEnIcicle_c::executeState_ParentWait (its StateID's, sinit) */
static void ei2_executeState_ParentWait(GM_CTX) {
    I2_FN(0x80A215C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1516);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 1560);
        BL(0x80A215E8u, hle_fn_3_7E630);
        return;
    }
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) == 0) {
        BL(0x80A215FCu, hle_fn_3_7E550);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EI2_SID_PARENTCHILDDEL;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A21620u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A21640: daEnIcicle_c::initializeState_ParentChildDel (its StateID's, sinit) */
static void ei2_initializeState_ParentChildDel(GM_CTX) {
    I2_FN(0x80A21640u);
    R(3) = gm_u32(R(3) + 1516);
    BL(0x80A21654u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1564, R(0));
    }
}

/* 0x80A21680: daEnIcicle_c::finalizeState_ParentChildDel (its StateID's, sinit) */
static void ei2_finalizeState_ParentChildDel(GM_CTX) {
    return;
}

/* 0x80A21690: daEnIcicle_c::executeState_ParentChildDel (its StateID's, sinit) */
static void ei2_executeState_ParentChildDel(GM_CTX) {
    I2_FN(0x80A21690u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1516);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x80A216B8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1516, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = EI2_SID_PARENTCREATEWAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A216E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A21700: daEnIcicle_c::initializeState_ParentCreateWait (its StateID's, sinit) */
static void ei2_initializeState_ParentCreateWait(GM_CTX) {
    R(0) = 30;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80A21710: daEnIcicle_c::finalizeState_ParentCreateWait (its StateID's, sinit) */
static void ei2_finalizeState_ParentCreateWait(GM_CTX) {
    return;
}

/* 0x80A21720: daEnIcicle_c::executeState_ParentCreateWait (its StateID's, sinit) */
static void ei2_executeState_ParentCreateWait(GM_CTX) {
    I2_FN(0x80A21720u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1560, R(0));
        R(4) = 1;
        BL(0x80A21750u, hle_fn_3_7E630);
        R(0) = 240;
        st16(base, (R(31) + 1280), R(0));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = EI2_SID_PARENTWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A21774u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A21790: daEnIcicle_c::initializeState_ParentDel (its StateID's, sinit) */
static void ei2_initializeState_ParentDel(GM_CTX) {
    return;
}

/* 0x80A217A0: daEnIcicle_c::finalizeState_ParentDel (its StateID's, sinit) */
static void ei2_finalizeState_ParentDel(GM_CTX) {
    return;
}

/* 0x80A217B0: daEnIcicle_c::executeState_ParentDel (its StateID's, sinit) */
static void ei2_executeState_ParentDel(GM_CTX) {
    return;
}

/* 0x80A217C0: daEnIcicle_c::initializeState_AnmWait (its StateID's, sinit) */
static void ei2_initializeState_AnmWait(GM_CTX) {
    return;
}

/* 0x80A217D0: daEnIcicle_c::finalizeState_AnmWait (its StateID's, sinit) */
static void ei2_finalizeState_AnmWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1552);
    R(5) = EI2_RO_0EB8;
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(5) + 40;
        LFS(4, R(4) + 8);
        LFS(5, R(4) + 12);
        LFS(6, R(4) + 4);
    } else {
        R(4) = R(5) + 76;
        LFS(4, R(4) + 8);
        LFS(5, R(4) + 12);
        LFS(6, R(4) + 4);
    }
    LFS(3, R(5) + 124);
    LFS(2, R(5) + 128);
    LFS(1, R(5) + 132);
    LFS(0, R(5) + 112);
    STFS(R(3) + 364, 4);
    STFS(R(3) + 368, 5);
    STFS(R(3) + 360, 6);
    STFS(R(3) + 392, 3);
    STFS(R(3) + 396, 2);
    STFS(R(3) + 400, 1);
    STFS(R(3) + 404, 0);
}

/* 0x80A21840: daEnIcicle_c::executeState_AnmWait (its StateID's, sinit) */
static void ei2_executeState_AnmWait(GM_CTX) {
    I2_FN(0x80A21840u);
    NV_R(31, EI2_RO_0EB8);
    NV_R(30, R(3));
    LFS(1, R(31) + 172);
    LFS(31, R(3) + AC_SCALE_X);
    LFS(0, R(31) + 112);
    FS(31, F(31) + F(1));
    if (wm_fge(GM_PASS, 31, 0)) {
        R(12) = gm_u32(R(3) + 96);
        FU(31) = FU(0);
        R(4) = EI2_SID_DOWNWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A218A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    STFS(R(30) + AC_SCALE_X, 31);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_Y, 31);
    STFS(R(30) + AC_SCALE_Z, 31);
    BL(0x80A218B4u, hle_fn_3_7E540);
    R(0) = gm_u32(R(30) + 1552);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 40;
        LFS(2, R(3) + 8);
        LFS(1, R(3) + 12);
        LFS(0, R(3) + 4);
        FS(4, F(2) * F(31));
        FS(5, F(1) * F(31));
        FS(6, F(0) * F(31));
    } else {
        R(3) = R(31) + 76;
        LFS(2, R(3) + 8);
        LFS(1, R(3) + 12);
        LFS(0, R(3) + 4);
        FS(4, F(2) * F(31));
        FS(5, F(1) * F(31));
        FS(6, F(0) * F(31));
    }
    LFS(1, R(31) + 124);
    R(3) = R(30) + 328;
    LFS(0, R(31) + 128);
    FS(3, F(1) * F(31));
    LFS(1, R(31) + 132);
    FS(2, F(0) * F(31));
    LFS(0, R(31) + 112);
    STFS(R(30) + 364, 4);
    STFS(R(30) + 368, 5);
    STFS(R(30) + 360, 6);
    STFS(R(30) + 392, 3);
    STFS(R(30) + 396, 2);
    STFS(R(30) + 400, 1);
    STFS(R(30) + 404, 0);
    BL(0x80A21938u, hle_ActivePhysics_AddToList);
}

/* 0x80A21960: daEnIcicle_c::initializeState_DownWait (its StateID's, sinit) */
static void ei2_initializeState_DownWait(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x80A21970: daEnIcicle_c::finalizeState_DownWait (its StateID's, sinit) */
static void ei2_finalizeState_DownWait(GM_CTX) {
    return;
}

/* 0x80A21980: daEnIcicle_c::executeState_DownWait (its StateID's, sinit) */
static void ei2_executeState_DownWait(GM_CTX) {
    I2_FN(0x80A21980u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1564);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EI2_SID_VIBRATION;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A219B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A219C0u, hle_fn_3_7E540);
}

/* 0x80A219E0: daEnIcicle_c::initializeState_Vibration (its StateID's, sinit) */
static void ei2_initializeState_Vibration(GM_CTX) {
    return;
}

/* 0x80A219F0: daEnIcicle_c::finalizeState_Vibration (its StateID's, sinit) */
static void ei2_finalizeState_Vibration(GM_CTX) {
    return;
}

/* 0x80A21A00: daEnIcicle_c::executeState_Vibration (its StateID's, sinit) */
static void ei2_executeState_Vibration(GM_CTX) {
    I2_FN(0x80A21A00u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A21A30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1416;
    BL(0x80A21A38u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EI2_SID_DOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A21A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x80A21A74u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 729;
    R(7) = 0;
    BL(0x80A21A8Cu, fn_80199390);
    R(3) = R(29);
    BL(0x80A21A94u, hle_fn_3_7E540);
}

/* 0x80A21AB0: daEnIcicle_c::initializeState_DownMove (its StateID's, sinit) */
static void ei2_initializeState_DownMove(GM_CTX) {
    R(4) = 1;
    R(5) = EI2_RO_0EB8;
    LFS(2, R(5) + 116);
    LFS(1, R(5) + 176);
    LFS(0, R(5) + 180);
    STFS(R(3) + 1544, 2);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    hle_fn_3_7E480(ctx, base); return;
}

/* 0x80A21AF0: daEnIcicle_c::finalizeState_DownMove (its StateID's, sinit) */
static void ei2_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x80A21B00: daEnIcicle_c::executeState_DownMove (its StateID's, sinit) */
static void ei2_executeState_DownMove(GM_CTX) {
    I2_FN(0x80A21B00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A21B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A21B30u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A21B38u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80A21B40u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A21B50u, hle_fn_3_7E690);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_F28);
    R(4) = R(31) + AC_POS_X;
    BL(0x80A21B64u, hle_DoStuffAndMarkDead);
    R(3) = R(31);
    BL(0x80A21B6Cu, hle_fn_3_7E540);
}

/* 0x80A21B80: daEnIcicle_c::isQuakeDamage (vtable 0x80AEFF08 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei2_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80A21B90: daEnIcicle_c::dtor (vtable 0x80AEFF08 + 0x48) */
static void ei2_dtor(GM_CTX) {
    I2_FN(0x80A21B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80A21BC0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A21BD0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A21BDCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A21BE8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A21BF4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A21C04u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A21C20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ei2_sinit(GM_CTX) {
    I2_FN(0x80A21C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(28, EI2_PROFILE);
    R(3) = R(28) + 904;
    NV_R(27, gm_u32(R(28) + 904));
    R(6) = R(28) + 916;
    R(5) = R(28) + 928;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EI2_BSS_6108);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1192;
    R(10) = gm_u32(R(28) + 916);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 928);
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
    BL(0x80A21CA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, EI2_DATA_03D8);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80A20000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) + 8784;
    R(10) = gm_u32(sp + 272);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80A21D0Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 940;
    R(6) = R(28) + 952;
    R(5) = R(28) + 964;
    NV_R(27, gm_u32(R(28) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1228;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 964);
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
    BL(0x80A21D6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x80A21DC8u, __register_global_object_809A2E40);
    R(3) = R(28) + 976;
    R(6) = R(28) + 988;
    R(5) = R(28) + 1000;
    NV_R(27, gm_u32(R(28) + 976));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1268;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 988);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1000);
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
    BL(0x80A21E28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A21E84u, __register_global_object_809A2E40);
    R(3) = R(28) + 1012;
    R(6) = R(28) + 1024;
    R(5) = R(28) + 1036;
    NV_R(27, gm_u32(R(28) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1312;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1036);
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
    BL(0x80A21EE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A21F40u, __register_global_object_809A2E40);
    R(3) = R(28) + 1048;
    R(6) = R(28) + 1060;
    R(5) = R(28) + 1072;
    NV_R(27, gm_u32(R(28) + 1048));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1344;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1060);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1072);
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
    BL(0x80A21FA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A21FFCu, __register_global_object_809A2E40);
    R(3) = R(28) + 1084;
    R(6) = R(28) + 1096;
    R(5) = R(28) + 1108;
    NV_R(27, gm_u32(R(28) + 1084));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1376;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1096);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1108);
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
    BL(0x80A2205Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80A220B8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1120;
    R(6) = R(28) + 1132;
    R(5) = R(28) + 1144;
    NV_R(27, gm_u32(R(28) + 1120));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1132);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1144);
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
    BL(0x80A22118u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 8784;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80A22174u, __register_global_object_809A2E40);
    R(3) = R(28) + 1156;
    R(6) = R(28) + 1168;
    R(5) = R(28) + 1180;
    NV_R(27, gm_u32(R(28) + 1156));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1168);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1180);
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
    BL(0x80A221D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 8784;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A22230u, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80A223D0: the profile's build (EN_IGA_KURIBO): new daEnIgaKuribo_c, its constructor inlined (the vtable 0x80AF0488) */
static void eik_build(GM_CTX) {
    I2_FN(0x80A223D0u);
    gptr sp = gm_frame_sp;
    R(3) = 1944;
    BL(0x80A223F4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A22404u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EIK_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A22418u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A22428u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(29) + 1412);
        R(3) = R(31);
        BL(0x80A22434u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(28, R(29) + 1468);
        R(3) = EIK_DATA_5DC0;
        gm_set_u32(R(31) + 0, R(3));
        R(3) = R(28);
        BL(0x80A2244Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EIK_DATA_8198;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1524, R(31));
        R(3) = R(29) + 1536;
        gm_set_u32(R(29) + 1528, R(30));
        gm_set_u32(R(29) + 1532, R(30));
        BL(0x80A22474u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1524, R(3));
        R(3) = R(29) + 1584;
        gm_set_u32(R(29) + 1564, R(30));
        gm_set_u32(R(29) + 1568, R(30));
        gm_set_u32(R(29) + 1572, R(31));
        gm_set_u32(R(29) + 1576, R(30));
        gm_set_u32(R(29) + 1580, R(30));
        BL(0x80A2249Cu, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1644);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1572, R(3));
        R(0) = 1;
        gm_set_u32(R(29) + 1612, R(30));
        R(3) = R(31);
        gm_set_u32(R(29) + 1616, R(0));
        BL(0x80A224C0u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(3));
        gm_set_u32(R(31) + 276, R(30));
        gm_set_u32(R(31) + 280, R(30));
        gm_set_u8(R(31) + 284, (uint8_t)R(30));
        gm_set_u8(R(31) + 285, (uint8_t)R(30));
        gm_set_u32(R(31) + 288, R(30));
        gm_set_u32(R(31) + 292, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A22510: daEnIgaKuribo_c::create (vtable 0x80AF0488 + 0x8) */
static void eik_create(GM_CTX) {
    I2_FN(0x80A22510u);
    gptr sp = gm_frame_sp;
    NV_R(31, EIK_RO_0F78);
    NV_R(30, R(3));
    BL(0x80A22534u, hle_fn_3_7F840);
    LFS(1, R(31) + 88);
    R(3) = R(30);
    LFS(0, R(31) + 92);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + AC_MAX_FALL_SPEED, 0);
    BL(0x80A22558u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = R(3) & 0xFFu;
    R(4) = D_8042C1A0;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(0) = gm_u8(R(4) + R(0));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 8;
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x80A22588u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A22590u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 48;
    R(7) = R(31) + 64;
    R(6) = 0;
    BL(0x80A225A8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(31) + 96);
    R(0) = 0;
    LFS(0, R(31) + 100);
    STFS(R(30) + 208, 1);
    R(3) = R(30);
    R(4) = EIK_SID_SLEEP;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A225E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A22610: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void eik_createModel_2610(GM_CTX) {
    I2_FN(0x80A22610u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EIK_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A22650u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x80A22668u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 36;
    BL(0x80A22678u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 40;
    R(5) = R(29) + 1316;
    R(6) = 379;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2269Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A226A4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 48;
    BL(0x80A226B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 36, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A226D0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 48;
    BL(0x80A226DCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1568, R(3));
    R(4) = sp + 28;
    R(5) = sp + 24;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1572;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(31));
    BL(0x80A22704u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 56;
    BL(0x80A22710u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1524;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A22734u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 48;
    BL(0x80A22740u, hle_GetResAnmVis);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1468;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A22760u, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    R(3) = R(29) + 1316;
    BL(0x80A22768u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A22790: daEnIgaKuribo_c::execute (vtable 0x80AF0488 + 0x20) */
static void eik_execute(GM_CTX) {
    I2_FN(0x80A22790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A227B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A227C4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A227E0: daEnIgaKuribo_c::draw (vtable 0x80AF0488 + 0x2C) */
static void eik_draw(GM_CTX) {
    I2_FN(0x80A227E0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A227FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A22810: daEnIgaKuribo_c::deleteReady (vtable 0x80AF0488 + 0x38) */
static void eik_deleteReady(GM_CTX) {
    return;
}

/* 0x80A22820: daEnIgaKuribo_c::doDelete (vtable 0x80AF0488 + 0x14) */
static void eik_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A22830: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916 (by use) */
static void eik_calcModel_2830(GM_CTX) {
    I2_FN(0x80A22830u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EIK_RO_0F78);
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
    BL(0x80A22898u, hle_fn_80064AF0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    LFS(31, R(31) + 104);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A228B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EIK_SID_SLEEP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A228C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(31, R(31) + 108);
    }
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A228F0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A22904u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    FU(2) = FU(31);
    R(3) = sp + 88;
    FU(3) = FU(1);
    BL(0x80A22918u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A22928u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A2293Cu, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 96);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    R(3) = sp + 40;
    FU(3) = FU(1);
    BL(0x80A22950u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A22960u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A22974u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A22980u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A2298Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A22998u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A229C0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eik_229c0(GM_CTX) {
    I2_FN(0x80A229C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A229E4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1632;
    BL(0x80A229F0u, hle_fn_8016F130);
}

/* 0x80A22A10: daEnIgaKuribo_c::Normal_VsEnHitCheck (vtable 0x80AF0488 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A22A10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A22A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EIK_SID_IGAWALK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(R(30) + 840);
    LFS(1, R(31) + 92);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_16 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FD8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_16 = 1;
    }
    if (!skip_16) {
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FD8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EIK_SID_IGATURN;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A22AE0: daEnIgaKuribo_c::Normal_VsPlHitCheck (vtable 0x80AF0488 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A22AE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A22B18u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    NV_R(31, gm_u32(R(5) + 4));
    R(6) = 0;
    BL(0x80A22B28u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A22B40u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        LFS(0, R(28) + AC_SPEED_Y);
        LFS(1, R(28) + AC_SPEED_X);
        R(3) = R(28);
        STFS(sp + 8, 1);
        R(4) = R(31);
        R(5) = sp + 8;
        R(6) = DEN_C_STATEID_DIEFUMI;
        STFS(sp + 12, 0);
        R(7) = 1;
        BL(0x80A22B78u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        return;
    }
    if (CMPS(R(3), 3) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80A22B94u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
    }
}

/* 0x80A22BC0: daEnIgaKuribo_c::Normal_VsYoshiHitCheck (vtable 0x80AF0488 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A22BC0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A22BF8u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        return;
    }
    NV_R(31, gm_u32(R(5) + 4));
    R(6) = 0;
    BL(0x80A22C08u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A22C20u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x80A22C38u, fn_800A0FB0);
    }
}

/* 0x80A22C60: daEnIgaKuribo_c::EtcDamageCheck (vtable 0x80AF0488 + 0xF0; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_EtcDamageCheck(GM_CTX) {
    I2_FN(0x80A22C60u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80A22C8Cu, hle_stageActorCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(28) + 1616);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, gm_u32(R(30) + 4));
    R(3) = 0;
    R(4) = ld16(base, (R(31) + 8));
    R(0) = R(4) - 106;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = 0;
        gm_set_u32(R(28) + 1616, R(0));
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A22CE0u, fn_80097E50);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_JUMP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A22CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(30) + 161);
        R(3) = R(31);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(30) + 161, (uint8_t)R(0));
        BL(0x80A22D10u, fn_80040EC0);
        R(3) = 1;
    }
}

/* 0x80A22D40: daEnIgaKuribo_c::setDamage (vtable 0x80AF0488 + 0x220; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_setDamage(GM_CTX) {
    I2_FN(0x80A22D40u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, EIK_BSS_6308);
    NV_R(30, R(3));
    NV_R(28, R(4));
    R(4) = 0x80AD0000u;
    LFS(1, F_0_5_FC4);
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 96);
    R(4) = R(30);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    STFS(sp + 8, 1);
    R(12) = gm_u32(R(12) + 1012);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(30) + 1616);
    NV_R(29, 1);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A22DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A22DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        LFS(3, R(30) + AC_POS_X);
        LFS(2, R(30) + 208);
        LFS(1, R(28) + 172);
        LFS(0, R(28) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80A22E14u, hle_fn_80064A30);
        R(0) = gm_u32(R(30) + 1616);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(3) & 0xFFu;
            R(4) = D_8042C1A0;
            R(0) = gm_u8(R(4) + R(0));
            R(0) = (int8_t)R(0);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
        } else {
            R(0) = rotl32(R(3), 1) & 0x1FEu;
            R(4) = D_8042C1A4;
            R(0) = (int16_t)ld16(base, (R(4) + R(0)));
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 336;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A22EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 272;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = sp + 8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = 1;
}

/* 0x80A22F30: daEnIgaKuribo_c::hitCallback_HipAttk (vtable 0x80AF0488 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_hitCallback_HipAttk(GM_CTX) {
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150(ctx, base); return;
}

/* 0x80A22F48: (empty; no StateID or vtable here refers to it) (by use) */
static void eik_noop_22f48(GM_CTX) {
    return;
}

/* 0x80A22F50: daEnIgaKuribo_c::hitCallback_Spin (vtable 0x80AF0488 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_hitCallback_Spin(GM_CTX) {
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    collisionCatD_Drill__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FFD0(ctx, base); return;
}

/* 0x80A22F68: (empty; no StateID or vtable here refers to it) (by use) */
static void eik_noop_22f68(GM_CTX) {
    return;
}

/* 0x80A22F70: daEnIgaKuribo_c::hitCallback_YoshiHipAttk (vtable 0x80AF0488 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A22F70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(29, gm_u32(SCOREMNG_P));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A22FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(30);
    NV_R(31, (int8_t)R(0));
    BL(0x80A22FC0u, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    R(5) = R(3);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(3) = R(29);
    R(4) = R(28);
    R(6) = R(31);
    BL(0x80A22FE4u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(28) + AC_POS_X;
    BL(0x80A22FF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 404;
    R(6) = 0;
    BL(0x80A2300Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(28);
    R(4) = R(30);
    BL(0x80A23018u, hle_fn_800A0DC0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A23040: daEnIgaKuribo_c::hitCallback_Slip (vtable 0x80AF0488 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_hitCallback_Slip(GM_CTX) {
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    collisionCat5_Mario__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FB50(ctx, base); return;
}

/* 0x80A23058: (empty; no StateID or vtable here refers to it) (by use) */
static void eik_noop_23058(GM_CTX) {
    return;
}

/* 0x80A23060: daEnIgaKuribo_c::hitCallback_Fire (vtable 0x80AF0488 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A23060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 1616, R(0));
        BL(0x80A2308Cu, fn_80097E50);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_JUMP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A230A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        BL(0x80A230B0u, collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A08D0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A230D0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 288 (by use) */
static void eik_playSound_30d0(GM_CTX) {
    I2_FN(0x80A230D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(6) = 2;
    LFS(1, F_0_FD8);
    R(5) = 0x80430000u;
    LFS(0, F_8_FDC);
    R(4) = R(3) + AC_POS_X;
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    STFS(R(3) + 356, 1);
    R(0) = R(0) & 0xFFFFFDFFu;
    STFS(R(3) + 360, 0);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 0);
    gm_set_u8(R(3) + 877, (uint8_t)R(6));
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x80A23128u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 500;
    R(6) = 0;
    BL(0x80A2313Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A23150: not read further (by use): no calls; fields + 1632, + 1636 */
static void eik_23150(GM_CTX) {
    I2_FN(0x80A23150u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = EIK_DATA_0450;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + 1632);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, F_5500_FE8);
    R(5) = 0;
    LFS(1, R(3) + 1636);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1644; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A231A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A231B0: daEnIgaKuribo_c::createIceActor (vtable 0x80AF0488 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_createIceActor(GM_CTX) {
    I2_FN(0x80A231B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EIK_RO_0F78);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1616);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, 1);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A231F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = EIK_SID_KYORO;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A23210u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
            }
        }
        if (CMPS(R(30), 0) != 0) {
            LFS(1, R(31) + 116);
            LFS(0, R(31) + 120);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 1);
        } else {
            LFS(1, R(31) + 116);
            LFS(0, R(31) + 124);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 1);
        }
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(31) + 128);
        LFS(2, R(29) + AC_POS_Z);
        FS(1, F(1) - F(0));
        LFS(0, R(29) + AC_POS_X);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
    } else {
        LFS(1, R(3) + 176);
        LFS(0, R(31) + 108);
        LFS(2, R(31) + 132);
        FS(1, F(1) - F(0));
        LFS(3, R(3) + 180);
        LFS(0, R(3) + 172);
        STFS(sp + 8, 2);
        STFS(sp + 12, 2);
        STFS(sp + 16, 2);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 3);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 20);
    R(3) = R(29) + 1156;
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
    LFS(0, R(31) + 96);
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
    BL(0x80A23350u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A2336Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A23390: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 1632, + 1636 (by use) */
static void eik_effect_3390(GM_CTX) {
    I2_FN(0x80A23390u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AF0000u;
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + 1632);
    STFS(sp + 8, 0);
    LFS(0, F_5500_FE8);
    R(5) = sp + 8;
    LFS(1, R(3) + 1636);
    R(3) = R(4) + 1124;
    STFS(sp + 12, 1);
    R(4) = 0;
    STFS(sp + 16, 0);
    BL(0x80A233D4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A233F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void eik_setAnim_33f0(GM_CTX) {
    I2_FN(0x80A233F0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A2341Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A23434u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A23444u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A23460: probably an animation bound (bind / bindAnim); calls GetResAnmVis, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb; fields + 1348 (by use) */
static void eik_setAnim_3460(GM_CTX) {
    I2_FN(0x80A23460u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A23484u, hle_GetResAnmVis);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1468;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A2349Cu, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb_80167D60);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A234B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A234D0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1348 (by use) */
static void eik_setAnim_34d0(GM_CTX) {
    I2_FN(0x80A234D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A234F4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(31);
    R(3) = R(30) + 1524;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A23510u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1524;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23528u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A23540: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void eik_setAnim_3540(GM_CTX) {
    I2_FN(0x80A23540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A23564u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1568, R(3));
    R(7) = R(31);
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1572;
    R(6) = 0;
    BL(0x80A23584u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1348;
    LFS(1, F_0_FD8);
    R(4) = R(30) + 1572;
    BL(0x80A23598u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A235B0: daEnIgaKuribo_c::initializeState_DieFumi (vtable 0x80AF0488 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A235B0u);
    R(5) = 1;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_FD8);
    NV_R(30, 0x80AF0000u);
    R(4) = R(30) + 1144;
    NV_R(29, R(3));
    BL(0x80A235E4u, hle_fn_3_80620);
    R(3) = R(29);
    R(4) = R(30) + 1144;
    R(5) = 1;
    BL(0x80A235F4u, hle_fn_3_80690);
    LFS(0, R(31) + 4056);
    R(3) = R(29) + 328;
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    BL(0x80A2360Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
}

/* 0x80A23630: daEnIgaKuribo_c::finalizeState_DieFumi (vtable 0x80AF0488 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x80A23640: daEnIgaKuribo_c::executeState_DieFumi (vtable 0x80AF0488 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void eik_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A23640u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1468);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1468;
    { ctx->lr = 0x80A23668u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2367Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x80A23684u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A23698u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A236B0: daEnIgaKuribo_c::initializeState_KyoroSt (its StateID's, sinit) */
static void eik_initializeState_KyoroSt(GM_CTX) {
    return;
}

/* 0x80A236C0: daEnIgaKuribo_c::finalizeState_KyoroSt (its StateID's, sinit) */
static void eik_finalizeState_KyoroSt(GM_CTX) {
    return;
}

/* 0x80A236D0: daEnIgaKuribo_c::executeState_KyoroSt (its StateID's, sinit) */
static void eik_executeState_KyoroSt(GM_CTX) {
    I2_FN(0x80A236D0u);
    NV_R(31, R(3));
    BL(0x80A236E8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A236F0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A236F8u, hle_SomeStrangeModification);
    R(3) = R(31) + AC_ANGLE_X;
    R(4) = 0;
    R(5) = 1536;
    BL(0x80A23708u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_KYORO;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2372Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A23740: daEnIgaKuribo_c::initializeState_Kyoro (its StateID's, sinit) */
static void eik_initializeState_Kyoro(GM_CTX) {
    I2_FN(0x80A23740u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, F_0_FD8);
    NV_R(31, 0x80AF0000u);
    R(4) = R(31) + 1152;
    NV_R(30, R(3));
    BL(0x80A23770u, hle_fn_3_80620);
    R(3) = R(30);
    R(4) = R(31) + 1152;
    R(5) = 1;
    BL(0x80A23780u, hle_fn_3_80690);
    R(3) = R(30);
    R(4) = R(31) + 1152;
    R(5) = 1;
    BL(0x80A23790u, hle_fn_3_80770);
    R(3) = R(30);
    R(4) = R(31) + 1152;
    R(5) = 1;
    BL(0x80A237A0u, hle_fn_3_80700);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x80A237B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 498;
    R(6) = 0;
    BL(0x80A237C8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A237E0: daEnIgaKuribo_c::finalizeState_Kyoro (its StateID's, sinit) */
static void eik_finalizeState_Kyoro(GM_CTX) {
    return;
}

/* 0x80A237F0: daEnIgaKuribo_c::executeState_Kyoro (its StateID's, sinit) */
static void eik_executeState_Kyoro(GM_CTX) {
    I2_FN(0x80A237F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1524);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1524;
    { ctx->lr = 0x80A2381Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23830u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1572);
    R(3) = R(30) + 1572;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23844u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A23860u, hle_SomeStrangeModification);
    R(3) = R(30) + 1412;
    BL(0x80A23868u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A23884u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 499;
        R(6) = 0;
        BL(0x80A23898u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A238B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A238D0: daEnIgaKuribo_c::initializeState_IgaWalk (its StateID's, sinit) */
static void eik_initializeState_IgaWalk(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(6) = EIK_RO_0F78;
    R(5) = 0;
    LFS(3, R(6) + 76);
    R(4) = sp + 8;
    LFS(1, R(6) + 96);
    FU(2) = FU(3) ^ 0x8000000000000000ull;
    R(0) = gm_u8(R(3) + 840);
    LFS(0, R(6) + 92);
    STFS(sp + 8, 3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 12, 2);
    LFS(2, R(4) + R(0));
    st16(base, (R(3) + AC_ANGLE_X), R(5));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + AC_SPEED_MAX_X, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 1);
}

/* 0x80A23930: daEnIgaKuribo_c::finalizeState_IgaWalk (its StateID's, sinit) */
static void eik_finalizeState_IgaWalk(GM_CTX) {
    return;
}

/* 0x80A23940: daEnIgaKuribo_c::executeState_IgaWalk (its StateID's, sinit) */
static void eik_executeState_IgaWalk(GM_CTX) {
    I2_FN(0x80A23940u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1468);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1468;
    { ctx->lr = 0x80A2396Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1572);
    R(3) = R(30) + 1572;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23980u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A2399Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A239A4u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A239ACu, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        BL(0x80A239C0u, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_2_FE4);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_IGATURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A239F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A23A10: daEnIgaKuribo_c::initializeState_IgaTurn (its StateID's, sinit) */
static void eik_initializeState_IgaTurn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FD8);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x80A23A30: daEnIgaKuribo_c::finalizeState_IgaTurn (its StateID's, sinit) */
static void eik_finalizeState_IgaTurn(GM_CTX) {
    return;
}

/* 0x80A23A40: daEnIgaKuribo_c::executeState_IgaTurn (its StateID's, sinit) */
static void eik_executeState_IgaTurn(GM_CTX) {
    I2_FN(0x80A23A40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1468);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1468;
    { ctx->lr = 0x80A23A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1572);
    R(3) = R(31) + 1572;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A23A98u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A23AA0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A23AA8u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        BL(0x80A23AB8u, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_2_FE4);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(31) + AC_ANGLE_Y;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x80A23AECu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_IGAWALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A23B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A23B30: daEnIgaKuribo_c::initializeState_Sleep (its StateID's, sinit) */
static void eik_initializeState_Sleep(GM_CTX) {
    I2_FN(0x80A23B30u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = EIK_DATA_0440;
    NV_R(31, EIK_RO_0F78);
    NV_R(30, R(3));
    LFS(1, R(31) + 96);
    BL(0x80A23B64u, hle_fn_3_80620);
    R(3) = R(30);
    R(4) = EIK_DATA_0480;
    R(5) = 1;
    BL(0x80A23B78u, hle_fn_3_80690);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1468;
    BL(0x80A23B84u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(0, R(31) + 96);
    R(3) = 208;
    STFS(R(30) + AC_SPEED_X, 0);
    R(0) = -16384;
    R(4) = sp + 8;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    st16(base, (R(30) + 1624), R(3));
    st16(base, (R(30) + 1626), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 136);
    FS(1, F(0) * F(1));
    BL(0x80A23BBCu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 140);
    R(3) = 90;
    LFS(0, R(31) + 96);
    FS(1, F(2) * F(1));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    FU(1) = fctiw_bits(F(1), 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    BL(0x80A23BECu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 300;
    gm_set_u32(R(30) + 1628, R(0));
}

/* 0x80A23C10: daEnIgaKuribo_c::finalizeState_Sleep (its StateID's, sinit) */
static void eik_finalizeState_Sleep(GM_CTX) {
    return;
}

/* 0x80A23C20: daEnIgaKuribo_c::executeState_Sleep (its StateID's, sinit) */
static void eik_executeState_Sleep(GM_CTX) {
    I2_FN(0x80A23C20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A23C38u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A23C40u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A23C48u, hle_SomeStrangeModification);
    R(3) = (int16_t)ld16(base, (R(31) + 1626));
    R(0) = R(3) + 16384;
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x7FFFu);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(31) + 1624));
        R(0) = R(3) + 16;
        st16(base, (R(31) + 1624), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 768) <= 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            R(0) = 768;
            st16(base, (R(31) + 1624), R(0));
            skip_17 = 1;
        }
    }
    if (!skip_17) {
        R(3) = (int16_t)ld16(base, (R(31) + 1624));
        R(0) = R(3) - 16;
        st16(base, (R(31) + 1624), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 208) < 0) {
            R(0) = 208;
            st16(base, (R(31) + 1624), R(0));
        }
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1626));
    R(4) = sp + 8;
    R(0) = (int16_t)ld16(base, (R(31) + 1624));
    R(0) = R(3) + R(0);
    st16(base, (R(31) + 1626), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, F_0_00390625_1000);
    FS(1, F(0) * F(1));
    BL(0x80A23CCCu, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80AD0000u;
    R(3) = gm_u32(R(31) + 1628);
    LFS(0, F_1280);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    FS(0, F(0) * F(1));
    gm_set_u32(R(31) + 1628, R(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_KYOROST;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A23D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A23D30: daEnIgaKuribo_c::initializeState_Jump (its StateID's, sinit) */
static void eik_initializeState_Jump(GM_CTX) {
    I2_FN(0x80A23D30u);
    R(5) = 0;
    NV_R(30, 0x80AF0000u);
    R(4) = R(30) + 1088;
    NV_R(29, EIK_RO_0F78);
    NV_R(28, R(3));
    LFS(1, R(29) + 96);
    BL(0x80A23D6Cu, hle_fn_3_80620);
    LFS(1, R(29) + 144);
    R(3) = R(28) + 1412;
    BL(0x80A23D78u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(31, 0x80AF0000u);
    R(3) = R(28);
    R(4) = R(31) + 1096;
    R(5) = 1;
    BL(0x80A23D8Cu, hle_fn_3_80700);
    R(3) = R(28);
    R(4) = R(31) + 1096;
    R(5) = 1;
    BL(0x80A23D9Cu, hle_fn_3_80770);
    R(3) = R(28);
    R(4) = R(30) + 1088;
    R(5) = 0;
    BL(0x80A23DACu, hle_fn_3_80690);
    R(3) = R(29) + 76;
    LFS(0, R(29) + 96);
    LFS(1, R(3) + 4);
    R(3) = R(28);
    STFS(R(28) + AC_SPEED_X, 0);
    R(4) = R(28) + AC_POS_X;
    STFS(R(28) + AC_SPEED_Y, 1);
    STFS(R(28) + AC_SPEED_Z, 0);
    BL(0x80A23DD0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(0, R(29) + 148);
    R(0) = -8192;
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    R(3) = R(28);
    STFS(R(28) + AC_ACCEL_Y, 0);
    st16(base, (R(28) + AC_ANGLE_X), R(0));
    BL(0x80A23DECu, hle_fn_3_80300);
    R(3) = R(28);
    BL(0x80A23DF4u, hle_fn_3_805C0);
}

/* 0x80A23E20: daEnIgaKuribo_c::finalizeState_Jump (its StateID's, sinit) */
static void eik_finalizeState_Jump(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
}

/* 0x80A23E30: daEnIgaKuribo_c::executeState_Jump (its StateID's, sinit) */
static void eik_executeState_Jump(GM_CTX) {
    I2_FN(0x80A23E30u);
    NV_R(31, EIK_RO_0F78);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1524);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1524;
    { ctx->lr = 0x80A23E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1572);
    R(3) = R(30) + 1572;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23E94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A23EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(30) + AC_SPEED_Y);
    R(3) = R(30);
    BL(0x80A23EB4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A23EBCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A23EC4u, hle_SomeStrangeModification);
    R(3) = R(30);
    BL(0x80A23ECCu, hle_fn_3_80380);
    LFS(2, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 96);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(30) + 628);
        R(0) = R(0) & 0x3C000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 156);
            LFS(1, R(31) + 152);
            FS(0, F(0) * F(2));
            STFS(R(30) + AC_ACCEL_Y, 1);
            FS(0, F(2) * F(0));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    LFS(1, R(31) + 96);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(30) + AC_SPEED_Y);
        if (wm_fle(GM_PASS, 0, 1)) {
            LFS(0, R(31) + 152);
            STFS(R(30) + AC_ACCEL_Y, 0);
        }
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 96);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(30) + 840);
        R(4) = D_8042C1A4;
        R(3) = R(30) + AC_ANGLE_Y;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = 1536;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x80A23F54u, hle_SmoothRotation__FPsss);
        R(3) = R(30) + AC_ANGLE_X;
        R(4) = 0;
        R(5) = 512;
        BL(0x80A23F64u, hle_SmoothRotation__FPsss);
    }
    R(3) = R(30) + 492;
    BL(0x80A23F6Cu, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 96);
        R(3) = R(30) + 1412;
        STFS(R(30) + AC_SPEED_Y, 0);
        LFS(1, R(31) + 108);
        BL(0x80A23F88u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(30);
        R(4) = EIK_DATA_0440;
        R(5) = 0;
        BL(0x80A23F9Cu, hle_fn_3_80770);
        R(12) = gm_u32(R(30) + 1524);
        R(3) = R(30) + 1524;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A23FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = R(30) + 1348;
        BL(0x80A23FBCu, hle_fn_80168520);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EIK_SID_IGAWALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A23FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A24000: daEnIgaKuribo_c::finalUpdate (vtable 0x80AF0488 + 0x5C) */
static void eik_finalUpdate(GM_CTX) {
    I2_FN(0x80A24000u);
    NV_R(31, R(3));
    BL(0x80A24018u, hle_fn_3_7FA60);
    R(3) = R(31);
    BL(0x80A24020u, hle_fn_3_7FBF0);
}

/* 0x80A24040: daEnIgaKuribo_c::dtor (vtable 0x80AF0488 + 0x48) */
static void eik_dtor(GM_CTX) {
    I2_FN(0x80A24040u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x66Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A24084u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A24098u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1572;
    R(4) = -1;
    BL(0x80A240A4u, hle___dt__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1524;
    R(4) = -1;
    BL(0x80A240B0u, hle___dt__Q23m3d8anmClr_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x5BCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A240C0u, hle___dt__Q23m3d6fanm_cFv);
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A240D0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80A240DCu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80A240E8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A240F4u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A24104u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A24130: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eik_sinit(GM_CTX) {
    I2_FN(0x80A24130u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, EIK_PROFILE);
    R(3) = R(29) + 808;
    NV_R(27, gm_u32(R(29) + 808));
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EIK_BSS_6308);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1060;
    R(10) = gm_u32(R(29) + 820);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x80A241B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, EIK_DATA_0958);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80A20000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 18112;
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
    BL(0x80A2421Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 844;
    R(6) = R(29) + 856;
    R(5) = R(29) + 868;
    NV_R(27, gm_u32(R(29) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 868);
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
    BL(0x80A2427Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 18112;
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
    BL(0x80A242D8u, __register_global_object_809A2E40);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(27, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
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
    BL(0x80A24338u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 18112;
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
    BL(0x80A24394u, __register_global_object_809A2E40);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(27, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1160;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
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
    BL(0x80A243F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 18112;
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
    BL(0x80A24450u, __register_global_object_809A2E40);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1192;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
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
    BL(0x80A244B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 18112;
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
    BL(0x80A2450Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 988;
    R(6) = R(29) + 1000;
    R(5) = R(29) + 1012;
    NV_R(27, gm_u32(R(29) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1228;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1012);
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
    BL(0x80A2456Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 18112;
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
    BL(0x80A245C8u, __register_global_object_809A2E40);
    R(5) = R(29) + 1024;
    R(4) = R(29) + 1036;
    R(3) = R(29) + 1048;
    R(11) = gm_u32(R(29) + 1024);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1264);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1036);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1048);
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
    BL(0x80A24624u, hle_fn_3_819B0);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80A24634u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EIK_DATA_0924;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A24720;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 384;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(29));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 396, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x80A246A0u, __register_global_object_809A2E40);
    R(11) = sp + 288;
}

/* 0x80A24780: not read further (by use): no calls */
static void eik_24780(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x80A24A70: the profile's build (EN_IGAPUKU): new daEnIgaPuku_c, its constructor inlined (the vtable 0x80AF09F0) */
static void ei3_build(GM_CTX) {
    I2_FN(0x80A24A70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2120;
    BL(0x80A24A8Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A24A9Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EI3_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A24AB0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A24AC0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A24ACCu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 1520);
        R(3) = EI3_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(27);
        gm_set_u8(R(29) + 1492, (uint8_t)R(30));
        gm_set_u8(R(29) + 1493, (uint8_t)R(30));
        gm_set_u8(R(29) + 1494, (uint8_t)R(30));
        gm_set_u32(R(29) + 1516, R(30));
        BL(0x80A24AF4u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 1816);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A24B24u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80A24B60: daEnIgaPuku_c::create (vtable 0x80AF09F0 + 0x8) */
static void ei3_create(GM_CTX) {
    I2_FN(0x80A24B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI3_RO_1028);
    NV_R(30, R(3));
    BL(0x80A24B84u, hle_fn_3_81F20);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80A24B90u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(6) = R(31) + 40;
    LFS(1, R(31) + 72);
    R(4) = R(30);
    LFS(0, R(31) + 76);
    R(5) = R(31) + 0;
    R(0) = (int16_t)ld16(base, (R(6) + R(0)));
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30) + 328;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    BL(0x80A24BD4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A24BDCu, hle_ActivePhysics_AddToList);
    LFS(0, R(31) + 80);
    R(3) = R(30) + 1156;
    STFS(R(30) + 832, 0);
    R(4) = 1;
    R(5) = 1;
    R(6) = 1;
    STFS(R(30) + 836, 0);
    BL(0x80A24BFCu, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(5) = gm_u8(R(30) + 840);
    R(3) = 0;
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(31) + 48;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(30) + 877, (uint8_t)R(3));
    LFS(0, R(4) + R(5));
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 76);
        LFS(0, R(31) + 84);
        STFS(R(30) + 800, 1);
        STFS(R(30) + 804, 1);
        STFS(R(30) + 792, 0);
        STFS(R(30) + 796, 0);
    } else {
        LFS(0, R(31) + 76);
        STFS(R(30) + 800, 0);
        STFS(R(30) + 804, 0);
    }
    R(3) = R(30);
    BL(0x80A24C58u, hle_fn_3_82A10);
    F(3) = frsp(F(1));
    LFS(0, R(31) + 92);
    LFS(2, R(31) + 88);
    STFS(R(30) + 1504, 1);
    FS(1, F(3) - F(2));
    STFS(R(30) + 1508, 3);
    STFS(R(30) + AC_POS_Y, 1);
    STFS(R(30) + AC_POS_Z, 0);
    BL(0x80A24C7Cu, fn_800B30C0);
    STFS(R(30) + 1500, 1);
    R(0) = 2;
    LFS(1, R(31) + 76);
    gm_set_u8(R(30) + 1493, (uint8_t)R(0));
    R(3) = R(30);
    R(4) = EI3_DATA_099C;
    R(5) = 0;
    BL(0x80A24CA0u, hle_fn_3_82AC0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EI3_SID_SWIM;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A24CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A24CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A24CF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ei3_createModel_4cf0(GM_CTX) {
    I2_FN(0x80A24CF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EI3_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A24D30u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 20;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x80A24D48u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 36;
    BL(0x80A24D58u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A24D7Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A24D84u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 12;
    BL(0x80A24D90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A24DB0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80A24DB8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A24DE0: daEnIgaPuku_c::execute (vtable 0x80AF09F0 + 0x20) */
static void ei3_execute(GM_CTX) {
    I2_FN(0x80A24DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + 1504);
    STFS(R(3) + 1508, 0);
    BL(0x80A24E00u, hle_fn_3_82A10);
    STFS(R(31) + 1504, 1);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A24E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A24E20u, hle_fn_3_82500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A24E34u, hle_fn_3_82600);
    }
    R(0) = gm_u8(R(31) + 1494);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A24E48u, hle_fn_3_82750);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        gm_set_u8(R(31) + 1494, (uint8_t)R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 912);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EI3_SID_JUMPREADY;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A24E7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    BL(0x80A24E80u, fn_800B30C0);
    R(0) = gm_u8(R(31) + 912);
    STFS(R(31) + 1500, 1);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A24EA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A24EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1516);
            if (CMPS(R(0), 0) == 0) {
                NV_R(31, gm_u32(sp + 12));
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A24EE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A24F00: daEnIgaPuku_c::draw (vtable 0x80AF09F0 + 0x2C) */
static void ei3_draw(GM_CTX) {
    I2_FN(0x80A24F00u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A24F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A24F30: daEnIgaPuku_c::deleteReady (vtable 0x80AF09F0 + 0x38) */
static void ei3_deleteReady(GM_CTX) {
    return;
}

/* 0x80A24F40: daEnIgaPuku_c::doDelete (vtable 0x80AF09F0 + 0x14) */
static void ei3_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A24F50: daEnIgaPuku_c::Normal_VsPlHitCheck (vtable 0x80AF09F0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A24F50u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 544);
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A24F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 63;
    BL(0x80A24F8Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A24FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x3u) <= 0) {
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = 32;
            R(3) = R(30) + R(0);
            st16(base, (R(3) + 1284), R(4));
        }
    }
}

/* 0x80A24FE0: daEnIgaPuku_c::Normal_VsYoshiHitCheck (vtable 0x80AF09F0 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A24FE0u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80A2500Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80A25024u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80A25040: daEnIgaPuku_c::YoshiFumiJumpSet (vtable 0x80AF09F0 + 0x258; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_YoshiFumiJumpSet(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_3);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x80A25050: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void ei3_calcModel_5050(GM_CTX) {
    I2_FN(0x80A25050u);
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
    BL(0x80A250A4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A250B8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A250CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A250E0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A250F4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A25100u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A25124u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A25130u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80A25138u, hle_fn_3_82380);
}

/* 0x80A25150: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ei3_25150(GM_CTX) {
    I2_FN(0x80A25150u);
    gptr sp = gm_frame_sp;
    R(4) = 6;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A25174u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1480;
    BL(0x80A25180u, hle_fn_8016F130);
}

/* 0x80A251A0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198870, setWaterInWave__5dBg_cFffUc; fields + 0, + 232, + 1480, + 1504, + 1816 */
static void ei3_251a0(GM_CTX) {
    I2_FN(0x80A251A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = EI3_DATA_09BC;
    R(6) = sp + 16;
    R(7) = 0;
    R(8) = 0;
    NV_R(29, R(3));
    LFS(0, R(3) + 1480);
    STFS(sp + 16, 0);
    LFS(0, F_6500_1088);
    R(5) = 0;
    LFS(1, R(3) + 1504);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    { uint32_t ea_ = R(3) + 1520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A25200u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1816);
    R(3) = R(29) + 1816;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EI3_DATA_09D0;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2522Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + AC_SPEED_X);
    R(4) = 0x80AD0000u;
    LFS(0, F_10);
    R(3) = 0x80430000u;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    NV_R(31, gm_u32(R(29) + 0));
    R(4) = R(29) + AC_POS_X;
    R(3) = sp + 8;
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 36));
    BL(0x80A25268u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (int16_t)R(29);
    R(4) = 479;
    R(8) = 0;
    BL(0x80A25284u, fn_80198870);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        LFS(1, sp + 16);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 27;
        LFS(2, sp + 20);
        BL(0x80A252ACu, hle_setWaterInWave__5dBg_cFffUc);
    }
}

/* 0x80A252D0: not read further (by use): no calls; fields + 0, + 176, + 188, + 912, + 916, + 1504, + 1508 */
static void ei3_252d0(GM_CTX) {
    I2_FN(0x80A252D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A25300u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EI3_SID_JUMPREADY;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A25318u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A2533Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = EI3_SID_JUMP;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A25354u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
        }
    }
    LFS(2, R(31) + 1508);
    LFS(0, R(31) + AC_LAST_POS_Y);
    LFS(1, R(31) + 1504);
    if (wm_fle(GM_PASS, 0, 2)) {
        LFS(0, R(31) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 2;
            return;
        }
    }
    LFS(0, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + AC_LAST_POS_Y);
        if (wm_fle(GM_PASS, 2, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A253D0: probably a sound at a position (startSound / holdSound); calls createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, setWaterInWave__5dBg_cFffUc; fields + 172, + 911, + 912, + 1504 (by use) */
static void ei3_playSound_53d0(GM_CTX) {
    I2_FN(0x80A253D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(6) = 0x80AD0000u;
    R(7) = sp + 32;
    LFS(1, F_6016);
    R(5) = 0x80430000u;
    NV_R(31, R(4));
    R(4) = sp + 44;
    NV_R(30, R(3));
    LFS(2, R(3) + 1504);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 44, 0);
    LFS(0, F_1_3);
    R(6) = -1;
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    R(0) = gm_u8(R(3) + 911);
    R(3) = gm_u32(EFFACTORMNG_P);
    STFS(sp + 32, 0);
    R(5) = rotl32(R(0), 16) & 0xFFFF0000u;
    STFS(sp + 36, 0);
    STFS(sp + 40, 0);
    BL(0x80A2543Cu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    R(0) = gm_u8(R(30) + 912);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 24;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A2545Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 24;
        R(4) = 642;
        R(6) = 0;
        BL(0x80A25470u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        return;
    }
    if (CMPS(R(31), 1) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A25490u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 478;
        R(6) = 0;
        BL(0x80A254A4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = 0x80430000u;
        LFS(1, sp + 44);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 4;
        LFS(2, sp + 48);
        BL(0x80A254BCu, hle_setWaterInWave__5dBg_cFffUc);
        return;
    }
    if (CMPS(R(31), 2) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A254DCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 477;
        R(6) = 0;
        BL(0x80A254F0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = 0x80430000u;
        LFS(1, sp + 44);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 5;
        LFS(2, sp + 48);
        BL(0x80A25508u, hle_setWaterInWave__5dBg_cFffUc);
    }
}

/* 0x80A25520: not read further (by use): no calls; fields + 172 */
static void ei3_25520(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(0, R(3) + AC_POS_X);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 56);
    LFS(2, R(3) + 64);
    cr_fcmp(ctx, 0, F(0), F(1));
    FS(1, F(1) + F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 0, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A25560: not read further (by use): calls fn_800B30C0; fields + 1500 */
static void ei3_25560(GM_CTX) {
    I2_FN(0x80A25560u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A25578u, fn_800B30C0);
    LFS(0, R(31) + 1500);
    NV_R(31, gm_u32(sp + 12));
    FS(1, F(1) - F(0));
}

/* 0x80A255A0: not read further (by use): calls fn_8015F470; fields + 1496, + 1504 */
static void ei3_255a0(GM_CTX) {
    I2_FN(0x80A255A0u);
    NV_R(31, EI3_RO_1028);
    NV_R(30, R(3));
    LFS(1, R(31) + 72);
    R(3) = R(3) + 1496;
    LFS(2, R(31) + 112);
    BL(0x80A255D0u, fn_8015F470);
    LFS(1, R(30) + 1504);
    R(3) = R(30) + AC_POS_Y;
    LFS(0, R(31) + 88);
    LFS(2, R(30) + 1496);
    FS(1, F(1) - F(0));
    BL(0x80A255E8u, fn_8015F470);
}

/* 0x80A25600: daEnIgaPuku_c::createIceActor (vtable 0x80AF09F0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_createIceActor(GM_CTX) {
    I2_FN(0x80A25600u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(5) = EI3_RO_1028;
    LFS(1, R(5) + 120);
    R(4) = 0x10000u;
    R(0) = R(4) + 4355;
    LFS(0, R(5) + 116);
    R(4) = sp + 32;
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(2, F(2) - F(0));
    LFS(0, R(5) + 76);
    gm_set_u32(sp + 36, R(6));
    R(5) = 1;
    gm_set_u32(sp + 40, R(6));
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
    STFS(sp + 24, 2);
    STFS(sp + 28, 4);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 1);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A256DCu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A256F8u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A25710: not read further (by use): calls fn_801611C0, SmoothRotation__FPsss; fields + 232, + 236 */
static void ei3_25710(GM_CTX) {
    I2_FN(0x80A25710u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(1, R(3) + AC_SPEED_X);
    LFS(0, R(3) + AC_SPEED_Y);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    F(2) = frsp(F(2));
    BL(0x80A25744u, hle_fn_801611C0);
    R(0) = R(3);
    R(5) = R(31);
    R(3) = R(30) + AC_ANGLE_X;
    R(4) = (int16_t)R(0);
    BL(0x80A25758u, hle_SmoothRotation__FPsss);
}

/* 0x80A25770: not read further (by use): no calls; fields + 172, + 840 */
static void ei3_25770(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 840);
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = 0x80AD0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, F_96);
    LFS(0, R(5) + 56);
    LFS(1, R(5) + 64);
    FS(1, F(0) + F(1));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(2));
        LFS(1, R(3) + 172);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    FS(0, F(0) + F(2));
    LFS(1, R(3) + 172);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A257E0: not read further (by use): calls checkWater__5dBc_cFffUcPf; fields + 172, + 176, + 911 */
static void ei3_257e0(GM_CTX) {
    I2_FN(0x80A257E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_0_1074);
    LFS(31, F_16_10A4);
    NV_R(31, 0);
    NV_R(30, R(3));
    STFS(sp + 8, 0);
    LFS(30, R(3) + AC_POS_X);
    LFS(29, R(3) + AC_POS_Y);
    for (;;) {
        FU(1) = FU(30);
        R(3) = gm_u8(R(30) + 911);
        FU(2) = FU(29);
        R(4) = sp + 8;
        BL(0x80A25844u, checkWater__5dBc_cFffUcPf_80075270);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, R(31) + 1);
            FS(29, F(29) - F(31));
            if (CMPS(R(31), 100) < 0) { GM_LOOP(); continue; }
        }
        { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 29, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[29].u = ld64(base, ea_); }
        NV_R(31, gm_u32(sp + 28));
        NV_R(30, gm_u32(sp + 24));
        LFS(1, sp + 8);
        return;
    }
}

/* 0x80A25890: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void ei3_setAnim_5890(GM_CTX) {
    I2_FN(0x80A25890u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A258BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A258D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A258E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A25900: not read further (by use): calls abs; fields + 258, + 840 */
static void ei3_25900(GM_CTX) {
    I2_FN(0x80A25900u);
    R(5) = EI3_RO_10A8;
    R(4) = EI3_RO_1050;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(7) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(5) + R(6)));
    NV_R(30, (int16_t)ld16(base, (R(4) + R(6))));
    R(0) = R(7) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(30);
    BL(0x80A25950u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x80A2595Cu, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A25990: daEnIgaPuku_c::initializeState_Swim (its StateID's, sinit) */
static void ei3_initializeState_Swim(GM_CTX) {
    R(0) = gm_u8(R(3) + 1492);
    R(6) = EI3_RO_1028;
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(6) + 56;
        LFS(0, R(4) + 8);
        STFS(R(3) + 284, 0);
    } else {
        R(4) = R(6) + 56;
        LFS(0, R(4) + 4);
        STFS(R(3) + 284, 0);
    }
    R(5) = gm_u8(R(3) + 840);
    R(4) = R(6) + 48;
    R(0) = gm_u8(R(3) + 1493);
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + R(5));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(3) + 244, 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(6) + 132);
        FS(0, F(1) * F(0));
        STFS(R(3) + 244, 0);
    }
    LFS(0, R(6) + 76);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 1496, 0);
}

/* 0x80A25A00: daEnIgaPuku_c::finalizeState_Swim (its StateID's, sinit) */
static void ei3_finalizeState_Swim(GM_CTX) {
    return;
}

/* 0x80A25A10: daEnIgaPuku_c::executeState_Swim (its StateID's, sinit) */
static void ei3_executeState_Swim(GM_CTX) {
    I2_FN(0x80A25A10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI3_RO_1028);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A25A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A25A4Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A25A54u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A25A5Cu, hle_fn_3_82790);
    LFS(0, R(30) + AC_POS_X);
    R(3) = R(30);
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80A25A70u, hle_fn_3_827D0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 1492, (uint8_t)R(0));
        R(3) = R(30);
        BL(0x80A25A88u, hle_fn_3_823D0);
        R(3) = R(31) + 56;
        LFS(0, R(3) + 4);
        STFS(R(30) + AC_ACCEL_F, 0);
    }
    R(3) = R(30);
    R(4) = 384;
    BL(0x80A25AA0u, hle_fn_3_82940);
    R(0) = gm_u32(R(30) + 1516);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(30) + 1493);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x80A25AC0u, hle_fn_3_829A0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EI3_SID_TURN;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A25AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(4) = gm_u8(R(30) + 840);
            R(3) = D_8042C1A0;
            R(0) = 0x43300000u;
            R(3) = gm_u8(R(3) + R(4));
            R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + 48;
            gm_set_u32(sp + 16, R(0));
            R(0) = (int8_t)R(3);
            LFS(0, R(4) + R(5));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            FU(3) = FU(0) & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(31) + 144); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            LFS(1, R(30) + AC_SPEED_X);
            FS(2, F(0) - F(2));
            LFS(0, R(31) + 136);
            F(3) = frsp(F(3));
            FS(1, F(1) * F(2));
            FS(0, F(0) * F(3));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x80A25B50u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, sp + 8);
                    LFS(0, R(31) + 140);
                    FU(1) = FU(1) & ~0x8000000000000000ull;
                    F(1) = frsp(F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(30) + AC_POS_Y);
                        LFS(0, R(30) + AC_LAST_POS_Y);
                        R(3) = R(30);
                        R(4) = EI3_SID_JUMPREADY;
                        FS(0, F(1) - F(0));
                        STFS(R(30) + AC_SPEED_Y, 0);
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A25B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80A25BC0: daEnIgaPuku_c::initializeState_Turn (its StateID's, sinit) */
static void ei3_initializeState_Turn(GM_CTX) {
    LFS(0, R(3) + AC_SPEED_MAX_X);
    R(4) = gm_u8(R(3) + 1493);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(0) = gm_u8(R(3) + 840);
    R(4) = R(4) - 1;
    gm_set_u8(R(3) + 1493, (uint8_t)R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80A25BF0: daEnIgaPuku_c::finalizeState_Turn (its StateID's, sinit) */
static void ei3_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x80A25C00: daEnIgaPuku_c::executeState_Turn (its StateID's, sinit) */
static void ei3_executeState_Turn(GM_CTX) {
    I2_FN(0x80A25C00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A25C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A25C30u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A25C38u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A25C40u, hle_fn_3_82790);
    LFS(0, R(31) + AC_POS_X);
    R(3) = R(31);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x80A25C54u, hle_fn_3_827D0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1492, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x80A25C6Cu, hle_fn_3_823D0);
        R(3) = EI3_RO_1060;
        LFS(0, R(3) + 4);
        STFS(R(31) + AC_ACCEL_F, 0);
    }
    R(3) = R(31);
    R(4) = 384;
    BL(0x80A25C88u, hle_fn_3_82940);
    R(3) = R(31);
    BL(0x80A25C90u, hle_fn_3_82B30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EI3_SID_SWIM;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A25CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A25CD0: daEnIgaPuku_c::initializeState_JumpReady (its StateID's, sinit) */
static void ei3_initializeState_JumpReady(GM_CTX) {
    I2_FN(0x80A25CD0u);
    R(4) = 30;
    R(0) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, EI3_RO_1028);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1476, R(4));
    gm_set_u32(R(3) + 1512, R(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, R(31) + 152);
        R(4) = EI3_DATA_09E4;
        R(5) = 0;
        BL(0x80A25D1Cu, hle_fn_3_82AC0);
    }
    LFS(1, R(31) + 156);
    LFS(0, R(31) + 160);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_MAX_FALL_SPEED, 0);
}

/* 0x80A25D50: daEnIgaPuku_c::finalizeState_JumpReady (its StateID's, sinit) */
static void ei3_finalizeState_JumpReady(GM_CTX) {
    return;
}

/* 0x80A25D60: daEnIgaPuku_c::executeState_JumpReady (its StateID's, sinit) */
static void ei3_executeState_JumpReady(GM_CTX) {
    I2_FN(0x80A25D60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1512);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 1512, R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x80AD0000u;
            LFS(1, F_4_10C0);
            R(4) = EI3_DATA_09E4;
            R(5) = 0;
            BL(0x80A25DA4u, hle_fn_3_82AC0);
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A25DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A25DC0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A25DC8u, hle_fn_8006CE70);
    R(3) = gm_u32(R(31) + 1476);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1476, R(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, R(31) + AC_MAX_FALL_SPEED);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, F_4_875);
            STFS(R(31) + AC_MAX_FALL_SPEED, 0);
        }
        R(3) = R(31);
        R(4) = 1024;
        BL(0x80A25E00u, hle_fn_3_82940);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EI3_SID_JUMP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A25E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A25E40: daEnIgaPuku_c::initializeState_Jump (its StateID's, sinit) */
static void ei3_initializeState_Jump(GM_CTX) {
    GM_FN(0x80A25E40u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 840);
    R(5) = EI3_RO_1028;
    R(4) = D_8042C1A0;
    LFS(5, R(3) + AC_SPEED_X);
    R(0) = gm_u8(R(4) + R(0));
    R(4) = 0x43300000u;
    LFS(2, R(5) + 164);
    R(0) = (int8_t)R(0);
    LFS(1, R(5) + 172);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(0) = 1;
    { uint32_t ea_ = (R(5) + 144); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(4));
    LFS(3, R(5) + 168);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 1472, 5);
    FS(4, F(0) - F(4));
    LFS(0, R(5) + 176);
    STFS(R(3) + 236, 2);
    FS(3, F(3) * F(4));
    STFS(R(3) + 280, 1);
    STFS(R(3) + 232, 3);
    STFS(R(3) + 276, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80A25EC0: daEnIgaPuku_c::finalizeState_Jump (its StateID's, sinit) */
static void ei3_finalizeState_Jump(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1472);
    LFS(0, F_0_1074);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_MAX_FALL_SPEED, 0);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x80A25EE0: daEnIgaPuku_c::executeState_Jump (its StateID's, sinit) */
static void ei3_executeState_Jump(GM_CTX) {
    I2_FN(0x80A25EE0u);
    NV_R(31, EI3_RO_1028);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A25F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A25F1Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A25F24u, hle_fn_8006CE70);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 132);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(30);
        R(4) = 512;
        BL(0x80A25F40u, hle_fn_3_82940);
    } else {
        R(3) = R(30);
        R(4) = 96;
        BL(0x80A25F50u, hle_fn_3_82940);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(30) + AC_SPEED_Y);
            LFS(0, R(31) + 188);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(31) + 76);
                R(5) = 1;
                R(0) = 2;
                gm_set_u8(R(30) + 1492, (uint8_t)R(5));
                R(3) = R(30);
                LFS(1, R(31) + 192);
                R(4) = EI3_DATA_099C;
                STFS(R(30) + AC_SPEED_Y, 0);
                R(5) = 0;
                gm_set_u8(R(30) + 1493, (uint8_t)R(0));
                BL(0x80A25FF4u, hle_fn_3_82AC0);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EI3_SID_SWIM;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A26010u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    LFS(3, R(30) + AC_SPEED_Y);
    LFS(2, R(31) + 76);
    cr_fcmp(ctx, 0, F(3), F(2));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + 1504);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    LFS(0, R(31) + 184);
    R(0) = 2;
    LFS(1, R(31) + 180);
    FS(0, F(3) * F(0));
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_MAX_FALL_SPEED, 2);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A26030: daEnIgaPuku_c::initializeState_DieFall (vtable 0x80AF09F0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A26030u);
    R(5) = 0x80AD0000u;
    R(4) = EI3_DATA_09E4;
    LFS(1, F_4_10C0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A2605Cu, hle_fn_3_82AC0);
    R(3) = R(31);
    BL(0x80A26064u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A26080: daEnIgaPuku_c::finalizeState_DieFall (vtable 0x80AF09F0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x80A26090: daEnIgaPuku_c::executeState_DieFall (vtable 0x80AF09F0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A26090u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A260B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(31) + 1113);
    R(0) = gm_u8(R(31) + 840);
    if (CMPU(R(0), R(5)) == 0) {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = EI3_RO_10EC;
        R(4) = 0x80430000u;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        R(5) = (int16_t)ld16(base, (D_8042C2DC));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (int16_t)R(0);
    } else {
        R(4) = 0x80430000u;
        R(4) = (int16_t)ld16(base, (R(4) - 15652));
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = EI3_RO_10EC;
        R(6) = (int16_t)ld16(base, (R(3) + R(0)));
        R(0) = (uint32_t)-(int32_t)R(4);
        R(5) = (int16_t)R(0);
    }
    R(0) = gm_u8(R(31) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80AD0000u;
        { uint32_t ea_ = (R(4) + 4280); FU(2) = ld64(base, ea_); }
        R(3) = 0x80430000u;
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_0_5_C1C4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 20);
    }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(4) = R(4) + R(5);
    st16(base, (R(31) + AC_ANGLE_X), R(4));
    R(0) = R(0) + R(6);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80A26170u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A26178u, hle_doSpriteMovement);
}

/* 0x80A26190: daEnIgaPuku_c::setIceAnm (vtable 0x80AF09F0 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_setIceAnm(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_0_1074);
    R(4) = EI3_DATA_0E3C;
    R(5) = 0;
    hle_fn_3_82AC0(ctx, base); return;
}

/* 0x80A261B0: daEnIgaPuku_c::finalUpdate (vtable 0x80AF09F0 + 0x5C) */
static void ei3_finalUpdate(GM_CTX) {
    hle_fn_3_82280(ctx, base); return;
}

/* 0x80A261C0: daEnIgaPuku_c::YoshiFumiScoreSet (vtable 0x80AF09F0 + 0x25C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_YoshiFumiScoreSet(GM_CTX) {
    return;
}

/* 0x80A261D0: daEnIgaPuku_c::hitCallback_YoshiHipAttk (vtable 0x80AF09F0 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_hitCallback_YoshiHipAttk(GM_CTX) {
    collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150(ctx, base); return;
}

/* 0x80A261E0: daEnIgaPuku_c::hitCallback_HipAttk (vtable 0x80AF09F0 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80A261F0: daEnIgaPuku_c::hitCallback_Spin (vtable 0x80AF09F0 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80A26200: daEnIgaPuku_c::hitCallback_Slip (vtable 0x80AF09F0 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei3_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80A26210: daEnIgaPuku_c::dtor (vtable 0x80AF09F0 + 0x48) */
static void ei3_dtor(GM_CTX) {
    I2_FN(0x80A26210u);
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
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A26254u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A26268u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x5F0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A26284u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A26298u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A262A8u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80A262B4u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80A262C0u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A262CCu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A262DCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A26300: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ei3_sinit(GM_CTX) {
    I2_FN(0x80A26300u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, EI3_PROFILE);
    R(3) = R(29) + 760;
    NV_R(27, gm_u32(R(29) + 760));
    R(6) = R(29) + 772;
    R(5) = R(29) + 784;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EI3_BSS_64C8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 940;
    R(10) = gm_u32(R(29) + 772);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 784);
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
    BL(0x80A26384u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, EI3_DATA_0E08);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80A20000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 26384;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A263ECu, __register_global_object_809A2E40);
    R(3) = R(29) + 796;
    R(6) = R(29) + 808;
    R(5) = R(29) + 820;
    NV_R(27, gm_u32(R(29) + 796));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 808);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 820);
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
    BL(0x80A2644Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 26384;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A264A8u, __register_global_object_809A2E40);
    R(3) = R(29) + 832;
    R(6) = R(29) + 844;
    R(5) = R(29) + 856;
    NV_R(27, gm_u32(R(29) + 832));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 996;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 844);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 856);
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
    BL(0x80A26508u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 26384;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80A26564u, __register_global_object_809A2E40);
    R(3) = R(29) + 868;
    R(6) = R(29) + 880;
    R(5) = R(29) + 892;
    NV_R(27, gm_u32(R(29) + 868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 880);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 892);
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
    BL(0x80A265C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26384;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80A26620u, __register_global_object_809A2E40);
    R(5) = R(29) + 904;
    R(4) = R(29) + 916;
    R(3) = R(29) + 928;
    R(11) = gm_u32(R(29) + 904);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1060);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 916);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 928);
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
    BL(0x80A2667Cu, hle_fn_3_83A00);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80A2668Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EI3_DATA_0DD4;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A26770;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 256;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(29));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x80A266F8u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* 0x80A267D0: not read further (by use): no calls */
static void ei3_267d0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e8_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en08) */
GM_HLE_INT (fn_3_73170, A(0), EH_SIZE) { eh_build(GM_PASS); }
GM_HLE_INT (fn_3_731C0, A(0), EH_SIZE) { eh_create(GM_PASS); }
GM_HLE_INT (fn_3_731D0, A(0), EH_SIZE) { eh_15fa0(GM_PASS); }
GM_HLE_INT (fn_3_73250, A(0), EH_SIZE) { eh_dtor(GM_PASS); }
GM_HLE_INT (fn_3_732B0, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_73360, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_VOID(fn_3_734E0, A(0), EN_SIZE) { en_createModel_62b0(GM_PASS); }
GM_HLE_INT (fn_3_735D0, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_VOID(fn_3_73670, A(0), EN_SIZE) { en_postExecute(GM_PASS); }
GM_HLE_VOID(fn_3_736C0, A(0), EN_SIZE) { en_calcModel_6490(GM_PASS); }
GM_HLE_INT (fn_3_73800, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_VOID(fn_3_73830, A(0), EN_SIZE) { en_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_73840, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_73890, A(0), EN_SIZE) { en_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_738D0, A(0), EN_SIZE) { en_166a0(GM_PASS); }
GM_HLE_VOID(fn_3_73960, A(0), EN_SIZE) { en_16730(GM_PASS); }
GM_HLE_VOID(fn_3_739B0, A(0), EN_SIZE) { en_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_73A70, A(0), EN_SIZE) { en_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_73B00, A(0), EN_SIZE) { en_setDamage(GM_PASS); }
GM_HLE_VOID(fn_3_73BA0, A(0), EN_SIZE) { en_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_73D30, A(0), EN_SIZE) { en_16b00(GM_PASS); }
GM_HLE_INT (fn_3_73DE0, A(0), EN_SIZE) { en_16bb0(GM_PASS); }
GM_HLE_VOID(fn_3_73E30, A(0), EN_SIZE) { en_16c00(GM_PASS); }
GM_HLE_VOID(fn_3_73E90, A(0), EN_SIZE) { en_16c60(GM_PASS); }
GM_HLE_VOID(fn_3_73EE0, A(0), EN_SIZE) { en_16cb0(GM_PASS); }
GM_HLE_VOID(fn_3_73FB0, A(0), EN_SIZE) { en_16d80(GM_PASS); }
GM_HLE_VOID(fn_3_74050, A(0), EN_SIZE) { en_16e20(GM_PASS); }
GM_HLE_INT (fn_3_740C0, A(0), EN_SIZE) { en_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_741F0, A(0), EN_SIZE) { en_setIceAnm(GM_PASS); }
GM_HLE_INT (fn_3_74210, A(0), EN_SIZE) { en_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_742C0, A(0), EN_SIZE) { en_returnState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_742E0, A(0), EN_SIZE) { en_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_3_74320, A(0), EN_SIZE) { en_effect_70f0(GM_PASS); }
GM_HLE_VOID(fn_3_743E0, A(0), EN_SIZE) { en_effect_71b0(GM_PASS); }
GM_HLE_VOID(fn_3_74480, A(0), EN_SIZE) { en_setAnim_7250(GM_PASS); }
GM_HLE_VOID(fn_3_74510, A(0), EN_SIZE) { en_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_745C0, A(0), EN_SIZE) { en_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_745F0, A(0), EN_SIZE) { en_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_74790, A(0), EN_SIZE) { en_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_747C0, A(0), EN_SIZE) { en_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_747D0, A(0), EN_SIZE) { en_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_74930, A(0), EN_SIZE) { en_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_749C0, A(0), EN_SIZE) { en_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_749D0, A(0), EN_SIZE) { en_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_74BA0, A(0), EN_SIZE) { en_initializeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_74BB0, A(0), EN_SIZE) { en_finalizeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_74BC0, A(0), EN_SIZE) { en_executeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_74CB0, A(0), EN_SIZE) { en_initializeState_Jump_St(GM_PASS); }
GM_HLE_VOID(fn_3_74D20, A(0), EN_SIZE) { en_finalizeState_Jump_St(GM_PASS); }
GM_HLE_VOID(fn_3_74D30, A(0), EN_SIZE) { en_executeState_Jump_St(GM_PASS); }
GM_HLE_VOID(fn_3_74E30, A(0), EN_SIZE) { en_initializeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_74EC0, A(0), EN_SIZE) { en_finalizeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_74ED0, A(0), EN_SIZE) { en_executeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_750A0, A(0), EN_SIZE) { en_initializeState_JumpAttack_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_75110, A(0), EN_SIZE) { en_finalizeState_JumpAttack_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_75120, A(0), EN_SIZE) { en_executeState_JumpAttack_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_751F0, A(0), EN_SIZE) { en_initializeState_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_75260, A(0), EN_SIZE) { en_finalizeState_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_75270, A(0), EN_SIZE) { en_executeState_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_753C0, A(0), EN_SIZE) { en_initializeState_Quake_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_75420, A(0), EN_SIZE) { en_finalizeState_Quake_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_75430, A(0), EN_SIZE) { en_executeState_Quake_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_754A0, A(0), EN_SIZE) { en_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_754F0, A(0), EN_SIZE) { en_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_75500, A(0), EN_SIZE) { en_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_75550, A(0), EN_SIZE) { en_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_755A0, A(0), EN_SIZE) { en_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_755B0, A(0), EN_SIZE) { en_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_75600, A(0), EN_SIZE) { en_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_75640, A(0), EN_SIZE) { en_reviveCc(GM_PASS); }
GM_HLE_INT (fn_3_75680, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_75710, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_3_76060, A(0), EN_SIZE) { en_18e30(GM_PASS); }
GM_HLE_INT (fn_3_76070, A(0), EN_SIZE) { en_18e40(GM_PASS); }
GM_HLE_INT (fn_3_76360, A(0), ENH_SIZE) { enh_build(GM_PASS); }
GM_HLE_INT (fn_3_76470, A(0), ENH_SIZE) { enh_stateIfEFF0_dtor(GM_PASS); }
GM_HLE_INT (fn_3_764D0, A(0), ENH_SIZE) { enh_build_pswich(GM_PASS); }
GM_HLE_INT (fn_3_765E0, A(0), ENH_SIZE) { enh_build_qswich(GM_PASS); }
GM_HLE_INT (fn_3_766F0, A(0), ENH_SIZE) { enh_build_hnswich(GM_PASS); }
GM_HLE_INT (fn_3_76800, A(0), ENH_SIZE) { enh_build_switch_95d0(GM_PASS); }
GM_HLE_INT (fn_3_76910, A(0), ENH_SIZE) { enh_build_switch_96e0(GM_PASS); }
GM_HLE_INT (fn_3_76A20, A(0), ENH_SIZE) { enh_create(GM_PASS); }
GM_HLE_INT (fn_3_76DD0, A(0), ENH_SIZE) { enh_execute(GM_PASS); }
GM_HLE_INT (fn_3_76F60, A(0), ENH_SIZE) { enh_draw(GM_PASS); }
GM_HLE_VOID(fn_3_770A0, A(0), ENH_SIZE) { enh_postDraw(GM_PASS); }
GM_HLE_INT (fn_3_770B0, A(0), ENH_SIZE) { enh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_770E0, A(0), ENH_SIZE) { enh_createModel_9eb0(GM_PASS); }
GM_HLE_VOID(fn_3_77330, A(0), ENH_SIZE) { enh_setAnim_a100(GM_PASS); }
GM_HLE_VOID(fn_3_77450, A(0), ENH_SIZE) { enh_1a220(GM_PASS); }
GM_HLE_VOID(fn_3_77590, A(0), ENH_SIZE) { enh_1a360(GM_PASS); }
GM_HLE_VOID(fn_3_77670, A(0), ENH_SIZE) { enh_1a440(GM_PASS); }
GM_HLE_VOID(fn_3_77730, A(0), ENH_SIZE) { enh_1a500(GM_PASS); }
GM_HLE_VOID(fn_3_777E0, A(0), ENH_SIZE) { enh_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_77800, A(0), ENH_SIZE) { enh_1a5d0(GM_PASS); }
GM_HLE_VOID(fn_3_77880, A(0), ENH_SIZE) { enh_1a650(GM_PASS); }
GM_HLE_VOID(fn_3_778C0, A(0), ENH_SIZE) { enh_1a690(GM_PASS); }
GM_HLE_VOID(fn_3_778EC, A(0), ENH_SIZE) { enh_noop_1a6bc(GM_PASS); }
GM_HLE_VOID(fn_3_778F0, A(0), ENH_SIZE) { enh_1a6c0(GM_PASS); }
GM_HLE_VOID(fn_3_77960, A(0), ENH_SIZE) { enh_1a730(GM_PASS); }
GM_HLE_VOID(fn_3_77AC0, A(0), ENH_SIZE) { enh_1a890(GM_PASS); }
GM_HLE_INT (fn_3_77B40, A(0), ENH_SIZE) { enh_1a910(GM_PASS); }
GM_HLE_VOID(fn_3_77D70, A(0), ENH_SIZE) { enh_1ab40(GM_PASS); }
GM_HLE_VOID(fn_3_77DD0, A(0), ENH_SIZE) { enh_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_77E50, A(0), ENH_SIZE) { enh_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_77E60, A(0), ENH_SIZE) { enh_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_77F10, A(0), ENH_SIZE) { enh_1ace0(GM_PASS); }
GM_HLE_VOID(fn_3_78050, A(0), ENH_SIZE) { enh_effect_ae20(GM_PASS); }
GM_HLE_VOID(fn_3_780D0, A(0), ENH_SIZE) { enh_initializeState_PushReserve(GM_PASS); }
GM_HLE_VOID(fn_3_780E0, A(0), ENH_SIZE) { enh_finalizeState_PushReserve(GM_PASS); }
GM_HLE_VOID(fn_3_780F0, A(0), ENH_SIZE) { enh_executeState_PushReserve(GM_PASS); }
GM_HLE_VOID(fn_3_78128, A(0), ENH_SIZE) { enh_noop_1aef8(GM_PASS); }
GM_HLE_VOID(fn_3_78130, A(0), ENH_SIZE) { enh_initializeState_PushOn(GM_PASS); }
GM_HLE_VOID(fn_3_78250, A(0), ENH_SIZE) { enh_finalizeState_PushOn(GM_PASS); }
GM_HLE_VOID(fn_3_78260, A(0), ENH_SIZE) { enh_executeState_PushOn(GM_PASS); }
GM_HLE_VOID(fn_3_784D0, A(0), ENH_SIZE) { enh_initializeState_DelWait(GM_PASS); }
GM_HLE_VOID(fn_3_784E0, A(0), ENH_SIZE) { enh_finalizeState_DelWait(GM_PASS); }
GM_HLE_VOID(fn_3_784F0, A(0), ENH_SIZE) { enh_executeState_DelWait(GM_PASS); }
GM_HLE_VOID(fn_3_785B0, A(0), ENH_SIZE) { enh_initializeState_Del(GM_PASS); }
GM_HLE_VOID(fn_3_785F0, A(0), ENH_SIZE) { enh_finalizeState_Del(GM_PASS); }
GM_HLE_VOID(fn_3_78600, A(0), ENH_SIZE) { enh_executeState_Del(GM_PASS); }
GM_HLE_VOID(fn_3_78610, A(0), ENH_SIZE) { enh_initializeState_TimerDel(GM_PASS); }
GM_HLE_VOID(fn_3_78650, A(0), ENH_SIZE) { enh_finalizeState_TimerDel(GM_PASS); }
GM_HLE_VOID(fn_3_78660, A(0), ENH_SIZE) { enh_executeState_TimerDel(GM_PASS); }
GM_HLE_VOID(fn_3_78690, A(0), ENH_SIZE) { enh_noop_1b460(GM_PASS); }
GM_HLE_VOID(fn_3_786A0, A(0), ENH_SIZE) { enh_initializeState_PushWait(GM_PASS); }
GM_HLE_VOID(fn_3_786C8, A(0), ENH_SIZE) { enh_noop_1b498(GM_PASS); }
GM_HLE_VOID(fn_3_786D0, A(0), ENH_SIZE) { enh_finalizeState_PushWait(GM_PASS); }
GM_HLE_VOID(fn_3_786E0, A(0), ENH_SIZE) { enh_executeState_PushWait(GM_PASS); }
GM_HLE_VOID(fn_3_78850, A(0), ENH_SIZE) { enh_initializeState_MvOff(GM_PASS); }
GM_HLE_VOID(fn_3_78930, A(0), ENH_SIZE) { enh_finalizeState_MvOff(GM_PASS); }
GM_HLE_VOID(fn_3_78980, A(0), ENH_SIZE) { enh_executeState_MvOff(GM_PASS); }
GM_HLE_INT (fn_3_78AF0, A(0), ENH_SIZE) { enh_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_78B00, A(0), ENH_SIZE) { enh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_78BC0, A(0), ENH_SIZE) { enh_sinit(GM_PASS); }
GM_HLE_INT (fn_3_79370, A(0), EI_SIZE) { ei_build(GM_PASS); }
GM_HLE_INT (fn_3_794E0, A(0), EI_SIZE) { ei_stateIfF818_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_79520, A(0), EI_SIZE) { ei_1c2f0(GM_PASS); }
GM_HLE_VOID(fn_3_79540, A(0), EI_SIZE) { ei_1c310(GM_PASS); }
GM_HLE_VOID(fn_3_79630, A(0), EI_SIZE) { ei_1c400(GM_PASS); }
GM_HLE_VOID(fn_3_79660, A(0), EI_SIZE) { ei_1c430(GM_PASS); }
GM_HLE_VOID(fn_3_79720, A(0), EI_SIZE) { ei_1c4f0(GM_PASS); }
GM_HLE_VOID(fn_3_79890, A(0), EI_SIZE) { ei_1c660(GM_PASS); }
GM_HLE_VOID(fn_3_79A70, A(0), EI_SIZE) { ei_createModel_c840(GM_PASS); }
GM_HLE_VOID(fn_3_79BD0, A(0), EI_SIZE) { ei_1c9a0(GM_PASS); }
GM_HLE_VOID(fn_3_79CA0, A(0), EI_SIZE) { ei_1ca70(GM_PASS); }
GM_HLE_VOID(fn_3_79D00, A(0), EI_SIZE) { ei_1cad0(GM_PASS); }
GM_HLE_VOID(fn_3_79DD0, A(0), EI_SIZE) { ei_1cba0(GM_PASS); }
GM_HLE_VOID(fn_3_79ED0, A(0), EI_SIZE) { ei_1cca0(GM_PASS); }
GM_HLE_VOID(fn_3_79F40, A(0), EI_SIZE) { ei_calcModel_cd10(GM_PASS); }
GM_HLE_VOID(fn_3_7A080, A(0), EI_SIZE) { ei_1ce50(GM_PASS); }
GM_HLE_VOID(fn_3_7A1D0, A(0), EI_SIZE) { ei_1cfa0(GM_PASS); }
GM_HLE_VOID(fn_3_7A270, A(0), EI_SIZE) { ei_1d040(GM_PASS); }
GM_HLE_INT (fn_3_7A2D0, A(0), EI_SIZE) { ei_1d0a0(GM_PASS); }
GM_HLE_VOID(fn_3_7A340, A(0), EI_SIZE) { ei_1d110(GM_PASS); }
GM_HLE_VOID(fn_3_7A370, A(0), EI_SIZE) { ei_1d140(GM_PASS); }
GM_HLE_VOID(fn_3_7A4B0, A(0), EI_SIZE) { ei_1d280(GM_PASS); }
GM_HLE_VOID(fn_3_7A510, A(0), EI_SIZE) { ei_1d2e0(GM_PASS); }
GM_HLE_VOID(fn_3_7A550, A(0), EI_SIZE) { ei_1d320(GM_PASS); }
GM_HLE_VOID(fn_3_7A5A0, A(0), EI_SIZE) { ei_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_7A610, A(0), EI_SIZE) { ei_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_3_7A6B0, A(0), EI_SIZE) { ei_1d480(GM_PASS); }
GM_HLE_VOID(fn_3_7A720, A(0), EI_SIZE) { ei_1d4f0(GM_PASS); }
GM_HLE_VOID(fn_3_7A770, A(0), EI_SIZE) { ei_1d540(GM_PASS); }
GM_HLE_VOID(fn_3_7A7D0, A(0), EI_SIZE) { ei_1d5a0(GM_PASS); }
GM_HLE_VOID(fn_3_7A910, A(0), EI_SIZE) { ei_1d6e0(GM_PASS); }
GM_HLE_VOID(fn_3_7AA40, A(0), EI_SIZE) { ei_1d810(GM_PASS); }
GM_HLE_INT (fn_3_7AAA0, A(0), EI_SIZE) { ei_1d870(GM_PASS); }
GM_HLE_INT (fn_3_7ABB0, A(0), EI_SIZE) { ei_1d980(GM_PASS); }
GM_HLE_VOID(fn_3_7ACB0, A(0), EI_SIZE) { ei_1da80(GM_PASS); }
GM_HLE_VOID(fn_3_7AD90, A(0), EI_SIZE) { ei_1db60(GM_PASS); }
GM_HLE_INT (fn_3_7AE00, A(0), EI_SIZE) { ei_1dbd0(GM_PASS); }
GM_HLE_VOID(fn_3_7AED0, A(0), EI_SIZE) { ei_poisonSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_3_7AFD0, A(0), EI_SIZE) { ei_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_7B250, A(0), EI_SIZE) { ei_1e020(GM_PASS); }
GM_HLE_VOID(fn_3_7B280, A(0), EI_SIZE) { ei_1e050(GM_PASS); }
GM_HLE_INT (fn_3_7B300, A(0), EI_SIZE) { ei_create(GM_PASS); }
GM_HLE_INT (fn_3_7B460, A(0), EI_SIZE) { ei_execute(GM_PASS); }
GM_HLE_INT (fn_3_7B560, A(0), EI_SIZE) { ei_draw(GM_PASS); }
GM_HLE_INT (fn_3_7B590, A(0), EI_SIZE) { ei_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_7B5C0, A(0), EI_SIZE) { ei_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_7B5D0, A(0), EI_SIZE) { ei_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_7B6D0, A(0), EI_SIZE) { ei_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_7B790, A(0), EI_SIZE) { ei_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_7B7A0, A(0), EI_SIZE) { ei_hitCallback_WireNet(GM_PASS); }
GM_HLE_VOID(fn_3_7B7B0, A(0), EI_SIZE) { ei_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_7B7C0, A(0), EI_SIZE) { ei_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_7B7E0, A(0), EI_SIZE) { ei_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_VOID(fn_3_7B820, A(0), EI_SIZE) { ei_hitCallback_Cannon(GM_PASS); }
GM_HLE_VOID(fn_3_7B920, A(0), EI_SIZE) { ei_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_7B930, A(0), EI_SIZE) { ei_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_7B970, A(0), EI_SIZE) { ei_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_7B9B0, A(0), EI_SIZE) { ei_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_7BA10, A(0), EI_SIZE) { ei_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_7BAF0, A(0), EI_SIZE) { ei_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_7BB00, A(0), EI_SIZE) { e8_selftest(GM_PASS); ei_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_7BC40, A(0), EI_SIZE) { ei_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_7BDC0, A(0), EI_SIZE) { ei_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_7BDD0, A(0), EI_SIZE) { ei_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_7C390, A(0), EI_SIZE) { ei_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_7C3F0, A(0), EI_SIZE) { ei_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_7C400, A(0), EI_SIZE) { ei_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_7C4F0, A(0), EI_SIZE) { ei_initializeState_DieFumiFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C500, A(0), EI_SIZE) { ei_finalizeState_DieFumiFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C510, A(0), EI_SIZE) { ei_executeState_DieFumiFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C5D0, A(0), EI_SIZE) { ei_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C630, A(0), EI_SIZE) { ei_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C640, A(0), EI_SIZE) { ei_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_7C6E0, A(0), EI_SIZE) { ei_1f4b0(GM_PASS); }
GM_HLE_INT (fn_3_7C960, A(0), EI_SIZE) { ei_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_7CA60, A(0), EI_SIZE) { ei_sinit(GM_PASS); }
GM_HLE_INT (fn_3_7CF40, A(0), EI_SIZE) { ei_1fd10(GM_PASS); }
GM_HLE_INT (fn_3_7CF50, A(0), EI_SIZE) { ei_1fd20(GM_PASS); }
GM_HLE_INT (fn_3_7D240, A(0), ENI_SIZE) { eni_build(GM_PASS); }
GM_HLE_INT (fn_3_7D360, A(0), ENI_SIZE) { eni_20130(GM_PASS); }
GM_HLE_VOID(fn_3_7D400, A(0), ENI_SIZE) { eni_201d0(GM_PASS); }
GM_HLE_VOID(fn_3_7D430, A(0), ENI_SIZE) { eni_20200(GM_PASS); }
GM_HLE_INT (fn_3_7D480, A(0), ENI_SIZE) { eni_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_7D4AC, A(0), ENI_SIZE) { eni_noop_2027c(GM_PASS); }
GM_HLE_VOID(fn_3_7D4B0, A(0), ENI_SIZE) { eni_20280(GM_PASS); }
GM_HLE_VOID(fn_3_7D520, A(0), ENI_SIZE) { eni_202f0(GM_PASS); }
GM_HLE_VOID(fn_3_7D5C0, A(0), ENI_SIZE) { eni_initializeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_7D660, A(0), ENI_SIZE) { eni_finalizeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_7D670, A(0), ENI_SIZE) { eni_executeState_JumpAttack(GM_PASS); }
GM_HLE_VOID(fn_3_7D800, A(0), ENI_SIZE) { eni_205d0(GM_PASS); }
GM_HLE_VOID(fn_3_7D810, A(0), ENI_SIZE) { eni_thunk_205e0(GM_PASS); }
GM_HLE_VOID(fn_3_7D820, A(0), ENI_SIZE) { eni_noop_205f0(GM_PASS); }
GM_HLE_VOID(fn_3_7D830, A(0), ENI_SIZE) { eni_20600(GM_PASS); }
GM_HLE_VOID(fn_3_7D840, A(0), ENI_SIZE) { eni_20610(GM_PASS); }
GM_HLE_VOID(fn_3_7D880, A(0), ENI_SIZE) { eni_noop_20650(GM_PASS); }
GM_HLE_INT (fn_3_7D890, A(0), ENI_SIZE) { eni_20660(GM_PASS); }
GM_HLE_INT (fn_3_7D8A0, A(0), ENI_SIZE) { eni_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_7D970, A(0), ENI_SIZE) { eni_sinit(GM_PASS); }
GM_HLE_INT (fn_3_7DC00, A(0), EI2_SIZE) { ei2_build(GM_PASS); }
GM_HLE_INT (fn_3_7DCC0, A(0), EI2_SIZE) { ei2_create(GM_PASS); }
GM_HLE_INT (fn_3_7DE90, A(0), EI2_SIZE) { ei2_execute(GM_PASS); }
GM_HLE_INT (fn_3_7DF00, A(0), EI2_SIZE) { ei2_draw(GM_PASS); }
GM_HLE_INT (fn_3_7E040, A(0), EI2_SIZE) { ei2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_7E050, A(0), EI2_SIZE) { ei2_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_7E094, A(0), EI2_SIZE) { ei2_noop_20e64(GM_PASS); }
GM_HLE_VOID(fn_3_7E0A0, A(0), EI2_SIZE) { ei2_20e70(GM_PASS); }
GM_HLE_VOID(fn_3_7E120, A(0), EI2_SIZE) { ei2_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_7E1A0, A(0), EI2_SIZE) { ei2_hitCallback_Slip(GM_PASS); }
GM_HLE_VOID(fn_3_7E1D0, A(0), EI2_SIZE) { ei2_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_7E210, A(0), EI2_SIZE) { ei2_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_7E240, A(0), EI2_SIZE) { ei2_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_7E2C0, A(0), EI2_SIZE) { ei2_createModel_1090(GM_PASS); }
GM_HLE_VOID(fn_3_7E480, A(0), EI2_SIZE) { ei2_setAnim_1250(GM_PASS); }
GM_HLE_VOID(fn_3_7E540, A(0), EI2_SIZE) { ei2_21310(GM_PASS); }
GM_HLE_INT (fn_3_7E550, A(0), EI2_SIZE) { ei2_21320(GM_PASS); }
GM_HLE_VOID(fn_3_7E630, A(0), EI2_SIZE) { ei2_21400(GM_PASS); }
GM_HLE_VOID(fn_3_7E690, A(0), EI2_SIZE) { ei2_effect_1460(GM_PASS); }
GM_HLE_VOID(fn_3_7E7D0, A(0), EI2_SIZE) { ei2_initializeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E7E0, A(0), EI2_SIZE) { ei2_finalizeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E7F0, A(0), EI2_SIZE) { ei2_executeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E870, A(0), EI2_SIZE) { ei2_initializeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E8B0, A(0), EI2_SIZE) { ei2_finalizeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E8C0, A(0), EI2_SIZE) { ei2_executeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E930, A(0), EI2_SIZE) { ei2_initializeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E940, A(0), EI2_SIZE) { ei2_finalizeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E950, A(0), EI2_SIZE) { ei2_executeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_7E9C0, A(0), EI2_SIZE) { ei2_initializeState_ParentDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E9D0, A(0), EI2_SIZE) { ei2_finalizeState_ParentDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E9E0, A(0), EI2_SIZE) { ei2_executeState_ParentDel(GM_PASS); }
GM_HLE_VOID(fn_3_7E9F0, A(0), EI2_SIZE) { ei2_initializeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EA00, A(0), EI2_SIZE) { ei2_finalizeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EA70, A(0), EI2_SIZE) { ei2_executeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EB90, A(0), EI2_SIZE) { ei2_initializeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EBA0, A(0), EI2_SIZE) { ei2_finalizeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EBB0, A(0), EI2_SIZE) { ei2_executeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_7EC10, A(0), EI2_SIZE) { ei2_initializeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_7EC20, A(0), EI2_SIZE) { ei2_finalizeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_7EC30, A(0), EI2_SIZE) { ei2_executeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_7ECE0, A(0), EI2_SIZE) { ei2_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_7ED20, A(0), EI2_SIZE) { ei2_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_7ED30, A(0), EI2_SIZE) { ei2_executeState_DownMove(GM_PASS); }
GM_HLE_INT (fn_3_7EDB0, A(0), EI2_SIZE) { ei2_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_7EDC0, A(0), EI2_SIZE) { ei2_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_7EE50, A(0), EI2_SIZE) { ei2_sinit(GM_PASS); }
GM_HLE_INT (fn_3_7F600, A(0), EIK_SIZE) { eik_build(GM_PASS); }
GM_HLE_INT (fn_3_7F740, A(0), EIK_SIZE) { eik_create(GM_PASS); }
GM_HLE_VOID(fn_3_7F840, A(0), EIK_SIZE) { eik_createModel_2610(GM_PASS); }
GM_HLE_INT (fn_3_7F9C0, A(0), EIK_SIZE) { eik_execute(GM_PASS); }
GM_HLE_INT (fn_3_7FA10, A(0), EIK_SIZE) { eik_draw(GM_PASS); }
GM_HLE_VOID(fn_3_7FA40, A(0), EIK_SIZE) { eik_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_7FA50, A(0), EIK_SIZE) { eik_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_7FA60, A(0), EIK_SIZE) { eik_calcModel_2830(GM_PASS); }
GM_HLE_VOID(fn_3_7FBF0, A(0), EIK_SIZE) { eik_229c0(GM_PASS); }
GM_HLE_VOID(fn_3_7FC40, A(0), EIK_SIZE) { eik_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_7FD10, A(0), EIK_SIZE) { eik_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_7FDF0, A(0), EIK_SIZE) { eik_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_7FE90, A(0), EIK_SIZE) { eik_EtcDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_7FF70, A(0), EIK_SIZE) { eik_setDamage(GM_PASS); }
GM_HLE_INT (fn_3_80160, A(0), EIK_SIZE) { eik_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_80178, A(0), EIK_SIZE) { eik_noop_22f48(GM_PASS); }
GM_HLE_INT (fn_3_80180, A(0), EIK_SIZE) { eik_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_80198, A(0), EIK_SIZE) { eik_noop_22f68(GM_PASS); }
GM_HLE_INT (fn_3_801A0, A(0), EIK_SIZE) { eik_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_80270, A(0), EIK_SIZE) { eik_hitCallback_Slip(GM_PASS); }
GM_HLE_VOID(fn_3_80288, A(0), EIK_SIZE) { eik_noop_23058(GM_PASS); }
GM_HLE_INT (fn_3_80290, A(0), EIK_SIZE) { eik_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_80300, A(0), EIK_SIZE) { eik_playSound_30d0(GM_PASS); }
GM_HLE_VOID(fn_3_80380, A(0), EIK_SIZE) { eik_23150(GM_PASS); }
GM_HLE_INT (fn_3_803E0, A(0), EIK_SIZE) { eik_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_805C0, A(0), EIK_SIZE) { eik_effect_3390(GM_PASS); }
GM_HLE_VOID(fn_3_80620, A(0), EIK_SIZE) { eik_setAnim_33f0(GM_PASS); }
GM_HLE_VOID(fn_3_80690, A(0), EIK_SIZE) { eik_setAnim_3460(GM_PASS); }
GM_HLE_VOID(fn_3_80700, A(0), EIK_SIZE) { eik_setAnim_34d0(GM_PASS); }
GM_HLE_VOID(fn_3_80770, A(0), EIK_SIZE) { eik_setAnim_3540(GM_PASS); }
GM_HLE_VOID(fn_3_807E0, A(0), EIK_SIZE) { eik_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_80860, A(0), EIK_SIZE) { eik_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_80870, A(0), EIK_SIZE) { eik_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_808E0, A(0), EIK_SIZE) { eik_initializeState_KyoroSt(GM_PASS); }
GM_HLE_VOID(fn_3_808F0, A(0), EIK_SIZE) { eik_finalizeState_KyoroSt(GM_PASS); }
GM_HLE_VOID(fn_3_80900, A(0), EIK_SIZE) { eik_executeState_KyoroSt(GM_PASS); }
GM_HLE_VOID(fn_3_80970, A(0), EIK_SIZE) { eik_initializeState_Kyoro(GM_PASS); }
GM_HLE_VOID(fn_3_80A10, A(0), EIK_SIZE) { eik_finalizeState_Kyoro(GM_PASS); }
GM_HLE_VOID(fn_3_80A20, A(0), EIK_SIZE) { eik_executeState_Kyoro(GM_PASS); }
GM_HLE_VOID(fn_3_80B00, A(0), EIK_SIZE) { eik_initializeState_IgaWalk(GM_PASS); }
GM_HLE_VOID(fn_3_80B60, A(0), EIK_SIZE) { eik_finalizeState_IgaWalk(GM_PASS); }
GM_HLE_VOID(fn_3_80B70, A(0), EIK_SIZE) { eik_executeState_IgaWalk(GM_PASS); }
GM_HLE_VOID(fn_3_80C40, A(0), EIK_SIZE) { eik_initializeState_IgaTurn(GM_PASS); }
GM_HLE_VOID(fn_3_80C60, A(0), EIK_SIZE) { eik_finalizeState_IgaTurn(GM_PASS); }
GM_HLE_VOID(fn_3_80C70, A(0), EIK_SIZE) { eik_executeState_IgaTurn(GM_PASS); }
GM_HLE_VOID(fn_3_80D60, A(0), EIK_SIZE) { eik_initializeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_80E40, A(0), EIK_SIZE) { eik_finalizeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_80E50, A(0), EIK_SIZE) { eik_executeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_80F60, A(0), EIK_SIZE) { eik_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_81050, A(0), EIK_SIZE) { eik_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_81060, A(0), EIK_SIZE) { eik_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_81230, A(0), EIK_SIZE) { eik_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_81270, A(0), EIK_SIZE) { eik_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_81360, A(0), EIK_SIZE) { eik_sinit(GM_PASS); }
GM_HLE_INT (fn_3_819B0, A(0), EIK_SIZE) { eik_24780(GM_PASS); }
GM_HLE_INT (fn_3_81CA0, A(0), EI3_SIZE) { ei3_build(GM_PASS); }
GM_HLE_INT (fn_3_81D90, A(0), EI3_SIZE) { ei3_create(GM_PASS); }
GM_HLE_VOID(fn_3_81F20, A(0), EI3_SIZE) { ei3_createModel_4cf0(GM_PASS); }
GM_HLE_INT (fn_3_82010, A(0), EI3_SIZE) { ei3_execute(GM_PASS); }
GM_HLE_INT (fn_3_82130, A(0), EI3_SIZE) { ei3_draw(GM_PASS); }
GM_HLE_VOID(fn_3_82160, A(0), EI3_SIZE) { ei3_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_82170, A(0), EI3_SIZE) { ei3_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_82180, A(0), EI3_SIZE) { ei3_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_82210, A(0), EI3_SIZE) { ei3_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_82270, A(0), EI3_SIZE) { ei3_YoshiFumiJumpSet(GM_PASS); }
GM_HLE_VOID(fn_3_82280, A(0), EI3_SIZE) { ei3_calcModel_5050(GM_PASS); }
GM_HLE_VOID(fn_3_82380, A(0), EI3_SIZE) { ei3_25150(GM_PASS); }
GM_HLE_VOID(fn_3_823D0, A(0), EI3_SIZE) { ei3_251a0(GM_PASS); }
GM_HLE_INT (fn_3_82500, A(0), EI3_SIZE) { ei3_252d0(GM_PASS); }
GM_HLE_VOID(fn_3_82600, A(0), EI3_SIZE) { ei3_playSound_53d0(GM_PASS); }
GM_HLE_INT (fn_3_82750, A(0), EI3_SIZE) { ei3_25520(GM_PASS); }
GM_HLE_VOID(fn_3_82790, A(0), EI3_SIZE) { ei3_25560(GM_PASS); }
GM_HLE_VOID(fn_3_827D0, A(0), EI3_SIZE) { ei3_255a0(GM_PASS); }
GM_HLE_INT (fn_3_82830, A(0), EI3_SIZE) { ei3_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_82940, A(0), EI3_SIZE) { ei3_25710(GM_PASS); }
GM_HLE_INT (fn_3_829A0, A(0), EI3_SIZE) { ei3_25770(GM_PASS); }
GM_HLE_VOID(fn_3_82A10, A(0), EI3_SIZE) { ei3_257e0(GM_PASS); }
GM_HLE_VOID(fn_3_82AC0, A(0), EI3_SIZE) { ei3_setAnim_5890(GM_PASS); }
GM_HLE_INT (fn_3_82B30, A(0), EI3_SIZE) { ei3_25900(GM_PASS); }
GM_HLE_VOID(fn_3_82BC0, A(0), EI3_SIZE) { ei3_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_82C30, A(0), EI3_SIZE) { ei3_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_82C40, A(0), EI3_SIZE) { ei3_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_82DF0, A(0), EI3_SIZE) { ei3_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_82E20, A(0), EI3_SIZE) { ei3_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_82E30, A(0), EI3_SIZE) { ei3_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_82F00, A(0), EI3_SIZE) { ei3_initializeState_JumpReady(GM_PASS); }
GM_HLE_VOID(fn_3_82F80, A(0), EI3_SIZE) { ei3_finalizeState_JumpReady(GM_PASS); }
GM_HLE_VOID(fn_3_82F90, A(0), EI3_SIZE) { ei3_executeState_JumpReady(GM_PASS); }
GM_HLE_VOID(fn_3_83070, A(0), EI3_SIZE) { ei3_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_830F0, A(0), EI3_SIZE) { ei3_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_83110, A(0), EI3_SIZE) { ei3_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_83260, A(0), EI3_SIZE) { ei3_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_832B0, A(0), EI3_SIZE) { ei3_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_832C0, A(0), EI3_SIZE) { ei3_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_833C0, A(0), EI3_SIZE) { ei3_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_3_833E0, A(0), EI3_SIZE) { ei3_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_833F0, A(0), EI3_SIZE) { ei3_YoshiFumiScoreSet(GM_PASS); }
GM_HLE_VOID(fn_3_83400, A(0), EI3_SIZE) { ei3_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_83410, A(0), EI3_SIZE) { ei3_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_83420, A(0), EI3_SIZE) { ei3_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_83430, A(0), EI3_SIZE) { ei3_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_83440, A(0), EI3_SIZE) { ei3_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_83530, A(0), EI3_SIZE) { ei3_sinit(GM_PASS); }
GM_HLE_INT (fn_3_83A00, A(0), EI3_SIZE) { ei3_267d0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en08)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-08.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E8_SCRATCH          0x80380000u
#define E8_SCRATCH_LEN      0x2000
#define E8_S_PTR            (E8_SCRATCH + 0x1FF0)
#define E8_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E8_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E8_LOWMEM_LEN       0x20000
static const gm_test_t e8_tests[] = {
    GM_TEST(fn_3_731C0, 0, ""), GM_TEST(fn_3_73830, 0, ""), GM_TEST(fn_3_73D30, 0, "PP"), GM_TEST(fn_3_745C0, 0, "i"),
    GM_TEST(fn_3_74790, 0, "ii"), GM_TEST(fn_3_747C0, 0, ""), GM_TEST(fn_3_749C0, 0, ""), GM_TEST(fn_3_74BA0, 0, ""),
    GM_TEST(fn_3_74BB0, 0, ""), GM_TEST(fn_3_74D20, 0, ""), GM_TEST(fn_3_74EC0, 0, ""), GM_TEST(fn_3_75110, 0, ""),
    GM_TEST(fn_3_75260, 0, ""), GM_TEST(fn_3_75420, 0, ""), GM_TEST(fn_3_76060, 0, ""), GM_TEST(fn_3_76070, 0, ""),
    GM_TEST(fn_3_777E0, 0, "i"), GM_TEST(fn_3_778EC, 0, ""), GM_TEST(fn_3_77E50, 0, ""), GM_TEST(fn_3_780D0, 0, ""),
    GM_TEST(fn_3_780E0, 0, ""), GM_TEST(fn_3_78128, 0, ""), GM_TEST(fn_3_78250, 0, ""), GM_TEST(fn_3_784E0, 0, ""),
    GM_TEST(fn_3_785F0, 0, ""), GM_TEST(fn_3_78600, 0, ""), GM_TEST(fn_3_78650, 0, ""), GM_TEST(fn_3_78690, 0, ""),
    GM_TEST(fn_3_786C8, 0, ""), GM_TEST(fn_3_786D0, 0, ""), GM_TEST(fn_3_78AF0, 0, ""), GM_TEST(fn_3_79520, 0, "i"),
    GM_TEST(fn_3_7A340, 0, ""), GM_TEST(fn_3_7A770, 0, "i"), GM_TEST(fn_3_7B250, 0, "i"), GM_TEST(fn_3_7B790, 0, ""),
    GM_TEST(fn_3_7B7A0, 0, ""), GM_TEST(fn_3_7B920, 0, ""), GM_TEST(fn_3_7BAF0, 0, ""), GM_TEST(fn_3_7BDC0, 0, ""),
    GM_TEST(fn_3_7C3F0, 0, ""), GM_TEST(fn_3_7C4F0, 0, ""), GM_TEST(fn_3_7CF40, 0, ""), GM_TEST(fn_3_7CF50, 0, ""),
    GM_TEST(fn_3_7D360, 0, "ii"), GM_TEST(fn_3_7D400, 0, "ii"), GM_TEST(fn_3_7D4AC, 0, ""), GM_TEST(fn_3_7D660, 0, ""),
    GM_TEST(fn_3_7D800, 0, ""), GM_TEST(fn_3_7D820, 0, ""), GM_TEST(fn_3_7D830, 0, ""), GM_TEST(fn_3_7D880, 0, ""),
    GM_TEST(fn_3_7D890, 0, ""), GM_TEST(fn_3_7E040, 0, ""), GM_TEST(fn_3_7E094, 0, ""), GM_TEST(fn_3_7E7D0, 0, ""),
    GM_TEST(fn_3_7E7E0, 0, ""), GM_TEST(fn_3_7E8B0, 0, ""), GM_TEST(fn_3_7E940, 0, ""), GM_TEST(fn_3_7E9C0, 0, ""),
    GM_TEST(fn_3_7E9D0, 0, ""), GM_TEST(fn_3_7E9E0, 0, ""), GM_TEST(fn_3_7E9F0, 0, ""), GM_TEST(fn_3_7EA00, 0, "PP"),
    GM_TEST(fn_3_7EBA0, 0, ""), GM_TEST(fn_3_7EC10, 0, ""), GM_TEST(fn_3_7EC20, 0, ""), GM_TEST(fn_3_7ED20, 0, ""),
    GM_TEST(fn_3_7EDB0, 0, ""), GM_TEST(fn_3_7FA40, 0, ""), GM_TEST(fn_3_7FA50, 0, ""), GM_TEST(fn_3_80178, 0, ""),
    GM_TEST(fn_3_80198, 0, ""), GM_TEST(fn_3_80288, 0, ""), GM_TEST(fn_3_80860, 0, ""), GM_TEST(fn_3_808E0, 0, ""),
    GM_TEST(fn_3_808F0, 0, ""), GM_TEST(fn_3_80A10, 0, ""), GM_TEST(fn_3_80B60, 0, ""), GM_TEST(fn_3_80C40, 0, "i"),
    GM_TEST(fn_3_80C60, 0, ""), GM_TEST(fn_3_80E40, 0, ""), GM_TEST(fn_3_819B0, 0, ""), GM_TEST(fn_3_82160, 0, ""),
    GM_TEST(fn_3_82170, 0, ""), GM_TEST(fn_3_82750, 0, "i"), GM_TEST(fn_3_829A0, 0, "iP"), GM_TEST(fn_3_82BC0, 0, "Pi"),
    GM_TEST(fn_3_82C30, 0, ""), GM_TEST(fn_3_82DF0, 0, "i"), GM_TEST(fn_3_82E20, 0, ""), GM_TEST(fn_3_82F80, 0, ""),
    GM_TEST(fn_3_830F0, 0, "i"), GM_TEST(fn_3_832B0, 0, ""), GM_TEST(fn_3_833F0, 0, ""), GM_TEST(fn_3_83410, 0, ""),
    GM_TEST(fn_3_83420, 0, ""), GM_TEST(fn_3_83430, 0, ""), GM_TEST(fn_3_83A00, 0, ""),
};
static void e8_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E8_SCRATCH_LEN; a += 4)
        gm_set_u32(E8_SCRATCH + a, gm_rand() % 2 ? E8_SCRATCH + (gm_rand() % E8_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e8_arg(char k) {
    if (k == 'P') return E8_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e8_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en08")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E8_SCRATCH, E8_SCRATCH_LEN, E8_LOWMEM, E8_LOWMEM_LEN };
    const gm_selftest_t t = { "en08", e8_tests, (int)(sizeof e8_tests / sizeof *e8_tests), 300, r, 2, e8_randomize, e8_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
