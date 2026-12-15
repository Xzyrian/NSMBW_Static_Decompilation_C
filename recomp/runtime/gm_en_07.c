/* gm_en_07.c - d_enemiesNP's enemy units (linked 0x80A04150-0x80A15F3F), the profiles built at
 * 0x80A04150-0x80A131E0: daEnGesso_c (EN_GESSO), daEnGessoChild_c (EN_GESSO_CHILD),
 * daEnGhostJugem_c (EN_GHOST_JUGEM), daEnGlpole_c (EN_GOALPOLE), daEnGokubutoBigPileUnder_c
 * (EN_GOKUBUTO_BIGPILE_UNDER), daEnGokubutoBigPileUpper_c (EN_GOKUBUTO_BIGPILE_UPPER),
 * daEnGreenCoin_c (EN_GREENCOIN), daEnGuraRock_c (EN_GURA_ROCK), daEnGuraYuka_c (EN_GURA_YUKA),
 * daEnGuru_c (EN_GURUGURU), daEnHammerBros_c (EN_HAMMERBROS), daEnHanachan_c (EN_HANACHAN): the
 * game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-07.md). Functions
 * that were in gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnGhostJugem_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-
 * Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts
 * "probably" is a reading of its calls and fields, not of every branch; "not read further" lists
 * what a function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EG_SIZE             1848        /* daEnGesso_c */
#define EGC_SIZE            1480        /* daEnGessoChild_c */
#define EGJ_SIZE            1320        /* daEnGhostJugem_c */
#define EN_SIZE             2736        /* daEnGlpole_c */
#define EGBU_SIZE           1704        /* daEnGokubutoBigPileUnder_c */
#define ENGBU_SIZE          1704        /* daEnGokubutoBigPileUpper_c */
#define ENG_SIZE            1584        /* daEnGreenCoin_c */
#define EGR_SIZE            1160        /* daEnGuraRock_c */
#define EGY_SIZE            1184        /* daEnGuraYuka_c */
#define EG2_SIZE            1496        /* daEnGuru_c */
#define EH_SIZE             2152        /* daEnHammerBros_c */
#define ENH_SIZE            2440        /* daEnHanachan_c */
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
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTORMNG_P          0x80429D40u /* dActorMng_c::m_instance */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIESMOKE 0x80357C74u /* dEn_c::StateID_DieSmoke */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_80302414          0x80302414u /* (by use) */
#define D_80302738          0x80302738u /* (by use) */
#define D_80305F10          0x80305F10u /* (by use) */
#define D_8031588C          0x8031588Cu /* (by use) */
#define D_803158D8          0x803158D8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80352BF4          0x80352BF4u /* (by use) */
#define D_80352C34          0x80352C34u /* (by use) */
#define D_80352C74          0x80352C74u /* (by use) */
#define D_80352CB4          0x80352CB4u /* (by use) */
#define D_80352CF4          0x80352CF4u /* (by use) */
#define D_80353BA4          0x80353BA4u /* (by use) */
#define D_80353BE4          0x80353BE4u /* (by use) */
#define D_80353C24          0x80353C24u /* (by use) */
#define D_80353C64          0x80353C64u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80429CFA          0x80429CFAu /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_809A2EE0          0x809A2EE0u /* (by use) */
#define D_809A3040          0x809A3040u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809D2930          0x809D2930u /* (by use) */
#define D_80A11030          0x80A11030u /* (by use) */
#define D_80A119F0          0x80A119F0u /* (by use) */
#define D_80A15BF0          0x80A15BF0u /* (by use) */
#define EG2_BSS_5878        0x80B15878u /* (daEnGuru_c's bss, by use) */
#define EG2_DATA_5DC0       0x80AD5DC0u /* (daEnGuru_c's data, by use) */
#define EG2_DATA_D544       0x80AED544u /* (daEnGuru_c's data, by use) */
#define EG2_DATA_D828       0x80AED828u /* (daEnGuru_c's data, by use) */
#define EG2_PROFILE         0x80AED520u /* the profile EN_GURUGURU (its build first) and the unit's data after it */
#define EG2_RO_06B0         0x80AD06B0u /* (daEnGuru_c's rodata, by use) */
#define EG2_SID_ROLL        0x80B15888u /* daEnGuru_c StateID_Roll (sFStateID_c, its static init) */
#define EG2_VTABLE          0x80AED550u /* daEnGuru_c's vtable */
#define EGBU_BSS_55C0       0x80B155C0u /* (daEnGokubutoBigPileUnder_c's bss, by use) */
#define EGBU_DATA_C8F0      0x80AEC8F0u /* (daEnGokubutoBigPileUnder_c's data, by use) */
#define EGBU_PROFILE        0x80AEC528u /* the profile EN_GOKUBUTO_BIGPILE_UNDER (its build first) and the unit's data after it */
#define EGBU_RO_03A0        0x80AD03A0u /* (daEnGokubutoBigPileUnder_c's rodata, by use) */
#define EGBU_VTABLE         0x80AEC564u /* daEnGokubutoBigPileUnder_c's vtable */
#define EGC_BSS_5360        0x80B15360u /* (daEnGessoChild_c's bss, by use) */
#define EGC_DATA_5DC0       0x80AD5DC0u /* (daEnGessoChild_c's data, by use) */
#define EGC_DATA_B954       0x80AEB954u /* (daEnGessoChild_c's data, by use) */
#define EGC_DATA_B95C       0x80AEB95Cu /* (daEnGessoChild_c's data, by use) */
#define EGC_DATA_B964       0x80AEB964u /* (daEnGessoChild_c's data, by use) */
#define EGC_DATA_BD74       0x80AEBD74u /* (daEnGessoChild_c's data, by use) */
#define EGC_DATA_BDA8       0x80AEBDA8u /* (daEnGessoChild_c's data, by use) */
#define EGC_PROFILE         0x80AEB928u /* the profile EN_GESSO_CHILD (its build first) and the unit's data after it */
#define EGC_RO_0170         0x80AD0170u /* (daEnGessoChild_c's rodata, by use) */
#define EGC_RO_0198         0x80AD0198u /* (daEnGessoChild_c's rodata, by use) */
#define EGC_RO_01A0         0x80AD01A0u /* (daEnGessoChild_c's rodata, by use) */
#define EGC_SID_FOLLOW      0x80B15370u /* daEnGessoChild_c StateID_Follow (sFStateID_c, its static init) */
#define EGC_VTABLE          0x80AEB978u /* daEnGessoChild_c's vtable */
#define EGJ_VTABLE          0x80AEBDF0u /* daEnGhostJugem_c's vtable */
#define EGR_BSS_5760        0x80B15760u /* (daEnGuraRock_c's bss, by use) */
#define EGR_DATA_D33C       0x80AED33Cu /* (daEnGuraRock_c's data, by use) */
#define EGR_PROFILE         0x80AED148u /* the profile EN_GURA_ROCK (its build first) and the unit's data after it */
#define EGR_RO_05B8         0x80AD05B8u /* (daEnGuraRock_c's rodata, by use) */
#define EGR_SID_FALL        0x80B157B0u /* daEnGuraRock_c StateID_Fall (sFStateID_c, its static init) */
#define EGR_SID_STILL       0x80B157F0u /* daEnGuraRock_c StateID_Still (sFStateID_c, its static init) */
#define EGR_SID_WAIT        0x80B15770u /* daEnGuraRock_c StateID_Wait (sFStateID_c, its static init) */
#define EGR_VTABLE          0x80AED190u /* daEnGuraRock_c's vtable */
#define EGY_BSS_5820        0x80B15820u /* (daEnGuraYuka_c's bss, by use) */
#define EGY_DATA_D4EC       0x80AED4ECu /* (daEnGuraYuka_c's data, by use) */
#define EGY_PROFILE         0x80AED370u /* the profile EN_GURA_YUKA (its build first) and the unit's data after it */
#define EGY_RO_0620         0x80AD0620u /* (daEnGuraYuka_c's rodata, by use) */
#define EGY_VTABLE          0x80AED3C8u /* daEnGuraYuka_c's vtable */
#define EG_BSS_4E20         0x80B14E20u /* (daEnGesso_c's bss, by use) */
#define EG_DATA_5DC0        0x80AD5DC0u /* (daEnGesso_c's data, by use) */
#define EG_DATA_B010        0x80AEB010u /* (daEnGesso_c's data, by use) */
#define EG_DATA_B8A8        0x80AEB8A8u /* (daEnGesso_c's data, by use) */
#define EG_DATA_B8DC        0x80AEB8DCu /* (daEnGesso_c's data, by use) */
#define EG_DATA_B910        0x80AEB910u /* (daEnGesso_c's data, by use) */
#define EG_PROFILE          0x80AEAFC0u /* the profile EN_GESSO (its build first) and the unit's data after it */
#define EG_RO_0040          0x80AD0040u /* (daEnGesso_c's rodata, by use) */
#define EG_RO_00B0          0x80AD00B0u /* (daEnGesso_c's rodata, by use) */
#define EG_RO_FF90          0x80ACFF90u /* (daEnGesso_c's rodata, by use) */
#define EG_SID_CANCELSETUP_LEFT 0x80B151B0u /* daEnGesso_c StateID_CancelSetUp_Left (sFStateID_c, its static init) */
#define EG_SID_CANCELSETUP_NORMAL 0x80B15130u /* daEnGesso_c StateID_CancelSetUp_Normal (sFStateID_c, its static init) */
#define EG_SID_CANCELSETUP_RIGHT 0x80B15170u /* daEnGesso_c StateID_CancelSetUp_Right (sFStateID_c, its static init) */
#define EG_SID_INDOKAN      0x80B15030u /* daEnGesso_c StateID_InDokan (sFStateID_c, its static init) */
#define EG_SID_INDOKAN_READY 0x80B151F0u /* daEnGesso_c StateID_InDokan_Ready (sFStateID_c, its static init) */
#define EG_SID_REST         0x80B14FB0u /* daEnGesso_c StateID_Rest (sFStateID_c, its static init) */
#define EG_SID_RESTREADY    0x80B14F70u /* daEnGesso_c StateID_RestReady (sFStateID_c, its static init) */
#define EG_SID_SHOOT        0x80B15270u /* daEnGesso_c StateID_Shoot (sFStateID_c, its static init) */
#define EG_SID_SHOOTED      0x80B152B0u /* daEnGesso_c StateID_ShootEd (sFStateID_c, its static init) */
#define EG_SID_SHOOTREADY   0x80B15230u /* daEnGesso_c StateID_ShootReady (sFStateID_c, its static init) */
#define EG_SID_SWIMDOWN     0x80B14EF0u /* daEnGesso_c StateID_SwimDown (sFStateID_c, its static init) */
#define EG_SID_SWIMDOWN_FIN 0x80B14F30u /* daEnGesso_c StateID_SwimDown_Fin (sFStateID_c, its static init) */
#define EG_SID_SWIMREADY    0x80B14E30u /* daEnGesso_c StateID_SwimReady (sFStateID_c, its static init) */
#define EG_SID_SWIMUP       0x80B14E70u /* daEnGesso_c StateID_SwimUp (sFStateID_c, its static init) */
#define EG_SID_SWIMWAIT     0x80B14EB0u /* daEnGesso_c StateID_SwimWait (sFStateID_c, its static init) */
#define EG_VTABLE           0x80AEB028u /* daEnGesso_c's vtable */
#define EH_BSS_58B8         0x80B158B8u /* (daEnHammerBros_c's bss, by use) */
#define EH_DATA_5DC0        0x80AD5DC0u /* (daEnHammerBros_c's data, by use) */
#define EH_DATA_D86C        0x80AED86Cu /* (daEnHammerBros_c's data, by use) */
#define EH_DATA_D878        0x80AED878u /* (daEnHammerBros_c's data, by use) */
#define EH_DATA_DC68        0x80AEDC68u /* (daEnHammerBros_c's data, by use) */
#define EH_PROFILE          0x80AED860u /* the profile EN_HAMMERBROS (its build first) and the unit's data after it */
#define EH_RO_0710          0x80AD0710u /* (daEnHammerBros_c's rodata, by use) */
#define EH_RO_0718          0x80AD0718u /* (daEnHammerBros_c's rodata, by use) */
#define EH_RO_0758          0x80AD0758u /* (daEnHammerBros_c's rodata, by use) */
#define EH_RO_0768          0x80AD0768u /* (daEnHammerBros_c's rodata, by use) */
#define EH_RO_0778          0x80AD0778u /* (daEnHammerBros_c's rodata, by use) */
#define EH_RO_0780          0x80AD0780u /* (daEnHammerBros_c's rodata, by use) */
#define EH_SID_AIRATTACK    0x80B15904u /* daEnHammerBros_c StateID_AirAttack (sFStateID_c, its static init) */
#define EH_SID_JUMPST       0x80B158C4u /* daEnHammerBros_c StateID_JumpSt (sFStateID_c, its static init) */
#define EH_VTABLE           0x80AED880u /* daEnHammerBros_c's vtable */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define ENGBU_BSS_5640      0x80B15640u /* (daEnGokubutoBigPileUpper_c's bss, by use) */
#define ENGBU_DATA_CD20     0x80AECD20u /* (daEnGokubutoBigPileUpper_c's data, by use) */
#define ENGBU_PROFILE       0x80AEC958u /* the profile EN_GOKUBUTO_BIGPILE_UPPER (its build first) and the unit's data after it */
#define ENGBU_RO_0458       0x80AD0458u /* (daEnGokubutoBigPileUpper_c's rodata, by use) */
#define ENGBU_VTABLE        0x80AEC994u /* daEnGokubutoBigPileUpper_c's vtable */
#define ENG_BSS_56C0        0x80B156C0u /* (daEnGreenCoin_c's bss, by use) */
#define ENG_BSS_5740        0x80B15740u /* (daEnGreenCoin_c's bss, by use) */
#define ENG_BSS_575C        0x80B1575Cu /* (daEnGreenCoin_c's bss, by use) */
#define ENG_DATA_5DC0       0x80AD5DC0u /* (daEnGreenCoin_c's data, by use) */
#define ENG_DATA_D110       0x80AED110u /* (daEnGreenCoin_c's data, by use) */
#define ENG_PROFILE         0x80AECD88u /* the profile EN_GREENCOIN (its build first) and the unit's data after it */
#define ENG_RO_0510         0x80AD0510u /* (daEnGreenCoin_c's rodata, by use) */
#define ENG_SID_MOVE        0x80B15710u /* daEnGreenCoin_c StateID_Move (sFStateID_c, its static init) */
#define ENG_SID_WAIT        0x80B156D0u /* daEnGreenCoin_c StateID_Wait (sFStateID_c, its static init) */
#define ENG_VTABLE          0x80AECDF0u /* daEnGreenCoin_c's vtable */
#define ENH_BSS_5938        0x80B15938u /* (daEnHanachan_c's bss, by use) */
#define ENH_DATA_5DC0       0x80AD5DC0u /* (daEnHanachan_c's data, by use) */
#define ENH_DATA_8198       0x80AD8198u /* (daEnHanachan_c's data, by use) */
#define ENH_DATA_E128       0x80AEE128u /* (daEnHanachan_c's data, by use) */
#define ENH_DATA_E15C       0x80AEE15Cu /* (daEnHanachan_c's data, by use) */
#define ENH_DATA_E190       0x80AEE190u /* (daEnHanachan_c's data, by use) */
#define ENH_PROFILE         0x80AEDCD0u /* the profile EN_HANACHAN (its build first) and the unit's data after it */
#define ENH_RO_07B8         0x80AD07B8u /* (daEnHanachan_c's rodata, by use) */
#define ENH_RO_07C4         0x80AD07C4u /* (daEnHanachan_c's rodata, by use) */
#define ENH_RO_07C8         0x80AD07C8u /* (daEnHanachan_c's rodata, by use) */
#define ENH_SID_ANGRY       0x80B15988u /* daEnHanachan_c StateID_Angry (sFStateID_c, its static init) */
#define ENH_SID_DUSH        0x80B159C8u /* daEnHanachan_c StateID_Dush (sFStateID_c, its static init) */
#define ENH_SID_RECOVER     0x80B15A48u /* daEnHanachan_c StateID_Recover (sFStateID_c, its static init) */
#define ENH_SID_WALK        0x80B15948u /* daEnHanachan_c StateID_Walk (sFStateID_c, its static init) */
#define ENH_VTABLE          0x80AEDCE0u /* daEnHanachan_c's vtable */
#define EN_BSS_54A0         0x80B154A0u /* (daEnGlpole_c's bss, by use) */
#define EN_BSS_55A0         0x80B155A0u /* (daEnGlpole_c's bss, by use) */
#define EN_DATA_5DC0        0x80AD5DC0u /* (daEnGlpole_c's data, by use) */
#define EN_DATA_8198        0x80AD8198u /* (daEnGlpole_c's data, by use) */
#define EN_DATA_C0E8        0x80AEC0E8u /* (daEnGlpole_c's data, by use) */
#define EN_DATA_C4F4        0x80AEC4F4u /* (daEnGlpole_c's data, by use) */
#define EN_M3D_BANM_VT_C3A8 0x80AEC3A8u /* an m3d::banm_c-derived member's vtable (its destructor, getType, then m3d::banm_c's) */
#define EN_MEMBER_VT_C378   0x80AEC378u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define EN_PROFILE          0x80AEC070u /* the profile EN_GOALPOLE (its build first) and the unit's data after it */
#define EN_RO_0210          0x80AD0210u /* (daEnGlpole_c's rodata, by use) */
#define EN_RO_0290          0x80AD0290u /* (daEnGlpole_c's rodata, by use) */
#define EN_RO_02F8          0x80AD02F8u /* (daEnGlpole_c's rodata, by use) */
#define EN_SID_CHECK        0x80B154B0u /* daEnGlpole_c StateID_Check (sFStateID_c, its static init) */
#define EN_SID_FLAGDOWN     0x80B15530u /* daEnGlpole_c StateID_Flagdown (sFStateID_c, its static init) */
#define EN_SID_WAIT         0x80B15570u /* daEnGlpole_c StateID_Wait (sFStateID_c, its static init) */
#define EN_VTABLE           0x80AEC0F8u /* daEnGlpole_c's vtable */
#define FN_EN_9920          0x80A09920u /* en_9920 (a function pointer) */
#define F_0                 0x80AD00B8u /* 0f */
#define F_0_00390625        0x80AD0154u /* 0.00390625f */
#define F_0_00390625_860    0x80AD0860u /* 0.00390625f */
#define F_0_0625            0x80AD014Cu /* 0.0625f */
#define F_0_1A8             0x80AD01A8u /* 0f */
#define F_0_2AC             0x80AD02ACu /* 0f */
#define F_0_3F4             0x80AD03F4u /* 0f */
#define F_0_4AC             0x80AD04ACu /* 0f */
#define F_0_5               0x80AD0160u /* 0.5f */
#define F_0_5E8             0x80AD05E8u /* 0f */
#define F_0_5_884           0x80AD0884u /* 0.5f */
#define F_0_64              0x80AD0064u /* 0f */
#define F_0_760             0x80AD0760u /* 0f */
#define F_0_7B8             0x80AD07B8u /* 0f */
#define F_1                 0x80AD00C0u /* 1f */
#define F_10                0x8042C5C8u /* 10f */
#define F_120               0x80AD0744u /* 120f */
#define F_16                0x80AD0118u /* 16f */
#define F_16_C07C           0x80AEC07Cu /* 16f */
#define F_18                0x80AD0148u /* 18f */
#define F_180               0x80AEC080u /* 180f */
#define F_1_1C8             0x80AD01C8u /* 1f */
#define F_1_2B4             0x80AD02B4u /* 1f */
#define F_1_3F0             0x80AD03F0u /* 1f */
#define F_1_4A8             0x80AD04A8u /* 1f */
#define F_1_5               0x8042C1BCu /* 1.5f */
#define F_1_558             0x80AD0558u /* 1f */
#define F_1_60              0x80AD0060u /* 1f */
#define F_1_6EC             0x80AD06ECu /* 1f */
#define F_1_848             0x80AD0848u /* 1f */
#define F_2                 0x80AD00C8u /* 2f */
#define F_20                0x80AD0308u /* 20f */
#define F_224               0x80AD0420u /* 224f */
#define F_224_4D8           0x80AD04D8u /* 224f */
#define F_24                0x80AD0894u /* 24f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_1B4             0x80AD01B4u /* 2f */
#define F_2_6FC             0x80AD06FCu /* 2f */
#define F_30                0x80AEC084u /* 30f */
#define F_4                 0x80AD0370u /* 4f */
#define F_4096              0x80AD00CCu /* 4096f */
#define F_4096_5E4          0x80AD05E4u /* 4096f */
#define F_48                0x80AD015Cu /* 48f */
#define F_4_2815            0x80AD0880u /* 4.2815f */
#define F_4_6A4             0x80AD06A4u /* 4f */
#define F_4_790             0x80AD0790u /* 4f */
#define F_5500              0x80AD0588u /* 5500f */
#define F_56                0x80AD0740u /* 56f */
#define F_7                 0x80AD07A8u /* 7f */
#define F_8                 0x80AD00C4u /* 8f */
#define F_80                0x80AD0408u /* 80f */
#define F_80_4C0            0x80AD04C0u /* 80f */
#define F_80_BB08           0x8042BB08u /* 80f */
#define F_8_560             0x80AD0560u /* 8f */
#define F_96                0x80AD040Cu /* 96f */
#define F_96_4C4            0x80AD04C4u /* 96f */
#define F_M0_0625           0x8042C1B8u /* -0.0625f */
#define F_M0_1              0x80AD0654u /* -0.1f */
#define F_M0_125            0x80AD06A8u /* -0.125f */
#define F_M0_1875           0x80AD0378u /* -0.1875f */
#define F_M1_5              0x8042C1C0u /* -1.5f */
#define F_M2                0x80AD0374u /* -2f */
#define F_M2500             0x80AD0150u /* -2500f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x80A04150: the profile's build (EN_GESSO): new daEnGesso_c, its constructor inlined (the vtable 0x80AEB028) */
static void eg_build(GM_CTX) {
    I2_FN(0x80A04150u);
    R(3) = 1848;
    BL(0x80A04174u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A04184u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EG_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A04198u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A041A8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1412);
        R(3) = R(28);
        BL(0x80A041B4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1468);
        R(3) = EG_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x80A041CCu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u8(R(30) + 1842, (uint8_t)R(31));
    }
    R(3) = R(30);
}

/* 0x80A04220: not read further (by use): no calls */
static void eg_4220(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80A04230: daEnGesso_c::create (vtable 0x80AEB028 + 0x8) */
static void eg_create(GM_CTX) {
    I2_FN(0x80A04230u);
    R(4) = 4;
    R(5) = 1;
    R(6) = 1;
    NV_R(31, EG_RO_FF90);
    NV_R(30, EG_BSS_4E20);
    NV_R(29, R(3));
    R(3) = R(3) + 1156;
    BL(0x80A04274u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(3) = R(29);
    BL(0x80A0427Cu, hle_fn_3_61740);
    R(5) = 0x80430000u;
    R(3) = R(5) - 25320;
    R(0) = gm_u8(R(3) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = ld16(base, (R(5) - 25320));
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(29) + 1837, (uint8_t)R(0));
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(0) = 1;
        gm_set_u8(R(29) + 1837, (uint8_t)R(0));
    }
    R(3) = 0x10000u;
    NV_R(28, 0);
    R(8) = R(3) - 32768;
    R(0) = -32768;
    gm_set_u32(R(29) + 1764, R(28));
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(29) + 1776;
    gm_set_u32(R(29) + 1768, R(28));
    R(6) = R(29) + 1764;
    R(7) = R(29) + 1788;
    gm_set_u32(R(29) + 1772, R(8));
    gm_set_u32(R(29) + 1776, R(28));
    gm_set_u32(R(29) + 1780, R(28));
    gm_set_u32(R(29) + 1784, R(0));
    gm_set_u32(R(29) + 1788, R(28));
    gm_set_u32(R(29) + 1792, R(8));
    gm_set_u32(R(29) + 1796, R(28));
    BL(0x80A04318u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(31) + 296);
    R(4) = R(29);
    LFS(0, R(31) + 300);
    R(3) = R(29) + 328;
    STFS(R(29) + 208, 1);
    R(5) = R(31) + 252;
    STFS(R(29) + 212, 1);
    STFS(R(29) + 216, 1);
    STFS(R(29) + AC_ACCEL_F, 0);
    STFS(R(29) + AC_ACCEL_Y, 0);
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 1);
    STFS(R(29) + AC_SPEED_MAX_X, 1);
    STFS(R(29) + AC_SPEED_MAX_Y, 1);
    STFS(R(29) + 252, 1);
    BL(0x80A0435Cu, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(29) + 1837);
    LFS(0, R(31) + 296);
    LFS(3, R(29) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(29) + AC_POS_Y);
    LFS(1, R(29) + AC_POS_Z);
    STFS(R(29) + 1820, 3);
    STFS(R(29) + 1824, 2);
    STFS(R(29) + 1828, 1);
    STFS(R(29) + 800, 0);
    STFS(R(29) + 804, 0);
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_2 = 1;
    }
    int skip_3 = 0;
    if (!skip_2) {
        LFS(0, R(31) + 304);
        R(3) = R(29) + 328;
        STFS(R(29) + AC_SCALE_X, 0);
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        BL(0x80A043A4u, hle_ActivePhysics_AddToList);
        R(0) = gm_u32(R(29) + FB_PARAM);
        R(3) = rotl32(R(0), 4) & 0xFu;
        gm_set_u8(R(29) + 1841, (uint8_t)R(3));
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x2u) <= 0) {
            LFS(2, R(31) + 308);
            R(3) = 0;
            LFS(1, R(29) + AC_POS_X);
            LFS(0, R(29) + AC_POS_Y);
            FS(1, F(2) + F(1));
            FS(2, F(0) - F(2));
            BL(0x80A043D8u, hle_getUnitType__5dBc_cFffUc);
            R(0) = R(3) & 0x10000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(29) + 1838, (uint8_t)R(0));
            } else {
                gm_set_u8(R(29) + 1838, (uint8_t)R(28));
            }
            LFS(2, R(29) + AC_POS_X);
            R(3) = R(29);
            LFS(0, R(31) + 308);
            R(4) = 7;
            LFS(1, R(29) + AC_POS_Y);
            R(5) = 0;
            FS(3, F(2) + F(0));
            LFS(0, R(29) + AC_POS_Z);
            STFS(R(29) + 1824, 1);
            LFS(1, R(31) + 212);
            STFS(R(29) + AC_POS_X, 3);
            LFS(2, R(31) + 208);
            STFS(R(29) + 1820, 3);
            STFS(R(29) + 1828, 0);
            BL(0x80A0442Cu, hle_fn_3_61990);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(4) = R(30) + 528;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A04444u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_3 = 1;
        }
        if (!skip_3) {
            R(3) = R(31) + 0;
            LFS(0, R(31) + 296);
            LFS(1, R(3) + 36);
            R(3) = R(29);
            STFS(R(29) + AC_SPEED_X, 0);
            R(4) = R(30) + 16;
            FU(1) = FU(1) ^ 0x8000000000000000ull;
            STFS(R(29) + AC_SPEED_Z, 0);
            STFS(R(29) + AC_SPEED_Y, 1);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0447Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        STFS(R(29) + AC_SCALE_X, 0);
        R(3) = R(29);
        R(4) = R(30) + 464;
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        gm_set_u8(R(29) + 1841, (uint8_t)R(28));
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A044A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A044BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A044C4u, hle_fn_3_61B10);
    R(3) = R(29);
    BL(0x80A044CCu, hle_fn_3_61C70);
    R(0) = 1;
    gm_set_u8(R(29) + 1840, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80A04500: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_4500(GM_CTX) {
    return;
}

/* 0x80A04510: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void eg_createModel_4510(GM_CTX) {
    I2_FN(0x80A04510u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(0) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1845, (uint8_t)R(0));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A0454Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AF0000u);
    R(5) = EG_DATA_B010;
    R(4) = R(31) - 20448;
    R(3) = R(3) + 4;
    BL(0x80A0456Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 20448;
    BL(0x80A0457Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 16;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A045A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80A045A8u, hle_sub_80064BD0);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1344;
    R(4) = gm_u32(R(4) + 64);
    BL(0x80A045B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x80A045D8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1316;
    BL(0x80A045E0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A04600: daEnGesso_c::execute (vtable 0x80AEB028 + 0x20) */
static void eg_execute(GM_CTX) {
    I2_FN(0x80A04600u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A0461Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A04640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1837);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 656);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A04660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A04668u, hle_fn_3_61B10);
    R(3) = R(31);
    BL(0x80A04670u, hle_fn_3_61C70);
    R(0) = gm_u8(R(31) + 1839);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1468);
        R(3) = R(31) + 1468;
        R(6) = R(31) + 1808;
        R(12) = gm_u32(R(12) + 160);
        R(4) = EG_DATA_B910;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A046A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 1840);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80A046BCu, hle_fn_3_61D20);
    }
    R(3) = 1;
}

/* 0x80A046E0: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_46e0(GM_CTX) {
    return;
}

/* 0x80A046F0: daEnGesso_c::draw (vtable 0x80AEB028 + 0x2C) */
static void eg_draw(GM_CTX) {
    I2_FN(0x80A046F0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0470Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A04720: daEnGesso_c::doDelete (vtable 0x80AEB028 + 0x14) */
static void eg_doDelete(GM_CTX) {
    I2_FN(0x80A04720u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0473Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A04750: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_4750(GM_CTX) {
    return;
}

/* 0x80A04760: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void eg_setAnim_4760(GM_CTX) {
    I2_FN(0x80A04760u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = EG_RO_0040;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1845, (uint8_t)R(4));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(6) + R(0));
    BL(0x80A047A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A047C0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A047D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1412;
    BL(0x80A047DCu, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A04800: not read further (by use): no calls; fields + 258, + 1847 */
static void eg_4800(GM_CTX) {
    R(0) = gm_u8(R(3) + 1847);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t a_ = R(0); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        st16(base, (R(3) + 258), R(0));
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 258));
        R(0) = R(4) + 2048;
        st16(base, (R(3) + 258), R(0));
    }
    gm_set_u8(R(3) + 1847, (uint8_t)R(5));
}

/* 0x80A04840: not read further (by use): calls isBgmAccentSign__6dAudioFUc; fields + 1847 */
static void eg_4840(GM_CTX) {
    I2_FN(0x80A04840u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1847);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        BL(0x80A04868u, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 32;
            gm_set_u8(R(31) + 1847, (uint8_t)R(0));
        }
    }
}

/* 0x80A04890: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eg_4890(GM_CTX) {
    I2_FN(0x80A04890u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A048B4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1808;
    BL(0x80A048C0u, hle_fn_8016F130);
}

/* 0x80A048E0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 172, + 176, + 180, + 212, + 256, + 258, + 260, + 1124 (by use) */
static void eg_calcModel_48e0(GM_CTX) {
    I2_FN(0x80A048E0u);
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
    BL(0x80A04938u, hle_fn_80064AF0);
    LFS(1, sp + 40);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(3, sp + 48);
    BL(0x80A0494Cu, PSMTXTrans_801C0BD0);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 212);
    LFS(1, F_0);
    R(3) = sp + 104;
    FU(3) = FU(1);
    BL(0x80A04964u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80A04974u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A04988u, hle_applyRotationZ__4mMtxFPs);
    LFS(0, R(30) + 212);
    R(3) = sp + 56;
    LFS(1, R(31) + 184);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A049A0u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80A049B0u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A049C4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A049D8u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A049E4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1348;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A04A08u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A04A14u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x80A04A1Cu, hle_fn_3_61AC0);
}

/* 0x80A04A40: not read further (by use): no calls; fields + 172, + 176, + 1808, + 1812 */
static void eg_4a40(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1812);
    LFS(0, F_2);
    LFS(2, R(3) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(1, R(3) + 1808);
    LFS(0, R(3) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + 360, 2);
    STFS(R(3) + 356, 0);
}

/* 0x80A04A70: not read further (by use): calls eg_calcModel_48e0, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf; fields + 176, + 1812 */
static void eg_4a70(GM_CTX) {
    I2_FN(0x80A04A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A04A88u, hle_fn_3_61B10);
    LFS(2, R(31) + 1812);
    R(4) = 0x80AD0000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 492;
    LFS(0, F_4096);
    R(4) = 0;
    FS(1, F(2) - F(1));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 12);
    gm_set_u32(R(31) + 1796, R(6));
    R(5) = R(6) + 0x10000u;
    R(0) = R(6) - 32768;
    R(5) = R(5) - 32768;
    gm_set_u32(R(31) + 1772, R(5));
    gm_set_u32(R(31) + 1784, R(0));
    BL(0x80A04AD0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A04ADCu, checkWall__5dBc_cFPf_8006FA40);
}

/* 0x80A04AF0: not read further (by use): calls fn_80078470; fields + 1808, + 1812, + 1846 */
static void eg_4af0(GM_CTX) {
    R(4) = gm_u8(R(3) + 1846);
    R(7) = R(3);
    R(0) = R(4) + 1;
    gm_set_u8(R(3) + 1846, (uint8_t)R(0));
    R(0) = R(0) & 0x3Fu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(3) = 0x80AD0000u;
    LFS(0, R(7) + 1808);
    LFS(1, F_8);
    R(6) = 0x80430000u;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 1;
    FS(1, F(1) + F(0));
    LFS(2, R(7) + 1812);
    R(5) = 1;
    hle_fn_80078470(ctx, base); return;
}

/* 0x80A04B30: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_4b30(GM_CTX) {
    return;
}

/* 0x80A04B40: not read further (by use): no calls; fields + 236, + 248, + 276 */
static void eg_4b40(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 276);
        FS(2, F(2) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 1)) {
            STFS(R(3) + 236, 2);
            return;
        }
        FU(2) = FU(1);
        STFS(R(3) + 236, 2);
        return;
    }
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(3) + 276);
        FS(2, F(2) - F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(1);
        }
    }
    STFS(R(3) + 236, 2);
}

/* 0x80A04B90: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 176 */
static void eg_4b90(GM_CTX) {
    I2_FN(0x80A04B90u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A04BACu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(2, R(3) + 4144);
        LFS(1, R(3) + 176);
        R(4) = EG_RO_FF90;
        LFS(0, R(4) + 44);
        FS(2, F(1) + F(2));
        LFS(1, R(31) + AC_POS_Y);
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    }
}

/* 0x80A04C00: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 176 */
static void eg_4c00(GM_CTX) {
    I2_FN(0x80A04C00u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A04C1Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(2, R(3) + 4144);
        LFS(1, R(3) + 176);
        R(4) = EG_RO_FF90;
        LFS(0, R(4) + 48);
        FS(2, F(1) + F(2));
        LFS(1, R(31) + AC_POS_Y);
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    }
}

/* 0x80A04C70: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer, rndInt__8dGameComFUl; fields + 4, + 840, + 1842 */
static void eg_4c70(GM_CTX) {
    I2_FN(0x80A04C70u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A04C8Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    R(4) = gm_u8(R(31) + 1842);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(4) + 1;
    R(4) = R(0) & 0x3u;
    gm_set_u8(R(31) + 1842, (uint8_t)R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(31) + 840);
        return;
    }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = gm_u8(R(3) + 840);
        return;
    }
    if (CMPU(R(4), 0x3u) == 0) {
        R(3) = 2;
        BL(0x80A04CD4u, rndInt__8dGameComFUl_800B2EE0);
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, sp + 8);
    LFS(0, F_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80A04D10: daEnGesso_c::finalUpdate (vtable 0x80AEB028 + 0x5C) */
static void eg_finalUpdate(GM_CTX) {
    hle_fn_3_61B10(ctx, base); return;
}

/* 0x80A04D20: daEnGesso_c::block_hit_init (vtable 0x80AEB028 + 0x64) */
static void eg_block_hit_init(GM_CTX) {
    return;
}

/* 0x80A04D30: daEnGesso_c::hitCallback_Star (vtable 0x80AEB028 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A04D30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(27, gm_u32(R(5) + 4));
    LFS(1, R(3) + AC_POS_X);
    NV_R(30, R(3));
    LFS(0, R(3) + 208);
    NV_R(28, R(4));
    LFS(3, R(27) + 172);
    NV_R(25, EG_RO_FF90);
    LFS(2, R(27) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A04D74u, hle_fn_80064A30);
    R(12) = gm_u32(R(27) + 96);
    NV_R(31, R(3) & 0xFFu);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A04D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(26, gm_u8(R(3) + 0));
    R(3) = R(30);
    LFS(1, R(28) + 148);
    R(4) = sp + 16;
    LFS(2, R(28) + 144);
    LFS(0, R(25) + 352);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A04DBCu, hle_fn_800954D0);
    R(12) = gm_u32(R(27) + 96);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A04DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int8_t)R(3);
    R(3) = R(27);
    R(5) = 0;
    BL(0x80A04DE0u, hle_fn_80065B80);
    R(3) = R(27);
    BL(0x80A04DE8u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(7) = R(25) + 320;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(7) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(7) + 24);
    R(4) = 0x80430000u;
    NV_R(28, gm_u32(R(7) + 4));
    R(0) = 1;
    NV_R(29, gm_u32(R(7) + 8));
    R(8) = rotl32(R(31), 2) & 0x3FCu;
    R(12) = gm_u32(R(7) + 12);
    R(9) = gm_u32(R(7) + 28);
    R(7) = R(25) + 104;
    gm_set_u32(sp + 60, R(9));
    NV_R(27, gm_u32(R(25) + 320));
    LFS(3, R(7) + R(8));
    LFS(2, F_1_5);
    LFS(1, F_M1_5);
    LFS(0, F_M0_0625);
    gm_set_u32(sp + 32, R(27));
    gm_set_u32(sp + 36, R(28));
    gm_set_u32(sp + 40, R(29));
    gm_set_u32(sp + 44, R(12));
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(11));
    gm_set_u32(sp + 48, R(11));
    R(11) = sp + 96;
    gm_set_u32(R(30) + 1068, R(10));
    gm_set_u8(R(30) + 1072, (uint8_t)R(31));
    gm_set_u8(R(30) + 1073, (uint8_t)R(26));
    gm_set_u32(sp + 56, R(10));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u8(sp + 60, (uint8_t)R(31));
    gm_set_u8(sp + 61, (uint8_t)R(26));
}

/* 0x80A04EB0: daEnGesso_c::hitCallback_HipAttk (vtable 0x80AEB028 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80A04EC0: daEnGesso_c::hitCallback_Fire (vtable 0x80AEB028 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A04EC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = gm_u32(R(5) + 4);
    NV_R(25, EG_RO_FF90);
    NV_R(29, R(3));
    LFS(1, R(4) + 232);
    LFS(0, R(25) + 296);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(4) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(4);
    R(0) = cntlzw(R(0));
    R(12) = gm_u32(R(12) + 108);
    NV_R(31, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A04F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(30, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A04F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(29);
    R(3) = sp + 8;
    BL(0x80A04F3Cu, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 12);
    R(3) = 0x80430000u;
    LFS(0, R(25) + 392);
    R(5) = R(31);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 8;
    FS(0, F(1) + F(0));
    R(6) = 1;
    R(7) = 0;
    STFS(sp + 12, 0);
    BL(0x80A04F68u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(8) = R(25) + 360;
    NV_R(26, gm_u32(R(25) + 360));
    NV_R(27, gm_u32(R(8) + 4));
    R(6) = 0x80430000u;
    NV_R(28, gm_u32(R(8) + 8));
    R(5) = 0x80430000u;
    R(12) = gm_u32(R(8) + 12);
    R(4) = 0x80430000u;
    R(11) = gm_u32(R(8) + 16);
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(7) = R(25) + 104;
    R(10) = gm_u32(R(8) + 20);
    R(9) = gm_u32(R(8) + 24);
    R(3) = R(29) + 1296;
    R(8) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 24, R(26));
    LFS(3, R(7) + R(0));
    gm_set_u32(sp + 28, R(27));
    LFS(2, F_1_5);
    gm_set_u32(sp + 32, R(28));
    LFS(1, F_M1_5);
    gm_set_u32(sp + 36, R(12));
    LFS(0, F_M0_0625);
    gm_set_u32(sp + 40, R(11));
    gm_set_u32(sp + 44, R(10));
    gm_set_u32(sp + 48, R(9));
    gm_set_u32(sp + 52, R(8));
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x80A04FE8u, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 28);
    R(5) = 1;
    LFS(3, sp + 24);
    R(11) = sp + 96;
    LFS(1, sp + 32);
    LFS(0, sp + 36);
    R(4) = gm_u32(sp + 40);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(sp + 44, R(3));
    R(3) = 1;
    gm_set_u8(R(29) + 1074, (uint8_t)R(5));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(4));
    gm_set_u32(R(29) + 1068, R(0));
    gm_set_u8(R(29) + 1072, (uint8_t)R(31));
    gm_set_u8(R(29) + 1073, (uint8_t)R(30));
    gm_set_u8(sp + 52, (uint8_t)R(31));
    gm_set_u8(sp + 53, (uint8_t)R(30));
}

/* 0x80A05060: daEnGesso_c::createIceActor (vtable 0x80AEB028 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_createIceActor(GM_CTX) {
    I2_FN(0x80A05060u);
    gptr sp = gm_frame_sp;
    R(6) = EG_RO_FF90;
    R(4) = gm_u8(R(3) + 1845);
    if (CMPU(R(4), 0x7u) == 0) {
        R(0) = gm_u8(R(3) + 1838);
        if (CMPS(R(0), 0) != 0) {
            LFS(5, R(3) + 180);
            R(0) = 0;
            LFS(3, R(3) + 172);
            R(4) = sp + 116;
            LFS(1, R(3) + 176);
            R(5) = 1;
            LFS(2, R(6) + 400);
            R(3) = R(3) + 1156;
            LFS(0, R(6) + 396);
            gm_set_u32(sp + 120, R(0));
            FS(4, F(1) - F(0));
            LFS(1, R(6) + 312);
            gm_set_u32(sp + 124, R(0));
            LFS(0, R(6) + 296);
            gm_set_u32(sp + 128, R(0));
            gm_set_u32(sp + 132, R(0));
            gm_set_u32(sp + 136, R(0));
            gm_set_u32(sp + 140, R(0));
            gm_set_u32(sp + 144, R(0));
            gm_set_u32(sp + 148, R(0));
            gm_set_u32(sp + 152, R(0));
            gm_set_u32(sp + 156, R(0));
            gm_set_u32(sp + 160, R(0));
            gm_set_u32(sp + 164, R(0));
            gm_set_u32(sp + 168, R(0));
            gm_set_u32(sp + 172, R(0));
            STFS(sp + 44, 3);
            STFS(sp + 48, 4);
            STFS(sp + 52, 5);
            gm_set_u32(sp + 116, R(0));
            STFS(sp + 120, 3);
            STFS(sp + 124, 4);
            STFS(sp + 128, 5);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 2);
            STFS(sp + 132, 2);
            STFS(sp + 136, 1);
            STFS(sp + 140, 2);
            STFS(sp + 144, 0);
            STFS(sp + 148, 0);
            STFS(sp + 152, 0);
            STFS(sp + 156, 0);
            STFS(sp + 160, 0);
            STFS(sp + 164, 0);
            STFS(sp + 168, 0);
            STFS(sp + 172, 0);
            BL(0x80A05150u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
            NV_R(31, R(3));
            R(3) = sp + 116;
            R(5) = 60;
            R(4) = D_809AE280;
            R(6) = 1;
            BL(0x80A0516Cu, __destroy_arr_802DCA98);
            R(3) = R(31);
            return;
        }
    }
    R(4) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(0) = R(6) + 112;
    R(7) = R(0) + R(4);
    LFS(1, R(6) + 404);
    LFS(4, R(3) + 180);
    R(0) = 0;
    LFS(3, R(3) + 172);
    R(4) = sp + 56;
    LFS(2, R(3) + 176);
    R(5) = 1;
    LFS(0, R(7) + 4);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 60, R(0));
    FS(2, F(2) + F(0));
    LFS(5, R(7) + 0);
    gm_set_u32(sp + 64, R(0));
    LFS(0, R(6) + 296);
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    gm_set_u32(sp + 104, R(0));
    gm_set_u32(sp + 108, R(0));
    gm_set_u32(sp + 112, R(0));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 4);
    gm_set_u32(sp + 56, R(0));
    STFS(sp + 60, 3);
    STFS(sp + 64, 2);
    STFS(sp + 68, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 5);
    STFS(sp + 16, 1);
    STFS(sp + 72, 1);
    STFS(sp + 76, 5);
    STFS(sp + 80, 1);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    STFS(sp + 104, 0);
    STFS(sp + 108, 0);
    STFS(sp + 112, 0);
    BL(0x80A05240u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 56;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A0525Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A05280: daEnGesso_c::initializeState_DieFall (vtable 0x80AEB028 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A05280u);
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A052A4u, hle_dieFall_Begin__5dEn_cFv);
    R(5) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(3, R(31) + 296);
    R(4) = 0x80430000u;
    R(6) = 0;
    LFS(1, F_M0_0625);
    LFS(4, F_1_5);
    R(0) = 1;
    LFS(0, F_M1_5);
    R(3) = R(30);
    LFS(2, R(30) + 1044);
    R(4) = 1;
    STFS(R(30) + AC_ACCEL_Y, 1);
    R(5) = 0;
    LFS(1, R(31) + 212);
    STFS(R(30) + AC_SPEED_X, 2);
    LFS(2, R(31) + 208);
    STFS(R(30) + AC_SPEED_Y, 4);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 3);
    st16(base, (R(30) + AC_ANGLE_X), R(6));
    st16(base, (R(30) + AC_ANGLE_Z), R(6));
    gm_set_u8(R(30) + 1117, (uint8_t)R(0));
    gm_set_u8(R(30) + 1840, (uint8_t)R(6));
    BL(0x80A05310u, hle_fn_3_61990);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05324u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05338u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A05350: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_5350(GM_CTX) {
    return;
}

/* 0x80A05360: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_5360(GM_CTX) {
    return;
}

/* 0x80A05370: daEnGesso_c::finalizeState_DieFall (vtable 0x80AEB028 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A05380: daEnGesso_c::executeState_DieFall (vtable 0x80AEB028 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A05380u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A053A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1113);
    R(4) = -32767;
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 32767;
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    R(5) = 8;
    R(6) = 512;
    R(7) = 8;
    BL(0x80A053D8u, hle_fn_8015F200);
    R(0) = (int16_t)ld16(base, sp + 8);
    R(3) = R(31);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80A053E8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A053F0u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(0) = R(3) + 2000;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(0) = R(3) - 2000;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
}

/* 0x80A05430: daEnGesso_c::initializeState_SwimReady (its StateID's, sinit) */
static void eg_initializeState_SwimReady(GM_CTX) {
    I2_FN(0x80A05430u);
    R(4) = 2;
    R(5) = 1;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 408);
    LFS(2, R(31) + 208);
    BL(0x80A05464u, hle_fn_3_61990);
    LFS(0, R(31) + 296);
    R(3) = R(30);
    STFS(R(30) + AC_ACCEL_Y, 0);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05490u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A054B0: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_54b0(GM_CTX) {
    return;
}

/* 0x80A054C0: daEnGesso_c::finalizeState_SwimReady (its StateID's, sinit) */
static void eg_finalizeState_SwimReady(GM_CTX) {
    return;
}

/* 0x80A054D0: daEnGesso_c::executeState_SwimReady (its StateID's, sinit) */
static void eg_executeState_SwimReady(GM_CTX) {
    I2_FN(0x80A054D0u);
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A054F4u, hle_fn_3_61A70);
    R(3) = R(30);
    BL(0x80A054FCu, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05510u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A05518u, hle_fn_3_61D70);
    R(3) = R(30);
    BL(0x80A05520u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80A05528u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 296);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1412;
    BL(0x80A05540u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 680);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0555Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SWIMUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05578u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30) + 1412;
    BL(0x80A05584u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 412);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 416);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        FS(0, F(1) / F(0));
        STFS(R(30) + AC_ACCEL_Y, 0);
    }
}

/* 0x80A055C0: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_55c0(GM_CTX) {
    return;
}

/* 0x80A055D0: daEnGesso_c::initializeState_SwimUp (its StateID's, sinit) */
static void eg_initializeState_SwimUp(GM_CTX) {
    I2_FN(0x80A055D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(31, R(31) + 420);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A05610u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EG_SID_SWIMREADY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(31) + 312);
    }
    FU(1) = FU(31);
    LFS(2, R(31) + 208);
    R(3) = R(30);
    R(4) = 4;
    R(5) = 1;
    BL(0x80A0564Cu, hle_fn_3_61990);
    R(3) = R(30);
    BL(0x80A05654u, hle_fn_3_61EA0);
    LFS(5, R(31) + 296);
    R(5) = R(3) & 0xFFu;
    R(6) = R(31) + 0;
    R(4) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(4) + R(5));
    LFS(4, R(6) + 8);
    R(4) = (int8_t)R(4);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) ^ 0x80000000u;
    LFS(3, R(6) + 12);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = (R(31) + 424); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 0);
    FS(2, F(0) - F(2));
    LFS(0, R(6) + 4);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    FS(1, F(2) * F(1));
    STFS(R(30) + AC_SPEED_X, 5);
    STFS(R(30) + AC_SPEED_Y, 5);
    STFS(R(30) + AC_SPEED_Z, 5);
    STFS(R(30) + AC_ACCEL_F, 4);
    STFS(R(30) + AC_ACCEL_Y, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A056D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A05700: daEnGesso_c::finalizeState_SwimUp (its StateID's, sinit) */
static void eg_finalizeState_SwimUp(GM_CTX) {
    return;
}

/* 0x80A05710: daEnGesso_c::executeState_SwimUp (its StateID's, sinit) */
static void eg_executeState_SwimUp(GM_CTX) {
    I2_FN(0x80A05710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A05730u, hle_fn_3_61A70);
    R(3) = R(31);
    BL(0x80A05738u, hle_fn_3_61A30);
    R(3) = R(31) + 1412;
    BL(0x80A05740u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(12) = gm_u32(R(31) + 1348);
    FU(31) = FU(1);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x80A05760u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_18);
    if (wm_fge(GM_PASS, 1, 0)) {
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            R(4) = gm_u8(R(31) + 840);
            R(3) = D_8042C1A0;
            R(0) = 0x43300000u;
            R(4) = gm_u8(R(3) + R(4));
            R(3) = 0x80AD0000u;
            gm_set_u32(sp + 8, R(0));
            R(5) = 0x80AD0000u;
            R(0) = (int8_t)R(4);
            { uint32_t ea_ = (R(3) + 312); FU(2) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            R(5) = R(5) - 112;
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            LFS(0, R(5) + 28);
            FS(2, F(1) - F(2));
            LFS(1, R(5) + 24);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            LFS(4, R(5) + 16);
            LFS(3, R(5) + 20);
            FS(1, F(2) * F(1));
            STFS(R(31) + AC_ACCEL_F, 4);
            STFS(R(31) + AC_ACCEL_Y, 3);
            STFS(R(31) + AC_SPEED_MAX_X, 1);
            STFS(R(31) + AC_SPEED_MAX_Y, 0);
        }
    }
    R(3) = R(31);
    BL(0x80A057E8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A057F0u, hle_fn_3_61D70);
    R(3) = R(31);
    BL(0x80A057F8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A05800u, hle_fn_3_61CA0);
    R(3) = R(31) + 1412;
    BL(0x80A05808u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SWIMWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0582Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A05850: daEnGesso_c::initializeState_SwimWait (its StateID's, sinit) */
static void eg_initializeState_SwimWait(GM_CTX) {
    I2_FN(0x80A05850u);
    R(4) = 5;
    R(5) = 1;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 212);
    LFS(2, R(31) + 208);
    BL(0x80A05884u, hle_fn_3_61990);
    R(4) = R(31) + 0;
    LFS(0, R(31) + 296);
    LFS(1, R(4) + 16);
    R(3) = R(30);
    LFS(2, R(4) + 20);
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A058BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A058E0: daEnGesso_c::finalizeState_SwimWait (its StateID's, sinit) */
static void eg_finalizeState_SwimWait(GM_CTX) {
    return;
}

/* 0x80A058F0: daEnGesso_c::executeState_SwimWait (its StateID's, sinit) */
static void eg_executeState_SwimWait(GM_CTX) {
    I2_FN(0x80A058F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A05914u, hle_fn_3_61A70);
    R(3) = R(30);
    BL(0x80A0591Cu, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A05938u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A05940u, hle_fn_3_61D70);
    R(3) = R(30);
    BL(0x80A05948u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A05950u, hle_fn_3_61CA0);
    R(3) = R(30) + 1412;
    BL(0x80A05958u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        R(3) = R(31) + 0;
        LFS(0, R(3) + 20);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(30) + AC_SPEED_X);
            LFS(0, R(3) + 16);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x80A059A0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
                LFS(0, R(31) + 296);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                STFS(R(30) + AC_SPEED_X, 0);
                STFS(R(30) + AC_SPEED_Y, 0);
                STFS(R(30) + AC_SPEED_Z, 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EG_SID_SWIMDOWN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A059D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    LFS(1, R(31) + 392);
                    LFS(0, R(30) + AC_POS_Y);
                    LFS(2, R(3) + 176);
                    FS(0, F(1) + F(0));
                    if (wm_fge(GM_PASS, 2, 0)) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = EG_SID_SWIMUP;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A05A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = EG_SID_SWIMDOWN;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A05A30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80A05A50: daEnGesso_c::initializeState_SwimDown (its StateID's, sinit) */
static void eg_initializeState_SwimDown(GM_CTX) {
    I2_FN(0x80A05A50u);
    R(4) = 6;
    R(5) = 0;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 212);
    LFS(2, R(31) + 208);
    BL(0x80A05A84u, hle_fn_3_61990);
    LFS(1, R(31) + 304);
    R(3) = R(30) + 1412;
    BL(0x80A05A90u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31) + 0;
    LFS(1, R(31) + 296);
    LFS(2, R(3) + 36);
    R(0) = 18;
    LFS(0, R(3) + 40);
    R(3) = R(30);
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u8(R(30) + 1843, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05AD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A05AF0: daEnGesso_c::finalizeState_SwimDown (its StateID's, sinit) */
static void eg_finalizeState_SwimDown(GM_CTX) {
    return;
}

/* 0x80A05B00: daEnGesso_c::executeState_SwimDown (its StateID's, sinit) */
static void eg_executeState_SwimDown(GM_CTX) {
    I2_FN(0x80A05B00u);
    NV_R(31, R(3));
    BL(0x80A05B18u, hle_fn_3_61A70);
    R(3) = R(31);
    BL(0x80A05B20u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A05B3Cu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A05B44u, hle_fn_3_61D70);
    R(3) = R(31);
    BL(0x80A05B4Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x80A05B54u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_RESTREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A05B88u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = gm_u8(R(31) + 1843);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 1843, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 676);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31);
    BL(0x80A05BC4u, hle_fn_3_61DC0);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05BE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EG_SID_SWIMDOWN_FIN;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A05C20: not read further (by use): no calls */
static void eg_5c20(GM_CTX) {
    R(3) = 0;
}

/* 0x80A05C30: daEnGesso_c::initializeState_SwimDown_Fin (its StateID's, sinit) */
static void eg_initializeState_SwimDown_Fin(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A05C50: daEnGesso_c::finalizeState_SwimDown_Fin (its StateID's, sinit) */
static void eg_finalizeState_SwimDown_Fin(GM_CTX) {
    return;
}

/* 0x80A05C60: daEnGesso_c::executeState_SwimDown_Fin (its StateID's, sinit) */
static void eg_executeState_SwimDown_Fin(GM_CTX) {
    I2_FN(0x80A05C60u);
    NV_R(31, EG_BSS_4E20);
    NV_R(30, R(3));
    BL(0x80A05C84u, hle_fn_3_61A70);
    R(3) = R(30);
    BL(0x80A05C8Cu, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A05CA8u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A05CB0u, hle_fn_3_61D70);
    R(3) = R(30);
    BL(0x80A05CB8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + 492;
    BL(0x80A05CC0u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A05CF0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(30) + 1412;
    BL(0x80A05CF8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 1228;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A05D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 16;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A05D50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A05D70: daEnGesso_c::initializeState_RestReady (its StateID's, sinit) */
static void eg_initializeState_RestReady(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A05DA0: daEnGesso_c::finalizeState_RestReady (its StateID's, sinit) */
static void eg_finalizeState_RestReady(GM_CTX) {
    return;
}

/* 0x80A05DB0: daEnGesso_c::executeState_RestReady (its StateID's, sinit) */
static void eg_executeState_RestReady(GM_CTX) {
    I2_FN(0x80A05DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A05DC8u, hle_fn_3_61A70);
    R(3) = R(31);
    BL(0x80A05DD0u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A05DECu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A05DF4u, hle_fn_3_61D70);
    R(3) = R(31);
    BL(0x80A05DFCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80A05E08u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80AD0000u;
        LFS(0, R(31) + AC_POS_Y);
        LFS(1, F_16);
        LFS(2, R(3) + 176);
        FS(0, F(1) + F(0));
        if (wm_fge(GM_PASS, 2, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EG_SID_SWIMUP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A05E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(31) + 492;
    BL(0x80A05E58u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A05E78u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 1412;
    BL(0x80A05E80u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_REST;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05EA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A05EC0: daEnGesso_c::initializeState_Rest (its StateID's, sinit) */
static void eg_initializeState_Rest(GM_CTX) {
    I2_FN(0x80A05EC0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 212);
    LFS(2, R(31) + 208);
    BL(0x80A05EF4u, hle_fn_3_61990);
    LFS(0, R(31) + 296);
    R(3) = 32;
    R(0) = 1;
    gm_set_u8(R(30) + 1843, (uint8_t)R(3));
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 864, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A05F40: daEnGesso_c::finalizeState_Rest (its StateID's, sinit) */
static void eg_finalizeState_Rest(GM_CTX) {
    return;
}

/* 0x80A05F50: daEnGesso_c::executeState_Rest (its StateID's, sinit) */
static void eg_executeState_Rest(GM_CTX) {
    I2_FN(0x80A05F50u);
    NV_R(31, R(3));
    BL(0x80A05F68u, hle_fn_3_61A70);
    R(3) = R(31);
    BL(0x80A05F70u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A05F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A05F8Cu, hle_fn_3_61D70);
    R(3) = R(31);
    BL(0x80A05F94u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x80A05F9Cu, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SWIMUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A05FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x80A06014u, hle_fn_3_61E30);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EG_SID_SWIMUP;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A06038u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = gm_u8(R(31) + 1843);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 1843, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A06050: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_6050(GM_CTX) {
    return;
}

/* 0x80A06060: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_6060(GM_CTX) {
    return;
}

/* 0x80A06070: a tail call to fn_3_61A30 (no StateID or vtable here refers to it) (by use) */
static void eg_thunk_6070(GM_CTX) {
    hle_fn_3_61A30(ctx, base); return;
}

/* 0x80A06080: daEnGesso_c::initializeState_Hide (its StateID's, sinit) */
static void eg_initializeState_Hide(GM_CTX) {
    I2_FN(0x80A06080u);
    R(4) = 6;
    R(5) = 1;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 304);
    LFS(2, R(31) + 208);
    BL(0x80A060B4u, hle_fn_3_61990);
    LFS(0, R(31) + 296);
    R(3) = R(30);
    STFS(R(30) + 1800, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A060D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A060F0: daEnGesso_c::finalizeState_Hide (its StateID's, sinit) */
static void eg_finalizeState_Hide(GM_CTX) {
    I2_FN(0x80A060F0u);
    R(4) = 0x80AD0000u;
    LFS(0, F_1);
    NV_R(31, R(3));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 328;
    BL(0x80A06120u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06134u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A06150: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_6150(GM_CTX) {
    return;
}

/* 0x80A06160: daEnGesso_c::executeState_Hide (its StateID's, sinit) */
static void eg_executeState_Hide(GM_CTX) {
    I2_FN(0x80A06160u);
    NV_R(31, R(3));
    BL(0x80A06178u, hle_fn_3_61A70);
    R(3) = R(31);
    BL(0x80A06180u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + 856);
    R(3) = gm_u32(R(3) - 24456);
    R(5) = gm_u32(R(31) + 860);
    R(0) = gm_u32(R(3) + 0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = R(4) & R(0);
    R(3) = R(5) & R(3);
    R(0) = R(3) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1837);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1837, (uint8_t)R(0));
        }
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + 1800);
        LFS(1, F_0_0625);
        LFS(0, F_1);
        FS(1, F(2) + F(1));
        STFS(R(31) + 1800, 1);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EG_SID_SWIMDOWN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A06214u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            STFS(R(31) + AC_SCALE_X, 1);
            STFS(R(31) + AC_SCALE_Y, 1);
            STFS(R(31) + AC_SCALE_Z, 1);
        }
    }
}

/* 0x80A06240: daEnGesso_c::initializeState_InDokan (its StateID's, sinit) */
static void eg_initializeState_InDokan(GM_CTX) {
    R(7) = gm_u8(R(3) + 1841);
    R(4) = 0x80AD0000u;
    R(5) = 3;
    R(0) = R(7) - 1;
    LFS(0, F_M2500);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = EG_RO_00B0;
    R(6) = (int16_t)ld16(base, (R(6) + R(0)));
    R(4) = 0;
    R(0) = 1;
    st16(base, (R(3) + 1832), R(6));
    st16(base, (R(3) + AC_ANGLE_Z), R(6));
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 1844, (uint8_t)R(5));
    st16(base, (R(3) + 1834), R(4));
    gm_set_u32(R(3) + 864, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A062A0: daEnGesso_c::finalizeState_InDokan (its StateID's, sinit) */
static void eg_finalizeState_InDokan(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A062B0: daEnGesso_c::executeState_InDokan (its StateID's, sinit) */
static void eg_executeState_InDokan(GM_CTX) {
    I2_FN(0x80A062B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FF90);
    NV_R(30, EG_BSS_4E20);
    NV_R(29, R(3));
    BL(0x80A062E0u, hle_fn_3_61A30);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A062F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_4 = 0;
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        if (!skip_4) {
            R(3) = (int16_t)ld16(base, (R(29) + 1834));
            R(4) = sp + 8;
            R(0) = R(3) + 4096;
            st16(base, (R(29) + 1834), R(0));
            st16(base, sp + 8, R(0));
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) + 452);
            FS(1, F(0) * F(1));
            BL(0x80A06330u, hle_SinFIdx__Q24nw4r4mathFf);
            R(4) = (int16_t)ld16(base, (R(29) + 1832));
            R(3) = 0x43300000u;
            LFS(0, R(31) + 456);
            R(0) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(0) = (int16_t)ld16(base, (R(29) + 1834));
            FS(0, F(0) * F(1));
            gm_set_u32(sp + 16, R(3));
            { uint32_t ea_ = (R(31) + 424); FU(2) = ld64(base, ea_); }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) + F(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 28);
            st16(base, (R(29) + AC_ANGLE_Z), R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_5 = 1;
            }
            if (!skip_5) {
                R(3) = gm_u8(R(29) + 1844);
                R(0) = R(3) - 1;
                gm_set_u8(R(29) + 1844, (uint8_t)R(0));
                R(0) = R(0) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    skip_5 = 1;
                }
                if (!skip_5) {
                    R(3) = 30;
                    R(0) = 2;
                    gm_set_u8(R(29) + 1843, (uint8_t)R(3));
                    st16(base, (R(29) + AC_ANGLE_Z), R(4));
                    gm_set_u32(R(29) + 864, R(0));
                    skip_5 = 1;
                }
            }
        }
        if (!skip_5) {
            R(3) = gm_u8(R(29) + 1843);
            R(0) = R(3) - 1;
            gm_set_u8(R(29) + 1843, (uint8_t)R(0));
            R(0) = R(0) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 3;
                R(0) = 1;
                gm_set_u8(R(29) + 1844, (uint8_t)R(3));
                gm_set_u32(R(29) + 864, R(0));
            }
        }
    }
    R(3) = R(31) + 0;
    LFS(1, R(31) + 460);
    LFS(0, R(3) + 52);
    R(3) = R(29);
    FS(1, F(1) + F(0));
    BL(0x80A063E0u, fn_80097800);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 1838);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(4) = R(30) + 592;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0640Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u8(R(29) + 1841);
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(4) = R(30) + 592;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A06434u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = R(30) + 656;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A06458u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    if (CMPU(R(0), 0x3u) == 0) {
                        R(12) = gm_u32(R(29) + FB_VTABLE);
                        R(3) = R(29);
                        R(4) = R(30) + 720;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A0647Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80A064A0: daEnGesso_c::initializeState_SetUp_Normal (its StateID's, sinit) */
static void eg_initializeState_SetUp_Normal(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A064B0: daEnGesso_c::finalizeState_SetUp_Normal (its StateID's, sinit) */
static void eg_finalizeState_SetUp_Normal(GM_CTX) {
    return;
}

/* 0x80A064C0: daEnGesso_c::executeState_SetUp_Normal (its StateID's, sinit) */
static void eg_executeState_SetUp_Normal(GM_CTX) {
    I2_FN(0x80A064C0u);
    NV_R(31, R(3));
    BL(0x80A064E8u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A064FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80AD0000u;
    R(4) = EG_RO_FF90;
    LFS(0, F_48);
    LFS(31, R(4) + 52);
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = (int16_t)ld16(base, (R(31) + 1832));
    R(5) = 128;
    FS(30, F(0) + F(31));
    BL(0x80A06524u, hle_SmoothRotation__FPsss);
    FU(1) = FU(31);
    R(3) = R(31);
    BL(0x80A06530u, fn_80097800);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SHOOTREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06554u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    FU(1) = FU(30);
    R(3) = R(31);
    BL(0x80A06564u, fn_80097800);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_CANCELSETUP_NORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A065B0: daEnGesso_c::initializeState_SetUp_Right (its StateID's, sinit) */
static void eg_initializeState_SetUp_Right(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A065C0: daEnGesso_c::finalizeState_SetUp_Right (its StateID's, sinit) */
static void eg_finalizeState_SetUp_Right(GM_CTX) {
    return;
}

/* 0x80A065D0: daEnGesso_c::executeState_SetUp_Right (its StateID's, sinit) */
static void eg_executeState_SetUp_Right(GM_CTX) {
    I2_FN(0x80A065D0u);
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A06604u, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(30) + AC_POS_X);
    R(3) = R(31) + 0;
    LFS(2, R(31) + 464);
    LFS(1, R(30) + 1820);
    LFS(0, R(31) + 468);
    FS(2, F(3) - F(2));
    LFS(31, R(3) + 52);
    FS(0, F(1) - F(0));
    LFS(1, R(31) + 460);
    STFS(R(30) + AC_POS_X, 2);
    FS(30, F(1) + F(31));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_POS_X, 0);
    }
    R(4) = (int16_t)ld16(base, (R(30) + 1832));
    R(3) = R(30) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A06660u, hle_SmoothRotation__FPsss);
    FU(1) = FU(31);
    R(3) = R(30);
    BL(0x80A0666Cu, fn_80097800);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SHOOTREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    FU(1) = FU(30);
    R(3) = R(30);
    BL(0x80A066A0u, fn_80097800);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_CANCELSETUP_RIGHT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A066C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A066F0: daEnGesso_c::initializeState_SetUp_Left (its StateID's, sinit) */
static void eg_initializeState_SetUp_Left(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A06700: daEnGesso_c::finalizeState_SetUp_Left (its StateID's, sinit) */
static void eg_finalizeState_SetUp_Left(GM_CTX) {
    return;
}

/* 0x80A06710: daEnGesso_c::executeState_SetUp_Left (its StateID's, sinit) */
static void eg_executeState_SetUp_Left(GM_CTX) {
    I2_FN(0x80A06710u);
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A06744u, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(30) + AC_POS_X);
    R(3) = R(31) + 0;
    LFS(2, R(31) + 464);
    LFS(1, R(31) + 468);
    LFS(0, R(30) + 1820);
    FS(2, F(3) + F(2));
    LFS(31, R(3) + 52);
    FS(0, F(1) + F(0));
    LFS(1, R(31) + 460);
    STFS(R(30) + AC_POS_X, 2);
    FS(30, F(1) + F(31));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + AC_POS_X, 0);
    }
    R(4) = (int16_t)ld16(base, (R(30) + 1832));
    R(3) = R(30) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A067A0u, hle_SmoothRotation__FPsss);
    FU(1) = FU(31);
    R(3) = R(30);
    BL(0x80A067ACu, fn_80097800);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SHOOTREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A067D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    FU(1) = FU(30);
    R(3) = R(30);
    BL(0x80A067E0u, fn_80097800);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_CANCELSETUP_LEFT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06804u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A06830: daEnGesso_c::initializeState_CancelSetUp_Normal (its StateID's, sinit) */
static void eg_initializeState_CancelSetUp_Normal(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A06840: daEnGesso_c::finalizeState_CancelSetUp_Normal (its StateID's, sinit) */
static void eg_finalizeState_CancelSetUp_Normal(GM_CTX) {
    return;
}

/* 0x80A06850: daEnGesso_c::executeState_CancelSetUp_Normal (its StateID's, sinit) */
static void eg_executeState_CancelSetUp_Normal(GM_CTX) {
    I2_FN(0x80A06850u);
    NV_R(31, R(3));
    BL(0x80A06868u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0687Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + 1832));
    R(3) = R(31) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A0688Cu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_INDOKAN_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A068B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A068D0: daEnGesso_c::initializeState_CancelSetUp_Right (its StateID's, sinit) */
static void eg_initializeState_CancelSetUp_Right(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A068E0: daEnGesso_c::finalizeState_CancelSetUp_Right (its StateID's, sinit) */
static void eg_finalizeState_CancelSetUp_Right(GM_CTX) {
    return;
}

/* 0x80A068F0: daEnGesso_c::executeState_CancelSetUp_Right (its StateID's, sinit) */
static void eg_executeState_CancelSetUp_Right(GM_CTX) {
    I2_FN(0x80A068F0u);
    NV_R(31, R(3));
    BL(0x80A06908u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0691Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + 1832));
    R(3) = R(31) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A0692Cu, hle_SmoothRotation__FPsss);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    LFS(1, F_0_5);
    LFS(0, R(31) + 1820);
    FS(1, F(2) + F(1));
    STFS(R(31) + AC_POS_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_X, 0);
    }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 1820);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EG_SID_INDOKAN_READY;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A06988u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A069A0: daEnGesso_c::initializeState_CancelSetUp_Left (its StateID's, sinit) */
static void eg_initializeState_CancelSetUp_Left(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A069B0: daEnGesso_c::finalizeState_CancelSetUp_Left (its StateID's, sinit) */
static void eg_finalizeState_CancelSetUp_Left(GM_CTX) {
    return;
}

/* 0x80A069C0: daEnGesso_c::executeState_CancelSetUp_Left (its StateID's, sinit) */
static void eg_executeState_CancelSetUp_Left(GM_CTX) {
    I2_FN(0x80A069C0u);
    NV_R(31, R(3));
    BL(0x80A069D8u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A069ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + 1832));
    R(3) = R(31) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A069FCu, hle_SmoothRotation__FPsss);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    LFS(1, F_0_5);
    LFS(0, R(31) + 1820);
    FS(1, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_X, 0);
    }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 1820);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EG_SID_INDOKAN_READY;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A06A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A06A70: daEnGesso_c::initializeState_InDokan_Ready (its StateID's, sinit) */
static void eg_initializeState_InDokan_Ready(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 1832));
    R(0) = 8;
    LFS(0, R(3) + 1820);
    st16(base, (R(3) + AC_ANGLE_Z), R(4));
    STFS(R(3) + AC_POS_X, 0);
    gm_set_u8(R(3) + 1843, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A06AA0: daEnGesso_c::finalizeState_InDokan_Ready (its StateID's, sinit) */
static void eg_finalizeState_InDokan_Ready(GM_CTX) {
    return;
}

/* 0x80A06AB0: daEnGesso_c::executeState_InDokan_Ready (its StateID's, sinit) */
static void eg_executeState_InDokan_Ready(GM_CTX) {
    I2_FN(0x80A06AB0u);
    NV_R(31, R(3));
    BL(0x80A06AC8u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(31) + 1843);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 1843, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_INDOKAN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A06B20: daEnGesso_c::initializeState_ShootReady (its StateID's, sinit) */
static void eg_initializeState_ShootReady(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A06B30: daEnGesso_c::finalizeState_ShootReady (its StateID's, sinit) */
static void eg_finalizeState_ShootReady(GM_CTX) {
    return;
}

/* 0x80A06B40: daEnGesso_c::executeState_ShootReady (its StateID's, sinit) */
static void eg_executeState_ShootReady(GM_CTX) {
    I2_FN(0x80A06B40u);
    NV_R(31, R(3));
    BL(0x80A06B58u, hle_fn_3_61A30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + 1832));
    R(3) = R(31) + AC_ANGLE_Z;
    R(5) = 128;
    BL(0x80A06B7Cu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_SHOOT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A06BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A06BC0: daEnGesso_c::initializeState_Shoot (its StateID's, sinit) */
static void eg_initializeState_Shoot(GM_CTX) {
    I2_FN(0x80A06BC0u);
    R(4) = 4;
    R(5) = 1;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    LFS(1, R(31) + 312);
    LFS(2, R(31) + 296);
    BL(0x80A06BF4u, hle_fn_3_61990);
    LFS(1, R(31) + 392);
    R(3) = R(30) + 1412;
    BL(0x80A06C00u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31) + 0;
    R(0) = 12;
    LFS(1, R(3) + 56);
    R(3) = R(30);
    LFS(0, R(31) + 460);
    gm_set_u8(R(30) + 1843, (uint8_t)R(0));
    FS(0, F(1) / F(0));
    STFS(R(30) + AC_SPEED_F, 1);
    STFS(R(30) + 1804, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
    R(3) = R(30);
    gm_set_u8(R(30) + 1839, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06C54u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A06C70: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void eg_playSound_6c70(GM_CTX) {
    I2_FN(0x80A06C70u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A06C98u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 532;
    R(6) = 0;
    BL(0x80A06CACu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A06CC0: daEnGesso_c::finalizeState_Shoot (its StateID's, sinit) */
static void eg_finalizeState_Shoot(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1839, (uint8_t)R(0));
}

/* 0x80A06CD0: daEnGesso_c::executeState_Shoot (its StateID's, sinit) */
static void eg_executeState_Shoot(GM_CTX) {
    I2_FN(0x80A06CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FF90);
    NV_R(30, R(3));
    BL(0x80A06CFCu, hle_fn_3_61A70);
    R(3) = R(30);
    BL(0x80A06D04u, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(4) = sp + 10;
    R(0) = R(3) + 16384;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 452);
    FS(1, F(0) * F(1));
    BL(0x80A06D38u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + AC_SPEED_F);
    R(4) = sp + 8;
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    FS(31, F(0) * F(1));
    R(0) = R(3) + 16384;
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 452);
    FS(1, F(0) * F(1));
    BL(0x80A06D60u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(5, R(30) + AC_SPEED_F);
    LFS(2, R(30) + AC_POS_X);
    FS(6, F(5) * F(1));
    LFS(0, R(30) + AC_SPEED_X);
    LFS(1, R(30) + AC_POS_Y);
    FS(2, F(2) + F(0));
    LFS(0, R(30) + AC_SPEED_Y);
    LFS(4, R(31) + 296);
    FS(3, F(1) + F(0));
    LFS(1, R(30) + AC_POS_Z);
    LFS(0, R(30) + AC_SPEED_Z);
    R(0) = gm_u32(R(30) + 864);
    FS(2, F(2) + F(31));
    FS(0, F(1) + F(0));
    FS(1, F(3) + F(6));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(sp + 12, 31);
    FS(0, F(0) + F(4));
    STFS(sp + 16, 6);
    STFS(sp + 20, 4);
    STFS(R(30) + AC_POS_X, 2);
    STFS(R(30) + AC_POS_Y, 1);
    STFS(R(30) + AC_POS_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            LFS(0, R(30) + 1804);
            R(3) = R(30) + 1412;
            FS(0, F(5) - F(0));
            STFS(R(30) + AC_SPEED_F, 0);
            BL(0x80A06E14u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EG_SID_SHOOTED;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A06E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = gm_u8(R(30) + 1843);
    R(0) = R(3) - 1;
    gm_set_u8(R(30) + 1843, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    LFS(1, R(31) + 304);
    R(3) = R(30) + 1412;
    BL(0x80A06DECu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(30) + 1828);
    R(0) = 2;
    STFS(R(30) + AC_POS_Z, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A06E60: daEnGesso_c::initializeState_ShootEd (its StateID's, sinit) */
static void eg_initializeState_ShootEd(GM_CTX) {
    I2_FN(0x80A06E60u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_0_64);
    R(5) = 1;
    NV_R(31, R(3));
    LFS(2, F_1_60);
    R(4) = 5;
    BL(0x80A06E90u, hle_fn_3_61990);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A06EC0: daEnGesso_c::finalizeState_ShootEd (its StateID's, sinit) */
static void eg_finalizeState_ShootEd(GM_CTX) {
    return;
}

/* 0x80A06ED0: daEnGesso_c::executeState_ShootEd (its StateID's, sinit) */
static void eg_executeState_ShootEd(GM_CTX) {
    I2_FN(0x80A06ED0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A06EF4u, hle_fn_3_61A70);
    R(3) = R(30);
    BL(0x80A06EFCu, hle_fn_3_61A30);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A06F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(4) = sp + 10;
    R(0) = R(3) + 16384;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80A06F34u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + AC_SPEED_F);
    R(4) = sp + 8;
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    FS(31, F(0) * F(1));
    R(0) = R(3) + 16384;
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 340);
    FS(1, F(0) * F(1));
    BL(0x80A06F5Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(3, R(30) + AC_SPEED_F);
    R(3) = 0x80AD0000u;
    LFS(0, R(30) + 1804);
    FS(7, F(3) * F(1));
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_SPEED_X);
    FS(0, F(3) - F(0));
    LFS(6, F_0);
    FS(1, F(2) + F(1));
    LFS(5, R(30) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(0), F(6));
    LFS(4, R(30) + AC_SPEED_Y);
    FS(3, F(1) + F(31));
    LFS(2, R(30) + AC_POS_Z);
    LFS(1, R(30) + AC_SPEED_Z);
    FS(4, F(5) + F(4));
    STFS(sp + 12, 31);
    FS(1, F(2) + F(1));
    FS(2, F(4) + F(7));
    STFS(sp + 16, 7);
    FS(1, F(1) + F(6));
    STFS(sp + 20, 6);
    STFS(R(30) + AC_POS_X, 3);
    STFS(R(30) + AC_POS_Y, 2);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + AC_SPEED_F, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(30) + AC_SPEED_F, 6);
    }
    R(3) = R(30) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80A06FE0u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_SPEED_F);
        LFS(0, F_0);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = R(30) + 1412;
            BL(0x80A07008u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EG_SID_SWIMDOWN;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A0702Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A07050: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eg_sinit(GM_CTX) {
    I2_FN(0x80A07050u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 800;
    NV_R(28, EG_PROFILE);
    R(3) = R(28) + 824;
    NV_R(26, gm_u32(R(28) + 824));
    R(6) = R(28) + 836;
    R(5) = R(28) + 848;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EG_BSS_4E20);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1580;
    R(10) = gm_u32(R(28) + 836);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 848);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 728, R(26));
    gm_set_u32(sp + 732, R(12));
    gm_set_u32(sp + 736, R(11));
    gm_set_u32(sp + 740, R(10));
    gm_set_u32(sp + 744, R(9));
    gm_set_u32(sp + 748, R(8));
    gm_set_u32(sp + 752, R(7));
    gm_set_u32(sp + 756, R(6));
    gm_set_u32(sp + 760, R(0));
    BL(0x80A070D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(26, gm_u32(sp + 752));
    NV_R(31, EG_DATA_B8DC);
    R(12) = gm_u32(sp + 756);
    NV_R(30, 0x80A10000u);
    R(11) = gm_u32(sp + 760);
    R(4) = R(30) - 32720;
    R(10) = gm_u32(sp + 740);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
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
    BL(0x80A0713Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 860;
    R(6) = R(28) + 872;
    R(5) = R(28) + 884;
    NV_R(26, gm_u32(R(28) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1612;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 884);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 692, R(26));
    gm_set_u32(sp + 696, R(12));
    gm_set_u32(sp + 700, R(11));
    gm_set_u32(sp + 704, R(10));
    gm_set_u32(sp + 708, R(9));
    gm_set_u32(sp + 712, R(8));
    gm_set_u32(sp + 716, R(7));
    gm_set_u32(sp + 720, R(6));
    gm_set_u32(sp + 724, R(0));
    BL(0x80A0719Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(26, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 724);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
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
    BL(0x80A071F8u, __register_global_object_809A2E40);
    R(3) = R(28) + 896;
    R(6) = R(28) + 908;
    R(5) = R(28) + 920;
    NV_R(26, gm_u32(R(28) + 896));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 908);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 920);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 656, R(26));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x80A07258u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(26, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 688);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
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
    BL(0x80A072B4u, __register_global_object_809A2E40);
    R(3) = R(28) + 932;
    R(6) = R(28) + 944;
    R(5) = R(28) + 956;
    NV_R(26, gm_u32(R(28) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 956);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(26));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x80A07314u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(26, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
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
    BL(0x80A07370u, __register_global_object_809A2E40);
    R(3) = R(28) + 968;
    R(6) = R(28) + 980;
    R(5) = R(28) + 992;
    NV_R(26, gm_u32(R(28) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 992);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(26));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x80A073D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(26, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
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
    BL(0x80A0742Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1004;
    R(6) = R(28) + 1016;
    R(5) = R(28) + 1028;
    NV_R(26, gm_u32(R(28) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1028);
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
    BL(0x80A0748Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(26, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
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
    BL(0x80A074E8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1040;
    R(6) = R(28) + 1052;
    R(5) = R(28) + 1064;
    NV_R(26, gm_u32(R(28) + 1040));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1772;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1052);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1064);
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
    BL(0x80A07548u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(26, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x80A075A4u, __register_global_object_809A2E40);
    R(3) = R(28) + 1076;
    R(6) = R(28) + 1088;
    R(5) = R(28) + 1100;
    NV_R(26, gm_u32(R(28) + 1076));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1800;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1088);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1100);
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
    BL(0x80A07604u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(26, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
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
    BL(0x80A07660u, __register_global_object_809A2E40);
    R(3) = R(28) + 1112;
    R(6) = R(28) + 1124;
    R(5) = R(28) + 1136;
    NV_R(26, gm_u32(R(28) + 1112));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1828;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 1124);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1136);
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
    BL(0x80A076C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(26, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x80A0771Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1148;
    R(6) = R(28) + 1160;
    R(5) = R(28) + 1172;
    NV_R(26, gm_u32(R(28) + 1148));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1860;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 1160);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1172);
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
    BL(0x80A0777Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(26, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x80A077D8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1184;
    R(6) = R(28) + 1196;
    R(5) = R(28) + 1208;
    NV_R(26, gm_u32(R(28) + 1184));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1896;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 1196);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1208);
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
    BL(0x80A07838u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(26, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 640;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x80A07894u, __register_global_object_809A2E40);
    R(3) = R(28) + 1220;
    R(6) = R(28) + 1232;
    R(5) = R(28) + 1244;
    NV_R(26, gm_u32(R(28) + 1220));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 720;
    R(10) = gm_u32(R(28) + 1232);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1244);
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
    BL(0x80A078F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 720;
    NV_R(26, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 704;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x80A07950u, __register_global_object_809A2E40);
    R(3) = R(28) + 1256;
    R(6) = R(28) + 1268;
    R(5) = R(28) + 1280;
    NV_R(26, gm_u32(R(28) + 1256));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 784;
    R(10) = gm_u32(R(28) + 1268);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1280);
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
    BL(0x80A079B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 784;
    NV_R(26, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 768;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x80A07A0Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1292;
    R(6) = R(28) + 1304;
    R(5) = R(28) + 1316;
    NV_R(26, gm_u32(R(28) + 1292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2008;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 848;
    R(10) = gm_u32(R(28) + 1304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1316);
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
    BL(0x80A07A6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 848;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 832;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80A07AC8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1328;
    R(6) = R(28) + 1340;
    R(5) = R(28) + 1352;
    NV_R(26, gm_u32(R(28) + 1328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 912;
    R(10) = gm_u32(R(28) + 1340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1352);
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
    BL(0x80A07B28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 912;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 896;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 912, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A07B84u, __register_global_object_809A2E40);
    R(3) = R(28) + 1364;
    R(6) = R(28) + 1376;
    R(5) = R(28) + 1388;
    NV_R(26, gm_u32(R(28) + 1364));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2088;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 976;
    R(10) = gm_u32(R(28) + 1376);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1388);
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
    BL(0x80A07BE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 976;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 960;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 976, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A07C40u, __register_global_object_809A2E40);
    R(3) = R(28) + 1400;
    R(6) = R(28) + 1412;
    R(5) = R(28) + 1424;
    NV_R(26, gm_u32(R(28) + 1400));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1040;
    R(10) = gm_u32(R(28) + 1412);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1424);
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
    BL(0x80A07CA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1040;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 1024;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 1040, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A07CFCu, __register_global_object_809A2E40);
    R(3) = R(28) + 1436;
    R(6) = R(28) + 1448;
    R(5) = R(28) + 1460;
    NV_R(26, gm_u32(R(28) + 1436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2160;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1104;
    R(10) = gm_u32(R(28) + 1448);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1460);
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
    BL(0x80A07D5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1104;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 1088;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 1104, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A07DB8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1472;
    R(6) = R(28) + 1484;
    R(5) = R(28) + 1496;
    NV_R(26, gm_u32(R(28) + 1472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2188;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1168;
    R(10) = gm_u32(R(28) + 1484);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1496);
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
    BL(0x80A07E18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1168;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 32720;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 1152;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 1168, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A07E74u, __register_global_object_809A2E40);
    R(5) = R(28) + 1508;
    R(4) = R(28) + 1520;
    R(3) = R(28) + 1532;
    R(11) = gm_u32(R(28) + 1508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 2220);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1532);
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
    BL(0x80A07ED0u, hle_fn_3_61450);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 1228;
    BL(0x80A07EE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1228;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EG_DATA_B8A8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A10000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 32624;
    R(8) = gm_u32(sp + 64);
    R(5) = R(29) + 1216;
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
    gm_set_u32(R(29) + 1228, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A07F4Cu, __register_global_object_809A2E40);
    R(5) = R(28) + 1544;
    R(4) = R(28) + 1556;
    R(3) = R(28) + 1568;
    R(11) = gm_u32(R(28) + 1544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 2248);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1568);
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
    BL(0x80A07FA8u, hle_fn_3_65320);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 1292;
    BL(0x80A07FB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1292;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 32624;
    R(11) = gm_u32(sp + 40);
    R(5) = R(29) + 1280;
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
    gm_set_u32(R(29) + 1292, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80A08018u, __register_global_object_809A2E40);
    R(11) = sp + 800;
}

/* 0x80A080F0: not read further (by use): no calls */
static void eg_80f0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A083E0: the profile's build (EN_GESSO_CHILD): new daEnGessoChild_c, its constructor inlined (the vtable 0x80AEB978) */
static void egc_build(GM_CTX) {
    I2_FN(0x80A083E0u);
    R(3) = 1480;
    BL(0x80A083FCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A0840Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EGC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80A08420u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A08430u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80A0843Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 1;
        R(4) = EGC_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        R(0) = 255;
        gm_set_u8(R(31) + 1468, (uint8_t)R(3));
        gm_set_u8(R(31) + 1469, (uint8_t)R(3));
        gm_set_u8(R(31) + 1473, (uint8_t)R(0));
    }
    R(3) = R(31);
}

/* 0x80A08480: daEnGessoChild_c::create (vtable 0x80AEB978 + 0x8) */
static void egc_create(GM_CTX) {
    I2_FN(0x80A08480u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGC_RO_0170);
    NV_R(30, R(3));
    BL(0x80A084A4u, hle_fn_3_65760);
    LFS(2, R(31) + 56);
    R(0) = 0;
    LFS(0, R(31) + 64);
    R(4) = R(30);
    LFS(1, R(31) + 60);
    R(3) = R(30) + 328;
    STFS(R(30) + 208, 2);
    R(5) = R(31) + 0;
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    BL(0x80A084E4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A084ECu, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(30);
    R(0) = R(0) & 0x7u;
    gm_set_u8(R(30) + 1472, (uint8_t)R(0));
    R(4) = EGC_SID_FOLLOW;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A08514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A08530: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void egc_createModel_8530(GM_CTX) {
    I2_FN(0x80A08530u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EGC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A08570u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x80A08588u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x80A08598u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A085BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A085C4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x80A085D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A085F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80A085F8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A08620: daEnGessoChild_c::execute (vtable 0x80AEB978 + 0x20) */
static void egc_execute(GM_CTX) {
    I2_FN(0x80A08620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A08648u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1468);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A08660u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A08680: daEnGessoChild_c::draw (vtable 0x80AEB978 + 0x2C) */
static void egc_draw(GM_CTX) {
    I2_FN(0x80A08680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1469);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 1473);
    if (CMPU(R(0), 0x30u) < 0) {
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    LFS(0, R(3) + 180);
    R(4) = sp + 20;
    LFS(1, R(3) + 176);
    R(5) = 1;
    LFS(2, R(3) + 172);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = sp + 40;
    st16(base, sp + 24, R(0));
    BL(0x80A08704u, hle_fn_80064AF0);
    LFS(1, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(3, sp + 48);
    BL(0x80A08718u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A0872Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A08740u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A08754u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A08760u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(6, R(31) + 1132);
    R(5) = 0x80AD0000u;
    LFS(1, R(31) + 1128);
    R(3) = R(31) + 1348;
    LFS(0, R(31) + 1124);
    R(4) = sp + 28;
    STFS(sp + 28, 0);
    LFS(2, F_2_1B4);
    STFS(sp + 32, 1);
    STFS(sp + 36, 6);
    LFS(3, R(31) + AC_SCALE_X);
    FS(0, F(0) - F(3));
    STFS(sp + 28, 0);
    FS(0, F(0) * F(2));
    LFS(5, R(31) + AC_SCALE_Y);
    FS(1, F(1) - F(5));
    FS(0, F(0) + F(3));
    STFS(sp + 32, 1);
    FS(1, F(1) * F(2));
    LFS(4, R(31) + AC_SCALE_Z);
    STFS(sp + 28, 0);
    FS(0, F(1) + F(5));
    FS(3, F(6) - F(4));
    STFS(sp + 32, 0);
    FS(1, F(3) * F(2));
    FS(0, F(1) + F(4));
    STFS(sp + 36, 0);
    BL(0x80A087D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A087DCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A087F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A08810: daEnGessoChild_c::hitCallback_Star (vtable 0x80AEB978 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A08810u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A08834u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A08840u, hle_fn_800A0DC0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A08860: daEnGessoChild_c::hitCallback_Large (vtable 0x80AEB978 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_hitCallback_Large(GM_CTX) {
    I2_FN(0x80A08860u);
    R(4) = 0;
    BL(0x80A08874u, hle_fn_800A0DC0);
    R(3) = 1;
}

/* 0x80A08890: daEnGessoChild_c::hitCallback_Shell (vtable 0x80AEB978 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A08890u);
    R(4) = 0;
    BL(0x80A088A4u, hle_fn_800A0DC0);
    R(3) = 1;
}

/* 0x80A088C0: daEnGessoChild_c::hitCallback_Fire (vtable 0x80AEB978 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A088C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_0_1A8);
    NV_R(30, R(3));
    R(5) = gm_u32(R(5) + 4);
    LFS(1, R(5) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = R(30);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = sp + 8;
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0xFFu);
    BL(0x80A0890Cu, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(31);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A08928u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0893Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80A08948u, hle_fn_800A0DC0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A08970: daEnGessoChild_c::hitCallback_Ice (vtable 0x80AEB978 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A08970u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A08988u, hle_fn_80097EA0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 548);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0899Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A089C0: not read further (by use): no calls; fields + 1472 */
static void egc_89c0(GM_CTX) {
    GM_FN(0x80A089C0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(7) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(6) = gm_u8(R(3) + 1472);
    LFS(4, R(4) + 0);
    R(6) = R(6) + 1;
    LFS(3, R(4) + 4);
    R(6) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(6));
    { uint32_t ea_ = (R(7) + 448); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(5) + 440);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    STFS(R(3) + 172, 4);
    FS(1, F(1) - F(2));
    LFS(2, R(4) + 8);
    STFS(R(3) + 176, 3);
    FS(0, F(0) * F(1));
    FS(0, F(2) - F(0));
    STFS(R(3) + 180, 0);
}

/* 0x80A08A20: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void egc_setAnim_8a20(GM_CTX) {
    I2_FN(0x80A08A20u);
    gptr sp = gm_frame_sp;
    R(4) = EGC_DATA_B95C;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A08A44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A08A5Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(1, F_0_1A8);
    R(4) = R(31) + 1412;
    BL(0x80A08A70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_1C8);
    BL(0x80A08A80u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A08AA0: daEnGessoChild_c::initializeState_DieFall (vtable 0x80AEB978 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_initializeState_DieFall(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1468, (uint8_t)R(0));
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x80A08AB0: daEnGessoChild_c::finalizeState_DieFall (vtable 0x80AEB978 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A08AC0: daEnGessoChild_c::executeState_DieFall (vtable 0x80AEB978 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_executeState_DieFall(GM_CTX) {
    dieFall_Execute__5dEn_cFv_800A1830(ctx, base); return;
}

/* 0x80A08AD0: daEnGessoChild_c::initializeState_DieSmoke (vtable 0x80AEB978 + 0x190; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_initializeState_DieSmoke(GM_CTX) {
    I2_FN(0x80A08AD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80A08AF0u, hle_Actor_GetVec3WithValuesAdded);
    R(5) = sp + 8;
    R(3) = EGC_DATA_B964;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A08B0Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A08B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(31) + 1468, (uint8_t)R(0));
}

/* 0x80A08B40: daEnGessoChild_c::finalizeState_DieSmoke (vtable 0x80AEB978 + 0x198; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_finalizeState_DieSmoke(GM_CTX) {
    return;
}

/* 0x80A08B50: daEnGessoChild_c::executeState_DieSmoke (vtable 0x80AEB978 + 0x194; the slot's name from NSMBW-Decomp's dEn_c) */
static void egc_executeState_DieSmoke(GM_CTX) {
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x80A08B60: daEnGessoChild_c::initializeState_Follow (its StateID's, sinit) */
static void egc_initializeState_Follow(GM_CTX) {
    I2_FN(0x80A08B60u);
    gptr sp = gm_frame_sp;
    R(4) = EGC_DATA_B954;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A08B88u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A08BA0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_1_1C8);
    R(4) = R(30) + 1412;
    BL(0x80A08BB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 456);
    R(3) = R(30) + 1412;
    BL(0x80A08BC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(30) + 1469, (uint8_t)R(0));
}

/* 0x80A08BE0: daEnGessoChild_c::finalizeState_Follow (its StateID's, sinit) */
static void egc_finalizeState_Follow(GM_CTX) {
    return;
}

/* 0x80A08BF0: daEnGessoChild_c::executeState_Follow (its StateID's, sinit) */
static void egc_executeState_Follow(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A08C00: daEnGessoChild_c::initializeState_Attack (its StateID's, sinit) */
static void egc_initializeState_Attack(GM_CTX) {
    R(0) = gm_u8(R(3) + 1472);
    R(9) = EGC_RO_0170;
    R(8) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = 1;
    R(4) = R(9) + 112;
    R(6) = R(9) + 96;
    LFS(0, R(4) + R(0));
    R(5) = R(9) + 128;
    R(4) = R(9) + 144;
    LFS(1, R(6) + R(0));
    R(5) = gm_u32(R(5) + R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u8(R(3) + 1468, (uint8_t)R(8));
    gm_set_u8(R(3) + 1469, (uint8_t)R(7));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u8(R(3) + 1470, (uint8_t)R(5));
    gm_set_u8(R(3) + 1471, (uint8_t)R(0));
}

/* 0x80A08C60: daEnGessoChild_c::finalizeState_Attack (its StateID's, sinit) */
static void egc_finalizeState_Attack(GM_CTX) {
    return;
}

/* 0x80A08C70: daEnGessoChild_c::executeState_Attack (its StateID's, sinit) */
static void egc_executeState_Attack(GM_CTX) {
    I2_FN(0x80A08C70u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0x7u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u8(R(3) + 1471);
        LFS(1, R(3) + 236);
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(5) = EGC_RO_0198;
        LFS(2, R(5) + R(0));
        R(4) = EGC_RO_01A0;
        LFS(0, R(4) + R(0));
        FU(2) = FU(2) ^ 0x8000000000000000ull;
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        FS(1, F(1) + F(2));
        STFS(R(3) + 236, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(6) + 1;
            R(0) = R(0) & 0x1u;
            gm_set_u8(R(3) + 1471, (uint8_t)R(0));
        }
        R(6) = gm_u8(R(3) + 1470);
        LFS(2, R(3) + 232);
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(5) = EGC_RO_0198;
        LFS(1, R(5) + R(0));
        R(4) = EGC_RO_01A0;
        LFS(0, R(4) + R(0));
        FS(1, F(2) + F(1));
        STFS(R(3) + 232, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(6) + 1;
            R(0) = R(0) & 0x1u;
            gm_set_u8(R(3) + 1470, (uint8_t)R(0));
        }
    }
    R(3) = R(31);
    BL(0x80A08D24u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_6 = 0;
    if (CR_BIT(ctx, 0)) {
        R(0) = R(3) + 2048;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            skip_6 = 1;
        }
        if (!skip_6) {
            R(0) = 0;
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            skip_6 = 1;
        }
    }
    if (!skip_6) {
        if (CR_BIT(ctx, 1)) {
            R(0) = R(3) + 2048;
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A08D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(31) + 1473);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 1473, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A08D88u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A08DA0: daEnGessoChild_c::initializeState_Hide (its StateID's, sinit) */
static void egc_initializeState_Hide(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1469, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A08DC0: daEnGessoChild_c::finalizeState_Hide (its StateID's, sinit) */
static void egc_finalizeState_Hide(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1469, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A08DE0: daEnGessoChild_c::executeState_Hide (its StateID's, sinit) */
static void egc_executeState_Hide(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A08DF0: daEnGessoChild_c::dtor (vtable 0x80AEB978 + 0x48) */
static void egc_dtor(GM_CTX) {
    I2_FN(0x80A08DF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A08E24u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A08E30u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A08E3Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A08E48u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A08E58u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A08E80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void egc_sinit(GM_CTX) {
    I2_FN(0x80A08E80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, EGC_PROFILE);
    R(3) = R(29) + 744;
    NV_R(26, gm_u32(R(29) + 744));
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EGC_BSS_5360);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 924;
    R(10) = gm_u32(R(29) + 756);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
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
    BL(0x80A08F04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 176));
    NV_R(31, EGC_DATA_BDA8);
    R(12) = gm_u32(sp + 180);
    NV_R(30, 0x80A10000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(30) - 28000;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A08F6Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 780;
    R(6) = R(29) + 792;
    R(5) = R(29) + 804;
    NV_R(26, gm_u32(R(29) + 780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 804);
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
    BL(0x80A08FCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 28000;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A09028u, __register_global_object_809A2E40);
    R(3) = R(29) + 816;
    R(6) = R(29) + 828;
    R(5) = R(29) + 840;
    NV_R(26, gm_u32(R(29) + 816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 840);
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
    BL(0x80A09088u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 28000;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80A090E4u, __register_global_object_809A2E40);
    R(5) = R(29) + 852;
    R(4) = R(29) + 864;
    R(3) = R(29) + 876;
    R(11) = gm_u32(R(29) + 852);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1028);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 864);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 876);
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
    BL(0x80A09140u, hle_fn_3_665A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80A09150u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EGC_DATA_BD74);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A10000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 27904;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A091BCu, __register_global_object_809A2E40);
    R(5) = R(29) + 888;
    R(4) = R(29) + 900;
    R(3) = R(29) + 912;
    R(11) = gm_u32(R(29) + 888);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1064);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 900);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 912);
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
    BL(0x80A09218u, hle_fn_3_66590);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80A09228u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 27904;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A09288u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* 0x80A09360: not read further (by use): no calls */
static void egc_9360(GM_CTX) {
    R(3) = DEN_C_STATEID_DIESMOKE;
}

/* 0x80A09370: not read further (by use): no calls */
static void egc_9370(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A09660: the profile's build (EN_GHOST_JUGEM): new daEnGhostJugem_c, its constructor inlined (the vtable 0x80AEBDF0) */
static void egj_build(GM_CTX) {
    I2_FN(0x80A09660u);
    R(3) = 1320;
    BL(0x80A09678u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A09688u, hle___ct__5dEn_cFv);
        R(3) = EGJ_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80A096B0: daEnGhostJugem_c::create (vtable 0x80AEBDF0 + 0x8) */
static void egj_create(GM_CTX) {
    R(3) = 2;
}

/* 0x80A096C0: daEnGhostJugem_c::dtor (vtable 0x80AEBDF0 + 0x48) */
static void egj_dtor(GM_CTX) {
    I2_FN(0x80A096C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A096ECu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A096FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A09720: the profile's build (EN_GOALPOLE): new daEnGlpole_c, its constructor inlined (the vtable 0x80AEC0F8) */
static void en_build(GM_CTX) {
    I2_FN(0x80A09720u);
    R(3) = 2736;
    BL(0x80A09734u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A09740u, hle_fn_3_66980);
    }
}

/* 0x80A09750: daEnGlpole_c::daEnGlpole_c (by use: the build's constructor, the vtable 0x80AEC0F8) */
static void en_ctor(GM_CTX) {
    I2_FN(0x80A09750u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x80A09774u, hle___ct__5dEn_cFv);
    R(3) = EN_VTABLE;
    gm_set_u32(R(28) + FB_VTABLE, R(3));
    R(4) = EN_MEMBER_VT_C378;
    gm_set_u32(R(28) + 1316, R(4));
    R(3) = R(28) + 1324;
    gm_set_u32(R(28) + 1320, R(28));
    BL(0x80A09798u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(29, 0);
    gm_set_u32(R(28) + 1352, R(29));
    R(3) = R(28) + 1356;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(6) = 64;
    R(7) = 3;
    BL(0x80A097C0u, __construct_array_802DC9A0);
    R(3) = R(28) + 1548;
    R(6) = 56;
    R(4) = FN_EN_9920;
    R(5) = D_809A3040;
    R(7) = 2;
    BL(0x80A097E0u, __construct_array_802DC9A0);
    gm_set_u32(R(28) + 1664, R(29));
    NV_R(30, D_803295D8);
    R(3) = R(28) + 1672;
    gm_set_u32(R(28) + 1660, R(30));
    gm_set_u32(R(28) + 1668, R(29));
    BL(0x80A097FCu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(28) + 1700, R(29));
    R(3) = EN_M3D_BANM_VT_C3A8;
    gm_set_u32(R(28) + 1660, R(3));
    R(3) = R(28) + 1716;
    gm_set_u32(R(28) + 1704, R(30));
    gm_set_u32(R(28) + 1708, R(29));
    gm_set_u32(R(28) + 1712, R(29));
    BL(0x80A09820u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(28) + 1744, R(29));
    NV_R(31, D_80329548);
    R(3) = R(28) + 1760;
    gm_set_u32(R(28) + 1704, R(31));
    gm_set_u32(R(28) + 1748, R(30));
    gm_set_u32(R(28) + 1752, R(29));
    gm_set_u32(R(28) + 1756, R(29));
    BL(0x80A09844u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(28) + 1748, R(31));
    R(3) = R(28) + 1804;
    gm_set_u32(R(28) + 1788, R(29));
    gm_set_u32(R(28) + 1792, R(30));
    gm_set_u32(R(28) + 1796, R(29));
    gm_set_u32(R(28) + 1800, R(29));
    BL(0x80A09860u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(28) + 1792, R(31));
    R(3) = R(28) + 1848;
    gm_set_u32(R(28) + 1832, R(29));
    gm_set_u32(R(28) + 1836, R(30));
    gm_set_u32(R(28) + 1840, R(29));
    gm_set_u32(R(28) + 1844, R(29));
    BL(0x80A0987Cu, hle___ct__12mAllocator_cFv);
    NV_R(30, R(28) + 1880);
    R(3) = D_80329578;
    gm_set_u32(R(28) + 1836, R(3));
    R(3) = R(30);
    gm_set_u32(R(28) + 1876, R(29));
    BL(0x80A09898u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(28) + 2028;
    R(4) = EN_DATA_8198;
    gm_set_u32(R(30) + 0, R(4));
    BL(0x80A098ACu, hle___ct__9dBg_ctr_cFv);
    R(3) = R(28) + 2256;
    BL(0x80A098B4u, hle___ct__13ActivePhysicsFv);
    R(3) = R(28) + 2420;
    BL(0x80A098BCu, hle___ct__13ActivePhysicsFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80A098E0: a member (vtable 0x80AEC378)'s destructor (this, flags; vtable 0x80AEC378) (by use) */
static void en_mvtC378_dtor(GM_CTX) {
    I2_FN(0x80A098E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80A09908u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A09920: not read further (by use): calls __ct__Q23m3d6fanm_cFv */
static void en_9920(GM_CTX) {
    I2_FN(0x80A09920u);
    NV_R(31, R(3));
    BL(0x80A09938u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(31);
    R(4) = EN_DATA_5DC0;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x80A09960: an m3d::banm_c member's destructor (this, flags; vtable 0x80AEC3A8) (by use) */
static void en_m3d_banm_dtor(GM_CTX) {
    I2_FN(0x80A09960u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A0998Cu, hle___dt__Q23m3d6banm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0999Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A099C0: daEnGlpole_c::create (vtable 0x80AEC0F8 + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x80A099C0u);
    NV_R(31, R(3));
    NV_R(30, EN_PROFILE);
    NV_R(29, EN_RO_0210);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 4) & 0xFu;
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 2724, R(4));
    gm_set_u32(R(3) + 2720, R(0));
    BL(0x80A09A04u, hle_fn_80064B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 2;
        return;
    }
    LFS(1, R(31) + AC_POS_X);
    R(4) = 0x80430000u;
    LFS(0, R(29) + 136);
    R(3) = R(31);
    R(4) = gm_u32(R(4) - 25280);
    FS(0, F(1) - F(0));
    STFS(R(4) + 68, 0);
    BL(0x80A09A34u, hle_fn_3_672E0);
    LFS(2, R(31) + AC_POS_X);
    R(6) = 0;
    LFS(0, R(29) + 136);
    R(0) = -1;
    LFS(7, R(31) + AC_POS_Y);
    R(4) = R(31);
    FS(3, F(2) - F(0));
    LFS(1, R(29) + 140);
    LFS(4, R(29) + 144);
    FS(0, F(7) - F(0));
    FS(6, F(1) + F(7));
    LFS(1, R(29) + 148);
    STFS(R(31) + 1984, 2);
    FS(5, F(1) + F(7));
    LFS(2, R(29) + 152);
    R(3) = R(31) + 328;
    STFS(R(31) + 1988, 6);
    R(5) = R(29) + 20;
    LFS(1, R(29) + 156);
    STFS(R(31) + 1992, 4);
    STFS(R(31) + 2692, 3);
    LFS(4, R(30) + 24);
    LFS(3, R(30) + 28);
    FS(4, F(5) + F(4));
    STFS(R(31) + AC_POS_Y, 0);
    FS(3, F(3) + F(4));
    STFS(R(31) + 2688, 7);
    STFS(R(31) + 2700, 1);
    FS(0, F(3) - F(2));
    st16(base, (R(31) + 2616), R(6));
    STFS(R(31) + 2696, 0);
    gm_set_u8(R(31) + 2628, (uint8_t)R(0));
    STFS(R(31) + 2620, 1);
    gm_set_u8(R(31) + 2629, (uint8_t)R(6));
    gm_set_u32(R(31) + 2624, R(6));
    st16(base, (R(31) + 2632), R(6));
    gm_set_u8(R(31) + 2644, (uint8_t)R(0));
    STFS(R(31) + 2636, 1);
    gm_set_u8(R(31) + 2645, (uint8_t)R(6));
    gm_set_u32(R(31) + 2640, R(6));
    st16(base, (R(31) + 2648), R(6));
    gm_set_u8(R(31) + 2660, (uint8_t)R(0));
    STFS(R(31) + 2652, 1);
    gm_set_u8(R(31) + 2661, (uint8_t)R(6));
    gm_set_u32(R(31) + 2656, R(6));
    st16(base, (R(31) + 2664), R(6));
    gm_set_u8(R(31) + 2676, (uint8_t)R(0));
    STFS(R(31) + 2668, 1);
    gm_set_u8(R(31) + 2677, (uint8_t)R(6));
    gm_set_u32(R(31) + 2672, R(6));
    gm_set_u32(R(31) + 2716, R(6));
    gm_set_u8(R(31) + 2730, (uint8_t)R(6));
    BL(0x80A09B08u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(29) + 156);
    R(3) = R(31) + 328;
    STFS(R(31) + 2584, 3);
    LFS(1, R(29) + 160);
    LFS(2, R(30) + 24);
    STFS(R(31) + 2588, 2);
    STFS(R(31) + 2592, 1);
    LFS(0, R(30) + 28);
    STFS(R(31) + 2596, 0);
    STFS(R(31) + 356, 3);
    STFS(R(31) + 360, 2);
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 0);
    BL(0x80A09B40u, hle_ActivePhysics_AddToList);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = R(31) + 2420;
        R(5) = R(29) + 56;
        BL(0x80A09B60u, hle_ActivePhysics_InitWithStruct);
        R(4) = 0x80430000u;
        R(3) = R(31) + 2420;
        R(0) = gm_u8(D_80429D28);
        gm_set_u8(R(31) + 2580, (uint8_t)R(0));
        BL(0x80A09B74u, hle_ActivePhysics_AddToList);
    }
    R(4) = R(31);
    R(3) = R(31) + 2256;
    R(5) = R(29) + 92;
    BL(0x80A09B84u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(30) + 32);
    R(4) = 0x80430000u;
    STFS(R(31) + 2600, 3);
    R(3) = R(31) + 2256;
    LFS(2, R(30) + 36);
    STFS(R(31) + 2604, 2);
    LFS(1, R(30) + 40);
    STFS(R(31) + 2608, 1);
    LFS(0, R(30) + 44);
    STFS(R(31) + 2612, 0);
    STFS(R(31) + 2284, 3);
    STFS(R(31) + 2288, 2);
    STFS(R(31) + 2292, 1);
    STFS(R(31) + 2296, 0);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(31) + 2416, (uint8_t)R(0));
    BL(0x80A09BC8u, hle_ActivePhysics_AddToList);
    LFS(0, R(29) + 164);
    STFS(R(31) + 1996, 0);
    R(4) = R(31);
    R(7) = gm_u8(R(31) + 911);
    R(3) = R(31) + 2028;
    STFS(R(31) + 2000, 0);
    R(5) = EN_BSS_55A0;
    R(8) = R(31) + 1996;
    R(6) = 3;
    STFS(R(31) + 2004, 0);
    BL(0x80A09BF8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 2028;
    BL(0x80A09C00u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(29) + 164);
    NV_R(30, 0);
    LFS(0, R(31) + AC_POS_X);
    R(0) = -16384;
    gm_set_u8(R(31) + 877, (uint8_t)R(30));
    R(3) = R(31);
    STFS(R(31) + AC_SCALE_X, 1);
    R(4) = EN_SID_CHECK;
    STFS(R(31) + AC_SCALE_Y, 1);
    STFS(R(31) + AC_SCALE_Z, 1);
    st16(base, (R(31) + 2008), R(30));
    st16(base, (R(31) + 2010), R(0));
    st16(base, (R(31) + 2012), R(30));
    st16(base, (R(31) + AC_ANGLE_X), R(30));
    st16(base, (R(31) + AC_ANGLE_Y), R(30));
    st16(base, (R(31) + AC_ANGLE_Z), R(30));
    STFS(R(31) + 2684, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A09C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(29) + 156);
    R(3) = 1;
    LFS(2, R(29) + 168);
    LFS(1, R(29) + 172);
    LFS(0, R(29) + 176);
    gm_set_u8(R(31) + 2734, (uint8_t)R(30));
    gm_set_u8(R(31) + 2732, (uint8_t)R(30));
    gm_set_u8(R(31) + 2731, (uint8_t)R(30));
    STFS(R(31) + 2680, 3);
    STFS(R(31) + 800, 3);
    STFS(R(31) + 804, 2);
    STFS(R(31) + 792, 1);
    STFS(R(31) + 796, 0);
}

/* 0x80A09CB0: daEnGlpole_c::execute (vtable 0x80AEC0F8 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x80A09CB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 2256;
    BL(0x80A09CD8u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(30) + 2256;
    BL(0x80A09CE0u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A09CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A09CFCu, hle_fn_3_67D80);
    LFS(3, R(31) + 24);
    STFS(R(30) + 2588, 3);
    R(0) = gm_u32(R(30) + 2712);
    LFS(2, R(31) + 28);
    LFS(1, R(30) + 2584);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(30) + 2592);
    STFS(R(30) + 2596, 2);
    STFS(R(30) + 356, 1);
    STFS(R(30) + 360, 3);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 2);
    LFS(3, R(31) + 32);
    STFS(R(30) + 2600, 3);
    LFS(2, R(31) + 36);
    STFS(R(30) + 2604, 2);
    LFS(1, R(31) + 40);
    STFS(R(30) + 2608, 1);
    LFS(0, R(31) + 44);
    STFS(R(30) + 2612, 0);
    STFS(R(30) + 2284, 3);
    STFS(R(30) + 2288, 2);
    STFS(R(30) + 2292, 1);
    STFS(R(30) + 2296, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A09D6Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A09D90: daEnGlpole_c::draw (vtable 0x80AEC0F8 + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x80A09D90u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 44;
    NV_R(31, EN_RO_0210);
    NV_R(30, R(3));
    LFS(0, R(31) + 144);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 52;
    st16(base, sp + 48, R(0));
    BL(0x80A09DF0u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(30) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80A09E04u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x80A09E18u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x80A09E2Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x80A09E40u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 124;
    BL(0x80A09E4Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1356;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A09E58u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1356;
    R(4) = 0;
    BL(0x80A09E64u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A09E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_X);
    R(3) = sp + 52;
    STFS(sp + 52, 1);
    R(4) = sp + 44;
    LFS(0, R(31) + 172);
    R(5) = 1;
    LFS(2, R(30) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + 180);
    STFS(sp + 56, 2);
    STFS(sp + 52, 1);
    STFS(sp + 60, 0);
    BL(0x80A09EACu, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(30) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80A09EC0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x80A09ED4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80A09EE8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A09EFCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1484;
    R(4) = R(30) + 124;
    BL(0x80A09F08u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1484;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A09F14u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1484;
    R(4) = 0;
    BL(0x80A09F20u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1484);
    R(3) = R(30) + 1484;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A09F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 1984);
    R(3) = sp + 52;
    STFS(sp + 52, 0);
    R(4) = sp + 44;
    R(5) = 1;
    LFS(0, R(30) + 1988);
    STFS(sp + 56, 0);
    LFS(0, R(30) + 1992);
    STFS(sp + 60, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 2008));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 2010));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 2012));
    st16(base, sp + 48, R(0));
    BL(0x80A09F74u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(30) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80A09F88u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A09F9Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A09FB0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A09FC4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 124;
    BL(0x80A09FD0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1420;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A09FDCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1420;
    R(4) = 0;
    BL(0x80A09FE8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1420);
    R(3) = R(30) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A09FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1420;
    BL(0x80A0A004u, hle_fn_80168400);
    R(3) = R(30) + 1420;
    R(5) = sp + 64;
    R(4) = 3;
    BL(0x80A0A014u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 108);
    R(3) = 1;
    LFS(1, sp + 92);
    LFS(0, sp + 76);
    STFS(R(30) + 2016, 0);
    STFS(R(30) + 2020, 1);
    STFS(R(30) + 2024, 2);
}

/* 0x80A0A050: daEnGlpole_c::doDelete (vtable 0x80AEC0F8 + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x80A0A050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 2028;
    BL(0x80A0A06Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 2256;
    BL(0x80A0A074u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2420;
        BL(0x80A0A08Cu, hle_removeFromList__13ActivePhysicsFv);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A0A0B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1356, + 1420, + 1484, + 1700, + 2720, + 2724 (by use) */
static void en_createModel_a0b0(GM_CTX) {
    I2_FN(0x80A0A0B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = gm_u32(R(3) + 2720);
    R(0) = 0x43300000u;
    R(7) = gm_u32(R(3) + 2724);
    R(6) = 0x80AD0000u;
    R(5) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(6) + 712); FU(1) = ld64(base, ea_); }
    R(5) = R(7) + R(5);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 100, R(5));
    R(4) = 0x80370000u;
    NV_R(30, R(3));
    gm_set_u32(sp + 96, R(0));
    NV_R(31, EN_PROFILE);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1324;
    FS(31, F(0) - F(1));
    BL(0x80A0A124u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 48;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 68;
    R(3) = R(3) + 4;
    BL(0x80A0A13Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1352, R(3));
    R(3) = R(30) + 1352;
    R(4) = R(31) + 80;
    BL(0x80A0A14Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 64, R(3));
    NV_R(27, R(3));
    R(3) = R(30) + 1356;
    R(4) = sp + 64;
    R(5) = R(30) + 1324;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0A170u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1356;
    BL(0x80A0A178u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 80;
    BL(0x80A0A184u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 56, R(3));
    NV_R(26, R(3));
    R(3) = R(30) + 1792;
    R(4) = sp + 60;
    gm_set_u32(sp + 60, R(27));
    R(5) = sp + 56;
    R(6) = R(30) + 1324;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A0A1ACu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 88, R(26));
    R(3) = R(30) + 1792;
    R(4) = R(30) + 1356;
    R(5) = sp + 88;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0A1C8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 1792;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0A1E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(30) + 1792;
    R(4) = 0;
    BL(0x80A0A1F0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    NV_R(26, 0x80AD0000u);
    R(3) = R(30) + 1792;
    LFS(1, F_0_2AC);
    R(4) = 0;
    BL(0x80A0A204u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 88;
    BL(0x80A0A210u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    NV_R(28, R(3));
    R(3) = R(30) + 1484;
    R(4) = sp + 52;
    R(5) = R(30) + 1324;
    R(6) = 99;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0A234u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1484;
    BL(0x80A0A23Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 88;
    BL(0x80A0A248u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(27, R(3));
    R(3) = R(30) + 1748;
    R(4) = sp + 48;
    gm_set_u32(sp + 48, R(28));
    R(5) = sp + 44;
    R(6) = R(30) + 1324;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A0A270u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 84, R(27));
    R(3) = R(30) + 1748;
    R(4) = R(30) + 1484;
    R(5) = sp + 84;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0A28Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1484);
    R(3) = R(30) + 1484;
    R(4) = R(30) + 1748;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0A2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(30) + 1748;
    R(4) = 0;
    BL(0x80A0A2B4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(26) + 684);
    R(3) = R(30) + 1748;
    R(4) = 0;
    BL(0x80A0A2C4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 88;
    BL(0x80A0A2D0u, hle_GetResAnmVis);
    gm_set_u32(sp + 36, R(3));
    NV_R(27, R(3));
    R(3) = R(30) + 1880;
    R(4) = sp + 40;
    gm_set_u32(sp + 40, R(28));
    R(5) = sp + 36;
    R(6) = R(30) + 1324;
    R(7) = 0;
    BL(0x80A0A2F4u, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    gm_set_u32(sp + 80, R(27));
    R(3) = R(30) + 1880;
    R(4) = R(30) + 1484;
    R(5) = sp + 80;
    R(6) = 1;
    BL(0x80A0A30Cu, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb_80167D60);
    NV_R(27, 0x80AD0000u);
    R(3) = R(30) + 1484;
    LFS(1, F_1_2B4);
    R(4) = R(30) + 1880;
    BL(0x80A0A320u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(26) + 684);
    R(3) = R(30) + 1880;
    BL(0x80A0A32Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(30) + 1880;
    BL(0x80A0A338u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 100;
    BL(0x80A0A344u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(28, R(3));
    R(3) = R(30) + 1420;
    R(4) = sp + 32;
    R(5) = R(30) + 1324;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0A368u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1420;
    BL(0x80A0A370u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1316;
    BL(0x80A0A37Cu, hle_fn_8016A000);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 112;
    BL(0x80A0A388u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(30) + 1548;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(28));
    R(5) = sp + 24;
    R(6) = R(30) + 1324;
    R(7) = 0;
    BL(0x80A0A3ACu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 76, R(29));
    R(3) = R(30) + 1548;
    R(4) = R(30) + 1420;
    R(5) = sp + 76;
    R(6) = 0;
    BL(0x80A0A3C4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(27) + 692);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1548;
    BL(0x80A0A3D4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 100;
    BL(0x80A0A3E0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1700, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(30) + 1324;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1704;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(28));
    BL(0x80A0A408u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(30) + 1700);
    R(3) = R(30) + 1704;
    gm_set_u32(sp + 72, R(0));
    R(4) = R(30) + 1420;
    R(5) = sp + 72;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0A428u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1420);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1704;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0A440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(30) + 1704;
    R(4) = 0;
    BL(0x80A0A450u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(26) + 684);
    R(3) = R(30) + 1704;
    R(4) = 0;
    BL(0x80A0A460u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1352;
    R(4) = R(31) + 112;
    BL(0x80A0A46Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1836;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(28));
    R(5) = sp + 8;
    R(6) = R(30) + 1324;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A0A494u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 68, R(31));
    R(3) = R(30) + 1836;
    R(4) = R(30) + 1420;
    R(5) = sp + 68;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A0A4B0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(27) + 692);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1836;
    BL(0x80A0A4C0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30) + 1324;
    BL(0x80A0A4C8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 128;
}

/* 0x80A0A4F0: a member's virtual (its vtable 0x80AEC378 + 0xC) (by use) */
static void en_mvtC378_C(GM_CTX) {
    I2_FN(0x80A0A4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80A0A514u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EN_DATA_C0E8;
    BL(0x80A0A538u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80A0A54Cu, hle_fn_802418B0);
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        LFS(0, sp + 12);
        R(4) = sp + 8;
        LFS(1, R(5) + 2680);
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        BL(0x80A0A56Cu, hle_fn_80241BE0);
    }
}

/* 0x80A0A590: not read further (by use): no calls; fields + 4 */
static void en_a590(GM_CTX) {
    I2_FN(0x80A0A590u);
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0xFu) != 0) {
        R(4) = gm_u32(R(4) + 4);
        NV_R(31, gm_u32(R(3) + 4));
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                return;
            }
        }
        R(0) = gm_u32(R(4) + 1084);
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0A5E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = EN_RO_0290;
            R(0) = gm_u8(R(31) + 2734);
            R(4) = (int8_t)R(4);
            R(3) = gm_u8(R(3) + R(4));
            R(0) = R(0) | R(3);
            gm_set_u8(R(31) + 2734, (uint8_t)R(0));
        }
    }
}

/* 0x80A0A620: not read further (by use): no calls; fields + 4 */
static void en_a620(GM_CTX) {
    I2_FN(0x80A0A620u);
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0xFu) != 0) {
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                return;
            }
        }
        R(0) = gm_u32(R(4) + 1084);
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(4) + 96);
            NV_R(31, gm_u32(R(3) + 4));
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0A678u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = EN_RO_0290;
            R(0) = gm_u8(R(31) + 2733);
            R(4) = (int8_t)R(4);
            R(3) = gm_u8(R(3) + R(4));
            R(0) = R(0) | R(3);
            gm_set_u8(R(31) + 2733, (uint8_t)R(0));
        }
    }
}

/* 0x80A0A6B0: not read further (by use): calls fn_8004DD00; fields + 80, + 88 */
static void en_a6b0(GM_CTX) {
    I2_FN(0x80A0A6B0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x80A0A6E8u, hle_fn_8004DD00);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 908);
        if (CMPU(R(0), 0x2u) == 0) {
            LFS(1, R(30) + 88);
            LFS(0, R(31) + 172);
            FS(0, F(0) - F(1));
            STFS(R(31) + 172, 0);
        } else {
            LFS(1, R(30) + 80);
            LFS(0, R(31) + 172);
            FS(0, F(0) - F(1));
            STFS(R(31) + 172, 0);
        }
    }
}

/* 0x80A0A740: not read further (by use): no calls */
static void en_a740(GM_CTX) {
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), R(5)) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    R(0) = 1;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), R(5)) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    R(0) = 2;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), R(5)) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    R(0) = 3;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), R(5)) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A0A7C0: not read further (by use): calls Actor_GetVec3WithValuesAdded */
static void en_a7c0(GM_CTX) {
    I2_FN(0x80A0A7C0u);
    gptr sp = gm_frame_sp;
    R(3) = sp + 8;
    BL(0x80A0A7D4u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, sp + 8);
    LFS(2, R(4) + 56);
    LFS(0, F_0_2AC);
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(4) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80A0A820: not read further (by use): calls en_a7c0, Actor_GetVec3WithValuesAdded, getNumInGame__9daPyMng_cFv, fn_800B35B0, fn_80060460, CreateSmallScore__8dGameComFRC7mVec3_ciib ..; fields + 288, + 876, + 908, + 910 */
static void en_a820(GM_CTX) {
    I2_FN(0x80A0A820u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    NV_R(28, R(3));
    NV_R(31, 4);
    NV_R(24, R(5) + 720);
    NV_R(25, R(4) + 740);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(26, 1);
    NV_R(27, 0x80430000u);
    int at_test_1 = 1;                    /* (the loop is entered at its test) */
    for (;;) {
        if (!at_test_1) {
            if (CMPS(R(3), 0) == 0) break;
            do {
                R(4) = gm_u32(R(3) + 288);
                R(0) = R(4) & 0x40u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 908);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(0) = gm_u8(R(3) + 910);
                        R(0) = R(0) & 0xFDu;
                        CR0(ctx, R(0));
                        gm_set_u8(R(3) + 910, (uint8_t)R(0));
                        break;   /* (to the loop's test) */
                    }
                    if (CMPU(R(0), 0x3u) == 0) {
                        R(0) = gm_u8(R(3) + 910);
                        R(0) = R(0) & 0xF7u;
                        CR0(ctx, R(0));
                        gm_set_u8(R(3) + 910, (uint8_t)R(0));
                        break;   /* (to the loop's test) */
                    }
                    if (CMPS(R(0), 0) != 0) break;   /* (to the loop's test) */
                    R(0) = gm_u8(R(3) + 910);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 910, (uint8_t)R(0));
                    break;   /* (to the loop's test) */
                }
                R(0) = R(4) & 0x10u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(4) & 0x20u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) break;   /* (to the loop's test) */
                }
                R(0) = gm_u8(R(3) + 876);
                if (CMPU(R(0), 0x2u) != 0) {
                    R(3) = R(28);
                    R(4) = R(29);
                    BL(0x80A0A8E8u, hle_fn_3_679F0);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u8(R(29) + 912);
                        if (CMPS(R(0), 0) == 0) {
                            R(4) = R(29);
                            R(3) = sp + 8;
                            BL(0x80A0A908u, hle_Actor_GetVec3WithValuesAdded);
                            R(0) = gm_u32(R(29) + 288);
                            R(0) = R(0) & 0x20u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                BL(0x80A0A918u, hle_getNumInGame__9daPyMng_cFv);
                                R(0) = R(3) - 1;
                                R(0) = cntlzw(R(0));
                                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                                CR0(ctx, R(0));
                                int skip_8 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    skip_8 = 1;
                                }
                                int skip_9 = 0;
                                if (!skip_8) {
                                    if (CMPS(R(31), 0) == 0) {
                                        R(3) = sp + 8;
                                        BL(0x80A0A938u, fn_800B35B0);
                                        R(3) = 0;
                                        R(4) = 1;
                                        R(5) = 1;
                                        BL(0x80A0A948u, hle_fn_80060460);
                                        gm_set_u32(R(28) + 2708, R(26));
                                        skip_9 = 1;
                                    }
                                    if (!skip_9) {
                                        NV_R(23, rotl32(R(31), 2) & 0xFFFFFFFCu);
                                        R(3) = sp + 8;
                                        R(4) = gm_u32(R(24) + R(23));
                                        R(5) = -1;
                                        R(6) = 0;
                                        BL(0x80A0A968u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
                                        R(3) = gm_u32(R(25) + R(23));
                                        R(4) = 0;
                                        BL(0x80A0A974u, hle_addScore__9daPyMng_cFii);
                                        skip_9 = 1;
                                    }
                                }
                                if (!skip_9) {
                                    if (CMPS(R(31), 0) == 0) {
                                        gm_set_u32(R(28) + 2708, R(26));
                                        R(3) = sp + 8;
                                        BL(0x80A0A98Cu, fn_800B35B0);
                                        R(3) = 1;
                                        BL(0x80A0A994u, hle_fn_80060590);
                                        skip_9 = 1;
                                    }
                                    if (!skip_9) {
                                        NV_R(23, rotl32(R(31), 2) & 0xFFFFFFFCu);
                                        R(3) = sp + 8;
                                        R(4) = gm_u32(R(24) + R(23));
                                        R(5) = -1;
                                        R(6) = 0;
                                        BL(0x80A0A9B0u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
                                        R(3) = gm_u32(R(25) + R(23));
                                        R(4) = -1;
                                        BL(0x80A0A9BCu, hle_addScore__9daPyMng_cFii);
                                    }
                                }
                                { uint32_t a_ = R(31); R(31) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(31) < a_; }
                                CR0(ctx, R(31));
                                if (CR_BIT(ctx, 0)) {
                                    NV_R(31, 0);
                                }
                            }
                            R(3) = gm_u32(R(27) - 24816);
                            R(4) = R(30);
                            R(5) = sp + 8;
                            BL(0x80A0A9D8u, breakdownSE__11dEnemyMng_cFiRC7mVec3_c_800A7C60);
                            NV_R(30, R(30) + 1);
                        }
                    }
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 176);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A0A9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = R(29);
                    BL(0x80A0A9F8u, hle_Delete__7fBase_cFv);
                }
            } while (0);
        }
        at_test_1 = 0;
        R(4) = R(29);
        R(3) = 2;
        BL(0x80A0AA04u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80A0AA30: not read further (by use): no calls; fields + 2616, + 2620, + 2624, + 2628, + 2629, + 2632, + 2636, + 2640 */
static void en_aa30(GM_CTX) {
    GM_FN(0x80A0AA30u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(10) = 0;
    R(0) = 3;
    for (;;) {
        R(8) = R(3);
        ctx->ctr = R(0);
        for (;;) {
            R(9) = gm_u8(R(8) + 2628);
            R(4) = (int8_t)R(9);
            if (CMPS(R(4), -1) != 0) {
                R(4) = gm_u8(R(8) + 2644);
                R(4) = (int8_t)R(4);
                if (CMPS(R(4), -1) != 0) {
                    LFS(1, R(8) + 2620);
                    LFS(0, R(8) + 2636);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        R(7) = ld16(base, (R(8) + 2616));
                        R(6) = gm_u8(R(8) + 2629);
                        R(5) = gm_u32(R(8) + 2624);
                        R(4) = ld16(base, (R(8) + 2632));
                        st16(base, (R(8) + 2616), R(4));
                        LFS(0, R(8) + 2636);
                        STFS(R(8) + 2620, 0);
                        R(4) = gm_u8(R(8) + 2644);
                        gm_set_u8(R(8) + 2628, (uint8_t)R(4));
                        R(4) = gm_u8(R(8) + 2645);
                        gm_set_u8(R(8) + 2629, (uint8_t)R(4));
                        R(4) = gm_u32(R(8) + 2640);
                        gm_set_u32(R(8) + 2624, R(4));
                        st16(base, (R(8) + 2632), R(7));
                        STFS(R(8) + 2636, 1);
                        gm_set_u8(R(8) + 2644, (uint8_t)R(9));
                        gm_set_u8(R(8) + 2645, (uint8_t)R(6));
                        st16(base, sp + 8, R(7));
                        STFS(sp + 12, 1);
                        gm_set_u8(sp + 20, (uint8_t)R(9));
                        gm_set_u8(sp + 21, (uint8_t)R(6));
                        gm_set_u32(sp + 16, R(5));
                        gm_set_u32(R(8) + 2640, R(5));
                    }
                }
            }
            R(8) = R(8) + 16;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(10) = R(10) + 1;
        if (CMPS(R(10), 4) >= 0) break;
        GM_LOOP();
    }
    R(4) = 0x80AD0000u;
    R(0) = 4;
    R(5) = R(3);
    LFS(0, F_0_2AC);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        LFS(1, R(5) + 2620);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 2629);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(6), 4) & 0xFFFFFFF0u;
                R(5) = 1;
                R(4) = R(3) + R(0);
                R(3) = R(6);
                gm_set_u8(R(4) + 2629, (uint8_t)R(5));
                return;
            }
        }
        R(5) = R(5) + 16;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A0AB50: not read further (by use): calls fn_800B35D0; fields + 172, + 176, + 180, + 2688, + 2700, + 2716 */
static void en_ab50(GM_CTX) {
    I2_FN(0x80A0AB50u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 2716);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        LFS(3, R(3) + 172);
        NV_R(30, R(28));
        LFS(0, F_20);
        NV_R(31, EN_RO_02F8);
        LFS(1, R(3) + 180);
        NV_R(29, 0);
        LFS(2, R(3) + 176);
        FS(0, F(3) - F(0));
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 8, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + 2716);
            if (CMPS(R(29), R(0)) >= 0) break;
            GM_LOOP();
            LFS(2, R(28) + 2688);
            R(3) = sp + 8;
            LFS(1, R(31) + 0);
            LFS(0, R(28) + 2700);
            FS(1, F(2) + F(1));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
            R(4) = gm_u8(R(30) + 2628);
            R(4) = (int8_t)R(4);
            BL(0x80A0ABDCu, fn_800B35D0);
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 16);
            NV_R(29, R(29) + 1);
        }
    }
}

/* 0x80A0AC20: not read further (by use): calls en_b140, en_a740, en_aa30, CreateSmallScore__8dGameComFRC7mVec3_ciib, fn_80060460, addScore__9daPyMng_cFii; fields + 172, + 176, + 180, + 2688, + 2696, + 2716, + 2733 */
static void en_ac20(GM_CTX) {
    I2_FN(0x80A0AC20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    cr_cmp_u(ctx, 0, R(6), 0xFFFFu);
    LFS(2, R(3) + AC_POS_X);
    NV_R(27, R(3));
    STFS(sp + 8, 2);
    NV_R(26, R(4));
    NV_R(28, R(5));
    NV_R(31, EN_RO_0210);
    STFS(sp + 12, 1);
    NV_R(30, 0);
    STFS(sp + 16, 0);
    LFS(1, R(3) + 2696);
    LFS(0, R(4) + 176);
    FS(3, F(1) - F(0));
    int skip_10 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 156);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(3) = FU(0);
        }
        LFS(2, R(31) + 336);
        LFS(0, R(31) + 156);
        for (;;) {
            FS(1, F(3) - F(2));
            if (!wm_fge(GM_PASS, 1, 0)) break;
            GM_LOOP();
            FS(3, F(3) - F(2));
            NV_R(30, R(30) + 1);
        }
        R(0) = R(30) & 0xFFFFu;
        if (CMPU(R(0), 0x7u) < 0) {
            skip_10 = 1;
        }
        if (!skip_10) {
            NV_R(30, 7);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        NV_R(30, R(6));
    }
    R(0) = rotl32(R(30), 1) & 0x1FFFEu;
    R(3) = R(31) + 256;
    NV_R(29, ld16(base, (R(3) + R(0))));
    R(3) = R(27);
    R(4) = R(26);
    BL(0x80A0ACE0u, hle_fn_3_68370);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, 10);
    }
    if (CMPU(R(29), 0xAu) == 0) {
        R(11) = sp + 48;
        R(3) = R(30);
        return;
    }
    R(0) = R(30) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(27) + 2733);
        R(3) = R(27);
        R(5) = R(28);
        BL(0x80A0AD0Cu, hle_fn_3_67970);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 9);
        }
    }
    R(0) = gm_u32(R(27) + 2716);
    R(4) = 0;
    LFS(0, R(26) + 176);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = R(27) + R(0);
    STFS(R(3) + 2620, 0);
    R(0) = gm_u32(R(27) + 2716);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = R(27) + R(0);
    st16(base, (R(3) + 2616), R(29));
    R(0) = gm_u32(R(27) + 2716);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = R(27) + R(0);
    gm_set_u8(R(3) + 2628, (uint8_t)R(28));
    R(3) = gm_u32(R(27) + 2716);
    R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    R(5) = R(3) + 1;
    R(3) = R(27) + R(0);
    gm_set_u32(R(3) + 2624, R(5));
    R(0) = gm_u32(R(27) + 2716);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = R(27) + R(0);
    gm_set_u8(R(3) + 2629, (uint8_t)R(4));
    R(0) = gm_u32(R(27) + 2716);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(27);
        BL(0x80A0AD88u, hle_fn_3_67C60);
    } else {
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(4) = 1;
        R(3) = R(27) + R(0);
        gm_set_u8(R(3) + 2629, (uint8_t)R(4));
    }
    LFS(1, sp + 8);
    R(3) = R(31) + 232;
    LFS(0, R(31) + 248);
    cr_cmp_u(ctx, 0, R(29), 0x9u);
    FS(0, F(1) - F(0));
    STFS(sp + 8, 0);
    R(0) = gm_u32(R(27) + 2716);
    LFS(1, R(27) + 2688);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(3) = sp + 8;
        R(4) = 16;
        R(6) = 1;
        BL(0x80A0ADE4u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
        R(3) = R(28);
        R(4) = 1;
        R(5) = 1;
        BL(0x80A0ADF4u, hle_fn_80060460);
    } else {
        NV_R(29, rotl32(R(30), 2) & 0x3FFFCu);
        R(3) = R(31) + 272;
        R(4) = gm_u32(R(3) + R(29));
        R(5) = R(28);
        R(3) = sp + 8;
        R(6) = 1;
        BL(0x80A0AE14u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
        R(3) = R(31) + 304;
        R(4) = R(28);
        R(3) = gm_u32(R(3) + R(29));
        BL(0x80A0AE24u, hle_addScore__9daPyMng_cFii);
    }
    R(3) = gm_u32(R(27) + 2716);
    R(0) = R(3) + 1;
    gm_set_u32(R(27) + 2716, R(0));
    R(11) = sp + 48;
    R(3) = R(30);
}

/* 0x80A0AE50: not read further (by use): calls en_ac20, getCtrlPlayer__9daPyMng_cFi; fields + 172, + 176, + 2692, + 2724, + 2732, + 2733 */
static void en_ae50(GM_CTX) {
    I2_FN(0x80A0AE50u);
    gptr sp = gm_frame_sp;
    R(6) = EN_RO_0210;
    LFS(2, R(6) + 340);
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(4) = sp + 8;
    NV_R(28, R(5));
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, R(3) + 2692);
    R(3) = R(30);
    FS(3, F(2) + F(0));
    LFS(2, R(6) + 136);
    LFS(0, R(6) + 156);
    FS(1, F(2) + F(1));
    STFS(sp + 16, 0);
    FS(0, F(2) + F(3));
    STFS(sp + 8, 1);
    LFS(1, R(6) + 172);
    STFS(sp + 12, 0);
    LFS(0, R(31) + AC_POS_X);
    R(12) = gm_u32(R(30) + 96);
    FS(0, F(1) + F(0));
    R(0) = gm_u32(R(31) + 2724);
    R(12) = gm_u32(R(12) + 304);
    R(5) = R(0) & 0xFFu;
    FS(1, F(0) - F(2));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0AEDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x10000u;
    NV_R(29, R(3));
    R(0) = R(4) - 1;
    R(3) = R(31);
    R(4) = R(30);
    R(5) = R(28);
    R(6) = R(0) & 0xFFFFu;
    BL(0x80A0AEFCu, hle_fn_3_67E50);
    cr_cmp_s(ctx, 0, (int32_t)R(29), -1);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(4) = gm_u8(R(31) + 2733);
        { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = R(0) & 0xFFu;
            R(0) = R(4) | R(0);
            gm_set_u8(R(31) + 2733, (uint8_t)R(0));
        }
        R(3) = R(29);
        BL(0x80A0AF34u, hle_getCtrlPlayer__9daPyMng_cFi);
        R(4) = R(3);
        R(3) = R(31);
        R(5) = R(29) & 0xFFu;
        R(6) = R(30) & 0xFFFFu;
        BL(0x80A0AF48u, hle_fn_3_67E50);
        R(0) = 1;
        R(3) = gm_u8(R(31) + 2732);
        { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(0) & 0xFFu;
        R(0) = R(3) | R(0);
        gm_set_u8(R(31) + 2732, (uint8_t)R(0));
    }
}

/* 0x80A0AF80: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 2732 */
static void en_af80(GM_CTX) {
    I2_FN(0x80A0AF80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AF0000u;
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, F_16_C07C);
    FS(31, F(1) - F(0));
    FS(30, F(1) + F(0));
    for (;;) {
        R(0) = gm_u8(R(29) + 2732);
        R(0) = R(0) & R(31);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A0AFDCu, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                LFS(2, R(3) + 172);
                LFS(1, R(3) + 176);
                cr_fcmp(ctx, 0, F(2), F(31));
                LFS(0, R(3) + 180);
                STFS(sp + 8, 2);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    if (wm_fle(GM_PASS, 2, 30)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, rotl32(R(31), 1) & 0xFEu);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A0B060: not read further (by use): no calls; fields + 2732 */
static void en_b060(GM_CTX) {
    R(4) = gm_u8(R(3) + 2732);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25440);
    R(5) = 0;
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 1;
    }
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) + 1;
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) + 1;
    }
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) + 1;
    }
    R(0) = R(5) - R(3);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A0B0B0: not read further (by use): calls getCtrlPlayer__9daPyMng_cFi, en_b140; fields + 2732 */
static void en_b0b0(GM_CTX) {
    I2_FN(0x80A0B0B0u);
    NV_R(31, 1);
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u8(R(28) + 2732);
        R(0) = R(0) & R(30);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A0B0F0u, hle_getCtrlPlayer__9daPyMng_cFi);
            R(4) = R(3);
            R(3) = R(28);
            BL(0x80A0B0FCu, hle_fn_3_68370);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(28) + 2708, R(31));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80A0B140: not read further (by use): calls getPlayerRideOn__9daYoshi_cCFv */
static void en_b140(GM_CTX) {
    I2_FN(0x80A0B140u);
    NV_R(31, R(4));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0B168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = R(31);
        BL(0x80A0B18Cu, hle_getPlayerRideOn__9daYoshi_cCFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 224);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0B1A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A0B1D0: not read further (by use): calls getNumInGame__9daPyMng_cFv, getCtrlPlayer__9daPyMng_cFi, fn_8004DD00, en_ae50, en_b060, en_af80 ..; fields + 96, + 2728, + 2731, + 2732, + 2734 */
static void en_b1d0(GM_CTX) {
    I2_FN(0x80A0B1D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u8(R(3) + 2734);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24464);
    R(3) = gm_u32(R(3) + 4);
    R(0) = R(3) + 4095;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFu) != 0; R(0) = (v_ >> 12); }
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 48;
        return;
    }
    BL(0x80A0B214u, hle_getNumInGame__9daPyMng_cFv);
    R(0) = R(3) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
    R(0) = R(0) & R(3);
    R(0) = R(4) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2732);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80AF0000u;
            LFS(0, F_180);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            st16(base, (R(31) + 2728), R(0));
        }
        NV_R(30, 1);
        NV_R(26, 0);
        NV_R(29, 1);
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u8(R(31) + 2732);
            R(0) = R(0) & R(30);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 2734);
                R(0) = R(0) & R(30);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    BL(0x80A0B280u, hle_getCtrlPlayer__9daPyMng_cFi);
                    NV_R(27, R(3));
                    BL(0x80A0B288u, hle_fn_8004DD00);
                    if (CMPS(R(3), 0) == 0) {
                        gm_set_u32(R(31) + 2712, R(29));
                        R(3) = R(31);
                        R(4) = R(27);
                        R(5) = R(26) & 0xFFu;
                        BL(0x80A0B2A4u, hle_fn_3_68080);
                        R(12) = gm_u32(R(27) + 96);
                        R(3) = R(27);
                        R(12) = gm_u32(R(12) + 224);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A0B2B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = gm_u8(R(31) + 2732);
                            gm_set_u8(R(31) + 910, (uint8_t)R(28));
                            R(0) = R(0) | R(30);
                            gm_set_u8(R(31) + 2732, (uint8_t)R(0));
                        }
                    }
                }
            }
            NV_R(26, R(26) + 1);
            NV_R(30, rotl32(R(30), 1) & 0xFEu);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(31);
        BL(0x80A0B2E8u, hle_fn_3_68290);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            R(0) = 1;
            st16(base, (R(31) + 2728), R(3));
            gm_set_u8(R(31) + 2731, (uint8_t)R(0));
        }
        R(3) = ld16(base, (R(31) + 2728));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(31) + 2728), R(0));
        }
        R(0) = ld16(base, (R(31) + 2728));
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = R(31);
        BL(0x80A0B328u, hle_fn_3_681B0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 2731);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80AF0000u;
                R(0) = 1;
                LFS(0, F_30);
                FU(0) = fctiw_bits(F(0), 1);
                gm_set_u8(R(31) + 2731, (uint8_t)R(0));
                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 12);
                st16(base, (R(31) + 2728), R(0));
                R(11) = sp + 48;
                return;
            }
        }
        R(4) = 0x80430000u;
        R(3) = R(31);
        R(4) = gm_u32(R(4) - 25452);
        R(0) = gm_u32(R(4) + 16);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(4) + 16, R(0));
        BL(0x80A0B37Cu, hle_fn_3_67A50);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_FLAGDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0B398u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 48;
        return;
    }
    NV_R(26, 1);
    NV_R(25, 0);
    NV_R(28, 1);
    NV_R(29, 0);
    NV_R(30, 90);
    for (;;) {
        R(0) = gm_u8(R(31) + 2732);
        R(0) = R(0) & R(26);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 2734);
            R(0) = R(0) & R(26);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x80A0B3D0u, hle_getCtrlPlayer__9daPyMng_cFi);
                NV_R(27, R(3));
                BL(0x80A0B3D8u, hle_fn_8004DD00);
                if (CMPS(R(3), 0) == 0) {
                    gm_set_u32(R(31) + 2712, R(28));
                    R(3) = R(31);
                    R(4) = R(27);
                    R(5) = R(25) & 0xFFu;
                    BL(0x80A0B3F4u, hle_fn_3_68080);
                    R(3) = R(31);
                    R(4) = R(27);
                    BL(0x80A0B400u, hle_fn_3_68370);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u8(R(31) + 2732);
                        gm_set_u8(R(31) + 910, (uint8_t)R(29));
                        R(0) = R(0) | R(26);
                        gm_set_u8(R(31) + 2732, (uint8_t)R(0));
                        st16(base, (R(31) + 2728), R(30));
                    } else {
                        gm_set_u32(R(31) + 2708, R(28));
                    }
                }
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(26, rotl32(R(26), 1) & 0xFEu);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(31) + 2732);
    if (CMPS(R(0), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    BL(0x80A0B444u, hle_fn_80060090);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(25, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        st16(base, (R(31) + 2728), R(0));
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(25);
        R(4) = 183;
        BL(0x80A0B46Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            st16(base, (R(31) + 2728), R(0));
        }
        R(12) = gm_u32(R(25) + 96);
        R(3) = R(25);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0B490u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = (int8_t)R(0);
        BL(0x80A0B49Cu, hle_getCtrlPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            BL(0x80A0B4A8u, hle_fn_8004DD00);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                st16(base, (R(31) + 2728), R(0));
            }
        }
    }
    R(3) = ld16(base, (R(31) + 2728));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 2728), R(0));
    }
    R(0) = ld16(base, (R(31) + 2728));
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = R(31);
        R(4) = gm_u32(R(4) - 25452);
        R(0) = gm_u32(R(4) + 16);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(4) + 16, R(0));
        BL(0x80A0B4F4u, hle_fn_3_67A50);
        R(3) = R(31);
        BL(0x80A0B4FCu, hle_fn_3_682E0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_FLAGDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0B518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80A0B530: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv, setFrameForEntry__Q23m3d11anmTexSrt_cFfi; fields + 1420, + 1836 */
static void en_b530(GM_CTX) {
    I2_FN(0x80A0B530u);
    NV_R(31, EN_RO_0210);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1836);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1836;
    { ctx->lr = 0x80A0B564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1420);
    R(3) = R(30) + 1420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0B578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1548;
    BL(0x80A0B580u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 156);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 344);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 348);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
        }
    }
    LFS(1, R(31) + 156);
    R(3) = R(30) + 1836;
    R(4) = 0;
    BL(0x80A0B5B4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x80A0B5D0: daEnGlpole_c::initializeState_Check (its StateID's, sinit) */
static void en_initializeState_Check(GM_CTX) {
    return;
}

/* 0x80A0B5E0: daEnGlpole_c::finalizeState_Check (its StateID's, sinit) */
static void en_finalizeState_Check(GM_CTX) {
    return;
}

/* 0x80A0B5F0: daEnGlpole_c::executeState_Check (its StateID's, sinit) */
static void en_executeState_Check(GM_CTX) {
    I2_FN(0x80A0B5F0u);
    NV_R(31, R(3));
    BL(0x80A0B608u, hle_fn_3_68400);
    R(3) = R(31);
    BL(0x80A0B610u, hle_fn_3_68760);
}

/* 0x80A0B630: daEnGlpole_c::initializeState_Jump (its StateID's, sinit) */
static void en_initializeState_Jump(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_4);
    LFS(0, F_M2);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A0B650: daEnGlpole_c::finalizeState_Jump (its StateID's, sinit) */
static void en_finalizeState_Jump(GM_CTX) {
    return;
}

/* 0x80A0B660: daEnGlpole_c::executeState_Jump (its StateID's, sinit) */
static void en_executeState_Jump(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = (int16_t)ld16(base, (R(3) + 2012));
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, F_M0_1875);
    R(0) = R(4) - 2048;
    LFS(3, R(3) + 1984);
    FS(1, F(1) + F(0));
    LFS(2, R(3) + AC_SPEED_X);
    LFS(0, R(3) + 1988);
    FS(2, F(3) + F(2));
    STFS(R(3) + AC_SPEED_Y, 1);
    FS(0, F(0) + F(1));
    STFS(R(3) + 1984, 2);
    STFS(R(3) + 1988, 0);
    st16(base, (R(3) + 2012), R(0));
}

/* 0x80A0B6A0: daEnGlpole_c::initializeState_Flagdown (its StateID's, sinit) */
static void en_initializeState_Flagdown(GM_CTX) {
    I2_FN(0x80A0B6A0u);
    R(6) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = 1;
    LFS(0, R(3) + 2020);
    STFS(R(3) + 2704, 0);
    R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    gm_set_u8(R(5) + 3018, (uint8_t)R(0));
    R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    gm_set_u8(R(5) + 3019, (uint8_t)R(0));
    R(4) = gm_u32(R(4) - 24816);
    gm_set_u32(R(4) + 348, R(0));
    R(0) = gm_u32(R(3) + 2708);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24656);
        BL(0x80A0B6F0u, hle_OneofManySoundPlayers);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23768);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A0B704u, hle_fn_80159D20);
    }
}

/* 0x80A0B720: daEnGlpole_c::finalizeState_Flagdown (its StateID's, sinit) */
static void en_finalizeState_Flagdown(GM_CTX) {
    return;
}

/* 0x80A0B730: daEnGlpole_c::executeState_Flagdown (its StateID's, sinit) */
static void en_executeState_Flagdown(GM_CTX) {
    I2_FN(0x80A0B730u);
    NV_R(30, EN_RO_0210);
    NV_R(29, R(3));
    BL(0x80A0B758u, hle_fn_3_68760);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u32(R(3) + 16);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 176;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80A0B780u, fn_801953A0);
        R(4) = gm_u32(R(29) + 2716);
        R(3) = R(30) + 368;
        LFS(3, R(29) + 2680);
        LFS(0, R(30) + 384);
        R(0) = R(4) - 1;
        LFS(2, R(29) + 2704);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        FS(3, F(3) - F(0));
        LFS(1, R(29) + 2020);
        LFS(0, R(30) + 388);
        FS(2, F(2) - F(1));
        LFS(1, R(3) + R(0));
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(R(29) + 2680, 3);
        FS(1, F(2) * F(1));
        STFS(R(29) + 2700, 1);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(29) + 2680, 0);
            R(3) = R(29);
            R(5) = gm_u32(R(31) - 25452);
            R(4) = EN_SID_WAIT;
            R(0) = gm_u32(R(5) + 16);
            R(0) = R(0) | 0x2u;
            gm_set_u32(R(5) + 16, R(0));
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0B7F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A0B820: daEnGlpole_c::initializeState_Wait (its StateID's, sinit) */
static void en_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80A0B830: daEnGlpole_c::finalizeState_Wait (its StateID's, sinit) */
static void en_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A0B840: daEnGlpole_c::executeState_Wait (its StateID's, sinit) */
static void en_executeState_Wait(GM_CTX) {
    hle_fn_3_68760(ctx, base); return;
}

/* 0x80A0B850: daEnGlpole_c::dtor (vtable 0x80AEC0F8 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x80A0B850u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2420;
        BL(0x80A0B880u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 2256;
        R(4) = -1;
        BL(0x80A0B88Cu, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x80A0B898u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x758u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A0B8A8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1836;
        R(4) = -1;
        BL(0x80A0B8B4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1792;
        R(4) = -1;
        BL(0x80A0B8C0u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1748;
        R(4) = -1;
        BL(0x80A0B8CCu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1704;
        R(4) = -1;
        BL(0x80A0B8D8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x67Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A0B8E8u, hle___dt__Q23m3d6banm_cFv);
        }
        R(3) = R(30) + 1548;
        R(4) = D_809A3040;
        R(5) = 56;
        R(6) = 2;
        BL(0x80A0B900u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1356;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x80A0B918u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1324;
        R(4) = -1;
        BL(0x80A0B924u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A0B930u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0B940u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A0B960: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_b960(GM_CTX) {
    return;
}

/* 0x80A0B970: the m3d::banm_c member's getType (vtable 0x80AEC3A8 + 0xC) (by use) */
static void en_m3d_banm_getType_b970(GM_CTX) {
    R(3) = 0;
}

/* 0x80A0B980: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x80A0B980u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(28, EN_PROFILE);
    R(3) = R(28) + 896;
    NV_R(26, gm_u32(R(28) + 896));
    R(6) = R(28) + 908;
    R(5) = R(28) + 920;
    R(12) = gm_u32(R(3) + 4);
    NV_R(27, EN_BSS_54A0);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, EN_RO_0210);
    R(10) = gm_u32(R(28) + 908);
    R(4) = R(28) + 1040;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(27) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 920);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 132, R(26));
    gm_set_u32(sp + 136, R(12));
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(0));
    BL(0x80A0BA0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 16;
    NV_R(26, gm_u32(sp + 156));
    NV_R(30, EN_DATA_C4F4);
    R(12) = gm_u32(sp + 160);
    NV_R(31, 0x80A10000u);
    R(11) = gm_u32(sp + 164);
    R(4) = R(31) - 17168;
    R(10) = gm_u32(sp + 144);
    R(5) = R(27) + 0;
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(R(27) + 16, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A0BA74u, __register_global_object_809A2E40);
    R(3) = R(28) + 932;
    R(6) = R(28) + 944;
    R(5) = R(28) + 956;
    NV_R(26, gm_u32(R(28) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1068;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(28) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 956);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 96, R(26));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(0));
    BL(0x80A0BAD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(26, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = R(31) - 17168;
    R(11) = gm_u32(sp + 128);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(R(27) + 80, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A0BB30u, __register_global_object_809A2E40);
    R(3) = R(28) + 968;
    R(6) = R(28) + 980;
    R(5) = R(28) + 992;
    NV_R(26, gm_u32(R(28) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 144;
    R(10) = gm_u32(R(28) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 992);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 60, R(26));
    gm_set_u32(sp + 64, R(12));
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(0));
    BL(0x80A0BB90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 144;
    NV_R(26, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(4) = R(31) - 17168;
    R(11) = gm_u32(sp + 92);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 72);
    R(9) = gm_u32(sp + 76);
    R(8) = gm_u32(sp + 80);
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(27) + 144, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A0BBECu, __register_global_object_809A2E40);
    R(3) = R(28) + 1004;
    R(6) = R(28) + 1016;
    R(5) = R(28) + 1028;
    NV_R(26, gm_u32(R(28) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 208;
    R(10) = gm_u32(R(28) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1028);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 24, R(26));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x80A0BC4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 208;
    NV_R(28, gm_u32(sp + 48));
    R(12) = gm_u32(sp + 52);
    R(7) = R(26);
    R(11) = gm_u32(sp + 56);
    R(4) = R(31) - 17168;
    R(10) = gm_u32(sp + 36);
    R(5) = R(27) + 192;
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(27) + 208, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A0BCA8u, __register_global_object_809A2E40);
    LFS(2, R(29) + 392);
    R(3) = R(27) + 256;
    LFS(1, R(29) + 136);
    R(11) = sp + 192;
    LFS(0, R(29) + 156);
    STFS(R(27) + 256, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x80A0BE70: the profile's build (EN_GOKUBUTO_BIGPILE_UNDER): new daEnGokubutoBigPileUnder_c, its constructor inlined (the vtable 0x80AEC564) */
static void egbu_build(GM_CTX) {
    I2_FN(0x80A0BE70u);
    gptr sp = gm_frame_sp;
    R(3) = 1704;
    BL(0x80A0BE90u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A0BEA0u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80305F10;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A0BEB4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A0BEC4u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x80A0BEE4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x80A0BF0Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1520;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x80A0BF24u, hle___ct__13ActivePhysicsFv);
        R(3) = EGBU_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A0BF50: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4, + 1412, + 1460 (by use) */
static void egbu_createModel_bf50(GM_CTX) {
    I2_FN(0x80A0BF50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, EGBU_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A0BF94u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x80A0BFACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(29) + 36;
    BL(0x80A0BFBCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0BFE0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A0BFE8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 36;
    BL(0x80A0BFF4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1460, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1464;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(30));
    BL(0x80A0C01Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1348;
    LFS(1, F_1_3F0);
    R(4) = R(28) + 1464;
    BL(0x80A0C030u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(28) + 1460);
    R(3) = R(28) + 1464;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0C050u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(0) = rotl32(R(0), 15) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(31) + 1008);
        R(3) = R(28) + 1464;
        R(4) = 0;
        BL(0x80A0C070u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1464;
        LFS(1, F_0_3F4);
        R(4) = 0;
        BL(0x80A0C088u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(28) + 1344;
    R(4) = R(29) + 52;
    BL(0x80A0C094u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1412, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A0C0BCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1412);
    R(3) = R(28) + 1416;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0C0DCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0_3F4);
    R(4) = R(28) + 1416;
    BL(0x80A0C0F0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 1012);
    R(3) = R(28) + 1416;
    R(4) = 0;
    BL(0x80A0C100u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 1316;
    BL(0x80A0C108u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A0C130: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void egbu_c130(GM_CTX) {
    I2_FN(0x80A0C130u);
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    LFS(1, R(31) + 80);
    R(4) = R(30);
    LFS(0, R(31) + 88);
    R(5) = R(31) + 0;
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = R(3) + 328;
    BL(0x80A0C178u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A0C180u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1520;
    R(5) = R(31) + 36;
    BL(0x80A0C190u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 92);
    R(0) = 3;
    LFS(2, R(31) + 96);
    R(3) = R(30) + 1520;
    LFS(1, R(31) + 100);
    LFS(0, R(31) + 80);
    gm_set_u8(R(30) + 1678, (uint8_t)R(0));
    STFS(R(30) + 1584, 3);
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x80A0C1C0u, hle_ActivePhysics_AddToList);
}

/* 0x80A0C1E0: not read further (by use): calls startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib */
static void egbu_c1e0(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 12;
    R(3) = gm_u32(R(3) - 24568);
    R(5) = 5;
    R(6) = 0;
    R(7) = 0;
    startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60(ctx, base); return;
}

/* 0x80A0C200: daEnGokubutoBigPileUnder_c::preDraw (vtable 0x80AEC564 + 0x30) */
static void egbu_preDraw(GM_CTX) {
    I2_FN(0x80A0C200u);
    NV_R(31, R(3));
    BL(0x80A0C218u, hle_beforeDraw__5dEn_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, F_80);
    LFS(3, R(4) + 56);
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(3) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(4) + 64);
        FS(0, F(3) + F(0));
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A0C280: not read further (by use): calls getDispCenterY__8dGameComFv; fields + 172, + 176, + 180 */
static void egbu_c280(GM_CTX) {
    I2_FN(0x80A0C280u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A0C298u, getDispCenterY__8dGameComFv_800B30E0);
    LFS(3, R(31) + AC_POS_Y);
    R(3) = 0x80AD0000u;
    LFS(4, R(31) + AC_POS_Z);
    FS(1, F(3) - F(1));
    LFS(0, F_0_3F4);
    LFS(2, R(31) + AC_POS_X);
    STFS(sp + 8, 2);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
}

/* 0x80A0C2E0: not read further (by use): calls fn_800B30C0; fields + 172 */
static void egbu_c2e0(GM_CTX) {
    I2_FN(0x80A0C2E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A0C2F8u, fn_800B30C0);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(3, F_96);
    LFS(2, R(31) + AC_POS_X);
    LFS(4, F_0_3F4);
    FS(0, F(3) + F(2));
    if (wm_fge(GM_PASS, 1, 0)) {
        FS(4, F(1) - F(0));
        NV_R(31, gm_u32(sp + 12));
        FU(1) = FU(4);
        return;
    }
    FS(0, F(2) - F(3));
    if (wm_fle(GM_PASS, 1, 0)) {
        FS(4, F(0) - F(1));
    }
    NV_R(31, gm_u32(sp + 12));
    FU(1) = FU(4);
}

/* 0x80A0C350: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, egbu_c280, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, egbu_c2e0; fields + 4, + 180 */
static void egbu_c350(GM_CTX) {
    I2_FN(0x80A0C350u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0C380u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0C388u, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + AC_POS_Z);
        STFS(sp + 44, 0);
        BL(0x80A0C39Cu, hle_fn_3_694B0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0C3CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 740;
        R(7) = 0;
        BL(0x80A0C3E4u, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0C3F4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0C408u, hle_fn_3_69510);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0C444u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 735;
        R(7) = 0;
        BL(0x80A0C45Cu, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0C480: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, egbu_c280, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0, egbu_c2e0; fields + 0, + 4, + 180 */
static void egbu_c480(GM_CTX) {
    I2_FN(0x80A0C480u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0C4B4u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0C4BCu, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + 180);
        STFS(sp + 44, 0);
        BL(0x80A0C4D0u, hle_fn_3_694B0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 52));
        BL(0x80A0C504u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 16;
        R(7) = (int16_t)R(29);
        R(4) = 741;
        R(8) = 0;
        BL(0x80A0C520u, fn_801995A0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0C530u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0C544u, hle_fn_3_69510);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 52));
    R(0) = (int16_t)R(29);
    if (CMPS(R(0), 600) < 0) {
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(30) + 0));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = sp + 24;
        BL(0x80A0C584u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(7) = (int16_t)R(29);
        R(4) = 736;
        R(8) = 0;
        BL(0x80A0C5A0u, fn_801995A0);
    }
}

/* 0x80A0C5C0: not read further (by use): calls egbu_c280, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, egbu_c2e0; fields + 4, + 172, + 176, + 180 */
static void egbu_c5c0(GM_CTX) {
    I2_FN(0x80A0C5C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGBU_RO_03A0);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 172);
        STFS(sp + 36, 0);
        STFS(sp + 40, 1);
        STFS(sp + 44, 2);
        BL(0x80A0C604u, hle_fn_3_694B0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0C634u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 742;
        R(7) = 0;
        BL(0x80A0C64Cu, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(2, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x80A0C66Cu, hle_fn_3_69510);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0C6A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 737;
        R(7) = 0;
        BL(0x80A0C6C0u, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0C6E0: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, egbu_c280, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0, egbu_c2e0; fields + 0, + 4, + 180 */
static void egbu_c6e0(GM_CTX) {
    I2_FN(0x80A0C6E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0C714u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0C71Cu, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + 180);
        STFS(sp + 44, 0);
        BL(0x80A0C730u, hle_fn_3_694B0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 52));
        BL(0x80A0C764u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 16;
        R(7) = (int16_t)R(29);
        R(4) = 743;
        R(8) = 0;
        BL(0x80A0C780u, fn_801995A0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0C790u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0C7A4u, hle_fn_3_69510);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 52));
    R(0) = (int16_t)R(29);
    if (CMPS(R(0), 600) < 0) {
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(30) + 0));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = sp + 24;
        BL(0x80A0C7E4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(7) = (int16_t)R(29);
        R(4) = 738;
        R(8) = 0;
        BL(0x80A0C800u, fn_801995A0);
    }
}

/* 0x80A0C820: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, egbu_c280, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, egbu_c2e0; fields + 4, + 180 */
static void egbu_c820(GM_CTX) {
    I2_FN(0x80A0C820u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0C850u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0C858u, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + AC_POS_Z);
        STFS(sp + 44, 0);
        BL(0x80A0C86Cu, hle_fn_3_694B0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0C89Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 744;
        R(7) = 0;
        BL(0x80A0C8B4u, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0C8C4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0C8D8u, hle_fn_3_69510);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0C914u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 739;
        R(7) = 0;
        BL(0x80A0C92Cu, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0C950: not read further (by use): calls egbu_c350; fields + 1684 */
static void egbu_c950(GM_CTX) {
    I2_FN(0x80A0C950u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1684);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A0C974u, hle_fn_3_69580);
    }
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0_3F4);
    STFS(R(31) + AC_SPEED_F, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A0C9A0: (empty; no StateID or vtable here refers to it) (by use) */
static void egbu_noop_c9a0(GM_CTX) {
    return;
}

/* 0x80A0C9B0: not read further (by use): calls egbu_c480; fields + 96, + 176, + 268, + 864, + 1280, + 1512, + 1684, + 1688 */
static void egbu_c9b0(GM_CTX) {
    I2_FN(0x80A0C9B0u);
    NV_R(31, EGBU_RO_03A0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(3) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = 3;
            gm_set_u32(R(3) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 692);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0CA70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, R(30) + AC_SPEED_F);
            R(0) = gm_u32(R(30) + 1684);
            FS(0, F(1) - F(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(30) + AC_POS_Y, 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A0CA94u, hle_fn_3_696B0);
            }
            LFS(1, R(30) + 1512);
            LFS(0, R(31) + 116);
            LFS(2, R(30) + AC_POS_Y);
            FS(0, F(1) - F(0));
            if (wm_fle(GM_PASS, 2, 0)) {
                R(0) = gm_u32(R(30) + 1688);
                STFS(R(30) + AC_POS_Y, 0);
                R(3) = R(30);
                R(4) = D_80353C24;
                st16(base, (R(30) + 1280), R(0));
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A0CAD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0CA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_SPEED_F);
    LFS(1, R(30) + 1512);
    LFS(0, R(31) + 124);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    STFS(R(30) + AC_POS_Y, 2);
    if (!wm_fle(GM_PASS, 2, 1)) {
        return;
    }
    LFS(0, R(31) + 84);
    R(3) = 60;
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    STFS(R(30) + AC_SPEED_F, 0);
    STFS(R(30) + AC_POS_Y, 1);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A0CAF0: not read further (by use): no calls */
static void egbu_caf0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_3F4);
    STFS(R(3) + AC_SPEED_F, 0);
}

/* 0x80A0CB00: (empty; no StateID or vtable here refers to it) (by use) */
static void egbu_noop_cb00(GM_CTX) {
    return;
}

/* 0x80A0CB10: not read further (by use): calls egbu_c6e0; fields + 96, + 176, + 268, + 1280, + 1512, + 1684, + 1692 */
static void egbu_cb10(GM_CTX) {
    I2_FN(0x80A0CB10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0CB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_SPEED_F);
    R(0) = gm_u32(R(31) + 1684);
    FS(0, F(1) + F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A0CB58u, hle_fn_3_69910);
    }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1512);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = gm_u32(R(31) + 1692);
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(4) = D_80353BA4;
        st16(base, (R(31) + 1280), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0CB94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A0CBB0: not read further (by use): no calls */
static void egbu_cbb0(GM_CTX) {
    R(3) = 1;
}

/* 0x80A0CBC0: (empty; no StateID or vtable here refers to it) (by use) */
static void egbu_noop_cbc0(GM_CTX) {
    return;
}

/* 0x80A0CBD0: not read further (by use): no calls */
static void egbu_cbd0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_0_3F4);
}

/* 0x80A0CBE0: daEnGokubutoBigPileUnder_c::hitCallback_Ice (vtable 0x80AEC564 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void egbu_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A0CBE0u);
    BL(0x80A0CBF0u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x80A0CC10: daEnGokubutoBigPileUnder_c::hitCallback_Fire (vtable 0x80AEC564 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void egbu_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A0CC10u);
    BL(0x80A0CC20u, fn_80097E50);
    R(3) = 0;
}

/* 0x80A0CC40: daEnGokubutoBigPileUnder_c::YoshiDamageCheck (vtable 0x80AEC564 + 0xEC; the slot's name from NSMBW-Decomp's dEn_c) */
static void egbu_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x80A0CC50: daEnGokubutoBigPileUnder_c::EnDamageCheck (vtable 0x80AEC564 + 0xE4; the slot's name from NSMBW-Decomp's dEn_c) */
static void egbu_EnDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x80A0CC60: not read further (by use): no calls */
static void egbu_cc60(GM_CTX) {
    R(3) = 40;
}

/* 0x80A0CC70: not read further (by use): no calls */
static void egbu_cc70(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(0, R(4) + 176);
    LFS(1, F_224);
    LFS(3, R(4) + 180);
    LFS(2, R(4) + 172);
    FS(0, F(1) + F(0));
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 3);
}

/* 0x80A0CCA0: not read further (by use): no calls */
static void egbu_cca0(GM_CTX) {
    R(4) = EGBU_RO_03A0;
    LFS(3, R(4) + 84);
    LFS(2, R(4) + 132);
    LFS(1, R(4) + 104);
    LFS(0, R(4) + 136);
    STFS(R(3) + 356, 3);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A0CCD0: not read further (by use): no calls; fields + 176, + 188 */
static void egbu_ccd0(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_LAST_POS_Y);
    FS(0, F(1) - F(0));
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x80A0CCF0: daEnGokubutoBigPileUnder_c::dtor (vtable 0x80AEC564 + 0x48) */
static void egbu_dtor(GM_CTX) {
    I2_FN(0x80A0CCF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1520;
            BL(0x80A0CD24u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x80A0CD30u, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x80A0CD3Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A0CD48u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A0CD54u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A0CD60u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0CD70u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A0CD90: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void egbu_sinit(GM_CTX) {
    I2_FN(0x80A0CD90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EGBU_PROFILE);
    R(5) = R(29) + 808;
    R(11) = gm_u32(R(29) + 808);
    R(4) = R(29) + 820;
    R(3) = R(29) + 832;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, EGBU_BSS_55C0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 880);
    R(8) = gm_u32(R(29) + 820);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 832);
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
    BL(0x80A0CE10u, hle_fn_3_6A270);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80A0CE20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EGBU_DATA_C8F0);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A10000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 12336;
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
    BL(0x80A0CE8Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 844;
    R(4) = R(29) + 856;
    R(3) = R(29) + 868;
    R(11) = gm_u32(R(29) + 844);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 924);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 856);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 868);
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
    BL(0x80A0CEE8u, hle_fn_3_6A260);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80A0CEF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 12336;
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
    BL(0x80A0CF58u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A0D030: not read further (by use): no calls */
static void egbu_d030(GM_CTX) {
    R(3) = D_80353C64;
}

/* 0x80A0D040: not read further (by use): no calls */
static void egbu_d040(GM_CTX) {
    R(3) = D_80353BE4;
}

/* 0x80A0D330: the profile's build (EN_GOKUBUTO_BIGPILE_UPPER): new daEnGokubutoBigPileUpper_c, its constructor inlined (the vtable 0x80AEC994) */
static void engbu_build(GM_CTX) {
    I2_FN(0x80A0D330u);
    gptr sp = gm_frame_sp;
    R(3) = 1704;
    BL(0x80A0D350u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A0D360u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80305F10;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A0D374u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A0D384u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x80A0D3A4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x80A0D3CCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1520;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x80A0D3E4u, hle___ct__13ActivePhysicsFv);
        R(3) = ENGBU_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A0D410: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4, + 1412, + 1460 (by use) */
static void engbu_createModel_d410(GM_CTX) {
    I2_FN(0x80A0D410u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, ENGBU_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A0D454u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x80A0D46Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(29) + 36;
    BL(0x80A0D47Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0D4A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A0D4A8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 36;
    BL(0x80A0D4B4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1460, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1464;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(30));
    BL(0x80A0D4DCu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1348;
    LFS(1, F_1_4A8);
    R(4) = R(28) + 1464;
    BL(0x80A0D4F0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(28) + 1460);
    R(3) = R(28) + 1464;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0D510u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(0) = rotl32(R(0), 15) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(31) + 1192);
        R(3) = R(28) + 1464;
        R(4) = 0;
        BL(0x80A0D530u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1464;
        LFS(1, F_0_4AC);
        R(4) = 0;
        BL(0x80A0D548u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(28) + 1344;
    R(4) = R(29) + 52;
    BL(0x80A0D554u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1412, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A0D57Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1412);
    R(3) = R(28) + 1416;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A0D59Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, F_0_4AC);
    R(4) = R(28) + 1416;
    BL(0x80A0D5B0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1416;
    LFS(1, F_1_4A8);
    R(4) = 0;
    BL(0x80A0D5C4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 1316;
    BL(0x80A0D5CCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A0D5F0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void engbu_d5f0(GM_CTX) {
    I2_FN(0x80A0D5F0u);
    R(0) = -32768;
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    LFS(1, R(31) + 80);
    R(4) = R(30);
    LFS(0, R(31) + 88);
    R(5) = R(31) + 0;
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = R(3) + 328;
    BL(0x80A0D640u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A0D648u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1520;
    R(5) = R(31) + 36;
    BL(0x80A0D658u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 92);
    R(0) = 3;
    LFS(2, R(31) + 80);
    R(3) = R(30) + 1520;
    LFS(1, R(31) + 96);
    LFS(0, R(31) + 100);
    gm_set_u8(R(30) + 1678, (uint8_t)R(0));
    STFS(R(30) + 1584, 3);
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x80A0D688u, hle_ActivePhysics_AddToList);
}

/* 0x80A0D6A0: daEnGokubutoBigPileUpper_c::preDraw (vtable 0x80AEC994 + 0x30) */
static void engbu_preDraw(GM_CTX) {
    I2_FN(0x80A0D6A0u);
    NV_R(31, R(3));
    BL(0x80A0D6B8u, hle_beforeDraw__5dEn_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, F_80_4C0);
    LFS(3, R(4) + 56);
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(3) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(4) + 64);
        FS(0, F(3) + F(0));
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A0D720: not read further (by use): calls startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib */
static void engbu_d720(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 12;
    R(3) = gm_u32(R(3) - 24568);
    R(5) = 5;
    R(6) = 0;
    R(7) = 0;
    startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60(ctx, base); return;
}

/* 0x80A0D740: not read further (by use): calls fn_800B30C0; fields + 172 */
static void engbu_d740(GM_CTX) {
    I2_FN(0x80A0D740u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A0D758u, fn_800B30C0);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(3, F_96_4C4);
    LFS(2, R(31) + AC_POS_X);
    LFS(4, F_0_4AC);
    FS(0, F(3) + F(2));
    if (wm_fge(GM_PASS, 1, 0)) {
        FS(4, F(1) - F(0));
        NV_R(31, gm_u32(sp + 12));
        FU(1) = FU(4);
        return;
    }
    FS(0, F(2) - F(3));
    if (wm_fle(GM_PASS, 1, 0)) {
        FS(4, F(0) - F(1));
    }
    NV_R(31, gm_u32(sp + 12));
    FU(1) = FU(4);
}

/* 0x80A0D7B0: not read further (by use): calls getDispCenterY__8dGameComFv; fields + 172, + 176, + 180 */
static void engbu_d7b0(GM_CTX) {
    I2_FN(0x80A0D7B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A0D7C8u, getDispCenterY__8dGameComFv_800B30E0);
    LFS(3, R(31) + AC_POS_Y);
    R(3) = 0x80AD0000u;
    LFS(4, R(31) + AC_POS_Z);
    FS(1, F(1) - F(3));
    LFS(0, F_0_4AC);
    LFS(2, R(31) + AC_POS_X);
    STFS(sp + 8, 2);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
}

/* 0x80A0D810: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, engbu_d7b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, engbu_d740; fields + 4, + 180 */
static void engbu_d810(GM_CTX) {
    I2_FN(0x80A0D810u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0D840u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0D848u, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + AC_POS_Z);
        STFS(sp + 44, 0);
        BL(0x80A0D85Cu, hle_fn_3_6A9E0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0D88Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 740;
        R(7) = 0;
        BL(0x80A0D8A4u, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0D8B4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0D8C8u, hle_fn_3_6A970);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0D904u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 735;
        R(7) = 0;
        BL(0x80A0D91Cu, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0D940: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, engbu_d7b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0, engbu_d740; fields + 0, + 4, + 180 */
static void engbu_d940(GM_CTX) {
    I2_FN(0x80A0D940u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0D974u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0D97Cu, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + 180);
        STFS(sp + 44, 0);
        BL(0x80A0D990u, hle_fn_3_6A9E0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 52));
        BL(0x80A0D9C4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 16;
        R(7) = (int16_t)R(29);
        R(4) = 741;
        R(8) = 0;
        BL(0x80A0D9E0u, fn_801995A0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0D9F0u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0DA04u, hle_fn_3_6A970);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 52));
    R(0) = (int16_t)R(29);
    if (CMPS(R(0), 600) < 0) {
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(30) + 0));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = sp + 24;
        BL(0x80A0DA44u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(7) = (int16_t)R(29);
        R(4) = 736;
        R(8) = 0;
        BL(0x80A0DA60u, fn_801995A0);
    }
}

/* 0x80A0DA80: not read further (by use): calls engbu_d7b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, engbu_d740; fields + 4, + 172, + 176, + 180 */
static void engbu_da80(GM_CTX) {
    I2_FN(0x80A0DA80u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENGBU_RO_0458);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 172);
        STFS(sp + 36, 0);
        STFS(sp + 40, 1);
        STFS(sp + 44, 2);
        BL(0x80A0DAC4u, hle_fn_3_6A9E0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0DAF4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 742;
        R(7) = 0;
        BL(0x80A0DB0Cu, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(2, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x80A0DB2Cu, hle_fn_3_6A970);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0DB68u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 737;
        R(7) = 0;
        BL(0x80A0DB80u, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0DBA0: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, engbu_d7b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0, engbu_d740; fields + 0, + 4, + 180 */
static void engbu_dba0(GM_CTX) {
    I2_FN(0x80A0DBA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0DBD4u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0DBDCu, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + 180);
        STFS(sp + 44, 0);
        BL(0x80A0DBF0u, hle_fn_3_6A9E0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 52));
        BL(0x80A0DC24u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 16;
        R(7) = (int16_t)R(29);
        R(4) = 743;
        R(8) = 0;
        BL(0x80A0DC40u, fn_801995A0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0DC50u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0DC64u, hle_fn_3_6A970);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 52));
    R(0) = (int16_t)R(29);
    if (CMPS(R(0), 600) < 0) {
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(30) + 0));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = sp + 24;
        BL(0x80A0DCA4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(7) = (int16_t)R(29);
        R(4) = 738;
        R(8) = 0;
        BL(0x80A0DCC0u, fn_801995A0);
    }
}

/* 0x80A0DCE0: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, engbu_d7b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer, engbu_d740; fields + 4, + 180 */
static void engbu_dce0(GM_CTX) {
    I2_FN(0x80A0DCE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80A0DD10u, fn_800B30C0);
        STFS(sp + 36, 1);
        BL(0x80A0DD18u, getDispCenterY__8dGameComFv_800B30E0);
        STFS(sp + 40, 1);
        R(3) = R(30);
        LFS(0, R(30) + AC_POS_Z);
        STFS(sp + 44, 0);
        BL(0x80A0DD2Cu, hle_fn_3_6A9E0);
        LFS(2, R(31) + 116);
        R(4) = 0x80430000u;
        LFS(0, R(31) + 112);
        R(3) = sp + 16;
        FS(1, F(1) / F(2));
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 52));
        BL(0x80A0DD5Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(6) = (int16_t)R(30);
        R(4) = 744;
        R(7) = 0;
        BL(0x80A0DD74u, YetAnotherSoundPlayer_80198FC0);
        return;
    }
    LFS(0, R(3) + 172);
    STFS(sp + 24, 0);
    BL(0x80A0DD84u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 28, 1);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(sp + 32, 0);
    BL(0x80A0DD98u, hle_fn_3_6A970);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 112);
    FS(1, F(1) / F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 52));
    R(0) = (int16_t)R(30);
    if (CMPS(R(0), 600) < 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x80A0DDD4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(6) = (int16_t)R(30);
        R(4) = 739;
        R(7) = 0;
        BL(0x80A0DDECu, YetAnotherSoundPlayer_80198FC0);
    }
}

/* 0x80A0DE10: (empty; no StateID or vtable here refers to it) (by use) */
static void engbu_noop_de10(GM_CTX) {
    return;
}

/* 0x80A0DE20: not read further (by use): calls engbu_d810; fields + 1684 */
static void engbu_de20(GM_CTX) {
    I2_FN(0x80A0DE20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1684);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A0DE44u, hle_fn_3_6AA40);
    }
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0_4AC);
    STFS(R(31) + AC_SPEED_F, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A0DE70: (empty; no StateID or vtable here refers to it) (by use) */
static void engbu_noop_de70(GM_CTX) {
    return;
}

/* 0x80A0DE80: not read further (by use): calls engbu_d940; fields + 96, + 176, + 268, + 864, + 1280, + 1512, + 1684, + 1688 */
static void engbu_de80(GM_CTX) {
    I2_FN(0x80A0DE80u);
    NV_R(31, ENGBU_RO_0458);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(3) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = 3;
            gm_set_u32(R(3) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 692);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0DF40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, R(30) + AC_SPEED_F);
            R(0) = gm_u32(R(30) + 1684);
            FS(0, F(1) + F(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(30) + AC_POS_Y, 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A0DF64u, hle_fn_3_6AB70);
            }
            LFS(1, R(31) + 116);
            LFS(0, R(30) + 1512);
            LFS(2, R(30) + AC_POS_Y);
            FS(0, F(1) + F(0));
            if (wm_fge(GM_PASS, 2, 0)) {
                R(0) = gm_u32(R(30) + 1688);
                STFS(R(30) + AC_POS_Y, 0);
                R(3) = R(30);
                R(4) = D_80353C24;
                st16(base, (R(30) + 1280), R(0));
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A0DFA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0DED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_SPEED_F);
    LFS(1, R(31) + 124);
    LFS(0, R(30) + 1512);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    STFS(R(30) + AC_POS_Y, 2);
    if (!wm_fge(GM_PASS, 2, 1)) {
        return;
    }
    LFS(0, R(31) + 84);
    R(3) = 60;
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    STFS(R(30) + AC_SPEED_F, 0);
    STFS(R(30) + AC_POS_Y, 1);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A0DFC0: not read further (by use): no calls */
static void engbu_dfc0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_4AC);
    STFS(R(3) + AC_SPEED_F, 0);
}

/* 0x80A0DFD0: (empty; no StateID or vtable here refers to it) (by use) */
static void engbu_noop_dfd0(GM_CTX) {
    return;
}

/* 0x80A0DFE0: not read further (by use): calls engbu_dba0; fields + 96, + 176, + 268, + 1280, + 1512, + 1684, + 1692 */
static void engbu_dfe0(GM_CTX) {
    I2_FN(0x80A0DFE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0E004u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_SPEED_F);
    R(0) = gm_u32(R(31) + 1684);
    FS(0, F(1) - F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A0E028u, hle_fn_3_6ADD0);
    }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1512);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = gm_u32(R(31) + 1692);
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(4) = D_80353BA4;
        st16(base, (R(31) + 1280), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0E064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A0E080: not read further (by use): no calls */
static void engbu_e080(GM_CTX) {
    R(3) = 40;
}

/* 0x80A0E090: not read further (by use): no calls */
static void engbu_e090(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, R(4) + 176);
    LFS(0, F_224_4D8);
    LFS(3, R(4) + 180);
    LFS(2, R(4) + 172);
    FS(0, F(1) - F(0));
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 3);
}

/* 0x80A0E0C0: not read further (by use): no calls */
static void engbu_e0c0(GM_CTX) {
    R(4) = ENGBU_RO_0458;
    LFS(3, R(4) + 84);
    LFS(2, R(4) + 132);
    LFS(1, R(4) + 104);
    LFS(0, R(4) + 136);
    STFS(R(3) + 356, 3);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A0E0F0: not read further (by use): no calls; fields + 176, + 188 */
static void engbu_e0f0(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_LAST_POS_Y);
    FS(1, F(1) - F(0));
}

/* 0x80A0E100: daEnGokubutoBigPileUpper_c::dtor (vtable 0x80AEC994 + 0x48) */
static void engbu_dtor(GM_CTX) {
    I2_FN(0x80A0E100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1520;
            BL(0x80A0E134u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x80A0E140u, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x80A0E14Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A0E158u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A0E164u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A0E170u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0E180u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A0E1A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void engbu_sinit(GM_CTX) {
    I2_FN(0x80A0E1A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENGBU_PROFILE);
    R(5) = R(29) + 808;
    R(11) = gm_u32(R(29) + 808);
    R(4) = R(29) + 820;
    R(3) = R(29) + 832;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, ENGBU_BSS_5640);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 880);
    R(8) = gm_u32(R(29) + 820);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 832);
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
    BL(0x80A0E220u, hle_fn_3_6B680);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80A0E230u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, ENGBU_DATA_CD20);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A10000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 7200;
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
    BL(0x80A0E29Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 844;
    R(4) = R(29) + 856;
    R(3) = R(29) + 868;
    R(11) = gm_u32(R(29) + 844);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 924);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 856);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 868);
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
    BL(0x80A0E2F8u, hle_fn_3_6B670);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80A0E308u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 7200;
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
    BL(0x80A0E368u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A0E440: not read further (by use): no calls */
static void engbu_e440(GM_CTX) {
    R(3) = D_80353C64;
}

/* 0x80A0E450: not read further (by use): no calls */
static void engbu_e450(GM_CTX) {
    R(3) = D_80353BE4;
}

/* 0x80A0E740: the profile's build (EN_GREENCOIN): new daEnGreenCoin_c, its constructor inlined (the vtable 0x80AECDF0) */
static void eng_build(GM_CTX) {
    I2_FN(0x80A0E740u);
    gptr sp = gm_frame_sp;
    R(3) = 1584;
    BL(0x80A0E764u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A0E774u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENG_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A0E788u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A0E798u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A0E7A4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ENG_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(31));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A0E7CCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1524;
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(31));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80A0E7F0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1512, R(3));
        gm_set_u32(R(29) + 1552, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A0E830: daEnGreenCoin_c::create (vtable 0x80AECDF0 + 0x8) */
static void eng_create(GM_CTX) {
    I2_FN(0x80A0E830u);
    R(4) = 0x80430000u;
    NV_R(31, ENG_RO_0510);
    NV_R(30, R(3));
    R(0) = gm_u8(D_80429D28);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 60);
        STFS(R(3) + 180, 0);
        skip_11 = 1;
    }
    if (!skip_11) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 24) & 0xFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 64);
            STFS(R(3) + 180, 0);
            skip_11 = 1;
        }
        if (!skip_11) {
            LFS(0, R(31) + 68);
            STFS(R(3) + 180, 0);
        }
    }
    R(0) = gm_u8(R(3) + 910);
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 910, (uint8_t)R(0));
    R(3) = R(30);
    BL(0x80A0E8A0u, hle_fn_3_6BFF0);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 24;
    BL(0x80A0E8B0u, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    R(3) = R(30) + 328;
    BL(0x80A0E8C0u, hle_ActivePhysics_AddToList);
    R(5) = R(31) + 8;
    LFS(2, R(31) + 72);
    LFS(1, R(31) + 76);
    R(6) = 2;
    LFS(0, R(31) + 80);
    R(0) = 0;
    LFS(5, R(5) + 4);
    LFS(6, R(31) + 8);
    R(3) = R(30);
    LFS(3, R(5) + 12);
    R(4) = ENG_SID_WAIT;
    LFS(4, R(5) + 8);
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    gm_set_u8(R(30) + 877, (uint8_t)R(6));
    gm_set_u8(R(30) + AC_VISIBLE, (uint8_t)R(0));
    STFS(R(30) + 800, 6);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 4);
    STFS(R(30) + 796, 3);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0E934u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u8(R(30) + 1570, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80A0E960: daEnGreenCoin_c::execute (vtable 0x80AECDF0 + 0x20) */
static void eng_execute(GM_CTX) {
    I2_FN(0x80A0E960u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A0E988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A0E994u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A0E9B0: daEnGreenCoin_c::draw (vtable 0x80AECDF0 + 0x2C) */
static void eng_draw(GM_CTX) {
    I2_FN(0x80A0E9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + AC_VISIBLE);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A0E9D4u, hle_fn_3_6BC40);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0E9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A0EA00: daEnGreenCoin_c::doDelete (vtable 0x80AECDF0 + 0x14) */
static void eng_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A0EA10: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void eng_calcModel_ea10(GM_CTX) {
    I2_FN(0x80A0EA10u);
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
    BL(0x80A0EA64u, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 44);
    LFS(2, F_8_560);
    R(3) = R(31) + 124;
    LFS(3, sp + 48);
    FS(2, F(2) + F(0));
    LFS(1, sp + 40);
    BL(0x80A0EA84u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A0EA98u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A0EAACu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A0EAC0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A0EACCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A0EAF0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A0EAFCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A0EB10: not read further (by use): no calls; fields + 4 */
static void eng_eb10(GM_CTX) {
    I2_FN(0x80A0EB10u);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(4) + 96);
    NV_R(31, gm_u32(R(3) + 4));
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0EB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(31) + 1570, (uint8_t)R(0));
}

/* 0x80A0EB70: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, fn_800B34D0, Delete__7fBase_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, allEnemyDeath__11dActorMng_cFi ..; fields + 172, + 176, + 180, + 1568, + 1570 (by use) */
static void eng_effect_eb70(GM_CTX) {
    I2_FN(0x80A0EB70u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENG_RO_0510);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1570);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(29, 0x80430000u);
    LFS(0, R(31) + 120);
    R(10) = gm_u32(ENEMYMNG_P);
    R(8) = 0x80AF0000u;
    R(5) = sp + 56;
    R(4) = 0;
    R(9) = gm_u32(R(10) + 308);
    R(6) = 0;
    R(7) = 0;
    R(0) = R(9) + 1;
    gm_set_u32(R(10) + 308, R(0));
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(3) = R(8) - 12908;
    STFS(sp + 56, 1);
    STFS(sp + 60, 2);
    STFS(sp + 64, 0);
    BL(0x80A0EBECu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = gm_u32(R(29) - 24816);
    R(0) = gm_u32(R(3) + 308);
    st16(base, (R(30) + 1568), R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x8u) >= 0) {
        R(0) = 8;
        st16(base, (R(30) + 1568), R(0));
    }
    LFS(2, R(30) + AC_POS_Y);
    R(4) = R(31) + 88;
    LFS(0, R(31) + 124);
    R(3) = sp + 44;
    LFS(1, R(30) + AC_POS_Z);
    LFS(3, R(30) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 44, 3);
    STFS(sp + 52, 1);
    STFS(sp + 48, 0);
    R(6) = ld16(base, (R(30) + 1568));
    R(5) = gm_u8(R(30) + 1570);
    R(0) = R(6) - 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (int8_t)R(5);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A0EC50u, fn_800B34D0);
    R(3) = R(30);
    BL(0x80A0EC58u, hle_Delete__7fBase_cFv);
    R(0) = ld16(base, (R(30) + 1568));
    if (CMPU(R(0), 0x8u) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 24;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A0EC78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = sp + 24;
        R(4) = 588;
        R(6) = 0;
        BL(0x80A0EC8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(5) = 0x80430000u;
        R(0) = 1;
        R(3) = gm_u32(ACTORMNG_P);
        R(4) = 2;
        gm_set_u32(R(3) + 36, R(0));
        R(3) = gm_u32(ACTORMNG_P);
        BL(0x80A0ECA8u, allEnemyDeath__11dActorMng_cFi_80066A40);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        }
        R(3) = 0x80430000u;
        R(5) = 0x80430000u;
        R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = sp + 16;
        LFS(0, R(31) + 76);
        R(4) = sp + 32;
        LFS(1, R(6) + 72);
        STFS(sp + 32, 1);
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        LFS(1, R(6) + 76);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x80A0ECE4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = sp + 16;
        R(4) = 421;
        R(6) = 0;
        BL(0x80A0ECF8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = 1;
        return;
    }
    R(12) = 0x80B10000u;
    R(0) = gm_u8(ENG_BSS_575C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = 0x80B10000u;
        R(11) = 581;
        R(8) = R(10) + 22336;
        R(9) = 582;
        R(7) = 583;
        R(6) = 584;
        R(5) = 585;
        R(4) = 586;
        R(3) = 587;
        R(0) = 1;
        gm_set_u32(ENG_BSS_5740, R(11));
        gm_set_u32(R(8) + 4, R(9));
        gm_set_u32(R(8) + 8, R(7));
        gm_set_u32(R(8) + 12, R(6));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u32(R(8) + 20, R(4));
        gm_set_u32(R(8) + 24, R(3));
        gm_set_u8(R(12) + 22364, (uint8_t)R(0));
    }
    R(6) = ld16(base, (R(30) + 1568));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    R(0) = R(6) - 1;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(5) = ENG_BSS_5740;
    R(4) = R(30) + AC_POS_X;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(29, gm_u32(R(5) + R(0)));
    BL(0x80A0ED80u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(4) = R(29);
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A0ED94u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 1;
}

/* 0x80A0EDC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void eng_createModel_edc0(GM_CTX) {
    I2_FN(0x80A0EDC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(28, ENG_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80A0EDFCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 32;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 64;
    R(3) = R(3) + 4;
    BL(0x80A0EE14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1344, R(3));
    R(3) = R(27) + 1344;
    R(4) = R(28) + 64;
    BL(0x80A0EE24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1348;
    R(4) = sp + 32;
    R(5) = R(27) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0EE48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1348;
    BL(0x80A0EE50u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 80;
    BL(0x80A0EE5Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1412;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(29));
    R(5) = sp + 24;
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80A0EE80u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 40, R(30));
    R(3) = R(27) + 1412;
    R(4) = R(27) + 1348;
    R(5) = sp + 40;
    R(6) = 0;
    BL(0x80A0EE98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80AD0000u);
    R(3) = R(27) + 1348;
    LFS(1, F_1_558);
    R(4) = R(27) + 1412;
    BL(0x80A0EEACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 80;
    BL(0x80A0EEB8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1468;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(27) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A0EEE0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(31));
    R(3) = R(27) + 1468;
    R(4) = R(27) + 1348;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A0EEFCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1348);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0EF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 1368);
    R(3) = R(27) + 1468;
    R(4) = 0;
    BL(0x80A0EF24u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 80;
    BL(0x80A0EF30u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1512;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(29));
    R(6) = R(27) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A0EF54u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(27) + 1348);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1512;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0EF6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 1512;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A0EF7Cu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    LFS(1, R(30) + 1368);
    R(3) = R(27) + 1512;
    R(4) = 0;
    BL(0x80A0EF8Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(27) + 1316;
    BL(0x80A0EF94u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80A0EFB0: daEnGreenCoin_c::initializeState_Wait (its StateID's, sinit) */
static void eng_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80A0EFC0: daEnGreenCoin_c::finalizeState_Wait (its StateID's, sinit) */
static void eng_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A0EFD0: daEnGreenCoin_c::executeState_Wait (its StateID's, sinit) */
static void eng_executeState_Wait(GM_CTX) {
    I2_FN(0x80A0EFD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1576);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 176);
        LFS(0, F_8_560);
        R(6) = 0x80AD0000u;
        LFS(2, R(3) + 172);
        R(4) = 0x80AF0000u;
        FS(1, F(1) + F(0));
        LFS(0, F_5500);
        R(3) = R(4) - 12832;
        STFS(sp + 16, 2);
        R(5) = sp + 16;
        R(4) = 0;
        STFS(sp + 20, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 24, 0);
        BL(0x80A0F038u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 16;
        BL(0x80A0F04Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 580;
        R(6) = 0;
        BL(0x80A0F060u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(0) = 1;
        gm_set_u8(R(30) + AC_VISIBLE, (uint8_t)R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = ENG_SID_MOVE;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0F084u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A0F0A0: daEnGreenCoin_c::initializeState_Move (its StateID's, sinit) */
static void eng_initializeState_Move(GM_CTX) {
    return;
}

/* 0x80A0F0B0: daEnGreenCoin_c::finalizeState_Move (its StateID's, sinit) */
static void eng_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A0F0C0: daEnGreenCoin_c::executeState_Move (its StateID's, sinit) */
static void eng_executeState_Move(GM_CTX) {
    I2_FN(0x80A0F0C0u);
    NV_R(31, R(3));
    BL(0x80A0F0D8u, hle_fn_3_6BDA0);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0F0FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1468);
        R(3) = R(31) + 1468;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0F110u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1512);
        R(3) = R(31) + 1512;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0F124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A0F140: daEnGreenCoin_c::dtor (vtable 0x80AECDF0 + 0x48) */
static void eng_dtor(GM_CTX) {
    I2_FN(0x80A0F140u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1512;
        BL(0x80A0F170u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1468;
        R(4) = -1;
        BL(0x80A0F17Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A0F18Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A0F198u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A0F1A4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A0F1B0u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0F1C0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A0F1E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eng_sinit(GM_CTX) {
    I2_FN(0x80A0F1E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENG_PROFILE);
    R(3) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 768));
    R(6) = R(29) + 780;
    R(5) = R(29) + 792;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENG_BSS_56C0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 840;
    R(10) = gm_u32(R(29) + 780);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 792);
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
    BL(0x80A0F264u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ENG_DATA_D110);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A10000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 3168;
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
    BL(0x80A0F2CCu, __register_global_object_809A2E40);
    R(3) = R(29) + 804;
    R(6) = R(29) + 816;
    R(5) = R(29) + 828;
    NV_R(27, gm_u32(R(29) + 804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 828);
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
    BL(0x80A0F32Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 3168;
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
    BL(0x80A0F388u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A0F520: the profile's build (EN_GURA_ROCK): new daEnGuraRock_c, its constructor inlined (the vtable 0x80AED190) */
static void egr_build(GM_CTX) {
    I2_FN(0x80A0F520u);
    R(3) = 1160;
    BL(0x80A0F538u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A0F548u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 980;
        R(4) = EGR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80A0F55Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1008, R(0));
        R(3) = R(31) + 1012;
        BL(0x80A0F56Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1024;
        BL(0x80A0F574u, hle_fn_8016A2F0);
        R(3) = R(31) + 1036;
        BL(0x80A0F57Cu, hle___ct__18StandOnTopColliderFv);
    }
    R(3) = R(31);
}

/* 0x80A0F5A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void egr_createModel_f5a0(GM_CTX) {
    I2_FN(0x80A0F5A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EGR_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A0F5DCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x80A0F5F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) + 36;
    BL(0x80A0F604u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 12;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0F624u, hle_fn_8016A3A0);
    R(3) = R(30) + 1012;
    BL(0x80A0F62Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 52;
    BL(0x80A0F638u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1024;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A0F658u, hle_fn_8016A3A0);
    R(3) = R(30) + 1024;
    BL(0x80A0F660u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 980;
    BL(0x80A0F668u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A0F680: not read further (by use): calls fn_8013AAA0; fields + 172, + 1052 */
static void egr_f680(GM_CTX) {
    I2_FN(0x80A0F680u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(31, F_4096_5E4);
    NV_R(30, 0);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 1052));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(29) + 4));
        R(0) = gm_u8(R(31) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0F6E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) < 0) {
                R(3) = R(31);
                BL(0x80A0F6F8u, hle_fn_8013AAA0);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(28) + AC_POS_X);
                    LFS(0, R(31) + 172);
                    FS(0, F(1) - F(0));
                    FS(0, F(31) * F(0));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 12);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFu) != 0; R(0) = (v_ >> 13); }
                    NV_R(30, R(30) + R(0));
                }
            }
        }
        NV_R(29, gm_u32(R(29) + 12));
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x80A0F760: not read further (by use): no calls; fields + 256, + 260, + 1134 */
static void egr_f760(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    if (CMPS(R(4), 0) < 0) {
        R(0) = (uint32_t)-(int32_t)R(4);
        R(4) = (int16_t)R(0);
    }
    R(0) = (int16_t)ld16(base, (R(3) + 1134));
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(4) = (v_ >> 2); }
    R(4) = R(4) + R(0);
    st16(base, (R(3) + 256), R(4));
}

/* 0x80A0F790: not read further (by use): calls checkWater__5dBc_cFffUcPf; fields + 96, + 172, + 176, + 260, + 911, + 1157 */
static void egr_f790(GM_CTX) {
    I2_FN(0x80A0F790u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, EGR_RO_05B8);
    LFS(0, R(31) + 48);
    NV_R(29, R(3));
    STFS(sp + 8, 0);
    LFS(0, R(31) + 52);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(3) + 911);
    BL(0x80A0F7D8u, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1157);
        NV_R(30, 1);
        if (CMPS(R(0), 0) == 0) {
            R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
            R(0) = 0x43300000u;
            gm_set_u32(sp + 24, R(0));
            R(3) = R(29);
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = (R(31) + 72); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            R(4) = sp + 12;
            LFS(1, R(31) + 60);
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            LFS(3, R(31) + 56);
            FS(4, F(0) - F(2));
            LFS(2, R(29) + AC_POS_X);
            LFS(0, R(31) + 64);
            LFS(5, sp + 8);
            FS(4, F(4) / F(1));
            STFS(sp + 20, 0);
            LFS(1, R(31) + 68);
            STFS(sp + 16, 5);
            FS(0, F(3) * F(4));
            FS(0, F(2) + F(0));
            STFS(sp + 12, 0);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 204);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A0F85Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = (uint32_t)-(int32_t)R(30);
    R(0) = R(0) | R(30);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(29) + 1157, (uint8_t)R(0));
}

/* 0x80A0F890: daEnGuraRock_c::create (vtable 0x80AED190 + 0x8) */
static void egr_create(GM_CTX) {
    I2_FN(0x80A0F890u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGR_RO_05B8);
    NV_R(30, R(3));
    BL(0x80A0F8B4u, hle_fn_3_6C7D0);
    LFS(3, R(31) + 48);
    R(8) = 0;
    LFS(2, R(31) + 80);
    R(0) = 128;
    LFS(1, R(31) + 84);
    R(3) = R(30) + 1132;
    LFS(0, R(31) + 88);
    R(4) = 64;
    st16(base, (R(30) + AC_ANGLE_Z), R(8));
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    STFS(R(30) + AC_POS_Z, 3);
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x80A0F90Cu, hle_fn_800DF860);
    R(3) = R(30);
    BL(0x80A0F914u, hle_fn_3_6C990);
    LFS(1, R(31) + 48);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    R(4) = R(30);
    FU(2) = FU(1);
    gm_set_u8(R(30) + 1110, (uint8_t)R(0));
    LFS(3, R(31) + 92);
    R(3) = R(30) + 1036;
    LFS(4, R(31) + 96);
    R(5) = 0;
    LFS(5, R(31) + 100);
    R(6) = 1;
    R(7) = 0;
    BL(0x80A0F94Cu, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(3) = R(30) + 1036;
    BL(0x80A0F954u, hle_addToList__13BasicColliderFv);
    LFS(2, R(30) + AC_POS_Y);
    R(4) = R(31) + 24;
    LFS(1, R(31) + 84);
    R(3) = R(30) + 124;
    LFS(0, R(31) + 48);
    FS(1, F(2) - F(1));
    LFS(3, R(31) + 24);
    LFS(4, R(4) + 4);
    STFS(R(30) + 1152, 1);
    LFS(1, R(30) + AC_POS_X);
    STFS(R(30) + AC_SPEED_MAX_Y, 3);
    LFS(2, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    LFS(3, R(30) + AC_POS_Z);
    STFS(R(30) + 252, 0);
    STFS(R(30) + AC_ACCEL_Y, 4);
    BL(0x80A0F998u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 1024;
    R(4) = R(30) + 124;
    BL(0x80A0F9A4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1024;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A0F9B0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1024;
    R(4) = 0;
    BL(0x80A0F9BCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = EGR_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0F9D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A0FA00: daEnGuraRock_c::execute (vtable 0x80AED190 + 0x20) */
static void egr_execute(GM_CTX) {
    I2_FN(0x80A0FA00u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A0FA1Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(5) = 16;
    R(3) = 256;
    R(4) = 1;
    R(0) = 32;
    st16(base, (R(31) + 1146), R(3));
    R(3) = R(31) + 916;
    st16(base, (R(31) + 1136), R(5));
    st16(base, (R(31) + 1138), R(4));
    st16(base, (R(31) + 1142), R(0));
    st16(base, (R(31) + 1144), R(5));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0FA64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1156);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1146));
        st16(base, (R(31) + 1132), R(0));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 1156, (uint8_t)R(0));
    R(3) = R(31) + 1132;
    BL(0x80A0FA88u, hle_fn_800DF890);
    R(3) = R(31);
    BL(0x80A0FA90u, hle_fn_3_6C990);
    R(3) = R(31);
    BL(0x80A0FA98u, hle_fn_3_6C9C0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1036;
    st16(base, (R(31) + 1100), R(0));
    R(12) = gm_u32(R(31) + 1036);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0FAB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A0FAD0: daEnGuraRock_c::draw (vtable 0x80AED190 + 0x2C) */
static void egr_draw(GM_CTX) {
    I2_FN(0x80A0FAD0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 16;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 16, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 18, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 24;
    st16(base, sp + 20, R(0));
    BL(0x80A0FB24u, hle_fn_80064AF0);
    LFS(3, sp + 32);
    R(3) = R(31) + 124;
    LFS(2, sp + 28);
    LFS(1, sp + 24);
    BL(0x80A0FB38u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A0FB4Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A0FB60u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 124;
    BL(0x80A0FB6Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80A0FB78u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1012);
    R(3) = R(31) + 1012;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0FB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1024;
    R(4) = 2;
    R(5) = 1;
    BL(0x80A0FB9Cu, hle_fn_8016A0F0);
    R(12) = gm_u32(R(31) + 1024);
    R(3) = R(31) + 1024;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0FBB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80A0FBD0: daEnGuraRock_c::doDelete (vtable 0x80AED190 + 0x14) */
static void egr_doDelete(GM_CTX) {
    I2_FN(0x80A0FBD0u);
    R(3) = R(3) + 1036;
    BL(0x80A0FBE4u, hle_fn_800DAED0);
    R(3) = 1;
}

/* 0x80A0FC00: daEnGuraRock_c::initializeState_Wait (its StateID's, sinit) */
static void egr_initializeState_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1158, (uint8_t)R(0));
}

/* 0x80A0FC10: daEnGuraRock_c::finalizeState_Wait (its StateID's, sinit) */
static void egr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A0FC20: daEnGuraRock_c::executeState_Wait (its StateID's, sinit) */
static void egr_executeState_Wait(GM_CTX) {
    I2_FN(0x80A0FC20u);
    NV_R(29, R(3));
    NV_R(31, (int16_t)ld16(base, (R(3) + AC_ANGLE_Z)));
    BL(0x80A0FC44u, hle_fn_3_6C8B0);
    if (CMPS(R(3), -64) < 0) {
        R(3) = -64;
    } else {
        if (CMPS(R(3), 64) > 0) {
            R(3) = 64;
        }
    }
    NV_R(30, gm_u8(R(29) + 1158));
    NV_R(30, (int8_t)R(30));
    NV_R(30, R(30) + R(3));
    if (CMPS(R(30), -96) < 0) {
        NV_R(30, -96);
    } else {
        if (CMPS(R(30), 96) > 0) {
            NV_R(30, 96);
        }
    }
    R(0) = (int16_t)R(30);
    NV_R(31, R(31) + R(0));
    R(0) = (int16_t)R(31);
    if (CMPS(R(0), -10752) <= 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        NV_R(31, -10752);
        R(12) = gm_u32(R(12) + 24);
        R(4) = EGR_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0FCBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        st16(base, (R(29) + AC_ANGLE_Z), R(31));
        gm_set_u8(R(29) + 1158, (uint8_t)R(30));
        return;
    }
    if (CMPS(R(0), 10752) >= 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        NV_R(31, 10752);
        R(12) = gm_u32(R(12) + 24);
        R(4) = EGR_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0FCE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    st16(base, (R(29) + AC_ANGLE_Z), R(31));
    gm_set_u8(R(29) + 1158, (uint8_t)R(30));
}

/* 0x80A0FD10: daEnGuraRock_c::initializeState_Fall (its StateID's, sinit) */
static void egr_initializeState_Fall(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_5E8);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A0FD20: daEnGuraRock_c::finalizeState_Fall (its StateID's, sinit) */
static void egr_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80A0FD30: daEnGuraRock_c::executeState_Fall (its StateID's, sinit) */
static void egr_executeState_Fall(GM_CTX) {
    I2_FN(0x80A0FD30u);
    NV_R(31, R(3));
    BL(0x80A0FD48u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A0FD50u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1152);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EGR_SID_STILL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0FD80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A0FDA0: daEnGuraRock_c::initializeState_Still (its StateID's, sinit) */
static void egr_initializeState_Still(GM_CTX) {
    LFS(0, R(3) + 1152);
    STFS(R(3) + AC_POS_Y, 0);
    R(3) = R(3) + 1036;
    hle_fn_800DAED0(ctx, base); return;
}

/* 0x80A0FDB0: daEnGuraRock_c::finalizeState_Still (its StateID's, sinit) */
static void egr_finalizeState_Still(GM_CTX) {
    return;
}

/* 0x80A0FDC0: daEnGuraRock_c::executeState_Still (its StateID's, sinit) */
static void egr_executeState_Still(GM_CTX) {
    return;
}

/* 0x80A0FDD0: daEnGuraRock_c::dtor (vtable 0x80AED190 + 0x48) */
static void egr_dtor(GM_CTX) {
    I2_FN(0x80A0FDD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x40Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A0FE04u, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30) + 1024;
        R(4) = -1;
        BL(0x80A0FE10u, hle_fn_8016A340);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x80A0FE1Cu, hle_fn_8016A340);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x80A0FE28u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A0FE34u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A0FE44u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A0FE60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void egr_sinit(GM_CTX) {
    I2_FN(0x80A0FE60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, EGR_PROFILE);
    R(3) = R(29) + 296;
    NV_R(27, gm_u32(R(29) + 296));
    R(6) = R(29) + 308;
    R(5) = R(29) + 320;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EGR_BSS_5760);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 404;
    R(10) = gm_u32(R(29) + 308);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 320);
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
    BL(0x80A0FEE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, EGR_DATA_D33C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A10000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 224;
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
    BL(0x80A0FF4Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 332;
    R(6) = R(29) + 344;
    R(5) = R(29) + 356;
    NV_R(27, gm_u32(R(29) + 332));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 436;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 344);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 356);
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
    BL(0x80A0FFACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 224;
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
    BL(0x80A10008u, __register_global_object_809A2E40);
    R(3) = R(29) + 368;
    R(6) = R(29) + 380;
    R(5) = R(29) + 392;
    NV_R(27, gm_u32(R(29) + 368));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 380);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 392);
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
    BL(0x80A10068u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 224;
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
    BL(0x80A100C4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x80A10260: the profile's build (EN_GURA_YUKA): new daEnGuraYuka_c, its constructor inlined (the vtable 0x80AED3C8) */
static void egy_build(GM_CTX) {
    I2_FN(0x80A10260u);
    R(3) = 1184;
    BL(0x80A10278u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A10288u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 980;
        R(4) = EGY_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80A1029Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1008, R(0));
        R(3) = R(31) + 1012;
        BL(0x80A102ACu, hle_fn_8016A2F0);
        R(3) = R(31) + 1024;
        BL(0x80A102B4u, hle_fn_8016A2F0);
        R(3) = R(31) + 1036;
        BL(0x80A102BCu, hle___ct__18StandOnTopColliderFv);
    }
    R(3) = R(31);
}

/* 0x80A102E0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void egy_createModel_2e0(GM_CTX) {
    I2_FN(0x80A102E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EGY_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A1031Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x80A10334u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) + 56;
    BL(0x80A10344u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A10364u, hle_fn_8016A3A0);
    R(3) = R(30) + 1012;
    BL(0x80A1036Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 72;
    BL(0x80A10378u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1024;
    R(4) = sp + 12;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A10398u, hle_fn_8016A3A0);
    R(3) = R(30) + 1024;
    BL(0x80A103A0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 980;
    BL(0x80A103A8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A103C0: not read further (by use): no calls; fields + 1168, + 1172 */
static void egy_103c0(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + 1168));
    R(0) = (uint32_t)-(int32_t)R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
    if (CMPS(R(0), -64) < 0) {
        R(0) = -64;
        st16(base, (R(3) + 1172), R(0));
        return;
    }
    if (CMPS(R(0), 64) > 0) {
        R(0) = 64;
    }
    st16(base, (R(3) + 1172), R(0));
}

/* 0x80A103F0: not read further (by use): no calls */
static void egy_103f0(GM_CTX) {
    if (CMPU(R(5), 0x80u) >= 0) {
        R(3) = 1;
        return;
    }
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(4) + R(0);
    R(0) = R(5) + 3;
    R(0) = R(0) - R(4);
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    ctx->ctr = R(0);
    if (CMPU(R(4), R(5)) < 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(3), R(0)) == 0) {
                R(3) = 1;
                return;
            }
            R(4) = R(4) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x80A10460: not read further (by use): calls egy_103f0, egy_10460, search__7fBase_cFUi; fields + 172 */
static void egy_10460(GM_CTX) {
    I2_FN(0x80A10460u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, R(8));
    NV_R(31, R(9));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 64;
        R(3) = R(31);
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    NV_R(23, 0);
    cr_cmp_u(ctx, 0, R(0), 0x19Bu);
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        NV_R(24, gm_u32(R(4) + 0));
        R(4) = R(30);
        R(5) = R(31);
        R(3) = R(24);
        BL(0x80A104BCu, hle_fn_3_6D620);
        if (CMPS(R(3), 0) != 0) {
            skip_12 = 1;
        }
        if (!skip_12) {
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            NV_R(23, R(26) + 1120);
            gm_set_u32(R(30) + R(0), R(24));
            NV_R(31, R(31) + 1);
            skip_12 = 1;
        }
    }
    if (!skip_12) {
        if (CMPU(R(0), 0x1A1u) == 0) {
            NV_R(24, gm_u32(R(4) + 0));
            R(4) = R(30);
            R(5) = R(31);
            R(3) = R(24);
            BL(0x80A104F4u, hle_fn_3_6D620);
            if (CMPS(R(3), 0) == 0) {
                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                NV_R(23, R(26) + 1228);
                gm_set_u32(R(30) + R(0), R(24));
                NV_R(31, R(31) + 1);
            }
        }
    }
    if (CMPS(R(23), 0) != 0) {
        NV_R(23, gm_u32(R(23) + 12));
        for (;;) {
            if (CMPS(R(23), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(23) + 4);
            R(3) = R(25);
            R(5) = R(27);
            R(6) = R(28);
            R(7) = R(29);
            R(8) = R(30);
            R(9) = R(31);
            BL(0x80A1053Cu, hle_fn_3_6D690);
            NV_R(31, R(3));
            NV_R(23, gm_u32(R(23) + 108));
        }
        R(11) = sp + 64;
        R(3) = R(31);
        return;
    }
    R(0) = gm_u8(R(26) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(26) + 96);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A10570u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(3) + 0);
        R(4) = (int8_t)R(4);
        if (CMPU(R(4), 0x4u) < 0) {
            R(0) = 1;
            R(3) = gm_u32(R(29) + 0);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(0) << s_; }
            R(0) = R(3) & R(4);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) | R(4);
                gm_set_u32(R(29) + 0, R(0));
                R(3) = 0x80AD0000u;
                LFS(1, R(25) + AC_POS_X);
                LFS(0, R(26) + 172);
                R(4) = gm_u32(R(27) + 0);
                FS(1, F(1) - F(0));
                LFS(0, F_M0_1);
                FU(1) = fctiw_bits(F(1), 1);
                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
                R(0) = gm_u32(sp + 12);
                R(0) = ((int32_t)R(0) * 192);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
                R(0) = R(4) + R(0);
                gm_set_u32(R(27) + 0, R(0));
                LFS(1, R(28) + 0);
                FS(0, F(1) + F(0));
                STFS(R(28) + 0, 0);
                R(3) = gm_u32(R(26) + 10872);
                BL(0x80A105E4u, hle_search__7fBase_cFUi);
                R(4) = R(3);
                R(3) = R(25);
                R(5) = R(27);
                R(6) = R(28);
                R(7) = R(29);
                R(8) = R(30);
                R(9) = R(31);
                BL(0x80A10604u, hle_fn_3_6D690);
                NV_R(31, R(3));
            }
        }
    }
    R(11) = sp + 64;
    R(3) = R(31);
}

/* 0x80A10630: not read further (by use): calls fn_8013AAA0, egy_10460; fields + 1052, + 1164, + 1172 */
static void egy_10630(GM_CTX) {
    I2_FN(0x80A10630u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 560;
    R(0) = 0;
    NV_R(31, EGY_RO_0620);
    gm_set_u32(sp + 16, R(0));
    LFS(0, R(31) + 56);
    NV_R(27, R(3));
    STFS(sp + 12, 0);
    NV_R(29, 0);
    gm_set_u32(sp + 8, R(0));
    NV_R(28, gm_u32(R(3) + 1052));
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        NV_R(30, gm_u32(R(28) + 4));
        R(0) = gm_u8(R(30) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_13 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A10688u, hle_fn_8013AAA0);
            if (CMPS(R(3), 0) != 0) skip_13 = 1;
        }
        if (!skip_13) {
            R(3) = R(27);
            R(4) = R(30);
            R(9) = R(29);
            R(5) = sp + 8;
            R(6) = sp + 12;
            R(7) = sp + 16;
            R(8) = sp + 24;
            BL(0x80A106B0u, hle_fn_3_6D690);
            NV_R(29, R(3));
        }
        NV_R(28, gm_u32(R(28) + 12));
    }
    R(0) = gm_u32(sp + 8);
    R(3) = (int16_t)ld16(base, (R(27) + 1172));
    R(0) = (int16_t)R(0);
    R(0) = R(3) + R(0);
    st16(base, (R(27) + 1172), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), -64) < 0) {
        R(0) = -64;
        st16(base, (R(27) + 1172), R(0));
    } else {
        if (CMPS(R(0), 64) > 0) {
            R(0) = 64;
            st16(base, (R(27) + 1172), R(0));
        }
    }
    LFS(2, R(27) + 1164);
    LFS(1, sp + 12);
    LFS(0, R(31) + 60);
    FS(1, F(2) + F(1));
    STFS(R(27) + 1164, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(27) + 1164, 0);
        R(11) = sp + 560;
        R(3) = gm_u32(sp + 16);
        return;
    }
    LFS(0, R(31) + 64);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(27) + 1164, 0);
    }
    R(11) = sp + 560;
    R(3) = gm_u32(sp + 16);
}

/* 0x80A10750: not read further (by use): no calls; fields + 1168, + 1174 */
static void egy_10750(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 1174));
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(0) = (v_ >> 5); }
    R(0) = R(4) - R(0);
    st16(base, (R(3) + 1174), R(0));
    R(4) = (int16_t)R(0);
    R(0) = R(4) + 7;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0xEu) > 0) return;
    R(4) = (int16_t)ld16(base, (R(3) + 1168));
    if (CMPS(R(4), 0) < 0) {
        R(0) = R(4) + 8;
        st16(base, (R(3) + 1168), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if ((!CR_BIT(ctx, 1))) return;
        R(0) = 0;
        st16(base, (R(3) + 1168), R(0));
        return;
    }
    if ((!CR_BIT(ctx, 1))) return;
    R(0) = R(4) - 8;
    st16(base, (R(3) + 1168), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(0) = 0;
    st16(base, (R(3) + 1168), R(0));
}

/* 0x80A107C0: not read further (by use): no calls; fields + 1156, + 1160 */
static void egy_107c0(GM_CTX) {
    LFS(1, R(3) + 1160);
    R(4) = EGY_RO_0620;
    LFS(2, R(4) + 68);
    LFS(0, R(4) + 72);
    FS(2, F(2) * F(1));
    FS(1, F(1) - F(2));
    STFS(R(3) + 1160, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    LFS(2, R(4) + 76);
    cr_fcmp(ctx, 0, F(1), F(2));
    if ((!CR_BIT(ctx, 0))) return;
    LFS(0, R(3) + 1156);
    LFS(1, R(4) + 56);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(0) + F(2));
        STFS(R(3) + 1156, 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if ((!CR_BIT(ctx, 1))) return;
        STFS(R(3) + 1156, 1);
        return;
    }
    if ((!CR_BIT(ctx, 1))) return;
    FS(0, F(0) - F(2));
    STFS(R(3) + 1156, 0);
    cr_fcmp(ctx, 0, F(0), F(1));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + 1156, 1);
}

/* 0x80A10840: not read further (by use): calls egy_107c0; fields + 1152, + 1156, + 1160, + 1164 */
static void egy_10840(GM_CTX) {
    I2_FN(0x80A10840u);
    NV_R(31, EGY_RO_0620);
    NV_R(30, R(3));
    LFS(0, R(31) + 60);
    LFS(2, R(3) + 1160);
    LFS(1, R(3) + 1164);
    FS(1, F(2) + F(1));
    STFS(R(3) + 1160, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 1160, 0);
    } else {
        LFS(0, R(31) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 1160, 0);
        }
    }
    R(3) = R(30);
    BL(0x80A1089Cu, hle_fn_3_6D9F0);
    LFS(2, R(30) + 1156);
    LFS(1, R(30) + 1160);
    LFS(0, R(31) + 80);
    FS(1, F(2) + F(1));
    STFS(R(30) + 1156, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1156, 0);
    } else {
        LFS(0, R(31) + 84);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + 1156, 0);
        }
    }
    LFS(2, R(30) + 1156);
    LFS(0, R(31) + 88);
    LFS(3, R(30) + 1152);
    FS(1, F(0) * F(2));
    LFS(0, R(31) + 60);
    FS(2, F(3) + F(2));
    STFS(R(30) + 1164, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_POS_Y, 2);
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1164, 0);
        return;
    }
    LFS(0, R(31) + 64);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1164, 0);
    }
}

/* 0x80A10930: daEnGuraYuka_c::create (vtable 0x80AED3C8 + 0x8) */
static void egy_create(GM_CTX) {
    I2_FN(0x80A10930u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGY_RO_0620);
    NV_R(30, EGY_BSS_5820);
    NV_R(29, R(3));
    BL(0x80A10960u, hle_fn_3_6D510);
    R(0) = gm_u8(R(30) + 80);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        LFS(0, F_80_BB08);
        R(0) = 1;
        LFS(1, R(31) + 112);
        R(3) = R(30) + 64;
        LFS(2, F_256);
        FS(0, F(1) + F(0));
        STFS(R(30) + 64, 2);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 0);
        STFS(R(3) + 12, 0);
        gm_set_u8(R(30) + 80, (uint8_t)R(0));
    }
    R(3) = gm_u32(R(29) + FB_PARAM);
    R(6) = R(30) + 64;
    LFS(7, R(31) + 56);
    R(0) = 0;
    R(5) = rotl32(R(3), 1) & 0x6u;
    R(4) = R(31) + 104;
    LFS(1, R(31) + 120);
    R(3) = R(29);
    LFS(6, R(31) + 116);
    LFS(5, R(30) + 64);
    LFS(4, R(6) + 4);
    LFS(3, R(6) + 8);
    LFS(2, R(6) + 12);
    LFS(0, R(29) + AC_POS_Y);
    R(4) = ld16(base, (R(4) + R(5)));
    STFS(R(29) + 800, 7);
    STFS(R(29) + 804, 6);
    STFS(R(29) + 824, 5);
    STFS(R(29) + 828, 4);
    STFS(R(29) + 832, 3);
    STFS(R(29) + 836, 2);
    STFS(R(29) + AC_SCALE_X, 1);
    STFS(R(29) + AC_SCALE_Y, 1);
    STFS(R(29) + AC_SCALE_Z, 1);
    STFS(R(29) + 1152, 0);
    STFS(R(29) + 1156, 7);
    STFS(R(29) + 1160, 7);
    STFS(R(29) + 1164, 7);
    st16(base, (R(29) + 1170), R(4));
    st16(base, (R(29) + 1174), R(0));
    st16(base, (R(29) + 1168), R(0));
    BL(0x80A10A20u, hle_fn_3_6D5F0);
    R(0) = 128;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(29) + 1132;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x80A10A4Cu, hle_fn_800DF860);
    LFS(1, R(31) + 56);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    R(4) = R(29);
    FU(2) = FU(1);
    gm_set_u8(R(29) + 1110, (uint8_t)R(0));
    FU(3) = FU(1);
    LFS(4, R(31) + 124);
    LFS(5, R(31) + 128);
    R(3) = R(29) + 1036;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A10A84u, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = 4;
    gm_set_u32(R(29) + 1096, R(0));
    R(3) = R(29) + 1036;
    BL(0x80A10A94u, hle_addToList__13BasicColliderFv);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(4) = R(30) + 16;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A10AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A10AD0: daEnGuraYuka_c::execute (vtable 0x80AED3C8 + 0x20) */
static void egy_execute(GM_CTX) {
    I2_FN(0x80A10AD0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A10AECu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(5) = 16;
        R(3) = 128;
        R(4) = 1;
        R(0) = 32;
        st16(base, (R(31) + 1146), R(3));
        R(3) = R(31) + 916;
        st16(base, (R(31) + 1136), R(5));
        st16(base, (R(31) + 1138), R(4));
        st16(base, (R(31) + 1142), R(0));
        st16(base, (R(31) + 1144), R(5));
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A10B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1132;
        BL(0x80A10B3Cu, hle_fn_800DF890);
        R(0) = (int16_t)ld16(base, (R(31) + 1168));
        R(3) = R(31) + 1036;
        st16(base, (R(31) + 1100), R(0));
        R(12) = gm_u32(R(31) + 1036);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A10B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A10B70: daEnGuraYuka_c::draw (vtable 0x80AED3C8 + 0x2C) */
static void egy_draw(GM_CTX) {
    I2_FN(0x80A10B70u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 16;
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    R(7) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(3) = sp + 24;
    st16(base, sp + 16, R(0));
    st16(base, sp + 18, R(6));
    st16(base, sp + 20, R(7));
    BL(0x80A10BC4u, hle_fn_80064AF0);
    LFS(3, sp + 32);
    R(3) = R(31) + 124;
    LFS(2, sp + 28);
    LFS(1, sp + 24);
    BL(0x80A10BD8u, PSMTXTrans_801C0BD0);
    R(0) = (int16_t)ld16(base, (R(31) + 1134));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A10BECu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A10C00u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 124;
    BL(0x80A10C0Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80A10C18u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1012);
    R(3) = R(31) + 1012;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A10C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, F_4_6A4);
    R(3) = sp + 24;
    LFS(3, R(31) + AC_POS_Z);
    R(4) = sp + 16;
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(1) - F(0));
    STFS(sp + 24, 2);
    R(5) = 1;
    STFS(sp + 28, 0);
    STFS(sp + 32, 3);
    R(7) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 16, R(0));
    st16(base, sp + 18, R(6));
    st16(base, sp + 20, R(7));
    BL(0x80A10C78u, hle_fn_80064AF0);
    LFS(3, sp + 32);
    R(3) = R(31) + 124;
    LFS(2, sp + 28);
    LFS(1, sp + 24);
    BL(0x80A10C8Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1024;
    R(4) = R(31) + 124;
    BL(0x80A10C98u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1024;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80A10CA4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1024;
    R(4) = 0;
    BL(0x80A10CB0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1024);
    R(3) = R(31) + 1024;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A10CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80A10CE0: daEnGuraYuka_c::doDelete (vtable 0x80AED3C8 + 0x14) */
static void egy_doDelete(GM_CTX) {
    I2_FN(0x80A10CE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1036;
    BL(0x80A10CFCu, hle_fn_800DAED0);
    BL(0x80A10D00u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1000);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1024);
        R(3) = R(31) + 1024;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A10D20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A10D40: daEnGuraYuka_c::initializeState_Wait (its StateID's, sinit) */
static void egy_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80A10D50: daEnGuraYuka_c::finalizeState_Wait (its StateID's, sinit) */
static void egy_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A10D60: daEnGuraYuka_c::executeState_Wait (its StateID's, sinit) */
static void egy_executeState_Wait(GM_CTX) {
    I2_FN(0x80A10D60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_125);
    NV_R(31, R(3));
    LFS(1, R(3) + 200);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(4) = 0x80430000u;
        NV_R(30, gm_u32(R(3) + 0));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(31) + AC_POS_X;
        BL(0x80A10DACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(30);
        R(6) = sp + 8;
        R(4) = 710;
        R(7) = 0;
        BL(0x80A10DC4u, fn_80199390);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1174));
    R(0) = (int16_t)ld16(base, (R(31) + 1172));
    R(0) = R(3) + R(0);
    st16(base, (R(31) + 1174), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), -127) < 0) {
        R(0) = -127;
        st16(base, (R(31) + 1174), R(0));
    } else {
        if (CMPS(R(0), 127) > 0) {
            R(0) = 127;
            st16(base, (R(31) + 1174), R(0));
        }
    }
    R(3) = R(31);
    BL(0x80A10E04u, hle_fn_3_6D980);
    R(3) = (int16_t)ld16(base, (R(31) + 1168));
    R(0) = (int16_t)ld16(base, (R(31) + 1174));
    R(4) = ld16(base, (R(31) + 1170));
    R(0) = R(3) + R(0);
    st16(base, (R(31) + 1168), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), R(4)) > 0) {
        st16(base, (R(31) + 1168), R(4));
    } else {
        R(3) = (uint32_t)-(int32_t)R(4);
        if (CMPS(R(0), R(3)) < 0) {
            st16(base, (R(31) + 1168), R(3));
        }
    }
    R(3) = R(31);
    BL(0x80A10E44u, hle_fn_3_6D5F0);
    R(0) = (int16_t)ld16(base, (R(31) + 1168));
    R(3) = R(31);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80A10E54u, hle_fn_3_6DA70);
    R(3) = R(31);
    BL(0x80A10E5Cu, hle_fn_3_6D860);
    R(0) = gm_u8(R(31) + 1176);
    if (CMPU(R(3), R(0)) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1146));
        st16(base, (R(31) + 1132), R(0));
    }
    gm_set_u8(R(31) + 1176, (uint8_t)R(3));
}

/* 0x80A10E90: daEnGuraYuka_c::dtor (vtable 0x80AED3C8 + 0x48) */
static void egy_dtor(GM_CTX) {
    I2_FN(0x80A10E90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x40Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A10EC4u, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30) + 1024;
        R(4) = -1;
        BL(0x80A10ED0u, hle_fn_8016A340);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x80A10EDCu, hle_fn_8016A340);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x80A10EE8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A10EF4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A10F04u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A10F20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void egy_sinit(GM_CTX) {
    I2_FN(0x80A10F20u);
    gptr sp = gm_frame_sp;
    R(7) = EGY_PROFILE;
    R(3) = R(7) + 312;
    R(6) = R(7) + 324;
    R(5) = R(7) + 336;
    R(4) = R(7) + 348;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 312));
    R(10) = gm_u32(R(7) + 324);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 22576;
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
    BL(0x80A10FA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 22576;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EGY_DATA_D4EC);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A11030;
    R(9) = gm_u32(sp + 24);
    R(5) = EGY_BSS_5820;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 22576, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A11010u, __register_global_object_809A2E40);
}

/* 0x80A111B0: the profile's build (EN_GURUGURU): new daEnGuru_c, its constructor inlined (the vtable 0x80AED550) */
static void eg2_build(GM_CTX) {
    I2_FN(0x80A111B0u);
    R(3) = 1496;
    BL(0x80A111CCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A111DCu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EG2_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80A111F0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A11200u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80A1120Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EG2_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80A11240: daEnGuru_c::create (vtable 0x80AED550 + 0x8) */
static void eg2_create(GM_CTX) {
    I2_FN(0x80A11240u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG2_RO_06B0);
    NV_R(30, R(3));
    BL(0x80A11264u, hle_fn_3_6E590);
    R(4) = 0x80430000u;
    LFS(5, R(31) + 60);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(5) = 0x80430000u;
    LFS(0, F_80_BB08);
    R(3) = R(31) + 56;
    LFS(4, F_256);
    R(6) = rotl32(R(0), 29) & 0x2u;
    LFS(2, R(31) + 68);
    R(0) = rotl32(R(0), 1) & 0x6u;
    R(6) = (int16_t)ld16(base, (R(3) + R(6)));
    R(5) = R(31) + 48;
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    R(4) = R(30);
    LFS(1, R(31) + 64);
    R(3) = R(30) + 328;
    STFS(R(30) + AC_SCALE_X, 5);
    R(5) = R(31) + 8;
    FS(3, F(1) + F(0));
    LFS(1, R(31) + 72);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 5);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 824, 4);
    STFS(R(30) + 828, 4);
    STFS(R(30) + 832, 3);
    STFS(R(30) + 836, 3);
    st16(base, (R(30) + 1492), R(6));
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    STFS(R(30) + 1476, 0);
    STFS(R(30) + 1488, 0);
    BL(0x80A11304u, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    R(3) = R(30) + 328;
    BL(0x80A11314u, hle_ActivePhysics_AddToList);
    R(3) = R(30);
    BL(0x80A1131Cu, hle_fn_3_6E930);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EG2_SID_ROLL;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A11338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A11360: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void eg2_createModel_1360(GM_CTX) {
    I2_FN(0x80A11360u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EG2_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A113A0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 28;
    R(3) = R(3) + 4;
    BL(0x80A113B8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 28;
    BL(0x80A113C8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A113ECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A113F4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 36;
    BL(0x80A11400u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A11420u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80A11428u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A11450: daEnGuru_c::draw (vtable 0x80AED550 + 0x2C) */
static void eg2_draw(GM_CTX) {
    I2_FN(0x80A11450u);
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
    BL(0x80A114A4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A114B8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A114CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A114E0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A114F4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A11500u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80A1150Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A11518u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1152Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80A11550: daEnGuru_c::execute (vtable 0x80AED550 + 0x20) */
static void eg2_execute(GM_CTX) {
    I2_FN(0x80A11550u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A11578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A11584u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A115A0: daEnGuru_c::doDelete (vtable 0x80AED550 + 0x14) */
static void eg2_doDelete(GM_CTX) {
    I2_FN(0x80A115A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A115B8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A115D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A115ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A11610: daEnGuru_c::initializeState_Roll (its StateID's, sinit) */
static void eg2_initializeState_Roll(GM_CTX) {
    I2_FN(0x80A11610u);
    gptr sp = gm_frame_sp;
    R(4) = EG2_DATA_D544;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A11634u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A1164Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(1, F_2_6FC);
    R(4) = R(31) + 1412;
    BL(0x80A11660u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_6EC);
    BL(0x80A11670u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A11690: daEnGuru_c::finalizeState_Roll (its StateID's, sinit) */
static void eg2_finalizeState_Roll(GM_CTX) {
    return;
}

/* 0x80A116A0: daEnGuru_c::executeState_Roll (its StateID's, sinit) */
static void eg2_executeState_Roll(GM_CTX) {
    I2_FN(0x80A116A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A116C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 1492));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80A116E0u, hle_fn_3_6E930);
}

/* 0x80A11700: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 260 */
static void eg2_11700(GM_CTX) {
    I2_FN(0x80A11700u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(31, EG2_RO_06B0);
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 80);
    FS(1, F(0) * F(1));
    BL(0x80A11744u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 80);
    FS(1, F(0) * F(1));
    BL(0x80A11764u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 84);
    LFS(0, R(31) + 92);
    FS(8, F(2) * F(1));
    LFS(5, R(30) + AC_POS_X);
    FS(4, F(2) * F(31));
    LFS(2, R(31) + 88);
    FS(6, F(0) * F(31));
    LFS(3, R(30) + AC_POS_Y);
    FS(7, F(0) * F(1));
    STFS(R(30) + 356, 4);
    FS(0, F(8) - F(2));
    FS(4, F(5) + F(4));
    FS(2, F(3) + F(8));
    STFS(R(30) + 360, 0);
    FS(1, F(5) + F(6));
    FS(0, F(3) + F(7));
    STFS(R(30) + 1468, 4);
    STFS(R(30) + 1472, 2);
    STFS(R(30) + 1480, 1);
    STFS(R(30) + 1484, 0);
}

/* 0x80A117E0: daEnGuru_c::hitCallback_Ice (vtable 0x80AED550 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg2_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A117E0u);
    BL(0x80A117F0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A11810: daEnGuru_c::hitCallback_Fire (vtable 0x80AED550 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg2_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A11810u);
    BL(0x80A11820u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A11840: daEnGuru_c::hitCallback_HipAttk (vtable 0x80AED550 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg2_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80A11850: daEnGuru_c::dtor (vtable 0x80AED550 + 0x48) */
static void eg2_dtor(GM_CTX) {
    I2_FN(0x80A11850u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A11884u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A11890u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A1189Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A118A8u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A118B8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A118E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eg2_sinit(GM_CTX) {
    I2_FN(0x80A118E0u);
    gptr sp = gm_frame_sp;
    R(7) = EG2_PROFILE;
    R(3) = R(7) + 712;
    R(6) = R(7) + 724;
    R(5) = R(7) + 736;
    R(4) = R(7) + 748;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 712));
    R(10) = gm_u32(R(7) + 724);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 22664;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 736);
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
    BL(0x80A11964u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 22664;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EG2_DATA_D828);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A119F0;
    R(9) = gm_u32(sp + 24);
    R(5) = EG2_BSS_5878;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 22664, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A119D0u, __register_global_object_809A2E40);
}

/* 0x80A11B70: the profile's build (EN_HAMMERBROS): new daEnHammerBros_c, its constructor inlined (the vtable 0x80AED880) */
static void eh_build(GM_CTX) {
    I2_FN(0x80A11B70u);
    R(3) = 2152;
    BL(0x80A11B90u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A11BA0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80302414;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A11BB4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A11BC4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A11BD0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EH_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A11BFCu, hle___ct__12mAllocator_cFv);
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
        BL(0x80A11C34u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = EH_VTABLE;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
        gm_set_u32(R(30) + 2124, R(31));
    }
    R(3) = R(30);
}

/* 0x80A11C90: not read further (by use): calls rndInt__8dGameComFUl; fields + 176, + 2128 */
static void eh_11c90(GM_CTX) {
    LFS(2, R(3) + AC_POS_Y);
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 2128);
    LFS(0, F_56);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(3) + 2144, R(0));
        R(3) = 1;
        return;
    }
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, F_120);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u32(R(3) + 2144, R(0));
            R(3) = 2;
            rndInt__8dGameComFUl_800B2EE0(ctx, base); return;
        }
    }
    R(0) = 2;
    gm_set_u32(R(3) + 2144, R(0));
    R(3) = 0;
}

/* 0x80A11D00: not read further (by use): no calls; fields + 176, + 792, + 796 */
static void eh_11d00(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    R(5) = EH_RO_0710;
    LFS(0, R(5) + 60);
    LFS(2, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(0, F(2) - F(0));
    LFS(1, R(3) + AC_POS_Y);
    FS(6, F(2) - F(3));
    LFS(4, R(4) + 56);
    LFS(5, R(4) + 64);
    LFS(3, R(5) + 56);
    LFS(2, R(3) + 796);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(5, F(4) + F(5));
    LFS(7, R(3) + 792);
    FS(2, F(3) * F(2));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(5) + 64);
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

/* 0x80A11DB0: (empty; no StateID or vtable here refers to it) (by use) */
static void eh_noop_11db0(GM_CTX) {
    return;
}

/* 0x80A11DC0: (empty; no StateID or vtable here refers to it) (by use) */
static void eh_noop_11dc0(GM_CTX) {
    return;
}

/* 0x80A11DD0: not read further (by use): no calls; fields + 1812 */
static void eh_11dd0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1812);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EH_RO_0758;
    LFS(0, F_0_760);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A11E00: not read further (by use): no calls; fields + 2124 */
static void eh_11e00(GM_CTX) {
    R(4) = gm_u32(R(3) + 2124);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2124, R(0));
    }
    R(3) = gm_u32(R(3) + 2124);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A11E30: not read further (by use): calls rndInt__8dGameComFUl */
static void eh_11e30(GM_CTX) {
    I2_FN(0x80A11E30u);
    NV_R(31, R(3));
    R(3) = 4;
    BL(0x80A11E4Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = EH_RO_0768;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(31) + 1760, R(0));
}

/* 0x80A11E80: not read further (by use): calls eh_11c90 */
static void eh_11e80(GM_CTX) {
    I2_FN(0x80A11E80u);
    NV_R(31, R(3));
    BL(0x80A11E98u, hle_fn_3_6EEC0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 2140, R(3));
    R(5) = EH_RO_0778;
    R(4) = EH_RO_0780;
    LFS(0, R(5) + R(0));
    R(0) = gm_u32(R(4) + R(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    gm_set_u32(R(31) + 2124, R(0));
}

/* 0x80A11EE0: not read further (by use): calls eh_12090, fn_8016F130, eh_11f80 */
static void eh_11ee0(GM_CTX) {
    I2_FN(0x80A11EE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A11F00u, hle_fn_3_6F2C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1516;
        R(4) = sp + 16;
        BL(0x80A11F18u, hle_fn_8016F130);
        R(3) = R(30);
        NV_R(29, (int16_t)ld16(base, (R(31) + 260)));
        NV_R(30, (int16_t)ld16(base, (R(31) + 258)));
        BL(0x80A11F28u, hle_fn_3_6F1B0);
        LFS(0, sp + 16);
        STFS(R(31) + 172, 0);
        LFS(0, sp + 20);
        STFS(R(31) + 176, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 180, 0);
        st16(base, (R(31) + 256), R(3));
        st16(base, (R(31) + 258), R(30));
        st16(base, sp + 8, R(3));
        st16(base, sp + 10, R(30));
        st16(base, sp + 12, R(29));
        st16(base, (R(31) + 260), R(29));
    }
}

/* 0x80A11F80: not read further (by use): calls fn_8016F130, fn_801611C0 */
static void eh_11f80(GM_CTX) {
    I2_FN(0x80A11F80u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 20;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A11FA0u, hle_fn_8016F130);
    R(3) = R(31) + 1564;
    R(4) = sp + 8;
    BL(0x80A11FACu, hle_fn_8016F130);
    LFS(3, sp + 24);
    LFS(1, sp + 12);
    LFS(2, sp + 20);
    LFS(0, sp + 8);
    FS(1, F(3) - F(1));
    FS(2, F(2) - F(0));
    BL(0x80A11FC8u, hle_fn_801611C0);
    R(0) = R(3) - 32768;
    NV_R(31, gm_u32(sp + 44));
    R(3) = (int16_t)R(0);
}

/* 0x80A11FF0: daEnHammerBros_c::setEatTongue (vtable 0x80AED880 + 0x80) */
static void eh_setEatTongue(GM_CTX) {
    I2_FN(0x80A11FF0u);
    NV_R(31, R(3));
    BL(0x80A12008u, hle_eatIn__5dEn_cFv);
    R(3) = R(31);
    BL(0x80A12010u, hle_fn_3_6F2C0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A1201Cu, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x80A12040: not read further (by use): calls eh_12090 */
static void eh_12040(GM_CTX) {
    I2_FN(0x80A12040u);
    NV_R(31, R(3));
    BL(0x80A12058u, hle_fn_3_6F2C0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1056, R(0));
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x80A12090: not read further (by use): calls search__7fBase_cFUi; fields + 1816 */
static void eh_12090(GM_CTX) {
    I2_FN(0x80A12090u);
    R(3) = gm_u32(R(3) + 1816);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A120ACu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 1056);
            if (CMPS(R(0), 0) == 0) {
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A120E0: not read further (by use): calls eh_12400; fields + 0 */
static void eh_120e0(GM_CTX) {
    I2_FN(0x80A120E0u);
    NV_R(31, R(3));
    BL(0x80A120F8u, hle_fn_3_6F630);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1816, R(0));
        R(4) = gm_u32(R(31) + 0);
        R(0) = gm_u32(R(3) + 1104);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(3) + 1104, R(4));
        }
    }
}

/* 0x80A12130: daEnHammerBros_c::hitCallback_Ice (vtable 0x80AED880 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void eh_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A12130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(5) + 4);
        R(4) = 0x80AD0000u;
        LFS(0, F_0_760);
        LFS(1, R(5) + 232);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        }
        R(0) = 0;
        gm_set_u32(R(3) + 2124, R(0));
        R(3) = R(5);
        R(12) = gm_u32(R(5) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1219Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(31);
        R(0) = (int8_t)R(0);
        gm_set_u32(R(31) + 1204, R(0));
        R(4) = D_80358004;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A121C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A121E0: not read further (by use): calls rndInt__8dGameComFUl, checkFootEnm__5dBc_cFv, fn_8008E410, getUnitType__5dBc_cFffUc, Delete__13dStageActor_cFUc; fields + 172, + 176, + 628, + 841 */
static void eh_121e0(GM_CTX) {
    I2_FN(0x80A121E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EH_RO_0710);
    NV_R(28, R(3));
    R(3) = 8;
    BL(0x80A12240u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u32(R(28) + 2132, R(3));
    R(3) = R(28) + 492;
    BL(0x80A1224Cu, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = gm_u32(R(28) + 628);
    R(0) = R(0) & 0x10000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(28) + 2128, 0);
        return;
    }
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
    R(4) = gm_u8(R(28) + 841);
    R(5) = sp + 8;
    BL(0x80A122A0u, hle_fn_8008E410);
    LFS(1, sp + 12);
    NV_R(30, 0);
    LFS(0, sp + 20);
    NV_R(29, 0);
    LFS(26, R(28) + AC_POS_Y);
    FS(27, F(1) - F(0));
    LFS(28, R(31) + 120);
    LFS(29, R(31) + 124);
    LFS(30, R(31) + 60);
    LFS(31, R(31) + 64);
    for (;;) {
        FS(2, F(26) - F(28));
        LFS(1, R(28) + AC_POS_X);
        R(3) = 0;
        BL(0x80A122D8u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(3) & 0x8001u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            FS(0, F(26) - F(29));
            if (wm_fle(GM_PASS, 0, 27)) {
                NV_R(30, 1);
                break;
            }
            FS(0, F(26) - F(30));
            LFS(1, R(28) + AC_POS_X);
            R(3) = 0;
            FS(2, F(0) - F(28));
            BL(0x80A1230Cu, hle_getUnitType__5dBc_cFffUc);
            R(0) = R(3) & 0x8001u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(26) - F(31));
                LFS(1, R(28) + AC_POS_X);
                R(3) = 0;
                FS(2, F(0) - F(28));
                BL(0x80A12328u, hle_getUnitType__5dBc_cFffUc);
                R(0) = R(3) & 0x8001u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(30, 1);
                    break;
                }
            }
        }
        NV_R(29, R(29) + 1);
        FS(26, F(26) - F(30));
        if (CMPS(R(29), 24) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) != 0) {
        STFS(R(28) + 2128, 26);
        return;
    }
    R(3) = R(28);
    R(4) = 0;
    BL(0x80A12364u, hle_Delete__13dStageActor_cFUc);
}

/* 0x80A123C0: not read further (by use): no calls; fields + 96, + 2132 */
static void eh_123c0(GM_CTX) {
    R(6) = gm_u32(R(3) + 2132);
    R(6) = R(6) + 1;
    R(5) = EH_RO_0718;
    R(0) = rotl32(R(6), 2) & 0x1Cu;
    R(4) = D_80352BF4;
    R(0) = gm_u32(R(5) + R(0));
    R(5) = R(6) & 0x7u;
    gm_set_u32(R(3) + 2132, R(5));
    gm_set_u32(R(3) + 1776, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A12400: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 840 */
static void eh_12400(GM_CTX) {
    I2_FN(0x80A12400u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A12420u, hle_fn_8016F130);
    R(0) = gm_u8(R(31) + 840);
    R(5) = sp + 8;
    R(3) = 115;
    R(6) = 0;
    R(4) = R(0) | 0xF0000u;
    R(7) = 0;
    BL(0x80A1243Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A12450: not read further (by use): calls fn_80024E80, setUpdateRate__Q23m3d6banm_cFf; fields + 2132 */
static void eh_12450(GM_CTX) {
    I2_FN(0x80A12450u);
    R(5) = 1;
    R(4) = EH_DATA_D86C;
    NV_R(31, EH_RO_0710);
    NV_R(30, R(3));
    LFS(1, R(31) + 128);
    BL(0x80A12484u, fn_80024E80);
    R(0) = gm_u32(R(30) + 2132);
    R(3) = R(31) + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(0), 1) == 0) {
        LFS(1, R(31) + 132);
        R(3) = R(30) + 1412;
        BL(0x80A124A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    } else {
        LFS(1, R(31) + 136);
        R(3) = R(30) + 1412;
        BL(0x80A124B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80A124D0: not read further (by use): no calls; fields + 916, + 2132 */
static void eh_124d0(GM_CTX) {
    I2_FN(0x80A124D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A124F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80352CB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A12510u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 15;
        gm_set_u32(R(31) + 1756, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 2132);
    R(3) = EH_RO_0718;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(0), 1) == 0) {
        R(0) = 30;
        gm_set_u32(R(31) + 1756, R(0));
        return;
    }
    R(0) = 45;
    gm_set_u32(R(31) + 1756, R(0));
}

/* 0x80A12570: not read further (by use): no calls */
static void eh_12570(GM_CTX) {
    GM_FN(0x80A12570u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 1;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 1952); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x80A125A0: not read further (by use): no calls */
static void eh_125a0(GM_CTX) {
    GM_FN(0x80A125A0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 30;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 1952); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x80A125D0: not read further (by use): calls fn_80024E80 */
static void eh_125d0(GM_CTX) {
    I2_FN(0x80A125D0u);
    R(5) = 0x80AD0000u;
    R(4) = EH_DATA_D878;
    LFS(1, F_4_790);
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80A125FCu, fn_80024E80);
    R(3) = 0x80AD0000u;
    LFS(0, F_0_760);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
}

/* 0x80A12630: (empty; no StateID or vtable here refers to it) (by use) */
static void eh_noop_12630(GM_CTX) {
    return;
}

/* 0x80A12640: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, isAnimationDone__Q23m3d6fanm_cFv, rndInt__8dGameComFUl ..; fields + 96, + 184, + 188, + 192, + 1348, + 2136, + 2140, + 2144 */
static void eh_12640(GM_CTX) {
    I2_FN(0x80A12640u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A12668u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A12670u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A12678u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1268Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 492;
        BL(0x80A1269Cu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_0_760);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80A126BCu, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(31) + AC_LAST_POS_X);
            LFS(1, R(31) + AC_LAST_POS_Y);
            LFS(0, R(31) + 192);
            STFS(R(31) + AC_POS_X, 2);
            STFS(R(31) + AC_POS_Y, 1);
            STFS(R(31) + AC_POS_Z, 0);
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80A126E4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 2136);
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(0) = gm_u32(R(31) + 2144);
                if (CMPS(R(0), 1) == 0) {
                    R(0) = gm_u32(R(31) + 2140);
                    if (CMPS(R(0), 1) == 0) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = EH_SID_AIRATTACK;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A12758u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        return;
                    }
                }
                R(3) = 2;
                BL(0x80A12764u, rndInt__8dGameComFUl_800B2EE0);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EH_SID_AIRATTACK;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A12788u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352C74;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A127A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EH_SID_AIRATTACK;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A12720u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = 2;
        BL(0x80A127B4u, rndInt__8dGameComFUl_800B2EE0);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EH_SID_AIRATTACK;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A127D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80352C74;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A127F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 1412;
    BL(0x80A12804u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_7);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 760);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A12828u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A12840: not read further (by use): no calls; fields + 96, + 1796, + 1798 */
static void eh_12840(GM_CTX) {
    I2_FN(0x80A12840u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 780);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A12864u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0;
    R(0) = 1;
    st16(base, (R(31) + 1796), R(3));
    st16(base, (R(31) + 1798), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A12890: not read further (by use): no calls; fields + 1796, + 1798 */
static void eh_12890(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1796), R(0));
    st16(base, (R(3) + 1798), R(0));
}

/* 0x80A128A0: not read further (by use): calls HandleYSpeed, doSpriteMovement, getCurrentFrame__Q23m3d6banm_cFv, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, querySomething__Q23m3d6fanm_cFv ..; fields + 96, + 864, + 1348, + 1796, + 1798, + 2140 */
static void eh_128a0(GM_CTX) {
    I2_FN(0x80A128A0u);
    NV_R(31, EH_RO_0710);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A128E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A128E8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A128F0u, hle_doSpriteMovement);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A12904u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(31) = FU(1);
    R(3) = R(29) + 1412;
    BL(0x80A12910u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    cr_fcmp(ctx, 0, F(1), F(31));
    int skip_14 = 0;
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(29) + 2140);
        R(3) = R(31) + 156;
        R(0) = (int16_t)ld16(base, (R(29) + 1796));
        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        R(3) = (int16_t)ld16(base, (R(3) + R(4)));
        R(0) = R(0) - R(3);
        st16(base, (R(29) + 1796), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), -7424) >= 0) {
            skip_14 = 1;
        }
        if (!skip_14) {
            R(0) = -7424;
            st16(base, (R(29) + 1796), R(0));
            skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(3) = R(29) + 1412;
        BL(0x80A12954u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        LFS(0, R(31) + 160);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = (int16_t)ld16(base, (R(29) + 1798));
            R(0) = R(3) - 265;
            st16(base, (R(29) + 1798), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), -7424) < 0) {
                R(0) = -7424;
                st16(base, (R(29) + 1798), R(0));
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    NV_R(30, 0);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1299Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29) + 492;
        BL(0x80A129ACu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 80);
            NV_R(30, 1);
            STFS(R(29) + AC_SPEED_X, 0);
            STFS(R(29) + AC_SPEED_Y, 0);
            STFS(R(29) + AC_SPEED_Z, 0);
        }
        R(3) = R(29) + 492;
        R(4) = 0;
        BL(0x80A129D4u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 80);
            STFS(R(29) + AC_SPEED_X, 0);
        }
    }
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 716);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A12A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            FU(31) = FU(1);
            R(3) = R(29) + 1412;
            BL(0x80A12A68u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 752);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A12A84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = R(29) + 1412;
            BL(0x80A12A90u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            cr_fcmp(ctx, 0, F(1), F(31));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(29);
                BL(0x80A12AA0u, fn_80024190);
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 744);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A12AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = R(29) + 1412;
            BL(0x80A12AC0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(30), 0) != 0) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352CB4;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A12AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A12A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(31) = FU(1);
    R(3) = R(29) + 1412;
    BL(0x80A12A1Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    if (!wm_fge(GM_PASS, 1, 31)) {
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A12A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 2;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80A12B10: not read further (by use): no calls; fields + 4 */
static void eh_12b10(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x3u;
    gm_set_u32(R(3) + 2136, R(0));
}

/* 0x80A12B20: not read further (by use): no calls; fields + 96 */
static void eh_12b20(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EH_SID_JUMPST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A12B40: not read further (by use): no calls */
static void eh_12b40(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_760);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80A12B60: not read further (by use): no calls */
static void eh_12b60(GM_CTX) {
    R(3) = 0;
}

/* 0x80A12B70: daEnHammerBros_c::dtor (vtable 0x80AED880 + 0x48) */
static void eh_dtor(GM_CTX) {
    I2_FN(0x80A12B70u);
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
            BL(0x80A12BB8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A12BCCu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80A12BD8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A12BE8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A12BF4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A12C00u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A12C0Cu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A12C1Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A12C40: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eh_sinit(GM_CTX) {
    I2_FN(0x80A12C40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EH_PROFILE);
    R(5) = R(29) + 888;
    R(11) = gm_u32(R(29) + 888);
    R(4) = R(29) + 900;
    R(3) = R(29) + 912;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, EH_BSS_58B8);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 960);
    R(8) = gm_u32(R(29) + 900);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 912);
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
    BL(0x80A12CC0u, hle_fn_3_70120);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80A12CD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EH_DATA_DC68);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A10000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 11904;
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
    BL(0x80A12D3Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 924;
    R(4) = R(29) + 936;
    R(3) = R(29) + 948;
    R(11) = gm_u32(R(29) + 924);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 996);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 936);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 948);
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
    BL(0x80A12D98u, hle_fn_3_70110);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80A12DA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 11904;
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
    BL(0x80A12E08u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A12EE0: not read further (by use): no calls */
static void eh_12ee0(GM_CTX) {
    R(3) = D_80352CF4;
}

/* 0x80A12EF0: not read further (by use): no calls */
static void eh_12ef0(GM_CTX) {
    R(3) = D_80352C34;
}

/* 0x80A131E0: the profile's build (EN_HANACHAN): new daEnHanachan_c, its constructor inlined (the vtable 0x80AEDCE0) */
static void enh_build(GM_CTX) {
    I2_FN(0x80A131E0u);
    gptr sp = gm_frame_sp;
    R(3) = 2440;
    BL(0x80A13204u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A13214u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = ENH_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A13228u, __ct__16dHeapAllocator_cFv_80069020);
        LFS(2, R(30) + 180);
        NV_R(31, 0);
        LFS(1, R(30) + 176);
        LFS(0, R(30) + 172);
        R(4) = D_803158D8;
        NV_R(28, R(30) + 1348);
        STFS(sp + 16, 0);
        R(3) = R(28) + 8;
        gm_set_u32(R(30) + 1348, R(4));
        STFS(sp + 20, 1);
        STFS(sp + 24, 2);
        STFS(sp + 28, 0);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        st16(base, sp + 8, R(31));
        st16(base, sp + 10, R(31));
        st16(base, sp + 12, R(31));
        gm_set_u32(R(30) + 1352, R(31));
        BL(0x80A13278u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(28) + 72);
        R(3) = R(29);
        BL(0x80A13284u, hle___ct__Q23m3d6fanm_cFv);
        LFS(0, sp + 28);
        R(3) = ENH_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        LFS(1, sp + 32);
        R(0) = (int16_t)R(31);
        STFS(R(28) + 128, 0);
        R(4) = (int16_t)R(31);
        LFS(0, sp + 36);
        R(3) = R(28) + 196;
        STFS(R(28) + 132, 1);
        STFS(R(28) + 136, 0);
        st16(base, (R(28) + 140), R(0));
        R(0) = (int16_t)R(31);
        st16(base, (R(28) + 142), R(4));
        st16(base, (R(28) + 144), R(0));
        BL(0x80A132C8u, hle___ct__13ActivePhysicsFv);
        R(3) = R(28) + 360;
        BL(0x80A132D0u, hle___ct__13ActivePhysicsFv);
        gm_set_u32(R(28) + 548, R(30));
        R(0) = 1;
        R(3) = 0x80AD0000u;
        R(5) = 0x80430000u;
        gm_set_u32(R(28) + 552, R(0));
        R(4) = R(28) + 128;
        LFS(0, F_0_7B8);
        R(3) = R(28);
        st16(base, (R(28) + 560), R(31));
        LFS(1, F_10);
        R(5) = R(28) + 140;
        STFS(R(28) + 564, 0);
        gm_set_u32(R(28) + 568, R(31));
        BL(0x80A13308u, hle_fn_800B6830);
        NV_R(29, R(28) + 632);
        R(3) = D_8031588C;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x80A13320u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(28, R(28) + 688);
        R(3) = ENH_DATA_8198;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(28);
        BL(0x80A13338u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(28) + 0, R(3));
        R(4) = D_809D2930;
        gm_set_u32(R(28) + 276, R(31));
        R(3) = R(30) + 2376;
        R(5) = D_809A2EE0;
        R(6) = 12;
        gm_set_u32(R(28) + 280, R(31));
        R(7) = 5;
        gm_set_u8(R(28) + 284, (uint8_t)R(31));
        gm_set_u8(R(28) + 285, (uint8_t)R(31));
        gm_set_u32(R(28) + 288, R(31));
        gm_set_u32(R(28) + 292, R(31));
        gm_set_u32(R(30) + 2332, R(31));
        BL(0x80A13380u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80A133B0: daEnHanachan_c::create (vtable 0x80AEDCE0 + 0x8) */
static void enh_create(GM_CTX) {
    I2_FN(0x80A133B0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    R(5) = ENH_RO_07B8;
    LFS(2, R(5) + 144);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(1, R(5) + 0);
    LFS(0, R(5) + 148);
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
    STFS(R(3) + AC_SCALE_X, 2);
    STFS(R(3) + AC_SCALE_Y, 2);
    STFS(R(3) + AC_SCALE_Z, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
    BL(0x80A133FCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = 4;
    R(3) = R(31);
    gm_set_u32(R(31) + 1344, R(0));
    BL(0x80A13410u, hle_fn_3_70680);
    R(3) = R(31);
    BL(0x80A13418u, hle_fn_3_71730);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENH_SID_WALK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A13434u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A13450: not read further (by use): calls fn_8016A960, enh_134c0, enh_13750, enh_137e0, fn_8016A9B0 */
static void enh_13450(GM_CTX) {
    I2_FN(0x80A13450u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A13484u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x80A1348Cu, hle_fn_3_706F0);
    R(3) = R(31);
    BL(0x80A13494u, hle_fn_3_70980);
    R(3) = R(31);
    BL(0x80A1349Cu, hle_fn_3_70A10);
    R(3) = R(31) + 1316;
    BL(0x80A134A4u, hle_fn_8016A9B0);
}

/* 0x80A134C0: not read further (by use): calls hle_fn_800B6830, __nw__FUl, __ct__Q23m3d5mdl_cFv, __ct__Q23m3d6fanm_cFv, __ct__13ActivePhysicsFv, __ct__12mAllocator_cFv; fields + 840, + 1344, + 1476, + 1480, + 1484 */
static void enh_134c0(GM_CTX) {
    I2_FN(0x80A134C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(0) = gm_u8(R(3) + 840);
    NV_R(30, ENH_RO_07B8);
    NV_R(31, 0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(29, R(30) + 120);
    R(4) = R(30) + 12;
    st16(base, sp + 24, R(31));
    R(5) = (int16_t)ld16(base, (R(4) + R(0)));
    FU(1) = FU(29);
    st16(base, sp + 28, R(31));
    NV_R(27, R(3));
    R(0) = rotl32(R(5), 1) & 0x1u;
    R(4) = R(3) + AC_POS_X;
    R(0) = R(0) + R(5);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    st16(base, sp + 26, R(0));
    R(5) = sp + 24;
    R(3) = R(3) + 1348;
    BL(0x80A1353Cu, hle_fn_800B6830);
    R(4) = (int16_t)ld16(base, sp + 26);
    R(0) = 0x43300000u;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    st16(base, sp + 26, R(4));
    NV_R(21, 0x80AD0000u);
    NV_R(24, 0x80310000u);
    R(4) = gm_u8(R(27) + 840);
    NV_R(25, 0x80330000u);
    LFS(4, R(27) + 1484);
    NV_R(26, 0x80330000u);
    R(4) = R(4) ^ 0x1u;
    R(3) = D_8042C1A0;
    R(3) = gm_u8(R(3) + R(4));
    NV_R(29, R(27) + 1348);
    LFS(3, R(27) + 1480);
    NV_R(20, D_803158D8);
    R(3) = (int8_t)R(3);
    LFS(2, R(27) + 1476);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 76, R(3));
    { uint32_t ea_ = (R(30) + 160); FU(1) = ld64(base, ea_); }
    NV_R(21, R(21) + 24000);
    gm_set_u32(sp + 72, R(0));
    NV_R(24, R(24) + 22592);
    LFS(30, R(30) + 0);
    NV_R(25, R(25) - 27176);
    { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
    NV_R(26, R(26) - 27320);
    STFS(sp + 56, 2);
    NV_R(28, 0);
    FS(0, F(0) - F(1));
    LFS(31, R(30) + 152);
    STFS(sp + 60, 3);
    NV_R(22, 1);
    NV_R(23, 0x80430000u);
    FS(29, F(0) * F(29));
    STFS(sp + 64, 4);
    for (;;) {
        R(0) = gm_u32(R(27) + 1344);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, sp + 56);
        R(3) = 632;
        FS(0, F(0) + F(29));
        STFS(sp + 56, 0);
        BL(0x80A135F0u, __nw__FUl_802B9210);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = (int16_t)ld16(base, sp + 24);
            R(4) = (int16_t)ld16(base, sp + 26);
            R(0) = (int16_t)ld16(base, sp + 28);
            LFS(0, sp + 64);
            LFS(1, sp + 60);
            LFS(2, sp + 56);
            gm_set_u32(R(3) + 0, R(20));
            gm_set_u32(R(3) + 4, R(31));
            R(3) = R(3) + 8;
            STFS(sp + 44, 2);
            STFS(sp + 48, 1);
            STFS(sp + 52, 0);
            st16(base, sp + 16, R(5));
            st16(base, sp + 18, R(4));
            st16(base, sp + 20, R(0));
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            st16(base, sp + 8, R(5));
            st16(base, sp + 10, R(4));
            st16(base, sp + 12, R(0));
            BL(0x80A13654u, hle___ct__Q23m3d5mdl_cFv);
            NV_R(19, R(30) + 72);
            R(3) = R(19);
            BL(0x80A13660u, hle___ct__Q23m3d6fanm_cFv);
            gm_set_u32(R(19) + 0, R(21));
            R(3) = R(30) + 196;
            LFS(0, sp + 32);
            STFS(R(30) + 128, 0);
            LFS(0, sp + 36);
            STFS(R(30) + 132, 0);
            LFS(0, sp + 40);
            STFS(R(30) + 136, 0);
            R(0) = (int16_t)ld16(base, sp + 8);
            st16(base, (R(30) + 140), R(0));
            R(0) = (int16_t)ld16(base, sp + 10);
            st16(base, (R(30) + 142), R(0));
            R(0) = (int16_t)ld16(base, sp + 12);
            st16(base, (R(30) + 144), R(0));
            BL(0x80A1369Cu, hle___ct__13ActivePhysicsFv);
            R(3) = R(30) + 360;
            BL(0x80A136A4u, hle___ct__13ActivePhysicsFv);
            gm_set_u32(R(30) + 548, R(27));
            R(3) = R(30);
            LFS(1, R(23) - 14904);
            R(4) = R(30) + 128;
            gm_set_u32(R(30) + 552, R(22));
            R(5) = R(30) + 140;
            st16(base, (R(30) + 560), R(31));
            STFS(R(30) + 564, 30);
            gm_set_u32(R(30) + 568, R(31));
            BL(0x80A136CCu, hle_fn_800B6830);
            gm_set_u32(R(30) + 0, R(24));
            R(3) = R(30) + 588;
            gm_set_u32(R(30) + 572, R(31));
            gm_set_u32(R(30) + 576, R(25));
            gm_set_u32(R(30) + 580, R(31));
            gm_set_u32(R(30) + 584, R(31));
            BL(0x80A136E8u, hle___ct__12mAllocator_cFv);
            gm_set_u32(R(30) + 576, R(26));
            gm_set_u32(R(30) + 616, R(31));
            STFS(R(30) + 620, 31);
            gm_set_u32(R(30) + 624, R(28));
            gm_set_u8(R(30) + 628, (uint8_t)R(31));
            gm_set_u8(R(30) + 629, (uint8_t)R(31));
            st16(base, (R(30) + 630), R(31));
        }
        gm_set_u32(R(29) + 568, R(30));
        NV_R(29, R(30));
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 144;
}

/* 0x80A13750: not read further (by use): no calls; fields + 1344 */
static void enh_13750(GM_CTX) {
    I2_FN(0x80A13750u);
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(29) + 1316;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13790u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A137A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A137E0: not read further (by use): calls __nwa__FUl, __construct_new_array; fields + 1344 */
static void enh_137e0(GM_CTX) {
    I2_FN(0x80A137E0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1344);
    NV_R(31, R(4) + 1);
    R(3) = ((int32_t)R(31) * 12);
    R(3) = R(3) + 16;
    BL(0x80A1380Cu, __nwa__FUl_802B9250);
    R(7) = R(31);
    R(6) = 12;
    R(4) = D_809D2930;
    R(5) = D_809A2EE0;
    BL(0x80A13828u, __construct_new_array_802DC7E0);
    gm_set_u32(R(30) + 2332, R(3));
}

/* 0x80A13850: daEnHanachan_c::execute (vtable 0x80AEDCE0 + 0x20) */
static void enh_execute(GM_CTX) {
    I2_FN(0x80A13850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A13878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A1388Cu, hle_fn_3_71820);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A13898u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A138B0: daEnHanachan_c::postExecute (vtable 0x80AEDCE0 + 0x28) */
static void enh_postExecute(GM_CTX) {
    I2_FN(0x80A138B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 1348);
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(R(28) + 1344);
            R(0) = R(3) + 1;
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(31) + 196;
            BL(0x80A138F0u, hle_clear__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            BL(0x80A138F8u, hle_clear__13ActivePhysicsFv);
            NV_R(31, gm_u32(R(31) + 568));
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x80A1391Cu, hle_afterExecute__5dEn_cFi);
}

/* 0x80A13940: daEnHanachan_c::draw (vtable 0x80AEDCE0 + 0x2C) */
static void enh_draw(GM_CTX) {
    I2_FN(0x80A13940u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80A13970u, hle_fn_800B6520);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A139B0: daEnHanachan_c::deleteReady (vtable 0x80AEDCE0 + 0x38) */
static void enh_deleteReady(GM_CTX) {
    return;
}

/* 0x80A139C0: daEnHanachan_c::doDelete (vtable 0x80AEDCE0 + 0x14) */
static void enh_doDelete(GM_CTX) {
    I2_FN(0x80A139C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80A139E0u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(29) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        NV_R(31, R(29) + 1348);
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(R(29) + 1344);
            R(0) = R(3) + 1;
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A13A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 72);
            R(3) = R(31) + 72;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A13A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 8);
            R(3) = R(31) + 8;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A13A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + 196;
            BL(0x80A13A3Cu, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            BL(0x80A13A44u, hle_removeFromList__13ActivePhysicsFv);
            NV_R(31, gm_u32(R(31) + 568));
            NV_R(30, R(30) + 1);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A13A80: not read further (by use): calls hle_fn_800B6530; fields + 1124, + 1128, + 1132, + 1344 */
static void enh_13a80(GM_CTX) {
    I2_FN(0x80A13A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(2, R(3) + 1132);
    LFS(1, R(3) + 1128);
    LFS(0, R(3) + 1124);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80A13ACCu, hle_fn_800B6530);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A13B00: daEnHanachan_c::checkDispIn (vtable 0x80AEDCE0 + 0x218; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_checkDispIn(GM_CTX) {
    I2_FN(0x80A13B00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x80A13B28u, hle_Actor_GetVec3WithValuesAdded);
    LFS(31, sp + 20);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80A13B38u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(3) + 56);
    LFS(1, R(3) + 64);
    cr_fcmp(ctx, 0, F(31), F(0));
    FS(0, F(0) + F(1));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        cr_fcmp(ctx, 0, F(31), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80A13B90: not read further (by use): calls abs; fields + 258, + 840 */
static void enh_13b90(GM_CTX) {
    I2_FN(0x80A13B90u);
    R(5) = ENH_RO_07C8;
    R(4) = ENH_RO_07C4;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(7) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(5) + R(6)));
    NV_R(30, (int16_t)ld16(base, (R(4) + R(6))));
    R(0) = R(7) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(30);
    BL(0x80A13BE0u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x80A13BECu, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A13C20: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 258, + 268 */
static void enh_13c20(GM_CTX) {
    I2_FN(0x80A13C20u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_00390625_860);
    FS(1, F(0) * F(1));
    BL(0x80A13C60u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 2144);
    FS(1, F(0) * F(1));
    BL(0x80A13C80u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + AC_SPEED_F);
    FS(0, F(2) * F(31));
    FS(1, F(2) * F(1));
    STFS(R(30) + AC_SPEED_Z, 0);
    STFS(R(30) + AC_SPEED_X, 1);
}

/* 0x80A13CC0: not read further (by use): calls checkGround__5dBc_cFPC7mVec3_cPfPiUcUcSc; fields + 172, + 176, + 180, + 840, + 911, + 916 */
static void enh_13cc0(GM_CTX) {
    I2_FN(0x80A13CC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENH_RO_07B8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A13CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENH_SID_WALK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A13D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(31) + 176;
        LFS(1, R(30) + AC_POS_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FS(0, F(1) + F(0));
    } else {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(31) + 184;
        LFS(1, R(30) + AC_POS_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FS(0, F(1) + F(0));
    }
    STFS(sp + 16, 0);
    R(0) = -1;
    LFS(2, R(31) + 192);
    R(3) = sp + 16;
    LFS(1, R(30) + AC_POS_Y);
    R(4) = sp + 12;
    LFS(0, R(31) + 0);
    R(5) = sp + 8;
    FS(1, F(2) + F(1));
    R(7) = 1;
    R(8) = -1;
    STFS(sp + 20, 1);
    LFS(1, R(30) + AC_POS_Z);
    STFS(sp + 24, 1);
    STFS(sp + 12, 0);
    gm_set_u32(sp + 8, R(0));
    R(6) = gm_u8(R(30) + 911);
    BL(0x80A13D98u, checkGround__5dBc_cFPC7mVec3_cPfPiUcUcSc_800757E0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(31) + 196);
        LFS(2, sp + 12);
        FS(0, F(1) - F(0));
        if (wm_fge(GM_PASS, 2, 0)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80A13DE0: daEnHanachan_c::Normal_VsEnHitCheck (vtable 0x80AEDCE0 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_Normal_VsEnHitCheck(GM_CTX) {
    R(0) = R(3) + 1544;
    if (CMPU(R(4), R(0)) != 0) return;
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(4) + 92);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, F_0_7B8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_15 = 1;
    }
    if (!skip_15) {
        if (CMPU(R(0), 0x1u) != 0) return;
        R(4) = 0x80AD0000u;
        LFS(0, F_0_7B8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if ((!CR_BIT(ctx, 1))) return;
    }
    R(4) = gm_u32(R(3) + 2340);
    R(5) = gm_u8(R(3) + 840);
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(5) = R(5) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    R(0) = R(4) - R(0);
    gm_set_u32(R(3) + 2340, R(0));
}

/* 0x80A13E50: daEnHanachan_c::Normal_VsPlHitCheck (vtable 0x80AEDCE0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A13E50u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 24);
    NV_R(31, gm_u32(R(5) + 4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(4) + 32);
        R(6) = 0x80AD0000u;
        LFS(0, R(3) + 176);
        LFS(1, F_1_848);
        FS(2, F(0) + F(2));
        LFS(0, R(31) + 176);
        FS(1, F(2) - F(1));
        if (wm_fge(GM_PASS, 0, 1)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 548);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13EC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 588);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 608);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = ENH_SID_WALK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13F20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_ANGRY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30);
    BL(0x80A13F58u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x80A13F70: daEnHanachan_c::Normal_VsYoshiHitCheck (vtable 0x80AEDCE0 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A13F70u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 24);
    NV_R(31, gm_u32(R(5) + 4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(4) + 32);
        R(6) = 0x80AD0000u;
        LFS(0, R(3) + 176);
        LFS(1, F_1_848);
        FS(2, F(0) + F(2));
        LFS(0, R(31) + 176);
        FS(1, F(2) - F(1));
        if (wm_fge(GM_PASS, 0, 1)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 548);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 588);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A13FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 608);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14014u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14028u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = ENH_SID_WALK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14040u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_ANGRY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1406Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30);
    BL(0x80A14078u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
}

/* 0x80A14090: daEnHanachan_c::hitCallback_HipAttk (vtable 0x80AEDCE0 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A14090u);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A140C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(29) + R(0);
    R(0) = ld16(base, (R(3) + 1284));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    NV_R(31, 8);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(29) + R(0);
    st16(base, (R(4) + 1284), R(31));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 548);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 608);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(4) = 0x80AD0000u;
    LFS(1, F_4_2815);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    LFS(2, R(30) + 268);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A1416Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENH_SID_WALK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14198u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENH_SID_ANGRY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A141C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A141F0: daEnHanachan_c::fumiSE (vtable 0x80AEDCE0 + 0x260; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_fumiSE(GM_CTX) {
    I2_FN(0x80A141F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A14218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENH_SID_WALK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 36;
        BL(0x80A1424Cu, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = sp + 36;
        BL(0x80A14260u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 480;
        R(6) = 0;
        BL(0x80A14274u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(4) = R(31);
        R(3) = sp + 24;
        BL(0x80A14284u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = sp + 24;
        BL(0x80A14298u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 351;
        R(6) = 0;
        BL(0x80A142ACu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x80A142C0: not read further (by use): calls hle_fn_800B69F0, setCurrentFrame__Q23m3d6fanm_cFf; fields + 1344 */
static void enh_142c0(GM_CTX) {
    I2_FN(0x80A142C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = 0;
    R(8) = 0x43300000u;
    R(6) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 32, R(8));
    R(5) = 4;
    R(7) = 0x80AD0000u;
    gm_set_u32(sp + 36, R(6));
    R(4) = 8;
    R(0) = 12;
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(7) + 2136); FU(5) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 40, R(8));
    NV_R(26, R(3));
    FS(4, F(0) - F(5));
    NV_R(28, R(3) + 1348);
    gm_set_u32(sp + 44, R(6));
    NV_R(29, sp + 8);
    NV_R(27, 0);
    NV_R(30, 0x80AE0000u);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    NV_R(31, 0x80AD0000u);
    gm_set_u32(sp + 36, R(5));
    FS(3, F(1) - F(5));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(4));
    FS(2, F(0) - F(5));
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(5));
    STFS(sp + 8, 4);
    FS(0, F(0) - F(5));
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    for (;;) {
        R(3) = gm_u32(R(26) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        LFS(31, R(29) + 0);
        R(3) = R(28);
        LFS(1, R(31) + 1976);
        R(4) = R(30) - 32032;
        BL(0x80A14390u, hle_fn_800B69F0);
        FU(1) = FU(31);
        R(3) = R(28) + 72;
        BL(0x80A1439Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(28, gm_u32(R(28) + 568));
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 80;
}

/* 0x80A143E0: not read further (by use): calls hle_fn_800B69F0, setCurrentFrame__Q23m3d6fanm_cFf; fields + 1344 */
static void enh_143e0(GM_CTX) {
    I2_FN(0x80A143E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = 0;
    R(8) = 0x43300000u;
    R(6) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 32, R(8));
    R(5) = 2;
    R(7) = 0x80AD0000u;
    gm_set_u32(sp + 36, R(6));
    R(4) = 4;
    R(0) = 6;
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(7) + 2136); FU(5) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 40, R(8));
    NV_R(26, R(3));
    FS(4, F(0) - F(5));
    NV_R(28, R(3) + 1348);
    gm_set_u32(sp + 44, R(6));
    NV_R(29, sp + 8);
    NV_R(27, 0);
    NV_R(30, 0x80AE0000u);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    NV_R(31, 0x80AD0000u);
    gm_set_u32(sp + 36, R(5));
    FS(3, F(1) - F(5));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(4));
    FS(2, F(0) - F(5));
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(5));
    STFS(sp + 8, 4);
    FS(0, F(0) - F(5));
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    for (;;) {
        R(3) = gm_u32(R(26) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        LFS(31, R(29) + 0);
        R(3) = R(28);
        LFS(1, R(31) + 1976);
        R(4) = R(30) - 32044;
        BL(0x80A144B0u, hle_fn_800B69F0);
        FU(1) = FU(31);
        R(3) = R(28) + 72;
        BL(0x80A144BCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(28, gm_u32(R(28) + 568));
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 80;
}

/* 0x80A14500: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, hle_fn_800B66F0, hle_fn_800B6790; fields + 840, + 1344 */
static void enh_14500(GM_CTX) {
    I2_FN(0x80A14500u);
    R(8) = 16384;
    R(4) = D_8042C1A0;
    NV_R(31, ENH_RO_07B8);
    R(6) = R(31) + 20;
    R(5) = gm_u32(R(6) + 4);
    R(7) = gm_u32(R(31) + 20);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 840);
    gm_set_u32(R(3) + 2336, R(7));
    R(7) = R(3) + 2348;
    R(0) = gm_u8(R(4) + R(0));
    R(4) = 0x10000u;
    R(9) = R(4) - 24576;
    gm_set_u32(R(3) + 2352, R(9));
    R(0) = (int8_t)R(0);
    R(4) = R(28);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(5) = gm_u32(R(6) + 8);
    R(6) = 0;
    gm_set_u32(R(3) + 2344, R(5));
    R(5) = R(3) + 2336;
    gm_set_u32(R(3) + 2348, R(6));
    gm_set_u32(R(3) + 2356, R(8));
    R(6) = 0;
    gm_set_u32(R(3) + 2340, R(0));
    R(3) = R(3) + 492;
    BL(0x80A14590u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    NV_R(30, R(28) + 1348);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(28) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(31) + 44;
        BL(0x80A145A8u, hle_fn_800B66F0);
        R(3) = R(30);
        R(4) = R(31) + 80;
        BL(0x80A145B4u, hle_fn_800B6790);
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
}

/* 0x80A145F0: not read further (by use): no calls; fields + 1344 */
static void enh_145f0(GM_CTX) {
    R(5) = R(3) + 1348;
    R(6) = 0;
    for (;;) {
        R(4) = gm_u32(R(3) + 1344);
        R(0) = R(4) + 1;
        if (CMPS(R(6), R(0)) >= 0) break;
        GM_LOOP();
        LFS(1, R(5) + 128);
        R(6) = R(6) + 1;
        LFS(0, R(5) + 532);
        R(4) = gm_u32(R(5) + 548);
        FS(1, F(1) + F(0));
        LFS(3, R(5) + 132);
        LFS(2, R(5) + 536);
        LFS(0, R(4) + 172);
        FS(3, F(3) + F(2));
        LFS(2, R(4) + 176);
        FS(0, F(1) - F(0));
        STFS(R(5) + 224, 0);
        FS(0, F(3) - F(2));
        STFS(R(5) + 228, 0);
        LFS(1, R(5) + 128);
        LFS(0, R(5) + 540);
        R(4) = gm_u32(R(5) + 548);
        FS(1, F(1) + F(0));
        LFS(3, R(5) + 132);
        LFS(2, R(5) + 544);
        LFS(0, R(4) + 172);
        FS(3, F(3) + F(2));
        LFS(2, R(4) + 176);
        FS(0, F(1) - F(0));
        STFS(R(5) + 388, 0);
        FS(0, F(3) - F(2));
        STFS(R(5) + 392, 0);
        R(5) = gm_u32(R(5) + 568);
    }
}

/* 0x80A14680: daEnHanachan_c::removeCc (vtable 0x80AEDCE0 + 0x98) */
static void enh_removeCc(GM_CTX) {
    I2_FN(0x80A14680u);
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) + 196;
        BL(0x80A146B0u, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(31) + 360;
        BL(0x80A146B8u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A146F0: daEnHanachan_c::reviveCc (vtable 0x80AEDCE0 + 0x9C) */
static void enh_reviveCc(GM_CTX) {
    I2_FN(0x80A146F0u);
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) + 196;
        BL(0x80A14720u, hle_ActivePhysics_AddToList);
        R(3) = R(31) + 360;
        BL(0x80A14728u, hle_ActivePhysics_AddToList);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A14760: daEnHanachan_c::initializeState_Walk (its StateID's, sinit) */
static void enh_initializeState_Walk(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_5_884);
    STFS(R(3) + AC_SPEED_F, 0);
    hle_fn_3_714F0(ctx, base); return;
}

/* 0x80A14770: daEnHanachan_c::finalizeState_Walk (its StateID's, sinit) */
static void enh_finalizeState_Walk(GM_CTX) {
    return;
}

/* 0x80A14780: daEnHanachan_c::executeState_Walk (its StateID's, sinit) */
static void enh_executeState_Walk(GM_CTX) {
    I2_FN(0x80A14780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, ENH_RO_07B8);
    BL(0x80A147B4u, hle_fn_3_70DC0);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80A147C0u, hle_fn_3_70E50);
    R(3) = R(31);
    BL(0x80A147C8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A147D0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    NV_R(28, 0);
    BL(0x80A147DCu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 0);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x80A147F4u, hle_fn_3_70EF0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
        }
    }
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(3) = gm_u8(R(3) + R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    gm_set_u32(sp + 24, R(0));
    R(0) = (int8_t)R(3);
    { uint32_t ea_ = (R(29) + 160); FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(28), 0) == 0) {
            R(3) = R(31) + 492;
            R(4) = sp + 8;
            BL(0x80A14850u, checkWall__5dBc_cFPf_8006FA40);
            if (CMPS(R(3), 0) == 0) {
                skip_16 = 1;
            }
        }
        if (!skip_16) {
            R(3) = gm_u32(R(31) + 2340);
            R(4) = gm_u8(R(31) + 840);
            R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(4) = R(4) ^ 0x1u;
            gm_set_u8(R(31) + 840, (uint8_t)R(4));
            R(0) = R(3) - R(0);
            gm_set_u32(R(31) + 2340, R(0));
        }
    }
    LFS(31, R(29) + 120);
    NV_R(28, R(31) + 1348);
    R(4) = 0;
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(28) + 0);
        FU(1) = FU(31);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A148A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(28);
        NV_R(28, gm_u32(R(28) + 568));
        NV_R(30, R(30) + 1);
    }
    LFS(1, R(31) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(29) + 208);
    R(4) = R(31) + 1348;
    R(5) = 0;
    FS(4, F(1) - F(0));
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(3) = gm_u32(R(31) + 1344);
            R(0) = R(3) + 1;
            if (CMPS(R(5), R(0)) >= 0) break;
            GM_LOOP();
            LFS(3, R(4) + 136);
            R(5) = R(5) + 1;
            LFS(2, R(4) + 132);
            LFS(1, R(4) + 128);
            FS(0, F(3) - F(4));
            STFS(sp + 12, 1);
            STFS(R(4) + 136, 0);
            STFS(sp + 16, 2);
            R(4) = gm_u32(R(4) + 568);
            STFS(sp + 20, 3);
        }
    }
}

/* 0x80A14940: daEnHanachan_c::initializeState_Angry (its StateID's, sinit) */
static void enh_initializeState_Angry(GM_CTX) {
    I2_FN(0x80A14940u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A14958u, hle_fn_3_71610);
    LFS(0, R(31) + 1928);
    LFS(1, R(31) + 1924);
    R(3) = ENH_DATA_E190;
    LFS(2, R(31) + 1920);
    R(5) = sp + 8;
    STFS(sp + 8, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A1498Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = gm_u32(R(31) + 2340);
    R(5) = 0x43300000u;
    R(6) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(3) = R(3) ^ 0x80000000u;
    R(0) = gm_u32(R(31) + 2352);
    gm_set_u32(sp + 28, R(3));
    R(7) = 0x80AD0000u;
    R(3) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(6) + 2136); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(5));
    R(6) = 0;
    LFS(4, R(7) + 1976);
    R(0) = 1;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(3));
    FS(1, F(0) - F(3));
    LFS(2, R(4) + 2188);
    gm_set_u32(sp + 40, R(5));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(1, F(1) * F(2));
    STFS(R(31) + AC_SPEED_X, 4);
    FS(0, F(0) - F(3));
    FU(1) = fctiw_bits(F(1), 1);
    STFS(R(31) + AC_SPEED_Y, 4);
    FS(0, F(0) * F(2));
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
    R(4) = gm_u32(sp + 36);
    FU(0) = fctiw_bits(F(0), 1);
    STFS(R(31) + AC_SPEED_Z, 4);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 52);
    gm_set_u32(R(31) + 2360, R(6));
    gm_set_u32(R(31) + 2340, R(4));
    gm_set_u32(R(31) + 2352, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A14A30: daEnHanachan_c::finalizeState_Angry (its StateID's, sinit) */
static void enh_finalizeState_Angry(GM_CTX) {
    return;
}

/* 0x80A14A40: daEnHanachan_c::executeState_Angry (its StateID's, sinit) */
static void enh_executeState_Angry(GM_CTX) {
    I2_FN(0x80A14A40u);
    NV_R(31, R(3));
    NV_R(30, R(3) + 1348);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1348;
            BL(0x80A14BA8u, hle_fn_800B6DF0);
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = ENH_SID_DUSH;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A14BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(7) = gm_u32(R(31) + 2360);
    R(3) = R(31) + 1348;
    R(8) = 0;
    cr_cmp_s(ctx, 1, (int32_t)R(7), 0);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 8);
        R(5) = R(7) - 8;
        if (CR_BIT(ctx, 1)) {
            R(6) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(4) = 0x80000000u;
                R(0) = R(4) - 2;
                if (CMPS(R(7), R(0)) <= 0) {
                    R(6) = 1;
                }
            }
            if (CMPS(R(6), 0) != 0) {
                R(0) = R(5) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPS(R(5), 0) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(3) + 568);
                        R(8) = R(8) + 8;
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(4) = gm_u32(R(31) + 2360);
        R(0) = R(4) - R(8);
        ctx->ctr = R(0);
        if (CMPS(R(8), R(4)) < 0) {
            for (;;) {
                R(3) = gm_u32(R(3) + 568);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A14B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 2360);
    R(3) = gm_u32(R(31) + 1344);
    R(4) = R(4) + 1;
    gm_set_u32(R(31) + 2360, R(4));
    R(0) = R(3) + 1;
    if (CMPS(R(4), R(0)) >= 0) {
        R(3) = 70;
        R(0) = 2;
        st16(base, (R(31) + 1280), R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = 10;
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80A14BF0: daEnHanachan_c::initializeState_Dush (its StateID's, sinit) */
static void enh_initializeState_Dush(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 75;
    LFS(0, F_1_848);
    STFS(R(3) + AC_SPEED_F, 0);
    gm_set_u32(R(3) + 2372, R(0));
}

/* 0x80A14C10: daEnHanachan_c::finalizeState_Dush (its StateID's, sinit) */
static void enh_finalizeState_Dush(GM_CTX) {
    return;
}

/* 0x80A14C20: daEnHanachan_c::executeState_Dush (its StateID's, sinit) */
static void enh_executeState_Dush(GM_CTX) {
    I2_FN(0x80A14C20u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENH_RO_07B8);
    NV_R(30, R(3));
    BL(0x80A14C54u, hle_fn_3_70DC0);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x80A14C60u, hle_fn_3_70E50);
    R(3) = R(30);
    BL(0x80A14C68u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A14C70u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + 492;
    NV_R(28, 0);
    BL(0x80A14C7Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 0);
        R(3) = R(30);
        STFS(R(30) + AC_SPEED_Y, 0);
        BL(0x80A14C94u, hle_fn_3_70EF0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 2372);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 2372, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(30);
            R(4) = R(30) + AC_POS_X;
            BL(0x80A14CC4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = gm_u8(R(30) + 840);
            if (CMPS(R(0), R(3)) != 0) {
                R(3) = gm_u32(R(30) + 2340);
                R(0) = R(0) ^ 0x1u;
                gm_set_u8(R(30) + 840, (uint8_t)R(0));
                R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                R(0) = R(3) - R(0);
                gm_set_u32(R(30) + 2340, R(0));
            }
            R(0) = 75;
            gm_set_u32(R(30) + 2372, R(0));
        } else {
            R(4) = gm_u8(R(30) + 840);
            R(3) = D_8042C1A0;
            R(0) = 0x43300000u;
            R(3) = gm_u8(R(3) + R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            gm_set_u32(sp + 24, R(0));
            R(0) = (int8_t)R(3);
            { uint32_t ea_ = (R(31) + 160); FU(1) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            STFS(sp + 8, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30) + 492;
                R(4) = sp + 8;
                BL(0x80A14D3Cu, checkWall__5dBc_cFPf_8006FA40);
                if (CMPS(R(3), 0) == 0) {
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                R(3) = gm_u32(R(30) + 2340);
                R(4) = gm_u8(R(30) + 840);
                R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                R(4) = R(4) ^ 0x1u;
                gm_set_u8(R(30) + 840, (uint8_t)R(4));
                R(0) = R(3) - R(0);
                gm_set_u32(R(30) + 2340, R(0));
            }
        }
    }
    LFS(31, R(31) + 120);
    NV_R(28, R(30) + 1348);
    R(4) = 0;
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(28) + 0);
        FU(1) = FU(31);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(28);
        NV_R(28, gm_u32(R(28) + 568));
        NV_R(29, R(29) + 1);
    }
    LFS(1, R(30) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + 208);
    R(4) = R(30) + 1348;
    R(5) = 0;
    FS(4, F(1) - F(0));
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(3) = gm_u32(R(30) + 1344);
            R(0) = R(3) + 1;
            if (CMPS(R(5), R(0)) >= 0) break;
            GM_LOOP();
            LFS(3, R(4) + 136);
            R(5) = R(5) + 1;
            LFS(2, R(4) + 132);
            LFS(1, R(4) + 128);
            FS(0, F(3) - F(4));
            STFS(sp + 12, 1);
            STFS(R(4) + 136, 0);
            STFS(sp + 16, 2);
            R(4) = gm_u32(R(4) + 568);
            STFS(sp + 20, 3);
        }
    }
}

/* 0x80A14E30: daEnHanachan_c::initializeState_Down (its StateID's, sinit) */
static void enh_initializeState_Down(GM_CTX) {
    I2_FN(0x80A14E30u);
    NV_R(29, R(3));
    BL(0x80A14E50u, hle_fn_3_71610);
    NV_R(31, R(29) + 1348);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14E70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
    R(3) = 0;
    R(0) = 1;
    gm_set_u32(R(29) + 2364, R(3));
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80A14EC0: daEnHanachan_c::finalizeState_Down (its StateID's, sinit) */
static void enh_finalizeState_Down(GM_CTX) {
    return;
}

/* 0x80A14ED0: daEnHanachan_c::executeState_Down (its StateID's, sinit) */
static void enh_executeState_Down(GM_CTX) {
    I2_FN(0x80A14ED0u);
    NV_R(31, R(3));
    NV_R(30, R(3) + 1348);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 8);
        R(3) = R(30) + 8;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A14F0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2364);
        if (CMPS(R(29), R(0)) < 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 56);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A14F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = ENH_SID_RECOVER;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A15078u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(7) = gm_u32(R(31) + 2364);
    R(3) = R(31) + 1348;
    R(8) = 0;
    cr_cmp_s(ctx, 1, (int32_t)R(7), 0);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 8);
        R(5) = R(7) - 8;
        if (CR_BIT(ctx, 1)) {
            R(6) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(4) = 0x80000000u;
                R(0) = R(4) - 2;
                if (CMPS(R(7), R(0)) <= 0) {
                    R(6) = 1;
                }
            }
            if (CMPS(R(6), 0) != 0) {
                R(0) = R(5) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPS(R(5), 0) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(3) + 568);
                        R(8) = R(8) + 8;
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(4) = gm_u32(R(31) + 2364);
        R(0) = R(4) - R(8);
        ctx->ctr = R(0);
        if (CMPS(R(8), R(4)) < 0) {
            for (;;) {
                R(3) = gm_u32(R(3) + 568);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A15014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 2364);
    R(3) = gm_u32(R(31) + 1344);
    R(4) = R(4) + 1;
    gm_set_u32(R(31) + 2364, R(4));
    R(0) = R(3) + 1;
    if (CMPS(R(4), R(0)) >= 0) {
        R(3) = 90;
        R(0) = 2;
        st16(base, (R(31) + 1280), R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = 10;
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80A150A0: daEnHanachan_c::initializeState_Recover (its StateID's, sinit) */
static void enh_initializeState_Recover(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 2368, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80A150C0: daEnHanachan_c::finalizeState_Recover (its StateID's, sinit) */
static void enh_finalizeState_Recover(GM_CTX) {
    return;
}

/* 0x80A150D0: daEnHanachan_c::executeState_Recover (its StateID's, sinit) */
static void enh_executeState_Recover(GM_CTX) {
    I2_FN(0x80A150D0u);
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(4) = R(3) + 1;
        if (CMPS(R(30), R(4)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(31) + 8);
        R(3) = R(31) + 8;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1510Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 2368);
        if (CMPS(R(30), R(0)) < 0) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1512Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(29) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = ENH_SID_DUSH;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A151C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(29) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = gm_u32(R(29) + 2368);
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 2368, R(0));
    if (CMPS(R(0), R(4)) >= 0) {
        R(3) = 40;
        R(0) = 2;
        st16(base, (R(29) + 1280), R(3));
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    R(0) = 10;
    st16(base, (R(29) + 1280), R(0));
}

/* 0x80A151E0: daEnHanachan_c::initializeState_DieFall (vtable 0x80AEDCE0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A151E0u);
    NV_R(31, R(3));
    BL(0x80A151F8u, hle_fn_3_71610);
    R(5) = R(31) + 1348;
    R(6) = 0;
    R(4) = 0x80AF0000u;
    for (;;) {
        R(3) = gm_u32(R(31) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(6), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(4) - 8996);
        R(6) = R(6) + 1;
        STFS(R(5) + 136, 0);
        R(5) = gm_u32(R(5) + 568);
    }
    R(5) = gm_u32(R(31) + 1064);
    R(0) = 0;
    R(6) = gm_u8(R(31) + 1073);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u32(R(31) + 2364, R(0));
    R(6) = (int8_t)R(6);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(3) = gm_u32(R(3) - 24496);
            R(4) = R(31);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x80A1526Cu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPS(R(6), 50) == 0) {
                R(3) = 0x80430000u;
                R(4) = 0x80AD0000u;
                R(6) = 0x80AD0000u;
                LFS(1, F_0_7B8);
                R(3) = gm_u32(R(3) - 24496);
                R(4) = R(31);
                LFS(2, F_24);
                BL(0x80A15298u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A152ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A152D0: daEnHanachan_c::finalizeState_DieFall (vtable 0x80AEDCE0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x80A152E0: daEnHanachan_c::executeState_DieFall (vtable 0x80AEDCE0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A152E0u);
    NV_R(31, R(3));
    NV_R(30, R(3) + 1348);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 8);
        R(3) = R(30) + 8;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A1531Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2364);
        if (CMPS(R(29), R(0)) < 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 68);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A1533Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x80A15478u, hle_Delete__13dStageActor_cFUc);
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(7) = gm_u32(R(31) + 2364);
    R(3) = R(31) + 1348;
    R(8) = 0;
    cr_cmp_s(ctx, 1, (int32_t)R(7), 0);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 8);
        R(5) = R(7) - 8;
        if (CR_BIT(ctx, 1)) {
            R(6) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(4) = 0x80000000u;
                R(0) = R(4) - 2;
                if (CMPS(R(7), R(0)) <= 0) {
                    R(6) = 1;
                }
            }
            if (CMPS(R(6), 0) != 0) {
                R(0) = R(5) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPS(R(5), 0) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(3) + 568);
                        R(8) = R(8) + 8;
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        R(3) = gm_u32(R(3) + 568);
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(4) = gm_u32(R(31) + 2364);
        R(0) = R(4) - R(8);
        ctx->ctr = R(0);
        if (CMPS(R(8), R(4)) < 0) {
            for (;;) {
                R(3) = gm_u32(R(3) + 568);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 64);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A15424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 2364);
    R(3) = gm_u32(R(31) + 1344);
    R(4) = R(4) + 1;
    gm_set_u32(R(31) + 2364, R(4));
    R(0) = R(3) + 1;
    if (CMPS(R(4), R(0)) >= 0) {
        R(3) = 180;
        R(0) = 2;
        st16(base, (R(31) + 1280), R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = 7;
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80A154A0: daEnHanachan_c::finalUpdate (vtable 0x80AEDCE0 + 0x5C) */
static void enh_finalUpdate(GM_CTX) {
    hle_fn_3_70CB0(ctx, base); return;
}

/* 0x80A154B0: daEnHanachan_c::yoshifumiSE (vtable 0x80AEDCE0 + 0x278; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_yoshifumiSE(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 608);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A154C0: daEnHanachan_c::spinfumiSE (vtable 0x80AEDCE0 + 0x268; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_spinfumiSE(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 608);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A154D0: daEnHanachan_c::FumiScoreSet (vtable 0x80AEDCE0 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x80A154E0: daEnHanachan_c::hitCallback_Ice (vtable 0x80AEDCE0 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A154E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 548);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A15514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A15524u, hle_fn_80097EA0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 0;
}

/* 0x80A15550: daEnHanachan_c::hitCallback_Fire (vtable 0x80AEDCE0 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A15550u);
    BL(0x80A15560u, fn_80097E50);
    R(3) = 0;
}

/* 0x80A15580: daEnHanachan_c::hitCallback_Spin (vtable 0x80AEDCE0 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enh_hitCallback_Spin(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A15590: daEnHanachan_c::dtor (vtable 0x80AEDCE0 + 0x48) */
static void enh_dtor(GM_CTX) {
    I2_FN(0x80A15590u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    R(5) = 12;
    R(4) = D_809A2EE0;
    R(6) = 5;
    R(3) = R(3) + 2376;
    BL(0x80A155D4u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(28); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(31); R(30) = a_ + 0x2B0u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(30) + 0, R(4));
            BL(0x80A155F8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80A1560Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x278u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A1561Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31) + 196;
            R(4) = D_803158D8;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A15638u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            BL(0x80A15640u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            R(4) = -1;
            BL(0x80A1564Cu, hle___dt__13ActivePhysicsFv);
            R(3) = R(31) + 196;
            R(4) = -1;
            BL(0x80A15658u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(31); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A15668u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(31) + 8;
            R(4) = -1;
            BL(0x80A15674u, hle___dt__Q23m3d5mdl_cFv);
        }
    }
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x80A15680u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80A1568Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80A1569Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80A156C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enh_sinit(GM_CTX) {
    I2_FN(0x80A156C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, ENH_PROFILE);
    R(3) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 704));
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENH_BSS_5938);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 920;
    R(10) = gm_u32(R(29) + 716);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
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
    BL(0x80A15744u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, ENH_DATA_E15C);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80A10000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 23440;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A157ACu, __register_global_object_809A2E40);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x80A1580Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 23440;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A15868u, __register_global_object_809A2E40);
    R(3) = R(29) + 776;
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x80A158C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 23440;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A15924u, __register_global_object_809A2E40);
    R(3) = R(29) + 812;
    R(6) = R(29) + 824;
    R(5) = R(29) + 836;
    NV_R(27, gm_u32(R(29) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 836);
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
    BL(0x80A15984u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 23440;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80A159E0u, __register_global_object_809A2E40);
    R(3) = R(29) + 848;
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    NV_R(27, gm_u32(R(29) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 860);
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
    BL(0x80A15A40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 23440;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80A15A9Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 884;
    R(4) = R(29) + 896;
    R(3) = R(29) + 908;
    R(11) = gm_u32(R(29) + 884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1080);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 908);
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
    BL(0x80A15AF8u, hle_fn_3_72E80);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80A15B08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ENH_DATA_E128;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A15BF0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x80A15B74u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80A15C50: not read further (by use): no calls */
static void enh_15c50(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e7_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en07) */
GM_HLE_INT (fn_3_61380, A(0), EG_SIZE) { eg_build(GM_PASS); }
GM_HLE_INT (fn_3_61450, A(0), EG_SIZE) { eg_4220(GM_PASS); }
GM_HLE_INT (fn_3_61460, A(0), EG_SIZE) { eg_create(GM_PASS); }
GM_HLE_VOID(fn_3_61730, A(0), EG_SIZE) { eg_noop_4500(GM_PASS); }
GM_HLE_VOID(fn_3_61740, A(0), EG_SIZE) { eg_createModel_4510(GM_PASS); }
GM_HLE_INT (fn_3_61830, A(0), EG_SIZE) { eg_execute(GM_PASS); }
GM_HLE_VOID(fn_3_61910, A(0), EG_SIZE) { eg_noop_46e0(GM_PASS); }
GM_HLE_INT (fn_3_61920, A(0), EG_SIZE) { eg_draw(GM_PASS); }
GM_HLE_INT (fn_3_61950, A(0), EG_SIZE) { eg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_61980, A(0), EG_SIZE) { eg_noop_4750(GM_PASS); }
GM_HLE_VOID(fn_3_61990, A(0), EG_SIZE) { eg_setAnim_4760(GM_PASS); }
GM_HLE_VOID(fn_3_61A30, A(0), EG_SIZE) { eg_4800(GM_PASS); }
GM_HLE_VOID(fn_3_61A70, A(0), EG_SIZE) { eg_4840(GM_PASS); }
GM_HLE_VOID(fn_3_61AC0, A(0), EG_SIZE) { eg_4890(GM_PASS); }
GM_HLE_VOID(fn_3_61B10, A(0), EG_SIZE) { eg_calcModel_48e0(GM_PASS); }
GM_HLE_VOID(fn_3_61C70, A(0), EG_SIZE) { eg_4a40(GM_PASS); }
GM_HLE_VOID(fn_3_61CA0, A(0), EG_SIZE) { eg_4a70(GM_PASS); }
GM_HLE_VOID(fn_3_61D20, A(0), EG_SIZE) { eg_4af0(GM_PASS); }
GM_HLE_VOID(fn_3_61D60, A(0), EG_SIZE) { eg_noop_4b30(GM_PASS); }
GM_HLE_VOID(fn_3_61D70, A(0), EG_SIZE) { eg_4b40(GM_PASS); }
GM_HLE_INT (fn_3_61DC0, A(0), EG_SIZE) { eg_4b90(GM_PASS); }
GM_HLE_INT (fn_3_61E30, A(0), EG_SIZE) { eg_4c00(GM_PASS); }
GM_HLE_INT (fn_3_61EA0, A(0), EG_SIZE) { eg_4c70(GM_PASS); }
GM_HLE_VOID(fn_3_61F40, A(0), EG_SIZE) { eg_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_61F50, A(0), EG_SIZE) { eg_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_61F60, A(0), EG_SIZE) { eg_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_620E0, A(0), EG_SIZE) { eg_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_620F0, A(0), EG_SIZE) { eg_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_62290, A(0), EG_SIZE) { eg_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_624B0, A(0), EG_SIZE) { eg_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_62580, A(0), EG_SIZE) { eg_noop_5350(GM_PASS); }
GM_HLE_VOID(fn_3_62590, A(0), EG_SIZE) { eg_noop_5360(GM_PASS); }
GM_HLE_VOID(fn_3_625A0, A(0), EG_SIZE) { eg_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_625B0, A(0), EG_SIZE) { eg_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_62660, A(0), EG_SIZE) { eg_initializeState_SwimReady(GM_PASS); }
GM_HLE_VOID(fn_3_626E0, A(0), EG_SIZE) { eg_noop_54b0(GM_PASS); }
GM_HLE_VOID(fn_3_626F0, A(0), EG_SIZE) { eg_finalizeState_SwimReady(GM_PASS); }
GM_HLE_VOID(fn_3_62700, A(0), EG_SIZE) { eg_executeState_SwimReady(GM_PASS); }
GM_HLE_VOID(fn_3_627F0, A(0), EG_SIZE) { eg_noop_55c0(GM_PASS); }
GM_HLE_VOID(fn_3_62800, A(0), EG_SIZE) { eg_initializeState_SwimUp(GM_PASS); }
GM_HLE_VOID(fn_3_62930, A(0), EG_SIZE) { eg_finalizeState_SwimUp(GM_PASS); }
GM_HLE_VOID(fn_3_62940, A(0), EG_SIZE) { eg_executeState_SwimUp(GM_PASS); }
GM_HLE_VOID(fn_3_62A80, A(0), EG_SIZE) { eg_initializeState_SwimWait(GM_PASS); }
GM_HLE_VOID(fn_3_62B10, A(0), EG_SIZE) { eg_finalizeState_SwimWait(GM_PASS); }
GM_HLE_VOID(fn_3_62B20, A(0), EG_SIZE) { eg_executeState_SwimWait(GM_PASS); }
GM_HLE_VOID(fn_3_62C80, A(0), EG_SIZE) { eg_initializeState_SwimDown(GM_PASS); }
GM_HLE_VOID(fn_3_62D20, A(0), EG_SIZE) { eg_finalizeState_SwimDown(GM_PASS); }
GM_HLE_VOID(fn_3_62D30, A(0), EG_SIZE) { eg_executeState_SwimDown(GM_PASS); }
GM_HLE_INT (fn_3_62E50, A(0), EG_SIZE) { eg_5c20(GM_PASS); }
GM_HLE_VOID(fn_3_62E60, A(0), EG_SIZE) { eg_initializeState_SwimDown_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_62E80, A(0), EG_SIZE) { eg_finalizeState_SwimDown_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_62E90, A(0), EG_SIZE) { eg_executeState_SwimDown_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_62FA0, A(0), EG_SIZE) { eg_initializeState_RestReady(GM_PASS); }
GM_HLE_VOID(fn_3_62FD0, A(0), EG_SIZE) { eg_finalizeState_RestReady(GM_PASS); }
GM_HLE_VOID(fn_3_62FE0, A(0), EG_SIZE) { eg_executeState_RestReady(GM_PASS); }
GM_HLE_VOID(fn_3_630F0, A(0), EG_SIZE) { eg_initializeState_Rest(GM_PASS); }
GM_HLE_VOID(fn_3_63170, A(0), EG_SIZE) { eg_finalizeState_Rest(GM_PASS); }
GM_HLE_VOID(fn_3_63180, A(0), EG_SIZE) { eg_executeState_Rest(GM_PASS); }
GM_HLE_VOID(fn_3_63280, A(0), EG_SIZE) { eg_noop_6050(GM_PASS); }
GM_HLE_VOID(fn_3_63290, A(0), EG_SIZE) { eg_noop_6060(GM_PASS); }
GM_HLE_VOID(fn_3_632A0, A(0), EG_SIZE) { eg_thunk_6070(GM_PASS); }
GM_HLE_VOID(fn_3_632B0, A(0), EG_SIZE) { eg_initializeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_63320, A(0), EG_SIZE) { eg_finalizeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_63380, A(0), EG_SIZE) { eg_noop_6150(GM_PASS); }
GM_HLE_VOID(fn_3_63390, A(0), EG_SIZE) { eg_executeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_63470, A(0), EG_SIZE) { eg_initializeState_InDokan(GM_PASS); }
GM_HLE_VOID(fn_3_634D0, A(0), EG_SIZE) { eg_finalizeState_InDokan(GM_PASS); }
GM_HLE_VOID(fn_3_634E0, A(0), EG_SIZE) { eg_executeState_InDokan(GM_PASS); }
GM_HLE_VOID(fn_3_636D0, A(0), EG_SIZE) { eg_initializeState_SetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_636E0, A(0), EG_SIZE) { eg_finalizeState_SetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_636F0, A(0), EG_SIZE) { eg_executeState_SetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_637E0, A(0), EG_SIZE) { eg_initializeState_SetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_637F0, A(0), EG_SIZE) { eg_finalizeState_SetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_63800, A(0), EG_SIZE) { eg_executeState_SetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_63920, A(0), EG_SIZE) { eg_initializeState_SetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63930, A(0), EG_SIZE) { eg_finalizeState_SetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63940, A(0), EG_SIZE) { eg_executeState_SetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63A60, A(0), EG_SIZE) { eg_initializeState_CancelSetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_63A70, A(0), EG_SIZE) { eg_finalizeState_CancelSetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_63A80, A(0), EG_SIZE) { eg_executeState_CancelSetUp_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_63B00, A(0), EG_SIZE) { eg_initializeState_CancelSetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_63B10, A(0), EG_SIZE) { eg_finalizeState_CancelSetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_63B20, A(0), EG_SIZE) { eg_executeState_CancelSetUp_Right(GM_PASS); }
GM_HLE_VOID(fn_3_63BD0, A(0), EG_SIZE) { eg_initializeState_CancelSetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63BE0, A(0), EG_SIZE) { eg_finalizeState_CancelSetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63BF0, A(0), EG_SIZE) { eg_executeState_CancelSetUp_Left(GM_PASS); }
GM_HLE_VOID(fn_3_63CA0, A(0), EG_SIZE) { eg_initializeState_InDokan_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_63CD0, A(0), EG_SIZE) { eg_finalizeState_InDokan_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_63CE0, A(0), EG_SIZE) { eg_executeState_InDokan_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_63D50, A(0), EG_SIZE) { eg_initializeState_ShootReady(GM_PASS); }
GM_HLE_VOID(fn_3_63D60, A(0), EG_SIZE) { eg_finalizeState_ShootReady(GM_PASS); }
GM_HLE_VOID(fn_3_63D70, A(0), EG_SIZE) { eg_executeState_ShootReady(GM_PASS); }
GM_HLE_VOID(fn_3_63DF0, A(0), EG_SIZE) { eg_initializeState_Shoot(GM_PASS); }
GM_HLE_VOID(fn_3_63EA0, A(0), EG_SIZE) { eg_playSound_6c70(GM_PASS); }
GM_HLE_VOID(fn_3_63EF0, A(0), EG_SIZE) { eg_finalizeState_Shoot(GM_PASS); }
GM_HLE_VOID(fn_3_63F00, A(0), EG_SIZE) { eg_executeState_Shoot(GM_PASS); }
GM_HLE_VOID(fn_3_64090, A(0), EG_SIZE) { eg_initializeState_ShootEd(GM_PASS); }
GM_HLE_VOID(fn_3_640F0, A(0), EG_SIZE) { eg_finalizeState_ShootEd(GM_PASS); }
GM_HLE_VOID(fn_3_64100, A(0), EG_SIZE) { eg_executeState_ShootEd(GM_PASS); }
GM_HLE_VOID(fn_3_64280, A(0), EG_SIZE) { eg_sinit(GM_PASS); }
GM_HLE_INT (fn_3_65320, A(0), EG_SIZE) { eg_80f0(GM_PASS); }
GM_HLE_INT (fn_3_65610, A(0), EGC_SIZE) { egc_build(GM_PASS); }
GM_HLE_INT (fn_3_656B0, A(0), EGC_SIZE) { egc_create(GM_PASS); }
GM_HLE_VOID(fn_3_65760, A(0), EGC_SIZE) { egc_createModel_8530(GM_PASS); }
GM_HLE_INT (fn_3_65850, A(0), EGC_SIZE) { egc_execute(GM_PASS); }
GM_HLE_INT (fn_3_658B0, A(0), EGC_SIZE) { egc_draw(GM_PASS); }
GM_HLE_INT (fn_3_65A40, A(0), EGC_SIZE) { egc_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_65A90, A(0), EGC_SIZE) { egc_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_65AC0, A(0), EGC_SIZE) { egc_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_65AF0, A(0), EGC_SIZE) { egc_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_65BA0, A(0), EGC_SIZE) { egc_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_65BF0, A(0), EGC_SIZE) { egc_89c0(GM_PASS); }
GM_HLE_VOID(fn_3_65C50, A(0), EGC_SIZE) { egc_setAnim_8a20(GM_PASS); }
GM_HLE_VOID(fn_3_65CD0, A(0), EGC_SIZE) { egc_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_65CE0, A(0), EGC_SIZE) { egc_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_65CF0, A(0), EGC_SIZE) { egc_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_65D00, A(0), EGC_SIZE) { egc_initializeState_DieSmoke(GM_PASS); }
GM_HLE_VOID(fn_3_65D70, A(0), EGC_SIZE) { egc_finalizeState_DieSmoke(GM_PASS); }
GM_HLE_VOID(fn_3_65D80, A(0), EGC_SIZE) { egc_executeState_DieSmoke(GM_PASS); }
GM_HLE_VOID(fn_3_65D90, A(0), EGC_SIZE) { egc_initializeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_3_65E10, A(0), EGC_SIZE) { egc_finalizeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_3_65E20, A(0), EGC_SIZE) { egc_executeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_3_65E30, A(0), EGC_SIZE) { egc_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_65E90, A(0), EGC_SIZE) { egc_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_65EA0, A(0), EGC_SIZE) { egc_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_65FD0, A(0), EGC_SIZE) { egc_initializeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_65FF0, A(0), EGC_SIZE) { egc_finalizeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_66010, A(0), EGC_SIZE) { egc_executeState_Hide(GM_PASS); }
GM_HLE_INT (fn_3_66020, A(0), EGC_SIZE) { egc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_660B0, A(0), EGC_SIZE) { egc_sinit(GM_PASS); }
GM_HLE_INT (fn_3_66590, A(0), EGC_SIZE) { egc_9360(GM_PASS); }
GM_HLE_INT (fn_3_665A0, A(0), EGC_SIZE) { egc_9370(GM_PASS); }
GM_HLE_INT (fn_3_66890, A(0), EGJ_SIZE) { egj_build(GM_PASS); }
GM_HLE_INT (fn_3_668E0, A(0), EGJ_SIZE) { egj_create(GM_PASS); }
GM_HLE_INT (fn_3_668F0, A(0), EGJ_SIZE) { egj_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_66950, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_66980, A(0), EN_SIZE) { en_ctor(GM_PASS); }
GM_HLE_INT (fn_3_66B10, A(0), EN_SIZE) { en_mvtC378_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_66B50, A(0), EN_SIZE) { en_9920(GM_PASS); }
GM_HLE_INT (fn_3_66B90, A(0), EN_SIZE) { en_m3d_banm_dtor(GM_PASS); }
GM_HLE_INT (fn_3_66BF0, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (fn_3_66EE0, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_VOID(fn_3_66FC0, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_INT (fn_3_67280, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_672E0, A(0), EN_SIZE) { en_createModel_a0b0(GM_PASS); }
GM_HLE_VOID(fn_3_67720, A(0), EN_SIZE) { en_mvtC378_C(GM_PASS); }
GM_HLE_VOID(fn_3_677C0, A(0), EN_SIZE) { en_a590(GM_PASS); }
GM_HLE_VOID(fn_3_67850, A(0), EN_SIZE) { en_a620(GM_PASS); }
GM_HLE_VOID(fn_3_678E0, A(0), EN_SIZE) { en_a6b0(GM_PASS); }
GM_HLE_INT (fn_3_67970, A(0), EN_SIZE) { en_a740(GM_PASS); }
GM_HLE_INT (fn_3_679F0, A(0), EN_SIZE) { en_a7c0(GM_PASS); }
GM_HLE_VOID(fn_3_67A50, A(0), EN_SIZE) { en_a820(GM_PASS); }
GM_HLE_INT (fn_3_67C60, A(0), EN_SIZE) { en_aa30(GM_PASS); }
GM_HLE_VOID(fn_3_67D80, A(0), EN_SIZE) { en_ab50(GM_PASS); }
GM_HLE_INT (fn_3_67E50, A(0), EN_SIZE) { en_ac20(GM_PASS); }
GM_HLE_VOID(fn_3_68080, A(0), EN_SIZE) { en_ae50(GM_PASS); }
GM_HLE_INT (fn_3_681B0, A(0), EN_SIZE) { en_af80(GM_PASS); }
GM_HLE_INT (fn_3_68290, A(0), EN_SIZE) { en_b060(GM_PASS); }
GM_HLE_VOID(fn_3_682E0, A(0), EN_SIZE) { en_b0b0(GM_PASS); }
GM_HLE_INT (fn_3_68370, A(0), EN_SIZE) { en_b140(GM_PASS); }
GM_HLE_VOID(fn_3_68400, A(0), EN_SIZE) { en_b1d0(GM_PASS); }
GM_HLE_VOID(fn_3_68760, A(0), EN_SIZE) { en_b530(GM_PASS); }
GM_HLE_VOID(fn_3_68800, A(0), EN_SIZE) { en_initializeState_Check(GM_PASS); }
GM_HLE_VOID(fn_3_68810, A(0), EN_SIZE) { en_finalizeState_Check(GM_PASS); }
GM_HLE_VOID(fn_3_68820, A(0), EN_SIZE) { e7_selftest(GM_PASS); en_executeState_Check(GM_PASS); }
GM_HLE_VOID(fn_3_68860, A(0), EN_SIZE) { en_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_68880, A(0), EN_SIZE) { en_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_68890, A(0), EN_SIZE) { en_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_688D0, A(0), EN_SIZE) { en_initializeState_Flagdown(GM_PASS); }
GM_HLE_VOID(fn_3_68950, A(0), EN_SIZE) { en_finalizeState_Flagdown(GM_PASS); }
GM_HLE_VOID(fn_3_68960, A(0), EN_SIZE) { en_executeState_Flagdown(GM_PASS); }
GM_HLE_VOID(fn_3_68A50, A(0), EN_SIZE) { en_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_68A60, A(0), EN_SIZE) { en_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_68A70, A(0), EN_SIZE) { en_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_68A80, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_68B90, A(0), EN_SIZE) { en_noop_b960(GM_PASS); }
GM_HLE_INT (fn_3_68BA0, A(0), EN_SIZE) { en_m3d_banm_getType_b970(GM_PASS); }
GM_HLE_VOID(fn_3_68BB0, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_3_690A0, A(0), EGBU_SIZE) { egbu_build(GM_PASS); }
GM_HLE_VOID(fn_3_69180, A(0), EGBU_SIZE) { egbu_createModel_bf50(GM_PASS); }
GM_HLE_VOID(fn_3_69360, A(0), EGBU_SIZE) { egbu_c130(GM_PASS); }
GM_HLE_VOID(fn_3_69410, A(0), EGBU_SIZE) { egbu_c1e0(GM_PASS); }
GM_HLE_INT (fn_3_69430, A(0), EGBU_SIZE) { egbu_preDraw(GM_PASS); }
GM_HLE_VOID(fn_3_694B0, A(0), EGBU_SIZE) { egbu_c280(GM_PASS); }
GM_HLE_VOID(fn_3_69510, A(0), EGBU_SIZE) { egbu_c2e0(GM_PASS); }
GM_HLE_VOID(fn_3_69580, A(0), EGBU_SIZE) { egbu_c350(GM_PASS); }
GM_HLE_VOID(fn_3_696B0, A(0), EGBU_SIZE) { egbu_c480(GM_PASS); }
GM_HLE_VOID(fn_3_697F0, A(0), EGBU_SIZE) { egbu_c5c0(GM_PASS); }
GM_HLE_VOID(fn_3_69910, A(0), EGBU_SIZE) { egbu_c6e0(GM_PASS); }
GM_HLE_VOID(fn_3_69A50, A(0), EGBU_SIZE) { egbu_c820(GM_PASS); }
GM_HLE_VOID(fn_3_69B80, A(0), EGBU_SIZE) { egbu_c950(GM_PASS); }
GM_HLE_VOID(fn_3_69BD0, A(0), EGBU_SIZE) { egbu_noop_c9a0(GM_PASS); }
GM_HLE_VOID(fn_3_69BE0, A(0), EGBU_SIZE) { egbu_c9b0(GM_PASS); }
GM_HLE_VOID(fn_3_69D20, A(0), EGBU_SIZE) { egbu_caf0(GM_PASS); }
GM_HLE_VOID(fn_3_69D30, A(0), EGBU_SIZE) { egbu_noop_cb00(GM_PASS); }
GM_HLE_VOID(fn_3_69D40, A(0), EGBU_SIZE) { egbu_cb10(GM_PASS); }
GM_HLE_INT (fn_3_69DE0, A(0), EGBU_SIZE) { egbu_cbb0(GM_PASS); }
GM_HLE_VOID(fn_3_69DF0, A(0), EGBU_SIZE) { egbu_noop_cbc0(GM_PASS); }
GM_HLE_VOID(fn_3_69E00, A(0), EGBU_SIZE) { egbu_cbd0(GM_PASS); }
GM_HLE_INT (fn_3_69E10, A(0), EGBU_SIZE) { egbu_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_69E40, A(0), EGBU_SIZE) { egbu_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_69E70, A(0), EGBU_SIZE) { egbu_YoshiDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_69E80, A(0), EGBU_SIZE) { egbu_EnDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_69E90, A(0), EGBU_SIZE) { egbu_cc60(GM_PASS); }
GM_HLE_VOID(fn_3_69EA0, A(0), EGBU_SIZE) { egbu_cc70(GM_PASS); }
GM_HLE_VOID(fn_3_69ED0, A(0), EGBU_SIZE) { egbu_cca0(GM_PASS); }
GM_HLE_VOID(fn_3_69F00, A(0), EGBU_SIZE) { egbu_ccd0(GM_PASS); }
GM_HLE_INT (fn_3_69F20, A(0), EGBU_SIZE) { egbu_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_69FC0, A(0), EGBU_SIZE) { egbu_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6A260, A(0), EGBU_SIZE) { egbu_d030(GM_PASS); }
GM_HLE_INT (fn_3_6A270, A(0), EGBU_SIZE) { egbu_d040(GM_PASS); }
GM_HLE_INT (fn_3_6A560, A(0), ENGBU_SIZE) { engbu_build(GM_PASS); }
GM_HLE_VOID(fn_3_6A640, A(0), ENGBU_SIZE) { engbu_createModel_d410(GM_PASS); }
GM_HLE_VOID(fn_3_6A820, A(0), ENGBU_SIZE) { engbu_d5f0(GM_PASS); }
GM_HLE_INT (fn_3_6A8D0, A(0), ENGBU_SIZE) { engbu_preDraw(GM_PASS); }
GM_HLE_VOID(fn_3_6A950, A(0), ENGBU_SIZE) { engbu_d720(GM_PASS); }
GM_HLE_VOID(fn_3_6A970, A(0), ENGBU_SIZE) { engbu_d740(GM_PASS); }
GM_HLE_VOID(fn_3_6A9E0, A(0), ENGBU_SIZE) { engbu_d7b0(GM_PASS); }
GM_HLE_VOID(fn_3_6AA40, A(0), ENGBU_SIZE) { engbu_d810(GM_PASS); }
GM_HLE_VOID(fn_3_6AB70, A(0), ENGBU_SIZE) { engbu_d940(GM_PASS); }
GM_HLE_VOID(fn_3_6ACB0, A(0), ENGBU_SIZE) { engbu_da80(GM_PASS); }
GM_HLE_VOID(fn_3_6ADD0, A(0), ENGBU_SIZE) { engbu_dba0(GM_PASS); }
GM_HLE_VOID(fn_3_6AF10, A(0), ENGBU_SIZE) { engbu_dce0(GM_PASS); }
GM_HLE_VOID(fn_3_6B040, A(0), ENGBU_SIZE) { engbu_noop_de10(GM_PASS); }
GM_HLE_VOID(fn_3_6B050, A(0), ENGBU_SIZE) { engbu_de20(GM_PASS); }
GM_HLE_VOID(fn_3_6B0A0, A(0), ENGBU_SIZE) { engbu_noop_de70(GM_PASS); }
GM_HLE_VOID(fn_3_6B0B0, A(0), ENGBU_SIZE) { engbu_de80(GM_PASS); }
GM_HLE_VOID(fn_3_6B1F0, A(0), ENGBU_SIZE) { engbu_dfc0(GM_PASS); }
GM_HLE_VOID(fn_3_6B200, A(0), ENGBU_SIZE) { engbu_noop_dfd0(GM_PASS); }
GM_HLE_VOID(fn_3_6B210, A(0), ENGBU_SIZE) { engbu_dfe0(GM_PASS); }
GM_HLE_INT (fn_3_6B2B0, A(0), ENGBU_SIZE) { engbu_e080(GM_PASS); }
GM_HLE_VOID(fn_3_6B2C0, A(0), ENGBU_SIZE) { engbu_e090(GM_PASS); }
GM_HLE_VOID(fn_3_6B2F0, A(0), ENGBU_SIZE) { engbu_e0c0(GM_PASS); }
GM_HLE_VOID(fn_3_6B320, A(0), ENGBU_SIZE) { engbu_e0f0(GM_PASS); }
GM_HLE_INT (fn_3_6B330, A(0), ENGBU_SIZE) { engbu_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6B3D0, A(0), ENGBU_SIZE) { engbu_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6B670, A(0), ENGBU_SIZE) { engbu_e440(GM_PASS); }
GM_HLE_INT (fn_3_6B680, A(0), ENGBU_SIZE) { engbu_e450(GM_PASS); }
GM_HLE_INT (fn_3_6B970, A(0), ENG_SIZE) { eng_build(GM_PASS); }
GM_HLE_INT (fn_3_6BA60, A(0), ENG_SIZE) { eng_create(GM_PASS); }
GM_HLE_INT (fn_3_6BB90, A(0), ENG_SIZE) { eng_execute(GM_PASS); }
GM_HLE_INT (fn_3_6BBE0, A(0), ENG_SIZE) { eng_draw(GM_PASS); }
GM_HLE_INT (fn_3_6BC30, A(0), ENG_SIZE) { eng_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_6BC40, A(0), ENG_SIZE) { eng_calcModel_ea10(GM_PASS); }
GM_HLE_VOID(fn_3_6BD40, A(0), ENG_SIZE) { eng_eb10(GM_PASS); }
GM_HLE_INT (fn_3_6BDA0, A(0), ENG_SIZE) { eng_effect_eb70(GM_PASS); }
GM_HLE_VOID(fn_3_6BFF0, A(0), ENG_SIZE) { eng_createModel_edc0(GM_PASS); }
GM_HLE_VOID(fn_3_6C1E0, A(0), ENG_SIZE) { eng_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6C1F0, A(0), ENG_SIZE) { eng_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6C200, A(0), ENG_SIZE) { eng_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6C2D0, A(0), ENG_SIZE) { eng_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_6C2E0, A(0), ENG_SIZE) { eng_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_6C2F0, A(0), ENG_SIZE) { eng_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_6C370, A(0), ENG_SIZE) { eng_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6C410, A(0), ENG_SIZE) { eng_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6C750, A(0), EGR_SIZE) { egr_build(GM_PASS); }
GM_HLE_VOID(fn_3_6C7D0, A(0), EGR_SIZE) { egr_createModel_f5a0(GM_PASS); }
GM_HLE_INT (fn_3_6C8B0, A(0), EGR_SIZE) { egr_f680(GM_PASS); }
GM_HLE_VOID(fn_3_6C990, A(0), EGR_SIZE) { egr_f760(GM_PASS); }
GM_HLE_VOID(fn_3_6C9C0, A(0), EGR_SIZE) { egr_f790(GM_PASS); }
GM_HLE_INT (fn_3_6CAC0, A(0), EGR_SIZE) { egr_create(GM_PASS); }
GM_HLE_INT (fn_3_6CC30, A(0), EGR_SIZE) { egr_execute(GM_PASS); }
GM_HLE_INT (fn_3_6CD00, A(0), EGR_SIZE) { egr_draw(GM_PASS); }
GM_HLE_INT (fn_3_6CE00, A(0), EGR_SIZE) { egr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_6CE30, A(0), EGR_SIZE) { egr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6CE40, A(0), EGR_SIZE) { egr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6CE50, A(0), EGR_SIZE) { egr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6CF40, A(0), EGR_SIZE) { egr_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_6CF50, A(0), EGR_SIZE) { egr_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_6CF60, A(0), EGR_SIZE) { egr_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_6CFD0, A(0), EGR_SIZE) { egr_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_6CFE0, A(0), EGR_SIZE) { egr_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_6CFF0, A(0), EGR_SIZE) { egr_executeState_Still(GM_PASS); }
GM_HLE_INT (fn_3_6D000, A(0), EGR_SIZE) { egr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6D090, A(0), EGR_SIZE) { egr_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6D490, A(0), EGY_SIZE) { egy_build(GM_PASS); }
GM_HLE_VOID(fn_3_6D510, A(0), EGY_SIZE) { egy_createModel_2e0(GM_PASS); }
GM_HLE_VOID(fn_3_6D5F0, A(0), EGY_SIZE) { egy_103c0(GM_PASS); }
GM_HLE_INT (fn_3_6D620, A(0), EGY_SIZE) { egy_103f0(GM_PASS); }
GM_HLE_INT (fn_3_6D690, A(0), EGY_SIZE) { egy_10460(GM_PASS); }
GM_HLE_INT (fn_3_6D860, A(0), EGY_SIZE) { egy_10630(GM_PASS); }
GM_HLE_VOID(fn_3_6D980, A(0), EGY_SIZE) { egy_10750(GM_PASS); }
GM_HLE_VOID(fn_3_6D9F0, A(0), EGY_SIZE) { egy_107c0(GM_PASS); }
GM_HLE_VOID(fn_3_6DA70, A(0), EGY_SIZE) { egy_10840(GM_PASS); }
GM_HLE_INT (fn_3_6DB60, A(0), EGY_SIZE) { egy_create(GM_PASS); }
GM_HLE_INT (fn_3_6DD00, A(0), EGY_SIZE) { egy_execute(GM_PASS); }
GM_HLE_INT (fn_3_6DDA0, A(0), EGY_SIZE) { egy_draw(GM_PASS); }
GM_HLE_INT (fn_3_6DF10, A(0), EGY_SIZE) { egy_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_6DF70, A(0), EGY_SIZE) { egy_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6DF80, A(0), EGY_SIZE) { egy_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_6DF90, A(0), EGY_SIZE) { egy_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_6E0C0, A(0), EGY_SIZE) { egy_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6E150, A(0), EGY_SIZE) { egy_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6E3E0, A(0), EG2_SIZE) { eg2_build(GM_PASS); }
GM_HLE_INT (fn_3_6E470, A(0), EG2_SIZE) { eg2_create(GM_PASS); }
GM_HLE_VOID(fn_3_6E590, A(0), EG2_SIZE) { eg2_createModel_1360(GM_PASS); }
GM_HLE_INT (fn_3_6E680, A(0), EG2_SIZE) { eg2_draw(GM_PASS); }
GM_HLE_INT (fn_3_6E780, A(0), EG2_SIZE) { eg2_execute(GM_PASS); }
GM_HLE_INT (fn_3_6E7D0, A(0), EG2_SIZE) { eg2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_6E840, A(0), EG2_SIZE) { eg2_initializeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_6E8C0, A(0), EG2_SIZE) { eg2_finalizeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_6E8D0, A(0), EG2_SIZE) { eg2_executeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_6E930, A(0), EG2_SIZE) { eg2_11700(GM_PASS); }
GM_HLE_INT (fn_3_6EA10, A(0), EG2_SIZE) { eg2_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_6EA40, A(0), EG2_SIZE) { eg2_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_6EA70, A(0), EG2_SIZE) { eg2_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_6EA80, A(0), EG2_SIZE) { eg2_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6EB10, A(0), EG2_SIZE) { eg2_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6EDA0, A(0), EH_SIZE) { eh_build(GM_PASS); }
GM_HLE_INT (fn_3_6EEC0, A(0), EH_SIZE) { eh_11c90(GM_PASS); }
GM_HLE_INT (fn_3_6EF30, A(0), EH_SIZE) { eh_11d00(GM_PASS); }
GM_HLE_VOID(fn_3_6EFE0, A(0), EH_SIZE) { eh_noop_11db0(GM_PASS); }
GM_HLE_VOID(fn_3_6EFF0, A(0), EH_SIZE) { eh_noop_11dc0(GM_PASS); }
GM_HLE_VOID(fn_3_6F000, A(0), EH_SIZE) { eh_11dd0(GM_PASS); }
GM_HLE_INT (fn_3_6F030, A(0), EH_SIZE) { eh_11e00(GM_PASS); }
GM_HLE_VOID(fn_3_6F060, A(0), EH_SIZE) { eh_11e30(GM_PASS); }
GM_HLE_VOID(fn_3_6F0B0, A(0), EH_SIZE) { eh_11e80(GM_PASS); }
GM_HLE_VOID(fn_3_6F110, A(0), EH_SIZE) { eh_11ee0(GM_PASS); }
GM_HLE_INT (fn_3_6F1B0, A(0), EH_SIZE) { eh_11f80(GM_PASS); }
GM_HLE_VOID(fn_3_6F220, A(0), EH_SIZE) { eh_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_3_6F270, A(0), EH_SIZE) { eh_12040(GM_PASS); }
GM_HLE_INT (fn_3_6F2C0, A(0), EH_SIZE) { eh_12090(GM_PASS); }
GM_HLE_VOID(fn_3_6F310, A(0), EH_SIZE) { eh_120e0(GM_PASS); }
GM_HLE_INT (fn_3_6F360, A(0), EH_SIZE) { eh_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_6F410, A(0), EH_SIZE) { eh_121e0(GM_PASS); }
GM_HLE_VOID(fn_3_6F5F0, A(0), EH_SIZE) { eh_123c0(GM_PASS); }
GM_HLE_VOID(fn_3_6F630, A(0), EH_SIZE) { eh_12400(GM_PASS); }
GM_HLE_VOID(fn_3_6F680, A(0), EH_SIZE) { eh_12450(GM_PASS); }
GM_HLE_VOID(fn_3_6F700, A(0), EH_SIZE) { eh_124d0(GM_PASS); }
GM_HLE_VOID(fn_3_6F7A0, A(0), EH_SIZE) { eh_12570(GM_PASS); }
GM_HLE_VOID(fn_3_6F7D0, A(0), EH_SIZE) { eh_125a0(GM_PASS); }
GM_HLE_VOID(fn_3_6F800, A(0), EH_SIZE) { eh_125d0(GM_PASS); }
GM_HLE_VOID(fn_3_6F860, A(0), EH_SIZE) { eh_noop_12630(GM_PASS); }
GM_HLE_VOID(fn_3_6F870, A(0), EH_SIZE) { eh_12640(GM_PASS); }
GM_HLE_VOID(fn_3_6FA70, A(0), EH_SIZE) { eh_12840(GM_PASS); }
GM_HLE_VOID(fn_3_6FAC0, A(0), EH_SIZE) { eh_12890(GM_PASS); }
GM_HLE_VOID(fn_3_6FAD0, A(0), EH_SIZE) { eh_128a0(GM_PASS); }
GM_HLE_VOID(fn_3_6FD40, A(0), EH_SIZE) { eh_12b10(GM_PASS); }
GM_HLE_VOID(fn_3_6FD50, A(0), EH_SIZE) { eh_12b20(GM_PASS); }
GM_HLE_VOID(fn_3_6FD70, A(0), EH_SIZE) { eh_12b40(GM_PASS); }
GM_HLE_INT (fn_3_6FD90, A(0), EH_SIZE) { eh_12b60(GM_PASS); }
GM_HLE_INT (fn_3_6FDA0, A(0), EH_SIZE) { eh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_6FE70, A(0), EH_SIZE) { eh_sinit(GM_PASS); }
GM_HLE_INT (fn_3_70110, A(0), EH_SIZE) { eh_12ee0(GM_PASS); }
GM_HLE_INT (fn_3_70120, A(0), EH_SIZE) { eh_12ef0(GM_PASS); }
GM_HLE_INT (fn_3_70410, A(0), ENH_SIZE) { enh_build(GM_PASS); }
GM_HLE_INT (fn_3_705E0, A(0), ENH_SIZE) { enh_create(GM_PASS); }
GM_HLE_VOID(fn_3_70680, A(0), ENH_SIZE) { enh_13450(GM_PASS); }
GM_HLE_VOID(fn_3_706F0, A(0), ENH_SIZE) { enh_134c0(GM_PASS); }
GM_HLE_VOID(fn_3_70980, A(0), ENH_SIZE) { enh_13750(GM_PASS); }
GM_HLE_VOID(fn_3_70A10, A(0), ENH_SIZE) { enh_137e0(GM_PASS); }
GM_HLE_INT (fn_3_70A80, A(0), ENH_SIZE) { enh_execute(GM_PASS); }
GM_HLE_VOID(fn_3_70AE0, A(0), ENH_SIZE) { enh_postExecute(GM_PASS); }
GM_HLE_INT (fn_3_70B70, A(0), ENH_SIZE) { enh_draw(GM_PASS); }
GM_HLE_VOID(fn_3_70BE0, A(0), ENH_SIZE) { enh_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_70BF0, A(0), ENH_SIZE) { enh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_70CB0, A(0), ENH_SIZE) { enh_13a80(GM_PASS); }
GM_HLE_INT (fn_3_70D30, A(0), ENH_SIZE) { enh_checkDispIn(GM_PASS); }
GM_HLE_INT (fn_3_70DC0, A(0), ENH_SIZE) { enh_13b90(GM_PASS); }
GM_HLE_VOID(fn_3_70E50, A(0), ENH_SIZE) { enh_13c20(GM_PASS); }
GM_HLE_INT (fn_3_70EF0, A(0), ENH_SIZE) { enh_13cc0(GM_PASS); }
GM_HLE_VOID(fn_3_71010, A(0), ENH_SIZE) { enh_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_71080, A(0), ENH_SIZE) { enh_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_711A0, A(0), ENH_SIZE) { enh_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_712C0, A(0), ENH_SIZE) { enh_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_71420, A(0), ENH_SIZE) { enh_fumiSE(GM_PASS); }
GM_HLE_VOID(fn_3_714F0, A(0), ENH_SIZE) { enh_142c0(GM_PASS); }
GM_HLE_VOID(fn_3_71610, A(0), ENH_SIZE) { enh_143e0(GM_PASS); }
GM_HLE_VOID(fn_3_71730, A(0), ENH_SIZE) { enh_14500(GM_PASS); }
GM_HLE_VOID(fn_3_71820, A(0), ENH_SIZE) { enh_145f0(GM_PASS); }
GM_HLE_VOID(fn_3_718B0, A(0), ENH_SIZE) { enh_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_71920, A(0), ENH_SIZE) { enh_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_3_71990, A(0), ENH_SIZE) { enh_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_719A0, A(0), ENH_SIZE) { enh_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_719B0, A(0), ENH_SIZE) { enh_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_71B70, A(0), ENH_SIZE) { enh_initializeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_3_71C60, A(0), ENH_SIZE) { enh_finalizeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_3_71C70, A(0), ENH_SIZE) { enh_executeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_3_71E20, A(0), ENH_SIZE) { enh_initializeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_71E40, A(0), ENH_SIZE) { enh_finalizeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_71E50, A(0), ENH_SIZE) { enh_executeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_72060, A(0), ENH_SIZE) { enh_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_720F0, A(0), ENH_SIZE) { enh_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_72100, A(0), ENH_SIZE) { enh_executeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_722D0, A(0), ENH_SIZE) { enh_initializeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_722F0, A(0), ENH_SIZE) { enh_finalizeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_72300, A(0), ENH_SIZE) { enh_executeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_72410, A(0), ENH_SIZE) { enh_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_72500, A(0), ENH_SIZE) { enh_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_72510, A(0), ENH_SIZE) { enh_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_726D0, A(0), ENH_SIZE) { enh_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_726E0, A(0), ENH_SIZE) { enh_yoshifumiSE(GM_PASS); }
GM_HLE_VOID(fn_3_726F0, A(0), ENH_SIZE) { enh_spinfumiSE(GM_PASS); }
GM_HLE_VOID(fn_3_72700, A(0), ENH_SIZE) { enh_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_3_72710, A(0), ENH_SIZE) { enh_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_72780, A(0), ENH_SIZE) { enh_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_727B0, A(0), ENH_SIZE) { enh_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_727C0, A(0), ENH_SIZE) { enh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_728F0, A(0), ENH_SIZE) { enh_sinit(GM_PASS); }
GM_HLE_INT (fn_3_72E80, A(0), ENH_SIZE) { enh_15c50(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en07)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-07.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E7_SCRATCH          0x80380000u
#define E7_SCRATCH_LEN      0x2000
#define E7_S_PTR            (E7_SCRATCH + 0x1FF0)
#define E7_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E7_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E7_LOWMEM_LEN       0x20000
static const gm_test_t e7_tests[] = {
    GM_TEST(fn_3_61450, 0, ""), GM_TEST(fn_3_61730, 0, ""), GM_TEST(fn_3_61910, 0, ""), GM_TEST(fn_3_61980, 0, ""),
    GM_TEST(fn_3_61C70, 0, "i"), GM_TEST(fn_3_61D60, 0, ""), GM_TEST(fn_3_61D70, 0, ""), GM_TEST(fn_3_61F50, 0, ""),
    GM_TEST(fn_3_620E0, 0, ""), GM_TEST(fn_3_62580, 0, ""), GM_TEST(fn_3_62590, 0, ""), GM_TEST(fn_3_626E0, 0, ""),
    GM_TEST(fn_3_626F0, 0, ""), GM_TEST(fn_3_627F0, 0, ""), GM_TEST(fn_3_62930, 0, ""), GM_TEST(fn_3_62B10, 0, ""),
    GM_TEST(fn_3_62D20, 0, ""), GM_TEST(fn_3_62E50, 0, ""), GM_TEST(fn_3_62E80, 0, ""), GM_TEST(fn_3_62FD0, 0, ""),
    GM_TEST(fn_3_63170, 0, ""), GM_TEST(fn_3_63280, 0, ""), GM_TEST(fn_3_63290, 0, ""), GM_TEST(fn_3_63380, 0, ""),
    GM_TEST(fn_3_636E0, 0, ""), GM_TEST(fn_3_637F0, 0, ""), GM_TEST(fn_3_63930, 0, ""), GM_TEST(fn_3_63A70, 0, ""),
    GM_TEST(fn_3_63B10, 0, ""), GM_TEST(fn_3_63BE0, 0, ""), GM_TEST(fn_3_63CD0, 0, ""), GM_TEST(fn_3_63D60, 0, ""),
    GM_TEST(fn_3_63EF0, 0, ""), GM_TEST(fn_3_640F0, 0, ""), GM_TEST(fn_3_65320, 0, ""), GM_TEST(fn_3_65D70, 0, ""),
    GM_TEST(fn_3_65E10, 0, ""), GM_TEST(fn_3_65E30, 0, "ii"), GM_TEST(fn_3_65E90, 0, ""), GM_TEST(fn_3_66590, 0, ""),
    GM_TEST(fn_3_665A0, 0, ""), GM_TEST(fn_3_668E0, 0, ""), GM_TEST(fn_3_67970, 0, "ii"), GM_TEST(fn_3_68290, 0, "ii"),
    GM_TEST(fn_3_68800, 0, ""), GM_TEST(fn_3_68810, 0, ""), GM_TEST(fn_3_68860, 0, "ii"), GM_TEST(fn_3_68880, 0, ""),
    GM_TEST(fn_3_68950, 0, ""), GM_TEST(fn_3_68A50, 0, ""), GM_TEST(fn_3_68A60, 0, ""), GM_TEST(fn_3_68B90, 0, ""),
    GM_TEST(fn_3_68BA0, 0, ""), GM_TEST(fn_3_69BD0, 0, ""), GM_TEST(fn_3_69D20, 0, "i"), GM_TEST(fn_3_69D30, 0, ""),
    GM_TEST(fn_3_69DE0, 0, ""), GM_TEST(fn_3_69DF0, 0, ""), GM_TEST(fn_3_69E00, 0, ""), GM_TEST(fn_3_69E70, 0, ""),
    GM_TEST(fn_3_69E80, 0, ""), GM_TEST(fn_3_69E90, 0, ""), GM_TEST(fn_3_69EA0, 0, "Pi"), GM_TEST(fn_3_69ED0, 0, "P"),
    GM_TEST(fn_3_69F00, 0, ""), GM_TEST(fn_3_6A260, 0, ""), GM_TEST(fn_3_6A270, 0, ""), GM_TEST(fn_3_6B040, 0, ""),
    GM_TEST(fn_3_6B0A0, 0, ""), GM_TEST(fn_3_6B1F0, 0, "i"), GM_TEST(fn_3_6B200, 0, ""), GM_TEST(fn_3_6B2B0, 0, ""),
    GM_TEST(fn_3_6B2C0, 0, "Pi"), GM_TEST(fn_3_6B2F0, 0, "P"), GM_TEST(fn_3_6B320, 0, ""), GM_TEST(fn_3_6B670, 0, ""),
    GM_TEST(fn_3_6B680, 0, ""), GM_TEST(fn_3_6BC30, 0, ""), GM_TEST(fn_3_6C1E0, 0, ""), GM_TEST(fn_3_6C1F0, 0, ""),
    GM_TEST(fn_3_6C2D0, 0, ""), GM_TEST(fn_3_6C2E0, 0, ""), GM_TEST(fn_3_6CE30, 0, ""), GM_TEST(fn_3_6CE40, 0, ""),
    GM_TEST(fn_3_6CF40, 0, "i"), GM_TEST(fn_3_6CF50, 0, ""), GM_TEST(fn_3_6CFE0, 0, ""), GM_TEST(fn_3_6CFF0, 0, ""),
    GM_TEST(fn_3_6D9F0, 0, "P"), GM_TEST(fn_3_6DF70, 0, ""), GM_TEST(fn_3_6DF80, 0, ""), GM_TEST(fn_3_6E8C0, 0, ""),
    GM_TEST(fn_3_6EA70, 0, ""), GM_TEST(fn_3_6EF30, 0, "PP"), GM_TEST(fn_3_6EFE0, 0, ""), GM_TEST(fn_3_6EFF0, 0, ""),
    GM_TEST(fn_3_6F000, 0, "ii"), GM_TEST(fn_3_6F030, 0, "i"), GM_TEST(fn_3_6F860, 0, ""), GM_TEST(fn_3_6FD40, 0, ""),
    GM_TEST(fn_3_6FD70, 0, "i"), GM_TEST(fn_3_6FD90, 0, ""), GM_TEST(fn_3_70110, 0, ""), GM_TEST(fn_3_70120, 0, ""),
    GM_TEST(fn_3_70BE0, 0, ""), GM_TEST(fn_3_71010, 0, "Pi"), GM_TEST(fn_3_719A0, 0, ""), GM_TEST(fn_3_71C60, 0, ""),
    GM_TEST(fn_3_71E20, 0, "i"), GM_TEST(fn_3_71E40, 0, ""), GM_TEST(fn_3_720F0, 0, ""), GM_TEST(fn_3_722D0, 0, "i"),
    GM_TEST(fn_3_722F0, 0, ""), GM_TEST(fn_3_72500, 0, ""), GM_TEST(fn_3_72700, 0, ""), GM_TEST(fn_3_72E80, 0, ""),
};
static void e7_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E7_SCRATCH_LEN; a += 4)
        gm_set_u32(E7_SCRATCH + a, gm_rand() % 2 ? E7_SCRATCH + (gm_rand() % E7_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e7_arg(char k) {
    if (k == 'P') return E7_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e7_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en07")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E7_SCRATCH, E7_SCRATCH_LEN, E7_LOWMEM, E7_LOWMEM_LEN };
    const gm_selftest_t t = { "en07", e7_tests, (int)(sizeof e7_tests / sizeof *e7_tests), 300, r, 2, e7_randomize, e7_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
