/* gm_en_01.c - d_enemiesNP's enemy units (linked 0x809A2F60-0x809B1EFF), the profiles built at
 * 0x809A2F60-0x809B0030: daEnAkoya_c (EN_AKOYA), daEnAutoscr_c (EN_AUTOSCR), daEnBuku_c
 * (EN_BAKUBAKU), daEnBaramakiGesso_c (EN_BARAMAKI_GESSO), daEnBarnar_c (EN_BARNAR), daEnBarrel_c
 * (EN_BARREL), daEnBasa_c (EN_BASABASA), daEnBeansKuribo_c (EN_BEANS_KURIBO): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-01.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnAutoscr_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-
 * Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts
 * "probably" is a reading of its calls and fields, not of every branch; "not read further" lists
 * what a function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EA_SIZE             2368        /* daEnAkoya_c */
#define EN_SIZE             1320        /* daEnAutoscr_c */
#define EB_SIZE             1768        /* daEnBuku_c */
#define EBG_SIZE            4456        /* daEnBaramakiGesso_c */
#define ENB_SIZE            2456        /* daEnBarnar_c */
#define EB2_SIZE            1496        /* daEnBarrel_c */
#define EB3_SIZE            2216        /* daEnBasa_c */
#define EBK_SIZE            1560        /* daEnBeansKuribo_c */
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
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80358044          0x80358044u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_809A8650          0x809A8650u /* (by use) */
#define D_809A9C10          0x809A9C10u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809B1BB0          0x809B1BB0u /* (by use) */
#define EA_BSS_1468         0x80B11468u /* (daEnAkoya_c's bss, by use) */
#define EA_BSS_16E8         0x80B116E8u /* (daEnAkoya_c's bss, by use) */
#define EA_DATA_5B10        0x80AD5B10u /* (daEnAkoya_c's data, by use) */
#define EA_DATA_5B1C        0x80AD5B1Cu /* (daEnAkoya_c's data, by use) */
#define EA_DATA_5B30        0x80AD5B30u /* (daEnAkoya_c's data, by use) */
#define EA_DATA_5B40        0x80AD5B40u /* (daEnAkoya_c's data, by use) */
#define EA_DATA_5DC0        0x80AD5DC0u /* (daEnAkoya_c's data, by use) */
#define EA_DATA_6084        0x80AD6084u /* (daEnAkoya_c's data, by use) */
#define EA_PROFILE          0x80AD5AA0u /* the profile EN_AKOYA (its build first) and the unit's data after it */
#define EA_RO_D490          0x80ACD490u /* (daEnAkoya_c's rodata, by use) */
#define EA_RO_D570          0x80ACD570u /* (daEnAkoya_c's rodata, by use) */
#define EA_RO_D580          0x80ACD580u /* (daEnAkoya_c's rodata, by use) */
#define EA_RO_D5AC          0x80ACD5ACu /* (daEnAkoya_c's rodata, by use) */
#define EA_SID_ANGLEDOWN    0x80B11678u /* daEnAkoya_c StateID_AngleDown (sFStateID_c, its static init) */
#define EA_SID_ANGLEFALLDOWN 0x80B116B8u /* daEnAkoya_c StateID_AngleFallDown (sFStateID_c, its static init) */
#define EA_SID_CLOSE        0x80B115B8u /* daEnAkoya_c StateID_Close (sFStateID_c, its static init) */
#define EA_SID_CLOSEBEFORE  0x80B11578u /* daEnAkoya_c StateID_CloseBefore (sFStateID_c, its static init) */
#define EA_SID_CLOSEWAIT    0x80B115F8u /* daEnAkoya_c StateID_CloseWait (sFStateID_c, its static init) */
#define EA_SID_DOWNMOVE     0x80B114B8u /* daEnAkoya_c StateID_DownMove (sFStateID_c, its static init) */
#define EA_SID_OPEN         0x80B11638u /* daEnAkoya_c StateID_Open (sFStateID_c, its static init) */
#define EA_SID_OPENWAIT     0x80B11538u /* daEnAkoya_c StateID_OpenWait (sFStateID_c, its static init) */
#define EA_SID_VIBRATIONMOVE 0x80B114F8u /* daEnAkoya_c StateID_VibrationMove (sFStateID_c, its static init) */
#define EB2_BSS_1928        0x80B11928u /* (daEnBarrel_c's bss, by use) */
#define EB2_DATA_6FDC       0x80AD6FDCu /* (daEnBarrel_c's data, by use) */
#define EB2_DATA_7000       0x80AD7000u /* (daEnBarrel_c's data, by use) */
#define EB2_DATA_7500       0x80AD7500u /* (daEnBarrel_c's data, by use) */
#define EB2_PROFILE         0x80AD6FD0u /* the profile EN_BARREL (its build first) and the unit's data after it */
#define EB2_RO_D828         0x80ACD828u /* (daEnBarrel_c's rodata, by use) */
#define EB2_SID_DOWN        0x80B119F8u /* daEnBarrel_c StateID_Down (sFStateID_c, its static init) */
#define EB2_SID_FALL        0x80B11A78u /* daEnBarrel_c StateID_Fall (sFStateID_c, its static init) */
#define EB2_SID_FALL2       0x80B11AB8u /* daEnBarrel_c StateID_Fall2 (sFStateID_c, its static init) */
#define EB2_SID_RISE        0x80B11AF8u /* daEnBarrel_c StateID_Rise (sFStateID_c, its static init) */
#define EB2_SID_UP          0x80B11A38u /* daEnBarrel_c StateID_Up (sFStateID_c, its static init) */
#define EB2_SID_WAIT        0x80B11978u /* daEnBarrel_c StateID_Wait (sFStateID_c, its static init) */
#define EB2_SID_WAKI        0x80B11938u /* daEnBarrel_c StateID_Waki (sFStateID_c, its static init) */
#define EB3_BSS_1BA8        0x80B11BA8u /* (daEnBasa_c's bss, by use) */
#define EB3_DATA_5DC0       0x80AD5DC0u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_7574       0x80AD7574u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_758C       0x80AD758Cu /* (daEnBasa_c's data, by use) */
#define EB3_DATA_75AC       0x80AD75ACu /* (daEnBasa_c's data, by use) */
#define EB3_DATA_75B8       0x80AD75B8u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_75C0       0x80AD75C0u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_75C8       0x80AD75C8u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_7A24       0x80AD7A24u /* (daEnBasa_c's data, by use) */
#define EB3_DATA_7A58       0x80AD7A58u /* (daEnBasa_c's data, by use) */
#define EB3_PROFILE         0x80AD7538u /* the profile EN_BASABASA (its build first) and the unit's data after it */
#define EB3_RO_D8B8         0x80ACD8B8u /* (daEnBasa_c's rodata, by use) */
#define EB3_RO_D8F8         0x80ACD8F8u /* (daEnBasa_c's rodata, by use) */
#define EB3_RO_D948         0x80ACD948u /* (daEnBasa_c's rodata, by use) */
#define EB3_SID_DROP        0x80B11BF8u /* daEnBasa_c StateID_Drop (sFStateID_c, its static init) */
#define EB3_SID_ESCAPE      0x80B11C78u /* daEnBasa_c StateID_Escape (sFStateID_c, its static init) */
#define EB3_SID_FLY         0x80B11C38u /* daEnBasa_c StateID_Fly (sFStateID_c, its static init) */
#define EB3_SID_GROUPWAIT   0x80B11CB8u /* daEnBasa_c StateID_GroupWait (sFStateID_c, its static init) */
#define EB3_SID_WAIT        0x80B11BB8u /* daEnBasa_c StateID_Wait (sFStateID_c, its static init) */
#define EBG_BSS_1848        0x80B11848u /* (daEnBaramakiGesso_c's bss, by use) */
#define EBG_BSS_4E70        0x80B14E70u /* (daEnBaramakiGesso_c's bss, by use) */
#define EBG_BSS_52EC        0x80B152ECu /* (daEnBaramakiGesso_c's bss, by use) */
#define EBG_DATA_5DC0       0x80AD5DC0u /* (daEnBaramakiGesso_c's data, by use) */
#define EBG_DATA_67F8       0x80AD67F8u /* (daEnBaramakiGesso_c's data, by use) */
#define EBG_DATA_6B10       0x80AD6B10u /* (daEnBaramakiGesso_c's data, by use) */
#define EBG_DATA_B028       0x80AEB028u /* (daEnBaramakiGesso_c's data, by use) */
#define EBG_PROFILE         0x80AD67E8u /* the profile EN_BARAMAKI_GESSO (its build first) and the unit's data after it */
#define EBG_RO_D740         0x80ACD740u /* (daEnBaramakiGesso_c's rodata, by use) */
#define EBK_BSS_1D68        0x80B11D68u /* (daEnBeansKuribo_c's bss, by use) */
#define EBK_DATA_5DC0       0x80AD5DC0u /* (daEnBeansKuribo_c's data, by use) */
#define EBK_DATA_7AE8       0x80AD7AE8u /* (daEnBeansKuribo_c's data, by use) */
#define EBK_DATA_7E98       0x80AD7E98u /* (daEnBeansKuribo_c's data, by use) */
#define EBK_DATA_7ECC       0x80AD7ECCu /* (daEnBeansKuribo_c's data, by use) */
#define EBK_PROFILE         0x80AD7A90u /* the profile EN_BEANS_KURIBO (its build first) and the unit's data after it */
#define EBK_RO_D998         0x80ACD998u /* (daEnBeansKuribo_c's rodata, by use) */
#define EBK_RO_DA4C         0x80ACDA4Cu /* (daEnBeansKuribo_c's rodata, by use) */
#define EBK_SID_AROUND      0x80B11DF8u /* daEnBeansKuribo_c StateID_Around (sFStateID_c, its static init) */
#define EBK_SID_TURN        0x80B11DB8u /* daEnBeansKuribo_c StateID_Turn (sFStateID_c, its static init) */
#define EBK_SID_WALK        0x80B11D78u /* daEnBeansKuribo_c StateID_Walk (sFStateID_c, its static init) */
#define EB_BSS_1708         0x80B11708u /* (daEnBuku_c's bss, by use) */
#define EB_DATA_5DC0        0x80AD5DC0u /* (daEnBuku_c's data, by use) */
#define EB_DATA_6394        0x80AD6394u /* (daEnBuku_c's data, by use) */
#define EB_DATA_63A0        0x80AD63A0u /* (daEnBuku_c's data, by use) */
#define EB_DATA_6780        0x80AD6780u /* (daEnBuku_c's data, by use) */
#define EB_DATA_67B4        0x80AD67B4u /* (daEnBuku_c's data, by use) */
#define EB_PROFILE          0x80AD6348u /* the profile EN_BAKUBAKU (its build first) and the unit's data after it */
#define EB_RO_D5F0          0x80ACD5F0u /* (daEnBuku_c's rodata, by use) */
#define EB_RO_D604          0x80ACD604u /* (daEnBuku_c's rodata, by use) */
#define EB_RO_D608          0x80ACD608u /* (daEnBuku_c's rodata, by use) */
#define EB_RO_D688          0x80ACD688u /* (daEnBuku_c's rodata, by use) */
#define EB_RO_D6C8          0x80ACD6C8u /* (daEnBuku_c's rodata, by use) */
#define EB_RO_D730          0x80ACD730u /* (daEnBuku_c's rodata, by use) */
#define EB_SID_ATTACKSWIM   0x80B11798u /* daEnBuku_c StateID_AttackSwim (sFStateID_c, its static init) */
#define EB_SID_ATTACKWAIT   0x80B117D8u /* daEnBuku_c StateID_AttackWait (sFStateID_c, its static init) */
#define EB_SID_SRCSWIM      0x80B11758u /* daEnBuku_c StateID_SrcSwim (sFStateID_c, its static init) */
#define EB_SID_SWIM         0x80B11718u /* daEnBuku_c StateID_Swim (sFStateID_c, its static init) */
#define ENB_BSS_1888        0x80B11888u /* (daEnBarnar_c's bss, by use) */
#define ENB_DATA_6BB8       0x80AD6BB8u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6BC0       0x80AD6BC0u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6BC8       0x80AD6BC8u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6BE0       0x80AD6BE0u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6C20       0x80AD6C20u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6C28       0x80AD6C28u /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6C3C       0x80AD6C3Cu /* (daEnBarnar_c's data, by use) */
#define ENB_DATA_6F68       0x80AD6F68u /* (daEnBarnar_c's data, by use) */
#define ENB_PROFILE         0x80AD6B78u /* the profile EN_BARNAR (its build first) and the unit's data after it */
#define ENB_RO_D790         0x80ACD790u /* (daEnBarnar_c's rodata, by use) */
#define ENB_SID_FIRE        0x80B118F4u /* daEnBarnar_c StateID_Fire (sFStateID_c, its static init) */
#define EN_DATA_60C8        0x80AD60C8u /* (daEnAutoscr_c's data, by use) */
#define FN_EA_A33F0         0x809A33F0u /* ea_a33f0 (a function pointer) */
#define FN_EBG_A8C20        0x809A8C20u /* ebg_a8c20 (a function pointer) */
#define FN_EBG_NOOP_A8C10   0x809A8C10u /* ebg_noop_a8c10 (a function pointer) */
#define F_0                 0x80ACD534u /* 0f */
#define F_0_00390625        0x80ACD690u /* 0.00390625f */
#define F_0_03125           0x80ACD870u /* 0.03125f */
#define F_0_15              0x80ACDA40u /* 0.15f */
#define F_0_3               0x80ACD72Cu /* 0.3f */
#define F_0_4               0x80AD7AA0u /* 0.4f */
#define F_0_4_DA3C          0x80ACDA3Cu /* 0.4f */
#define F_0_5               0x80ACD6DCu /* 0.5f */
#define F_0_5_C1C4          0x8042C1C4u /* 0.5f */
#define F_0_64              0x80AD0064u /* 0f */
#define F_0_75              0x80ACD714u /* 0.75f */
#define F_0_D674            0x80ACD674u /* 0f */
#define F_0_D7D0            0x80ACD7D0u /* 0f */
#define F_0_D82C            0x80ACD82Cu /* 0f */
#define F_0_D918            0x80ACD918u /* 0f */
#define F_0_D99C            0x80ACD99Cu /* 0f */
#define F_0_D9F8            0x80ACD9F8u /* 0f */
#define F_1                 0x80AD5AACu /* 1f */
#define F_14400             0x80ACD708u /* 14400f */
#define F_1500              0x80ACD69Cu /* 1500f */
#define F_16                0x80ACD558u /* 16f */
#define F_16_5AB0           0x80AD5AB0u /* 16f */
#define F_16_5AB4           0x80AD5AB4u /* 16f */
#define F_16_D678           0x80ACD678u /* 16f */
#define F_16_D830           0x80ACD830u /* 16f */
#define F_1900              0x80ACD7DCu /* 1900f */
#define F_1_25              0x80ACD670u /* 1.25f */
#define F_1_5               0x8042C1BCu /* 1.5f */
#define F_1_5_7AA4          0x80AD7AA4u /* 1.5f */
#define F_1_60              0x80AD0060u /* 1f */
#define F_1_7A9C            0x80AD7A9Cu /* 1f */
#define F_1_D53C            0x80ACD53Cu /* 1f */
#define F_1_D684            0x80ACD684u /* 1f */
#define F_1_D788            0x80ACD788u /* 1f */
#define F_1_D7C8            0x80ACD7C8u /* 1f */
#define F_1_D914            0x80ACD914u /* 1f */
#define F_1_DA38            0x80ACDA38u /* 1f */
#define F_2                 0x80ACD898u /* 2f */
#define F_24                0x80ACD540u /* 24f */
#define F_24_D910           0x80ACD910u /* 24f */
#define F_2_5               0x80AD7AA8u /* 2.5f */
#define F_2_D944            0x80ACD944u /* 2f */
#define F_3                 0x80ACD9FCu /* 3f */
#define F_3000              0x80ACD710u /* 3000f */
#define F_3_9               0x8042C2D4u /* 3.9f */
#define F_4                 0x80AD5AB8u /* 4f */
#define F_40                0x80ACD974u /* 40f */
#define F_4_5ABC            0x80AD5ABCu /* 4f */
#define F_4_D680            0x80ACD680u /* 4f */
#define F_4_D784            0x80ACD784u /* 4f */
#define F_4_D83C            0x80ACD83Cu /* 4f */
#define F_4_D9F0            0x80ACD9F0u /* 4f */
#define F_56                0x80ACD978u /* 56f */
#define F_6400              0x80ACD70Cu /* 6400f */
#define F_6500              0x80ACD854u /* 6500f */
#define F_74                0x80AD5AC0u /* 74f */
#define F_8                 0x80ACD554u /* 8f */
#define F_M0_015625         0x80ACD984u /* -0.015625f */
#define F_M0_0625           0x8042C1B8u /* -0.0625f */
#define F_M0_0625_D894      0x80ACD894u /* -0.0625f */
#define F_M0_09375          0x80ACD884u /* -0.09375f */
#define F_M0_24375          0x8042C2D0u /* -0.24375f */
#define F_M0_666667         0x80ACD588u /* -0.666667f */
#define F_M1_5              0x8042C1C0u /* -1.5f */
#define F_M3                0x80ACDA00u /* -3f */
#define F_M4                0x8042C2D8u /* -4f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define WATERENTRYMNG_P     0x8042A100u /* dWaterEntryMng_c::m_instance */

/* 0x809A2F60: the profile's build (EN_AKOYA): new daEnAkoya_c, its constructor inlined */
static void ea_build(GM_CTX) {
    I2_FN(0x809A2F60u);
    R(3) = 2368;
    BL(0x809A2F80u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809A2F90u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EA_DATA_5B40;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809A2FA4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809A2FB4u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1412;
        BL(0x809A2FBCu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1476);
        R(3) = R(29);
        BL(0x809A2FC8u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EA_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1532, R(3));
        R(3) = R(30) + 1544;
        gm_set_u32(R(30) + 1536, R(31));
        gm_set_u32(R(30) + 1540, R(31));
        BL(0x809A2FF0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1532, R(3));
        R(3) = R(30) + 1576;
        gm_set_u32(R(30) + 1572, R(31));
        BL(0x809A3008u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1832;
        BL(0x809A3010u, __ct__5dBc_cFv_8006CF40);
        R(3) = R(30) + 2084;
        BL(0x809A3018u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(30);
}

/* 0x809A3040: not read further (by use): calls __dt__Q23m3d6fanm_cFv, __dl__FPv */
static void ea_a3040(GM_CTX) {
    I2_FN(0x809A3040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809A306Cu, hle___dt__Q23m3d6fanm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809A307Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809A30A0: not read further (by use): calls ea_a3b90, ActivePhysics_InitWithStruct, ea_a3770, ea_a3790, ea_a37b0, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c ..; fields + 4, + 96, + 176, + 258, + 911, + 2332 */
static void ea_a30a0(GM_CTX) {
    I2_FN(0x809A30A0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    NV_R(30, EA_RO_D490);
    LFS(0, R(30) + 160);
    NV_R(29, EA_BSS_1468);
    R(6) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(6) & 0xFu;
    R(4) = rotl32(R(6), 28) & 0xFu;
    FS(0, F(1) - F(0));
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    gm_set_u8(R(3) + 2355, (uint8_t)R(5));
    gm_set_u32(R(3) + 2332, R(4));
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u32(R(3) + 2336, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(6), 24) & 0xFu;
        gm_set_u32(R(3) + 2336, R(0));
    } else {
        if (CMPU(R(5), 0x4u) == 0) {
            R(0) = rotl32(R(6), 24) & 0xFFu;
            gm_set_u32(R(3) + 2336, R(0));
        }
    }
    R(3) = R(31);
    BL(0x809A3124u, hle_fn_3_DC0);
    R(0) = 0;
    gm_set_u32(R(31) + 2264, R(0));
    R(7) = 0x80AD0000u;
    R(6) = R(30) + 40;
    gm_set_u32(R(31) + 2268, R(0));
    R(4) = R(31);
    LFS(3, R(6) + 4);
    R(3) = R(31) + 328;
    gm_set_u8(R(31) + 877, (uint8_t)R(0));
    R(5) = R(30) + 88;
    LFS(4, R(30) + 40);
    LFS(0, F_1);
    STFS(R(31) + AC_SCALE_X, 0);
    LFS(1, R(6) + 12);
    STFS(R(31) + AC_SCALE_Y, 0);
    LFS(2, R(6) + 8);
    STFS(R(31) + AC_SCALE_Z, 0);
    R(0) = (int16_t)ld16(base, (R(29) + 640));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    STFS(R(31) + 800, 4);
    STFS(R(31) + 804, 3);
    STFS(R(31) + 792, 2);
    STFS(R(31) + 796, 1);
    BL(0x809A3184u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(31);
    R(3) = R(31) + 2084;
    R(5) = R(30) + 124;
    BL(0x809A3194u, hle_ActivePhysics_InitWithStruct);
    R(4) = 0x80430000u;
    R(3) = R(31);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(31) + 2244, (uint8_t)R(0));
    BL(0x809A31A8u, hle_fn_3_9A0);
    R(3) = R(31);
    BL(0x809A31B0u, hle_fn_3_9C0);
    R(3) = R(31);
    BL(0x809A31B8u, hle_fn_3_9E0);
    R(4) = R(31);
    R(3) = R(31) + 492;
    R(5) = R(30) + 56;
    R(7) = R(30) + 72;
    R(6) = 0;
    BL(0x809A31D0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(31) + 2332);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(30) + 164);
        R(3) = R(31);
        STFS(R(31) + 2296, 0);
        R(4) = R(29) + 16;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A31FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(30) + 168);
        STFS(R(31) + 1808, 0);
    } else {
        LFS(0, R(30) + 172);
        R(3) = R(31);
        STFS(R(31) + 2296, 0);
        R(4) = R(29) + 208;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A3228u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(30) + 176);
        STFS(R(31) + 1808, 0);
    }
    R(3) = R(31);
    BL(0x809A3238u, hle_fn_3_850);
    R(3) = R(31);
    BL(0x809A3240u, hle_fn_3_1030);
    R(0) = gm_u32(R(31) + 2332);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x809A3254u, hle_fn_3_1200);
    }
    LFS(2, R(30) + 180);
    R(0) = 0;
    LFS(1, R(30) + 184);
    LFS(0, R(30) + 164);
    R(9) = FN_EA_A33F0;
    STFS(R(31) + 1804, 2);
    R(4) = R(31);
    R(7) = gm_u8(R(31) + 911);
    R(3) = R(31) + 1576;
    STFS(R(31) + 1812, 1);
    R(5) = R(31) + 1804;
    R(8) = R(31) + AC_SCALE_X;
    R(6) = 3;
    STFS(R(31) + 1816, 0);
    gm_set_u32(R(31) + 1820, R(0));
    gm_set_u32(R(31) + 1824, R(9));
    gm_set_u32(R(31) + 1828, R(0));
    BL(0x809A32A0u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 1576;
    BL(0x809A32A8u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809A32D0: not read further (by use): calls calc__9dBg_ctr_cFv, ea_a43e0, ea_a3620, checkZoneBoundaries__13dStageActor_cFUi; fields + 258, + 916, + 1532 */
static void ea_a32d0(GM_CTX) {
    I2_FN(0x809A32D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809A32F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1576;
    BL(0x809A3300u, hle_calc__9dBg_ctr_cFv);
    R(3) = 0x80AD0000u;
    R(4) = 0x80B10000u;
    LFS(0, F_1);
    R(3) = R(31) + 1532;
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    R(0) = (int16_t)ld16(base, (EA_BSS_16E8));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + 1532);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A3334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809A333Cu, hle_fn_3_1610);
    R(3) = R(31);
    BL(0x809A3344u, hle_fn_3_850);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809A3350u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(0) = 0;
    gm_set_u32(R(31) + 2316, R(0));
    R(3) = 1;
}

/* 0x809A3370: not read further (by use): no calls */
static void ea_a3370(GM_CTX) {
    I2_FN(0x809A3370u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A338Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809A33A0: not read further (by use): calls release__9dBg_ctr_cFv, removeFromList__13ActivePhysicsFv, ea_a3970 */
static void ea_a33a0(GM_CTX) {
    I2_FN(0x809A33A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1576;
    BL(0x809A33BCu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 2084;
    BL(0x809A33C4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31);
    BL(0x809A33CCu, hle_fn_3_BA0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809A33F0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, isFoot__5dBc_cFv; fields + 236 */
static void ea_a33f0(GM_CTX) {
    I2_FN(0x809A33F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        if (CMPS(R(4), 0) != 0) {
            R(4) = 0x80AD0000u;
            LFS(1, R(3) + 236);
            LFS(0, F_0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 980);
                ctx->ctr = R(12);
                { ctx->lr = 0x809A3448u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31);
                    R(4) = R(30);
                    R(5) = 2;
                    BL(0x809A3460u, hle_HurtMarioBecauseOfBeingSquashed);
                } else {
                    R(3) = R(31) + 492;
                    BL(0x809A346Cu, isFoot__5dBc_cFv_80070CB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u32(R(30) + 2316, R(0));
                    }
                }
            }
        }
    }
}

/* 0x809A34A0: not read further (by use): no calls; fields + 4 */
static void ea_a34a0(GM_CTX) {
    I2_FN(0x809A34A0u);
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(29) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        if (CMPS(R(29), 0) != 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A34E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            NV_R(31, R(30) + R(0));
            R(0) = gm_u8(R(31) + 2364);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = R(30);
                R(5) = 13;
                R(12) = gm_u32(R(12) + 1016);
                ctx->ctr = R(12);
                { ctx->lr = 0x809A351Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 2364, (uint8_t)R(0));
                }
            }
        }
    }
}

/* 0x809A3550: ptrToWhichPlayer__9daEnemy_cFv (the symbol's name) */
static void ea_ptrToWhichPlayer__9daEnemy_cFv(GM_CTX) {
    R(3) = R(3) + 909;
}

/* 0x809A3560: not read further (by use): no calls; fields + 4 */
static void ea_a3560(GM_CTX) {
    I2_FN(0x809A3560u);
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        if (CMPS(R(30), 0) != 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A35A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            R(3) = R(31) + R(0);
            R(0) = gm_u8(R(3) + 2358);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(3) + 2358, (uint8_t)R(0));
                R(4) = 0x80AD0000u;
                R(6) = 0x80AD0000u;
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                LFS(1, F_4);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 1020);
                R(5) = 0;
                LFS(2, F_0);
                R(6) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x809A35F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x809A3610: not read further (by use): no calls */
static void ea_a3610(GM_CTX) {
    R(3) = 1;
}

/* 0x809A3620: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void ea_calcModel_3620(GM_CTX) {
    I2_FN(0x809A3620u);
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
    BL(0x809A3674u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809A3688u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809A369Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809A36B0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809A36C4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809A36D0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809A36F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809A3700u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    R(5) = sp + 56;
    R(4) = 6;
    BL(0x809A3710u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    R(3) = R(31) + 1348;
    LFS(1, sp + 84);
    R(5) = sp + 56;
    LFS(0, sp + 68);
    R(4) = 5;
    STFS(R(31) + 2272, 0);
    STFS(R(31) + 2276, 1);
    STFS(R(31) + 2280, 2);
    BL(0x809A3738u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    LFS(1, sp + 84);
    LFS(0, sp + 68);
    STFS(R(31) + 2284, 0);
    STFS(R(31) + 2288, 1);
    STFS(R(31) + 2292, 2);
}

/* 0x809A3770: not read further (by use): no calls */
static void ea_a3770(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2358, (uint8_t)R(0));
    gm_set_u8(R(3) + 2359, (uint8_t)R(0));
    gm_set_u8(R(3) + 2360, (uint8_t)R(0));
    gm_set_u8(R(3) + 2361, (uint8_t)R(0));
}

/* 0x809A3790: not read further (by use): no calls */
static void ea_a3790(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2364, (uint8_t)R(0));
    gm_set_u8(R(3) + 2365, (uint8_t)R(0));
    gm_set_u8(R(3) + 2366, (uint8_t)R(0));
    gm_set_u8(R(3) + 2367, (uint8_t)R(0));
}

/* 0x809A37B0: not read further (by use): no calls */
static void ea_a37b0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2350, (uint8_t)R(0));
    gm_set_u8(R(3) + 2351, (uint8_t)R(0));
    gm_set_u8(R(3) + 2352, (uint8_t)R(0));
    gm_set_u8(R(3) + 2353, (uint8_t)R(0));
}

/* 0x809A37D0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E630, fn_8013E7C0 */
static void ea_a37d0(GM_CTX) {
    I2_FN(0x809A37D0u);
    NV_R(31, 2);
    NV_R(30, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28) + R(30);
        R(0) = gm_u8(R(3) + 2364);
        if (CMPU(R(0), 0x1u) == 0) {
            gm_set_u8(R(3) + 2364, (uint8_t)R(31));
            R(3) = R(30);
            BL(0x809A3814u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x809A3824u, fn_8013E630);
                R(3) = R(29);
                BL(0x809A382Cu, fn_8013E7C0);
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A3860: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E6C0 */
static void ea_a3860(GM_CTX) {
    I2_FN(0x809A3860u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(27, 0);
    NV_R(30, 3);
    NV_R(31, 1);
    NV_R(29, 0);
    for (;;) {
        NV_R(28, R(26) + R(27));
        R(0) = gm_u8(R(28) + 2364);
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = R(27);
            BL(0x809A38A0u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(3) + 10880);
                if (CMPS(R(0), 0) != 0) {
                    BL(0x809A38B8u, fn_8013E6C0);
                    gm_set_u8(R(28) + 2364, (uint8_t)R(29));
                } else {
                    gm_set_u8(R(28) + 2364, (uint8_t)R(30));
                    gm_set_u8(R(28) + 2350, (uint8_t)R(31));
                }
            }
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x809A38F0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E750 */
static void ea_a38f0(GM_CTX) {
    I2_FN(0x809A38F0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29) + R(30);
        R(0) = gm_u8(R(3) + 2364);
        if (CMPU(R(0), 0x3u) == 0) {
            gm_set_u8(R(3) + 2364, (uint8_t)R(31));
            R(3) = R(30);
            BL(0x809A3930u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                BL(0x809A393Cu, fn_8013E750);
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A3970: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E750 */
static void ea_a3970(GM_CTX) {
    I2_FN(0x809A3970u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 2364);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809A39A4u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                BL(0x809A39B0u, fn_8013E750);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A39E0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_80170A00; fields + 172, + 176, + 180 */
static void ea_a39e0(GM_CTX) {
    I2_FN(0x809A39E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(27, R(3));
    R(4) = EA_RO_D490;
    NV_R(28, 0);
    LFS(30, R(4) + 188);
    NV_R(31, 0);
    LFS(31, R(4) + 164);
    LFS(28, R(4) + 192);
    LFS(29, R(4) + 160);
    for (;;) {
        NV_R(29, R(27) + R(28));
        R(0) = gm_u8(R(29) + 2350);
        if (CMPU(R(0), 0x1u) == 0) {
            R(3) = R(28);
            BL(0x809A3A50u, hle_getPlayer__9daPyMng_cFi);
            LFS(0, R(27) + AC_POS_Y);
            NV_R(30, R(3));
            LFS(2, R(3) + 176);
            FS(0, F(0) + F(30));
            LFS(3, R(3) + 172);
            LFS(5, R(27) + AC_POS_X);
            LFS(1, R(3) + 180);
            R(3) = sp + 8;
            LFS(4, R(27) + AC_POS_Z);
            FS(6, F(0) - F(2));
            STFS(sp + 32, 3);
            FS(3, F(5) - F(3));
            STFS(sp + 36, 2);
            STFS(sp + 40, 1);
            STFS(sp + 20, 5);
            STFS(sp + 28, 4);
            STFS(sp + 24, 0);
            STFS(sp + 8, 3);
            STFS(sp + 12, 6);
            STFS(sp + 16, 31);
            BL(0x809A3AA4u, hle_fn_80170A00);
            LFS(1, sp + 8);
            LFS(0, sp + 12);
            FS(6, F(1) * F(28));
            LFS(1, sp + 32);
            FS(5, F(0) * F(28));
            LFS(0, sp + 36);
            LFS(4, sp + 16);
            FS(3, F(1) + F(6));
            LFS(1, sp + 20);
            FS(2, F(0) + F(5));
            LFS(0, sp + 24);
            FS(4, F(4) * F(28));
            FS(1, F(1) - F(3));
            FS(0, F(0) - F(2));
            STFS(sp + 12, 5);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            STFS(sp + 8, 6);
            FU(5) = FU(0) & ~0x8000000000000000ull;
            STFS(sp + 16, 4);
            F(0) = frsp(F(1));
            F(1) = frsp(F(5));
            STFS(sp + 32, 3);
            cr_fcmp(ctx, 0, F(0), F(29));
            STFS(sp + 36, 2);
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(29));
                if (CR_BIT(ctx, 0)) {
                    LFS(2, sp + 20);
                    LFS(1, sp + 24);
                    LFS(0, sp + 28);
                    gm_set_u8(R(29) + 2350, (uint8_t)R(31));
                    STFS(sp + 32, 2);
                    STFS(sp + 36, 1);
                    STFS(sp + 40, 0);
                }
            }
            LFS(0, sp + 32);
            STFS(R(30) + 172, 0);
            LFS(0, sp + 36);
            STFS(R(30) + 176, 0);
            LFS(0, sp + 40);
            STFS(R(30) + 180, 0);
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}

/* 0x809A3B90: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ea_createModel_3b90(GM_CTX) {
    I2_FN(0x809A3B90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EA_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809A3BD4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 36;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 60;
    R(3) = R(3) + 4;
    BL(0x809A3BECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(31) + 60;
    BL(0x809A3BFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809A3C20u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x809A3C28u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 72;
    BL(0x809A3C34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1476;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x809A3C58u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(30));
    R(3) = R(28) + 1476;
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x809A3C70u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80AD0000u);
    R(3) = R(28) + 1348;
    LFS(1, F_1_D53C);
    R(4) = R(28) + 1476;
    BL(0x809A3C84u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 60;
    BL(0x809A3C90u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1532;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809A3CB8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1532;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x809A3CD4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(30) - 10948);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1532;
    BL(0x809A3CE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1532;
    LFS(1, F_0);
    R(4) = 0;
    BL(0x809A3CF8u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 1316;
    BL(0x809A3D00u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809A3D20: not read further (by use): calls getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc; fields + 172, + 176 */
static void ea_a3d20(GM_CTX) {
    I2_FN(0x809A3D20u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_8);
    LFS(31, F_16);
    NV_R(31, 0);
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_X);
    FS(30, F(1) - F(0));
    for (;;) {
        FU(1) = FU(30);
        LFS(2, R(28) + AC_POS_Y);
        R(3) = 0;
        BL(0x809A3D84u, hle_getUnitType__5dBc_cFffUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_1 = 0;
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(30);
            LFS(2, R(28) + AC_POS_Y);
            R(3) = 0;
            BL(0x809A3D9Cu, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_1 = 1;
            }
            if (!skip_1) {
                NV_R(31, R(31) | R(30));
                skip_1 = 1;
            }
        }
        if (!skip_1) {
            NV_R(31, R(31) | R(30));
        }
        NV_R(29, R(29) + 1);
        FS(30, F(30) + F(31));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
}

/* 0x809A3E00: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 911, + 2272, + 2276, + 2280, + 2336, + 2355 */
static void ea_a3e00(GM_CTX) {
    I2_FN(0x809A3E00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = gm_u8(R(3) + 2355);
    NV_R(27, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, EA_RO_D490);
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 48;
        return;
    }
    LFS(3, R(3) + 2272);
    R(0) = R(4) - 1;
    STFS(sp + 8, 3);
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    R(0) = R(0) & 0xFFu;
    LFS(2, R(3) + 2276);
    STFS(sp + 12, 2);
    LFS(0, R(3) + 2280);
    STFS(sp + 16, 0);
    NV_R(28, gm_u32(R(3) + 2336));
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 200);
        NV_R(28, R(28) | 0x10000000u);
        FS(0, F(2) + F(0));
        STFS(sp + 12, 0);
        skip_2 = 1;
    }
    if (!skip_2) {
        if (CMPU(R(4), 0x3u) == 0) {
            R(3) = 0xF000000u;
            NV_R(28, R(3) + 7);
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPU(R(4), 0x2u) == 0) {
                LFS(1, R(30) + 196);
                NV_R(28, 13);
                LFS(0, R(30) + 216);
                FS(1, F(3) + F(1));
                FS(0, F(2) + F(0));
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
            }
        }
    }
    R(0) = rotl32(R(0), 1) & 0x1FEu;
    R(3) = R(30) + 208;
    NV_R(29, ld16(base, (R(3) + R(0))));
    R(4) = R(27);
    R(8) = gm_u8(R(27) + 911);
    R(5) = R(28);
    R(3) = R(29);
    R(6) = sp + 8;
    R(7) = 0;
    BL(0x809A3ECCu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u8(R(27) + 2355);
        R(0) = gm_u32(R(3) + 0);
        cr_cmp_u(ctx, 0, R(4), 0x1u);
        gm_set_u32(R(27) + 2264, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(3) + 1734, (uint8_t)R(0));
            R(0) = gm_u8(R(27) + 911);
            if (CMPU(R(0), 0x1u) == 0) {
                LFS(2, R(3) + 172);
                STFS(sp + 8, 2);
                LFS(0, R(30) + 168);
                LFS(1, R(3) + 176);
                STFS(sp + 12, 1);
                LFS(1, R(3) + 180);
                FS(0, F(1) + F(0));
                STFS(sp + 16, 0);
                STFS(R(3) + 172, 2);
                LFS(0, sp + 12);
                STFS(R(3) + 176, 0);
                LFS(0, sp + 16);
                STFS(R(3) + 180, 0);
            }
        } else {
            if (CMPU(R(4), 0x2u) == 0) {
                NV_R(31, 1);
                gm_set_u8(R(3) + 2715, (uint8_t)R(31));
                R(0) = 0;
                LFS(0, R(30) + 220);
                gm_set_u8(R(3) + 2712, (uint8_t)R(0));
                R(3) = R(29);
                R(4) = R(27);
                R(5) = R(28);
                LFS(1, sp + 8);
                R(6) = sp + 8;
                R(7) = 0;
                FS(0, F(1) - F(0));
                STFS(sp + 8, 0);
                R(8) = gm_u8(R(27) + 911);
                BL(0x809A3F78u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 0);
                    gm_set_u32(R(27) + 2268, R(0));
                    gm_set_u8(R(3) + 2715, (uint8_t)R(31));
                    gm_set_u8(R(3) + 2712, (uint8_t)R(31));
                }
            } else {
                if (CMPU(R(4), 0x3u) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 3585, (uint8_t)R(0));
                } else {
                    if (CMPU(R(4), 0x4u) == 0) {
                        R(0) = 1;
                        gm_set_u8(R(3) + 2222, (uint8_t)R(0));
                    }
                }
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x809A3FD0: not read further (by use): calls search__7fBase_cFUi, removeFromList__13ActivePhysicsFv, release__9dBg_ctr_cFv; fields + 2264, + 2268, + 2355 */
static void ea_a3fd0(GM_CTX) {
    I2_FN(0x809A3FD0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2264);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u8(R(3) + 2355);
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        int skip_3 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_3 = 1;
        }
        if (!skip_3) {
            R(3) = R(0);
            BL(0x809A4004u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(3) + 1733, (uint8_t)R(0));
                R(3) = R(3) + 328;
                BL(0x809A401Cu, hle_removeFromList__13ActivePhysicsFv);
            } else {
                R(0) = 0;
                gm_set_u32(R(31) + 2264, R(0));
            }
        } else {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            int skip_4 = 0;
            if (!CR_BIT(ctx, 2)) {
                skip_4 = 1;
            }
            if (!skip_4) {
                R(3) = R(0);
                BL(0x809A403Cu, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 2714, (uint8_t)R(0));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(31) + 2264, R(0));
                }
                R(3) = gm_u32(R(31) + 2268);
                BL(0x809A4060u, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 2714, (uint8_t)R(0));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(31) + 2268, R(0));
                }
            } else {
                cr_cmp_u(ctx, 0, R(3), 0x3u);
                int skip_5 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_5 = 1;
                }
                if (!skip_5) {
                    R(3) = R(0);
                    BL(0x809A4090u, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(3) + 3584, (uint8_t)R(0));
                        R(3) = R(3) + 328;
                        BL(0x809A40A8u, hle_removeFromList__13ActivePhysicsFv);
                    } else {
                        R(0) = 0;
                        gm_set_u32(R(31) + 2264, R(0));
                    }
                } else {
                    if (CMPU(R(3), 0x4u) == 0) {
                        R(3) = R(0);
                        BL(0x809A40C8u, hle_search__7fBase_cFUi);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = 1;
                            gm_set_u8(R(3) + 2221, (uint8_t)R(0));
                            R(3) = R(3) + 1876;
                            BL(0x809A40E0u, hle_release__9dBg_ctr_cFv);
                        } else {
                            R(0) = 0;
                            gm_set_u32(R(31) + 2264, R(0));
                        }
                    }
                }
            }
        }
    }
    R(3) = gm_u32(R(31) + 2268);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809A40FCu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 2714, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 2268, R(0));
        }
    }
}

/* 0x809A4130: not read further (by use): calls search__7fBase_cFUi, ActivePhysics_AddToList, entry__9dBg_ctr_cFv; fields + 2264, + 2268, + 2355 */
static void ea_a4130(GM_CTX) {
    I2_FN(0x809A4130u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2264);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u8(R(3) + 2355);
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        int skip_6 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_6 = 1;
        }
        if (!skip_6) {
            R(3) = R(0);
            BL(0x809A4164u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(3) + 1733, (uint8_t)R(0));
                R(3) = R(3) + 328;
                BL(0x809A417Cu, hle_ActivePhysics_AddToList);
            } else {
                R(0) = 0;
                gm_set_u32(R(31) + 2264, R(0));
            }
        } else {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            int skip_7 = 0;
            if (!CR_BIT(ctx, 2)) {
                skip_7 = 1;
            }
            if (!skip_7) {
                R(3) = R(0);
                BL(0x809A419Cu, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0;
                    gm_set_u8(R(3) + 2714, (uint8_t)R(0));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(31) + 2264, R(0));
                }
                R(3) = gm_u32(R(31) + 2268);
                BL(0x809A41C0u, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0;
                    gm_set_u8(R(3) + 2714, (uint8_t)R(0));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(31) + 2268, R(0));
                }
            } else {
                cr_cmp_u(ctx, 0, R(3), 0x3u);
                int skip_8 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_8 = 1;
                }
                if (!skip_8) {
                    R(3) = R(0);
                    BL(0x809A41F0u, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 0;
                        gm_set_u8(R(3) + 3584, (uint8_t)R(0));
                        R(3) = R(3) + 328;
                        BL(0x809A4208u, hle_ActivePhysics_AddToList);
                    } else {
                        R(0) = 0;
                        gm_set_u32(R(31) + 2264, R(0));
                    }
                } else {
                    if (CMPU(R(3), 0x4u) == 0) {
                        R(3) = R(0);
                        BL(0x809A4228u, hle_search__7fBase_cFUi);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = 0;
                            gm_set_u8(R(3) + 2221, (uint8_t)R(0));
                            R(3) = R(3) + 1876;
                            BL(0x809A4240u, hle_entry__9dBg_ctr_cFv);
                        } else {
                            R(0) = 0;
                            gm_set_u32(R(31) + 2264, R(0));
                        }
                    }
                }
            }
        }
    }
    R(3) = gm_u32(R(31) + 2268);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809A425Cu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 2714, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 2268, R(0));
        }
    }
}

/* 0x809A4290: not read further (by use): calls fn_801625B0, Delete__7fBase_cFv, fn_801625D0 */
static void ea_a4290(GM_CTX) {
    I2_FN(0x809A4290u);
    BL(0x809A42A4u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x809A42B4u, hle_Delete__7fBase_cFv);
        R(3) = R(31);
        BL(0x809A42BCu, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x809A42E0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ea_setAnim_42e0(GM_CTX) {
    I2_FN(0x809A42E0u);
    gptr sp = gm_frame_sp;
    R(5) = EA_DATA_5B10;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x809A4310u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(4) = EA_RO_D570;
    R(3) = R(30) + 1476;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x809A4330u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_1_D53C);
    R(4) = R(30) + 1476;
    BL(0x809A4344u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 10948);
    R(3) = R(30) + 1476;
    BL(0x809A4350u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809A4370: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_800563C0 */
static void ea_a4370(GM_CTX) {
    I2_FN(0x809A4370u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x809A4394u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30);
            BL(0x809A43A4u, fn_800563C0);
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

/* 0x809A43E0: not read further (by use): calls fn_80078470; fields + 2284, + 2288, + 2328 */
static void ea_a43e0(GM_CTX) {
    R(4) = gm_u32(R(3) + 2328);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2328, R(0));
    }
    R(0) = gm_u32(R(3) + 2328);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 0x80AD0000u;
    R(0) = 24;
    LFS(1, F_24);
    R(6) = 0x80430000u;
    LFS(0, R(3) + 2284);
    R(4) = 3;
    gm_set_u32(R(3) + 2328, R(0));
    R(5) = 1;
    LFS(2, R(3) + 2288);
    FS(1, F(1) + F(0));
    R(3) = gm_u32(DBG_C_M_BG_P);
    fn_80078470(ctx, base); return;
}

/* 0x809A4430: (empty; no StateID or vtable here refers to it) (by use) */
static void ea_noop_a4430(GM_CTX) {
    return;
}

/* 0x809A4440: not read further (by use): no calls; fields + 256, + 2344, + 2362 */
static void ea_a4440(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        if (CMPS(R(0), 1280) < 0) {
            skip_9 = 1;
        }
        if (!skip_9) {
            R(4) = 1;
            skip_9 = 1;
        }
    }
    if (!skip_9) {
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        if (CMPS(R(0), -1280) <= 0) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_10 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 2344));
        R(0) = R(0) - R(6);
        st16(base, (R(3) + 2344), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            skip_10 = 1;
        }
        if (!skip_10) {
            R(0) = 0;
            st16(base, (R(3) + 2344), R(0));
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        R(0) = (int16_t)ld16(base, (R(3) + 2344));
        R(0) = R(0) + R(6);
        st16(base, (R(3) + 2344), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), R(5)) >= 0) {
            st16(base, (R(3) + 2344), R(5));
        }
    }
    R(0) = gm_u8(R(3) + 2362);
    if (CMPS(R(0), 0) == 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 2344));
        R(4) = (int16_t)ld16(base, (R(3) + 256));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 256), R(0));
        if ((!CR_BIT(ctx, 2))) return;
        R(0) = 1;
        gm_set_u8(R(3) + 2362, (uint8_t)R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 2344));
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 256), R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = 0;
    gm_set_u8(R(3) + 2362, (uint8_t)R(0));
}

/* 0x809A4510: not read further (by use): no calls; fields + 258, + 2346, + 2363 */
static void ea_a4510(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    int skip_11 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        if (CMPS(R(0), 512) < 0) {
            skip_11 = 1;
        }
        if (!skip_11) {
            R(4) = 1;
            skip_11 = 1;
        }
    }
    if (!skip_11) {
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        if (CMPS(R(0), -512) <= 0) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 2346));
        R(0) = R(0) - R(6);
        st16(base, (R(3) + 2346), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            skip_12 = 1;
        }
        if (!skip_12) {
            R(0) = 0;
            st16(base, (R(3) + 2346), R(0));
            skip_12 = 1;
        }
    }
    if (!skip_12) {
        R(0) = (int16_t)ld16(base, (R(3) + 2346));
        R(0) = R(0) + R(6);
        st16(base, (R(3) + 2346), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), R(5)) >= 0) {
            st16(base, (R(3) + 2346), R(5));
        }
    }
    R(0) = gm_u8(R(3) + 2363);
    if (CMPS(R(0), 0) == 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 2346));
        R(4) = (int16_t)ld16(base, (R(3) + 258));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 258), R(0));
        if ((!CR_BIT(ctx, 2))) return;
        R(0) = 1;
        gm_set_u8(R(3) + 2363, (uint8_t)R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 2346));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 258), R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = 0;
    gm_set_u8(R(3) + 2363, (uint8_t)R(0));
}

/* 0x809A45E0: not read further (by use): calls SmoothRotation__FPsss; fields + 260, + 2348 */
static void ea_a45e0(GM_CTX) {
    I2_FN(0x809A45E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 2348);
    if (CMPU(R(5), 0x2u) >= 0) {
        R(3) = 1;
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, sp + 8, R(0));
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = EA_RO_D580;
    NV_R(31, 0);
    R(0) = gm_u8(R(3) + 2349);
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    if (CMPS(R(0), 0) == 0) {
        R(0) = (uint32_t)-(int32_t)R(4);
        R(4) = (int16_t)R(0);
    }
    R(3) = sp + 8;
    R(4) = (int16_t)R(4);
    R(5) = 64;
    BL(0x809A464Cu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(30) + 2348);
        R(0) = R(3) + 1;
        gm_set_u8(R(30) + 2348, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x2u) >= 0) {
            NV_R(31, 1);
        }
    }
    R(0) = (int16_t)ld16(base, sp + 8);
    R(3) = R(31);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
}

/* 0x809A46A0: daEnAkoya_c::initializeState_DownWait (its StateID's, sinit) */
static void ea_initializeState_DownWait(GM_CTX) {
    I2_FN(0x809A46A0u);
    R(4) = 1;
    NV_R(31, EA_RO_D490);
    NV_R(30, R(3));
    BL(0x809A46C8u, hle_fn_3_1510);
    LFS(1, R(30) + 1516);
    R(3) = R(30) + 1476;
    BL(0x809A46D4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(2, R(31) + 164);
    R(0) = 0;
    LFS(1, R(31) + 244);
    LFS(0, R(31) + 248);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 2);
    st16(base, (R(30) + 2342), R(0));
}

/* 0x809A4720: daEnAkoya_c::finalizeState_DownWait (its StateID's, sinit) */
static void ea_finalizeState_DownWait(GM_CTX) {
    return;
}

/* 0x809A4730: daEnAkoya_c::executeState_DownWait (its StateID's, sinit) */
static void ea_executeState_DownWait(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EA_SID_DOWNMOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809A4750: daEnAkoya_c::initializeState_DownMove (its StateID's, sinit) */
static void ea_initializeState_DownMove(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2312, R(0));
}

/* 0x809A4760: daEnAkoya_c::finalizeState_DownMove (its StateID's, sinit) */
static void ea_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x809A4770: daEnAkoya_c::executeState_DownMove (its StateID's, sinit) */
static void ea_executeState_DownMove(GM_CTX) {
    I2_FN(0x809A4770u);
    gptr sp = gm_frame_sp;
    NV_R(31, EA_RO_D490);
    NV_R(30, R(3));
    BL(0x809A4798u, hle_fn_3_15A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2316);
        if (CMPS(R(0), 0) == 0) skip_13 = 1;
    }
    if (!skip_13) {
        LFS(0, R(31) + 172);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x809A47BCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809A47C4u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x809A47CCu, hle_fn_3_F50);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x809A47D8u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, R(31) + 164);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 2;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_ANGLEDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A4824u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 164);
        STFS(R(30) + AC_SPEED_X, 0);
        R(3) = EA_DATA_5B1C;
        R(5) = R(30) + AC_POS_X;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809A4854u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(0) = R(29) & 0xFFu;
        if (CMPU(R(0), 0x3u) != 0) {
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(30) + 840, (uint8_t)R(29));
                R(3) = R(30);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = EA_SID_ANGLEDOWN;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809A4908u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
        R(3) = gm_u32(R(30) + 2312);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 2312, R(0));
        if (CMPS(R(0), 3) >= 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 2312, R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = EA_SID_VIBRATIONMOVE;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A48A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(0), 1) == 0) {
            R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
            R(3) = 0;
            gm_set_u8(R(30) + 2348, (uint8_t)R(3));
            if (CMPS(R(0), 0) > 0) {
                gm_set_u8(R(30) + 2349, (uint8_t)R(3));
            } else {
                R(0) = 1;
                gm_set_u8(R(30) + 2349, (uint8_t)R(0));
            }
            LFS(0, R(31) + 260);
            STFS(R(30) + AC_SPEED_Y, 0);
            return;
        }
        LFS(0, R(31) + 264);
        STFS(R(30) + AC_SPEED_Y, 0);
        return;
    }
    R(0) = gm_u32(R(30) + 2312);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 164);
        if (!wm_fle(GM_PASS, 1, 0)) {
            return;
        }
        R(5) = (int16_t)ld16(base, (R(30) + 2342));
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        R(0) = R(5) + 512;
        st16(base, (R(30) + 2342), R(0));
        BL(0x809A4944u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = (int16_t)ld16(base, (R(30) + 2342));
        R(4) = sp + 8;
        st16(base, sp + 8, R(0));
        NV_R(29, R(3));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 268);
        FS(1, F(0) * F(1));
        BL(0x809A4964u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) + 260);
        R(0) = R(29) & 0xFFu;
        CR0(ctx, R(0));
        FS(2, F(0) * F(1));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 272);
            FS(2, F(2) - F(0));
        } else {
            LFS(0, R(31) + 272);
            FS(2, F(2) + F(0));
        }
        F(1) = frsp(F(2));
        LFS(0, R(31) + 164);
        STFS(R(30) + AC_SPEED_X, 2);
        R(0) = 0;
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
        }
        R(5) = rotl32(R(0), 1) & 0x1FEu;
        R(3) = R(31) + 252;
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = (int16_t)ld16(base, (R(3) + R(5)));
        R(0) = R(4) + R(0);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 768) < 0) {
            if (CMPS(R(0), -768) > 0) {
                return;
            }
        }
        R(3) = R(31) + 256;
        R(0) = (int16_t)ld16(base, (R(3) + R(5)));
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        return;
    }
    R(3) = R(30);
    BL(0x809A49E8u, hle_fn_3_1810);
}

/* 0x809A4A10: daEnAkoya_c::initializeState_VibrationMove (its StateID's, sinit) */
static void ea_initializeState_VibrationMove(GM_CTX) {
    return;
}

/* 0x809A4A20: daEnAkoya_c::finalizeState_VibrationMove (its StateID's, sinit) */
static void ea_finalizeState_VibrationMove(GM_CTX) {
    return;
}

/* 0x809A4A30: daEnAkoya_c::executeState_VibrationMove (its StateID's, sinit) */
static void ea_executeState_VibrationMove(GM_CTX) {
    I2_FN(0x809A4A30u);
    NV_R(31, R(3));
    BL(0x809A4A48u, hle_fn_3_1810);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_CLOSEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A4A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809A4A80: daEnAkoya_c::initializeState_OpenWait (its StateID's, sinit) */
static void ea_initializeState_OpenWait(GM_CTX) {
    GM_FN(0x809A4A80u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_16_5AB0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 2304, R(0));
}

/* 0x809A4AB0: daEnAkoya_c::finalizeState_OpenWait (its StateID's, sinit) */
static void ea_finalizeState_OpenWait(GM_CTX) {
    return;
}

/* 0x809A4AC0: daEnAkoya_c::executeState_OpenWait (its StateID's, sinit) */
static void ea_executeState_OpenWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 2304);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2304, R(0));
    }
    R(0) = gm_u32(R(3) + 2304);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + 96);
    R(4) = EA_SID_CLOSEBEFORE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809A4AF8: (empty; no StateID or vtable here refers to it) (by use) */
static void ea_noop_a4af8(GM_CTX) {
    return;
}

/* 0x809A4B00: daEnAkoya_c::initializeState_CloseBefore (its StateID's, sinit) */
static void ea_initializeState_CloseBefore(GM_CTX) {
    R(4) = 2;
    hle_fn_3_1510(ctx, base); return;
}

/* 0x809A4B10: daEnAkoya_c::finalizeState_CloseBefore (its StateID's, sinit) */
static void ea_finalizeState_CloseBefore(GM_CTX) {
    return;
}

/* 0x809A4B20: daEnAkoya_c::executeState_CloseBefore (its StateID's, sinit) */
static void ea_executeState_CloseBefore(GM_CTX) {
    I2_FN(0x809A4B20u);
    NV_R(31, R(3));
    R(3) = R(3) + 1476;
    BL(0x809A4B3Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_CLOSE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A4B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A4B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809A4B90: daEnAkoya_c::initializeState_Close (its StateID's, sinit) */
static void ea_initializeState_Close(GM_CTX) {
    I2_FN(0x809A4B90u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    NV_R(30, R(3));
    BL(0x809A4BB0u, hle_fn_3_1510);
    R(0) = 0;
    gm_set_u8(R(30) + 2354, (uint8_t)R(0));
    R(3) = R(30);
    gm_set_u8(R(30) + 2356, (uint8_t)R(0));
    BL(0x809A4BC4u, hle_fn_3_9C0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809A4BD8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 517;
    R(6) = 0;
    BL(0x809A4BECu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809A4C10: daEnAkoya_c::finalizeState_Close (its StateID's, sinit) */
static void ea_finalizeState_Close(GM_CTX) {
    return;
}

/* 0x809A4C20: daEnAkoya_c::executeState_Close (its StateID's, sinit) */
static void ea_executeState_Close(GM_CTX) {
    I2_FN(0x809A4C20u);
    NV_R(31, EA_RO_D490);
    NV_R(30, R(3));
    R(3) = R(3) + 1476;
    BL(0x809A4C50u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 276);
    FU(31) = FU(1);
    if (wm_fle(GM_PASS, 1, 0)) {
        LFS(3, R(30) + 2296);
        LFS(2, R(31) + 260);
        LFS(0, R(31) + 164);
        FS(2, F(3) - F(2));
        STFS(R(30) + 2296, 2);
        if (wm_fle(GM_PASS, 2, 0)) {
            STFS(R(30) + 2296, 0);
        }
    }
    R(3) = 0x80AD0000u;
    LFS(2, F_4_5ABC);
    cr_fcmp(ctx, 0, F(1), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_14 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 216);
        FS(0, F(0) + F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(30) + 2354);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 2354, (uint8_t)R(0));
                R(3) = R(30) + 328;
                BL(0x809A4CC8u, hle_ActivePhysics_AddToList);
            }
            R(3) = R(30);
            BL(0x809A4CD0u, hle_fn_3_A00);
            skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + 216);
        LFS(0, F_4_5ABC);
        FS(0, F(2) + F(0));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u8(R(30) + 2354);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30);
                BL(0x809A4D04u, hle_fn_3_A00);
                R(0) = 0;
                gm_set_u8(R(30) + 2354, (uint8_t)R(0));
                R(3) = R(30) + 328;
                BL(0x809A4D14u, hle_removeFromList__13ActivePhysicsFv);
                LFS(1, R(31) + 168);
                R(3) = R(30) + 1576;
                BL(0x809A4D20u, hle_fn_8007FD10);
            }
        }
    }
    LFS(0, R(31) + 280);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(0) = gm_u8(R(30) + 2356);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x809A4D44u, hle_fn_3_1200);
            R(0) = 1;
            gm_set_u8(R(30) + 2356, (uint8_t)R(0));
        }
    }
    R(3) = R(30) + 1476;
    BL(0x809A4D54u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x809A4D64u, hle_fn_3_A90);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_CLOSEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A4D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A4D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809A4DC0: daEnAkoya_c::initializeState_CloseWait (its StateID's, sinit) */
static void ea_initializeState_CloseWait(GM_CTX) {
    I2_FN(0x809A4DC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    NV_R(31, R(3));
    LFS(0, F_16_5AB4);
    R(0) = gm_u8(R(3) + 2354);
    FU(0) = fctiw_bits(F(0), 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 2304, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x809A4E00u, hle_removeFromList__13ActivePhysicsFv);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 2354, (uint8_t)R(0));
}

/* 0x809A4E20: daEnAkoya_c::finalizeState_CloseWait (its StateID's, sinit) */
static void ea_finalizeState_CloseWait(GM_CTX) {
    return;
}

/* 0x809A4E30: daEnAkoya_c::executeState_CloseWait (its StateID's, sinit) */
static void ea_executeState_CloseWait(GM_CTX) {
    I2_FN(0x809A4E30u);
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
        }
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(4) = EA_RO_D5AC;
        R(5) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 260), R(0));
        R(3) = (int16_t)R(0);
        BL(0x809A4E80u, abs_802DE514);
        if (CMPS(R(3), 512) <= 0) {
            R(0) = 0;
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
        }
    }
    R(3) = R(31);
    BL(0x809A4E98u, hle_fn_3_C10);
    R(3) = gm_u32(R(31) + 2304);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 2304, R(0));
    }
    R(0) = gm_u32(R(31) + 2304);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_OPEN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A4ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809A4EF0: daEnAkoya_c::initializeState_Open (its StateID's, sinit) */
static void ea_initializeState_Open(GM_CTX) {
    I2_FN(0x809A4EF0u);
    R(4) = 0;
    NV_R(31, EA_RO_D490);
    NV_R(30, R(3));
    BL(0x809A4F18u, hle_fn_3_1510);
    R(5) = R(30) + 2284;
    R(3) = EA_DATA_5B30;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809A4F34u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    LFS(4, R(31) + 164);
    R(0) = 0;
    LFS(3, R(31) + 288);
    LFS(2, R(31) + 184);
    LFS(1, R(31) + 200);
    LFS(0, R(31) + 168);
    gm_set_u8(R(30) + 2356, (uint8_t)R(0));
    gm_set_u8(R(30) + 2357, (uint8_t)R(0));
    gm_set_u8(R(30) + 2354, (uint8_t)R(0));
    STFS(R(30) + 2248, 4);
    STFS(R(30) + 2252, 3);
    STFS(R(30) + 2256, 2);
    STFS(R(30) + 2260, 1);
    STFS(R(30) + 2112, 4);
    STFS(R(30) + 2116, 3);
    STFS(R(30) + 2120, 2);
    STFS(R(30) + 2124, 1);
    gm_set_u32(R(30) + 2308, R(0));
    STFS(R(30) + 2300, 0);
}

/* 0x809A4FA0: daEnAkoya_c::finalizeState_Open (its StateID's, sinit) */
static void ea_finalizeState_Open(GM_CTX) {
    return;
}

/* 0x809A4FB0: daEnAkoya_c::executeState_Open (its StateID's, sinit) */
static void ea_executeState_Open(GM_CTX) {
    I2_FN(0x809A4FB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EA_RO_D490);
    NV_R(29, R(3));
    R(3) = R(3) + 1476;
    BL(0x809A4FE4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 292);
    FU(31) = FU(1);
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(3, R(29) + 2296);
        LFS(2, R(31) + 296);
        LFS(0, R(31) + 172);
        FS(2, F(3) + F(2));
        STFS(R(29) + 2296, 2);
        if (wm_fge(GM_PASS, 2, 0)) {
            STFS(R(29) + 2296, 0);
        }
    }
    LFS(0, R(31) + 300);
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(0, R(31) + 304);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(29) + 2354);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(29) + 2084;
                BL(0x809A504Cu, hle_ActivePhysics_AddToList);
                R(0) = 1;
                gm_set_u8(R(29) + 2354, (uint8_t)R(0));
            }
        }
    }
    LFS(0, R(31) + 304);
    if (wm_fge(GM_PASS, 31, 0)) {
        LFS(0, R(31) + 308);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(29) + 2354);
            if (CMPU(R(0), 0x1u) == 0) {
                LFS(4, R(31) + 312);
                R(0) = 2;
                LFS(3, R(31) + 316);
                R(3) = R(29) + 1576;
                LFS(2, R(29) + 2248);
                LFS(0, R(29) + 2256);
                STFS(R(29) + 2252, 4);
                LFS(1, R(31) + 176);
                STFS(R(29) + 2260, 3);
                STFS(R(29) + 2112, 2);
                STFS(R(29) + 2116, 4);
                STFS(R(29) + 2120, 0);
                STFS(R(29) + 2124, 3);
                gm_set_u8(R(29) + 2354, (uint8_t)R(0));
                BL(0x809A50B8u, hle_fn_8007FD10);
            }
        }
    }
    LFS(0, R(31) + 308);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(0) = gm_u8(R(29) + 2354);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29) + 2084;
            BL(0x809A50DCu, hle_removeFromList__13ActivePhysicsFv);
            R(0) = 0;
            gm_set_u8(R(29) + 2354, (uint8_t)R(0));
        }
    }
    LFS(0, R(31) + 320);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(0) = gm_u32(R(29) + 2308);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(29) + 2308, R(0));
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(29) + AC_POS_X;
            BL(0x809A511Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 8;
            R(4) = 518;
            R(6) = 0;
            BL(0x809A5130u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
    R(3) = R(29);
    BL(0x809A5138u, hle_fn_3_C10);
    R(3) = 0x80AD0000u;
    LFS(0, F_74);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(0) = gm_u8(R(29) + 2357);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x809A5160u, hle_fn_3_B20);
            R(3) = R(29);
            BL(0x809A5168u, hle_fn_3_9C0);
            R(3) = R(29);
            BL(0x809A5170u, hle_fn_3_9A0);
            R(3) = R(29);
            BL(0x809A5178u, hle_fn_3_9E0);
            R(0) = 1;
            gm_set_u8(R(29) + 2357, (uint8_t)R(0));
        }
    }
    LFS(0, R(31) + 324);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(0) = gm_u8(R(29) + 2356);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x809A51A4u, hle_fn_3_1360);
            R(0) = 1;
            gm_set_u8(R(29) + 2356, (uint8_t)R(0));
        }
    }
    R(3) = R(29) + 1476;
    BL(0x809A51B4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_OPENWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A51D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A51ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809A5210: daEnAkoya_c::initializeState_AngleDown (its StateID's, sinit) */
static void ea_initializeState_AngleDown(GM_CTX) {
    I2_FN(0x809A5210u);
    NV_R(31, EA_RO_D490);
    NV_R(30, R(3));
    R(3) = R(3) + 1576;
    BL(0x809A5238u, hle_release__9dBg_ctr_cFv);
    R(3) = R(30) + 2084;
    BL(0x809A5240u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(30);
    BL(0x809A5248u, hle_fn_3_14C0);
    R(0) = gm_u8(R(30) + 840);
    LFS(0, R(31) + 164);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 328);
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(31) + 332);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    NV_R(31, 0);
    R(0) = 0x20000u;
    gm_set_u32(R(30) + 2320, R(31));
    R(4) = R(30);
    R(3) = R(30) + 1832;
    R(7) = R(30) + 2072;
    gm_set_u32(R(30) + 2076, R(0));
    R(5) = 0;
    R(6) = 0;
    gm_set_u32(R(30) + 2080, R(31));
    gm_set_u32(R(30) + 2072, R(31));
    BL(0x809A52A8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    gm_set_u32(R(30) + 2324, R(31));
}

/* 0x809A52D0: daEnAkoya_c::finalizeState_AngleDown (its StateID's, sinit) */
static void ea_finalizeState_AngleDown(GM_CTX) {
    return;
}

/* 0x809A52E0: daEnAkoya_c::executeState_AngleDown (its StateID's, sinit) */
static void ea_executeState_AngleDown(GM_CTX) {
    I2_FN(0x809A52E0u);
    NV_R(31, R(3));
    NV_R(30, EA_RO_D490);
    BL(0x809A5304u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 840);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) + 96;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) - 96;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
    R(3) = ld16(base, (R(31) + 2340));
    R(0) = R(3) + 96;
    st16(base, (R(31) + 2340), R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x2000u) >= 0) {
        R(0) = gm_u32(R(31) + 2320);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + 840);
            LFS(0, R(30) + 248);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 336);
                STFS(R(31) + AC_SPEED_X, 0);
            } else {
                LFS(0, R(30) + 260);
                STFS(R(31) + AC_SPEED_X, 0);
            }
            R(0) = 1;
            gm_set_u32(R(31) + 2320, R(0));
        }
        R(4) = gm_u8(R(31) + 2362);
        R(3) = R(31);
        R(5) = 128;
        R(6) = 8;
        BL(0x809A5394u, hle_fn_3_1670);
        R(4) = gm_u8(R(31) + 2363);
        R(3) = R(31);
        R(5) = 16;
        R(6) = 4;
        BL(0x809A53A8u, hle_fn_3_1740);
        R(0) = gm_u32(R(31) + 2324);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 1832;
            R(4) = R(31) + AC_SPEED_X;
            BL(0x809A53C0u, checkWallEnm__5dBc_cFPf_80072CB0);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(31) + AC_SPEED_X);
                R(0) = 1;
                gm_set_u32(R(31) + 2324, R(0));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + AC_SPEED_X, 0);
            }
        }
    }
    R(0) = ld16(base, (R(31) + 2340));
    if (CMPS(R(0), 16384) >= 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EA_SID_ANGLEFALLDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A5404u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809A5420: daEnAkoya_c::initializeState_AngleFallDown (its StateID's, sinit) */
static void ea_initializeState_AngleFallDown(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_666667);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809A5430: daEnAkoya_c::finalizeState_AngleFallDown (its StateID's, sinit) */
static void ea_finalizeState_AngleFallDown(GM_CTX) {
    return;
}

/* 0x809A5440: daEnAkoya_c::executeState_AngleFallDown (its StateID's, sinit) */
static void ea_executeState_AngleFallDown(GM_CTX) {
    I2_FN(0x809A5440u);
    NV_R(31, R(3));
    BL(0x809A5458u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 2324);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1832;
        R(4) = R(31) + AC_SPEED_X;
        BL(0x809A5470u, checkWallEnm__5dBc_cFPf_80072CB0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + AC_SPEED_X);
            R(0) = 1;
            gm_set_u32(R(31) + 2324, R(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(31) + AC_SPEED_X, 0);
        }
    }
    R(4) = gm_u8(R(31) + 2362);
    R(3) = R(31);
    R(5) = 128;
    R(6) = 8;
    BL(0x809A54A0u, hle_fn_3_1670);
    R(4) = gm_u8(R(31) + 2363);
    R(3) = R(31);
    R(5) = 16;
    R(6) = 4;
    BL(0x809A54B4u, hle_fn_3_1740);
}

/* 0x809A54D0: _vf5C__9daEnemy_cFv (the symbol's name) */
static void ea__vf5C__9daEnemy_cFv(GM_CTX) {
    return;
}

/* 0x809A54E0: _vf58__9daEnemy_cFv (the symbol's name) */
static void ea__vf58__9daEnemy_cFv(GM_CTX) {
    R(3) = 8;
}

/* 0x809A54F0: _vfB8__9daEnemy_cFv (the symbol's name) */
static void ea__vfB8__9daEnemy_cFv(GM_CTX) {
    return;
}

/* 0x809A5500: _vf7C__9daEnemy_cFv (the symbol's name) */
static void ea__vf7C__9daEnemy_cFv(GM_CTX) {
    return;
}

/* 0x809A5510: _vf74__9daEnemy_cFv (the symbol's name) */
static void ea__vf74__9daEnemy_cFv(GM_CTX) {
    R(3) = 1;
}

/* 0x809A5520: _vf68__9daEnemy_cFv (the symbol's name) */
static void ea__vf68__9daEnemy_cFv(GM_CTX) {
    R(3) = 1;
}

/* 0x809A5530: _vf244__9daEnemy_cFv (the symbol's name) */
static void ea__vf244__9daEnemy_cFv(GM_CTX) {
    R(3) = 0;
}

/* 0x809A5540: _vf240__9daEnemy_cFv (the symbol's name) */
static void ea__vf240__9daEnemy_cFv(GM_CTX) {
    return;
}

/* 0x809A5550: _vf23C__9daEnemy_cFv (the symbol's name) */
static void ea__vf23C__9daEnemy_cFv(GM_CTX) {
    return;
}

/* 0x809A5560: _vf228__9daEnemy_cFv (the symbol's name) */
static void ea__vf228__9daEnemy_cFv(GM_CTX) {
    R(3) = R(3) + 1124;
    HandlesOverallScale_8009EA50(ctx, base); return;
}

/* 0x809A5570: not read further (by use): no calls */
static void ea_a5570(GM_CTX) {
    R(3) = 0;
}

/* 0x809A5580: not read further (by use): calls __dt__13ActivePhysicsFv, __dt__5dBc_cFv, __dt__9dBg_ctr_cFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv .. */
static void ea_a5580(GM_CTX) {
    I2_FN(0x809A5580u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2084;
        BL(0x809A55B0u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1832;
        R(4) = -1;
        BL(0x809A55BCu, __dt__5dBc_cFv_8006CFA0);
        R(3) = R(30) + 1576;
        R(4) = -1;
        BL(0x809A55C8u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1532;
        R(4) = -1;
        BL(0x809A55D4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x5C4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809A55E4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1412;
        R(4) = -1;
        BL(0x809A55F0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809A55FCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809A5608u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809A5614u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809A5624u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809A5650: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ea_sinit(GM_CTX) {
    I2_FN(0x809A5650u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 416;
    NV_R(27, EA_PROFILE);
    R(3) = R(27) + 824;
    NV_R(26, gm_u32(R(27) + 824));
    R(6) = R(27) + 836;
    R(5) = R(27) + 848;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EA_BSS_1468);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, EA_RO_D490);
    R(10) = gm_u32(R(27) + 836);
    R(4) = R(27) + 1184;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(28) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 848);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 348, R(26));
    gm_set_u32(sp + 352, R(12));
    gm_set_u32(sp + 356, R(11));
    gm_set_u32(sp + 360, R(10));
    gm_set_u32(sp + 364, R(9));
    gm_set_u32(sp + 368, R(8));
    gm_set_u32(sp + 372, R(7));
    gm_set_u32(sp + 376, R(6));
    gm_set_u32(sp + 380, R(0));
    BL(0x809A56DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 372));
    NV_R(30, EA_DATA_6084);
    R(12) = gm_u32(sp + 376);
    NV_R(31, 0x809A0000u);
    R(11) = gm_u32(sp + 380);
    R(4) = R(31) + 24112;
    R(10) = gm_u32(sp + 360);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 364);
    R(8) = gm_u32(sp + 368);
    R(7) = gm_u32(sp + 348);
    R(6) = gm_u32(sp + 352);
    R(0) = gm_u32(sp + 356);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5744u, __register_global_object_809A2E40);
    R(3) = R(27) + 860;
    R(6) = R(27) + 872;
    R(5) = R(27) + 884;
    NV_R(26, gm_u32(R(27) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(27) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 884);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 312, R(26));
    gm_set_u32(sp + 316, R(12));
    gm_set_u32(sp + 320, R(11));
    gm_set_u32(sp + 324, R(10));
    gm_set_u32(sp + 328, R(9));
    gm_set_u32(sp + 332, R(8));
    gm_set_u32(sp + 336, R(7));
    gm_set_u32(sp + 340, R(6));
    gm_set_u32(sp + 344, R(0));
    BL(0x809A57A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 336));
    R(12) = gm_u32(sp + 340);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 344);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 324);
    R(9) = gm_u32(sp + 328);
    R(8) = gm_u32(sp + 332);
    R(7) = gm_u32(sp + 312);
    R(6) = gm_u32(sp + 316);
    R(0) = gm_u32(sp + 320);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5800u, __register_global_object_809A2E40);
    R(3) = R(27) + 896;
    R(6) = R(27) + 908;
    R(5) = R(27) + 920;
    NV_R(26, gm_u32(R(27) + 896));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(27) + 908);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 920);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 276, R(26));
    gm_set_u32(sp + 280, R(12));
    gm_set_u32(sp + 284, R(11));
    gm_set_u32(sp + 288, R(10));
    gm_set_u32(sp + 292, R(9));
    gm_set_u32(sp + 296, R(8));
    gm_set_u32(sp + 300, R(7));
    gm_set_u32(sp + 304, R(6));
    gm_set_u32(sp + 308, R(0));
    BL(0x809A5860u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 300));
    R(12) = gm_u32(sp + 304);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 308);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 288);
    R(9) = gm_u32(sp + 292);
    R(8) = gm_u32(sp + 296);
    R(7) = gm_u32(sp + 276);
    R(6) = gm_u32(sp + 280);
    R(0) = gm_u32(sp + 284);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A58BCu, __register_global_object_809A2E40);
    R(3) = R(27) + 932;
    R(6) = R(27) + 944;
    R(5) = R(27) + 956;
    NV_R(26, gm_u32(R(27) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1284;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(27) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 956);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 240, R(26));
    gm_set_u32(sp + 244, R(12));
    gm_set_u32(sp + 248, R(11));
    gm_set_u32(sp + 252, R(10));
    gm_set_u32(sp + 256, R(9));
    gm_set_u32(sp + 260, R(8));
    gm_set_u32(sp + 264, R(7));
    gm_set_u32(sp + 268, R(6));
    gm_set_u32(sp + 272, R(0));
    BL(0x809A591Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 264));
    R(12) = gm_u32(sp + 268);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 272);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 252);
    R(9) = gm_u32(sp + 256);
    R(8) = gm_u32(sp + 260);
    R(7) = gm_u32(sp + 240);
    R(6) = gm_u32(sp + 244);
    R(0) = gm_u32(sp + 248);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5978u, __register_global_object_809A2E40);
    R(3) = R(27) + 968;
    R(6) = R(27) + 980;
    R(5) = R(27) + 992;
    NV_R(26, gm_u32(R(27) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1316;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(27) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 992);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 204, R(26));
    gm_set_u32(sp + 208, R(12));
    gm_set_u32(sp + 212, R(11));
    gm_set_u32(sp + 216, R(10));
    gm_set_u32(sp + 220, R(9));
    gm_set_u32(sp + 224, R(8));
    gm_set_u32(sp + 228, R(7));
    gm_set_u32(sp + 232, R(6));
    gm_set_u32(sp + 236, R(0));
    BL(0x809A59D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 228));
    R(12) = gm_u32(sp + 232);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 236);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 216);
    R(9) = gm_u32(sp + 220);
    R(8) = gm_u32(sp + 224);
    R(7) = gm_u32(sp + 204);
    R(6) = gm_u32(sp + 208);
    R(0) = gm_u32(sp + 212);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5A34u, __register_global_object_809A2E40);
    R(3) = R(27) + 1004;
    R(6) = R(27) + 1016;
    R(5) = R(27) + 1028;
    NV_R(26, gm_u32(R(27) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(27) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1028);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 168, R(26));
    gm_set_u32(sp + 172, R(12));
    gm_set_u32(sp + 176, R(11));
    gm_set_u32(sp + 180, R(10));
    gm_set_u32(sp + 184, R(9));
    gm_set_u32(sp + 188, R(8));
    gm_set_u32(sp + 192, R(7));
    gm_set_u32(sp + 196, R(6));
    gm_set_u32(sp + 200, R(0));
    BL(0x809A5A94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 192));
    R(12) = gm_u32(sp + 196);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 200);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 180);
    R(9) = gm_u32(sp + 184);
    R(8) = gm_u32(sp + 188);
    R(7) = gm_u32(sp + 168);
    R(6) = gm_u32(sp + 172);
    R(0) = gm_u32(sp + 176);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5AF0u, __register_global_object_809A2E40);
    R(3) = R(27) + 1040;
    R(6) = R(27) + 1052;
    R(5) = R(27) + 1064;
    NV_R(26, gm_u32(R(27) + 1040));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(27) + 1052);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1064);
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
    BL(0x809A5B50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(26, gm_u32(sp + 156));
    R(12) = gm_u32(sp + 160);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 164);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 144);
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5BACu, __register_global_object_809A2E40);
    R(3) = R(27) + 1076;
    R(6) = R(27) + 1088;
    R(5) = R(27) + 1100;
    NV_R(26, gm_u32(R(27) + 1076));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(27) + 1088);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1100);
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
    BL(0x809A5C0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(26, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 128);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5C68u, __register_global_object_809A2E40);
    R(3) = R(27) + 1112;
    R(6) = R(27) + 1124;
    R(5) = R(27) + 1136;
    NV_R(26, gm_u32(R(27) + 1112));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(27) + 1124);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1136);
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
    BL(0x809A5CC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(26, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(4) = R(31) + 24112;
    R(11) = gm_u32(sp + 92);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 72);
    R(9) = gm_u32(sp + 76);
    R(8) = gm_u32(sp + 80);
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(28) + 528, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5D24u, __register_global_object_809A2E40);
    R(3) = R(27) + 1148;
    R(6) = R(27) + 1160;
    R(5) = R(27) + 1172;
    NV_R(26, gm_u32(R(27) + 1148));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(27) + 1160);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1172);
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
    BL(0x809A5D84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 48));
    R(12) = gm_u32(sp + 52);
    R(7) = R(26);
    R(11) = gm_u32(sp + 56);
    R(4) = R(31) + 24112;
    R(10) = gm_u32(sp + 36);
    R(5) = R(28) + 576;
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809A5DE0u, __register_global_object_809A2E40);
    LFS(3, R(29) + 180);
    R(3) = R(28) + 644;
    LFS(2, R(29) + 176);
    R(11) = sp + 416;
    LFS(1, R(29) + 184);
    LFS(0, R(29) + 164);
    STFS(R(28) + 644, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x809A5FB0: the profile's build (EN_AUTOSCR): new daEnAutoscr_c, its constructor inlined */
static void en_build(GM_CTX) {
    I2_FN(0x809A5FB0u);
    R(3) = 1320;
    BL(0x809A5FC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809A5FD8u, hle___ct__5dEn_cFv);
        R(3) = EN_DATA_60C8;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809A6000: not read further (by use): no calls; fields + 4 */
static void en_a6000(GM_CTX) {
    R(8) = 0x80430000u;
    R(10) = gm_u32(R(3) + FB_PARAM);
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(5) = 0x80430000u;
    R(9) = gm_u32(INFO_P);
    R(0) = R(10) & 0xFu;
    R(4) = R(4) + 0x90000u;
    R(7) = rotl32(R(10), 28) & 0xFu;
    gm_set_u8(R(4) + 192, (uint8_t)R(0));
    R(6) = rotl32(R(10), 24) & 0xFFu;
    R(5) = rotl32(R(10), 16) & 0xFu;
    R(0) = rotl32(R(10), 12) & 0xFu;
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 193, (uint8_t)R(7));
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 194, (uint8_t)R(6));
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 195, (uint8_t)R(5));
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 196, (uint8_t)R(0));
    R(0) = gm_u32(R(9) + 2804);
    if (CMPS(R(0), 0) >= 0) {
        R(4) = gm_u32(R(8) - 25136);
        R(0) = rotl32(R(10), 8) & 0xFFu;
        R(4) = R(4) + 0x90000u;
        gm_set_u32(R(4) + 236, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(3) + 1316, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x809A6090: not read further (by use): calls fn_8007A6A0, __shl2i, set__10dFlagMgr_cFUcibbbUi; fields + 853, + 1316 */
static void en_a6090(GM_CTX) {
    I2_FN(0x809A6090u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(DBG_C_M_BG_P));
    R(4) = R(31) + 0x90000u;
    R(0) = gm_u8(R(4) + 196);
    if (CMPU(R(0), 0x3u) >= 0) {
        R(0) = gm_u8(R(3) + 1316);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
        R(3) = R(31);
        BL(0x809A60D4u, fn_8007A6A0);
        R(0) = 1;
        gm_set_u8(R(30) + 1316, (uint8_t)R(0));
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 1316);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u8(R(30) + 853);
        R(4) = 1;
        R(3) = 0;
        R(5) = R(5) - 1;
        BL(0x809A6100u, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24456);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) & R(3);
        R(3) = R(5) & R(4);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
        R(3) = R(31);
        BL(0x809A6128u, fn_8007A6A0);
        R(0) = 1;
        gm_set_u8(R(30) + 1316, (uint8_t)R(0));
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(4) + 198);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u8(R(3) + 852);
            if (CMPS(R(4), 0) != 0) {
                R(3) = 0x80430000u;
                R(0) = R(4) - 1;
                R(3) = gm_u32(R(3) - 24456);
                R(4) = R(0) & 0xFFu;
                R(5) = 0;
                R(6) = 1;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x809A617Cu, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809A61A0: not read further (by use): no calls */
static void en_a61a0(GM_CTX) {
    R(3) = 1;
}

/* 0x809A61C0: not read further (by use): calls __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void en_a61c0(GM_CTX) {
    I2_FN(0x809A61C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809A61ECu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809A61FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809A6220: the profile's build (EN_BAKUBAKU): new daEnBuku_c, its constructor inlined */
static void eb_build(GM_CTX) {
    I2_FN(0x809A6220u);
    R(3) = 1768;
    BL(0x809A623Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809A624Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EB_DATA_63A0;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809A6260u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809A6270u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809A627Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1468;
        R(4) = EB_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809A6290u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(31);
}

/* 0x809A62B0: not read further (by use): calls fn_8006CF10, eb_a67f0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, eb_a6b50, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 172, + 258, + 1280, + 1632, + 1636, + 1640, + 1644 */
static void eb_a62b0(GM_CTX) {
    I2_FN(0x809A62B0u);
    R(4) = 227;
    NV_R(30, EB_RO_D5F0);
    NV_R(29, R(3));
    BL(0x809A62DCu, hle_fn_8006CF10);
    if (CMPS(R(3), 2) >= 0) {
        R(3) = 2;
    } else {
        R(3) = R(29);
        BL(0x809A62F4u, hle_fn_3_3A20);
        LFS(2, R(30) + 128);
        NV_R(31, 0);
        LFS(1, R(30) + 132);
        R(4) = R(29);
        LFS(0, R(30) + 136);
        R(3) = R(29) + 328;
        STFS(R(29) + AC_SCALE_X, 2);
        R(5) = R(30) + 76;
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 2);
        gm_set_u8(R(29) + 877, (uint8_t)R(31));
        gm_set_u8(R(29) + 1757, (uint8_t)R(31));
        st16(base, (R(29) + 1714), R(31));
        STFS(R(29) + 1632, 1);
        STFS(R(29) + 1636, 1);
        STFS(R(29) + 1640, 0);
        STFS(R(29) + 1644, 0);
        BL(0x809A633Cu, hle_ActivePhysics_InitWithStruct);
        LFS(3, R(29) + 1632);
        R(0) = 1;
        LFS(2, R(29) + 1636);
        R(3) = R(29) + 328;
        LFS(1, R(29) + 1640);
        LFS(0, R(29) + 1644);
        STFS(R(29) + 356, 3);
        STFS(R(29) + 360, 2);
        STFS(R(29) + 364, 1);
        STFS(R(29) + 368, 0);
        gm_set_u8(R(29) + 486, (uint8_t)R(0));
        BL(0x809A636Cu, hle_ActivePhysics_AddToList);
        R(4) = R(29);
        R(3) = R(29) + 1468;
        R(5) = R(30) + 40;
        BL(0x809A637Cu, hle_ActivePhysics_InitWithStruct);
        R(4) = 0x80430000u;
        R(3) = R(29) + 1468;
        R(0) = gm_u8(D_80429D28);
        gm_set_u8(R(29) + 1628, (uint8_t)R(0));
        BL(0x809A6390u, hle_ActivePhysics_AddToList);
        R(3) = R(29);
        BL(0x809A6398u, hle_fn_3_3D80);
        R(0) = -1;
        st16(base, (R(29) + 1724), R(31));
        R(3) = R(29);
        R(4) = R(29) + AC_POS_X;
        gm_set_u8(R(29) + 1748, (uint8_t)R(31));
        gm_set_u8(R(29) + 1740, (uint8_t)R(0));
        st16(base, (R(29) + 1716), R(31));
        gm_set_u8(R(29) + 1732, (uint8_t)R(0));
        st16(base, (R(29) + 1726), R(31));
        gm_set_u8(R(29) + 1749, (uint8_t)R(31));
        gm_set_u8(R(29) + 1741, (uint8_t)R(0));
        st16(base, (R(29) + 1718), R(31));
        gm_set_u8(R(29) + 1733, (uint8_t)R(0));
        st16(base, (R(29) + 1728), R(31));
        gm_set_u8(R(29) + 1750, (uint8_t)R(31));
        gm_set_u8(R(29) + 1742, (uint8_t)R(0));
        st16(base, (R(29) + 1720), R(31));
        gm_set_u8(R(29) + 1734, (uint8_t)R(0));
        st16(base, (R(29) + 1730), R(31));
        gm_set_u8(R(29) + 1751, (uint8_t)R(31));
        gm_set_u8(R(29) + 1743, (uint8_t)R(0));
        st16(base, (R(29) + 1722), R(31));
        gm_set_u8(R(29) + 1735, (uint8_t)R(0));
        BL(0x809A63F8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(5) = R(30) + 112;
        R(7) = rotl32(R(3), 2) & 0x3FCu;
        LFS(2, R(30) + 132);
        R(6) = R(30) + 32;
        LFS(1, R(30) + 140);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(4) = R(30) + 20;
        LFS(3, R(6) + R(7));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        LFS(6, R(5) + 4);
        R(4) = EB_SID_SWIM;
        LFS(7, R(30) + 112);
        LFS(4, R(5) + 12);
        LFS(5, R(5) + 8);
        LFS(0, R(29) + AC_POS_X);
        gm_set_u8(R(29) + 840, (uint8_t)R(3));
        gm_set_u8(R(29) + 1761, (uint8_t)R(3));
        R(3) = R(29);
        st16(base, (R(29) + 1280), R(31));
        STFS(R(29) + AC_SPEED_X, 3);
        STFS(R(29) + AC_SPEED_Y, 2);
        STFS(R(29) + AC_SPEED_Z, 2);
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        STFS(R(29) + 208, 2);
        STFS(R(29) + 212, 1);
        STFS(R(29) + 216, 2);
        STFS(R(29) + 800, 7);
        STFS(R(29) + 804, 6);
        STFS(R(29) + 792, 5);
        STFS(R(29) + 796, 4);
        STFS(R(29) + 1704, 1);
        STFS(R(29) + 1696, 0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A648Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x809A64B0: not read further (by use): calls eb_a6970, eb_a6fa0, eb_a7430, eb_a6590, eb_a6b50, clear__13ActivePhysicsFv; fields + 1714 */
static void eb_a64b0(GM_CTX) {
    I2_FN(0x809A64B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 1714));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1714), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A64E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809A64F0u, hle_fn_3_3BA0);
    R(3) = R(31);
    BL(0x809A64F8u, hle_fn_3_41D0);
    R(3) = R(31);
    BL(0x809A6500u, hle_fn_3_4660);
    R(3) = R(31);
    BL(0x809A6508u, hle_fn_3_37C0);
    R(3) = R(31);
    BL(0x809A6510u, hle_fn_3_3D80);
    R(3) = R(31) + 1468;
    BL(0x809A6518u, hle_clear__13ActivePhysicsFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809A6530: not read further (by use): no calls */
static void eb_a6530(GM_CTX) {
    I2_FN(0x809A6530u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A654Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809A6560: not read further (by use): calls removeFromList__13ActivePhysicsFv */
static void eb_a6560(GM_CTX) {
    I2_FN(0x809A6560u);
    R(3) = R(3) + 1468;
    BL(0x809A6574u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x809A6590: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1704 (by use) */
static void eb_calcModel_6590(GM_CTX) {
    I2_FN(0x809A6590u);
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
    BL(0x809A65E8u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809A65FCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809A6610u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 1704);
    LFS(1, F_0_D674);
    R(3) = sp + 136;
    FU(3) = FU(1);
    BL(0x809A6628u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 136;
    R(5) = R(3);
    BL(0x809A6638u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809A664Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 1704);
    R(3) = sp + 88;
    LFS(1, R(31) - 10636);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x809A6664u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x809A6674u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809A6688u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x809A6694u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809A66A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x809A66ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1348;
    R(5) = sp + 184;
    R(4) = 0;
    BL(0x809A66BCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) - 10636);
    R(3) = 0x80AD0000u;
    LFS(2, F_4_D680);
    R(3) = sp + 40;
    FU(3) = FU(1);
    BL(0x809A66D4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 184;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x809A66E4u, PSMTXConcat_801C0540);
    LFS(2, sp + 228);
    R(3) = R(30) + 1348;
    LFS(1, sp + 212);
    R(5) = sp + 184;
    LFS(0, sp + 196);
    R(4) = 3;
    STFS(R(30) + 1660, 0);
    STFS(R(30) + 1664, 1);
    STFS(R(30) + 1668, 2);
    BL(0x809A670Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 228);
    LFS(1, sp + 212);
    LFS(0, sp + 196);
    STFS(R(30) + 1672, 0);
    STFS(R(30) + 1676, 1);
    STFS(R(30) + 1680, 2);
}

/* 0x809A6740: not read further (by use): no calls; fields + 1757 */
static void eb_a6740(GM_CTX) {
    I2_FN(0x809A6740u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1757);
    NV_R(31, gm_u32(R(4) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, gm_u32(R(5) + 4));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A6784u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(4) = R(29);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A67A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A67BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(4);
    R(3) = R(31) + R(0);
    gm_set_u8(R(3) + 1736, (uint8_t)R(4));
}

/* 0x809A67F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void eb_createModel_67f0(GM_CTX) {
    I2_FN(0x809A67F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809A6830u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x809A6848u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 32;
    BL(0x809A6858u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809A687Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809A6884u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 44;
    BL(0x809A6890u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809A68B4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809A68CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_D684);
    R(4) = R(29) + 1412;
    BL(0x809A68E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1316;
    BL(0x809A68E8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809A6910: not read further (by use): calls fn_80078470; fields + 840, + 1672, + 1676, + 1692 */
static void eb_a6910(GM_CTX) {
    R(4) = gm_u32(R(3) + 1692);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1692, R(0));
    }
    R(0) = gm_u32(R(3) + 1692);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 840);
    R(6) = 24;
    LFS(1, R(3) + 1672);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = EB_RO_D688;
    LFS(0, R(4) + R(0));
    R(5) = 0x80430000u;
    gm_set_u32(R(3) + 1692, R(6));
    R(4) = 3;
    FS(1, F(1) + F(0));
    LFS(2, R(3) + 1676);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(5) = 1;
    fn_80078470(ctx, base); return;
}

/* 0x809A696C: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_a696c(GM_CTX) {
    return;
}

/* 0x809A6970: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 256, + 258 */
static void eb_a6970(GM_CTX) {
    I2_FN(0x809A6970u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    NV_R(29, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 12, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80AD0000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x809A69BCu, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    NV_R(31, 0x80AD0000u);
    LFS(0, F_16_D678);
    R(3) = sp + 10;
    st16(base, sp + 10, R(0));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 10608);
    FS(1, F(0) * F(1));
    BL(0x809A69E4u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    R(3) = sp + 8;
    LFS(0, R(31) - 10632);
    st16(base, sp + 8, R(0));
    FS(30, F(0) * F(1));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 10608);
    FS(1, F(0) * F(1));
    BL(0x809A6A08u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(31, F(31) * F(1));
    FU(0) = FU(30) ^ 0x8000000000000000ull;
    STFS(R(29) + 1496, 31);
    STFS(R(29) + 1500, 0);
}

/* 0x809A6A50: not read further (by use): no calls; fields + 4 */
static void eb_a6a50(GM_CTX) {
    I2_FN(0x809A6A50u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(5) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(5) + 96);
        R(3) = R(5);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A6A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 1;
        R(0) = (int8_t)R(0);
        R(3) = R(31) + R(0);
        gm_set_u8(R(3) + 1744, (uint8_t)R(4));
    }
    R(0) = gm_u8(R(30) + 45);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 304);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A6AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(30) + 45);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 308);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A6AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809A6B20: not read further (by use): calls fn_80097EA0 */
static void eb_a6b20(GM_CTX) {
    I2_FN(0x809A6B20u);
    BL(0x809A6B30u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809A6B50: not read further (by use): no calls */
static void eb_a6b50(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u8(R(3) + 1736, (uint8_t)R(4));
    gm_set_u8(R(3) + 1744, (uint8_t)R(0));
    gm_set_u8(R(3) + 1737, (uint8_t)R(4));
    gm_set_u8(R(3) + 1745, (uint8_t)R(0));
    gm_set_u8(R(3) + 1738, (uint8_t)R(4));
    gm_set_u8(R(3) + 1746, (uint8_t)R(0));
    gm_set_u8(R(3) + 1739, (uint8_t)R(4));
    gm_set_u8(R(3) + 1747, (uint8_t)R(0));
}

/* 0x809A6B80: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E6C0 */
static void eb_a6b80(GM_CTX) {
    I2_FN(0x809A6B80u);
    R(3) = (int8_t)R(4);
    BL(0x809A6B94u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809A6BA0u, fn_8013E6C0);
    }
}

/* 0x809A6BB0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E7C0 */
static void eb_a6bb0(GM_CTX) {
    I2_FN(0x809A6BB0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 1752);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809A6BE4u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                BL(0x809A6BF0u, fn_8013E7C0);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A6C20: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013E630 */
static void eb_a6c20(GM_CTX) {
    I2_FN(0x809A6C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(26, 0);
    NV_R(28, R(24));
    NV_R(25, 0);
    NV_R(29, 61);
    NV_R(30, 0);
    NV_R(31, -1);
    for (;;) {
        NV_R(27, R(24) + R(25));
        R(0) = gm_u8(R(27) + 1748);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(27) + 1740);
            R(3) = (int8_t)R(0);
            if (CMPS(R(3), -1) != 0) {
                BL(0x809A6C74u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x809A6C80u, fn_8013E630);
                    st16(base, (R(28) + 1716), R(29));
                    NV_R(26, 1);
                    R(0) = gm_u8(R(27) + 1740);
                    gm_set_u8(R(27) + 1732, (uint8_t)R(0));
                    gm_set_u8(R(27) + 1748, (uint8_t)R(30));
                    gm_set_u8(R(27) + 1740, (uint8_t)R(31));
                    st16(base, (R(28) + 1724), R(30));
                }
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 2);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
    R(3) = R(26);
}

/* 0x809A6CD0: not read further (by use): calls getPlayer__9daPyMng_cFi, eb_a6c20, fn_8013E630, fn_80170A00; fields + 96, + 840, + 1660, + 1664, + 1758 */
static void eb_a6cd0(GM_CTX) {
    I2_FN(0x809A6CD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u8(R(3) + 1758);
    FU(31) = FU(1);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(28, EB_RO_D5F0);
    int skip_15 = 0;
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, 0);
        NV_R(29, 1);
        for (;;) {
            NV_R(27, R(31) + R(26));
            R(0) = gm_u8(R(27) + 1736);
            R(3) = (int8_t)R(0);
            if (CMPS(R(3), -1) != 0) {
                R(0) = gm_u8(R(27) + 1748);
                if (CMPS(R(0), 0) == 0) {
                    BL(0x809A6D44u, hle_getPlayer__9daPyMng_cFi);
                    R(12) = gm_u32(R(3) + 96);
                    NV_R(25, R(3));
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A6D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(25) + 96);
                        R(3) = R(25);
                        R(4) = R(31);
                        R(5) = 12;
                        R(12) = gm_u32(R(12) + 1012);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809A6D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) != 0) {
                            gm_set_u8(R(27) + 1748, (uint8_t)R(29));
                        }
                    }
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        LFS(0, R(28) + 164);
        if (wm_fge(GM_PASS, 31, 0)) {
            LFS(0, R(28) + 168);
            if (wm_fle(GM_PASS, 31, 0)) {
                LFS(0, R(28) + 172);
                R(3) = R(31);
                STFS(R(31) + AC_POS_Z, 0);
                BL(0x809A6DC4u, hle_fn_3_3E50);
                if (CMPS(R(3), 0) == 0) {
                    skip_15 = 1;
                }
                if (!skip_15) {
                    R(0) = gm_u8(R(31) + 840);
                    gm_set_u8(R(31) + 1761, (uint8_t)R(0));
                    R(3) = R(31);
                    R(4) = EB_SID_SWIM;
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A6DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 64;
                    return;
                }
            }
        }
        if (!skip_15) {
            LFS(29, R(28) + 132);
            NV_R(27, R(31));
            LFS(30, R(28) + 176);
            NV_R(24, 0);
            NV_R(29, 1);
            NV_R(30, 61);
            for (;;) {
                NV_R(26, R(31) + R(24));
                R(0) = gm_u8(R(26) + 1740);
                R(3) = (int8_t)R(0);
                if (CMPS(R(3), -1) != 0) {
                    BL(0x809A6E24u, hle_getPlayer__9daPyMng_cFi);
                    R(0) = ld16(base, (R(27) + 1724));
                    NV_R(25, R(3));
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = gm_u8(R(26) + 1748);
                        if (CMPS(R(0), 0) != 0) {
                            LFS(3, R(3) + 176);
                            LFS(4, R(3) + 172);
                            LFS(1, R(31) + 1664);
                            LFS(0, R(31) + 1660);
                            LFS(2, R(3) + 180);
                            FS(1, F(1) - F(3));
                            FS(0, F(0) - F(4));
                            STFS(sp + 20, 4);
                            STFS(sp + 24, 3);
                            STFS(sp + 28, 2);
                            STFS(sp + 8, 0);
                            STFS(sp + 12, 1);
                            STFS(sp + 16, 29);
                            BL(0x809A6E78u, fn_8013E630);
                            st16(base, (R(27) + 1724), R(29));
                            R(3) = sp + 8;
                            st16(base, (R(27) + 1716), R(30));
                            R(0) = gm_u8(R(26) + 1740);
                            gm_set_u8(R(26) + 1732, (uint8_t)R(0));
                            gm_set_u8(R(26) + 1752, (uint8_t)R(29));
                            BL(0x809A6E94u, hle_fn_80170A00);
                            LFS(2, sp + 8);
                            LFS(1, sp + 12);
                            FS(4, F(2) * F(30));
                            LFS(0, sp + 16);
                            FS(3, F(1) * F(30));
                            LFS(1, sp + 20);
                            FS(2, F(0) * F(30));
                            LFS(0, sp + 24);
                            FS(1, F(1) + F(4));
                            STFS(sp + 8, 4);
                            FS(0, F(0) + F(3));
                            LFS(4, sp + 28);
                            STFS(sp + 12, 3);
                            STFS(sp + 16, 2);
                            STFS(R(25) + 172, 1);
                            STFS(R(25) + 176, 0);
                            STFS(sp + 20, 1);
                            STFS(sp + 24, 0);
                            STFS(R(25) + 180, 4);
                        }
                    }
                    STFS(R(25) + 268, 29);
                    STFS(R(25) + 232, 29);
                    STFS(R(25) + 236, 29);
                    STFS(R(25) + 240, 29);
                }
                NV_R(24, R(24) + 1);
                NV_R(27, R(27) + 2);
                if (CMPS(R(24), 4) >= 0) break;
                GM_LOOP();
            }
        }
    }
    LFS(0, R(28) + 180);
    if (wm_fge(GM_PASS, 31, 0)) {
        R(3) = R(31);
        BL(0x809A6F18u, hle_fn_3_3E50);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 840);
            gm_set_u8(R(31) + 1761, (uint8_t)R(0));
            R(3) = R(31);
            R(4) = EB_SID_SWIM;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A6F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_ATTACKWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809A6F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 64;
}

/* 0x809A6FA0: not read further (by use): calls eb_a6b80 */
static void eb_a6fa0(GM_CTX) {
    I2_FN(0x809A6FA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(27, 0);
    NV_R(29, R(26));
    NV_R(30, 0);
    NV_R(31, -1);
    for (;;) {
        R(3) = ld16(base, (R(29) + 1716));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(29) + 1716), R(0));
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x1u) == 0) {
                NV_R(28, R(26) + R(27));
                R(3) = R(26);
                R(0) = gm_u8(R(28) + 1732);
                R(4) = (int8_t)R(0);
                BL(0x809A6FFCu, hle_fn_3_3DB0);
                st16(base, (R(29) + 1716), R(30));
                gm_set_u8(R(28) + 1732, (uint8_t)R(31));
                gm_set_u8(R(28) + 1740, (uint8_t)R(31));
                gm_set_u8(R(28) + 1748, (uint8_t)R(30));
                st16(base, (R(29) + 1724), R(30));
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 2);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x809A7040: not read further (by use): calls eb_a6b80, getPlayer__9daPyMng_cFi, fn_8013E5C0, removeFromList__13ActivePhysicsFv, eb_a7320, getDamageScore__10dEnCombo_cCFv; fields + 96 */
static void eb_a7040(GM_CTX) {
    I2_FN(0x809A7040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(29, R(3));
    NV_R(25, R(5));
    NV_R(28, R(29));
    NV_R(31, 0);
    NV_R(27, 0);
    NV_R(26, -1);
    for (;;) {
        R(0) = ld16(base, (R(28) + 1716));
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(29) + R(31);
            R(3) = R(29);
            R(0) = gm_u8(R(4) + 1732);
            R(4) = (int8_t)R(0);
            BL(0x809A708Cu, hle_fn_3_3DB0);
            st16(base, (R(28) + 1716), R(27));
        } else {
            R(0) = ld16(base, (R(28) + 1724));
            if (CMPS(R(0), 0) != 0) {
                NV_R(30, R(29) + R(31));
                R(3) = gm_u8(R(30) + 1740);
                R(3) = (int8_t)R(3);
                BL(0x809A70B0u, hle_getPlayer__9daPyMng_cFi);
                BL(0x809A70B4u, fn_8013E5C0);
                st16(base, (R(28) + 1724), R(27));
                gm_set_u8(R(30) + 1748, (uint8_t)R(27));
                gm_set_u8(R(30) + 1740, (uint8_t)R(26));
            }
        }
        NV_R(31, R(31) + 1);
        NV_R(28, R(28) + 2);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 1468;
    BL(0x809A70D8u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    BL(0x809A70E0u, hle_fn_3_4550);
    R(3) = gm_u32(R(25) + 4);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D674);
    LFS(1, R(3) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(3) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(12) = gm_u32(R(12) + 108);
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A7118u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(30, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A7130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80AD0000u;
    { uint32_t ea_ = R(8) - 10584; R(26) = ld32(base, ea_); R(8) = ea_; }
    R(6) = 0x80430000u;
    NV_R(27, gm_u32(R(8) + 4));
    R(5) = 0x80430000u;
    NV_R(28, gm_u32(R(8) + 8));
    R(4) = 0x80430000u;
    R(12) = gm_u32(R(8) + 12);
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    R(11) = gm_u32(R(8) + 16);
    R(10) = gm_u32(R(8) + 20);
    R(3) = R(29) + 1296;
    R(9) = gm_u32(R(8) + 24);
    R(8) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 8, R(26));
    LFS(3, R(7) + R(0));
    gm_set_u32(sp + 12, R(27));
    LFS(2, F_3_9);
    gm_set_u32(sp + 16, R(28));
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
    BL(0x809A71B4u, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 12);
    R(5) = 1;
    LFS(3, sp + 8);
    R(11) = sp + 80;
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(4) = gm_u32(sp + 24);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(sp + 28, R(3));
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
    gm_set_u8(sp + 36, (uint8_t)R(31));
    gm_set_u8(sp + 37, (uint8_t)R(30));
}

/* 0x809A7220: not read further (by use): calls eb_a7320, collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics */
static void eb_a7220(GM_CTX) {
    I2_FN(0x809A7220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x809A7248u, hle_fn_3_4550);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x809A7258u, collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F840);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809A7280: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void eb_setAnim_7280(GM_CTX) {
    I2_FN(0x809A7280u);
    gptr sp = gm_frame_sp;
    R(5) = EB_DATA_6394;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x809A72B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(4) = EB_RO_D6C8;
    R(3) = R(29) + 1412;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    BL(0x809A72D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1348;
    LFS(1, F_1_D684);
    R(4) = R(29) + 1412;
    BL(0x809A72ECu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 10620);
    R(3) = R(29) + 1412;
    BL(0x809A72F8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 1688, R(30));
}

/* 0x809A7320: not read further (by use): calls fn_800A77A0; fields + 911 */
static void eb_a7320(GM_CTX) {
    I2_FN(0x809A7320u);
    gptr sp = gm_frame_sp;
    R(10) = R(3);
    R(3) = 0x80430000u;
    R(0) = 7;
    R(4) = R(10) + 172;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    R(6) = 0xB000000u;
    R(3) = gm_u32(R(3) - 24816);
    R(7) = 3;
    gm_set_u32(sp + 12, R(0));
    R(8) = 0;
    R(9) = 0;
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 20, R(0));
    R(10) = gm_u8(R(10) + 911);
    BL(0x809A736Cu, fn_800A77A0);
}

/* 0x809A7380: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 792, + 796, + 800, + 804, + 841 */
static void eb_a7380(GM_CTX) {
    I2_FN(0x809A7380u);
    gptr sp = gm_frame_sp;
    R(6) = EB_RO_D5F0;
    LFS(2, R(6) + 228);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(0, R(6) + 232);
    R(4) = sp + 8;
    STFS(sp + 24, 2);
    R(5) = sp + 24;
    LFS(1, R(6) + 236);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    gm_set_u32(R(3) + 1684, R(0));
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
    R(3) = R(3) + AC_POS_X;
    BL(0x809A73FCu, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + 1684, R(0));
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 0;
}

/* 0x809A7430: not read further (by use): no calls; fields + 172, + 176, + 1640, + 1644, + 1660, + 1664 */
static void eb_a7430(GM_CTX) {
    LFS(1, R(3) + 1660);
    LFS(0, R(3) + AC_POS_X);
    LFS(2, R(3) + 1664);
    FS(3, F(1) - F(0));
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1640);
    FS(2, F(2) - F(0));
    LFS(0, R(3) + 1644);
    STFS(R(3) + 1632, 3);
    STFS(R(3) + 1636, 2);
    STFS(R(3) + 356, 3);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x809A7470: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf; fields + 172, + 232, + 1696, + 1761 */
static void eb_a7470(GM_CTX) {
    I2_FN(0x809A7470u);
    NV_R(31, EB_RO_D5F0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1761);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_16 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        LFS(2, R(3) + 1696);
        LFS(1, R(31) + 248);
        LFS(0, R(3) + 172);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            skip_17 = 1;
        }
        if (!skip_17) {
            R(0) = 2;
            skip_17 = 1;
        }
    }
    if (!skip_17) {
        LFS(2, R(31) + 248);
        LFS(1, R(3) + 1696);
        LFS(0, R(3) + 172);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
            skip_17 = 1;
        }
        if (!skip_17) {
            R(0) = 2;
        }
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(3) + 1761);
        R(5) = 0;
        LFS(1, R(31) + 252);
        R(4) = R(31) + 240;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u8(R(3) + 1759, (uint8_t)R(5));
        LFS(0, R(4) + R(0));
        STFS(R(3) + 284, 1);
        STFS(R(3) + 244, 0);
        R(3) = 0;
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = gm_u8(R(3) + 1759);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 1760);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u8(R(3) + 840);
                R(0) = 1;
                gm_set_u8(R(3) + 1760, (uint8_t)R(0));
                R(4) = R(4) ^ 0x1u;
                LFS(1, R(31) + 256);
                gm_set_u8(R(3) + 840, (uint8_t)R(4));
                gm_set_u8(R(3) + 1759, (uint8_t)R(0));
                R(3) = R(3) + 1412;
                BL(0x809A755Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
        LFS(1, R(31) + 132);
        LFS(0, R(30) + AC_SPEED_X);
        LFS(2, R(31) + 260);
        cr_fcmp(ctx, 0, F(0), F(1));
        STFS(R(30) + AC_ACCEL_F, 2);
        STFS(R(30) + AC_SPEED_MAX_X, 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 1761);
            R(3) = 1;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 1761, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x809A75B0: not read further (by use): calls fn_80097B30; fields + 1760 */
static void eb_a75b0(GM_CTX) {
    I2_FN(0x809A75B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1760);
    if (CMPS(R(0), 0) != 0) {
        R(4) = EB_RO_D604;
        R(5) = EB_RO_D608;
        BL(0x809A75E4u, hle_fn_80097B30);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 1760, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 1760);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809A7620: not read further (by use): calls fn_801611C0, SmoothRotation__FPsss; fields + 256, + 840 */
static void eb_a7620(GM_CTX) {
    I2_FN(0x809A7620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x809A7658u, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        R(4) = (int16_t)R(0);
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x809A7670u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        R(4) = (int16_t)R(0);
    }
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
    R(5) = R(31);
    st16(base, sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x809A768Cu, hle_SmoothRotation__FPsss);
    R(0) = (int16_t)ld16(base, sp + 8);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
}

/* 0x809A76B0: not read further (by use): calls fn_80170A00, eb_a7620, eb_a7470, HandleXSpeed, UpdateObjectPosBasedOnSpeedValues_real; fields + 232, + 236, + 1762 */
static void eb_a76b0(GM_CTX) {
    I2_FN(0x809A76B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(7) = EB_RO_D5F0;
    NV_R(31, R(3));
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0x7u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u8(R(3) + 1762);
        R(5) = R(7) + 264;
        LFS(2, R(3) + 236);
        R(4) = R(7) + 272;
        R(0) = rotl32(R(6), 2) & 0x4u;
        LFS(1, R(5) + R(0));
        LFS(0, R(4) + R(0));
        FS(1, F(2) + F(1));
        STFS(R(3) + 236, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(6) + 1;
            gm_set_u8(R(3) + 1762, (uint8_t)R(0));
        }
    }
    LFS(1, R(3) + 236);
    LFS(2, R(3) + 232);
    R(3) = sp + 8;
    LFS(0, R(7) + 132);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809A7730u, hle_fn_80170A00);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 64;
    BL(0x809A7740u, hle_fn_3_4850);
    R(3) = R(31);
    BL(0x809A7748u, hle_fn_3_46A0);
    R(3) = R(31);
    BL(0x809A7750u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809A7758u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x809A7770: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, eb_a7620, fn_80170A00, UpdateObjectPosBasedOnSpeedValues_real; fields + 172, + 176, + 180, + 208, + 212, + 216, + 840 */
static void eb_a7770(GM_CTX) {
    I2_FN(0x809A7770u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    FU(31) = FU(1);
    NV_R(31, R(3));
    BL(0x809A7798u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        LFS(3, R(3) + 180);
        R(5) = 0x80AD0000u;
        LFS(4, R(3) + 176);
        R(4) = R(31) + AC_POS_X;
        LFS(5, R(3) + 172);
        R(3) = R(31);
        LFS(2, R(31) + AC_POS_Z);
        LFS(1, R(31) + AC_POS_Y);
        FS(8, F(3) - F(2));
        LFS(0, R(31) + AC_POS_X);
        FS(9, F(4) - F(1));
        LFS(2, R(31) + 216);
        LFS(6, R(31) + 212);
        FS(10, F(5) - F(0));
        LFS(7, R(31) + 208);
        FS(1, F(8) + F(2));
        FS(11, F(9) + F(6));
        STFS(sp + 52, 5);
        FS(5, F(10) + F(7));
        LFS(0, F_0_D674);
        STFS(sp + 32, 11);
        STFS(sp + 36, 1);
        STFS(sp + 28, 5);
        STFS(R(31) + 1648, 5);
        LFS(1, sp + 32);
        STFS(R(31) + 1652, 1);
        LFS(1, sp + 36);
        STFS(R(31) + 1656, 1);
        STFS(sp + 56, 4);
        STFS(sp + 60, 3);
        STFS(sp + 40, 7);
        STFS(sp + 44, 6);
        STFS(sp + 48, 2);
        STFS(sp + 16, 10);
        STFS(sp + 20, 9);
        STFS(sp + 24, 8);
        STFS(sp + 36, 0);
        BL(0x809A7838u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = gm_u8(R(31) + 840);
        R(3) = R(3) & 0xFFu;
        if (CMPU(R(0), R(3)) == 0) {
            R(3) = R(31);
            R(4) = sp + 28;
            R(5) = 512;
            BL(0x809A7858u, hle_fn_3_4850);
        } else {
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            gm_set_u8(R(31) + 1760, (uint8_t)R(0));
        }
        R(3) = sp + 28;
        BL(0x809A7870u, hle_fn_80170A00);
        LFS(2, sp + 28);
        R(4) = 0x80AD0000u;
        LFS(1, sp + 36);
        R(3) = R(31);
        FS(3, F(2) * F(31));
        LFS(0, sp + 32);
        FS(1, F(1) * F(31));
        FS(2, F(0) * F(31));
        STFS(sp + 28, 3);
        LFS(0, F_0_D674);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(R(31) + AC_SPEED_X, 3);
        STFS(R(31) + AC_SPEED_Y, 2);
        STFS(R(31) + AC_SPEED_Z, 0);
        BL(0x809A78B0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    }
}

/* 0x809A78D0: not read further (by use): calls eb_a7620, fn_80170A00, UpdateObjectPosBasedOnSpeedValues_real; fields + 1648, + 1652 */
static void eb_a78d0(GM_CTX) {
    I2_FN(0x809A78D0u);
    gptr sp = gm_frame_sp;
    R(5) = 512;
    R(4) = sp + 8;
    FU(31) = FU(1);
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_D674);
    NV_R(30, R(3));
    LFS(2, R(3) + 1652);
    LFS(3, R(3) + 1648);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x809A791Cu, hle_fn_3_4850);
    R(3) = sp + 8;
    BL(0x809A7924u, hle_fn_80170A00);
    LFS(2, sp + 8);
    R(3) = R(30);
    LFS(1, sp + 16);
    FS(3, F(2) * F(31));
    LFS(0, sp + 12);
    FS(1, F(1) * F(31));
    FS(2, F(0) * F(31));
    STFS(sp + 8, 3);
    LFS(0, R(31) - 10636);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x809A7960u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x809A7980: daEnBuku_c::initializeState_Swim (its StateID's, sinit) */
static void eb_initializeState_Swim(GM_CTX) {
    I2_FN(0x809A7980u);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D674);
    R(4) = 0;
    NV_R(31, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    BL(0x809A79B0u, hle_fn_3_44B0);
    R(3) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_0_00390625);
    STFS(R(31) + AC_ACCEL_F, 0);
    gm_set_u8(R(31) + 1759, (uint8_t)R(0));
}

/* 0x809A79E0: daEnBuku_c::finalizeState_Swim (its StateID's, sinit) */
static void eb_finalizeState_Swim(GM_CTX) {
    return;
}

/* 0x809A79F0: daEnBuku_c::executeState_Swim (its StateID's, sinit) */
static void eb_executeState_Swim(GM_CTX) {
    I2_FN(0x809A79F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809A7A10u, hle_fn_3_48E0);
    R(3) = R(31);
    BL(0x809A7A18u, hle_fn_3_47E0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1412;
        LFS(1, F_0_5);
        BL(0x809A7A30u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(0) = gm_u8(R(31) + 1760);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x809A7A48u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(3) + 176);
            R(4) = 0x80AD0000u;
            LFS(4, R(3) + 172);
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, R(31) + AC_POS_X);
            FS(9, F(3) - F(1));
            LFS(6, R(31) + 212);
            FS(10, F(4) - F(0));
            LFS(7, R(31) + 208);
            LFS(2, R(3) + 180);
            FS(11, F(9) + F(6));
            FS(12, F(10) + F(7));
            LFS(1, R(31) + AC_POS_Z);
            LFS(5, R(31) + 216);
            FU(31) = FU(11) & ~0x8000000000000000ull;
            STFS(sp + 52, 4);
            FS(8, F(2) - F(1));
            FU(13) = FU(12) & ~0x8000000000000000ull;
            STFS(sp + 56, 3);
            F(4) = frsp(F(31));
            FS(3, F(8) + F(5));
            LFS(0, F_14400);
            F(1) = frsp(F(13));
            FS(4, F(4) * F(4));
            STFS(sp + 60, 2);
            FS(1, F(1) * F(1));
            STFS(sp + 40, 7);
            STFS(sp + 44, 6);
            FS(1, F(1) + F(4));
            STFS(sp + 48, 5);
            cr_fcmp(ctx, 0, F(1), F(0));
            STFS(sp + 16, 10);
            STFS(sp + 20, 9);
            STFS(sp + 24, 8);
            STFS(sp + 28, 12);
            STFS(sp + 32, 11);
            STFS(sp + 36, 3);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 980);
                ctx->ctr = R(12);
                { ctx->lr = 0x809A7AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EB_SID_SRCSWIM;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A7B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A7B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809A7B3Cu, hle_fn_3_3B40);
}

/* 0x809A7B60: daEnBuku_c::initializeState_SrcSwim (its StateID's, sinit) */
static void eb_initializeState_SrcSwim(GM_CTX) {
    R(4) = 0;
    hle_fn_3_44B0(ctx, base); return;
}

/* 0x809A7B70: daEnBuku_c::finalizeState_SrcSwim (its StateID's, sinit) */
static void eb_finalizeState_SrcSwim(GM_CTX) {
    return;
}

/* 0x809A7B80: daEnBuku_c::executeState_SrcSwim (its StateID's, sinit) */
static void eb_executeState_SrcSwim(GM_CTX) {
    I2_FN(0x809A7B80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(1, F_1_25);
    NV_R(31, R(3));
    BL(0x809A7BA0u, hle_fn_3_49A0);
    R(3) = R(31);
    BL(0x809A7BA8u, hle_fn_3_47E0);
    R(0) = gm_u8(R(31) + 1760);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 1648);
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + 1652);
        FU(2) = FU(0) & ~0x8000000000000000ull;
        LFS(0, F_6400);
        FU(3) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(2));
        F(2) = frsp(F(3));
        FS(1, F(1) * F(1));
        FS(2, F(2) * F(2));
        FS(1, F(1) + F(2));
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x809A7BF8u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_ATTACKSWIM;
            ctx->ctr = R(12);
            { ctx->lr = 0x809A7C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A7C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809A7C30u, hle_fn_3_3B40);
}

/* 0x809A7C50: daEnBuku_c::initializeState_AttackSwim (its StateID's, sinit) */
static void eb_initializeState_AttackSwim(GM_CTX) {
    I2_FN(0x809A7C50u);
    R(4) = 1;
    NV_R(30, R(3));
    BL(0x809A7C70u, hle_fn_3_44B0);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(0, F_0_75);
    NV_R(31, 0);
    LFS(1, F_3000);
    R(3) = R(30);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 1700, 0);
    gm_set_u8(R(30) + 1758, (uint8_t)R(31));
    BL(0x809A7C98u, hle_fn_3_3D80);
    st16(base, (R(30) + 1714), R(31));
    gm_set_u8(R(30) + 1756, (uint8_t)R(31));
    gm_set_u8(R(30) + 1752, (uint8_t)R(31));
    gm_set_u8(R(30) + 1753, (uint8_t)R(31));
    gm_set_u8(R(30) + 1754, (uint8_t)R(31));
    gm_set_u8(R(30) + 1755, (uint8_t)R(31));
}

/* 0x809A7CD0: daEnBuku_c::finalizeState_AttackSwim (its StateID's, sinit) */
static void eb_finalizeState_AttackSwim(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_1500);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x809A7CE0: daEnBuku_c::executeState_AttackSwim (its StateID's, sinit) */
static void eb_executeState_AttackSwim(GM_CTX) {
    I2_FN(0x809A7CE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB_RO_D5F0);
    NV_R(29, R(3));
    R(3) = R(3) + 1412;
    BL(0x809A7D14u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 136);
    FU(31) = FU(1);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809A7D38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 473;
        R(6) = 0;
        BL(0x809A7D4Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    LFS(0, R(31) + 164);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809A7D6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 474;
        R(6) = 0;
        BL(0x809A7D80u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    LFS(0, R(31) + 296);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1756);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 16;
            R(0) = 1;
            st16(base, (R(29) + 1714), R(3));
            gm_set_u8(R(29) + 1756, (uint8_t)R(0));
        }
    }
    LFS(0, R(31) + 296);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_18 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 300);
        if (wm_fle(GM_PASS, 31, 0)) {
            LFS(2, R(29) + 1700);
            LFS(1, R(31) + 236);
            LFS(0, R(31) + 176);
            FS(1, F(2) + F(1));
            STFS(R(29) + 1700, 1);
            if (!wm_fge(GM_PASS, 1, 0)) {
                skip_18 = 1;
            }
            if (!skip_18) {
                STFS(R(29) + 1700, 0);
                skip_18 = 1;
            }
        }
    }
    if (!skip_18) {
        LFS(2, R(29) + 1700);
        LFS(1, R(31) + 148);
        LFS(0, R(31) + 236);
        FS(1, F(2) - F(1));
        STFS(R(29) + 1700, 1);
        if (wm_fle(GM_PASS, 1, 0)) {
            STFS(R(29) + 1700, 0);
        }
    }
    LFS(0, R(31) + 304);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(29) + 1700);
        R(3) = R(29);
        BL(0x809A7E2Cu, hle_fn_3_49A0);
    } else {
        LFS(1, R(29) + 1700);
        R(3) = R(29);
        BL(0x809A7E3Cu, hle_fn_3_4B00);
    }
    R(3) = R(29);
    BL(0x809A7E44u, hle_fn_3_47E0);
    LFS(0, R(31) + 308);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_19 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 168);
        if (wm_fle(GM_PASS, 31, 0)) {
            R(3) = 1;
            gm_set_u8(R(29) + 1757, (uint8_t)R(3));
            R(4) = 0;
            R(0) = gm_u8(R(29) + 1744);
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(29) + 1740, (uint8_t)R(4));
                gm_set_u8(R(29) + 1758, (uint8_t)R(3));
            }
            R(0) = gm_u8(R(29) + 1745);
            R(4) = 1;
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(29) + 1741, (uint8_t)R(4));
                gm_set_u8(R(29) + 1758, (uint8_t)R(3));
            }
            R(0) = gm_u8(R(29) + 1746);
            R(4) = 2;
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(29) + 1742, (uint8_t)R(4));
                gm_set_u8(R(29) + 1758, (uint8_t)R(3));
            }
            R(0) = gm_u8(R(29) + 1747);
            R(4) = 3;
            if (CMPS(R(0), 0) == 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                gm_set_u8(R(29) + 1743, (uint8_t)R(4));
                gm_set_u8(R(29) + 1758, (uint8_t)R(3));
                skip_19 = 1;
            }
        }
    }
    if (!skip_19) {
        R(0) = 0;
        gm_set_u8(R(29) + 1757, (uint8_t)R(0));
        gm_set_u8(R(29) + 1758, (uint8_t)R(0));
    }
    FU(1) = FU(31);
    R(3) = R(29);
    BL(0x809A7EE8u, hle_fn_3_3F00);
    LFS(0, R(31) + 312);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x809A7EFCu, hle_fn_3_3DE0);
    }
    R(0) = ld16(base, (R(29) + 1714));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809A7F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x809A7F24u, hle_fn_3_3B40);
}

/* 0x809A7F50: daEnBuku_c::initializeState_AttackWait (its StateID's, sinit) */
static void eb_initializeState_AttackWait(GM_CTX) {
    R(0) = 90;
    st16(base, (R(3) + 1280), R(0));
    R(4) = 0;
    hle_fn_3_44B0(ctx, base); return;
}

/* 0x809A7F60: daEnBuku_c::finalizeState_AttackWait (its StateID's, sinit) */
static void eb_finalizeState_AttackWait(GM_CTX) {
    return;
}

/* 0x809A7F70: daEnBuku_c::executeState_AttackWait (its StateID's, sinit) */
static void eb_executeState_AttackWait(GM_CTX) {
    I2_FN(0x809A7F70u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1700);
    BL(0x809A7F8Cu, hle_fn_3_4B00);
    R(3) = R(31);
    BL(0x809A7F94u, hle_fn_3_47E0);
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB_SID_SRCSWIM;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A7FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A7FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809A7FD8u, hle_fn_3_3B40);
}

/* 0x809A7FF0: not read further (by use): calls dieFall_Begin__5dEn_cFv, eb_setAnim_7280; fields + 232 */
static void eb_a7ff0(GM_CTX) {
    I2_FN(0x809A7FF0u);
    NV_R(31, R(3));
    BL(0x809A8008u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = 0x80AD0000u;
    R(6) = 0x80430000u;
    LFS(1, F_0_3);
    R(5) = 0x80AD0000u;
    LFS(0, R(31) + AC_SPEED_X);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(2, F_0_D674);
    FS(4, F(1) * F(0));
    LFS(1, F_M1_5);
    LFS(0, F_M0_0625);
    R(3) = R(31);
    LFS(3, F_1_5);
    R(4) = 2;
    STFS(R(31) + AC_SPEED_X, 4);
    STFS(R(31) + AC_SPEED_Y, 3);
    STFS(R(31) + AC_SPEED_Z, 2);
    STFS(R(31) + AC_SPEED_MAX_X, 2);
    STFS(R(31) + AC_SPEED_MAX_Y, 1);
    STFS(R(31) + 252, 2);
    STFS(R(31) + AC_ACCEL_Y, 0);
    BL(0x809A8060u, hle_fn_3_44B0);
}

/* 0x809A8080: a tail call to dieFumi_End__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void eb_thunk_a8080(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809A8090: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi; fields + 256, + 258, + 840, + 1113, + 1348 */
static void eb_a8090(GM_CTX) {
    I2_FN(0x809A8090u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u8(R(3) + 1113);
    if (CMPU(R(4), R(0)) == 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 256));
        R(0) = R(4) + 1280;
        st16(base, (R(3) + 256), R(0));
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 256));
        R(0) = R(4) - 1280;
        st16(base, (R(3) + 256), R(0));
    }
    R(0) = gm_u8(R(3) + 1113);
    R(4) = EB_RO_D730;
    R(5) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = R(5) + R(0);
    st16(base, (R(3) + 258), R(0));
    R(3) = R(31);
    BL(0x809A80F8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809A8100u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A8114u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809A8120u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x809A8140: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_a8140(GM_CTX) {
    return;
}

/* 0x809A8150: not read further (by use): calls __dt__13ActivePhysicsFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void eb_a8150(GM_CTX) {
    I2_FN(0x809A8150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1468;
        BL(0x809A8180u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809A8190u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809A819Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809A81A8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809A81B4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809A81C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809A81E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb_sinit(GM_CTX) {
    I2_FN(0x809A81E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, EB_PROFILE);
    R(3) = R(29) + 752;
    NV_R(27, gm_u32(R(29) + 752));
    R(6) = R(29) + 764;
    R(5) = R(29) + 776;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EB_BSS_1708);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 932;
    R(10) = gm_u32(R(29) + 764);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 776);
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
    BL(0x809A8264u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, EB_DATA_67B4);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x809B0000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 31248;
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
    BL(0x809A82CCu, __register_global_object_809A2E40);
    R(3) = R(29) + 788;
    R(6) = R(29) + 800;
    R(5) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 788));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 800);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 812);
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
    BL(0x809A832Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 31248;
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
    BL(0x809A8388u, __register_global_object_809A2E40);
    R(3) = R(29) + 824;
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 824));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 988;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 836);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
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
    BL(0x809A83E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 31248;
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
    BL(0x809A8444u, __register_global_object_809A2E40);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(27, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1020;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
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
    BL(0x809A84A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 31248;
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
    BL(0x809A8500u, __register_global_object_809A2E40);
    R(5) = R(29) + 896;
    R(4) = R(29) + 908;
    R(3) = R(29) + 920;
    R(11) = gm_u32(R(29) + 896);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1052);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 908);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 920);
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
    BL(0x809A855Cu, hle_fn_3_58E0);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x809A856Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EB_DATA_6780;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809A8650;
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
    BL(0x809A85D8u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* 0x809A86B0: not read further (by use): no calls */
static void eb_a86b0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809A89A0: the profile's build (EN_BARAMAKI_GESSO): new daEnBaramakiGesso_c, its constructor inlined */
static void ebg_build(GM_CTX) {
    I2_FN(0x809A89A0u);
    R(3) = 4456;
    BL(0x809A89C4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809A89D4u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EBG_DATA_B028;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809A89E8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809A89F8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809A8A04u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(28, R(30) + 1468);
        R(3) = EBG_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(28);
        BL(0x809A8A1Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(29, R(30) + 1868);
        gm_set_u32(R(28) + 276, R(31));
        R(8) = EBG_DATA_67F8;
        R(3) = R(29);
        gm_set_u32(R(28) + 280, R(31));
        R(4) = FN_EBG_NOOP_A8C10;
        R(5) = FN_EBG_A8C20;
        R(6) = 20;
        gm_set_u8(R(28) + 284, (uint8_t)R(31));
        R(7) = 128;
        gm_set_u8(R(28) + 285, (uint8_t)R(31));
        gm_set_u32(R(28) + 288, R(31));
        gm_set_u32(R(28) + 292, R(31));
        gm_set_u8(R(30) + 1842, (uint8_t)R(31));
        gm_set_u32(R(30) + 96, R(8));
        gm_set_u32(R(30) + 1864, R(30));
        gm_set_u32(R(30) + 1848, R(31));
        gm_set_u32(R(30) + 1852, R(31));
        gm_set_u32(R(30) + 1856, R(31));
        gm_set_u32(R(30) + 1860, R(31));
        BL(0x809A8A88u, __construct_array_802DC9A0);
        gm_set_u8(R(29) + 2565, (uint8_t)R(31));
        R(3) = -1;
        R(0) = 1;
        st16(base, (R(30) + 4444), R(3));
        gm_set_u8(R(30) + 4448, (uint8_t)R(31));
        gm_set_u8(R(30) + 4449, (uint8_t)R(31));
        gm_set_u8(R(30) + 4450, (uint8_t)R(0));
    }
    R(3) = R(30);
}

/* 0x809A8AD0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void ebg_a8ad0(GM_CTX) {
    I2_FN(0x809A8AD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x809A8B04u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x809A8B18u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809A8B28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809A8B50: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv .. */
static void ebg_a8b50(GM_CTX) {
    I2_FN(0x809A8B50u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809A8B94u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809A8BA8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809A8BB8u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809A8BC4u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809A8BD0u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809A8BDCu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809A8BECu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809A8C10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebg_noop_a8c10(GM_CTX) {
    return;
}

/* 0x809A8C20: not read further (by use): calls __dl__FPv */
static void ebg_a8c20(GM_CTX) {
    I2_FN(0x809A8C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809A8C48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809A8C60: not read further (by use): no calls; fields + 12, + 14, + 16 */
static void ebg_a8c60(GM_CTX) {
    GM_FN(0x809A8C60u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(5, R(4) + 8);
    R(9) = R(3);
    LFS(4, R(4) + 4);
    R(10) = R(3) + 2560;
    F(0) = frsp(F(5));
    LFS(3, R(4) + 0);
    F(1) = frsp(F(4));
    R(7) = (int16_t)ld16(base, (R(5) + 2));
    R(6) = (int16_t)ld16(base, (R(5) + 4));
    F(2) = frsp(F(3));
    R(8) = (int16_t)ld16(base, (R(5) + 0));
    R(4) = (int16_t)R(7);
    STFS(sp + 8, 3);
    R(0) = (int16_t)R(6);
    R(5) = (int16_t)R(8);
    STFS(sp + 12, 4);
    STFS(sp + 16, 5);
    st16(base, sp + 20, R(8));
    st16(base, sp + 22, R(7));
    st16(base, sp + 24, R(6));
    for (;;) {
        STFS(R(9) + 0, 2);
        STFS(R(9) + 4, 1);
        STFS(R(9) + 8, 0);
        st16(base, (R(9) + 12), R(5));
        st16(base, (R(9) + 14), R(4));
        st16(base, (R(9) + 16), R(0));
        R(9) = R(9) + 20;
        if (CMPU(R(9), R(10)) >= 0) break;
        GM_LOOP();
    }
    R(5) = R(3) + 2560;
    R(0) = R(3) + 2565;
    R(4) = 0;
    for (;;) {
        gm_set_u8(R(5) + 0, (uint8_t)R(4));
        R(5) = R(5) + 1;
        cr_cmp_u(ctx, 0, R(5), R(0));
        R(4) = R(4) + 12;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(3) + 2565, (uint8_t)R(0));
}

/* 0x809A8D10: not read further (by use): no calls; fields + 2565 */
static void ebg_a8d10(GM_CTX) {
    R(5) = gm_u8(R(3) + 2565);
    LFS(2, R(4) + 0);
    R(0) = R(5) + 1;
    gm_set_u8(R(3) + 2565, (uint8_t)R(0));
    R(0) = R(0) & 0x7Fu;
    LFS(1, R(4) + 4);
    R(0) = ((int32_t)R(0) * 20);
    LFS(0, R(4) + 8);
    R(6) = (int16_t)ld16(base, (R(4) + 12));
    R(5) = (int16_t)ld16(base, (R(4) + 14));
    STFS(R(3) + R(0), 2);
    R(3) = R(3) + R(0);
    R(0) = (int16_t)ld16(base, (R(4) + 16));
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
    st16(base, (R(3) + 12), R(6));
    st16(base, (R(3) + 14), R(5));
    st16(base, (R(3) + 16), R(0));
}

/* 0x809A8D60: not read further (by use): no calls; fields + 2566 */
static void ebg_a8d60(GM_CTX) {
    R(4) = gm_u8(R(3) + 2566);
    if (CMPU(R(4), 0x80u) < 0) {
        R(4) = R(4) + 1;
        gm_set_u8(R(3) + 2566, (uint8_t)R(4));
    }
    R(6) = R(3) + 2561;
    R(0) = R(3) + 2565;
    R(5) = 36;
    for (;;) {
        R(3) = gm_u8(R(6) + 0);
        if (CMPU(R(3), R(4)) < 0) {
            R(3) = R(3) + 1;
            if (CMPU(R(3), R(5)) > 0) {
                R(3) = R(5);
            }
            gm_set_u8(R(6) + 0, (uint8_t)R(3));
        }
        R(6) = R(6) + 1;
        R(5) = R(5) + 24;
        if (CMPU(R(6), R(0)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A8DC0: not read further (by use): no calls */
static void ebg_a8dc0(GM_CTX) {
    R(4) = R(3) + 2561;
    R(5) = R(3) + 2565;
    R(3) = 18;
    for (;;) {
        R(6) = gm_u8(R(4) + 0);
        R(0) = R(6) - R(3);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = R(6) - 1;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
        } else {
            if (CR_BIT(ctx, 0)) {
                R(0) = R(6) + 1;
                gm_set_u8(R(4) + 0, (uint8_t)R(0));
            }
        }
        R(4) = R(4) + 1;
        R(3) = R(3) + 12;
        if (CMPU(R(4), R(5)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A8E10: not read further (by use): no calls; fields + 12, + 14, + 16 */
static void ebg_a8e10(GM_CTX) {
    R(5) = R(4) + R(5);
    R(0) = gm_u8(R(4) + 2565);
    R(5) = gm_u8(R(5) + 2560);
    R(5) = (uint32_t)-(int32_t)R(5);
    R(5) = R(5) + R(0);
    R(0) = R(5) & 0x7Fu;
    R(0) = ((int32_t)R(0) * 20);
    R(6) = R(4) + R(0);
    LFS(0, R(4) + R(0));
    LFS(2, R(6) + 8);
    LFS(1, R(6) + 4);
    R(5) = (int16_t)ld16(base, (R(6) + 12));
    R(4) = (int16_t)ld16(base, (R(6) + 14));
    R(0) = (int16_t)ld16(base, (R(6) + 16));
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 2);
    st16(base, (R(3) + 12), R(5));
    st16(base, (R(3) + 14), R(4));
    st16(base, (R(3) + 16), R(0));
}

/* 0x809A8E70: not read further (by use): calls search__7fBase_cFUi; fields + 0 */
static void ebg_a8e70(GM_CTX) {
    I2_FN(0x809A8E70u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        BL(0x809A8EA4u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            return;
        }
        R(0) = gm_u8(R(3) + 1468);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(3) = -1;
}

/* 0x809A8F00: not read further (by use): calls ebg_a8e70, ebg_a8e10, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 16 */
static void ebg_a8f00(GM_CTX) {
    I2_FN(0x809A8F00u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809A8F1Cu, hle_fn_3_60A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    R(4) = gm_u32(R(30) + 16);
    R(5) = R(31);
    R(3) = sp + 20;
    R(4) = R(4) + 1868;
    BL(0x809A8F44u, hle_fn_3_6040);
    R(3) = R(31) + 1;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(3));
    R(5) = 0x80AD0000u;
    LFS(3, sp + 24);
    gm_set_u32(sp + 40, R(0));
    R(3) = 0x80AD0000u;
    { uint32_t ea_ = (R(5) - 10392); FU(2) = ld64(base, ea_); }
    R(4) = R(31);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    R(5) = sp + 8;
    LFS(0, R(3) - 10396);
    R(6) = sp + 32;
    FS(1, F(1) - F(2));
    LFS(4, sp + 20);
    LFS(2, sp + 28);
    R(3) = 152;
    STFS(sp + 8, 4);
    R(7) = 0;
    FS(0, F(0) * F(1));
    STFS(sp + 12, 3);
    FS(0, F(2) - F(0));
    STFS(sp + 16, 0);
    BL(0x809A8FA8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(3) + 0);
        gm_set_u32(R(30) + R(0), R(4));
    }
}

/* 0x809A8FE0: not read further (by use): calls ebg_a8c60, ebg_a8f00; fields + 916, + 1837 */
static void ebg_a8fe0(GM_CTX) {
    I2_FN(0x809A8FE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(3) = R(3) + 1868;
    R(4) = R(27) + AC_POS_X;
    R(5) = R(27) + AC_ANGLE_X;
    BL(0x809A9008u, hle_fn_3_5E90);
    NV_R(29, 0);
    NV_R(30, 0x80B10000u);
    NV_R(31, 0x80B10000u);
    for (;;) {
        R(3) = R(27) + 1848;
        BL(0x809A901Cu, hle_fn_3_6130);
        R(0) = gm_u8(R(27) + 1837);
        NV_R(28, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_20 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A9040u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 20528;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A9054u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_20 = 1;
        }
        if (!skip_20) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(4) = R(31) + 21424;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809A907Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        if (CMPU(R(29), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(27) + 4448, (uint8_t)R(0));
    R(11) = sp + 32;
    gm_set_u8(R(27) + 4450, (uint8_t)R(0));
}

/* 0x809A90B0: not read further (by use): calls ebg_a8d10, ebg_a8d60, ebg_a8dc0, ebg_a9240, ebg_a9160; fields + 172, + 176, + 180, + 256, + 258, + 260, + 912, + 4446 */
static void ebg_a90b0(GM_CTX) {
    I2_FN(0x809A90B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 1868;
    st16(base, sp + 24, R(0));
    BL(0x809A9100u, hle_fn_3_5F40);
    R(0) = gm_u8(R(31) + 4449);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1868;
        BL(0x809A9114u, hle_fn_3_5F90);
    } else {
        R(3) = R(31) + 1868;
        BL(0x809A9120u, hle_fn_3_5FF0);
    }
    R(4) = (int16_t)ld16(base, (R(31) + 4446));
    R(3) = R(31);
    R(0) = R(4) - 256;
    st16(base, (R(31) + 4446), R(0));
    BL(0x809A9134u, hle_fn_3_6470);
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x809A9148u, hle_fn_3_6390);
    }
}

/* 0x809A9160: not read further (by use): no calls; fields + 4444 */
static void ebg_a9160(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 4444));
    if (CMPS(R(4), 0) < 0) return;
    R(0) = R(4) - 1;
    st16(base, (R(3) + 4444), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(0) = 0;
    st16(base, (R(3) + 4444), R(0));
}

/* 0x809A9190: not read further (by use): calls rndInt__8dGameComFUl, ebg_a8c60, ebg_a8e70, ebg_a8f00; fields + 4444, + 4448 */
static void ebg_a9190(GM_CTX) {
    I2_FN(0x809A9190u);
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 4444));
    if (CMPS(R(0), 0) >= 0) {
        return;
    }
    R(3) = 60;
    BL(0x809A91BCu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(30) + 4448);
    R(3) = R(3) + 240;
    st16(base, (R(30) + 4444), R(3));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = R(30) + 1868;
    R(4) = R(30) + AC_POS_X;
    R(5) = R(30) + AC_ANGLE_X;
    BL(0x809A91E0u, hle_fn_3_5E90);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(30) + 1848;
        BL(0x809A91ECu, hle_fn_3_60A0);
        R(0) = R(3) + 1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1848;
            BL(0x809A9204u, hle_fn_3_6130);
            NV_R(31, R(31) + 1);
            if (CMPU(R(31), 0x4u) < 0) { GM_LOOP(); continue; }
        }
        R(0) = 1;
        gm_set_u8(R(30) + 4448, (uint8_t)R(0));
        gm_set_u8(R(30) + 4450, (uint8_t)R(0));
        return;
    }
}

/* 0x809A9240: not read further (by use): calls search__7fBase_cFUi, ebg_a8e10, fn_3_65BF0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_8015F140; fields + 172, + 176, + 180, + 256, + 258, + 260, + 4436, + 4440 */
static void ebg_a9240(GM_CTX) {
    I2_FN(0x809A9240u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(26, R(3));
    NV_R(31, EBG_RO_D740);
    NV_R(30, sp + 10);
    LFS(31, R(31) + 60);
    NV_R(24, R(31) + 48);
    NV_R(29, sp + 8);
    NV_R(28, 0);
    NV_R(25, 0);
    for (;;) {
        R(3) = R(26) + R(25);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A92A4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(27, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(26) + 4450);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = gm_u8(R(27) + 1472);
                        R(3) = sp + 44;
                        R(4) = R(26) + 1868;
                        R(5) = R(5) + 1;
                        BL(0x809A92DCu, hle_fn_3_6040);
                        LFS(0, sp + 52);
                        R(3) = R(27);
                        LFS(1, sp + 48);
                        R(4) = sp + 32;
                        LFS(2, sp + 44);
                        STFS(sp + 32, 2);
                        STFS(sp + 36, 1);
                        STFS(sp + 40, 0);
                        BL(0x809A9300u, fn_3_65BF0_80A089C0);
                        R(0) = (int16_t)ld16(base, sp + 56);
                        st16(base, (R(27) + 256), R(0));
                        R(0) = (int16_t)ld16(base, sp + 58);
                        st16(base, (R(27) + 258), R(0));
                        R(0) = (int16_t)ld16(base, sp + 60);
                        st16(base, (R(27) + 260), R(0));
                        R(0) = (int16_t)ld16(base, (R(26) + AC_ANGLE_Y));
                        st16(base, (R(27) + 258), R(0));
                    } else {
                        R(0) = gm_u8(R(3) + 1472);
                        NV_R(23, (int16_t)ld16(base, (R(26) + 4446)));
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        LFS(30, R(31) + 56);
                        R(0) = (int16_t)ld16(base, (R(24) + R(0)));
                        NV_R(23, R(23) + R(0));
                        st16(base, sp + 10, R(23));
                        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                        FS(1, F(31) * F(0));
                        BL(0x809A934Cu, hle_CosFIdx__Q24nw4r4mathFf);
                        LFS(0, R(26) + AC_POS_X);
                        FS(30, F(30) * F(1));
                        LFS(29, R(31) + 56);
                        st16(base, sp + 8, R(23));
                        FS(30, F(30) + F(0));
                        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                        FS(1, F(31) * F(0));
                        BL(0x809A936Cu, hle_SinFIdx__Q24nw4r4mathFf);
                        LFS(3, R(26) + AC_POS_Y);
                        FS(29, F(29) * F(1));
                        LFS(0, R(27) + 172);
                        FU(1) = FU(30);
                        STFS(sp + 16, 0);
                        R(3) = sp + 16;
                        LFS(2, R(31) + 64);
                        LFS(0, R(27) + 176);
                        FS(29, F(29) + F(3));
                        STFS(sp + 12, 0);
                        FU(4) = FU(2);
                        LFS(3, R(26) + 4436);
                        BL(0x809A93A0u, hle_fn_8015F140);
                        LFS(2, R(31) + 64);
                        FU(1) = FU(29);
                        LFS(3, R(26) + 4440);
                        R(3) = sp + 12;
                        FU(4) = FU(2);
                        BL(0x809A93B8u, hle_fn_8015F140);
                        LFS(2, R(26) + AC_POS_Z);
                        R(3) = R(27);
                        LFS(1, sp + 12);
                        R(4) = sp + 20;
                        LFS(0, sp + 16);
                        STFS(sp + 20, 0);
                        STFS(sp + 24, 1);
                        STFS(sp + 28, 2);
                        BL(0x809A93DCu, fn_3_65BF0_80A089C0);
                        R(0) = (int16_t)ld16(base, (R(26) + AC_ANGLE_X));
                        st16(base, (R(27) + 256), R(0));
                        R(0) = (int16_t)ld16(base, (R(26) + AC_ANGLE_Y));
                        st16(base, (R(27) + 258), R(0));
                        R(0) = (int16_t)ld16(base, (R(26) + AC_ANGLE_Z));
                        st16(base, (R(27) + 260), R(0));
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(25, R(25) + 4);
        if (CMPU(R(28), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x809A9440: not read further (by use): calls search__7fBase_cFUi */
static void ebg_a9440(GM_CTX) {
    I2_FN(0x809A9440u);
    NV_R(31, 0);
    NV_R(30, 0x80B10000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A9480u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(4) = R(30) + 21488;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A94A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(29), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(28) + 4448, (uint8_t)R(0));
}

/* 0x809A94E0: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv */
static void ebg_a94e0(GM_CTX) {
    I2_FN(0x809A94E0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A9518u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    BL(0x809A9530u, hle_Delete__7fBase_cFv);
                }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(29) + 4448, (uint8_t)R(0));
}

/* 0x809A9570: not read further (by use): calls search__7fBase_cFUi */
static void ebg_a9570(GM_CTX) {
    I2_FN(0x809A9570u);
    NV_R(31, 0);
    NV_R(30, 0x80B10000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A95B0u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(4) = R(30) + 21360;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A95D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(29), 0x4u) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A9610: not read further (by use): calls search__7fBase_cFUi, fn_3_65C50 */
static void ebg_a9610(GM_CTX) {
    I2_FN(0x809A9610u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A9648u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    BL(0x809A9660u, fn_3_65C50_80A08A20);
                }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x4u) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0x80AD0000u;
    LFS(0, F_4_D784);
    STFS(R(29) + 4436, 0);
    STFS(R(29) + 4440, 0);
}

/* 0x809A96A0: not read further (by use): calls removeMyActivePhysics__13dStageActor_cFv, search__7fBase_cFUi */
static void ebg_a96a0(GM_CTX) {
    I2_FN(0x809A96A0u);
    NV_R(29, R(3));
    BL(0x809A96C0u, hle_removeMyActivePhysics__13dStageActor_cFv);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(29) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A96DCu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 152);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A9700u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x4u) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A9730: not read further (by use): calls addMyActivePhysics__13dStageActor_cFv, search__7fBase_cFUi */
static void ebg_a9730(GM_CTX) {
    I2_FN(0x809A9730u);
    NV_R(29, R(3));
    BL(0x809A9750u, hle_addMyActivePhysics__13dStageActor_cFv);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(29) + R(31);
        R(3) = gm_u32(R(3) + 1848);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809A976Cu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1468);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 156);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809A9790u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x4u) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809A97C0: not read further (by use): no calls; fields + 4449 */
static void ebg_a97c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 4449);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 4449, (uint8_t)R(4));
    gm_set_u8(R(3) + 4434, (uint8_t)R(0));
}

/* 0x809A97E0: not read further (by use): calls fn_3_61990; fields + 1452, + 4444, + 4446 */
static void ebg_a97e0(GM_CTX) {
    I2_FN(0x809A97E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_0_64);
    R(5) = 1;
    NV_R(31, R(3));
    LFS(2, F_1_60);
    R(4) = 3;
    BL(0x809A9810u, fn_3_61990_80A04760);
    LFS(1, R(31) + 1452);
    R(3) = 0x80AD0000u;
    LFS(0, F_1_D788);
    R(3) = -1;
    FU(1) = fctiw_bits(F(1), 1);
    R(0) = 0;
    st16(base, (R(31) + 4444), R(3));
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(3) = gm_u32(sp + 12);
    gm_set_u8(R(31) + 4450, (uint8_t)R(0));
    R(0) = rotl32(R(3), 8) & 0xFFFFFF00u;
    st16(base, (R(31) + 4446), R(0));
    STFS(R(31) + 4436, 0);
    STFS(R(31) + 4440, 0);
}

/* 0x809A9860: (empty; no StateID or vtable here refers to it) (by use) */
static void ebg_noop_a9860(GM_CTX) {
    return;
}

/* 0x809A9870: not read further (by use): calls fn_3_61A30, isAnimationDone__Q23m3d6fanm_cFv, ebg_a9440; fields + 96, + 1348 */
static void ebg_a9870(GM_CTX) {
    I2_FN(0x809A9870u);
    NV_R(31, R(3));
    BL(0x809A9888u, fn_3_61A30_80A04800);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809A989Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x809A98A4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x809A98B4u, hle_fn_3_6670);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBG_BSS_4E70;
        ctx->ctr = R(12);
        { ctx->lr = 0x809A98D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809A98F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebg_noop_a98f0(GM_CTX) {
    return;
}

/* 0x809A9900: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebg_playSound_9900(GM_CTX) {
    I2_FN(0x809A9900u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809A9928u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 531;
    R(6) = 0;
    BL(0x809A993Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809A9950: not read further (by use): no calls */
static void ebg_a9950(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 4449, (uint8_t)R(0));
}

/* 0x809A9960: not read further (by use): no calls; fields + 4444 */
static void ebg_a9960(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + 4444));
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809A9970: a tail call to fn_3_6840 (no StateID or vtable here refers to it) (by use) */
static void ebg_thunk_a9970(GM_CTX) {
    hle_fn_3_6840(ctx, base); return;
}

/* 0x809A9980: a tail call to fn_3_67A0 (no StateID or vtable here refers to it) (by use) */
static void ebg_thunk_a9980(GM_CTX) {
    hle_fn_3_67A0(ctx, base); return;
}

/* 0x809A9990: a tail call to fn_3_6710 (no StateID or vtable here refers to it) (by use) */
static void ebg_thunk_a9990(GM_CTX) {
    hle_fn_3_6710(ctx, base); return;
}

/* 0x809A99A0: not read further (by use): calls __destroy_arr, cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv .. */
static void ebg_a99a0(GM_CTX) {
    I2_FN(0x809A99A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x74Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 20;
        R(4) = FN_EBG_A8C20;
        R(6) = 128;
        BL(0x809A99E4u, __destroy_arr_802DCA98);
    }
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809A9A08u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809A9A1Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809A9A2Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x809A9A38u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x809A9A44u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x809A9A50u, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809A9A60u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809A9A80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebg_sinit(GM_CTX) {
    I2_FN(0x809A9A80u);
    gptr sp = gm_frame_sp;
    R(12) = EBG_PROFILE;
    R(5) = R(12) + 736;
    R(4) = R(12) + 748;
    R(3) = R(12) + 760;
    NV_R(30, R(12) + 772);
    R(11) = gm_u32(R(12) + 736);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 748);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 760);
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
    BL(0x809A9B00u, hle_fn_3_6EA0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 6228;
    BL(0x809A9B14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 6228;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBG_DATA_6B10;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809A9C10;
    R(8) = gm_u32(sp + 8);
    R(5) = EBG_BSS_1848;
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
    gm_set_u32(R(29) + 6228, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809A9B84u, __register_global_object_809A2E40);
}

/* 0x809A9C70: not read further (by use): no calls */
static void ebg_a9c70(GM_CTX) {
    R(3) = EBG_BSS_52EC;
}

/* 0x809A9F60: the profile's build (EN_BARNAR): new daEnBarnar_c, its constructor inlined */
static void enb_build(GM_CTX) {
    I2_FN(0x809A9F60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2456;
    BL(0x809A9F7Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809A9F8Cu, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = ENB_DATA_6C3C;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x809A9FA0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x809A9FB0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1412, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1428;
        gm_set_u32(R(28) + 1416, R(30));
        gm_set_u32(R(28) + 1420, R(29));
        gm_set_u32(R(28) + 1424, R(29));
        BL(0x809A9FD0u, hle___ct__12mAllocator_cFv);
        R(3) = R(28) + 1460;
        NV_R(31, D_80329578);
        gm_set_u32(R(28) + 1416, R(31));
        gm_set_u32(R(28) + 1456, R(29));
        BL(0x809A9FE8u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1524, R(29));
        R(3) = R(28) + 1540;
        gm_set_u32(R(28) + 1528, R(30));
        gm_set_u32(R(28) + 1532, R(29));
        gm_set_u32(R(28) + 1536, R(29));
        BL(0x809AA000u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1528, R(31));
        R(3) = R(28) + 1580;
        gm_set_u32(R(28) + 1568, R(29));
        BL(0x809AA010u, hle___ct__9dBg_ctr_cFv);
        NV_R(27, R(28) + 1860);
        R(3) = R(27);
        BL(0x809AA01Cu, hle___ct__Q23EGG6EffectFv);
        NV_R(30, R(28) + 2156);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(30);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, (uint8_t)R(29));
        gm_set_u8(R(27) + 285, (uint8_t)R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x809AA04Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(30) + 0, R(31));
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, (uint8_t)R(29));
        gm_set_u8(R(30) + 285, (uint8_t)R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x809AA090: not read further (by use): no calls */
static void enb_aa090(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809AA0A0: not read further (by use): no calls */
static void enb_aa0a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809AA0B0: not read further (by use): calls enb_aa260, setFrameForEntry__Q23m3d11anmTexSrt_cFfi, set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 4, + 96, + 256, + 258, + 260, + 840, + 1572, + 1574 */
static void enb_aa0b0(GM_CTX) {
    I2_FN(0x809AA0B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENB_RO_D790);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1856, R(3));
    R(3) = R(30);
    BL(0x809AA0F8u, hle_fn_3_7490);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA10Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = gm_u8(R(30) + 840);
    R(4) = 0;
    LFS(1, R(31) + 56);
    R(5) = R(31) + 40;
    R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 48;
    R(5) = (int16_t)ld16(base, (R(5) + R(0)));
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    LFS(0, R(31) + 60);
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + AC_POS_Z, 0);
    st16(base, (R(30) + AC_ANGLE_X), R(4));
    st16(base, (R(30) + AC_ANGLE_Y), R(4));
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    st16(base, (R(30) + 1572), R(4));
    st16(base, (R(30) + 1574), R(4));
    st16(base, (R(30) + 1576), R(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, R(31) + 64);
        R(3) = R(30) + 1416;
        R(4) = 0;
        BL(0x809AA170u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    } else {
        R(3) = R(30) + 1416;
        R(4) = 0;
        BL(0x809AA180u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    LFS(1, R(31) + 68);
    R(4) = R(30);
    LFS(2, R(31) + 72);
    R(3) = R(30) + 1580;
    FU(4) = FU(1);
    R(5) = 0;
    FU(3) = FU(2);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x809AA1B4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30) + 1580;
    BL(0x809AA1BCu, hle_entry__9dBg_ctr_cFv);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    BL(0x809AA1CCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809AA1D4u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA1E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809AA220: not read further (by use): no calls */
static void enb_aa220(GM_CTX) {
    R(3) = 0;
}

/* 0x809AA230: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aa230(GM_CTX) {
    return;
}

/* 0x809AA240: not read further (by use): no calls; fields + 96 */
static void enb_aa240(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = ENB_SID_FIRE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AA260: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, enb_aa2e0, enb_aa3c0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void enb_createModel_a260(GM_CTX) {
    I2_FN(0x809AA260u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809AA290u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = ENB_DATA_6BC8;
    R(4) = ENB_DATA_6BE0;
    R(3) = R(3) + 4;
    BL(0x809AA2B0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1344, R(3));
    R(3) = R(31);
    BL(0x809AA2BCu, hle_fn_3_7510);
    R(3) = R(31);
    BL(0x809AA2C4u, hle_fn_3_75F0);
    R(3) = R(31) + 1316;
    BL(0x809AA2CCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809AA2E0: probably an animation bound (bind / bindAnim); calls GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii ..; fields + 1412 (by use) */
static void enb_setAnim_a2e0(GM_CTX) {
    I2_FN(0x809AA2E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80AD0000u);
    R(4) = R(30) + 27616;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x809AA30Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AA330u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809AA338u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 27616;
    BL(0x809AA344u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809AA36Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1412);
    R(3) = R(29) + 1416;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x809AA38Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_0_D7D0);
    R(4) = R(29) + 1416;
    BL(0x809AA3A0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x809AA3C0: probably an animation bound (bind / bindAnim); calls GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii ..; fields + 1524, + 1856 (by use) */
static void enb_setAnim_a3c0(GM_CTX) {
    I2_FN(0x809AA3C0u);
    gptr sp = gm_frame_sp;
    R(4) = ENB_DATA_6BB8;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1856);
    R(3) = R(3) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809AA3F4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1460;
    R(4) = sp + 16;
    R(5) = R(30) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AA418u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1460;
    BL(0x809AA420u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(30) + 1856);
    R(4) = ENB_DATA_6BC0;
    R(3) = R(30) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809AA43Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1524, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(30) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1528;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809AA464u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(30) + 1524);
    R(3) = R(30) + 1528;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(30) + 1460;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x809AA484u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1460;
    LFS(1, F_0_D7D0);
    R(4) = R(30) + 1528;
    BL(0x809AA498u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x809AA4B0: not read further (by use): no calls; fields + 96, + 1348, + 1460 */
static void enb_aa4b0(GM_CTX) {
    I2_FN(0x809AA4B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809AA4D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA4ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1460);
        R(3) = R(31) + 1460;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AA508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809AA520: not read further (by use): no calls */
static void enb_aa520(GM_CTX) {
    R(3) = 1;
}

/* 0x809AA530: not read further (by use): calls calc__9dBg_ctr_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390, checkZoneBoundaries__13dStageActor_cFUi; fields + 0, + 96, + 916 */
static void enb_aa530(GM_CTX) {
    I2_FN(0x809AA530u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AA560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1580;
    BL(0x809AA568u, hle_calc__9dBg_ctr_cFv);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA57Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(29) + AC_POS_X;
        BL(0x809AA59Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 760;
        R(7) = 0;
        BL(0x809AA5B4u, fn_80199390);
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809AA5C0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809AA5E0: not read further (by use): calls release__9dBg_ctr_cFv */
static void enb_aa5e0(GM_CTX) {
    I2_FN(0x809AA5E0u);
    R(3) = R(3) + 1580;
    BL(0x809AA5F4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809AA610: not read further (by use): calls enb_aa790, enb_aa880, enb_aa960, enb_aa680, enb_aa710; fields + 96 */
static void enb_aa610(GM_CTX) {
    I2_FN(0x809AA610u);
    NV_R(31, R(3));
    BL(0x809AA628u, hle_fn_3_79C0);
    R(3) = R(31);
    BL(0x809AA630u, hle_fn_3_7AB0);
    R(3) = R(31);
    BL(0x809AA638u, hle_fn_3_7B90);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA64Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x809AA65Cu, hle_fn_3_78B0);
        R(3) = R(31);
        BL(0x809AA664u, hle_fn_3_7940);
    }
}

/* 0x809AA680: not read further (by use): calls fn_8016F130; fields + 260, + 1856, + 1860 */
static void enb_aa680(GM_CTX) {
    I2_FN(0x809AA680u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(31, R(3));
    R(3) = R(3) + 1808;
    BL(0x809AA6A0u, hle_fn_8016F130);
    R(0) = 0;
    st16(base, sp + 8, R(0));
    R(3) = R(31) + 1860;
    st16(base, sp + 10, R(0));
    R(4) = ENB_DATA_6C20;
    R(6) = sp + 16;
    R(7) = sp + 8;
    R(9) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(5) = 0;
    R(8) = 0;
    R(0) = R(9) - 16384;
    st16(base, sp + 12, R(0));
    R(12) = gm_u32(R(31) + 1860);
    R(0) = gm_u32(R(31) + 1856);
    R(12) = gm_u32(R(12) + 160);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA6F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809AA710: not read further (by use): calls fn_8016F130; fields + 260, + 2156 */
static void enb_aa710(GM_CTX) {
    I2_FN(0x809AA710u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(31, R(3));
    R(3) = R(3) + 1808;
    BL(0x809AA730u, hle_fn_8016F130);
    R(0) = 0;
    st16(base, sp + 8, R(0));
    R(3) = R(31) + 2156;
    st16(base, sp + 10, R(0));
    R(4) = ENB_DATA_6C28;
    R(6) = sp + 16;
    R(7) = sp + 8;
    R(9) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(5) = 0;
    R(8) = 0;
    R(0) = R(9) - 16384;
    st16(base, sp + 12, R(0));
    R(12) = gm_u32(R(31) + 2156);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AA774u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809AA790: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 1572, + 1574, + 1576 (by use) */
static void enb_calcModel_a790(GM_CTX) {
    I2_FN(0x809AA790u);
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
    R(0) = (int16_t)ld16(base, (R(3) + 1572));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1574));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1576));
    R(3) = sp + 40;
    st16(base, sp + 24, R(0));
    BL(0x809AA7E4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809AA7F8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809AA80Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809AA820u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809AA834u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809AA840u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(0, F_1_D7C8);
    R(4) = sp + 28;
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x809AA860u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809AA86Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809AA880: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 256, + 258, + 260, + 840 (by use) */
static void enb_calcModel_a880(GM_CTX) {
    I2_FN(0x809AA880u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = ENB_BSS_1888;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(2, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(0, R(5) + R(0));
    R(5) = R(5) + R(0);
    LFS(1, R(5) + 4);
    R(5) = 1;
    FS(2, F(2) + F(0));
    LFS(0, F_1900);
    R(4) = sp + 12;
    STFS(sp + 20, 2);
    LFS(2, R(3) + AC_POS_Y);
    FS(1, F(2) + F(1));
    STFS(sp + 28, 0);
    STFS(sp + 24, 1);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 12, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 14, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 20;
    st16(base, sp + 16, R(0));
    BL(0x809AA8FCu, hle_fn_80064AF0);
    LFS(3, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 24);
    LFS(1, sp + 20);
    BL(0x809AA910u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 16);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809AA924u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1460;
    R(4) = R(31) + 124;
    BL(0x809AA930u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1460;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809AA93Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1460;
    R(4) = 0;
    BL(0x809AA948u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809AA960: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void enb_aa960(GM_CTX) {
    R(5) = R(3) + 1808;
    R(4) = 0;
    R(3) = R(3) + 1460;
    hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f(ctx, base); return;
}

/* 0x809AA970: not read further (by use): no calls; fields + 840 */
static void enb_aa970(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = ENB_RO_D790;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = R(4) + 96;
    R(6) = R(4) + 80;
    R(5) = R(4) + 128;
    R(4) = R(4) + 112;
    LFS(1, R(7) + R(0));
    LFS(0, R(6) + R(0));
    LFS(3, R(5) + R(0));
    LFS(2, R(4) + R(0));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 3);
}

/* 0x809AA9C0: not read further (by use): no calls; fields + 4 */
static void enb_aa9c0(GM_CTX) {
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

/* 0x809AA9F4: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aa9f4(GM_CTX) {
    return;
}

/* 0x809AAA00: not read further (by use): calls setFrameForEntry__Q23m3d11anmTexSrt_cFfi */
static void enb_aaa00(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1528;
    LFS(1, F_0_D7D0);
    R(4) = 0;
    hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi(ctx, base); return;
}

/* 0x809AAA20: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aaa20(GM_CTX) {
    return;
}

/* 0x809AAA30: not read further (by use): no calls */
static void enb_aaa30(GM_CTX) {
    { uint32_t ea_ = R(3) + 1528; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AAA40: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aaa40(GM_CTX) {
    return;
}

/* 0x809AAA50: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aaa50(GM_CTX) {
    return;
}

/* 0x809AAA60: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_aaa60(GM_CTX) {
    return;
}

/* 0x809AAA70: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__9dBg_ctr_cFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv .. */
static void enb_aaa70(GM_CTX) {
    I2_FN(0x809AAA70u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x86Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809AAAB4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809AAAC8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x744u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809AAAE4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809AAAF8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1580;
    R(4) = -1;
    BL(0x809AAB04u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(29) + 1528;
    R(4) = -1;
    BL(0x809AAB10u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1460;
    R(4) = -1;
    BL(0x809AAB1Cu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1416;
    R(4) = -1;
    BL(0x809AAB28u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809AAB34u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809AAB40u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809AAB4Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809AAB5Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809AAB80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enb_sinit(GM_CTX) {
    I2_FN(0x809AAB80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENB_PROFILE);
    R(6) = ENB_RO_D790;
    NV_R(28, ENB_BSS_1888);
    R(5) = R(29) + 880;
    R(4) = R(29) + 892;
    R(3) = R(29) + 904;
    LFS(2, R(6) + 72);
    R(12) = R(28) + 0;
    LFS(1, R(6) + 64);
    LFS(0, R(6) + 68);
    NV_R(27, R(29) + 952);
    R(11) = gm_u32(R(29) + 880);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 892);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 904);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(12) + 4, 1);
    STFS(R(12) + 8, 0);
    STFS(R(12) + 12, 1);
    STFS(R(12) + 16, 1);
    STFS(R(12) + 20, 2);
    STFS(R(12) + 24, 1);
    STFS(R(12) + 28, 0);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x809AAC38u, hle_fn_3_72C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 44;
    BL(0x809AAC48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 44;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, ENB_DATA_6F68);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809B0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 20992;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 32;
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
    gm_set_u32(R(28) + 44, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809AACB4u, __register_global_object_809A2E40);
    R(5) = R(29) + 916;
    R(4) = R(29) + 928;
    R(3) = R(29) + 940;
    R(11) = gm_u32(R(29) + 916);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 980);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 928);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 940);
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
    BL(0x809AAD10u, hle_fn_3_72D0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 108;
    BL(0x809AAD20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 108;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 20992;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 96;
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
    gm_set_u32(R(28) + 108, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809AAD80u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809AB140: the profile's build (EN_BARREL): new daEnBarrel_c, its constructor inlined */
static void eb2_build(GM_CTX) {
    I2_FN(0x809AB140u);
    R(3) = 1496;
    BL(0x809AB158u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809AB168u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EB2_DATA_7000;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809AB17Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809AB18Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1400;
        BL(0x809AB194u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(31);
}

/* 0x809AB1B0: not read further (by use): calls __dt__13BasicColliderFv, __dl__FPv */
static void eb2_ab1b0(GM_CTX) {
    I2_FN(0x809AB1B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809AB1DCu, __dt__13BasicColliderFv_800DAE00);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809AB1ECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809AB210: not read further (by use): calls eb2_ab3b0, checkWater__5dBc_cFffUcPf, Delete__7fBase_cFv, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d, addToList__13BasicColliderFv; fields + 4, + 96, + 172, + 176, + 256, + 911, + 1374, + 1376 */
static void eb2_ab210(GM_CTX) {
    I2_FN(0x809AB210u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB2_RO_D828);
    NV_R(30, R(3));
    BL(0x809AB234u, hle_fn_3_85E0);
    LFS(2, R(31) + 0);
    R(3) = 0;
    R(0) = 16384;
    st16(base, (R(30) + 1374), R(3));
    LFS(1, R(31) + 4);
    R(4) = sp + 8;
    st16(base, (R(30) + 1376), R(3));
    LFS(0, R(31) + 8);
    st16(base, (R(30) + 1378), R(3));
    st16(base, (R(30) + 1380), R(3));
    gm_set_u32(R(30) + 1384, R(3));
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    STFS(sp + 8, 1);
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(30) + 911);
    BL(0x809AB288u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x809AB298u, hle_Delete__7fBase_cFv);
        R(3) = 0;
        return;
    }
    LFS(2, sp + 8);
    R(8) = 0x80430000u;
    LFS(1, R(31) + 4);
    R(4) = R(30);
    LFS(5, R(31) + 12);
    R(3) = R(30) + 1400;
    LFS(0, R(31) + 16);
    R(5) = 0;
    STFS(R(30) + 1360, 2);
    R(6) = 1;
    LFS(2, R(31) + 8);
    R(7) = 0;
    STFS(R(30) + 792, 5);
    LFS(3, R(31) + 20);
    STFS(R(30) + 800, 1);
    LFS(4, R(31) + 24);
    STFS(R(30) + 804, 1);
    LFS(5, R(31) + 28);
    STFS(R(30) + 796, 0);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1474, (uint8_t)R(0));
    BL(0x809AB2F8u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(4) = 0x40000u;
    R(3) = R(30) + 1400;
    R(0) = R(4) + 6;
    gm_set_u32(R(30) + 1460, R(0));
    BL(0x809AB30Cu, addToList__13BasicColliderFv_800DAE80);
    LFS(2, R(31) + 4);
    R(4) = 0x80430000u;
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 32);
    STFS(R(30) + 800, 2);
    R(0) = gm_u32(R(30) + FB_PARAM);
    STFS(R(30) + 804, 1);
    R(0) = R(0) & 0x80000000u;
    CR0(ctx, R(0));
    STFS(R(30) + AC_ACCEL_F, 0);
    R(3) = gm_u32(WATERENTRYMNG_P);
    LFS(0, R(3) + 2240);
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = gm_u32(WATERENTRYMNG_P);
    LFS(0, R(3) + 2240);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB2_SID_WAKI;
        ctx->ctr = R(12);
        { ctx->lr = 0x809AB368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB2_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809AB388u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809AB3B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void eb2_createModel_b3b0(GM_CTX) {
    I2_FN(0x809AB3B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809AB3E4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AD0000u);
    R(5) = EB2_DATA_6FDC;
    R(4) = R(31) + 28656;
    R(3) = R(3) + 4;
    BL(0x809AB404u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 28656;
    BL(0x809AB414u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AB434u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x809AB43Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x809AB444u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809AB460: not read further (by use): calls checkWater__5dBc_cFffUcPf, Delete__7fBase_cFv, abs, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0, setWaterInWave__5dBg_cFffUc ..; fields + 0, + 96, + 172, + 176, + 236, + 256, + 911, + 916 */
static void eb2_ab460(GM_CTX) {
    I2_FN(0x809AB460u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(29, R(3));
    NV_R(31, EB2_RO_D828);
    NV_R(27, 0);
    LFS(0, R(31) + 4);
    NV_R(28, 0x43300000u);
    STFS(sp + 8, 0);
    { uint32_t ea_ = (R(31) + 56); FU(30) = ld64(base, ea_); }
    LFS(31, R(31) + 8);
    for (;;) {
        R(0) = R(27) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(0));
        LFS(0, R(29) + AC_POS_Y);
        R(4) = sp + 8;
        gm_set_u32(sp + 48, R(28));
        LFS(1, R(29) + AC_POS_X);
        { uint32_t ea_ = sp + 48; FU(2) = ld64(base, ea_); }
        R(3) = gm_u8(R(29) + 911);
        FS(2, F(2) - F(30));
        FS(2, F(31) * F(2));
        FS(2, F(0) - F(2));
        BL(0x809AB4D8u, checkWater__5dBc_cFffUcPf_80075270);
        if (CMPS(R(3), 0) == 0) {
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 10) < 0) { GM_LOOP(); continue; }
        }
        break;
    }
    LFS(3, R(31) + 4);
    LFS(0, sp + 8);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x809AB504u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    LFS(1, R(31) + 36);
    LFS(2, R(29) + AC_POS_Y);
    FS(0, F(1) + F(0));
    if (wm_fge(GM_PASS, 2, 0)) {
        LFS(0, R(29) + AC_SPEED_Y);
        cr_fcmp(ctx, 0, F(0), F(3));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + 40);
            STFS(R(29) + AC_SPEED_Y, 0);
            LFS(0, sp + 8);
            FS(0, F(1) + F(0));
            STFS(R(29) + AC_POS_Y, 0);
        }
    }
    LFS(0, sp + 8);
    R(3) = R(29) + 916;
    STFS(R(29) + 1360, 0);
    R(12) = gm_u32(R(29) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AB560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = ld16(base, (R(29) + 1374));
    R(0) = 0;
    NV_R(30, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_23 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(3) - 1;
        R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
        R(0) = R(4) & 0xFFFFu;
        CR0(ctx, R(0));
        st16(base, (R(29) + 1374), R(4));
        R(0) = R(3) + 1024;
        NV_R(30, 1024);
        st16(base, (R(29) + AC_ANGLE_X), R(0));
        R(0) = 1;
        if (!CR_BIT(ctx, 2)) {
            skip_23 = 1;
        }
        if (!skip_23) {
            R(4) = 1025;
            R(3) = 0;
            st16(base, (R(29) + 1378), R(4));
            gm_set_u32(R(29) + 1392, R(3));
            skip_23 = 1;
        }
    }
    if (!skip_23) {
        R(4) = (int16_t)ld16(base, (R(29) + 1378));
        if (CMPS(R(4), 0) != 0) {
            R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
            cr_cmp_s(ctx, 0, (int32_t)R(4), 512);
            NV_R(30, R(4));
            R(0) = 1;
            R(3) = R(3) + R(4);
            st16(base, (R(29) + AC_ANGLE_X), R(3));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(4) - 48;
                st16(base, (R(29) + 1378), R(3));
            } else {
                R(3) = gm_u32(R(29) + 1392);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_22 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_22 = 1;
                }
                if (!skip_22) {
                    if (CMPS(R(4), -512) >= 0) {
                        R(3) = R(4) - 32;
                        st16(base, (R(29) + 1378), R(3));
                    } else {
                        if (CMPS(R(4), -1024) >= 0) {
                            R(3) = R(4) - 16;
                            st16(base, (R(29) + 1378), R(3));
                        } else {
                            R(3) = R(4) + 16;
                            R(4) = 1;
                            gm_set_u32(R(29) + 1392, R(4));
                            st16(base, (R(29) + 1378), R(3));
                        }
                    }
                } else {
                    if (CMPS(R(4), -256) >= 0) {
                        R(3) = R(4) + 4;
                        st16(base, (R(29) + 1378), R(3));
                    } else {
                        R(3) = R(4) + 8;
                        st16(base, (R(29) + 1378), R(3));
                    }
                    R(3) = (int16_t)ld16(base, (R(29) + 1378));
                    if (CMPS(R(3), 0) >= 0) {
                        R(0) = 0;
                        st16(base, (R(29) + 1378), R(0));
                    }
                }
            }
        }
    }
    R(4) = ld16(base, (R(29) + 1376));
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(29) + 1374));
        R(5) = R(4) - 1;
        R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
        R(3) = 512;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        st16(base, (R(29) + 1376), R(5));
        R(4) = R(4) + 512;
        R(0) = 1;
        st16(base, (R(29) + AC_ANGLE_X), R(4));
        if (!CR_BIT(ctx, 2)) {
            skip_25 = 1;
        }
        if (!skip_25) {
            R(5) = 769;
            R(4) = 0;
            st16(base, (R(29) + 1380), R(5));
            gm_set_u32(R(29) + 1396, R(4));
            skip_25 = 1;
        }
    }
    if (!skip_25) {
        R(5) = (int16_t)ld16(base, (R(29) + 1380));
        if (CMPS(R(5), 0) != 0) {
            R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
            cr_cmp_s(ctx, 0, (int32_t)R(5), 512);
            R(3) = R(5);
            R(0) = 1;
            R(4) = R(4) + R(5);
            st16(base, (R(29) + AC_ANGLE_X), R(4));
            if (!CR_BIT(ctx, 0)) {
                R(4) = R(5) - 48;
                st16(base, (R(29) + 1380), R(4));
            } else {
                R(4) = gm_u32(R(29) + 1396);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                int skip_24 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_24 = 1;
                }
                if (!skip_24) {
                    if (CMPS(R(5), -256) >= 0) {
                        R(4) = R(5) - 32;
                        st16(base, (R(29) + 1380), R(4));
                    } else {
                        if (CMPS(R(5), -512) >= 0) {
                            R(4) = R(5) - 16;
                            st16(base, (R(29) + 1380), R(4));
                        } else {
                            R(4) = R(5) + 16;
                            R(5) = 1;
                            gm_set_u32(R(29) + 1396, R(5));
                            st16(base, (R(29) + 1380), R(4));
                        }
                    }
                } else {
                    if (CMPS(R(5), -256) >= 0) {
                        R(4) = R(5) + 4;
                        st16(base, (R(29) + 1380), R(4));
                    } else {
                        R(4) = R(5) + 8;
                        st16(base, (R(29) + 1380), R(4));
                    }
                    R(4) = (int16_t)ld16(base, (R(29) + 1380));
                    if (CMPS(R(4), 0) >= 0) {
                        R(0) = 0;
                        st16(base, (R(29) + 1380), R(0));
                    }
                }
            }
        }
    }
    if (CMPS(R(0), 0) != 0) {
        BL(0x809AB75Cu, abs_802DE514);
        NV_R(28, R(3));
        R(3) = R(30);
        BL(0x809AB768u, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(28));
        NV_R(30, (int16_t)R(28));
        if (!CR_BIT(ctx, 0)) {
            NV_R(30, (int16_t)R(3));
        }
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(R(29) + 0));
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 16;
        R(4) = R(29) + AC_POS_X;
        BL(0x809AB790u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = R(28);
        R(7) = R(30);
        R(6) = sp + 16;
        R(4) = 722;
        R(8) = 0;
        BL(0x809AB7ACu, fn_801995A0);
    }
    R(0) = (int16_t)ld16(base, (R(29) + 1378));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_21 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(29) + 1380));
        if (CMPS(R(0), 0) == 0) skip_21 = 1;
    }
    if (!skip_21) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
        R(0) = R(0) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            LFS(1, R(29) + AC_POS_X);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 27;
            LFS(2, R(29) + 1360);
            BL(0x809AB7ECu, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
    R(3) = R(29);
    BL(0x809AB7F4u, hle_HandleXSpeed);
    LFS(30, R(29) + AC_POS_Y);
    R(3) = R(29);
    NV_R(27, gm_u32(R(29) + 1384));
    BL(0x809AB804u, hle_fn_3_8D50);
    R(3) = R(29);
    BL(0x809AB80Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(29) + 1400);
    R(3) = R(29) + 1400;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AB820u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1384);
    R(0) = R(0) ^R(27);
    CR0(ctx, R(0));
    int skip_26 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 8);
        LFS(0, R(29) + AC_POS_Y);
        LFS(2, R(29) + 1360);
        FS(0, F(1) + F(0));
        if (wm_fge(GM_PASS, 0, 2)) {
            LFS(1, R(29) + AC_POS_X);
            R(3) = R(29);
            LFS(0, R(31) + 44);
            R(4) = sp + 36;
            STFS(sp + 36, 1);
            LFS(1, R(31) + 48);
            STFS(sp + 40, 2);
            STFS(sp + 44, 0);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 200);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AB878u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_26 = 1;
        }
    }
    if (!skip_26) {
        LFS(0, R(29) + AC_POS_X);
        LFS(3, sp + 8);
        LFS(1, R(31) + 44);
        STFS(sp + 24, 0);
        LFS(2, R(31) + 36);
        STFS(sp + 28, 3);
        LFS(0, R(31) + 4);
        FS(2, F(3) - F(2));
        STFS(sp + 32, 1);
        LFS(1, R(29) + AC_SPEED_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(29) + AC_POS_Y);
            if (!wm_fge(GM_PASS, 0, 2)) {
                skip_26 = 1;
            }
            if (!skip_26) {
                cr_fcmp(ctx, 0, F(30), F(2));
                if (!CR_BIT(ctx, 0)) {
                    skip_26 = 1;
                }
                if (!skip_26) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = sp + 24;
                    LFS(1, R(31) + 48);
                    R(12) = gm_u32(R(12) + 200);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809AB8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_26 = 1;
                }
            }
        }
        if (!skip_26) {
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(29) + AC_POS_Y);
                if (wm_fle(GM_PASS, 0, 2)) {
                    cr_fcmp(ctx, 0, F(30), F(2));
                    if (CR_BIT(ctx, 1)) {
                        R(12) = gm_u32(R(29) + FB_VTABLE);
                        R(3) = R(29);
                        R(4) = sp + 24;
                        LFS(1, R(31) + 48);
                        R(12) = gm_u32(R(12) + 200);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809AB91Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809AB928u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x809AB960: not read further (by use): no calls */
static void eb2_ab960(GM_CTX) {
    I2_FN(0x809AB960u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AB97Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809AB990: not read further (by use): calls fn_800DAED0 */
static void eb2_ab990(GM_CTX) {
    I2_FN(0x809AB990u);
    R(3) = R(3) + 1400;
    BL(0x809AB9A4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x809AB9C0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void eb2_calcModel_b9c0(GM_CTX) {
    I2_FN(0x809AB9C0u);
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
    BL(0x809ABA14u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809ABA28u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809ABA3Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809ABA50u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809ABA64u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809ABA70u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809ABA7Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809ABA88u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809ABAA0: not read further (by use): no calls; fields + 1416 */
static void eb2_abaa0(GM_CTX) {
    I2_FN(0x809ABAA0u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1416);
    for (;;) {
        if (CMPS(R(5), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(5) + 4);
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u32(R(4) + 4240);
            gm_set_u8(R(3) + 1383, (uint8_t)R(0));
            R(3) = R(4);
            R(12) = gm_u32(R(4) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ABAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = 1;
            gm_set_u8(R(31) + 909, (uint8_t)R(0));
            return;
        }
        R(5) = gm_u32(R(5) + 12);
    }
    R(3) = 0;
}

/* 0x809ABB20: not read further (by use): no calls; fields + 1384, + 1416 */
static void eb2_abb20(GM_CTX) {
    I2_FN(0x809ABB20u);
    R(0) = 0;
    NV_R(31, 1);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 1384, R(0));
    NV_R(30, gm_u32(R(3) + 1416));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 4);
        R(0) = gm_u8(R(3) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ABB70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x3u) <= 0) {
                R(3) = gm_u32(R(29) + 1384);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                R(0) = R(3) | R(0);
                gm_set_u32(R(29) + 1384, R(0));
            }
        }
        NV_R(30, gm_u32(R(30) + 12));
    }
}

/* 0x809ABBC0: probably a sound at a position (startSound / holdSound); calls checkWaterDepth__5dBc_cFffUcUcPf, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 721, + 911 (by use) */
static void eb2_playSound_bbc0(GM_CTX) {
    I2_FN(0x809ABBC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    LFS(2, R(4) + 4);
    LFS(0, F_6500);
    R(5) = 0;
    LFS(3, R(4) + 0);
    FU(31) = FU(1);
    FU(1) = FU(3);
    NV_R(31, R(3));
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    R(3) = gm_u8(R(3) + 911);
    R(4) = gm_u8(R(31) + 721);
    BL(0x809ABC10u, checkWaterDepth__5dBc_cFffUcUcPf_80076530);
    R(0) = gm_u8(R(31) + 911);
    F(0) = frsp(F(31));
    R(3) = 0x80430000u;
    STFS(sp + 28, 31);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = gm_u32(R(3) - 24856);
    STFS(sp + 32, 31);
    R(5) = R(0) | 0x1u;
    R(4) = sp + 40;
    STFS(sp + 36, 31);
    R(7) = sp + 16;
    R(6) = -1;
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x809ABC50u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 40;
    BL(0x809ABC64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 642;
    R(6) = 0;
    BL(0x809ABC78u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809ABCA0: daEnBarrel_c::initializeState_Wait (its StateID's, sinit) */
static void eb2_initializeState_Wait(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D82C);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + 1368, 0);
    STFS(R(3) + 1364, 0);
}

/* 0x809ABCC0: daEnBarrel_c::finalizeState_Wait (its StateID's, sinit) */
static void eb2_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809ABCD0: daEnBarrel_c::executeState_Wait (its StateID's, sinit) */
static void eb2_executeState_Wait(GM_CTX) {
    I2_FN(0x809ABCD0u);
    NV_R(31, R(3));
    BL(0x809ABCE8u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        LFS(1, R(31) + AC_POS_X);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 22;
        LFS(2, R(31) + 1360);
        BL(0x809ABD08u, hle_setWaterInWave__5dBg_cFffUc);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB2_SID_DOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809ABD24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(31) + 1360);
        STFS(R(31) + AC_POS_Y, 0);
    }
}

/* 0x809ABD50: daEnBarrel_c::initializeState_Wait2 (its StateID's, sinit) */
static void eb2_initializeState_Wait2(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + 1360);
    LFS(1, F_0_D82C);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + 1368, 1);
    STFS(R(3) + 1364, 1);
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x809ABD70: daEnBarrel_c::finalizeState_Wait2 (its StateID's, sinit) */
static void eb2_finalizeState_Wait2(GM_CTX) {
    return;
}

/* 0x809ABD80: daEnBarrel_c::executeState_Wait2 (its StateID's, sinit) */
static void eb2_executeState_Wait2(GM_CTX) {
    I2_FN(0x809ABD80u);
    NV_R(31, R(3));
    BL(0x809ABD98u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1383);
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31);
            BL(0x809ABDB4u, hle_fn_3_8CD0);
            if (CMPS(R(3), 0) != 0) {
                return;
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB2_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809ABDD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB2_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809ABDF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 20;
    st16(base, (R(31) + 1376), R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = EB2_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809ABE20u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809ABE40: daEnBarrel_c::initializeState_Down (its StateID's, sinit) */
static void eb2_initializeState_Down(GM_CTX) {
    R(0) = gm_u8(R(3) + 1383);
    R(4) = EB2_RO_D828;
    if (CMPS(R(0), 3) == 0) {
        LFS(0, R(4) + 64);
        STFS(R(3) + 1368, 0);
    } else {
        LFS(0, R(4) + 68);
        STFS(R(3) + 1368, 0);
    }
    LFS(0, R(4) + 4);
    STFS(R(3) + 236, 0);
}

/* 0x809ABE80: daEnBarrel_c::finalizeState_Down (its StateID's, sinit) */
static void eb2_finalizeState_Down(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D82C);
    STFS(R(3) + 1368, 0);
}

/* 0x809ABE90: daEnBarrel_c::executeState_Down (its StateID's, sinit) */
static void eb2_executeState_Down(GM_CTX) {
    I2_FN(0x809ABE90u);
    NV_R(31, R(3));
    BL(0x809ABEA8u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + 1360);
        LFS(0, F_4_D83C);
        LFS(3, R(31) + AC_SPEED_Y);
        LFS(2, R(31) + 1368);
        FS(1, F(1) - F(0));
        LFS(0, R(31) + AC_POS_Y);
        FS(2, F(3) - F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        STFS(R(31) + AC_SPEED_Y, 2);
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = gm_u8(R(31) + 1383);
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB2_SID_UP;
            ctx->ctr = R(12);
            { ctx->lr = 0x809ABF04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_D82C);
        R(3) = R(31);
        STFS(R(31) + AC_POS_Y, 1);
        R(4) = EB2_SID_FALL;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ABF34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(31) + 1383);
    if (CMPS(R(0), 3) == 0) {
        R(0) = 20;
        st16(base, (R(31) + 1376), R(0));
    } else {
        R(0) = 20;
        st16(base, (R(31) + 1374), R(0));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EB2_SID_UP;
    ctx->ctr = R(12);
    { ctx->lr = 0x809ABF74u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809ABF90: daEnBarrel_c::initializeState_Up (its StateID's, sinit) */
static void eb2_initializeState_Up(GM_CTX) {
    R(0) = gm_u8(R(3) + 1383);
    R(4) = EB2_RO_D828;
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), 3) == 0) {
        LFS(0, R(4) + 72);
        STFS(R(3) + 1368, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 236, 0);
        return;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(4) + 76);
        STFS(R(3) + 1368, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 236, 0);
        return;
    }
    LFS(0, R(4) + 0);
    STFS(R(3) + 1368, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 236, 0);
}

/* 0x809ABFE0: daEnBarrel_c::finalizeState_Up (its StateID's, sinit) */
static void eb2_finalizeState_Up(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D82C);
    STFS(R(3) + 1368, 0);
}

/* 0x809ABFF0: daEnBarrel_c::executeState_Up (its StateID's, sinit) */
static void eb2_executeState_Up(GM_CTX) {
    I2_FN(0x809ABFF0u);
    NV_R(31, EB2_BSS_1928);
    NV_R(30, R(3));
    BL(0x809AC014u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) == 0) {
        LFS(3, R(30) + AC_SPEED_Y);
        LFS(2, R(30) + 1368);
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + 1360);
        FS(2, F(3) + F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(R(30) + AC_SPEED_Y, 2);
        if (!CR_BIT(ctx, 1)) {
            return;
        }
        R(0) = gm_u8(R(30) + 1383);
        STFS(R(30) + AC_POS_Y, 0);
        if (CMPS(R(0), 3) == 0) {
            R(0) = 20;
            st16(base, (R(30) + 1376), R(0));
            R(3) = R(30);
            R(4) = R(31) + 144;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = 20;
        st16(base, (R(30) + 1374), R(0));
        R(3) = R(30);
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AC090u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(30) + 1383);
    if (CMPS(R(0), 3) == 0) {
        LFS(3, R(30) + AC_SPEED_Y);
        LFS(2, R(30) + 1368);
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + 1360);
        FS(2, F(3) + F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(R(30) + AC_SPEED_Y, 2);
        if (!CR_BIT(ctx, 1)) {
            return;
        }
        STFS(R(30) + AC_POS_Y, 0);
        R(3) = R(30);
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AC0DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 208;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AC0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809AC110: daEnBarrel_c::initializeState_Fall (its StateID's, sinit) */
static void eb2_initializeState_Fall(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_0_03125);
    STFS(R(3) + 1364, 0);
    gm_set_u32(R(3) + 1388, R(0));
}

/* 0x809AC130: daEnBarrel_c::finalizeState_Fall (its StateID's, sinit) */
static void eb2_finalizeState_Fall(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1388, R(0));
}

/* 0x809AC140: daEnBarrel_c::executeState_Fall (its StateID's, sinit) */
static void eb2_executeState_Fall(GM_CTX) {
    I2_FN(0x809AC140u);
    NV_R(31, EB2_RO_D828);
    NV_R(30, R(3));
    BL(0x809AC164u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 20;
        st16(base, (R(30) + 1374), R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = EB2_SID_RISE;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AC190u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 80);
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(0, R(30) + 1364);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    LFS(1, R(30) + 1360);
    LFS(0, R(31) + 84);
    LFS(2, R(30) + AC_POS_Y);
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(30) + 1388);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(30) + AC_SPEED_Y);
            R(0) = 1;
            LFS(0, R(31) + 76);
            gm_set_u32(R(30) + 1388, R(0));
            FS(0, F(1) * F(0));
            STFS(R(30) + AC_SPEED_Y, 0);
            return;
        }
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(31) + 88);
        LFS(0, R(30) + 1360);
        LFS(1, R(30) + AC_POS_Y);
        FS(0, F(0) - F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(30) + 1460);
            R(3) = gm_u8(R(30) + 909);
            R(0) = R(0) | 0x40u;
            gm_set_u32(R(30) + 1460, R(0));
            R(3) = (int8_t)R(3);
            BL(0x809AC234u, hle_getPlayer__9daPyMng_cFi);
            R(12) = gm_u32(R(3) + 96);
            R(4) = 1;
            LFS(2, R(3) + 268);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1020);
            R(6) = 0;
            LFS(1, R(31) + 0);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC258u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB2_SID_FALL2;
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC274u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(R(30) + 1460);
            R(0) = R(0) & 0xFFFFFFBFu;
            gm_set_u32(R(30) + 1460, R(0));
        }
    }
}

/* 0x809AC2A0: daEnBarrel_c::initializeState_Fall2 (its StateID's, sinit) */
static void eb2_initializeState_Fall2(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1372), R(0));
}

/* 0x809AC2B0: daEnBarrel_c::finalizeState_Fall2 (its StateID's, sinit) */
static void eb2_finalizeState_Fall2(GM_CTX) {
    return;
}

/* 0x809AC2C0: daEnBarrel_c::executeState_Fall2 (its StateID's, sinit) */
static void eb2_executeState_Fall2(GM_CTX) {
    R(4) = ld16(base, (R(3) + 1372));
    LFS(1, R(3) + AC_SPEED_Y);
    R(4) = R(4) + 1;
    LFS(0, R(3) + 1364);
    R(0) = R(4) & 0xFFFFu;
    st16(base, (R(3) + 1372), R(4));
    FS(0, F(1) - F(0));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    STFS(R(3) + AC_SPEED_Y, 0);
    if ((CR_BIT(ctx, 0))) return;
    R(0) = 20;
    st16(base, (R(3) + 1376), R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EB2_SID_RISE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AC308: (empty; no StateID or vtable here refers to it) (by use) */
static void eb2_noop_ac308(GM_CTX) {
    return;
}

/* 0x809AC310: daEnBarrel_c::initializeState_Rise (its StateID's, sinit) */
static void eb2_initializeState_Rise(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_09375);
    STFS(R(3) + 1364, 0);
}

/* 0x809AC320: daEnBarrel_c::finalizeState_Rise (its StateID's, sinit) */
static void eb2_finalizeState_Rise(GM_CTX) {
    return;
}

/* 0x809AC330: daEnBarrel_c::executeState_Rise (its StateID's, sinit) */
static void eb2_executeState_Rise(GM_CTX) {
    I2_FN(0x809AC330u);
    NV_R(31, EB2_RO_D828);
    NV_R(30, EB2_BSS_1928);
    NV_R(29, R(3));
    BL(0x809AC360u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 1383);
        if (CMPS(R(0), 3) != 0) {
            LFS(1, R(29) + 1360);
            LFS(0, R(31) + 8);
            R(0) = gm_u32(R(29) + 1460);
            FS(0, F(1) - F(0));
            LFS(1, R(29) + AC_POS_Y);
            R(0) = R(0) & 0xFFFFFFBFu;
            gm_set_u32(R(29) + 1460, R(0));
            if (wm_fge(GM_PASS, 1, 0)) {
                LFS(1, R(29) + AC_SPEED_Y);
                R(3) = R(29);
                LFS(0, R(31) + 96);
                R(4) = R(30) + 336;
                FS(0, F(1) * F(0));
                STFS(R(29) + AC_SPEED_Y, 0);
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809AC3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                LFS(0, R(31) + 100);
                STFS(R(29) + 1364, 0);
                return;
            }
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(4) = R(30) + 528;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC3E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, R(31) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(29) + 1364);
        FS(0, F(1) - F(0));
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + 1360);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30) + 592;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AC430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809AC450: daEnBarrel_c::initializeState_Rise2 (its StateID's, sinit) */
static void eb2_initializeState_Rise2(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_0625_D894);
    STFS(R(3) + 1364, 0);
}

/* 0x809AC460: daEnBarrel_c::finalizeState_Rise2 (its StateID's, sinit) */
static void eb2_finalizeState_Rise2(GM_CTX) {
    return;
}

/* 0x809AC470: daEnBarrel_c::executeState_Rise2 (its StateID's, sinit) */
static void eb2_executeState_Rise2(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, F_2);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 1364);
        FS(0, F(1) - F(0));
        STFS(R(3) + 236, 0);
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1360);
    LFS(0, F_16_D830);
    LFS(2, R(3) + 176);
    FS(0, F(1) - F(0));
    if (!wm_fge(GM_PASS, 2, 0)) return;
    R(12) = gm_u32(R(3) + 96);
    R(4) = EB2_SID_FALL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AC4C8: (empty; no StateID or vtable here refers to it) (by use) */
static void eb2_noop_ac4c8(GM_CTX) {
    return;
}

/* 0x809AC4D0: daEnBarrel_c::initializeState_Stop (its StateID's, sinit) */
static void eb2_initializeState_Stop(GM_CTX) {
    LFS(1, R(3) + AC_SPEED_Y);
    R(4) = EB2_RO_D828;
    LFS(0, R(4) + 116);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_27 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 4;
        gm_set_u8(R(3) + 1382, (uint8_t)R(0));
        skip_27 = 1;
    }
    if (!skip_27) {
        LFS(0, R(4) + 0);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 3;
            gm_set_u8(R(3) + 1382, (uint8_t)R(0));
            skip_27 = 1;
        }
        if (!skip_27) {
            LFS(0, R(4) + 120);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 2;
                gm_set_u8(R(3) + 1382, (uint8_t)R(0));
                skip_27 = 1;
            }
            if (!skip_27) {
                R(0) = 1;
                gm_set_u8(R(3) + 1382, (uint8_t)R(0));
            }
        }
    }
    LFS(2, R(3) + 236);
    LFS(1, R(4) + 96);
    LFS(0, R(4) + 124);
    FS(1, F(2) * F(1));
    STFS(R(3) + 1364, 0);
    STFS(R(3) + 236, 1);
}

/* 0x809AC550: daEnBarrel_c::finalizeState_Stop (its StateID's, sinit) */
static void eb2_finalizeState_Stop(GM_CTX) {
    return;
}

/* 0x809AC560: daEnBarrel_c::executeState_Stop (its StateID's, sinit) */
static void eb2_executeState_Stop(GM_CTX) {
    I2_FN(0x809AC560u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB2_RO_D828);
    NV_R(30, R(3));
    BL(0x809AC584u, hle_fn_3_8CD0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 1383);
        if (CMPS(R(0), 3) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB2_SID_FALL;
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC5B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(2, R(30) + AC_SPEED_Y);
    LFS(1, R(30) + 1364);
    LFS(0, R(31) + 4);
    FS(4, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_SPEED_Y, 4);
    if (CR_BIT(ctx, 1)) {
        R(3) = gm_u8(R(30) + 1382);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = (R(31) + 128); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(30) + 1360);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(3, R(30) + AC_POS_Y);
        FS(1, F(1) - F(2));
        FS(0, F(0) - F(1));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        LFS(0, R(31) + 76);
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
        LFS(1, R(31) + 92);
        FS(0, F(4) * F(0));
        STFS(R(30) + 1364, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        gm_set_u8(R(30) + 1382, (uint8_t)R(0));
        return;
    }
    LFS(0, R(30) + AC_POS_Y);
    LFS(2, R(30) + 1360);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 96);
        R(0) = gm_u8(R(30) + 1382);
        FS(0, F(4) * F(0));
        LFS(1, R(31) + 124);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(30) + 1364, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            STFS(R(30) + AC_POS_Y, 2);
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = EB2_SID_WAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AC674u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809AC690: daEnBarrel_c::initializeState_Waki (its StateID's, sinit) */
static void eb2_initializeState_Waki(GM_CTX) {
    return;
}

/* 0x809AC6A0: daEnBarrel_c::finalizeState_Waki (its StateID's, sinit) */
static void eb2_finalizeState_Waki(GM_CTX) {
    R(0) = 3;
    gm_set_u8(R(3) + 1383, (uint8_t)R(0));
}

/* 0x809AC6B0: daEnBarrel_c::executeState_Waki (its StateID's, sinit) */
static void eb2_executeState_Waki(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + 1360);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EB2_SID_DOWN;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    hle_HandleYSpeed(ctx, base); return;
}

/* 0x809AC6E0: a tail call to fn_3_8BF0 (no StateID or vtable here refers to it) (by use) */
static void eb2_thunk_ac6e0(GM_CTX) {
    hle_fn_3_8BF0(ctx, base); return;
}

/* 0x809AC6F0: not read further (by use): calls __dt__13BasicColliderFv, fn_8016A340, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void eb2_ac6f0(GM_CTX) {
    I2_FN(0x809AC6F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x578u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809AC724u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809AC730u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809AC73Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809AC748u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809AC758u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809AC780: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb2_sinit(GM_CTX) {
    I2_FN(0x809AC780u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(28, EB2_PROFILE);
    R(3) = R(28) + 688;
    NV_R(27, gm_u32(R(28) + 688));
    R(6) = R(28) + 700;
    R(5) = R(28) + 712;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EB2_BSS_1928);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1048;
    R(10) = gm_u32(R(28) + 700);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 712);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(27));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x809AC804u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, EB2_DATA_7500);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x809B0000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) - 12512;
    R(10) = gm_u32(sp + 344);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x809AC86Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 724;
    R(6) = R(28) + 736;
    R(5) = R(28) + 748;
    NV_R(27, gm_u32(R(28) + 724));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 736);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 748);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x809AC8CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x809AC928u, __register_global_object_809A2E40);
    R(3) = R(28) + 760;
    R(6) = R(28) + 772;
    R(5) = R(28) + 784;
    NV_R(27, gm_u32(R(28) + 760));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 772);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 784);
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
    BL(0x809AC988u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x809AC9E4u, __register_global_object_809A2E40);
    R(3) = R(28) + 796;
    R(6) = R(28) + 808;
    R(5) = R(28) + 820;
    NV_R(27, gm_u32(R(28) + 796));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 808);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 820);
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
    BL(0x809ACA44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809ACAA0u, __register_global_object_809A2E40);
    R(3) = R(28) + 832;
    R(6) = R(28) + 844;
    R(5) = R(28) + 856;
    NV_R(27, gm_u32(R(28) + 832));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1160;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 844);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 856);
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
    BL(0x809ACB00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809ACB5Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 868;
    R(6) = R(28) + 880;
    R(5) = R(28) + 892;
    NV_R(27, gm_u32(R(28) + 868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1188;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 880);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 892);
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
    BL(0x809ACBBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809ACC18u, __register_global_object_809A2E40);
    R(3) = R(28) + 904;
    R(6) = R(28) + 916;
    R(5) = R(28) + 928;
    NV_R(27, gm_u32(R(28) + 904));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 916);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 928);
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
    BL(0x809ACC78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809ACCD4u, __register_global_object_809A2E40);
    R(3) = R(28) + 940;
    R(6) = R(28) + 952;
    R(5) = R(28) + 964;
    NV_R(27, gm_u32(R(28) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1244;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 964);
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
    BL(0x809ACD34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809ACD90u, __register_global_object_809A2E40);
    R(3) = R(28) + 976;
    R(6) = R(28) + 988;
    R(5) = R(28) + 1000;
    NV_R(27, gm_u32(R(28) + 976));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1272;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 988);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1000);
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
    BL(0x809ACDF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 12512;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809ACE4Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1012;
    R(6) = R(28) + 1024;
    R(5) = R(28) + 1036;
    NV_R(27, gm_u32(R(28) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1300;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1036);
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
    BL(0x809ACEACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 12512;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 576;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809ACF08u, __register_global_object_809A2E40);
    R(11) = sp + 400;
}

/* 0x809AD0A0: the profile's build (EN_BASABASA): new daEnBasa_c, its constructor inlined */
static void eb3_build(GM_CTX) {
    I2_FN(0x809AD0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2216;
    BL(0x809AD0BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809AD0CCu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1316;
        R(4) = EB3_DATA_75C8;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809AD0E0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1344, R(28));
        R(3) = R(27) + 1356;
        gm_set_u32(R(27) + 1348, R(28));
        gm_set_u32(R(27) + 1352, R(28));
        BL(0x809AD0F8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1420;
        BL(0x809AD100u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(27) + 1484);
        R(3) = R(30);
        BL(0x809AD10Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(26, R(27) + 1540);
        NV_R(29, EB3_DATA_5DC0);
        gm_set_u32(R(30) + 0, R(29));
        R(3) = R(26);
        BL(0x809AD124u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 1612;
        gm_set_u32(R(27) + 1596, R(28));
        gm_set_u32(R(27) + 1600, R(30));
        gm_set_u32(R(27) + 1604, R(28));
        gm_set_u32(R(27) + 1608, R(28));
        BL(0x809AD148u, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 1660;
        NV_R(31, D_80329548);
        gm_set_u32(R(27) + 1600, R(31));
        gm_set_u32(R(27) + 1640, R(28));
        gm_set_u32(R(27) + 1644, R(28));
        gm_set_u32(R(27) + 1648, R(30));
        gm_set_u32(R(27) + 1652, R(28));
        gm_set_u32(R(27) + 1656, R(28));
        BL(0x809AD170u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 1648, R(31));
        R(3) = R(27) + 1692;
        gm_set_u32(R(27) + 1688, R(28));
        BL(0x809AD180u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 1756);
        R(3) = R(26);
        BL(0x809AD18Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(27) + 1828;
        gm_set_u32(R(27) + 1812, R(28));
        gm_set_u32(R(27) + 1816, R(30));
        gm_set_u32(R(27) + 1820, R(28));
        gm_set_u32(R(27) + 1824, R(28));
        BL(0x809AD1A8u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 1816, R(31));
        NV_R(29, R(27) + 1916);
        R(0) = -1;
        gm_set_u32(R(27) + 1856, R(28));
        R(3) = R(29);
        gm_set_u8(R(27) + 1868, (uint8_t)R(0));
        gm_set_u32(R(27) + 1884, R(28));
        BL(0x809AD1C8u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(28));
        gm_set_u32(R(29) + 280, R(28));
        gm_set_u8(R(29) + 284, (uint8_t)R(28));
        gm_set_u8(R(29) + 285, (uint8_t)R(28));
        gm_set_u32(R(29) + 288, R(28));
        gm_set_u32(R(29) + 292, R(28));
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x809AD210: not read further (by use): calls checkBg__5dBc_cFffUcUcUl, Delete__7fBase_cFv, fn_800CD250, eb3_ad3a0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList ..; fields + 4, + 96, + 172, + 176, + 256, + 258, + 260, + 911 */
static void eb3_ad210(GM_CTX) {
    I2_FN(0x809AD210u);
    R(5) = 2137;
    R(4) = D_8042BB18;
    NV_R(31, EB3_RO_D8B8);
    NV_R(30, R(3));
    LFS(2, R(31) + 88);
    LFS(0, R(3) + AC_POS_Y);
    R(0) = gm_u8(R(3) + 913);
    FS(2, F(2) + F(0));
    LFS(1, R(3) + AC_POS_X);
    R(3) = gm_u8(R(3) + 911);
    R(4) = gm_u8(R(4) + R(0));
    BL(0x809AD25Cu, checkBg__5dBc_cFffUcUcUl_800709C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x809AD26Cu, hle_Delete__7fBase_cFv);
        R(3) = 0;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1872, R(0));
    BL(0x809AD280u, fn_800CD250);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 1872, R(0));
    }
    R(0) = gm_u32(R(30) + 1276);
    R(3) = R(30);
    R(0) = R(0) | 0x20000u;
    gm_set_u32(R(30) + 1276, R(0));
    BL(0x809AD2A4u, hle_fn_3_A5D0);
    LFS(0, R(31) + 92);
    R(0) = R(30) + 1356;
    gm_set_u32(R(30) + 1860, R(0));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809AD2CCu, hle_ActivePhysics_InitWithStruct);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 328;
    LFS(0, R(31) + 100);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x809AD2E8u, hle_ActivePhysics_AddToList);
    R(5) = -32768;
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_X), R(5));
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    st16(base, (R(30) + AC_ANGLE_Y), R(5));
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x809AD308u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(30) + FB_PARAM);
    LFS(1, R(31) + 96);
    R(0) = rotl32(R(4), 24) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(31) + 100);
    R(4) = R(4) & 0xFFu;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 1876, R(4));
    gm_set_u32(R(30) + 1880, R(0));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB3_SID_GROUPWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809AD384u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EB3_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809AD364u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809AD3A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, eb3_ad410, eb3_ad580, eb3_ad6f0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void eb3_createModel_d3a0(GM_CTX) {
    I2_FN(0x809AD3A0u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809AD3D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = R(31);
    BL(0x809AD3D8u, hle_fn_3_A640);
    R(3) = R(31);
    BL(0x809AD3E0u, hle_fn_3_A7B0);
    R(3) = R(31);
    BL(0x809AD3E8u, hle_fn_3_A920);
    R(3) = R(31) + 1316;
    BL(0x809AD3F0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809AD410: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1596, + 1872 (by use) */
static void eb3_createModel_d410(GM_CTX) {
    I2_FN(0x809AD410u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EB3_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 32;
    R(3) = R(6) + 4;
    BL(0x809AD44Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809AD45Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1356;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AD480u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1356;
    BL(0x809AD488u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 60;
    BL(0x809AD494u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1484;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809AD4B4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809AD4C0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1596, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1600;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809AD4E8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1596);
    R(3) = R(29) + 1600;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 1356;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x809AD508u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1356;
    LFS(1, F_0_D918);
    R(4) = R(29) + 1600;
    BL(0x809AD51Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1600;
        LFS(1, F_1_D914);
        R(4) = 0;
        BL(0x809AD53Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        LFS(1, R(31) - 9960);
        R(3) = R(29) + 1600;
        R(4) = 0;
        BL(0x809AD550u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1600;
    LFS(1, F_0_D918);
    R(4) = 0;
    BL(0x809AD564u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x809AD580: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1644, + 1872 (by use) */
static void eb3_createModel_d580(GM_CTX) {
    I2_FN(0x809AD580u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EB3_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 32;
    R(3) = R(6) + 4;
    BL(0x809AD5BCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(30) + 68;
    BL(0x809AD5CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1420;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AD5F0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1420;
    BL(0x809AD5F8u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 84;
    BL(0x809AD604u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809AD624u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 68;
    BL(0x809AD630u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1644, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1648;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809AD658u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1644);
    R(3) = R(29) + 1648;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 1420;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x809AD678u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1420;
    LFS(1, F_0_D918);
    R(4) = R(29) + 1648;
    BL(0x809AD68Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1648;
        LFS(1, F_1_D914);
        R(4) = 0;
        BL(0x809AD6ACu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        LFS(1, R(31) - 9960);
        R(3) = R(29) + 1648;
        R(4) = 0;
        BL(0x809AD6C0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1648;
    LFS(1, F_0_D918);
    R(4) = 0;
    BL(0x809AD6D4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x809AD6F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi .. (by use) */
static void eb3_createModel_d6f0(GM_CTX) {
    I2_FN(0x809AD6F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EB3_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 32;
    R(3) = R(6) + 4;
    BL(0x809AD72Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1352, R(3));
    R(3) = R(29) + 1352;
    R(4) = R(30) + 88;
    BL(0x809AD73Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1692;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809AD760u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1692;
    BL(0x809AD768u, hle_sub_80064BD0);
    R(3) = R(29) + 1352;
    R(4) = R(30) + 104;
    BL(0x809AD774u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1756;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809AD794u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1352;
    R(4) = R(30) + 104;
    BL(0x809AD7A0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1812, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809AD7C8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1692;
    R(4) = -1;
    R(5) = 140;
    BL(0x809AD7D8u, hle_fn_8016A2A0);
}

/* 0x809AD800: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi; fields + 916 */
static void eb3_ad800(GM_CTX) {
    I2_FN(0x809AD800u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AD828u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809AD834u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809AD850: not read further (by use): no calls; fields + 912, + 916, + 1356, + 1420, + 1692, + 1872 */
static void eb3_ad850(GM_CTX) {
    I2_FN(0x809AD850u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_BSS_1BA8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AD884u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AD898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_28 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AD8BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AD8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AD8F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AD908u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_28 = 1;
        }
    }
    if (!skip_28) {
        R(12) = gm_u32(R(30) + 1356);
        R(3) = R(30) + 1356;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AD92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 1420);
        R(3) = R(30) + 1420;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AD944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 1692);
            R(3) = R(30) + 1692;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809AD970u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809AD990: not read further (by use): no calls */
static void eb3_ad990(GM_CTX) {
    R(3) = 1;
}

/* 0x809AD9A0: not read further (by use): calls eb3_add60, eb3_adaa0; fields + 916 */
static void eb3_ad9a0(GM_CTX) {
    I2_FN(0x809AD9A0u);
    NV_R(31, EB3_BSS_1BA8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AD9D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AD9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ADA0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ADA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ADA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ADA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x809ADA7Cu, hle_fn_3_AF90);
                return;
            }
        }
    }
    R(3) = R(30);
    BL(0x809ADA70u, hle_fn_3_ACD0);
}

/* 0x809ADAA0: not read further (by use): calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 912, + 916 */
static void eb3_adaa0(GM_CTX) {
    I2_FN(0x809ADAA0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 28;
    NV_R(31, EB3_RO_D8B8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 28, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 30, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 36;
    st16(base, sp + 32, R(0));
    BL(0x809ADB00u, hle_fn_80064AF0);
    LFS(3, sp + 44);
    R(3) = R(30) + 124;
    LFS(2, sp + 40);
    LFS(1, sp + 36);
    BL(0x809ADB14u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 30);
    R(3) = R(30) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x809ADB28u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 96;
    LFS(2, R(31) + 100);
    FU(3) = FU(1);
    BL(0x809ADB3Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x809ADB4Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 28);
    R(3) = R(30) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x809ADB60u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 48;
    LFS(2, R(31) + 104);
    FU(3) = FU(1);
    BL(0x809ADB74u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x809ADB84u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 32);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809ADB98u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 124;
    BL(0x809ADBA4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1356;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809ADBB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1356;
    R(4) = 0;
    BL(0x809ADBBCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x809ADBC4u, hle_fn_3_B120);
    R(3) = R(30);
    BL(0x809ADBCCu, hle_fn_3_B170);
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ADBF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = EB3_SID_DROP;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ADC10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30) + 1356;
                R(5) = sp + 144;
                R(4) = 2;
                BL(0x809ADC30u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
                LFS(0, R(31) + 108);
                STFS(sp + 188, 0);
            } else {
                LFS(2, R(31) + 112);
                R(3) = sp + 144;
                LFS(0, sp + 40);
                LFS(1, sp + 36);
                FS(2, F(2) + F(0));
                LFS(3, R(31) + 108);
                BL(0x809ADC58u, PSMTXTrans_801C0BD0);
                R(5) = (int16_t)ld16(base, sp + 30);
                R(3) = sp + 144;
                R(4) = sp + 12;
                R(5) = R(5) + 0x10000u;
                R(0) = R(5) - 32768;
                st16(base, sp + 12, R(0));
                BL(0x809ADC74u, hle_applyRotationY__4mMtxFPs);
                R(0) = -32768;
                st16(base, sp + 8, R(0));
                R(3) = sp + 144;
                R(4) = sp + 8;
                BL(0x809ADC88u, hle_applyRotationZ__4mMtxFPs);
            }
            R(3) = R(30) + 1692;
            R(4) = sp + 144;
            BL(0x809ADC94u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 1692;
            R(4) = R(30) + AC_SCALE_X;
            BL(0x809ADCA0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 1692;
            R(4) = 0;
            BL(0x809ADCACu, hle_calcWorld__Q23m3d5mdl_cFb);
        }
    }
}

/* 0x809ADCD0: not read further (by use): calls Actor_GetVec3WithValuesAdded */
static void eb3_adcd0(GM_CTX) {
    I2_FN(0x809ADCD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x809ADCF8u, hle_Actor_GetVec3WithValuesAdded);
    LFS(31, sp + 20);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x809ADD08u, hle_Actor_GetVec3WithValuesAdded);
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

/* 0x809ADD60: not read further (by use): calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 912, + 1872 */
static void eb3_add60(GM_CTX) {
    I2_FN(0x809ADD60u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EB3_RO_D8B8);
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
    BL(0x809ADDC0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809ADDD4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809ADDE8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 88;
    LFS(2, R(31) + 116);
    FU(3) = FU(1);
    BL(0x809ADDFCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x809ADE0Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809ADE20u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 40;
    LFS(2, R(31) + 120);
    FU(3) = FU(1);
    BL(0x809ADE34u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x809ADE44u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809ADE58u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 124;
    BL(0x809ADE64u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1420;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809ADE70u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1420;
    R(4) = 0;
    BL(0x809ADE7Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x809ADE84u, hle_fn_3_B1C0);
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30) + 1420;
            R(5) = sp + 136;
            R(4) = 0;
            BL(0x809ADEACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(0, R(31) + 108);
            R(3) = R(30) + 1692;
            STFS(sp + 180, 0);
            R(4) = sp + 136;
            BL(0x809ADEC0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 1692;
            R(4) = R(30) + AC_SCALE_X;
            BL(0x809ADECCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 1692;
            R(4) = 0;
            BL(0x809ADED8u, hle_calcWorld__Q23m3d5mdl_cFb);
        }
    }
}

/* 0x809ADEF0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eb3_adef0(GM_CTX) {
    I2_FN(0x809ADEF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1356;
    BL(0x809ADF14u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1904;
    BL(0x809ADF20u, hle_fn_8016F130);
}

/* 0x809ADF40: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eb3_adf40(GM_CTX) {
    I2_FN(0x809ADF40u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1356;
    BL(0x809ADF64u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1892;
    BL(0x809ADF70u, hle_fn_8016F130);
}

/* 0x809ADF90: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eb3_adf90(GM_CTX) {
    I2_FN(0x809ADF90u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1420;
    BL(0x809ADFB4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1904;
    BL(0x809ADFC0u, hle_fn_8016F130);
}

/* 0x809ADFE0: not read further (by use): calls usedForDeterminingStatePress_or_playerCollision, killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi, killByDieFall__5dEn_cFP13dStageActor_c, playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics */
static void eb3_adfe0(GM_CTX) {
    I2_FN(0x809ADFE0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809AE014u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_0_D918);
            R(3) = R(28);
            STFS(R(28) + AC_SPEED_X, 0);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = DEN_C_STATEID_DIEFUMI;
            STFS(R(28) + AC_SPEED_Y, 0);
            R(7) = 1;
            STFS(R(28) + AC_SPEED_Z, 0);
            STFS(sp + 8, 0);
            STFS(sp + 12, 0);
            BL(0x809AE05Cu, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
            return;
        }
        if (CMPS(R(3), 3) != 0) {
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = 1;
        BL(0x809AE078u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
        return;
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x809AE08Cu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x809AE0B0: not read further (by use): calls usedForDeterminingStatePress_or_playerCollision, fn_800A0FB0, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics */
static void eb3_ae0b0(GM_CTX) {
    I2_FN(0x809AE0B0u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809AE0E4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        BL(0x809AE100u, fn_800A0FB0);
        return;
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x809AE114u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
}

/* 0x809AE140: not read further (by use): no calls */
static void eb3_ae140(GM_CTX) {
    R(12) = gm_u32(R(4) + 96);
    R(0) = R(3);
    R(3) = R(4);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    R(4) = R(0);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AE160: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 172, + 176, + 180 */
static void eb3_ae160(GM_CTX) {
    I2_FN(0x809AE160u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(5) = EB3_RO_D8B8;
    LFS(3, R(5) + 124);
    R(0) = 2;
    R(4) = sp + 32;
    LFS(0, R(5) + 128);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    FS(5, F(3) + F(2));
    LFS(2, R(5) + 132);
    FS(3, F(1) - F(0));
    gm_set_u32(sp + 36, R(6));
    LFS(1, R(5) + 136);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(5) + 96);
    R(5) = 1;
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
    STFS(sp + 24, 3);
    STFS(sp + 28, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 3);
    STFS(sp + 44, 5);
    STFS(sp + 48, 2);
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
    BL(0x809AE244u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809AE260u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809AE2C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf; fields + 256, + 258, + 840 (by use) */
static void eb3_setAnim_e2c0(GM_CTX) {
    I2_FN(0x809AE2C0u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_758C;
    NV_R(31, EB3_RO_D8B8);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809AE2F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1420;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809AE308u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1540;
    BL(0x809AE318u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1540;
    BL(0x809AE324u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 140);
    R(3) = R(30) + 1540;
    BL(0x809AE330u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = gm_u8(R(30) + 840);
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    R(3) = R(31) + 48;
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x809AE370: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void eb3_ae370(GM_CTX) {
    I2_FN(0x809AE370u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(30, R(3));
    BL(0x809AE390u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    NV_R(31, EB3_RO_D948);
    R(4) = 1;
    R(12) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(11) = gm_u32(R(31) + 8);
    R(5) = D_8042C1B0;
    R(10) = gm_u32(R(31) + 12);
    R(9) = gm_u32(R(31) + 16);
    R(8) = gm_u32(R(31) + 20);
    R(7) = gm_u32(R(31) + 24);
    R(6) = gm_u32(R(31) + 28);
    gm_set_u32(sp + 36, R(6));
    LFS(2, R(5) + R(0));
    gm_set_u32(sp + 12, R(12));
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 16, R(11));
    LFS(3, sp + 12);
    gm_set_u32(sp + 20, R(10));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(6) = gm_u32(R(31) + 0);
    gm_set_u32(sp + 8, R(6));
    gm_set_u8(R(30) + 1074, (uint8_t)R(4));
    STFS(R(30) + 1044, 2);
    STFS(R(30) + 1048, 3);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(9));
    gm_set_u32(R(30) + 1064, R(8));
    gm_set_u32(R(30) + 1068, R(7));
    gm_set_u8(R(30) + 1072, (uint8_t)R(3));
    gm_set_u8(R(30) + 1073, (uint8_t)R(0));
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    STFS(sp + 8, 2);
    gm_set_u8(sp + 36, (uint8_t)R(3));
}

/* 0x809AE450: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, getPlayer__9daPyMng_cFi; fields + 172, + 1868 */
static void eb3_ae450(GM_CTX) {
    I2_FN(0x809AE450u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1868);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = R(3) + 172;
        BL(0x809AE478u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        return;
    }
    R(3) = R(0);
    BL(0x809AE484u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x809AE498u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        return;
    }
    LFS(1, R(3) + 172);
    LFS(0, R(31) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809AE4D0: not read further (by use): calls search__7fBase_cFUi; fields + 1884 */
static void eb3_ae4d0(GM_CTX) {
    I2_FN(0x809AE4D0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1884);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(0);
    BL(0x809AE504u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AE520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EB3_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AE538u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1868);
            R(3) = 1;
            gm_set_u8(R(30) + 1868, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x809AE580: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, eb3_ae580; fields + 1876 */
static void eb3_ae580(GM_CTX) {
    I2_FN(0x809AE580u);
    NV_R(31, R(3));
    R(3) = 131;
    BL(0x809AE59Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) + 1876);
    R(4) = R(3);
    R(0) = gm_u32(R(3) + 1876);
    if (CMPS(R(5), R(0)) == 0) {
        R(0) = gm_u32(R(3) + 1880);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x809AE5D8u, hle_fn_3_B7B0);
}

/* 0x809AE5F0: daEnBasa_c::initializeState_Wait (its StateID's, sinit) */
static void eb3_initializeState_Wait(GM_CTX) {
    I2_FN(0x809AE5F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, EB3_RO_D8B8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AE628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_GROUPWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AE640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29) + 1344;
        R(4) = EB3_DATA_7574;
        BL(0x809AE658u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(29) + 1484;
        R(4) = R(29) + 1356;
        R(5) = sp + 16;
        R(6) = 0;
        BL(0x809AE670u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 140);
        R(3) = R(29) + 1356;
        R(4) = R(29) + 1484;
        BL(0x809AE680u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(30) + 92);
        R(3) = R(29) + 1484;
        BL(0x809AE68Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(0) = gm_u32(R(29) + 1872);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 0x80AD0000u);
            R(3) = R(29) + 1352;
            R(4) = R(31) + 30112;
            BL(0x809AE6A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(29) + 1756;
            R(4) = R(29) + 1692;
            R(5) = sp + 12;
            R(6) = 0;
            BL(0x809AE6C0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 140);
            R(3) = R(29) + 1692;
            R(4) = R(29) + 1756;
            BL(0x809AE6D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 92);
            R(3) = R(29) + 1756;
            BL(0x809AE6DCu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = R(29) + 1352;
            R(4) = R(31) + 30112;
            BL(0x809AE6E8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(29) + 1812, R(3));
            R(4) = R(29) + 1692;
            R(5) = sp + 8;
            R(6) = 0;
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1816;
            R(7) = 0;
            BL(0x809AE708u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
            LFS(1, R(30) + 96);
            R(3) = R(29) + 1692;
            R(4) = R(29) + 1816;
            BL(0x809AE718u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 92);
            R(3) = R(29) + 1816;
            R(4) = 0;
            BL(0x809AE728u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        }
    }
}

/* 0x809AE750: daEnBasa_c::finalizeState_Wait (its StateID's, sinit) */
static void eb3_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809AE760: daEnBasa_c::executeState_Wait (its StateID's, sinit) */
static void eb3_executeState_Wait(GM_CTX) {
    I2_FN(0x809AE760u);
    gptr sp = gm_frame_sp;
    R(5) = 2137;
    R(4) = D_8042BB18;
    NV_R(31, EB3_RO_D8B8);
    NV_R(30, R(3));
    LFS(2, R(31) + 88);
    LFS(0, R(3) + AC_POS_Y);
    R(0) = gm_u8(R(3) + 913);
    FS(2, F(2) + F(0));
    LFS(1, R(3) + AC_POS_X);
    R(3) = gm_u8(R(3) + 911);
    R(4) = gm_u8(R(4) + R(0));
    BL(0x809AE7ACu, checkBg__5dBc_cFffUcUcUl_800709C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x809AE7BCu, hle_fn_3_B5A0);
        return;
    }
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AE7D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 1692);
        R(3) = R(30) + 1692;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AE7F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1816);
        R(3) = R(30) + 1816;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AE808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x809AE814u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1872);
        LFS(3, R(31) + 176);
        if (CMPS(R(0), 0) != 0) {
            LFS(3, R(31) + 180);
        }
        LFS(1, sp + 12);
        LFS(0, R(31) + 96);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, sp + 8);
            FU(2) = FU(1) & ~0x8000000000000000ull;
            F(2) = frsp(F(2));
            cr_fcmp(ctx, 0, F(2), F(3));
            if (CR_BIT(ctx, 0)) {
                if (wm_fge(GM_PASS, 1, 0)) {
                    R(0) = 0;
                    gm_set_u8(R(30) + 840, (uint8_t)R(0));
                } else {
                    R(0) = 1;
                    gm_set_u8(R(30) + 840, (uint8_t)R(0));
                }
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x809AE884u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(30) + 1868, (uint8_t)R(0));
                R(3) = R(30);
                R(4) = EB3_SID_DROP;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809AE8A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x809AE8C0: daEnBasa_c::initializeState_GroupWait (its StateID's, sinit) */
static void eb3_initializeState_GroupWait(GM_CTX) {
    I2_FN(0x809AE8C0u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_7574;
    NV_R(30, EB3_RO_D8B8);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x809AE8F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1484;
    R(4) = R(29) + 1356;
    R(5) = sp + 16;
    R(6) = 0;
    BL(0x809AE90Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 140);
    R(3) = R(29) + 1356;
    R(4) = R(29) + 1484;
    BL(0x809AE91Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 92);
    R(3) = R(29) + 1484;
    BL(0x809AE928u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(29) + 1872);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0x80AD0000u);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 30112;
        BL(0x809AE944u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(29) + 1756;
        R(4) = R(29) + 1692;
        R(5) = sp + 12;
        R(6) = 0;
        BL(0x809AE95Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 140);
        R(3) = R(29) + 1692;
        R(4) = R(29) + 1756;
        BL(0x809AE96Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(30) + 92);
        R(3) = R(29) + 1756;
        BL(0x809AE978u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 30112;
        BL(0x809AE984u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(29) + 1812, R(3));
        R(4) = R(29) + 1692;
        R(5) = sp + 8;
        R(6) = 0;
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1816;
        R(7) = 0;
        BL(0x809AE9A4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        LFS(1, R(30) + 96);
        R(3) = R(29) + 1692;
        R(4) = R(29) + 1816;
        BL(0x809AE9B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(30) + 92);
        R(3) = R(29) + 1816;
        R(4) = 0;
        BL(0x809AE9C4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x809AE9F0: daEnBasa_c::finalizeState_GroupWait (its StateID's, sinit) */
static void eb3_finalizeState_GroupWait(GM_CTX) {
    return;
}

/* 0x809AEA00: daEnBasa_c::executeState_GroupWait (its StateID's, sinit) */
static void eb3_executeState_GroupWait(GM_CTX) {
    I2_FN(0x809AEA00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 2137;
    LFS(2, F_24_D910);
    R(4) = D_8042BB18;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Y);
    R(0) = gm_u8(R(3) + 913);
    FS(2, F(2) + F(0));
    LFS(1, R(3) + AC_POS_X);
    R(3) = gm_u8(R(3) + 911);
    R(4) = gm_u8(R(4) + R(0));
    BL(0x809AEA48u, checkBg__5dBc_cFffUcUcUl_800709C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x809AEA58u, hle_fn_3_B5A0);
        return;
    }
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AEA70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 1692);
        R(3) = R(30) + 1692;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AEA90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1816);
        R(3) = R(30) + 1816;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AEAA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 1884);
            BL(0x809AEB40u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_WAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x809AEB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = R(30);
            BL(0x809AEB74u, hle_fn_3_B700);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(31), 0) != 0) {
                    R(0) = gm_u8(R(31) + 1868);
                    gm_set_u8(R(30) + 1868, (uint8_t)R(0));
                }
                R(3) = R(30);
                BL(0x809AEB94u, hle_fn_3_B680);
                gm_set_u8(R(30) + 840, (uint8_t)R(3));
                R(3) = R(30);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = EB3_SID_DROP;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809AEBB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x809AEAC8u, hle_fn_3_B7B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        R(0) = 2;
        gm_set_u32(R(30) + 1884, R(3));
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x809AEAF0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(0, sp + 8);
    R(3) = EB3_RO_D8F8;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    LFS(1, R(3) + 20);
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EB3_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809AEB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809AEBD0: daEnBasa_c::initializeState_Drop (its StateID's, sinit) */
static void eb3_initializeState_Drop(GM_CTX) {
    I2_FN(0x809AEBD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_D8B8);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1352;
        R(4) = EB3_DATA_75AC;
        BL(0x809AEC10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1756;
        R(4) = R(29) + 1692;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x809AEC28u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 96);
        R(3) = R(29) + 1692;
        R(4) = R(29) + 1756;
        BL(0x809AEC38u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 92);
        R(3) = R(29) + 1756;
        BL(0x809AEC44u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x809AEC58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 496;
    R(6) = 0;
    BL(0x809AEC6Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    LFS(1, R(31) + 96);
    R(3) = R(29) + 1756;
    BL(0x809AEC78u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 96);
    R(3) = R(29) + 1756;
    BL(0x809AEC84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 184);
    R(0) = -32768;
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    STFS(R(29) + AC_MAX_FALL_SPEED, 0);
}

/* 0x809AECB0: daEnBasa_c::finalizeState_Drop (its StateID's, sinit) */
static void eb3_finalizeState_Drop(GM_CTX) {
    return;
}

/* 0x809AECC0: daEnBasa_c::executeState_Drop (its StateID's, sinit) */
static void eb3_executeState_Drop(GM_CTX) {
    I2_FN(0x809AECC0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1872);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1692; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AECF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1816);
        R(3) = R(30) + 1816;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AED08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x809AED10u, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x809AED18u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A8;
    R(5) = gm_u8(R(30) + 1868);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(3) = (int8_t)R(5);
    CR0(ctx, R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = (int16_t)R(0);
    R(0) = R(4) + R(0);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x809AED50u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(30) + AC_POS_Y);
            R(4) = 0x80AD0000u;
            LFS(1, R(3) + 176);
            LFS(0, F_40);
            FS(1, F(2) - F(1));
            if (wm_fle(GM_PASS, 1, 0)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_FLY;
                ctx->ctr = R(12);
                { ctx->lr = 0x809AED94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, F_56);
    R(4) = 0;
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(30) + 911);
    BL(0x809AEDB8u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_FLY;
        ctx->ctr = R(12);
        { ctx->lr = 0x809AEDDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    LFS(1, R(31) - 9864);
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(30) + AC_POS_Y);
    LFS(2, R(3) + 68);
    LFS(3, R(3) + 60);
    FS(2, F(3) - F(2));
    FS(1, F(1) + F(2));
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_FLY;
        ctx->ctr = R(12);
        { ctx->lr = 0x809AEE28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809AEE40: daEnBasa_c::initializeState_Fly (its StateID's, sinit) */
static void eb3_initializeState_Fly(GM_CTX) {
    I2_FN(0x809AEE40u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_758C;
    NV_R(31, EB3_RO_D8B8);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809AEE70u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1420;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x809AEE88u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1540;
    BL(0x809AEE98u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 92);
    R(3) = R(30) + 1540;
    BL(0x809AEEA4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(30) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 1352;
        R(4) = EB3_DATA_75B8;
        BL(0x809AEEC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1756;
        R(4) = R(30) + 1692;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x809AEED8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 96);
        R(3) = R(30) + 1692;
        R(4) = R(30) + 1756;
        BL(0x809AEEE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 92);
        R(3) = R(30) + 1756;
        BL(0x809AEEF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(30);
    BL(0x809AEEFCu, hle_fn_3_B680);
    R(6) = rotl32(R(3), 2) & 0x3FCu;
    R(5) = R(31) + 40;
    LFS(3, R(31) + 96);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(4, R(5) + R(6));
    R(4) = R(31) + 48;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(6) = 16384;
    LFS(2, R(31) + 184);
    R(5) = 0x80430000u;
    LFS(1, R(31) + 196);
    R(4) = R(30) + AC_POS_X;
    LFS(0, R(31) + 200);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = sp + 16;
    STFS(R(30) + AC_SPEED_MAX_X, 4);
    STFS(R(30) + AC_MAX_FALL_SPEED, 3);
    st16(base, (R(30) + AC_ANGLE_X), R(6));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + 360, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 3);
    STFS(R(30) + 216, 3);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_ACCEL_F, 0);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x809AEF6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 497;
    R(6) = 0;
    BL(0x809AEF80u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809AEFA0: daEnBasa_c::finalizeState_Fly (its StateID's, sinit) */
static void eb3_finalizeState_Fly(GM_CTX) {
    return;
}

/* 0x809AEFB0: daEnBasa_c::executeState_Fly (its StateID's, sinit) */
static void eb3_executeState_Fly(GM_CTX) {
    I2_FN(0x809AEFB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1420);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1420;
    { ctx->lr = 0x809AEFE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1872);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(29) + 1692);
        R(3) = R(29) + 1692;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AF000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1816);
        R(3) = R(29) + 1816;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AF014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x809AF01Cu, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x809AF024u, hle_fn_8006CE70);
    R(3) = R(29);
    BL(0x809AF02Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    R(0) = R(3) - 1024;
    st16(base, (R(29) + AC_ANGLE_X), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(29) + AC_ANGLE_X), R(0));
    }
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    NV_R(31, 0x80AD0000u);
    LFS(0, R(29) + AC_SPEED_Y);
    LFS(1, F_0_D918);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = 2;
    BL(0x809AF070u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(29) + 1868);
    NV_R(30, R(3) & 0xFFu);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = (int8_t)R(0);
        BL(0x809AF088u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(3);
            R(3) = sp + 20;
            BL(0x809AF09Cu, hle_Actor_GetVec3WithValuesAdded);
            R(4) = R(29);
            R(3) = sp + 8;
            BL(0x809AF0A8u, hle_Actor_GetVec3WithValuesAdded);
            LFS(2, sp + 20);
            LFS(1, sp + 8);
            LFS(0, R(31) - 9960);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 3) & 0x1u;
            R(0) = cntlzw(R(0));
            NV_R(30, rotl32(R(0), 27) & 0xFFu);
        }
    }
    R(0) = gm_u8(R(29) + 840);
    if (CMPU(R(30), R(0)) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_ESCAPE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809AF0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809AF120: daEnBasa_c::initializeState_Escape (its StateID's, sinit) */
static void eb3_initializeState_Escape(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_1_D914);
    LFS(0, F_M0_015625);
    STFS(R(3) + AC_MAX_FALL_SPEED, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x809AF140: daEnBasa_c::finalizeState_Escape (its StateID's, sinit) */
static void eb3_finalizeState_Escape(GM_CTX) {
    return;
}

/* 0x809AF150: daEnBasa_c::executeState_Escape (its StateID's, sinit) */
static void eb3_executeState_Escape(GM_CTX) {
    I2_FN(0x809AF150u);
    NV_R(31, R(3));
    BL(0x809AF168u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x809AF170u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AF184u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809AF1A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dieFumi_Begin__5dEn_cFv (by use) */
static void eb3_setAnim_f1a0(GM_CTX) {
    I2_FN(0x809AF1A0u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_75C0;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x809AF1C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1420;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809AF1DCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1420;
    LFS(1, F_2_D944);
    R(4) = R(31) + 1540;
    BL(0x809AF1F0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1540;
    LFS(1, F_1_D914);
    BL(0x809AF200u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    BL(0x809AF208u, dieFumi_Begin__5dEn_cFv_800A1470);
    R(0) = 21;
    gm_set_u32(R(31) + 1864, R(0));
}

/* 0x809AF230: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_af230(GM_CTX) {
    return;
}

/* 0x809AF240: not read further (by use): calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; fields + 256, + 260, + 1113, + 1117, + 1420, + 1864 */
static void eb3_af240(GM_CTX) {
    I2_FN(0x809AF240u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1420);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1420;
    { ctx->lr = 0x809AF268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1864);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1864, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(3) + 768;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    }
    R(3) = R(31);
    BL(0x809AF28Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809AF294u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_D914);
    R(4) = R(31) + AC_POS_X;
    BL(0x809AF2A8u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(31) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1113);
        if (CMPS(R(0), 0) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = R(3) + 352;
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
            return;
        }
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) - 352;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        return;
    }
    R(0) = gm_u8(R(31) + 1113);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) + 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = R(3) - 4920;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x809AF320: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dieFall_Begin__5dEn_cFv; fields + 256, + 840, + 1113 (by use) */
static void eb3_setAnim_f320(GM_CTX) {
    I2_FN(0x809AF320u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_75C0;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809AF344u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1420;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809AF35Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1420;
    LFS(1, F_2_D944);
    R(4) = R(31) + 1540;
    BL(0x809AF370u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1540;
    LFS(1, F_1_D914);
    BL(0x809AF380u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    BL(0x809AF388u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) == 0) {
        R(0) = 16;
        gm_set_u32(R(31) + 1864, R(0));
    } else {
        R(3) = -16384;
        R(0) = 32;
        st16(base, (R(31) + AC_ANGLE_X), R(3));
        gm_set_u32(R(31) + 1864, R(0));
    }
}

/* 0x809AF3D0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_af3d0(GM_CTX) {
    return;
}

/* 0x809AF3E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; fields + 256, + 260, + 840, + 1113, + 1117, + 1420, + 1864 */
static void eb3_af3e0(GM_CTX) {
    I2_FN(0x809AF3E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1420);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1420;
    { ctx->lr = 0x809AF408u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1864);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1864, R(0));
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
    R(3) = R(31);
    BL(0x809AF44Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809AF454u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_D914);
    R(4) = R(31) + AC_POS_X;
    BL(0x809AF468u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(31) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1113);
        if (CMPS(R(0), 0) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = R(3) + 352;
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
            return;
        }
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) - 352;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        return;
    }
    R(0) = gm_u8(R(31) + 1113);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) + 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = R(3) - 4920;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x809AF4E0: not read further (by use): no calls; fields + 916 */
static void eb3_af4e0(GM_CTX) {
    I2_FN(0x809AF4E0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809AF510u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809AF528u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AF54Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EB3_SID_GROUPWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809AF564u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x809AF5A0: not read further (by use): no calls; fields + 96 */
static void eb3_af5a0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809AF5B0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d11anmTexPat_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv .. */
static void eb3_af5b0(GM_CTX) {
    I2_FN(0x809AF5B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x77Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809AF5F4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809AF608u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1816;
    R(4) = -1;
    BL(0x809AF614u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x6DCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809AF624u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1692;
    R(4) = -1;
    BL(0x809AF630u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1648;
    R(4) = -1;
    BL(0x809AF63Cu, hle___dt__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1600;
    R(4) = -1;
    BL(0x809AF648u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x604u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809AF658u, hle___dt__Q23m3d6fanm_cFv);
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x5CCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809AF668u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1420;
    R(4) = -1;
    BL(0x809AF674u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1356;
    R(4) = -1;
    BL(0x809AF680u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809AF68Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809AF698u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809AF6A8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809AF6D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb3_sinit(GM_CTX) {
    I2_FN(0x809AF6D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, EB3_PROFILE);
    R(3) = R(29) + 808;
    NV_R(26, gm_u32(R(29) + 808));
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EB3_BSS_1BA8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1060;
    R(10) = gm_u32(R(29) + 820);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x809AF754u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 248));
    NV_R(31, EB3_DATA_7A58);
    R(12) = gm_u32(sp + 252);
    NV_R(30, 0x809B0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(30) - 912;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809AF7BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 844;
    R(6) = R(29) + 856;
    R(5) = R(29) + 868;
    NV_R(26, gm_u32(R(29) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1088;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 868);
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
    BL(0x809AF81Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 912;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809AF878u, __register_global_object_809A2E40);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(26, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1120;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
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
    BL(0x809AF8D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 912;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809AF934u, __register_global_object_809A2E40);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(26, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1144;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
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
    BL(0x809AF994u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 912;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809AF9F0u, __register_global_object_809A2E40);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(26, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1172;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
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
    BL(0x809AFA50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 912;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809AFAACu, __register_global_object_809A2E40);
    R(5) = R(29) + 988;
    R(4) = R(29) + 1000;
    R(3) = R(29) + 1012;
    R(11) = gm_u32(R(29) + 988);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1204);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1000);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1012);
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
    BL(0x809AFB08u, hle_fn_3_CF70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x809AFB18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EB3_DATA_7A24);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809B0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 816;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809AFB84u, __register_global_object_809A2E40);
    R(5) = R(29) + 1024;
    R(4) = R(29) + 1036;
    R(3) = R(29) + 1048;
    R(11) = gm_u32(R(29) + 1024);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1232);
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
    BL(0x809AFBE0u, hle_fn_3_CF60);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x809AFBF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 816;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 384;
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
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809AFC50u, __register_global_object_809A2E40);
    R(11) = sp + 288;
}

/* 0x809AFD30: not read further (by use): no calls */
static void eb3_afd30(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809AFD40: not read further (by use): no calls */
static void eb3_afd40(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x809B0030: the profile's build (EN_BEANS_KURIBO): new daEnBeansKuribo_c, its constructor inlined */
static void ebk_build(GM_CTX) {
    I2_FN(0x809B0030u);
    R(3) = 1560;
    BL(0x809B0050u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B0060u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EBK_DATA_7AE8;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809B0074u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809B0084u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809B0090u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EBK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x809B00B8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1468, R(3));
        gm_set_u32(R(30) + 1508, R(31));
    }
    R(3) = R(30);
}

/* 0x809B00F0: not read further (by use): calls ebk_b0ab0, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 1552 */
static void ebk_b00f0(GM_CTX) {
    I2_FN(0x809B00F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBK_RO_D998);
    NV_R(30, R(3));
    BL(0x809B0114u, hle_fn_3_DCE0);
    R(3) = 0x80AD0000u;
    R(4) = R(30);
    LFS(0, F_1_7A9C);
    R(3) = R(30) + 492;
    STFS(R(30) + AC_SCALE_X, 0);
    R(5) = R(31) + 24;
    R(7) = R(31) + 36;
    R(6) = 0;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809B0140u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 48;
    BL(0x809B0150u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809B0158u, hle_ActivePhysics_AddToList);
    LFS(0, R(31) + 96);
    R(3) = 0x10000u;
    LFS(2, R(31) + 88);
    R(5) = R(3) - 1;
    LFS(3, R(31) + 84);
    R(3) = 1;
    LFS(1, R(31) + 92);
    R(6) = -1;
    R(0) = 2;
    gm_set_u32(R(30) + 1304, R(3));
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    gm_set_u8(R(30) + 1556, (uint8_t)R(6));
    st16(base, (R(30) + 1552), R(5));
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + AC_ACCEL_Y, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    STFS(R(30) + 252, 0);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 0);
    BL(0x809B01B4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = R(31) + 8;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(2, R(5) + 4);
    R(4) = D_8042C1A4;
    LFS(3, R(31) + 8);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    LFS(0, R(5) + 12);
    R(4) = EBK_SID_WALK;
    LFS(1, R(5) + 8);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B020Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B0230: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi; fields + 916 */
static void ebk_b0230(GM_CTX) {
    I2_FN(0x809B0230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B0258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(0, F_1_7A9C);
    R(4) = 0;
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x809B0278u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B0290: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void ebk_calcModel_290(GM_CTX) {
    I2_FN(0x809B0290u);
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
    BL(0x809B02E4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809B02F8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809B030Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809B0320u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809B0334u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809B0340u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809B0364u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809B0370u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B0384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809B03A0: not read further (by use): calls fn_80076FB0; fields + 1552 */
static void ebk_b03a0(GM_CTX) {
    I2_FN(0x809B03A0u);
    R(4) = ld16(base, (R(3) + 1552));
    if (CMPU(R(4), 0xFFFFu) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25152);
        BL(0x809B03C4u, fn_80076FB0);
    }
    R(3) = 1;
}

/* 0x809B03E0: not read further (by use): calls usedForDeterminingStatePress_or_playerCollision, ebk_b09a0; fields + 96 */
static void ebk_b03e0(GM_CTX) {
    I2_FN(0x809B03E0u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809B040Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 2) == 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(4) = gm_u32(R(30) + 4);
            R(12) = gm_u32(R(12) + 592);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B0434u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29);
        R(4) = R(31);
        BL(0x809B0440u, hle_fn_3_DBD0);
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B0458u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(29) + 1556, (uint8_t)R(0));
        R(3) = R(29);
        R(4) = EBK_SID_AROUND;
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B047Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B04A0: not read further (by use): calls usedForDeterminingStatePress_or_playerCollision, fn_800A0FB0; fields + 96 */
static void ebk_b04a0(GM_CTX) {
    I2_FN(0x809B04A0u);
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809B04C4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x809B04D8u, fn_800A0FB0);
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B04F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(30) + 1556, (uint8_t)R(0));
        R(3) = R(30);
        R(4) = EBK_SID_AROUND;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B0514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B0530: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_530(GM_CTX) {
    I2_FN(0x809B0530u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B0558u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 504;
    R(6) = 0;
    BL(0x809B056Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B0580: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_580(GM_CTX) {
    I2_FN(0x809B0580u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B05A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 505;
    R(6) = 0;
    BL(0x809B05BCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B05D0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_5d0(GM_CTX) {
    I2_FN(0x809B05D0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B05F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 506;
    R(6) = 0;
    BL(0x809B060Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B0620: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_620(GM_CTX) {
    I2_FN(0x809B0620u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B0648u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 506;
    R(6) = 0;
    BL(0x809B065Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B0670: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_670(GM_CTX) {
    I2_FN(0x809B0670u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B0698u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 506;
    R(6) = 0;
    BL(0x809B06ACu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B06C0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebk_playSound_6c0(GM_CTX) {
    I2_FN(0x809B06C0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x809B06E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 506;
    R(6) = 0;
    BL(0x809B06FCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809B0710: not read further (by use): calls collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics; fields + 916 */
static void ebk_b0710(GM_CTX) {
    I2_FN(0x809B0710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B0748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBK_SID_AROUND;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B0760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x809B0780u, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B07A0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, ebk_b0820 (by use) */
static void ebk_playSound_7a0(GM_CTX) {
    I2_FN(0x809B07A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x809B07D4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 507;
    R(6) = 0;
    BL(0x809B07E8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(4) = gm_u32(R(30) + 4);
    R(3) = R(29);
    BL(0x809B07F4u, hle_fn_3_DA50);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B0820: not read further (by use): no calls; fields + 96, + 172 */
static void ebk_b0820(GM_CTX) {
    LFS(1, R(4) + 172);
    LFS(0, R(3) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80AD0000u;
        LFS(0, F_3);
        STFS(R(3) + 232, 0);
    } else {
        R(4) = 0x80AD0000u;
        LFS(0, F_M3);
        STFS(R(3) + 232, 0);
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80358044;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809B0870: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 172, + 176, + 180, + 840 */
static void ebk_b0870(GM_CTX) {
    I2_FN(0x809B0870u);
    gptr sp = gm_frame_sp;
    R(7) = EBK_RO_D998;
    LFS(1, R(7) + 124);
    R(5) = R(7) + 112;
    R(4) = sp + 32;
    LFS(3, R(7) + 120);
    R(0) = gm_u8(R(3) + 840);
    LFS(5, R(3) + AC_POS_Z);
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(0) = 0;
    LFS(0, R(5) + R(6));
    FS(3, F(4) - F(3));
    gm_set_u32(sp + 40, R(0));
    R(5) = 1;
    FS(2, F(2) + F(0));
    LFS(0, R(7) + 96);
    gm_set_u32(sp + 36, R(0));
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 44, R(0));
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 3);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 2);
    STFS(sp + 40, 3);
    STFS(sp + 44, 5);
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
    BL(0x809B0958u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809B0974u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809B0990: not read further (by use): calls setCurrentFrame__Q23m3d6fanm_cFf */
static void ebk_b0990(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1412;
    LFS(1, F_0_D99C);
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base); return;
}

/* 0x809B09A0: not read further (by use): calls removeFromList__13ActivePhysicsFv; fields + 840 */
static void ebk_b09a0(GM_CTX) {
    I2_FN(0x809B09A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    NV_R(30, 0x80AD0000u);
    { uint32_t ea_ = R(30) - 9704; R(11) = ld32(base, ea_); R(30) = ea_; }
    R(5) = gm_u32(R(30) + 28);
    R(12) = gm_u32(R(4) + 96);
    NV_R(29, gm_u8(R(31) + 840));
    R(4) = D_8042C1B0;
    gm_set_u32(sp + 36, R(5));
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(10) = gm_u32(R(30) + 4);
    R(9) = gm_u32(R(30) + 8);
    R(8) = gm_u32(R(30) + 12);
    R(7) = gm_u32(R(30) + 16);
    R(6) = gm_u32(R(30) + 20);
    R(5) = gm_u32(R(30) + 24);
    gm_set_u32(sp + 8, R(11));
    LFS(0, R(4) + R(0));
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    STFS(sp + 8, 0);
    gm_set_u8(sp + 36, (uint8_t)R(29));
    ctx->ctr = R(12);
    { ctx->lr = 0x809B0A30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(3) + 0);
    R(7) = 1;
    LFS(2, sp + 12);
    R(0) = R(29) & 0xFFu;
    LFS(3, sp + 8);
    R(3) = R(31) + 328;
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(6) = gm_u32(sp + 24);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    gm_set_u8(sp + 37, (uint8_t)R(8));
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
    BL(0x809B0A8Cu, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x809B0AB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ebk_createModel_ab0(GM_CTX) {
    I2_FN(0x809B0AB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EBK_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B0AF0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 40;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 64;
    R(3) = R(3) + 4;
    BL(0x809B0B08u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 64;
    BL(0x809B0B18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809B0B3Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809B0B44u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 76;
    BL(0x809B0B50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809B0B74u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809B0B8Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_DA38);
    R(4) = R(29) + 1412;
    BL(0x809B0BA0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1316;
    BL(0x809B0BA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809B0BD0: not read further (by use): no calls */
static void ebk_b0bd0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809B0BE0: not read further (by use): calls fn_8005E530, fn_8005E540, fn_8005E550, fn_8005E560, fn_8005E590, fn_8005E570; fields + 1532, + 1536, + 1540, + 1544 */
static void ebk_b0be0(GM_CTX) {
    I2_FN(0x809B0BE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBK_PROFILE);
    NV_R(28, R(4));
    R(5) = gm_u32(R(3) + 1544);
    if (CMPS(R(5), 0) != 0) {
        R(0) = R(5) - 1;
        gm_set_u32(R(3) + 1544, R(0));
    }
    R(3) = R(4) + 3748;
    NV_R(29, 0);
    BL(0x809B0C2Cu, fn_8005E530);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x8u);
    }
    R(3) = R(28) + 3748;
    BL(0x809B0C40u, fn_8005E540);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x4u);
    }
    R(3) = R(28) + 3748;
    BL(0x809B0C54u, fn_8005E550);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x2u);
    }
    R(3) = R(28) + 3748;
    BL(0x809B0C68u, fn_8005E560);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x1u);
    }
    R(3) = R(28) + 3748;
    BL(0x809B0C7Cu, fn_8005E590);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x10u);
    }
    R(3) = R(28) + 3748;
    BL(0x809B0C90u, fn_8005E570);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x20u);
    }
    R(0) = gm_u32(R(31) + 1544);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 1528, R(0));
        R(3) = 0;
        gm_set_u32(R(31) + 1532, R(0));
        gm_set_u32(R(31) + 1540, R(0));
        gm_set_u32(R(31) + 1536, R(0));
        gm_set_u32(R(31) + 1544, R(0));
        return;
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u32(R(31) + 1536);
        R(5) = 0;
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(30) + 28);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            gm_set_u32(R(31) + 1544, R(0));
        }
        R(0) = R(29) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 1532);
            R(3) = 0x80AD0000u;
            gm_set_u32(R(31) + 1528, R(29));
            R(4) = R(4) + 1;
            LFS(1, F_1_DA38);
            gm_set_u32(R(31) + 1532, R(4));
            LFS(0, R(30) + 36);
            FS(0, F(1) + F(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(4), R(0)) >= 0) {
                R(5) = 1;
            }
        }
        R(0) = gm_u32(R(31) + 1536);
        R(0) = R(29) & R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 1540);
            R(3) = 0x80AD0000u;
            gm_set_u32(R(31) + 1536, R(29));
            R(4) = R(4) + 1;
            LFS(1, F_1_DA38);
            gm_set_u32(R(31) + 1540, R(4));
            LFS(0, R(30) + 32);
            FS(0, F(1) + F(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(4), R(0)) >= 0) {
                R(5) = 1;
            }
        }
        if (CMPS(R(5), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1532, R(0));
            R(3) = 1;
            gm_set_u32(R(31) + 1528, R(0));
            gm_set_u32(R(31) + 1540, R(0));
            gm_set_u32(R(31) + 1536, R(0));
            gm_set_u32(R(31) + 1544, R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x809B0DD0: not read further (by use): calls checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf */
static void ebk_b0dd0(GM_CTX) {
    I2_FN(0x809B0DD0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x809B0DF4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        NV_R(31, 1);
        LFS(0, F_0_D9F8);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809B0E18u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
}

/* 0x809B0E40: not read further (by use): calls fn_800D8B00; fields + 1556 */
static void ebk_b0e40(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 1556);
    R(3) = gm_u32(QUAKE_P);
    R(5) = 7;
    R(6) = 2;
    R(4) = (int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    fn_800D8B00(ctx, base); return;
}

/* 0x809B0E70: daEnBeansKuribo_c::initializeState_Walk (its StateID's, sinit) */
static void ebk_initializeState_Walk(GM_CTX) {
    I2_FN(0x809B0E70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        LFS(0, F_0_4);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(3) + 232, 0);
    } else {
        R(4) = 0x80AD0000u;
        LFS(0, F_0_4);
        STFS(R(3) + 232, 0);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1412;
    LFS(1, F_1_DA38);
    BL(0x809B0EC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u32(R(31) + 1520, R(0));
    gm_set_u32(R(31) + 1548, R(0));
    st16(base, (R(31) + 1280), R(0));
}

/* 0x809B0EF0: daEnBeansKuribo_c::finalizeState_Walk (its StateID's, sinit) */
static void ebk_finalizeState_Walk(GM_CTX) {
    return;
}

/* 0x809B0F00: daEnBeansKuribo_c::executeState_Walk (its StateID's, sinit) */
static void ebk_executeState_Walk(GM_CTX) {
    I2_FN(0x809B0F00u);
    NV_R(31, R(3));
    BL(0x809B0F18u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B0F20u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809B0F28u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1548);
        R(3) = 0x80AD0000u;
        LFS(0, F_0_D9F8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = R(31) + AC_POS_X;
            BL(0x809B0F54u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = gm_u8(R(31) + 840);
            R(4) = 0;
            gm_set_u32(R(31) + 1548, R(4));
            if (CMPS(R(0), R(3)) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBK_SID_TURN;
                ctx->ctr = R(12);
                { ctx->lr = 0x809B0F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + 1117);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u32(R(31) + 1520);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 1520, R(0));
                if (CMPS(R(0), 3) >= 0) {
                    R(3) = 0x80AD0000u;
                    R(4) = 0;
                    LFS(0, F_2_5);
                    R(3) = 60;
                    R(0) = 1;
                    STFS(R(31) + AC_SPEED_Y, 0);
                    gm_set_u32(R(31) + 1520, R(4));
                    st16(base, (R(31) + 1280), R(3));
                    gm_set_u32(R(31) + 1548, R(0));
                } else {
                    R(3) = 0x80AD0000u;
                    LFS(0, F_1_5_7AA4);
                    STFS(R(31) + AC_SPEED_Y, 0);
                }
            }
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809B0FF4u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBK_SID_TURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B1018u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x809B1020u, hle_fn_3_DE00);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_0_4_DA3C);
    R(4) = R(31) + AC_POS_X;
    BL(0x809B1034u, hle_DoStuffAndMarkDead);
}

/* 0x809B1050: daEnBeansKuribo_c::initializeState_Turn (its StateID's, sinit) */
static void ebk_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_D9F8);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x809B1080: daEnBeansKuribo_c::finalizeState_Turn (its StateID's, sinit) */
static void ebk_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x809B1090: daEnBeansKuribo_c::executeState_Turn (its StateID's, sinit) */
static void ebk_executeState_Turn(GM_CTX) {
    I2_FN(0x809B1090u);
    NV_R(31, R(3));
    BL(0x809B10A8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B10B0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x809B10B8u, hle_fn_3_E000);
    R(3) = R(31);
    R(4) = D_8042C1A4;
    R(5) = D_8042C1A8;
    BL(0x809B10D0u, hle_fn_80097B30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBK_SID_WALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B10F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x809B10FCu, hle_fn_3_DE00);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_0_4_DA3C);
    R(4) = R(31) + AC_POS_X;
    BL(0x809B1110u, hle_DoStuffAndMarkDead);
}

/* 0x809B1130: daEnBeansKuribo_c::initializeState_Around (its StateID's, sinit) */
static void ebk_initializeState_Around(GM_CTX) {
    I2_FN(0x809B1130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x809B114Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = gm_u8(R(31) + 1556);
    R(3) = (int8_t)R(3);
    BL(0x809B1158u, hle_getPlayer__9daPyMng_cFi);
    LFS(2, R(3) + 176);
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(3) + 180);
    FS(3, F(2) - F(0));
    LFS(0, R(3) + 172);
    STFS(sp + 20, 0);
    FU(0) = FU(3) & ~0x8000000000000000ull;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    F(0) = frsp(F(0));
    STFS(R(31) + 1512, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 960);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B1194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    LFS(3, R(3) + 8);
    LFS(1, R(3) + 4);
    LFS(0, F_4_D9F0);
    LFS(4, R(3) + 0);
    FS(2, F(1) - F(0));
    LFS(1, sp + 24);
    LFS(0, R(31) + 1512);
    STFS(sp + 8, 4);
    FS(1, F(2) - F(1));
    STFS(sp + 16, 3);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    STFS(sp + 12, 2);
    F(1) = frsp(F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        STFS(R(31) + 1512, 1);
    }
    R(0) = gm_u8(R(31) + 1556);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25152);
    R(4) = gm_u32(R(31) + 0);
    R(5) = (int8_t)R(0);
    BL(0x809B11F4u, fn_80076D70);
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_0_15);
    st16(base, (R(31) + 1552), R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 1557, (uint8_t)R(0));
    STFS(R(31) + 1516, 0);
    st16(base, (R(31) + 1554), R(0));
    gm_set_u32(R(31) + 1524, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    gm_set_u32(R(31) + 1532, R(0));
    gm_set_u32(R(31) + 1536, R(0));
    gm_set_u32(R(31) + 1540, R(0));
    gm_set_u32(R(31) + 1544, R(0));
    BL(0x809B1230u, hle_fn_3_E070);
}

/* 0x809B1250: daEnBeansKuribo_c::finalizeState_Around (its StateID's, sinit) */
static void ebk_finalizeState_Around(GM_CTX) {
    return;
}

/* 0x809B1260: daEnBeansKuribo_c::executeState_Around (its StateID's, sinit) */
static void ebk_executeState_Around(GM_CTX) {
    I2_FN(0x809B1260u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 1556);
    NV_R(29, EBK_RO_D998);
    R(3) = (int8_t)R(3);
    BL(0x809B128Cu, hle_getPlayer__9daPyMng_cFi);
    LFS(1, R(30) + 1512);
    NV_R(31, R(3));
    LFS(0, R(30) + 1516);
    LFS(2, R(3) + 180);
    LFS(3, R(3) + 176);
    FS(0, F(1) + F(0));
    LFS(1, R(3) + 172);
    STFS(sp + 56, 1);
    STFS(R(30) + 1512, 0);
    R(12) = gm_u32(R(3) + 96);
    STFS(sp + 60, 3);
    R(12) = gm_u32(R(12) + 960);
    STFS(sp + 64, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B12C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(3) + 4);
    LFS(0, R(29) + 88);
    LFS(3, R(3) + 8);
    FS(2, F(1) - F(0));
    LFS(1, sp + 60);
    LFS(4, R(3) + 0);
    LFS(0, R(30) + 1512);
    FS(1, F(2) - F(1));
    STFS(sp + 32, 4);
    STFS(sp + 40, 3);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    STFS(sp + 36, 2);
    F(1) = frsp(F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        LFS(0, R(30) + 1516);
        R(0) = gm_u8(R(30) + 1557);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + 1512, 1);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 1557, (uint8_t)R(0));
        STFS(R(30) + 1516, 0);
    } else {
        LFS(1, R(29) + 96);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(30) + 1516);
            R(0) = gm_u8(R(30) + 1557);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(30) + 1512, 1);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 1557, (uint8_t)R(0));
            STFS(R(30) + 1516, 0);
        }
    }
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(5) = sp + 10;
    R(4) = (int16_t)ld16(base, (R(30) + 1554));
    R(0) = R(3) + 1024;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(0) = R(4) + 1024;
    LFS(1, sp + 60);
    LFS(0, R(30) + 1512);
    st16(base, (R(30) + 1554), R(0));
    FS(1, F(1) + F(0));
    LFS(2, sp + 56);
    LFS(0, sp + 64);
    st16(base, sp + 10, R(0));
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(29) + 172);
    FS(1, F(0) * F(1));
    BL(0x809B13A0u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 176);
    R(3) = sp + 8;
    LFS(0, sp + 44);
    FS(1, F(2) * F(1));
    R(0) = (int16_t)ld16(base, (R(30) + 1554));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(29) + 172);
    FS(1, F(0) * F(1));
    BL(0x809B13D0u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 176);
    R(3) = R(31);
    LFS(0, sp + 48);
    NV_R(27, 1);
    FS(2, F(2) * F(1));
    LFS(1, sp + 52);
    STFS(R(30) + AC_POS_Y, 0);
    FS(0, F(1) + F(2));
    STFS(R(30) + AC_POS_Z, 0);
    BL(0x809B13F8u, hle_fn_80057CC0);
    R(0) = R(3) - 4;
    NV_R(26, R(3));
    if (CMPU(R(0), 0x4u) <= 0) {
        NV_R(27, 2);
    } else {
        if (CMPS(R(3), 8) > 0) {
            NV_R(27, 3);
        }
    }
    R(3) = R(31);
    BL(0x809B1424u, fn_80057C40);
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(R(30) + 0));
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 24;
    R(4) = R(30) + AC_POS_X;
    BL(0x809B143Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = R(29);
    R(6) = sp + 24;
    R(4) = 508;
    R(7) = 0;
    BL(0x809B1454u, fn_80198660);
    R(3) = R(31);
    NV_R(28, 0);
    R(4) = 4;
    BL(0x809B1464u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(28, 3);
    }
    R(3) = R(31);
    BL(0x809B1478u, hle_fn_8013AAA0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 43;
        BL(0x809B1488u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
        }
    }
    R(3) = R(31);
    R(4) = 29;
    BL(0x809B14A0u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(28, 1);
    }
    R(3) = R(31) + 3748;
    BL(0x809B14B4u, hle_fn_8005E780);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_29 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x809B14C8u, hle_fn_3_DE10);
        if (CMPS(R(3), 0) == 0) {
            skip_29 = 1;
        }
    }
    if (!skip_29) {
        R(0) = gm_u8(R(30) + 1556);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25152);
        R(5) = R(26);
        R(4) = gm_u32(R(30) + 0);
        R(7) = (int8_t)R(0);
        R(6) = ld16(base, (R(30) + 1552));
        BL(0x809B14F0u, fn_80076DC0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
            skip_29 = 1;
        }
        if (!skip_29) {
            R(3) = gm_u32(R(30) + 1524);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 1524, R(0));
            if (CMPS(R(0), R(27)) >= 0) {
                NV_R(28, 1);
            }
        }
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B152Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        NV_R(28, 2);
    }
    if (CMPS(R(28), 0) != 0) {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, sp + 44);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x809B1574u, hle_fn_3_DBD0);
        if (CMPS(R(28), 2) == 0) {
            R(3) = R(31);
            BL(0x809B1584u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
            R(4) = R(3);
            R(3) = R(30) + 1296;
            BL(0x809B1590u, getComboScore__10dEnCombo_cFi_8009F710);
            R(6) = gm_u8(R(30) + 1556);
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(8) = 0x80430000u;
            R(5) = R(3);
            R(3) = gm_u32(SCOREMNG_P);
            R(4) = R(30);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            R(6) = (int8_t)R(6);
            BL(0x809B15BCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x809B15D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = sp + 16;
        R(4) = 506;
        R(6) = 0;
        BL(0x809B15E4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(4) = ld16(base, (R(30) + 1552));
        if (CMPU(R(4), 0xFFFFu) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25152);
            BL(0x809B15FCu, fn_80076FB0);
        }
        R(3) = 0x10000u;
        R(0) = R(3) - 1;
        st16(base, (R(30) + 1552), R(0));
    }
    R(3) = R(30);
    BL(0x809B1610u, hle_fn_3_DE00);
    R(11) = sp + 96;
}

/* 0x809B1630: a tail call to dieFall_Begin__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_b1630(GM_CTX) {
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x809B1640: a tail call to dieFumi_End__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_b1640(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809B1650: not read further (by use): calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; fields + 256, + 258, + 840, + 1113, + 1117 */
static void ebk_b1650(GM_CTX) {
    I2_FN(0x809B1650u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(6) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(6)) == 0) {
        R(5) = 0x80430000u;
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(5) = (int16_t)ld16(base, (R(5) - 15652));
        R(4) = EBK_RO_DA4C;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (int16_t)R(0);
    } else {
        R(5) = 0x80430000u;
        R(5) = (int16_t)ld16(base, (R(5) - 15652));
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(4) = EBK_RO_DA4C;
        R(6) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = (uint32_t)-(int32_t)R(5);
        R(5) = (int16_t)R(0);
    }
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(5) = 0x80AD0000u;
        { uint32_t ea_ = (R(5) - 9648); FU(2) = ld64(base, ea_); }
        R(4) = 0x80430000u;
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_0_5_C1C4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 20);
    }
    R(4) = (int16_t)ld16(base, (R(3) + 256));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    R(4) = R(4) + R(5);
    st16(base, (R(3) + 256), R(4));
    R(0) = R(0) + R(6);
    st16(base, (R(3) + 258), R(0));
    R(3) = R(31);
    BL(0x809B171Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B1724u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_0_4_DA3C);
    R(4) = R(31) + AC_POS_X;
    BL(0x809B1738u, hle_DoStuffAndMarkDead);
}

/* 0x809B1750: not read further (by use): no calls; fields + 96 */
static void ebk_b1750(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 612);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809B1760: not read further (by use): calls __dt__Q23m3d11anmTexPat_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void ebk_b1760(GM_CTX) {
    I2_FN(0x809B1760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1468;
        BL(0x809B1790u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B17A0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809B17ACu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809B17B8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809B17C4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809B17D4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809B17F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebk_sinit(GM_CTX) {
    I2_FN(0x809B17F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, EBK_PROFILE);
    R(3) = R(29) + 752;
    NV_R(27, gm_u32(R(29) + 752));
    R(6) = R(29) + 764;
    R(5) = R(29) + 776;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EBK_BSS_1D68);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 896;
    R(10) = gm_u32(R(29) + 764);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 776);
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
    BL(0x809B1874u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, EBK_DATA_7ECC);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x809B0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 6992;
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
    BL(0x809B18DCu, __register_global_object_809A2E40);
    R(3) = R(29) + 788;
    R(6) = R(29) + 800;
    R(5) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 788));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 928;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 800);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 812);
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
    BL(0x809B193Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 6992;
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
    BL(0x809B1998u, __register_global_object_809A2E40);
    R(3) = R(29) + 824;
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 824));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 836);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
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
    BL(0x809B19F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 6992;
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
    BL(0x809B1A54u, __register_global_object_809A2E40);
    R(5) = R(29) + 860;
    R(4) = R(29) + 872;
    R(3) = R(29) + 884;
    R(11) = gm_u32(R(29) + 860);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 996);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 872);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 884);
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
    BL(0x809B1AB0u, hle_fn_3_EE40);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x809B1AC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBK_DATA_7E98;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809B1BB0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x809B1B2Cu, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x809B1C10: not read further (by use): no calls */
static void ebk_b1c10(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e1_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en01) */
GM_HLE_INT (fn_3_190, A(0), EA_SIZE) { ea_build(GM_PASS); }
GM_HLE_INT (fn_3_270, A(0), EA_SIZE) { ea_a3040(GM_PASS); }
GM_HLE_INT (fn_3_2D0, A(0), EA_SIZE) { ea_a30a0(GM_PASS); }
GM_HLE_INT (fn_3_500, A(0), EA_SIZE) { ea_a32d0(GM_PASS); }
GM_HLE_INT (fn_3_5A0, A(0), EA_SIZE) { ea_a3370(GM_PASS); }
GM_HLE_INT (fn_3_5D0, A(0), EA_SIZE) { ea_a33a0(GM_PASS); }
GM_HLE_VOID(fn_3_620, A(0), EA_SIZE) { ea_a33f0(GM_PASS); }
GM_HLE_VOID(fn_3_6D0, A(0), EA_SIZE) { ea_a34a0(GM_PASS); }
GM_HLE_INT (ptrToWhichPlayer__9daEnemy_cFv, A(0), EA_SIZE) { ea_ptrToWhichPlayer__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(fn_3_790, A(0), EA_SIZE) { ea_a3560(GM_PASS); }
GM_HLE_INT (fn_3_840, A(0), EA_SIZE) { ea_a3610(GM_PASS); }
GM_HLE_VOID(fn_3_850, A(0), EA_SIZE) { ea_calcModel_3620(GM_PASS); }
GM_HLE_VOID(fn_3_9A0, A(0), EA_SIZE) { ea_a3770(GM_PASS); }
GM_HLE_VOID(fn_3_9C0, A(0), EA_SIZE) { ea_a3790(GM_PASS); }
GM_HLE_VOID(fn_3_9E0, A(0), EA_SIZE) { ea_a37b0(GM_PASS); }
GM_HLE_VOID(fn_3_A00, A(0), EA_SIZE) { ea_a37d0(GM_PASS); }
GM_HLE_VOID(fn_3_A90, A(0), EA_SIZE) { ea_a3860(GM_PASS); }
GM_HLE_VOID(fn_3_B20, A(0), EA_SIZE) { ea_a38f0(GM_PASS); }
GM_HLE_VOID(fn_3_BA0, A(0), EA_SIZE) { ea_a3970(GM_PASS); }
GM_HLE_VOID(fn_3_C10, A(0), EA_SIZE) { ea_a39e0(GM_PASS); }
GM_HLE_VOID(fn_3_DC0, A(0), EA_SIZE) { ea_createModel_3b90(GM_PASS); }
GM_HLE_INT (fn_3_F50, A(0), EA_SIZE) { ea_a3d20(GM_PASS); }
GM_HLE_VOID(fn_3_1030, A(0), EA_SIZE) { ea_a3e00(GM_PASS); }
GM_HLE_VOID(fn_3_1200, A(0), EA_SIZE) { ea_a3fd0(GM_PASS); }
GM_HLE_VOID(fn_3_1360, A(0), EA_SIZE) { ea_a4130(GM_PASS); }
GM_HLE_VOID(fn_3_14C0, A(0), EA_SIZE) { ea_a4290(GM_PASS); }
GM_HLE_VOID(fn_3_1510, A(0), EA_SIZE) { ea_setAnim_42e0(GM_PASS); }
GM_HLE_INT (fn_3_15A0, A(0), EA_SIZE) { ea_a4370(GM_PASS); }
GM_HLE_VOID(fn_3_1610, A(0), EA_SIZE) { ea_a43e0(GM_PASS); }
GM_HLE_VOID(fn_3_1660, A(0), EA_SIZE) { ea_noop_a4430(GM_PASS); }
GM_HLE_VOID(fn_3_1670, A(0), EA_SIZE) { ea_a4440(GM_PASS); }
GM_HLE_VOID(fn_3_1740, A(0), EA_SIZE) { ea_a4510(GM_PASS); }
GM_HLE_INT (fn_3_1810, A(0), EA_SIZE) { ea_a45e0(GM_PASS); }
GM_HLE_VOID(fn_3_18D0, A(0), EA_SIZE) { ea_initializeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_1950, A(0), EA_SIZE) { ea_finalizeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_1960, A(0), EA_SIZE) { ea_executeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_1980, A(0), EA_SIZE) { ea_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_1990, A(0), EA_SIZE) { ea_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_19A0, A(0), EA_SIZE) { ea_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_1C40, A(0), EA_SIZE) { ea_initializeState_VibrationMove(GM_PASS); }
GM_HLE_VOID(fn_3_1C50, A(0), EA_SIZE) { ea_finalizeState_VibrationMove(GM_PASS); }
GM_HLE_VOID(fn_3_1C60, A(0), EA_SIZE) { ea_executeState_VibrationMove(GM_PASS); }
GM_HLE_VOID(fn_3_1CB0, A(0), EA_SIZE) { ea_initializeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_1CE0, A(0), EA_SIZE) { ea_finalizeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_1CF0, A(0), EA_SIZE) { ea_executeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_1D28, A(0), EA_SIZE) { ea_noop_a4af8(GM_PASS); }
GM_HLE_VOID(fn_3_1D30, A(0), EA_SIZE) { ea_initializeState_CloseBefore(GM_PASS); }
GM_HLE_VOID(fn_3_1D40, A(0), EA_SIZE) { ea_finalizeState_CloseBefore(GM_PASS); }
GM_HLE_VOID(fn_3_1D50, A(0), EA_SIZE) { ea_executeState_CloseBefore(GM_PASS); }
GM_HLE_VOID(fn_3_1DC0, A(0), EA_SIZE) { ea_initializeState_Close(GM_PASS); }
GM_HLE_VOID(fn_3_1E40, A(0), EA_SIZE) { ea_finalizeState_Close(GM_PASS); }
GM_HLE_VOID(fn_3_1E50, A(0), EA_SIZE) { ea_executeState_Close(GM_PASS); }
GM_HLE_VOID(fn_3_1FF0, A(0), EA_SIZE) { ea_initializeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_2050, A(0), EA_SIZE) { ea_finalizeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_2060, A(0), EA_SIZE) { ea_executeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_2120, A(0), EA_SIZE) { ea_initializeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_21D0, A(0), EA_SIZE) { ea_finalizeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_21E0, A(0), EA_SIZE) { ea_executeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_2440, A(0), EA_SIZE) { ea_initializeState_AngleDown(GM_PASS); }
GM_HLE_VOID(fn_3_2500, A(0), EA_SIZE) { ea_finalizeState_AngleDown(GM_PASS); }
GM_HLE_VOID(fn_3_2510, A(0), EA_SIZE) { ea_executeState_AngleDown(GM_PASS); }
GM_HLE_VOID(fn_3_2650, A(0), EA_SIZE) { ea_initializeState_AngleFallDown(GM_PASS); }
GM_HLE_VOID(fn_3_2660, A(0), EA_SIZE) { ea_finalizeState_AngleFallDown(GM_PASS); }
GM_HLE_VOID(fn_3_2670, A(0), EA_SIZE) { ea_executeState_AngleFallDown(GM_PASS); }
GM_HLE_VOID(_vf5C__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf5C__9daEnemy_cFv(GM_PASS); }
GM_HLE_INT (_vf58__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf58__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(_vfB8__9daEnemy_cFv, A(0), EA_SIZE) { ea__vfB8__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(_vf7C__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf7C__9daEnemy_cFv(GM_PASS); }
GM_HLE_INT (_vf74__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf74__9daEnemy_cFv(GM_PASS); }
GM_HLE_INT (_vf68__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf68__9daEnemy_cFv(GM_PASS); }
GM_HLE_INT (_vf244__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf244__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(_vf240__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf240__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(_vf23C__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf23C__9daEnemy_cFv(GM_PASS); }
GM_HLE_VOID(_vf228__9daEnemy_cFv, A(0), EA_SIZE) { ea__vf228__9daEnemy_cFv(GM_PASS); }
GM_HLE_INT (fn_3_27A0, A(0), EA_SIZE) { ea_a5570(GM_PASS); }
GM_HLE_INT (fn_3_27B0, A(0), EA_SIZE) { ea_a5580(GM_PASS); }
GM_HLE_VOID(fn_3_2880, A(0), EA_SIZE) { ea_sinit(GM_PASS); }
GM_HLE_INT (fn_3_31E0, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_3230, A(0), EN_SIZE) { en_a6000(GM_PASS); }
GM_HLE_INT (fn_3_32C0, A(0), EN_SIZE) { en_a6090(GM_PASS); }
GM_HLE_INT (fn_3_33D0, A(0), EN_SIZE) { en_a61a0(GM_PASS); }
GM_HLE_INT (fn_3_33F0, A(0), EN_SIZE) { en_a61c0(GM_PASS); }
GM_HLE_INT (fn_3_3450, A(0), EB_SIZE) { eb_build(GM_PASS); }
GM_HLE_INT (fn_3_34E0, A(0), EB_SIZE) { eb_a62b0(GM_PASS); }
GM_HLE_INT (fn_3_36E0, A(0), EB_SIZE) { eb_a64b0(GM_PASS); }
GM_HLE_INT (fn_3_3760, A(0), EB_SIZE) { eb_a6530(GM_PASS); }
GM_HLE_INT (fn_3_3790, A(0), EB_SIZE) { eb_a6560(GM_PASS); }
GM_HLE_VOID(fn_3_37C0, A(0), EB_SIZE) { eb_calcModel_6590(GM_PASS); }
GM_HLE_VOID(fn_3_3970, A(0), EB_SIZE) { eb_a6740(GM_PASS); }
GM_HLE_VOID(fn_3_3A20, A(0), EB_SIZE) { eb_createModel_67f0(GM_PASS); }
GM_HLE_VOID(fn_3_3B40, A(0), EB_SIZE) { eb_a6910(GM_PASS); }
GM_HLE_VOID(fn_3_3B9C, A(0), EB_SIZE) { eb_noop_a696c(GM_PASS); }
GM_HLE_VOID(fn_3_3BA0, A(0), EB_SIZE) { eb_a6970(GM_PASS); }
GM_HLE_VOID(fn_3_3C80, A(0), EB_SIZE) { eb_a6a50(GM_PASS); }
GM_HLE_INT (fn_3_3D50, A(0), EB_SIZE) { eb_a6b20(GM_PASS); }
GM_HLE_VOID(fn_3_3D80, A(0), EB_SIZE) { eb_a6b50(GM_PASS); }
GM_HLE_VOID(fn_3_3DB0, A(0), EB_SIZE) { eb_a6b80(GM_PASS); }
GM_HLE_VOID(fn_3_3DE0, A(0), EB_SIZE) { eb_a6bb0(GM_PASS); }
GM_HLE_INT (fn_3_3E50, A(0), EB_SIZE) { eb_a6c20(GM_PASS); }
GM_HLE_VOID(fn_3_3F00, A(0), EB_SIZE) { eb_a6cd0(GM_PASS); }
GM_HLE_VOID(fn_3_41D0, A(0), EB_SIZE) { eb_a6fa0(GM_PASS); }
GM_HLE_VOID(fn_3_4270, A(0), EB_SIZE) { eb_a7040(GM_PASS); }
GM_HLE_INT (fn_3_4450, A(0), EB_SIZE) { eb_a7220(GM_PASS); }
GM_HLE_VOID(fn_3_44B0, A(0), EB_SIZE) { eb_setAnim_7280(GM_PASS); }
GM_HLE_VOID(fn_3_4550, A(0), EB_SIZE) { eb_a7320(GM_PASS); }
GM_HLE_INT (fn_3_45B0, A(0), EB_SIZE) { eb_a7380(GM_PASS); }
GM_HLE_VOID(fn_3_4660, A(0), EB_SIZE) { eb_a7430(GM_PASS); }
GM_HLE_INT (fn_3_46A0, A(0), EB_SIZE) { eb_a7470(GM_PASS); }
GM_HLE_INT (fn_3_47E0, A(0), EB_SIZE) { eb_a75b0(GM_PASS); }
GM_HLE_VOID(fn_3_4850, A(0), EB_SIZE) { eb_a7620(GM_PASS); }
GM_HLE_VOID(fn_3_48E0, A(0), EB_SIZE) { eb_a76b0(GM_PASS); }
GM_HLE_VOID(fn_3_49A0, A(0), EB_SIZE) { eb_a7770(GM_PASS); }
GM_HLE_VOID(fn_3_4B00, A(0), EB_SIZE) { eb_a78d0(GM_PASS); }
GM_HLE_VOID(fn_3_4BB0, A(0), EB_SIZE) { eb_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_4C10, A(0), EB_SIZE) { eb_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_4C20, A(0), EB_SIZE) { e1_selftest(GM_PASS); eb_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_4D90, A(0), EB_SIZE) { eb_initializeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_4DA0, A(0), EB_SIZE) { eb_finalizeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_4DB0, A(0), EB_SIZE) { eb_executeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_4E80, A(0), EB_SIZE) { eb_initializeState_AttackSwim(GM_PASS); }
GM_HLE_VOID(fn_3_4F00, A(0), EB_SIZE) { eb_finalizeState_AttackSwim(GM_PASS); }
GM_HLE_VOID(fn_3_4F10, A(0), EB_SIZE) { eb_executeState_AttackSwim(GM_PASS); }
GM_HLE_VOID(fn_3_5180, A(0), EB_SIZE) { eb_initializeState_AttackWait(GM_PASS); }
GM_HLE_VOID(fn_3_5190, A(0), EB_SIZE) { eb_finalizeState_AttackWait(GM_PASS); }
GM_HLE_VOID(fn_3_51A0, A(0), EB_SIZE) { eb_executeState_AttackWait(GM_PASS); }
GM_HLE_VOID(fn_3_5220, A(0), EB_SIZE) { eb_a7ff0(GM_PASS); }
GM_HLE_VOID(fn_3_52B0, A(0), EB_SIZE) { eb_thunk_a8080(GM_PASS); }
GM_HLE_VOID(fn_3_52C0, A(0), EB_SIZE) { eb_a8090(GM_PASS); }
GM_HLE_VOID(fn_3_5370, A(0), EB_SIZE) { eb_noop_a8140(GM_PASS); }
GM_HLE_INT (fn_3_5380, A(0), EB_SIZE) { eb_a8150(GM_PASS); }
GM_HLE_VOID(fn_3_5410, A(0), EB_SIZE) { eb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_58E0, A(0), EB_SIZE) { eb_a86b0(GM_PASS); }
GM_HLE_INT (fn_3_5BD0, A(0), EBG_SIZE) { ebg_build(GM_PASS); }
GM_HLE_INT (fn_3_5D00, A(0), EBG_SIZE) { ebg_a8ad0(GM_PASS); }
GM_HLE_INT (fn_3_5D80, A(0), EBG_SIZE) { ebg_a8b50(GM_PASS); }
GM_HLE_VOID(fn_3_5E40, A(0), EBG_SIZE) { ebg_noop_a8c10(GM_PASS); }
GM_HLE_INT (fn_3_5E50, A(0), EBG_SIZE) { ebg_a8c20(GM_PASS); }
GM_HLE_VOID(fn_3_5E90, A(0), EBG_SIZE) { ebg_a8c60(GM_PASS); }
GM_HLE_VOID(fn_3_5F40, A(0), EBG_SIZE) { ebg_a8d10(GM_PASS); }
GM_HLE_VOID(fn_3_5F90, A(0), EBG_SIZE) { ebg_a8d60(GM_PASS); }
GM_HLE_VOID(fn_3_5FF0, A(0), EBG_SIZE) { ebg_a8dc0(GM_PASS); }
GM_HLE_VOID(fn_3_6040, A(0), EBG_SIZE) { ebg_a8e10(GM_PASS); }
GM_HLE_INT (fn_3_60A0, A(0), EBG_SIZE) { ebg_a8e70(GM_PASS); }
GM_HLE_INT (fn_3_6130, A(0), EBG_SIZE) { ebg_a8f00(GM_PASS); }
GM_HLE_VOID(fn_3_6210, A(0), EBG_SIZE) { ebg_a8fe0(GM_PASS); }
GM_HLE_VOID(fn_3_62E0, A(0), EBG_SIZE) { ebg_a90b0(GM_PASS); }
GM_HLE_VOID(fn_3_6390, A(0), EBG_SIZE) { ebg_a9160(GM_PASS); }
GM_HLE_VOID(fn_3_63C0, A(0), EBG_SIZE) { ebg_a9190(GM_PASS); }
GM_HLE_VOID(fn_3_6470, A(0), EBG_SIZE) { ebg_a9240(GM_PASS); }
GM_HLE_VOID(fn_3_6670, A(0), EBG_SIZE) { ebg_a9440(GM_PASS); }
GM_HLE_VOID(fn_3_6710, A(0), EBG_SIZE) { ebg_a94e0(GM_PASS); }
GM_HLE_VOID(fn_3_67A0, A(0), EBG_SIZE) { ebg_a9570(GM_PASS); }
GM_HLE_VOID(fn_3_6840, A(0), EBG_SIZE) { ebg_a9610(GM_PASS); }
GM_HLE_VOID(fn_3_68D0, A(0), EBG_SIZE) { ebg_a96a0(GM_PASS); }
GM_HLE_VOID(fn_3_6960, A(0), EBG_SIZE) { ebg_a9730(GM_PASS); }
GM_HLE_VOID(fn_3_69F0, A(0), EBG_SIZE) { ebg_a97c0(GM_PASS); }
GM_HLE_VOID(fn_3_6A10, A(0), EBG_SIZE) { ebg_a97e0(GM_PASS); }
GM_HLE_VOID(fn_3_6A90, A(0), EBG_SIZE) { ebg_noop_a9860(GM_PASS); }
GM_HLE_VOID(fn_3_6AA0, A(0), EBG_SIZE) { ebg_a9870(GM_PASS); }
GM_HLE_VOID(fn_3_6B20, A(0), EBG_SIZE) { ebg_noop_a98f0(GM_PASS); }
GM_HLE_VOID(fn_3_6B30, A(0), EBG_SIZE) { ebg_playSound_9900(GM_PASS); }
GM_HLE_VOID(fn_3_6B80, A(0), EBG_SIZE) { ebg_a9950(GM_PASS); }
GM_HLE_INT (fn_3_6B90, A(0), EBG_SIZE) { ebg_a9960(GM_PASS); }
GM_HLE_VOID(fn_3_6BA0, A(0), EBG_SIZE) { ebg_thunk_a9970(GM_PASS); }
GM_HLE_VOID(fn_3_6BB0, A(0), EBG_SIZE) { ebg_thunk_a9980(GM_PASS); }
GM_HLE_VOID(fn_3_6BC0, A(0), EBG_SIZE) { ebg_thunk_a9990(GM_PASS); }
GM_HLE_INT (fn_3_6BD0, A(0), EBG_SIZE) { ebg_a99a0(GM_PASS); }
GM_HLE_VOID(fn_3_6CB0, A(0), EBG_SIZE) { ebg_sinit(GM_PASS); }
GM_HLE_INT (fn_3_6EA0, A(0), EBG_SIZE) { ebg_a9c70(GM_PASS); }
GM_HLE_INT (fn_3_7190, A(0), ENB_SIZE) { enb_build(GM_PASS); }
GM_HLE_INT (fn_3_72C0, A(0), ENB_SIZE) { enb_aa090(GM_PASS); }
GM_HLE_INT (fn_3_72D0, A(0), ENB_SIZE) { enb_aa0a0(GM_PASS); }
GM_HLE_INT (fn_3_72E0, A(0), ENB_SIZE) { enb_aa0b0(GM_PASS); }
GM_HLE_INT (fn_3_7450, A(0), ENB_SIZE) { enb_aa220(GM_PASS); }
GM_HLE_VOID(fn_3_7460, A(0), ENB_SIZE) { enb_noop_aa230(GM_PASS); }
GM_HLE_VOID(fn_3_7470, A(0), ENB_SIZE) { enb_aa240(GM_PASS); }
GM_HLE_VOID(fn_3_7490, A(0), ENB_SIZE) { enb_createModel_a260(GM_PASS); }
GM_HLE_VOID(fn_3_7510, A(0), ENB_SIZE) { enb_setAnim_a2e0(GM_PASS); }
GM_HLE_VOID(fn_3_75F0, A(0), ENB_SIZE) { enb_setAnim_a3c0(GM_PASS); }
GM_HLE_INT (fn_3_76E0, A(0), ENB_SIZE) { enb_aa4b0(GM_PASS); }
GM_HLE_INT (fn_3_7750, A(0), ENB_SIZE) { enb_aa520(GM_PASS); }
GM_HLE_INT (fn_3_7760, A(0), ENB_SIZE) { enb_aa530(GM_PASS); }
GM_HLE_INT (fn_3_7810, A(0), ENB_SIZE) { enb_aa5e0(GM_PASS); }
GM_HLE_VOID(fn_3_7840, A(0), ENB_SIZE) { enb_aa610(GM_PASS); }
GM_HLE_VOID(fn_3_78B0, A(0), ENB_SIZE) { enb_aa680(GM_PASS); }
GM_HLE_VOID(fn_3_7940, A(0), ENB_SIZE) { enb_aa710(GM_PASS); }
GM_HLE_VOID(fn_3_79C0, A(0), ENB_SIZE) { enb_calcModel_a790(GM_PASS); }
GM_HLE_VOID(fn_3_7AB0, A(0), ENB_SIZE) { enb_calcModel_a880(GM_PASS); }
GM_HLE_VOID(fn_3_7B90, A(0), ENB_SIZE) { enb_aa960(GM_PASS); }
GM_HLE_VOID(fn_3_7BA0, A(0), ENB_SIZE) { enb_aa970(GM_PASS); }
GM_HLE_VOID(fn_3_7BF0, A(0), ENB_SIZE) { enb_aa9c0(GM_PASS); }
GM_HLE_VOID(fn_3_7C24, A(0), ENB_SIZE) { enb_noop_aa9f4(GM_PASS); }
GM_HLE_VOID(fn_3_7C30, A(0), ENB_SIZE) { enb_aaa00(GM_PASS); }
GM_HLE_VOID(fn_3_7C50, A(0), ENB_SIZE) { enb_noop_aaa20(GM_PASS); }
GM_HLE_VOID(fn_3_7C60, A(0), ENB_SIZE) { enb_aaa30(GM_PASS); }
GM_HLE_VOID(fn_3_7C70, A(0), ENB_SIZE) { enb_noop_aaa40(GM_PASS); }
GM_HLE_VOID(fn_3_7C80, A(0), ENB_SIZE) { enb_noop_aaa50(GM_PASS); }
GM_HLE_VOID(fn_3_7C90, A(0), ENB_SIZE) { enb_noop_aaa60(GM_PASS); }
GM_HLE_INT (fn_3_7CA0, A(0), ENB_SIZE) { enb_aaa70(GM_PASS); }
GM_HLE_VOID(fn_3_7DB0, A(0), ENB_SIZE) { enb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_8370, A(0), EB2_SIZE) { eb2_build(GM_PASS); }
GM_HLE_INT (fn_3_83E0, A(0), EB2_SIZE) { eb2_ab1b0(GM_PASS); }
GM_HLE_INT (fn_3_8440, A(0), EB2_SIZE) { eb2_ab210(GM_PASS); }
GM_HLE_VOID(fn_3_85E0, A(0), EB2_SIZE) { eb2_createModel_b3b0(GM_PASS); }
GM_HLE_VOID(fn_3_8690, A(0), EB2_SIZE) { eb2_ab460(GM_PASS); }
GM_HLE_INT (fn_3_8B90, A(0), EB2_SIZE) { eb2_ab960(GM_PASS); }
GM_HLE_INT (fn_3_8BC0, A(0), EB2_SIZE) { eb2_ab990(GM_PASS); }
GM_HLE_VOID(fn_3_8BF0, A(0), EB2_SIZE) { eb2_calcModel_b9c0(GM_PASS); }
GM_HLE_INT (fn_3_8CD0, A(0), EB2_SIZE) { eb2_abaa0(GM_PASS); }
GM_HLE_VOID(fn_3_8D50, A(0), EB2_SIZE) { eb2_abb20(GM_PASS); }
GM_HLE_VOID(fn_3_8DF0, A(0), EB2_SIZE) { eb2_playSound_bbc0(GM_PASS); }
GM_HLE_VOID(fn_3_8ED0, A(0), EB2_SIZE) { eb2_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8EF0, A(0), EB2_SIZE) { eb2_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8F00, A(0), EB2_SIZE) { eb2_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8F80, A(0), EB2_SIZE) { eb2_initializeState_Wait2(GM_PASS); }
GM_HLE_VOID(fn_3_8FA0, A(0), EB2_SIZE) { eb2_finalizeState_Wait2(GM_PASS); }
GM_HLE_VOID(fn_3_8FB0, A(0), EB2_SIZE) { eb2_executeState_Wait2(GM_PASS); }
GM_HLE_VOID(fn_3_9070, A(0), EB2_SIZE) { eb2_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_90B0, A(0), EB2_SIZE) { eb2_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_90C0, A(0), EB2_SIZE) { eb2_executeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_91C0, A(0), EB2_SIZE) { eb2_initializeState_Up(GM_PASS); }
GM_HLE_VOID(fn_3_9210, A(0), EB2_SIZE) { eb2_finalizeState_Up(GM_PASS); }
GM_HLE_VOID(fn_3_9220, A(0), EB2_SIZE) { eb2_executeState_Up(GM_PASS); }
GM_HLE_VOID(fn_3_9340, A(0), EB2_SIZE) { eb2_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_9360, A(0), EB2_SIZE) { eb2_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_9370, A(0), EB2_SIZE) { eb2_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_94D0, A(0), EB2_SIZE) { eb2_initializeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_94E0, A(0), EB2_SIZE) { eb2_finalizeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_94F0, A(0), EB2_SIZE) { eb2_executeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_9538, A(0), EB2_SIZE) { eb2_noop_ac308(GM_PASS); }
GM_HLE_VOID(fn_3_9540, A(0), EB2_SIZE) { eb2_initializeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_3_9550, A(0), EB2_SIZE) { eb2_finalizeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_3_9560, A(0), EB2_SIZE) { eb2_executeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_3_9680, A(0), EB2_SIZE) { eb2_initializeState_Rise2(GM_PASS); }
GM_HLE_VOID(fn_3_9690, A(0), EB2_SIZE) { eb2_finalizeState_Rise2(GM_PASS); }
GM_HLE_VOID(fn_3_96A0, A(0), EB2_SIZE) { eb2_executeState_Rise2(GM_PASS); }
GM_HLE_VOID(fn_3_96F8, A(0), EB2_SIZE) { eb2_noop_ac4c8(GM_PASS); }
GM_HLE_VOID(fn_3_9700, A(0), EB2_SIZE) { eb2_initializeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_9780, A(0), EB2_SIZE) { eb2_finalizeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_9790, A(0), EB2_SIZE) { eb2_executeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_98C0, A(0), EB2_SIZE) { eb2_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_98D0, A(0), EB2_SIZE) { eb2_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_98E0, A(0), EB2_SIZE) { eb2_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_9910, A(0), EB2_SIZE) { eb2_thunk_ac6e0(GM_PASS); }
GM_HLE_INT (fn_3_9920, A(0), EB2_SIZE) { eb2_ac6f0(GM_PASS); }
GM_HLE_VOID(fn_3_99B0, A(0), EB2_SIZE) { eb2_sinit(GM_PASS); }
GM_HLE_INT (fn_3_A2D0, A(0), EB3_SIZE) { eb3_build(GM_PASS); }
GM_HLE_INT (fn_3_A440, A(0), EB3_SIZE) { eb3_ad210(GM_PASS); }
GM_HLE_VOID(fn_3_A5D0, A(0), EB3_SIZE) { eb3_createModel_d3a0(GM_PASS); }
GM_HLE_VOID(fn_3_A640, A(0), EB3_SIZE) { eb3_createModel_d410(GM_PASS); }
GM_HLE_VOID(fn_3_A7B0, A(0), EB3_SIZE) { eb3_createModel_d580(GM_PASS); }
GM_HLE_VOID(fn_3_A920, A(0), EB3_SIZE) { eb3_createModel_d6f0(GM_PASS); }
GM_HLE_INT (fn_3_AA30, A(0), EB3_SIZE) { eb3_ad800(GM_PASS); }
GM_HLE_INT (fn_3_AA80, A(0), EB3_SIZE) { eb3_ad850(GM_PASS); }
GM_HLE_INT (fn_3_ABC0, A(0), EB3_SIZE) { eb3_ad990(GM_PASS); }
GM_HLE_VOID(fn_3_ABD0, A(0), EB3_SIZE) { eb3_ad9a0(GM_PASS); }
GM_HLE_VOID(fn_3_ACD0, A(0), EB3_SIZE) { eb3_adaa0(GM_PASS); }
GM_HLE_INT (fn_3_AF00, A(0), EB3_SIZE) { eb3_adcd0(GM_PASS); }
GM_HLE_VOID(fn_3_AF90, A(0), EB3_SIZE) { eb3_add60(GM_PASS); }
GM_HLE_VOID(fn_3_B120, A(0), EB3_SIZE) { eb3_adef0(GM_PASS); }
GM_HLE_VOID(fn_3_B170, A(0), EB3_SIZE) { eb3_adf40(GM_PASS); }
GM_HLE_VOID(fn_3_B1C0, A(0), EB3_SIZE) { eb3_adf90(GM_PASS); }
GM_HLE_VOID(fn_3_B210, A(0), EB3_SIZE) { eb3_adfe0(GM_PASS); }
GM_HLE_VOID(fn_3_B2E0, A(0), EB3_SIZE) { eb3_ae0b0(GM_PASS); }
GM_HLE_VOID(fn_3_B370, A(0), EB3_SIZE) { eb3_ae140(GM_PASS); }
GM_HLE_INT (fn_3_B390, A(0), EB3_SIZE) { eb3_ae160(GM_PASS); }
GM_HLE_VOID(fn_3_B4F0, A(0), EB3_SIZE) { eb3_setAnim_e2c0(GM_PASS); }
GM_HLE_VOID(fn_3_B5A0, A(0), EB3_SIZE) { eb3_ae370(GM_PASS); }
GM_HLE_INT (fn_3_B680, A(0), EB3_SIZE) { eb3_ae450(GM_PASS); }
GM_HLE_INT (fn_3_B700, A(0), EB3_SIZE) { eb3_ae4d0(GM_PASS); }
GM_HLE_INT (fn_3_B7B0, A(0), EB3_SIZE) { eb3_ae580(GM_PASS); }
GM_HLE_VOID(fn_3_B820, A(0), EB3_SIZE) { eb3_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_B980, A(0), EB3_SIZE) { eb3_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_B990, A(0), EB3_SIZE) { eb3_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_BAF0, A(0), EB3_SIZE) { eb3_initializeState_GroupWait(GM_PASS); }
GM_HLE_VOID(fn_3_BC20, A(0), EB3_SIZE) { eb3_finalizeState_GroupWait(GM_PASS); }
GM_HLE_VOID(fn_3_BC30, A(0), EB3_SIZE) { eb3_executeState_GroupWait(GM_PASS); }
GM_HLE_VOID(fn_3_BE00, A(0), EB3_SIZE) { eb3_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_BEE0, A(0), EB3_SIZE) { eb3_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_BEF0, A(0), EB3_SIZE) { eb3_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_C070, A(0), EB3_SIZE) { eb3_initializeState_Fly(GM_PASS); }
GM_HLE_VOID(fn_3_C1D0, A(0), EB3_SIZE) { eb3_finalizeState_Fly(GM_PASS); }
GM_HLE_VOID(fn_3_C1E0, A(0), EB3_SIZE) { eb3_executeState_Fly(GM_PASS); }
GM_HLE_VOID(fn_3_C350, A(0), EB3_SIZE) { eb3_initializeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_C370, A(0), EB3_SIZE) { eb3_finalizeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_C380, A(0), EB3_SIZE) { eb3_executeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_C3D0, A(0), EB3_SIZE) { eb3_setAnim_f1a0(GM_PASS); }
GM_HLE_VOID(fn_3_C460, A(0), EB3_SIZE) { eb3_noop_af230(GM_PASS); }
GM_HLE_VOID(fn_3_C470, A(0), EB3_SIZE) { eb3_af240(GM_PASS); }
GM_HLE_VOID(fn_3_C550, A(0), EB3_SIZE) { eb3_setAnim_f320(GM_PASS); }
GM_HLE_VOID(fn_3_C600, A(0), EB3_SIZE) { eb3_noop_af3d0(GM_PASS); }
GM_HLE_VOID(fn_3_C610, A(0), EB3_SIZE) { eb3_af3e0(GM_PASS); }
GM_HLE_INT (fn_3_C710, A(0), EB3_SIZE) { eb3_af4e0(GM_PASS); }
GM_HLE_VOID(fn_3_C7D0, A(0), EB3_SIZE) { eb3_af5a0(GM_PASS); }
GM_HLE_INT (fn_3_C7E0, A(0), EB3_SIZE) { eb3_af5b0(GM_PASS); }
GM_HLE_VOID(fn_3_C900, A(0), EB3_SIZE) { eb3_sinit(GM_PASS); }
GM_HLE_INT (fn_3_CF60, A(0), EB3_SIZE) { eb3_afd30(GM_PASS); }
GM_HLE_INT (fn_3_CF70, A(0), EB3_SIZE) { eb3_afd40(GM_PASS); }
GM_HLE_INT (fn_3_D260, A(0), EBK_SIZE) { ebk_build(GM_PASS); }
GM_HLE_INT (fn_3_D320, A(0), EBK_SIZE) { ebk_b00f0(GM_PASS); }
GM_HLE_INT (fn_3_D460, A(0), EBK_SIZE) { ebk_b0230(GM_PASS); }
GM_HLE_INT (fn_3_D4C0, A(0), EBK_SIZE) { ebk_calcModel_290(GM_PASS); }
GM_HLE_INT (fn_3_D5D0, A(0), EBK_SIZE) { ebk_b03a0(GM_PASS); }
GM_HLE_VOID(fn_3_D610, A(0), EBK_SIZE) { ebk_b03e0(GM_PASS); }
GM_HLE_VOID(fn_3_D6D0, A(0), EBK_SIZE) { ebk_b04a0(GM_PASS); }
GM_HLE_VOID(fn_3_D760, A(0), EBK_SIZE) { ebk_playSound_530(GM_PASS); }
GM_HLE_VOID(fn_3_D7B0, A(0), EBK_SIZE) { ebk_playSound_580(GM_PASS); }
GM_HLE_VOID(fn_3_D800, A(0), EBK_SIZE) { ebk_playSound_5d0(GM_PASS); }
GM_HLE_VOID(fn_3_D850, A(0), EBK_SIZE) { ebk_playSound_620(GM_PASS); }
GM_HLE_VOID(fn_3_D8A0, A(0), EBK_SIZE) { ebk_playSound_670(GM_PASS); }
GM_HLE_VOID(fn_3_D8F0, A(0), EBK_SIZE) { ebk_playSound_6c0(GM_PASS); }
GM_HLE_INT (fn_3_D940, A(0), EBK_SIZE) { ebk_b0710(GM_PASS); }
GM_HLE_INT (fn_3_D9D0, A(0), EBK_SIZE) { ebk_playSound_7a0(GM_PASS); }
GM_HLE_VOID(fn_3_DA50, A(0), EBK_SIZE) { ebk_b0820(GM_PASS); }
GM_HLE_INT (fn_3_DAA0, A(0), EBK_SIZE) { ebk_b0870(GM_PASS); }
GM_HLE_VOID(fn_3_DBC0, A(0), EBK_SIZE) { ebk_b0990(GM_PASS); }
GM_HLE_VOID(fn_3_DBD0, A(0), EBK_SIZE) { ebk_b09a0(GM_PASS); }
GM_HLE_VOID(fn_3_DCE0, A(0), EBK_SIZE) { ebk_createModel_ab0(GM_PASS); }
GM_HLE_VOID(fn_3_DE00, A(0), EBK_SIZE) { ebk_b0bd0(GM_PASS); }
GM_HLE_INT (fn_3_DE10, A(0), EBK_SIZE) { ebk_b0be0(GM_PASS); }
GM_HLE_INT (fn_3_E000, A(0), EBK_SIZE) { ebk_b0dd0(GM_PASS); }
GM_HLE_VOID(fn_3_E070, A(0), EBK_SIZE) { ebk_b0e40(GM_PASS); }
GM_HLE_VOID(fn_3_E0A0, A(0), EBK_SIZE) { ebk_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_E120, A(0), EBK_SIZE) { ebk_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_E130, A(0), EBK_SIZE) { ebk_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_E280, A(0), EBK_SIZE) { ebk_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_E2B0, A(0), EBK_SIZE) { ebk_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_E2C0, A(0), EBK_SIZE) { ebk_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_E360, A(0), EBK_SIZE) { ebk_initializeState_Around(GM_PASS); }
GM_HLE_VOID(fn_3_E480, A(0), EBK_SIZE) { ebk_finalizeState_Around(GM_PASS); }
GM_HLE_VOID(fn_3_E490, A(0), EBK_SIZE) { ebk_executeState_Around(GM_PASS); }
GM_HLE_VOID(fn_3_E860, A(0), EBK_SIZE) { ebk_thunk_b1630(GM_PASS); }
GM_HLE_VOID(fn_3_E870, A(0), EBK_SIZE) { ebk_thunk_b1640(GM_PASS); }
GM_HLE_VOID(fn_3_E880, A(0), EBK_SIZE) { ebk_b1650(GM_PASS); }
GM_HLE_VOID(fn_3_E980, A(0), EBK_SIZE) { ebk_b1750(GM_PASS); }
GM_HLE_INT (fn_3_E990, A(0), EBK_SIZE) { ebk_b1760(GM_PASS); }
GM_HLE_VOID(fn_3_EA20, A(0), EBK_SIZE) { ebk_sinit(GM_PASS); }
GM_HLE_INT (fn_3_EE40, A(0), EBK_SIZE) { ebk_b1c10(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en01)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-01.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E1_SCRATCH          0x80380000u
#define E1_SCRATCH_LEN      0x2000
#define E1_S_PTR            (E1_SCRATCH + 0x1FF0)
#define E1_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E1_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E1_LOWMEM_LEN       0x20000
static const gm_test_t e1_tests[] = {
    GM_TEST(ptrToWhichPlayer__9daEnemy_cFv, 0, ""), GM_TEST(fn_3_840, 0, ""), GM_TEST(fn_3_9A0, 0, ""), GM_TEST(fn_3_9C0, 0, ""),
    GM_TEST(fn_3_9E0, 0, ""), GM_TEST(fn_3_1660, 0, ""), GM_TEST(fn_3_1950, 0, ""), GM_TEST(fn_3_1980, 0, ""),
    GM_TEST(fn_3_1990, 0, ""), GM_TEST(fn_3_1C40, 0, ""), GM_TEST(fn_3_1C50, 0, ""), GM_TEST(fn_3_1CE0, 0, ""),
    GM_TEST(fn_3_1D28, 0, ""), GM_TEST(fn_3_1D40, 0, ""), GM_TEST(fn_3_1E40, 0, ""), GM_TEST(fn_3_2050, 0, ""),
    GM_TEST(fn_3_21D0, 0, ""), GM_TEST(fn_3_2500, 0, ""), GM_TEST(fn_3_2650, 0, "i"), GM_TEST(fn_3_2660, 0, ""),
    GM_TEST(_vf5C__9daEnemy_cFv, 0, ""), GM_TEST(_vf58__9daEnemy_cFv, 0, ""), GM_TEST(_vfB8__9daEnemy_cFv, 0, ""), GM_TEST(_vf7C__9daEnemy_cFv, 0, ""),
    GM_TEST(_vf74__9daEnemy_cFv, 0, ""), GM_TEST(_vf68__9daEnemy_cFv, 0, ""), GM_TEST(_vf244__9daEnemy_cFv, 0, ""), GM_TEST(_vf240__9daEnemy_cFv, 0, ""),
    GM_TEST(_vf23C__9daEnemy_cFv, 0, ""), GM_TEST(fn_3_27A0, 0, ""), GM_TEST(fn_3_3230, 0, "ii"), GM_TEST(fn_3_33D0, 0, ""),
    GM_TEST(fn_3_3B9C, 0, ""), GM_TEST(fn_3_3D80, 0, "i"), GM_TEST(fn_3_4660, 0, ""), GM_TEST(fn_3_4C10, 0, ""),
    GM_TEST(fn_3_4DA0, 0, ""), GM_TEST(fn_3_4F00, 0, "i"), GM_TEST(fn_3_5190, 0, ""), GM_TEST(fn_3_5370, 0, ""),
    GM_TEST(fn_3_58E0, 0, ""), GM_TEST(fn_3_5E40, 0, ""), GM_TEST(fn_3_69F0, 0, "i"), GM_TEST(fn_3_6A90, 0, ""),
    GM_TEST(fn_3_6B20, 0, ""), GM_TEST(fn_3_6B80, 0, ""), GM_TEST(fn_3_6B90, 0, ""), GM_TEST(fn_3_6EA0, 0, ""),
    GM_TEST(fn_3_72C0, 0, ""), GM_TEST(fn_3_72D0, 0, ""), GM_TEST(fn_3_7450, 0, ""), GM_TEST(fn_3_7460, 0, ""),
    GM_TEST(fn_3_7750, 0, ""), GM_TEST(fn_3_7BA0, 0, "ii"), GM_TEST(fn_3_7C24, 0, ""), GM_TEST(fn_3_7C50, 0, ""),
    GM_TEST(fn_3_7C70, 0, ""), GM_TEST(fn_3_7C80, 0, ""), GM_TEST(fn_3_7C90, 0, ""), GM_TEST(fn_3_8ED0, 0, "i"),
    GM_TEST(fn_3_8EF0, 0, ""), GM_TEST(fn_3_8F80, 0, "i"), GM_TEST(fn_3_8FA0, 0, ""), GM_TEST(fn_3_9070, 0, "P"),
    GM_TEST(fn_3_90B0, 0, "i"), GM_TEST(fn_3_91C0, 0, "P"), GM_TEST(fn_3_9210, 0, "i"), GM_TEST(fn_3_9340, 0, "i"),
    GM_TEST(fn_3_9360, 0, ""), GM_TEST(fn_3_94E0, 0, ""), GM_TEST(fn_3_9538, 0, ""), GM_TEST(fn_3_9540, 0, "i"),
    GM_TEST(fn_3_9550, 0, ""), GM_TEST(fn_3_9680, 0, "i"), GM_TEST(fn_3_9690, 0, ""), GM_TEST(fn_3_96F8, 0, ""),
    GM_TEST(fn_3_9700, 0, "P"), GM_TEST(fn_3_9780, 0, ""), GM_TEST(fn_3_98C0, 0, ""), GM_TEST(fn_3_98D0, 0, ""),
    GM_TEST(fn_3_ABC0, 0, ""), GM_TEST(fn_3_B980, 0, ""), GM_TEST(fn_3_BC20, 0, ""), GM_TEST(fn_3_BEE0, 0, ""),
    GM_TEST(fn_3_C1D0, 0, ""), GM_TEST(fn_3_C350, 0, "ii"), GM_TEST(fn_3_C370, 0, ""), GM_TEST(fn_3_C460, 0, ""),
    GM_TEST(fn_3_C600, 0, ""), GM_TEST(fn_3_CF60, 0, ""), GM_TEST(fn_3_CF70, 0, ""), GM_TEST(fn_3_E120, 0, ""),
    GM_TEST(fn_3_E280, 0, "i"), GM_TEST(fn_3_E2B0, 0, ""), GM_TEST(fn_3_E480, 0, ""), GM_TEST(fn_3_EE40, 0, ""),
};
static void e1_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E1_SCRATCH_LEN; a += 4)
        gm_set_u32(E1_SCRATCH + a, gm_rand() % 2 ? E1_SCRATCH + (gm_rand() % E1_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e1_arg(char k) {
    if (k == 'P') return E1_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e1_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en01")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E1_SCRATCH, E1_SCRATCH_LEN, E1_LOWMEM, E1_LOWMEM_LEN };
    const gm_selftest_t t = { "en01", e1_tests, (int)(sizeof e1_tests / sizeof *e1_tests), 300, r, 2, e1_randomize, e1_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
