/* gm_en_02.c - d_enemiesNP's enemy units (linked 0x809B1F00-0x809BEDBF), the profiles built at
 * 0x809B1F00-0x809BE240: daEnBigHanachan_c (EN_BIG_HANACHAN), daEnBigIcicle_c (EN_BIG_ICICLE),
 * daEnBigMet_c (EN_BIG_MET), daEnBigTogetekkyu_c (EN_BIG_TOGETEKKYU), daEnBigBlock_c
 * (EN_BIGBLOCK), daEnBigpileLeft_c (EN_BIGPILE_LEFT), daEnBigpileRight_c (EN_BIGPILE_RIGHT),
 * daEnBigpileUnder_c (EN_BIGPILE_UNDER), daEnBigpileUpper_c (EN_BIGPILE_UPPER),
 * daEnMortonBigPile_c (EN_MORTON_BIGPILE), daEnBirikyu_c (EN_BIRIKYU), daEnBirikyuMaker_c
 * (EN_BIRIKYU_MAKER), daEnBlackPakkun_c (EN_BLACK_PAKKUN): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-02.md). Functions that were in gm_en_enemies.c (the
 * module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnBigpileLeft_c, daEnBigpileRight_c, daEnBigpileUnder_c, daEnBigpileUpper_c,
 * daEnBirikyuMaker_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's
 * headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts "probably"
 * is a reading of its calls and fields, not of every branch; "not read further" lists what a
 * function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EBH_SIZE            2360        /* daEnBigHanachan_c */
#define EBI_SIZE            2544        /* daEnBigIcicle_c */
#define EBM_SIZE            1944        /* daEnBigMet_c */
#define EBT_SIZE            1944        /* daEnBigTogetekkyu_c */
#define EB_SIZE             2080        /* daEnBigBlock_c */
#define EBL_SIZE            1744        /* daEnBigpileLeft_c */
#define EBR_SIZE            1744        /* daEnBigpileRight_c */
#define EBU_SIZE            1744        /* daEnBigpileUnder_c */
#define EN_SIZE             1744        /* daEnBigpileUpper_c */
#define EMB_SIZE            1704        /* daEnMortonBigPile_c */
#define ENB_SIZE            1840        /* daEnBirikyu_c */
#define ENBM_SIZE           1584        /* daEnBirikyuMaker_c */
#define EBP_SIZE            1536        /* daEnBlackPakkun_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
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
/* the constants (r2), addresses and fields the bodies use */
#define DAENBLOCKMAIN_C_STATEID_DOWNMOVE 0x80352A74u /* daEnBlockMain_c::StateID_DownMove */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE 0x80352A34u /* daEnBlockMain_c::StateID_UpMove */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_80301BF8          0x80301BF8u /* (by use) */
#define D_80315770          0x80315770u /* (by use) */
#define D_803157C0          0x803157C0u /* (by use) */
#define D_803157D8          0x803157D8u /* (by use) */
#define D_80315828          0x80315828u /* (by use) */
#define D_80315840          0x80315840u /* (by use) */
#define D_8031588C          0x8031588Cu /* (by use) */
#define D_803158D8          0x803158D8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8032989C          0x8032989Cu /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042BB20          0x8042BB20u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C2DC          0x8042C2DCu /* (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809B3E90          0x809B3E90u /* (by use) */
#define D_809B3EF0          0x809B3EF0u /* (by use) */
#define D_809B62E0          0x809B62E0u /* (by use) */
#define D_809B8550          0x809B8550u /* (by use) */
#define D_809B85B0          0x809B85B0u /* (by use) */
#define D_809BD730          0x809BD730u /* (by use) */
#define EBH_BSS_1E68        0x80B11E68u /* (daEnBigHanachan_c's bss, by use) */
#define EBH_DATA_5DC0       0x80AD5DC0u /* (daEnBigHanachan_c's data, by use) */
#define EBH_DATA_7F10       0x80AD7F10u /* (daEnBigHanachan_c's data, by use) */
#define EBH_DATA_826C       0x80AD826Cu /* (daEnBigHanachan_c's data, by use) */
#define EBH_DATA_82A0       0x80AD82A0u /* (daEnBigHanachan_c's data, by use) */
#define EBH_M3D_BANM_VT_8198 0x80AD8198u /* an m3d::banm_c-derived member's vtable (its destructor, getType, then m3d::banm_c's) */
#define EBH_PROFILE         0x80AD7F00u /* the profile EN_BIG_HANACHAN (its build first) and the unit's data after it */
#define EBH_RO_DA70         0x80ACDA70u /* (daEnBigHanachan_c's rodata, by use) */
#define EBH_RO_DA74         0x80ACDA74u /* (daEnBigHanachan_c's rodata, by use) */
#define EBH_SID_DUSH        0x80B11E78u /* daEnBigHanachan_c StateID_Dush (sFStateID_c, its static init) */
#define EBH_VTABLE          0x80AD7F18u /* daEnBigHanachan_c's vtable */
#define EBI_BSS_1EE8        0x80B11EE8u /* (daEnBigIcicle_c's bss, by use) */
#define EBI_DATA_5DC0       0x80AD5DC0u /* (daEnBigIcicle_c's data, by use) */
#define EBI_DATA_8358       0x80AD8358u /* (daEnBigIcicle_c's data, by use) */
#define EBI_DATA_88D0       0x80AD88D0u /* (daEnBigIcicle_c's data, by use) */
#define EBI_DATA_8904       0x80AD8904u /* (daEnBigIcicle_c's data, by use) */
#define EBI_PROFILE         0x80AD82F0u /* the profile EN_BIG_ICICLE (its build first) and the unit's data after it */
#define EBI_RO_DB60         0x80ACDB60u /* (daEnBigIcicle_c's rodata, by use) */
#define EBI_RO_DC00         0x80ACDC00u /* (daEnBigIcicle_c's rodata, by use) */
#define EBI_RO_DC4C         0x80ACDC4Cu /* (daEnBigIcicle_c's rodata, by use) */
#define EBI_SID_DOWNMOVE    0x80B12078u /* daEnBigIcicle_c StateID_DownMove (sFStateID_c, its static init) */
#define EBI_SID_DOWNMOVEAGAIN 0x80B120B8u /* daEnBigIcicle_c StateID_DownMoveAgain (sFStateID_c, its static init) */
#define EBI_SID_DOWNWAIT    0x80B11FF8u /* daEnBigIcicle_c StateID_DownWait (sFStateID_c, its static init) */
#define EBI_SID_PARENTCHILDDEL 0x80B11F38u /* daEnBigIcicle_c StateID_ParentChildDel (sFStateID_c, its static init) */
#define EBI_SID_PARENTCREATEWAIT 0x80B11F78u /* daEnBigIcicle_c StateID_ParentCreateWait (sFStateID_c, its static init) */
#define EBI_SID_VIBRATION   0x80B12038u /* daEnBigIcicle_c StateID_Vibration (sFStateID_c, its static init) */
#define EBI_VTABLE          0x80AD83A0u /* daEnBigIcicle_c's vtable */
#define EBL_RO_DEE8         0x80ACDEE8u /* (daEnBigpileLeft_c's rodata, by use) */
#define EBL_VTABLE          0x80AD95D8u /* daEnBigpileLeft_c's vtable */
#define EBM_BSS_2128        0x80B12128u /* (daEnBigMet_c's bss, by use) */
#define EBM_DATA_5DC0       0x80AD5DC0u /* (daEnBigMet_c's data, by use) */
#define EBM_DATA_8C78       0x80AD8C78u /* (daEnBigMet_c's data, by use) */
#define EBM_PROFILE         0x80AD8938u /* the profile EN_BIG_MET (its build first) and the unit's data after it */
#define EBM_RO_DC60         0x80ACDC60u /* (daEnBigMet_c's rodata, by use) */
#define EBM_SID_MOVE        0x80B12138u /* daEnBigMet_c StateID_Move (sFStateID_c, its static init) */
#define EBM_SID_TURN        0x80B12178u /* daEnBigMet_c StateID_Turn (sFStateID_c, its static init) */
#define EBM_VTABLE          0x80AD8960u /* daEnBigMet_c's vtable */
#define EBP_BSS_2568        0x80B12568u /* (daEnBlackPakkun_c's bss, by use) */
#define EBP_DATA_5DC0       0x80AD5DC0u /* (daEnBlackPakkun_c's data, by use) */
#define EBP_DATA_AFD0       0x80ADAFD0u /* (daEnBlackPakkun_c's data, by use) */
#define EBP_PROFILE         0x80ADAC68u /* the profile EN_BLACK_PAKKUN (its build first) and the unit's data after it */
#define EBP_RO_E268         0x80ACE268u /* (daEnBlackPakkun_c's rodata, by use) */
#define EBP_SID_ICEWAIT     0x80B12578u /* daEnBlackPakkun_c StateID_IceWait (sFStateID_c, its static init) */
#define EBP_SID_MOVE        0x80B125B8u /* daEnBlackPakkun_c StateID_Move (sFStateID_c, its static init) */
#define EBP_VTABLE          0x80ADACA8u /* daEnBlackPakkun_c's vtable */
#define EBR_RO_DF78         0x80ACDF78u /* (daEnBigpileRight_c's rodata, by use) */
#define EBR_VTABLE          0x80AD9888u /* daEnBigpileRight_c's vtable */
#define EBT_BSS_21A8        0x80B121A8u /* (daEnBigTogetekkyu_c's bss, by use) */
#define EBT_DATA_8CEC       0x80AD8CECu /* (daEnBigTogetekkyu_c's data, by use) */
#define EBT_DATA_8CF8       0x80AD8CF8u /* (daEnBigTogetekkyu_c's data, by use) */
#define EBT_DATA_8D0C       0x80AD8D0Cu /* (daEnBigTogetekkyu_c's data, by use) */
#define EBT_DATA_9034       0x80AD9034u /* (daEnBigTogetekkyu_c's data, by use) */
#define EBT_DATA_9068       0x80AD9068u /* (daEnBigTogetekkyu_c's data, by use) */
#define EBT_PROFILE         0x80AD8CB0u /* the profile EN_BIG_TOGETEKKYU (its build first) and the unit's data after it */
#define EBT_RO_DD48         0x80ACDD48u /* (daEnBigTogetekkyu_c's rodata, by use) */
#define EBT_RO_DDA0         0x80ACDDA0u /* (daEnBigTogetekkyu_c's rodata, by use) */
#define EBT_RO_DDEC         0x80ACDDECu /* (daEnBigTogetekkyu_c's rodata, by use) */
#define EBT_RO_DE10         0x80ACDE10u /* (daEnBigTogetekkyu_c's rodata, by use) */
#define EBT_RO_DE1C         0x80ACDE1Cu /* (daEnBigTogetekkyu_c's rodata, by use) */
#define EBT_SID_MOVE        0x80B121B8u /* daEnBigTogetekkyu_c StateID_Move (sFStateID_c, its static init) */
#define EBT_VTABLE          0x80AD8D20u /* daEnBigTogetekkyu_c's vtable */
#define EBU_RO_E010         0x80ACE010u /* (daEnBigpileUnder_c's rodata, by use) */
#define EBU_VTABLE          0x80AD9B38u /* daEnBigpileUnder_c's vtable */
#define EB_BSS_2228         0x80B12228u /* (daEnBigBlock_c's bss, by use) */
#define EB_DATA_90AC        0x80AD90ACu /* (daEnBigBlock_c's data, by use) */
#define EB_DATA_955C        0x80AD955Cu /* (daEnBigBlock_c's data, by use) */
#define EB_DATA_9590        0x80AD9590u /* (daEnBigBlock_c's data, by use) */
#define EB_PROFILE          0x80AD90A0u /* the profile EN_BIGBLOCK (its build first) and the unit's data after it */
#define EB_RO_DE38          0x80ACDE38u /* (daEnBigBlock_c's rodata, by use) */
#define EB_RO_DE58          0x80ACDE58u /* (daEnBigBlock_c's rodata, by use) */
#define EB_RO_DE98          0x80ACDE98u /* (daEnBigBlock_c's rodata, by use) */
#define EB_SID_OFFDISP      0x80B12278u /* daEnBigBlock_c StateID_OffDisp (sFStateID_c, its static init) */
#define EB_SID_WAIT         0x80B12238u /* daEnBigBlock_c StateID_Wait (sFStateID_c, its static init) */
#define EB_VTABLE           0x80AD9158u /* daEnBigBlock_c's vtable */
#define EMB_BSS_2328        0x80B12328u /* (daEnMortonBigPile_c's bss, by use) */
#define EMB_DATA_A094       0x80ADA094u /* (daEnMortonBigPile_c's data, by use) */
#define EMB_DATA_A0A8       0x80ADA0A8u /* (daEnMortonBigPile_c's data, by use) */
#define EMB_DATA_A0B4       0x80ADA0B4u /* (daEnMortonBigPile_c's data, by use) */
#define EMB_DATA_A54C       0x80ADA54Cu /* (daEnMortonBigPile_c's data, by use) */
#define EMB_PROFILE         0x80ADA088u /* the profile EN_MORTON_BIGPILE (its build first) and the unit's data after it */
#define EMB_RO_E118         0x80ACE118u /* (daEnMortonBigPile_c's rodata, by use) */
#define EMB_SID_FADEOUT     0x80B12474u /* daEnMortonBigPile_c StateID_FadeOut (sFStateID_c, its static init) */
#define EMB_SID_GOMOVE      0x80B123B4u /* daEnMortonBigPile_c StateID_GoMove (sFStateID_c, its static init) */
#define EMB_SID_GOWAIT      0x80B12374u /* daEnMortonBigPile_c StateID_GoWait (sFStateID_c, its static init) */
#define EMB_SID_RETMOVE     0x80B12434u /* daEnMortonBigPile_c StateID_RetMove (sFStateID_c, its static init) */
#define EMB_SID_RETWAIT     0x80B123F4u /* daEnMortonBigPile_c StateID_RetWait (sFStateID_c, its static init) */
#define EMB_SID_STOP        0x80B12334u /* daEnMortonBigPile_c StateID_Stop (sFStateID_c, its static init) */
#define EMB_VTABLE          0x80ADA0C8u /* daEnMortonBigPile_c's vtable */
#define ENBM_RO_E220        0x80ACE220u /* (daEnBirikyuMaker_c's rodata, by use) */
#define ENBM_VTABLE         0x80ADA9E8u /* daEnBirikyuMaker_c's vtable */
#define ENB_BSS_24A8        0x80B124A8u /* (daEnBirikyu_c's bss, by use) */
#define ENB_DATA_5DC0       0x80AD5DC0u /* (daEnBirikyu_c's data, by use) */
#define ENB_DATA_A5E0       0x80ADA5E0u /* (daEnBirikyu_c's data, by use) */
#define ENB_DATA_A5EC       0x80ADA5ECu /* (daEnBirikyu_c's data, by use) */
#define ENB_DATA_A960       0x80ADA960u /* (daEnBirikyu_c's data, by use) */
#define ENB_DATA_A994       0x80ADA994u /* (daEnBirikyu_c's data, by use) */
#define ENB_DATA_A9C8       0x80ADA9C8u /* (daEnBirikyu_c's data, by use) */
#define ENB_PROFILE         0x80ADA5B8u /* the profile EN_BIRIKYU (its build first) and the unit's data after it */
#define ENB_RO_E1A0         0x80ACE1A0u /* (daEnBirikyu_c's rodata, by use) */
#define ENB_SID_ATTACK      0x80B124F8u /* daEnBirikyu_c StateID_Attack (sFStateID_c, its static init) */
#define ENB_SID_WAIT        0x80B124B8u /* daEnBirikyu_c StateID_Wait (sFStateID_c, its static init) */
#define ENB_VTABLE          0x80ADA5F8u /* daEnBirikyu_c's vtable */
#define EN_RO_E090          0x80ACE090u /* (daEnBigpileUpper_c's rodata, by use) */
#define EN_VTABLE           0x80AD9DE8u /* daEnBigpileUpper_c's vtable */
#define FN_EBH_B2EC0        0x809B2EC0u /* ebh_b2ec0 (a function pointer) */
#define FN_EBH_NOOP_B2EB0   0x809B2EB0u /* ebh_noop_b2eb0 (a function pointer) */
#define F_0                 0x80ACDA70u /* 0f */
#define F_0_1               0x80ACE118u /* 0.1f */
#define F_0_125             0x80ACE1E0u /* 0.125f */
#define F_0_4               0x80ACDC30u /* 0.4f */
#define F_0_5               0x80ACDC48u /* 0.5f */
#define F_0_5_C1C4          0x8042C1C4u /* 0.5f */
#define F_0_DBC8            0x80ACDBC8u /* 0f */
#define F_0_DD08            0x80ACDD08u /* 0f */
#define F_0_DDCC            0x80ACDDCCu /* 0f */
#define F_0_E178            0x80ACE178u /* 0f */
#define F_0_E1A0            0x80ACE1A0u /* 0f */
#define F_0_E260            0x80ACE260u /* 0f */
#define F_0_E26C            0x80ACE26Cu /* 0f */
#define F_1                 0x80ACDA74u /* 1f */
#define F_10                0x8042C5C8u /* 10f */
#define F_1024              0x80ACDD44u /* 1024f */
#define F_10_DDDC           0x80ACDDDCu /* 10f */
#define F_128               0x80ACDB80u /* 128f */
#define F_16                0x80ACE288u /* 16f */
#define F_1_2               0x80ACDDF0u /* 1.2f */
#define F_1_DBC4            0x80ACDBC4u /* 1f */
#define F_1_DD40            0x80ACDD40u /* 1f */
#define F_1_E174            0x80ACE174u /* 1f */
#define F_1_E1D8            0x80ACE1D8u /* 1f */
#define F_1_E270            0x80ACE270u /* 1f */
#define F_224               0x80ACDF44u /* 224f */
#define F_224_E008          0x80ACE008u /* 224f */
#define F_224_E070          0x80ACE070u /* 224f */
#define F_224_E110          0x80ACE110u /* 224f */
#define F_224_E17C          0x80ACE17Cu /* 224f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_27                0x80ACDE00u /* 27f */
#define F_3                 0x80ACDED8u /* 3f */
#define F_4_5               0x80ACDB20u /* 4.5f */
#define F_5                 0x80ACDB1Cu /* 5f */
#define F_512               0x80ACE180u /* 512f */
#define F_5500              0x80ACDE04u /* 5500f */
#define F_5500_E190         0x80ACE190u /* 5500f */
#define F_5800              0x80ACDDD8u /* 5800f */
#define F_8                 0x80ACE1D4u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_E28C            0x80ACE28Cu /* 8f */
#define F_M0_1              0x80ACDC44u /* -0.1f */
#define F_M3                0x80ACDEE0u /* -3f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x809B1F00: the profile's build (EN_BIG_HANACHAN): new daEnBigHanachan_c, its constructor inlined (the vtable 0x80AD7F18) */
static void ebh_build(GM_CTX) {
    I2_FN(0x809B1F00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(3) = 2360;
    BL(0x809B1F1Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B1F2Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EBH_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809B1F40u, __ct__16dHeapAllocator_cFv_80069020);
        LFS(2, R(29) + 180);
        NV_R(30, 0);
        LFS(1, R(29) + 176);
        LFS(0, R(29) + 172);
        R(4) = D_803158D8;
        NV_R(31, R(29) + 1348);
        STFS(sp + 16, 0);
        R(3) = R(31) + 8;
        gm_set_u32(R(29) + 1348, R(4));
        STFS(sp + 20, 1);
        STFS(sp + 24, 2);
        STFS(sp + 40, 0);
        STFS(sp + 44, 1);
        STFS(sp + 48, 2);
        STFS(sp + 28, 0);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        st16(base, sp + 8, R(30));
        st16(base, sp + 10, R(30));
        st16(base, sp + 12, R(30));
        gm_set_u32(R(29) + 1352, R(30));
        BL(0x809B1F9Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(31) + 72);
        R(3) = R(27);
        BL(0x809B1FA8u, hle___ct__Q23m3d6fanm_cFv);
        LFS(0, sp + 28);
        R(3) = EBH_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        LFS(1, sp + 32);
        R(0) = (int16_t)R(30);
        STFS(R(31) + 128, 0);
        R(4) = (int16_t)R(30);
        LFS(0, sp + 36);
        R(3) = R(31) + 196;
        STFS(R(31) + 132, 1);
        STFS(R(31) + 136, 0);
        st16(base, (R(31) + 140), R(0));
        R(0) = (int16_t)R(30);
        st16(base, (R(31) + 142), R(4));
        st16(base, (R(31) + 144), R(0));
        BL(0x809B1FECu, hle___ct__13ActivePhysicsFv);
        R(3) = R(31) + 360;
        BL(0x809B1FF4u, hle___ct__13ActivePhysicsFv);
        gm_set_u32(R(31) + 548, R(29));
        R(0) = 1;
        R(3) = 0x80AD0000u;
        R(5) = 0x80430000u;
        gm_set_u32(R(31) + 552, R(0));
        R(4) = R(31) + 128;
        LFS(0, F_0);
        R(3) = R(31);
        st16(base, (R(31) + 560), R(30));
        LFS(1, F_10);
        R(5) = R(31) + 140;
        STFS(R(31) + 564, 0);
        gm_set_u32(R(31) + 568, R(30));
        BL(0x809B202Cu, fn_800B6830);
        NV_R(27, R(31) + 632);
        R(3) = D_8031588C;
        gm_set_u32(R(31) + 0, R(3));
        R(3) = R(27);
        BL(0x809B2044u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(28, R(31) + 688);
        R(3) = EBH_M3D_BANM_VT_8198;
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(28);
        BL(0x809B205Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(28) + 0, R(3));
        R(4) = D_803157D8;
        gm_set_u32(R(28) + 276, R(30));
        R(3) = D_80315828;
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(31) + 0, R(4));
        gm_set_u32(R(31) + 984, R(3));
        gm_set_u32(R(31) + 988, R(31));
        gm_set_u32(R(31) + 992, R(30));
        gm_set_u32(R(29) + 2348, R(30));
        gm_set_u32(R(29) + 2352, R(30));
        gm_set_u8(R(29) + 2356, (uint8_t)R(30));
        gm_set_u8(R(29) + 2357, (uint8_t)R(30));
    }
    R(11) = sp + 80;
    R(3) = R(29);
}

/* 0x809B20D0: an m3d::banm_c member's destructor (this, flags; vtable 0x80AD8198) (by use) */
static void ebh_m3d_banm_dtor(GM_CTX) {
    I2_FN(0x809B20D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809B20FCu, hle___dt__Q23m3d6fanm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809B210Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809B2170: daEnBigHanachan_c::create (vtable 0x80AD7F18 + 0x8) */
static void ebh_create(GM_CTX) {
    I2_FN(0x809B2170u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(6) = 1;
    LFS(0, F_256);
    R(5) = 4;
    NV_R(31, EBH_RO_DA70);
    LFS(3, F_80);
    NV_R(30, R(3));
    LFS(1, R(31) + 148);
    LFS(4, R(31) + 152);
    FS(5, F(1) + F(0));
    LFS(0, R(31) + 160);
    FS(3, F(4) + F(3));
    R(0) = gm_u32(R(3) + 1276);
    LFS(7, R(31) + 140);
    LFS(6, R(31) + 144);
    LFS(2, R(31) + 0);
    R(0) = R(0) | 0x1000000u;
    LFS(1, R(31) + 156);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u32(R(3) + 1344, R(5));
    STFS(R(3) + AC_ACCEL_Y, 7);
    STFS(R(3) + AC_SPEED_MAX_Y, 6);
    gm_set_u32(R(3) + 1276, R(0));
    STFS(sp + 8, 5);
    STFS(sp + 12, 5);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    STFS(R(3) + 824, 5);
    STFS(R(3) + 828, 5);
    STFS(R(3) + 832, 3);
    STFS(R(3) + 836, 3);
    BL(0x809B221Cu, hle_fn_3_F4B0);
    R(3) = R(30);
    BL(0x809B2224u, hle_fn_3_104A0);
    R(3) = R(30);
    BL(0x809B222Cu, hle_fn_3_10130);
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 156);
    R(3) = R(30);
    STFS(R(30) + 208, 1);
    R(4) = EBH_SID_DUSH;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B225Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B2280: not read further (by use): calls fn_8016A960, ebh_b22f0, ebh_b2590, ebh_b2e50, fn_8016A9B0 */
static void ebh_b2280(GM_CTX) {
    I2_FN(0x809B2280u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B22B4u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x809B22BCu, hle_fn_3_F520);
    R(3) = R(31);
    BL(0x809B22C4u, hle_fn_3_F7C0);
    R(3) = R(31);
    BL(0x809B22CCu, hle_fn_3_10080);
    R(3) = R(31) + 1316;
    BL(0x809B22D4u, hle_fn_8016A9B0);
}

/* 0x809B22F0: not read further (by use): calls __nw__FUl, __ct__Q23m3d5mdl_cFv, __ct__Q23m3d6fanm_cFv, __ct__13ActivePhysicsFv, fn_800B6830, __ct__12mAllocator_cFv; fields + 840, + 1344, + 1476, + 1480, + 1484, + 1488, + 1490, + 1492 */
static void ebh_b22f0(GM_CTX) {
    I2_FN(0x809B22F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(0) = gm_u8(R(3) + 840);
    NV_R(29, 0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, R(3) + 1484);
    R(6) = EBH_RO_DA70;
    R(4) = EBH_BSS_1E68;
    R(5) = (int16_t)ld16(base, (R(4) + R(0)));
    R(4) = R(6) + 4;
    LFS(1, R(3) + 1480);
    LFS(0, R(3) + 1476);
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    st16(base, sp + 32, R(29));
    NV_R(25, R(3));
    LFS(29, R(6) + 164);
    NV_R(27, R(3) + 1348);
    st16(base, sp + 36, R(29));
    NV_R(30, D_803158D8);
    LFS(30, R(6) + 0);
    NV_R(31, EBH_DATA_5DC0);
    st16(base, (R(3) + 1488), R(29));
    NV_R(20, D_80315840);
    LFS(31, R(6) + 168);
    NV_R(21, D_803295D8);
    st16(base, (R(3) + 1490), R(5));
    NV_R(22, D_80329548);
    LFS(28, R(4) + 32);
    NV_R(23, D_80315770);
    st16(base, (R(3) + 1492), R(29));
    NV_R(24, D_803157C0);
    NV_R(26, 0);
    NV_R(18, 1);
    st16(base, sp + 34, R(0));
    NV_R(19, 0x80430000u);
    STFS(sp + 76, 0);
    STFS(sp + 80, 1);
    STFS(sp + 84, 2);
    for (;;) {
        R(0) = gm_u32(R(25) + 1344);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, sp + 84);
        R(3) = 648;
        FS(0, F(0) - F(29));
        STFS(sp + 84, 0);
        BL(0x809B23F0u, __nw__FUl_802B9210);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 0, R(30));
            LFS(0, sp + 84);
            LFS(1, sp + 80);
            LFS(2, sp + 76);
            R(5) = (int16_t)ld16(base, sp + 32);
            R(4) = (int16_t)ld16(base, sp + 34);
            R(0) = (int16_t)ld16(base, sp + 36);
            gm_set_u32(R(3) + 4, R(29));
            R(3) = R(3) + 8;
            STFS(sp + 64, 2);
            STFS(sp + 68, 1);
            STFS(sp + 72, 0);
            st16(base, sp + 24, R(5));
            st16(base, sp + 26, R(4));
            st16(base, sp + 28, R(0));
            STFS(sp + 40, 2);
            STFS(sp + 44, 1);
            STFS(sp + 48, 0);
            st16(base, sp + 8, R(5));
            st16(base, sp + 10, R(4));
            st16(base, sp + 12, R(0));
            STFS(sp + 52, 2);
            STFS(sp + 56, 1);
            STFS(sp + 60, 0);
            st16(base, sp + 16, R(5));
            st16(base, sp + 18, R(4));
            st16(base, sp + 20, R(0));
            BL(0x809B246Cu, hle___ct__Q23m3d5mdl_cFv);
            NV_R(17, R(28) + 72);
            R(3) = R(17);
            BL(0x809B2478u, hle___ct__Q23m3d6fanm_cFv);
            gm_set_u32(R(17) + 0, R(31));
            R(3) = R(28) + 196;
            LFS(0, sp + 52);
            STFS(R(28) + 128, 0);
            LFS(0, sp + 56);
            STFS(R(28) + 132, 0);
            LFS(0, sp + 60);
            STFS(R(28) + 136, 0);
            R(0) = (int16_t)ld16(base, sp + 16);
            st16(base, (R(28) + 140), R(0));
            R(0) = (int16_t)ld16(base, sp + 18);
            st16(base, (R(28) + 142), R(0));
            R(0) = (int16_t)ld16(base, sp + 20);
            st16(base, (R(28) + 144), R(0));
            BL(0x809B24B4u, hle___ct__13ActivePhysicsFv);
            R(3) = R(28) + 360;
            BL(0x809B24BCu, hle___ct__13ActivePhysicsFv);
            gm_set_u32(R(28) + 548, R(25));
            R(3) = R(28);
            LFS(1, R(19) - 14904);
            R(4) = R(28) + 128;
            gm_set_u32(R(28) + 552, R(18));
            R(5) = R(28) + 140;
            st16(base, (R(28) + 560), R(29));
            STFS(R(28) + 564, 30);
            gm_set_u32(R(28) + 568, R(29));
            BL(0x809B24E4u, fn_800B6830);
            gm_set_u32(R(28) + 0, R(20));
            R(3) = R(28) + 588;
            gm_set_u32(R(28) + 572, R(29));
            gm_set_u32(R(28) + 576, R(21));
            gm_set_u32(R(28) + 580, R(29));
            gm_set_u32(R(28) + 584, R(29));
            BL(0x809B2500u, hle___ct__12mAllocator_cFv);
            gm_set_u32(R(28) + 576, R(22));
            gm_set_u32(R(28) + 616, R(29));
            STFS(R(28) + 620, 31);
            gm_set_u32(R(28) + 624, R(26));
            gm_set_u8(R(28) + 628, (uint8_t)R(29));
            gm_set_u8(R(28) + 629, (uint8_t)R(29));
            st16(base, (R(28) + 630), R(29));
            gm_set_u32(R(28) + 0, R(23));
            gm_set_u32(R(28) + 632, R(24));
            gm_set_u32(R(28) + 636, R(28));
            gm_set_u32(R(28) + 640, R(29));
            gm_set_u32(R(28) + 644, R(29));
        }
        STFS(R(28) + 564, 28);
        NV_R(26, R(26) + 1);
        gm_set_u32(R(27) + 568, R(28));
        NV_R(27, R(28));
    }
    R(11) = sp + 160;
}

/* 0x809B2590: not read further (by use): calls fn_800B6A70; fields + 1344 */
static void ebh_b2590(GM_CTX) {
    I2_FN(0x809B2590u);
    gptr sp = gm_frame_sp;
    R(4) = EBH_RO_DA74;
    LFS(4, R(4) + 12);
    NV_R(31, sp + 8);
    LFS(3, R(4) + 16);
    NV_R(30, R(3) + 1348);
    LFS(2, R(4) + 20);
    NV_R(29, 0);
    LFS(1, R(4) + 24);
    LFS(0, R(4) + 28);
    NV_R(28, R(3));
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    for (;;) {
        R(3) = gm_u32(R(28) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(4) = R(28) + 1316;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 0);
        R(3) = R(30);
        BL(0x809B2614u, fn_800B6A70);
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
}

/* 0x809B2650: daEnBigHanachan_c::execute (vtable 0x80AD7F18 + 0x20) */
static void ebh_execute(GM_CTX) {
    I2_FN(0x809B2650u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = EBH_RO_DA74;
        LFS(0, R(4) + 4);
        R(4) = R(5) + 32528;
        STFS(EBH_DATA_7F10, 0);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(4) + 4, 0);
    } else {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        LFS(0, F_1);
        R(4) = R(5) + 32528;
        STFS(EBH_DATA_7F10, 0);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(4) + 4, 0);
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B26C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809B26C8u, hle_fn_3_10540);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809B26D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B26F0: daEnBigHanachan_c::postExecute (vtable 0x80AD7F18 + 0x28) */
static void ebh_postExecute(GM_CTX) {
    I2_FN(0x809B26F0u);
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
            BL(0x809B2730u, hle_clear__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            BL(0x809B2738u, hle_clear__13ActivePhysicsFv);
            NV_R(31, gm_u32(R(31) + 568));
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x809B275Cu, hle_afterExecute__5dEn_cFi);
}

/* 0x809B2780: daEnBigHanachan_c::draw (vtable 0x80AD7F18 + 0x2C) */
static void ebh_draw(GM_CTX) {
    I2_FN(0x809B2780u);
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
        BL(0x809B27CCu, fn_800B6530);
        R(3) = R(31);
        BL(0x809B27D4u, fn_800B6520);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809B2810: daEnBigHanachan_c::deleteReady (vtable 0x80AD7F18 + 0x38) */
static void ebh_deleteReady(GM_CTX) {
    return;
}

/* 0x809B2820: daEnBigHanachan_c::doDelete (vtable 0x80AD7F18 + 0x14) */
static void ebh_doDelete(GM_CTX) {
    I2_FN(0x809B2820u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x809B2840u, hle_fn_8016A5D0);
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
            { ctx->lr = 0x809B286Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 72);
            R(3) = R(31) + 72;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B2880u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 8);
            R(3) = R(31) + 8;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B2894u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + 196;
            BL(0x809B289Cu, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(31) + 360;
            BL(0x809B28A4u, hle_removeFromList__13ActivePhysicsFv);
            NV_R(31, gm_u32(R(31) + 568));
            NV_R(30, R(30) + 1);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B28E0: daEnBigHanachan_c::FumiJumpSet (vtable 0x80AD7F18 + 0x24C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_FumiJumpSet(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_5);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x809B28F0: daEnBigHanachan_c::YoshiFumiJumpSet (vtable 0x80AD7F18 + 0x258; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_YoshiFumiJumpSet(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_5);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x809B2900: daEnBigHanachan_c::Normal_VsPlHitCheck (vtable 0x80AD7F18 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809B2900u);
    NV_R(31, R(3));
    NV_R(28, R(4));
    R(0) = gm_u8(R(5) + 45);
    R(3) = gm_u8(R(5) + 161);
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    NV_R(30, gm_u32(R(5) + 4));
    R(0) = R(3) | 0x2u;
    gm_set_u8(R(5) + 161, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B295Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        NV_R(30, 28);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2974u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        st16(base, (R(3) + 1284), R(30));
        return;
    }
    R(0) = gm_u32(R(4) + 24);
    NV_R(29, 0);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30) + 492;
        BL(0x809B29A4u, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            BL(0x809B29B4u, hle_bottom__13ActivePhysicsFv);
            LFS(0, R(30) + 176);
            if (wm_fge(GM_PASS, 0, 1)) {
                NV_R(29, 1);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 548);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B29E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 588);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B29FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        R(4) = R(30);
        BL(0x809B2A08u, hle_fn_80096CA0);
        R(3) = R(30);
        NV_R(30, 10);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        st16(base, (R(3) + 1284), R(30));
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        NV_R(30, 28);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        st16(base, (R(3) + 1284), R(30));
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B2B00: daEnBigHanachan_c::boyonBegin (vtable 0x80AD7F18 + 0x224; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_boyonBegin(GM_CTX) {
    return;
}

/* 0x809B2B10: daEnBigHanachan_c::Normal_VsYoshiHitCheck (vtable 0x80AD7F18 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809B2B10u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(5) + 161);
    NV_R(31, gm_u32(R(5) + 4));
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(5) + 161, (uint8_t)R(0));
    R(0) = gm_u32(R(4) + 24);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31) + 492;
        BL(0x809B2B5Cu, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            BL(0x809B2B6Cu, hle_bottom__13ActivePhysicsFv);
            LFS(0, R(31) + 176);
            if (wm_fge(GM_PASS, 0, 1)) {
                NV_R(30, 1);
            }
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 548);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 600);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28);
        R(4) = R(31);
        BL(0x809B2BC0u, hle_fn_80096D00);
        R(3) = R(31);
        NV_R(31, 10);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(28) + R(0);
        st16(base, (R(3) + 1284), R(31));
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(28);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        NV_R(31, 28);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(28) + R(0);
        st16(base, (R(3) + 1284), R(31));
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2C6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(28);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B2CB0: daEnBigHanachan_c::allEnemyDeathEffSet (vtable 0x80AD7F18 + 0xB0) */
static void ebh_allEnemyDeathEffSet(GM_CTX) {
    I2_FN(0x809B2CB0u);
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
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B2CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x809B2D20: daEnBigHanachan_c::hitCallback_Star (vtable 0x80AD7F18 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Star(GM_CTX) {
    R(3) = 0;
}

/* 0x809B2D30: daEnBigHanachan_c::hitCallback_HipAttk (vtable 0x80AD7F18 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809B2D30u);
    gptr sp = gm_frame_sp;
    R(6) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(6) + 172;
    NV_R(30, gm_u32(R(5) + 4));
    BL(0x809B2D60u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 351;
    R(6) = 0;
    BL(0x809B2D74u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(30) + 96);
    R(4) = 0x80AD0000u;
    LFS(1, F_4_5);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    LFS(2, R(30) + 268);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2DA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B2DC0: daEnBigHanachan_c::hitCallback_Spin (vtable 0x80AD7F18 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Spin(GM_CTX) {
    I2_FN(0x809B2DC0u);
    gptr sp = gm_frame_sp;
    R(6) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(6) + 172;
    NV_R(30, gm_u32(R(5) + 4));
    BL(0x809B2DF0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 351;
    R(6) = 0;
    BL(0x809B2E04u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(30) + 96);
    R(4) = 0x80AD0000u;
    LFS(1, F_4_5);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    LFS(2, R(30) + 268);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809B2E30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B2E50: not read further (by use): calls __nwa__FUl, __construct_new_array */
static void ebh_b2e50(GM_CTX) {
    I2_FN(0x809B2E50u);
    R(0) = 400;
    R(4) = ((int32_t)R(0) * 28);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2344, R(0));
    R(3) = R(4) + 16;
    BL(0x809B2E78u, __nwa__FUl_802B9250);
    R(4) = FN_EBH_NOOP_B2EB0;
    R(6) = 28;
    R(5) = FN_EBH_B2EC0;
    R(7) = 400;
    BL(0x809B2E94u, __construct_new_array_802DC7E0);
    gm_set_u32(R(31) + 2348, R(3));
}

/* 0x809B2EB0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebh_noop_b2eb0(GM_CTX) {
    return;
}

/* 0x809B2EC0: not read further (by use): calls __dl__FPv */
static void ebh_b2ec0(GM_CTX) {
    I2_FN(0x809B2EC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809B2EE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809B2F00: not read further (by use): calls checkGround__5dBc_cFPC7mVec3_cPfUcUcSc, sqrt__Q23EGG7Math_f_Ff, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, getSakaAngle__5dBc_cFUc ..; fields + 172, + 176, + 180, + 840, + 911, + 1476, + 1480, + 1484 */
static void ebh_b2f00(GM_CTX) {
    I2_FN(0x809B2F00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80AD0000u;
    LFS(3, R(3) + 1484);
    LFS(0, F_0);
    NV_R(26, R(3));
    LFS(2, R(3) + 1480);
    R(4) = sp + 8;
    LFS(1, R(3) + 1476);
    R(6) = 1;
    R(9) = (int16_t)ld16(base, (R(3) + 1488));
    R(7) = -1;
    R(8) = (int16_t)ld16(base, (R(3) + 1490));
    R(0) = (int16_t)ld16(base, (R(3) + 1492));
    STFS(sp + 76, 1);
    R(5) = gm_u8(R(3) + 911);
    STFS(sp + 44, 2);
    STFS(sp + 60, 3);
    st16(base, sp + 32, R(9));
    st16(base, sp + 34, R(8));
    st16(base, sp + 36, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    R(3) = R(3) + AC_POS_X;
    BL(0x809B2F78u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 8);
        STFS(R(26) + AC_POS_Y, 0);
    }
    R(5) = gm_u8(R(26) + 840);
    R(0) = gm_u32(R(26) + 2344);
    R(3) = 0x80AD0000u;
    R(5) = R(5) ^ 0x1u;
    LFS(1, R(26) + AC_POS_Z);
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = EBH_DATA_7F10;
    LFS(0, R(4) + R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(26) + AC_POS_Y);
    NV_R(27, 0);
    LFS(3, R(26) + AC_POS_X);
    LFS(31, F_0);
    LFS(5, R(26) + AC_POS_Y);
    LFS(4, R(26) + AC_POS_X);
    STFS(sp + 64, 3);
    NV_R(28, gm_u32(R(26) + 2348));
    STFS(sp + 68, 2);
    STFS(sp + 72, 1);
    STFS(R(26) + AC_SPEED_X, 0);
    STFS(R(26) + AC_SPEED_Y, 31);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    if (CR_BIT(ctx, 1)) {
        NV_R(29, (int16_t)ld16(base, sp + 32));
        NV_R(30, (int16_t)ld16(base, sp + 34));
        NV_R(31, (int16_t)ld16(base, sp + 36));
        for (;;) {
            R(0) = gm_u32(R(26) + 2344);
            if (CMPS(R(27), R(0)) >= 0) break;
            GM_LOOP();
            LFS(3, R(26) + AC_POS_Y);
            LFS(2, R(26) + AC_POS_X);
            LFS(1, sp + 24);
            LFS(0, sp + 28);
            STFS(R(28) + 0, 2);
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(3));
            STFS(R(28) + 4, 3);
            FS(1, F(1) * F(1));
            st16(base, (R(28) + 8), R(29));
            FS(0, F(0) * F(0));
            st16(base, (R(28) + 10), R(30));
            FS(1, F(1) + F(0));
            STFS(sp + 16, 2);
            STFS(sp + 20, 3);
            st16(base, (R(28) + 12), R(31));
            BL(0x809B3040u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            STFS(R(28) + 16, 1);
            R(3) = R(26);
            LFS(1, R(28) + 0);
            LFS(0, R(28) + 4);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x809B305Cu, hle_HandleYSpeed);
            R(3) = R(26);
            BL(0x809B3064u, hle_doSpriteMovement);
            R(3) = R(26) + 492;
            BL(0x809B306Cu, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                STFS(R(26) + AC_SPEED_Y, 31);
            }
            R(4) = gm_u8(R(26) + 840);
            R(3) = R(26) + 492;
            BL(0x809B3084u, getSakaAngle__5dBc_cFUc_800708C0);
            st16(base, (R(28) + 24), R(3));
            R(3) = R(26) + 492;
            R(4) = gm_u8(R(26) + 840);
            BL(0x809B3094u, getSakaUpDown__5dBc_cFUc_80070820);
            gm_set_u32(R(28) + 20, R(3));
            NV_R(28, R(28) + 28);
            NV_R(27, R(27) + 1);
        }
    }
    LFS(2, sp + 64);
    LFS(1, sp + 68);
    LFS(0, sp + 72);
    STFS(R(26) + AC_POS_X, 2);
    STFS(R(26) + AC_POS_Y, 1);
    STFS(R(26) + AC_POS_Z, 0);
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 112;
}

/* 0x809B30F0: not read further (by use): calls sqrt__Q23EGG7Math_f_Ff, getSakaAngle__5dBc_cFUc, getSakaUpDown__5dBc_cFUc; fields + 840, + 1476, + 1480, + 1484, + 1488, + 1490, + 1492, + 2344 */
static void ebh_b30f0(GM_CTX) {
    I2_FN(0x809B30F0u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2344);
    R(6) = gm_u32(R(3) + 2348);
    R(4) = R(5) - 1;
    R(0) = R(5) - 2;
    R(4) = ((int32_t)R(4) * 28);
    R(0) = ((int32_t)R(0) * 28);
    R(5) = R(6) + R(4);
    R(6) = R(6) + R(0);
    for (;;) {
        R(4) = gm_u32(R(3) + 2344);
        R(0) = R(4) - 1;
        if (CMPS(R(7), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(6) + 0);
        R(7) = R(7) + 1;
        STFS(R(5) + 0, 0);
        LFS(0, R(6) + 4);
        STFS(R(5) + 4, 0);
        R(0) = (int16_t)ld16(base, (R(6) + 8));
        st16(base, (R(5) + 8), R(0));
        R(0) = (int16_t)ld16(base, (R(6) + 10));
        st16(base, (R(5) + 10), R(0));
        R(0) = (int16_t)ld16(base, (R(6) + 12));
        st16(base, (R(5) + 12), R(0));
        LFS(0, R(6) + 16);
        STFS(R(5) + 16, 0);
        R(0) = gm_u32(R(6) + 20);
        gm_set_u32(R(5) + 20, R(0));
        R(0) = (int16_t)ld16(base, (R(6) + 24));
        R(6) = R(6) - 28;
        st16(base, (R(5) + 24), R(0));
        R(5) = R(5) - 28;
    }
    NV_R(30, gm_u32(R(3) + 2348));
    LFS(5, R(3) + 1484);
    LFS(4, R(3) + 1480);
    LFS(3, R(3) + 1476);
    FS(0, F(5) - F(5));
    LFS(7, R(30) + 32);
    LFS(6, R(30) + 28);
    R(5) = (int16_t)ld16(base, (R(3) + 1488));
    FS(8, F(4) - F(7));
    FS(1, F(3) - F(6));
    R(4) = (int16_t)ld16(base, (R(3) + 1490));
    R(0) = (int16_t)ld16(base, (R(3) + 1492));
    FS(2, F(0) * F(0));
    FS(0, F(8) * F(8));
    STFS(R(30) + 0, 3);
    FS(1, F(1) * F(1));
    STFS(R(30) + 4, 4);
    st16(base, (R(30) + 8), R(5));
    FS(0, F(1) + F(0));
    st16(base, (R(30) + 10), R(4));
    FS(1, F(2) + F(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    st16(base, sp + 16, R(5));
    st16(base, sp + 18, R(4));
    st16(base, sp + 20, R(0));
    STFS(sp + 24, 6);
    STFS(sp + 28, 7);
    STFS(sp + 32, 5);
    STFS(sp + 8, 3);
    STFS(sp + 12, 4);
    st16(base, (R(30) + 12), R(0));
    BL(0x809B3214u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    STFS(R(30) + 16, 1);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809B3224u, getSakaAngle__5dBc_cFUc_800708C0);
    st16(base, (R(30) + 24), R(3));
    R(3) = R(31) + 492;
    R(4) = gm_u8(R(31) + 840);
    BL(0x809B3234u, getSakaUpDown__5dBc_cFUc_80070820);
    gm_set_u32(R(30) + 20, R(3));
    R(0) = gm_u8(R(31) + 840);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(30) + 24));
        R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
        R(0) = R(3) - R(0);
        st16(base, (R(30) + 24), R(0));
    }
}

/* 0x809B3270: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, fn_800B66F0, fn_800B6790; fields + 1344 */
static void ebh_b3270(GM_CTX) {
    I2_FN(0x809B3270u);
    R(6) = 0;
    NV_R(31, EBH_RO_DA70);
    R(5) = R(31) + 44;
    R(7) = R(31) + 56;
    NV_R(28, R(3));
    R(4) = R(28);
    R(3) = R(3) + 492;
    BL(0x809B32B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    NV_R(30, R(28) + 1348);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(28) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(31) + 68;
        BL(0x809B32C8u, fn_800B66F0);
        R(3) = R(30);
        R(4) = R(31) + 104;
        BL(0x809B32D4u, fn_800B6790);
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
}

/* 0x809B3310: not read further (by use): no calls; fields + 1344 */
static void ebh_b3310(GM_CTX) {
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

/* 0x809B33A0: daEnBigHanachan_c::removeCc (vtable 0x80AD7F18 + 0x98) */
static void ebh_removeCc(GM_CTX) {
    I2_FN(0x809B33A0u);
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) + 196;
        BL(0x809B33D0u, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(31) + 360;
        BL(0x809B33D8u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, gm_u32(R(31) + 568));
        NV_R(30, R(30) + 1);
    }
}

/* 0x809B3410: not read further (by use): calls fn_800B69F0, setCurrentFrame__Q23m3d6fanm_cFf; fields + 1344 */
static void ebh_b3410(GM_CTX) {
    I2_FN(0x809B3410u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(29, R(3) + 1348);
    NV_R(28, 0);
    NV_R(30, 0x80AE0000u);
    NV_R(31, 0x80AD0000u);
    for (;;) {
        R(3) = gm_u32(R(27) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        LFS(1, R(31) - 9616);
        R(3) = R(29);
        R(4) = R(30) - 32032;
        BL(0x809B344Cu, fn_800B69F0);
        LFS(1, R(31) - 9616);
        R(3) = R(29) + 72;
        BL(0x809B3458u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(29, gm_u32(R(29) + 568));
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 32;
}

/* 0x809B3490: daEnBigHanachan_c::initializeState_Dush (its StateID's, sinit) */
static void ebh_initializeState_Dush(GM_CTX) {
    I2_FN(0x809B3490u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_0);
    NV_R(28, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    BL(0x809B34C8u, hle_fn_3_10640);
    NV_R(30, R(28) + 1348);
    R(3) = EBH_RO_DA74;
    NV_R(31, sp + 8);
    LFS(4, R(3) + 12);
    NV_R(29, 0);
    LFS(3, R(3) + 16);
    LFS(2, R(3) + 20);
    LFS(1, R(3) + 24);
    LFS(0, R(3) + 28);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    for (;;) {
        R(3) = gm_u32(R(28) + 1344);
        R(0) = R(3) + 1;
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        LFS(1, R(31) + 0);
        R(3) = R(30);
        BL(0x809B3514u, fn_800B6A70);
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
}

/* 0x809B3550: daEnBigHanachan_c::finalizeState_Dush (its StateID's, sinit) */
static void ebh_finalizeState_Dush(GM_CTX) {
    return;
}

/* 0x809B3560: daEnBigHanachan_c::executeState_Dush (its StateID's, sinit) */
static void ebh_executeState_Dush(GM_CTX) {
    I2_FN(0x809B3560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(12) = gm_u32(R(3) + 1348);
    NV_R(28, R(3));
    R(4) = 0;
    R(12) = gm_u32(R(12) + 44);
    NV_R(31, EBH_RO_DA70);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809B35A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(28) + 840);
    R(4) = EBH_DATA_7F10;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + R(0));
    STFS(R(28) + AC_SPEED_X, 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 200);
        FS(0, F(1) * F(0));
        STFS(R(28) + AC_SPEED_X, 0);
    }
    R(3) = R(28);
    BL(0x809B35DCu, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x809B35E4u, hle_doSpriteMovement);
    R(3) = R(28) + 492;
    BL(0x809B35ECu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 0);
        STFS(R(28) + AC_SPEED_Y, 0);
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x809B3608u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(28) + 840);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
    }
    LFS(2, R(28) + AC_POS_X);
    R(3) = R(28);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + AC_POS_Z);
    STFS(R(28) + 1476, 2);
    STFS(R(28) + 1480, 1);
    STFS(R(28) + 1484, 0);
    BL(0x809B363Cu, hle_fn_3_10320);
    R(3) = gm_u32(R(28) + 2348);
    LFS(3, R(3) + 0);
    LFS(2, R(3) + 28);
    LFS(1, R(3) + 4);
    LFS(0, R(3) + 32);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    BL(0x809B365Cu, hle_fn_801611C0);
    R(0) = gm_u8(R(28) + 840);
    R(4) = (int16_t)R(3);
    if (CMPU(R(0), 0x1u) == 0) {
        { uint32_t a_ = R(4); R(0) = 0xFFFF8000u - a_; ctx->xer_ca = 0xFFFF8000u >= a_; }
        R(4) = (int16_t)R(0);
    }
    R(3) = R(28) + 1348;
    BL(0x809B367Cu, fn_800B7510);
    R(0) = gm_u8(R(28) + 2357);
    R(4) = sp + 8;
    gm_set_u8(R(28) + 2356, (uint8_t)R(0));
    LFS(0, R(31) + 0);
    STFS(sp + 8, 0);
    LFS(2, R(31) + 204);
    LFS(0, R(28) + AC_POS_Y);
    LFS(1, R(28) + AC_POS_X);
    FS(2, F(2) + F(0));
    R(3) = gm_u8(R(28) + 911);
    BL(0x809B36A8u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(28) + 2357, (uint8_t)R(0));
    } else {
        LFS(1, R(31) + 204);
        R(0) = 0;
        LFS(0, R(28) + AC_POS_Y);
        R(4) = sp + 8;
        gm_set_u8(R(28) + 2357, (uint8_t)R(0));
        FS(2, F(1) + F(0));
        LFS(1, R(28) + AC_POS_X);
        R(3) = gm_u8(R(28) + 911);
        BL(0x809B36E0u, fn_80075560);
    }
    R(3) = gm_u8(R(28) + 2357);
    R(0) = gm_u8(R(28) + 2356);
    if (CMPU(R(3), R(0)) != 0) {
        LFS(2, sp + 8);
        LFS(0, R(31) + 0);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(28) + AC_POS_X);
            R(3) = 0x80430000u;
            LFS(1, R(31) + 208);
            R(4) = sp + 60;
            STFS(sp + 60, 0);
            R(7) = sp + 48;
            LFS(0, R(31) + 212);
            R(6) = -1;
            STFS(sp + 64, 2);
            R(3) = gm_u32(R(3) - 24856);
            STFS(sp + 68, 1);
            R(0) = gm_u8(R(28) + 911);
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            STFS(sp + 48, 0);
            R(5) = R(0) | 0x6u;
            STFS(sp + 52, 0);
            STFS(sp + 56, 0);
            BL(0x809B3748u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(28) + AC_POS_X;
            BL(0x809B375Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(27);
            R(5) = sp + 16;
            R(4) = 643;
            R(6) = 0;
            BL(0x809B3770u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = 0x80430000u;
            LFS(1, R(28) + AC_POS_X);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 6;
            LFS(2, sp + 8);
            BL(0x809B3788u, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
    R(3) = R(28) + AC_SPEED_X;
    BL(0x809B3790u, PSVECMag_801C14C0);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = R(31) + 4;
    NV_R(30, gm_u32(R(28) + 1916));
    LFS(31, R(3) + 8);
    NV_R(29, 0);
    { uint32_t ea_ = (R(31) + 216); FU(30) = ld64(base, ea_); }
    NV_R(27, 0x43300000u);
    for (;;) {
        R(0) = gm_u32(R(28) + 1344);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 2344);
        R(0) = R(29) + 1;
        R(0) = R(0) ^ 0x80000000u;
        LFS(1, R(31) + 0);
        R(4) = gm_u32(R(28) + 2348);
        R(7) = 0;
        ctx->ctr = R(3);
        if (CMPS(R(3), 0) > 0) {
            for (;;) {
                gm_set_u32(sp + 108, R(0));
                FU(5) = FU(1);
                LFS(0, R(4) + 16);
                gm_set_u32(sp + 104, R(27));
                FS(1, F(1) + F(0));
                { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(30));
                FS(0, F(31) * F(0));
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    gm_set_u32(sp + 108, R(0));
                    R(0) = R(7) - 1;
                    FS(6, F(1) - F(5));
                    R(0) = ((int32_t)R(0) * 28);
                    gm_set_u32(sp + 104, R(27));
                    R(3) = R(30);
                    R(5) = gm_u32(R(28) + 2348);
                    R(4) = sp + 72;
                    { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                    R(6) = R(5) + R(0);
                    R(0) = ((int32_t)R(7) * 28);
                    LFS(3, R(6) + 4);
                    FS(0, F(0) - F(30));
                    LFS(1, R(6) + 0);
                    R(5) = R(5) + R(0);
                    FS(0, F(31) * F(0));
                    LFS(4, R(5) + 4);
                    LFS(2, R(5) + 0);
                    FS(4, F(4) - F(3));
                    FS(0, F(0) - F(5));
                    FS(2, F(2) - F(1));
                    STFS(sp + 44, 4);
                    FS(5, F(0) / F(6));
                    STFS(sp + 40, 2);
                    FS(2, F(2) * F(5));
                    FS(0, F(4) * F(5));
                    STFS(sp + 32, 2);
                    FS(1, F(1) + F(2));
                    STFS(sp + 36, 0);
                    FS(0, F(3) + F(0));
                    STFS(sp + 72, 1);
                    STFS(sp + 76, 0);
                    R(0) = (int16_t)ld16(base, (R(6) + 8));
                    st16(base, sp + 80, R(0));
                    R(0) = (int16_t)ld16(base, (R(6) + 10));
                    st16(base, sp + 82, R(0));
                    R(0) = (int16_t)ld16(base, (R(6) + 12));
                    st16(base, sp + 84, R(0));
                    R(0) = (int16_t)ld16(base, (R(5) - 4));
                    st16(base, sp + 96, R(0));
                    R(0) = gm_u32(R(5) - 8);
                    gm_set_u32(sp + 92, R(0));
                    R(12) = gm_u32(R(30) + 0);
                    STFS(sp + 24, 1);
                    R(12) = gm_u32(R(12) + 44);
                    STFS(sp + 28, 0);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809B38C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    break;
                }
                R(4) = R(4) + 28;
                R(7) = R(7) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
    R(11) = sp + 144;
}

/* 0x809B3910: daEnBigHanachan_c::initializeState_DieFall (vtable 0x80AD7F18 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_initializeState_DieFall(GM_CTX) {
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x809B3920: daEnBigHanachan_c::finalizeState_DieFall (vtable 0x80AD7F18 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809B3930: daEnBigHanachan_c::executeState_DieFall (vtable 0x80AD7F18 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_executeState_DieFall(GM_CTX) {
    I2_FN(0x809B3930u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809B3970u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x809B3978u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x809B3980u, hle_doSpriteMovement);
    LFS(2, R(28) + AC_POS_X);
    R(3) = R(28);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + AC_POS_Z);
    STFS(R(28) + 1476, 2);
    STFS(R(28) + 1480, 1);
    STFS(R(28) + 1484, 0);
    BL(0x809B39A0u, hle_fn_3_10320);
    R(3) = R(28) + AC_SPEED_X;
    BL(0x809B39A8u, PSVECMag_801C14C0);
    R(3) = 0x80AD0000u;
    FU(31) = FU(1);
    LFS(0, F_1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(31) = FU(0);
    }
    NV_R(30, gm_u32(R(28) + 1916));
    NV_R(31, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 1344);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        BL(0x809B39D8u, fn_800B70D0);
        FS(0, F(1) / F(31));
        R(12) = gm_u32(R(30) + 0);
        R(4) = gm_u32(R(28) + 2348);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 44);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        NV_R(31, R(31) + R(0));
        R(0) = ((int32_t)R(31) * 28);
        R(4) = R(4) + R(0);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B3A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, gm_u32(R(30) + 568));
        NV_R(29, R(29) + 1);
    }
}

/* 0x809B3A50: daEnBigHanachan_c::isQuakeDamage (vtable 0x80AD7F18 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x809B3A60: daEnBigHanachan_c::hitCallback_Ice (vtable 0x80AD7F18 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809B3A60u);
    BL(0x809B3A70u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809B3A90: daEnBigHanachan_c::hitCallback_Fire (vtable 0x80AD7F18 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809B3A90u);
    BL(0x809B3AA0u, hle_fn_80097E50);
    R(3) = 1;
}

/* 0x809B3AC0: daEnBigHanachan_c::hitCallback_Shell (vtable 0x80AD7F18 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Shell(GM_CTX) {
    R(3) = 1;
}

/* 0x809B3AD0: daEnBigHanachan_c::block_hit_init (vtable 0x80AD7F18 + 0x64) */
static void ebh_block_hit_init(GM_CTX) {
    return;
}

/* 0x809B3AE0: daEnBigHanachan_c::hitCallback_PenguinSlide (vtable 0x80AD7F18 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_PenguinSlide(GM_CTX) {
    R(3) = 1;
}

/* 0x809B3AF0: daEnBigHanachan_c::hitCallback_Screw (vtable 0x80AD7F18 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Screw(GM_CTX) {
    R(3) = 1;
}

/* 0x809B3B00: daEnBigHanachan_c::hitCallback_YoshiHipAttk (vtable 0x80AD7F18 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_YoshiHipAttk(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809B3B10: daEnBigHanachan_c::hitCallback_WireNet (vtable 0x80AD7F18 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_WireNet(GM_CTX) {
    R(3) = 1;
}

/* 0x809B3B20: daEnBigHanachan_c::hitCallback_Slip (vtable 0x80AD7F18 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x809B3B30: daEnBigHanachan_c::FumiScoreSet (vtable 0x80AD7F18 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebh_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x809B3B40: daEnBigHanachan_c::dtor (vtable 0x80AD7F18 + 0x48) */
static void ebh_dtor(GM_CTX) {
    I2_FN(0x809B3B40u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(30) = a_ + 0x2B0u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x809B3B94u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809B3BA8u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x278u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809B3BB8u, hle___dt__Q23m3d6fanm_cFv);
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31) + 196;
                R(4) = D_803158D8;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x809B3BD4u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(31) + 360;
                BL(0x809B3BDCu, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(31) + 360;
                R(4) = -1;
                BL(0x809B3BE8u, hle___dt__13ActivePhysicsFv);
                R(3) = R(31) + 196;
                R(4) = -1;
                BL(0x809B3BF4u, hle___dt__13ActivePhysicsFv);
                { uint32_t a_ = R(31); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x809B3C04u, hle___dt__Q23m3d6fanm_cFv);
                }
                R(3) = R(31) + 8;
                R(4) = -1;
                BL(0x809B3C10u, hle___dt__Q23m3d5mdl_cFv);
            }
        }
    }
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809B3C1Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809B3C28u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809B3C38u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809B3C60: the m3d::banm_c member's getType (vtable 0x80AD8198 + 0xC) (by use) */
static void ebh_m3d_banm_getType_3c60(GM_CTX) {
    R(3) = 1;
}

/* 0x809B3C70: a member's virtual (its vtable 0x80AD81C8 + 0x14) (by use) */
static void ebh_mvt81C8_14(GM_CTX) {
    return;
}

/* 0x809B3C80: a member's virtual (its vtable 0x80AD81C8 + 0x10) (by use) */
static void ebh_mvt81C8_10(GM_CTX) {
    return;
}

/* 0x809B3C90: a member's virtual (its vtable 0x80AD81C8 + 0xC) (by use) */
static void ebh_mvt81C8_C(GM_CTX) {
    return;
}

/* 0x809B3CA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebh_sinit(GM_CTX) {
    I2_FN(0x809B3CA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(31, EBH_PROFILE);
    NV_R(26, 10923);
    NV_R(30, EBH_BSS_1E68);
    NV_R(28, gm_u32(R(31) + 736));
    R(4) = R(31) + 736;
    R(3) = R(31) + 748;
    R(5) = R(31) + 760;
    R(12) = gm_u32(R(4) + 4);
    R(11) = gm_u32(R(4) + 8);
    NV_R(29, R(30) + 0);
    R(10) = gm_u32(R(31) + 748);
    NV_R(27, -10923);
    R(9) = gm_u32(R(3) + 4);
    R(4) = R(31) + 808;
    R(8) = gm_u32(R(3) + 8);
    R(3) = R(30) + 16;
    R(7) = gm_u32(R(31) + 760);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    st16(base, (R(30) + 0), R(26));
    st16(base, (R(29) + 2), R(27));
    gm_set_u32(sp + 44, R(28));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x809B3D38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 16;
    NV_R(28, gm_u32(sp + 68));
    NV_R(29, EBH_DATA_82A0);
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    R(4) = D_809B3E90;
    R(10) = gm_u32(sp + 56);
    R(5) = R(30) + 4;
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
    BL(0x809B3DA0u, __register_global_object_809A2E40);
    R(5) = R(31) + 772;
    R(4) = R(31) + 784;
    R(3) = R(31) + 796;
    R(11) = gm_u32(R(31) + 772);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(31) + 840);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 784);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 796);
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
    BL(0x809B3DFCu, hle_fn_3_11180);
    NV_R(28, R(3));
    R(4) = R(26);
    R(3) = R(30) + 76;
    BL(0x809B3E0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 76;
    NV_R(29, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBH_DATA_826C;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809B3EF0;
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
    BL(0x809B3E78u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809B3F50: not read further (by use): no calls */
static void ebh_b3f50(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809B4240: the profile's build (EN_BIG_ICICLE): new daEnBigIcicle_c, its constructor inlined (the vtable 0x80AD83A0) */
static void ebi_build(GM_CTX) {
    I2_FN(0x809B4240u);
    R(3) = 2544;
    BL(0x809B4260u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B4270u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1320;
        R(4) = EBI_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809B4284u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x809B4294u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1416;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 4;
        BL(0x809B42B4u, __construct_array_802DC9A0);
        NV_R(29, R(30) + 2332);
        R(3) = R(29);
        BL(0x809B42C0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EBI_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 2388, R(3));
        R(3) = R(30) + 2400;
        gm_set_u32(R(30) + 2392, R(31));
        gm_set_u32(R(30) + 2396, R(31));
        BL(0x809B42E8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 2388, R(3));
        gm_set_u32(R(30) + 2428, R(31));
    }
    R(3) = R(30);
}

/* 0x809B4320: daEnBigIcicle_c::create (vtable 0x80AD83A0 + 0x8) */
static void ebi_create(GM_CTX) {
    I2_FN(0x809B4320u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_DB60);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, EBI_BSS_1EE8);
    R(9) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 2328, R(29));
    R(7) = rotl32(R(9), 4) & 0xFu;
    CR0(ctx, R(7));
    R(8) = R(9) & 0xFu;
    R(6) = rotl32(R(9), 28) & 0xFu;
    R(5) = rotl32(R(9), 24) & 0xFu;
    R(4) = rotl32(R(9), 20) & 0xFu;
    R(0) = rotl32(R(9), 16) & 0xFu;
    gm_set_u32(R(3) + 2460, R(8));
    gm_set_u32(R(3) + 2464, R(7));
    gm_set_u32(R(3) + 2476, R(6));
    gm_set_u32(R(3) + 2480, R(5));
    gm_set_u32(R(3) + 2484, R(4));
    gm_set_u32(R(3) + 2488, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 2468, R(29));
        R(4) = 0;
        BL(0x809B43ACu, hle_fn_3_12200);
        LFS(1, R(31) + 88);
        R(3) = R(30);
        LFS(0, R(31) + 92);
        R(4) = R(28) + 16;
        st16(base, (R(30) + 1280), R(29));
        STFS(R(30) + 792, 1);
        STFS(R(30) + 796, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B43D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
        R(3) = 1;
        return;
    }
    LFS(0, R(31) + 96);
    R(0) = rotl32(R(9), 8) & 0xFu;
    STFS(R(3) + 180, 0);
    gm_set_u32(R(3) + 2468, R(0));
    BL(0x809B43F0u, hle_fn_3_11DF0);
    R(0) = gm_u32(R(30) + 2468);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 100);
        R(3) = R(30);
        STFS(R(30) + AC_SCALE_X, 0);
        R(4) = R(28) + 272;
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B4424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(31) + 104);
        R(3) = R(30);
        STFS(R(30) + AC_SCALE_X, 0);
        R(4) = R(28) + 208;
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B4450u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 88);
    R(4) = R(30);
    LFS(0, R(31) + 108);
    R(3) = R(30) + 328;
    STFS(R(30) + 792, 1);
    R(5) = R(31) + 52;
    STFS(R(30) + 796, 0);
    BL(0x809B4470u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 112);
    R(0) = 3;
    LFS(2, R(31) + 116);
    R(4) = R(30);
    LFS(1, R(31) + 120);
    R(3) = R(30) + 492;
    LFS(0, R(31) + 100);
    R(5) = R(31) + 40;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    R(6) = 0;
    R(7) = 0;
    STFS(R(30) + 392, 3);
    STFS(R(30) + 396, 2);
    STFS(R(30) + 400, 1);
    STFS(R(30) + 404, 0);
    BL(0x809B44B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(30) + 2460);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 104);
        STFS(R(30) + 208, 0);
        LFS(31, R(31) + 124);
        STFS(R(30) + 212, 0);
        LFS(30, R(31) + 128);
        STFS(R(30) + 216, 0);
    } else {
        LFS(31, R(31) + 104);
        LFS(0, R(31) + 132);
        FU(30) = FU(31);
        STFS(R(30) + 208, 31);
        STFS(R(30) + 212, 0);
        STFS(R(30) + 216, 31);
    }
    R(9) = 0;
    R(7) = 3584;
    R(0) = -3584;
    st16(base, (R(30) + AC_ANGLE_Z), R(9));
    LFS(4, R(31) + 100);
    R(4) = R(30);
    st16(base, (R(30) + 2516), R(9));
    R(3) = R(30) + 1416;
    LFS(3, R(31) + 136);
    R(5) = sp + 20;
    st16(base, (R(30) + 2518), R(9));
    R(8) = sp + 8;
    LFS(2, R(31) + 104);
    R(6) = 3;
    st16(base, (R(30) + 2520), R(7));
    LFS(1, R(31) + 128);
    st16(base, (R(30) + 2522), R(0));
    LFS(0, R(31) + 132);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(9));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(9));
    R(7) = gm_u8(R(30) + 911);
    BL(0x809B4568u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 1624);
    R(3) = R(30) + 1416;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(30) + 1624, R(0));
    BL(0x809B457Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 2516;
    BL(0x809B4588u, hle_setPtrToRotation__7PhysicsFPs);
    LFS(3, R(31) + 140);
    R(4) = R(30);
    LFS(2, R(31) + 104);
    R(3) = R(30) + 1644;
    LFS(1, R(31) + 144);
    R(5) = sp + 20;
    LFS(0, R(31) + 112);
    R(8) = sp + 8;
    STFS(sp + 20, 3);
    R(6) = 3;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(7) = gm_u8(R(30) + 911);
    BL(0x809B45C4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 1852);
    R(3) = R(30) + 1644;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(30) + 1852, R(0));
    BL(0x809B45D8u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 1644;
    R(4) = R(30) + 2518;
    BL(0x809B45E4u, hle_setPtrToRotation__7PhysicsFPs);
    LFS(0, R(31) + 136);
    R(4) = R(30);
    LFS(2, R(31) + 148);
    R(3) = R(30) + 1872;
    FS(3, F(0) - F(31));
    LFS(1, R(31) + 128);
    LFS(0, R(31) + 132);
    FS(2, F(2) + F(30));
    FS(1, F(1) - F(31));
    STFS(sp + 20, 3);
    FS(0, F(0) + F(30));
    STFS(sp + 24, 2);
    R(5) = sp + 20;
    R(8) = sp + 8;
    STFS(sp + 28, 1);
    R(6) = 3;
    STFS(sp + 32, 0);
    R(7) = gm_u8(R(30) + 911);
    BL(0x809B4630u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 2080);
    R(3) = R(30) + 1872;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(30) + 2080, R(0));
    BL(0x809B4644u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 1872;
    R(4) = R(30) + 2520;
    BL(0x809B4650u, hle_setPtrToRotation__7PhysicsFPs);
    LFS(0, R(31) + 136);
    R(4) = R(30);
    LFS(2, R(31) + 148);
    R(3) = R(30) + 2100;
    FS(3, F(0) + F(31));
    LFS(1, R(31) + 128);
    LFS(0, R(31) + 132);
    FS(2, F(2) + F(30));
    FS(1, F(1) + F(31));
    STFS(sp + 20, 3);
    FS(0, F(0) + F(30));
    STFS(sp + 24, 2);
    R(5) = sp + 20;
    R(8) = sp + 8;
    STFS(sp + 28, 1);
    R(6) = 3;
    STFS(sp + 32, 0);
    R(7) = gm_u8(R(30) + 911);
    BL(0x809B469Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 2308);
    R(3) = R(30) + 2100;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(30) + 2308, R(0));
    BL(0x809B46B0u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 2100;
    R(4) = R(30) + 2522;
    BL(0x809B46BCu, hle_setPtrToRotation__7PhysicsFPs);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x809B46F0: daEnBigIcicle_c::execute (vtable 0x80AD83A0 + 0x20) */
static void ebi_execute(GM_CTX) {
    I2_FN(0x809B46F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B4720u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 2464);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(29) + 1416);
        NV_R(30, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x809B473Cu, hle_calc__9dBg_ctr_cFv);
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 228);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        R(12) = gm_u32(R(29) + 2388);
        R(3) = R(29) + 2388;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B4760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809B476Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B4790: daEnBigIcicle_c::draw (vtable 0x80AD83A0 + 0x2C) */
static void ebi_draw(GM_CTX) {
    I2_FN(0x809B4790u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_DB60);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2464);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 2500);
        if (CMPS(R(0), 0) == 0) {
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
            LFS(0, R(3) + 2456);
            R(3) = sp + 28;
            FS(0, F(2) + F(0));
            STFS(sp + 28, 0);
            BL(0x809B4814u, hle_fn_80064AF0);
            LFS(3, sp + 36);
            R(3) = R(30) + 124;
            LFS(2, sp + 32);
            LFS(1, sp + 28);
            BL(0x809B4828u, PSMTXTrans_801C0BD0);
            R(0) = ld16(base, sp + 22);
            R(3) = R(30) + 124;
            st16(base, sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x809B483Cu, hle_applyRotationY__4mMtxFPs);
            R(0) = ld16(base, sp + 20);
            R(3) = R(30) + 124;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x809B4850u, hle_applyRotationX__4mMtxFPs);
            LFS(1, R(31) + 104);
            R(3) = sp + 88;
            LFS(2, R(31) + 132);
            FU(3) = FU(1);
            BL(0x809B4864u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 124;
            R(4) = sp + 88;
            R(5) = R(3);
            BL(0x809B4874u, PSMTXConcat_801C0540);
            R(0) = ld16(base, sp + 24);
            R(3) = R(30) + 124;
            st16(base, sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x809B4888u, hle_applyRotationZ__4mMtxFPs);
            LFS(1, R(31) + 104);
            R(3) = sp + 40;
            LFS(2, R(31) + 108);
            FU(3) = FU(1);
            BL(0x809B489Cu, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 124;
            R(4) = sp + 40;
            R(5) = R(3);
            BL(0x809B48ACu, PSMTXConcat_801C0540);
            R(3) = R(30) + 1352;
            R(4) = R(30) + 124;
            BL(0x809B48B8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 1352;
            R(4) = R(30) + AC_SCALE_X;
            BL(0x809B48C4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 1352;
            R(4) = 0;
            BL(0x809B48D0u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(3) = R(30) + 1352;
            R(5) = sp + 136;
            R(4) = 1;
            BL(0x809B48E0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(2, sp + 180);
            R(3) = R(30) + 1352;
            LFS(1, sp + 164);
            LFS(0, sp + 148);
            STFS(R(30) + 2444, 0);
            STFS(R(30) + 2448, 1);
            STFS(R(30) + 2452, 2);
            R(12) = gm_u32(R(30) + 1352);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B490Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 188));
    R(3) = 1;
}

/* 0x809B4930: daEnBigIcicle_c::doDelete (vtable 0x80AD83A0 + 0x14) */
static void ebi_doDelete(GM_CTX) {
    I2_FN(0x809B4930u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2464);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(3) + 1416);
        NV_R(30, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x809B4960u, hle_release__9dBg_ctr_cFv);
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 228);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B4990: not read further (by use): no calls */
static void ebi_b4990(GM_CTX) {
    I2_FN(0x809B4990u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B49C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B49ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809B4A10: daEnBigIcicle_c::Normal_VsPlHitCheck (vtable 0x80AD83A0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809B4A10u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B4A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x809B4A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809B4A90: daEnBigIcicle_c::hitCallback_Slip (vtable 0x80AD83A0 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_hitCallback_Slip(GM_CTX) {
    I2_FN(0x809B4A90u);
    R(4) = R(5);
    BL(0x809B4AA4u, hle_fn_3_11BC0);
    R(3) = 1;
}

/* 0x809B4AC0: daEnBigIcicle_c::hitCallback_Shell (vtable 0x80AD83A0 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809B4AC0u);
    R(6) = gm_u32(R(5) + 4);
    R(0) = ld16(base, (R(6) + 8));
    if (CMPU(R(0), 0x1A2u) == 0) {
        R(3) = R(6);
        BL(0x809B4AE4u, hle_fn_2_545E0);
        R(3) = 0;
    } else {
        BL(0x809B4AF0u, hle_collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
}

/* 0x809B4B00: daEnBigIcicle_c::hitCallback_HipAttk (vtable 0x80AD83A0 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809B4B00u);
    R(4) = R(5);
    BL(0x809B4B14u, hle_fn_3_11BC0);
    R(3) = 1;
}

/* 0x809B4B30: daEnBigIcicle_c::hitCallback_YoshiHipAttk (vtable 0x80AD83A0 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809B4B30u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B4B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x809B4B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809B4BB0: daEnBigIcicle_c::isQuakeDamage (vtable 0x80AD83A0 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x809B4BC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ebi_createModel_4bc0(GM_CTX) {
    I2_FN(0x809B4BC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EBI_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B4C04u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 44;
    R(3) = R(3) + 4;
    BL(0x809B4C1Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1348, R(3));
    R(3) = R(28) + 1348;
    R(4) = R(31) + 44;
    BL(0x809B4C2Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1352;
    R(4) = sp + 24;
    R(5) = R(28) + 1320;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809B4C50u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1352;
    BL(0x809B4C58u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1348;
    R(4) = R(31) + 68;
    BL(0x809B4C64u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 2332;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(28) + 1320;
    R(7) = 0;
    BL(0x809B4C88u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(30));
    R(3) = R(28) + 2332;
    R(4) = R(28) + 1352;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x809B4CA0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80AD0000u);
    R(3) = R(28) + 1352;
    LFS(1, F_1_DBC4);
    R(4) = R(28) + 2332;
    BL(0x809B4CB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1348;
    R(4) = R(31) + 44;
    BL(0x809B4CC0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 2388;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x809B4CE8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 2388;
    R(4) = R(28) + 1352;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x809B4D04u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(30) - 9276);
    R(3) = R(28) + 1352;
    R(4) = R(28) + 2388;
    BL(0x809B4D14u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 2388;
    LFS(1, F_0_DBC8);
    R(4) = 0;
    BL(0x809B4D28u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 1320;
    BL(0x809B4D30u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809B4D50: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebi_setAnim_4d50(GM_CTX) {
    I2_FN(0x809B4D50u);
    gptr sp = gm_frame_sp;
    R(5) = EBI_DATA_8358;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1348;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x809B4D88u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(4) = EBI_RO_DC00;
    R(3) = R(29) + 2332;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    BL(0x809B4DA8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1352;
    LFS(1, F_1_DBC4);
    R(4) = R(29) + 2332;
    BL(0x809B4DBCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 9276);
    R(3) = R(29) + 2332;
    BL(0x809B4DC8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 2536, R(30));
}

/* 0x809B4DF0: not read further (by use): calls fn_800944C0 */
static void ebi_b4df0(GM_CTX) {
    R(3) = R(3) + 2444;
    fn_800944C0(ctx, base); return;
}

/* 0x809B4E00: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void ebi_b4e00(GM_CTX) {
    I2_FN(0x809B4E00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(31, F_128);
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
            BL(0x809B4E50u, hle_getPlayer__9daPyMng_cFi);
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

/* 0x809B4EE0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void ebi_b4ee0(GM_CTX) {
    I2_FN(0x809B4EE0u);
    R(3) = 500;
    R(4) = 0;
    BL(0x809B4EF8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    }
}

/* 0x809B4F20: not read further (by use): calls ebi_b4ee0; fields + 172, + 2480 */
static void ebi_b4f20(GM_CTX) {
    I2_FN(0x809B4F20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809B4F38u, hle_fn_3_12110);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(31) + 2480);
        R(0) = 0x43300000u;
        LFS(4, R(3) + 1952);
        R(5) = 0x80AD0000u;
        LFS(0, R(31) + AC_POS_X);
        R(4) = R(4) + 8;
        gm_set_u32(sp + 36, R(4));
        R(4) = 0x80AD0000u;
        FS(0, F(4) - F(0));
        { uint32_t ea_ = (R(5) - 9200); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 32, R(0));
        LFS(3, R(3) + 1960);
        FU(5) = FU(0) & ~0x8000000000000000ull;
        { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
        LFS(0, R(4) - 9208);
        FS(1, F(1) - F(2));
        LFS(2, R(3) + 1956);
        F(5) = frsp(F(5));
        STFS(sp + 8, 4);
        FS(0, F(0) * F(1));
        STFS(sp + 12, 2);
        cr_fcmp(ctx, 0, F(5), F(0));
        STFS(sp + 16, 3);
        STFS(sp + 20, 4);
        STFS(sp + 24, 2);
        STFS(sp + 28, 3);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809B4FD0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 4, + 911 */
static void ebi_b4fd0(GM_CTX) {
    I2_FN(0x809B4FD0u);
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = rotl32(R(4), 24) & 0xFF000000u;
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(3) | 0x10000000u;
    R(8) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(5) = R(3) | R(0);
    R(6) = R(31) + AC_POS_X;
    R(3) = 553;
    BL(0x809B500Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 2328, R(0));
    }
}

/* 0x809B5030: not read further (by use): no calls; fields + 260, + 2516, + 2518, + 2520, + 2522 */
static void ebi_b5030(GM_CTX) {
    R(5) = (int16_t)ld16(base, (R(3) + 2516));
    st16(base, (R(3) + AC_ANGLE_Z), R(5));
    R(4) = R(5) + 3584;
    R(0) = R(5) - 3584;
    st16(base, (R(3) + 2518), R(5));
    st16(base, (R(3) + 2520), R(4));
    st16(base, (R(3) + 2522), R(0));
}

/* 0x809B5050: not read further (by use): no calls; fields + 1280, + 2516, + 2528, + 2532, + 2540 */
static void ebi_b5050(GM_CTX) {
    R(0) = gm_u32(R(3) + 2540);
    R(8) = EBI_RO_DB60;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(3) + 2528);
        R(0) = 2;
        R(4) = R(8) + 184;
        st16(base, (R(3) + 1280), R(0));
        R(5) = R(5) + 1;
        R(0) = rotl32(R(5), 2) & 0x4u;
        gm_set_u32(R(3) + 2528, R(5));
        LFS(0, R(4) + R(0));
        STFS(R(3) + 2456, 0);
    }
    R(6) = gm_u32(R(3) + 2532);
    R(4) = R(8) + 192;
    R(7) = (int16_t)ld16(base, (R(3) + 2516));
    R(5) = rotl32(R(6), 1) & 0xEu;
    R(0) = R(6) + 1;
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
    gm_set_u32(R(3) + 2532, R(0));
    R(0) = R(7) + R(4);
    st16(base, (R(3) + 2516), R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(8) + 104);
        R(0) = 0;
        STFS(R(3) + 2456, 0);
        gm_set_u32(R(3) + 2540, R(0));
        st16(base, (R(3) + 2516), R(0));
    }
    hle_fn_3_12260(ctx, base); return;
}

/* 0x809B50D8: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_b50d8(GM_CTX) {
    return;
}

/* 0x809B50E0: daEnBigIcicle_c::initializeState_ParentWait (its StateID's, sinit) */
static void ebi_initializeState_ParentWait(GM_CTX) {
    return;
}

/* 0x809B50F0: daEnBigIcicle_c::finalizeState_ParentWait (its StateID's, sinit) */
static void ebi_finalizeState_ParentWait(GM_CTX) {
    return;
}

/* 0x809B5100: daEnBigIcicle_c::executeState_ParentWait (its StateID's, sinit) */
static void ebi_executeState_ParentWait(GM_CTX) {
    I2_FN(0x809B5100u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2328);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 2468);
        BL(0x809B512Cu, hle_fn_3_12200);
        return;
    }
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u32(R(3) + 2476);
    NV_R(31, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        BL(0x809B5150u, hle_fn_3_12030);
        if (CMPS(R(3), 0) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            NV_R(31, 1);
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        BL(0x809B5164u, hle_fn_3_12150);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_PARENTCHILDDEL;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B5194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B51B0: daEnBigIcicle_c::initializeState_ParentChildDel (its StateID's, sinit) */
static void ebi_initializeState_ParentChildDel(GM_CTX) {
    I2_FN(0x809B51B0u);
    R(3) = gm_u32(R(3) + 2328);
    BL(0x809B51C4u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 2496, R(0));
    }
}

/* 0x809B51F0: daEnBigIcicle_c::finalizeState_ParentChildDel (its StateID's, sinit) */
static void ebi_finalizeState_ParentChildDel(GM_CTX) {
    return;
}

/* 0x809B5200: daEnBigIcicle_c::executeState_ParentChildDel (its StateID's, sinit) */
static void ebi_executeState_ParentChildDel(GM_CTX) {
    I2_FN(0x809B5200u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2328);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809B5228u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 2484);
            R(3) = 0;
            gm_set_u32(R(31) + 2328, R(3));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBI_SID_PARENTCREATEWAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x809B5260u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(31);
                R(4) = 1;
                BL(0x809B5270u, hle_Delete__13dStageActor_cFUc);
            }
        }
    }
}

/* 0x809B5290: daEnBigIcicle_c::initializeState_ParentCreateWait (its StateID's, sinit) */
static void ebi_initializeState_ParentCreateWait(GM_CTX) {
    return;
}

/* 0x809B52A0: daEnBigIcicle_c::finalizeState_ParentCreateWait (its StateID's, sinit) */
static void ebi_finalizeState_ParentCreateWait(GM_CTX) {
    return;
}

/* 0x809B52B0: daEnBigIcicle_c::executeState_ParentCreateWait (its StateID's, sinit) */
static void ebi_executeState_ParentCreateWait(GM_CTX) {
    return;
}

/* 0x809B52C0: daEnBigIcicle_c::initializeState_AnmWait (its StateID's, sinit) */
static void ebi_initializeState_AnmWait(GM_CTX) {
    return;
}

/* 0x809B52D0: daEnBigIcicle_c::finalizeState_AnmWait (its StateID's, sinit) */
static void ebi_finalizeState_AnmWait(GM_CTX) {
    return;
}

/* 0x809B52E0: daEnBigIcicle_c::executeState_AnmWait (its StateID's, sinit) */
static void ebi_executeState_AnmWait(GM_CTX) {
    I2_FN(0x809B52E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    LFS(0, F_0_4);
    LFS(1, R(3) + AC_SCALE_X);
    LFS(2, R(3) + AC_SCALE_Y);
    FS(1, F(1) + F(0));
    LFS(0, F_1_DBC4);
    STFS(sp + 12, 2);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 8, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(sp + 8, 0);
        R(6) = 1;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, sp + 12);
    LFS(1, F_0_4);
    LFS(0, F_1_DBC4);
    FS(1, F(2) + F(1));
    STFS(sp + 12, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(sp + 12, 0);
        R(6) = R(6) + 1;
    }
    R(4) = 0x80AD0000u;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 2);
    LFS(0, F_1_DBC4);
    STFS(R(3) + 220, 1);
    STFS(R(3) + 224, 2);
    STFS(R(3) + 228, 0);
    if (!CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EBI_SID_DOWNWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B5394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B53B0: daEnBigIcicle_c::initializeState_DownWait (its StateID's, sinit) */
static void ebi_initializeState_DownWait(GM_CTX) {
    return;
}

/* 0x809B53C0: daEnBigIcicle_c::finalizeState_DownWait (its StateID's, sinit) */
static void ebi_finalizeState_DownWait(GM_CTX) {
    return;
}

/* 0x809B53D0: daEnBigIcicle_c::executeState_DownWait (its StateID's, sinit) */
static void ebi_executeState_DownWait(GM_CTX) {
    I2_FN(0x809B53D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2496);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EBI_SID_VIBRATION;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B5408u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x809B5410u, hle_fn_3_12020);
}

/* 0x809B5430: daEnBigIcicle_c::initializeState_Vibration (its StateID's, sinit) */
static void ebi_initializeState_Vibration(GM_CTX) {
    return;
}

/* 0x809B5440: daEnBigIcicle_c::finalizeState_Vibration (its StateID's, sinit) */
static void ebi_finalizeState_Vibration(GM_CTX) {
    return;
}

/* 0x809B5450: daEnBigIcicle_c::executeState_Vibration (its StateID's, sinit) */
static void ebi_executeState_Vibration(GM_CTX) {
    I2_FN(0x809B5450u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809B5480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 2332;
    BL(0x809B5488u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_DOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B54ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809B54C4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 731;
    R(7) = 0;
    BL(0x809B54DCu, fn_80199390);
    R(3) = R(29);
    BL(0x809B54E4u, hle_fn_3_12020);
}

/* 0x809B5500: daEnBigIcicle_c::initializeState_DownMove (its StateID's, sinit) */
static void ebi_initializeState_DownMove(GM_CTX) {
    I2_FN(0x809B5500u);
    R(4) = EBI_RO_DB60;
    LFS(2, R(4) + 104);
    NV_R(31, R(3));
    LFS(1, R(4) + 148);
    LFS(0, R(4) + 212);
    STFS(R(3) + 2456, 2);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    R(3) = R(3) + 328;
    BL(0x809B5550u, hle_ActivePhysics_AddToList);
    R(5) = 0;
    R(3) = 480;
    R(0) = 8;
    gm_set_u32(R(31) + 2472, R(3));
    R(3) = R(31);
    R(4) = 1;
    gm_set_u32(R(31) + 2504, R(5));
    gm_set_u32(R(31) + 2492, R(0));
    st16(base, (R(31) + 2524), R(5));
    gm_set_u32(R(31) + 2508, R(5));
    gm_set_u32(R(31) + 2512, R(5));
    BL(0x809B5580u, hle_fn_3_11F80);
}

/* 0x809B55A0: daEnBigIcicle_c::finalizeState_DownMove (its StateID's, sinit) */
static void ebi_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x809B55B0: daEnBigIcicle_c::executeState_DownMove (its StateID's, sinit) */
static void ebi_executeState_DownMove(GM_CTX) {
    I2_FN(0x809B55B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBI_RO_DB60);
    NV_R(29, EBI_PROFILE);
    BL(0x809B55E4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B55ECu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809B55F4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 2508);
        LFS(0, R(30) + 104);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(4) = 0;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            R(7) = 0;
            BL(0x809B562Cu, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
            R(0) = 1;
            gm_set_u32(R(31) + 2508, R(0));
            R(5) = 0x80430000u;
            R(3) = sp + 8;
            gm_set_u32(R(31) + 2540, R(0));
            R(4) = R(31) + AC_POS_X;
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x809B564Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 8;
            R(4) = 732;
            R(6) = 0;
            BL(0x809B5660u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            LFS(1, R(31) + AC_POS_Y);
            R(3) = R(29) + 112;
            LFS(0, R(30) + 108);
            R(5) = sp + 28;
            LFS(2, R(31) + AC_POS_Z);
            R(7) = sp + 16;
            LFS(3, R(31) + AC_POS_X);
            FS(1, F(1) - F(0));
            LFS(0, R(30) + 216);
            R(4) = 0;
            STFS(sp + 28, 3);
            R(6) = 0;
            STFS(sp + 36, 2);
            STFS(sp + 32, 1);
            STFS(sp + 16, 0);
            STFS(sp + 20, 0);
            STFS(sp + 24, 0);
            BL(0x809B56A8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            LFS(0, R(30) + 220);
            R(3) = R(29) + 132;
            STFS(sp + 16, 0);
            R(5) = sp + 28;
            R(7) = sp + 16;
            R(4) = 0;
            STFS(sp + 20, 0);
            R(6) = 0;
            STFS(sp + 24, 0);
            BL(0x809B56D0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            LFS(0, R(30) + 224);
            R(3) = R(29) + 152;
            STFS(sp + 16, 0);
            R(5) = sp + 28;
            R(7) = sp + 16;
            R(4) = 0;
            STFS(sp + 20, 0);
            R(6) = 0;
            STFS(sp + 24, 0);
            BL(0x809B56F8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(3) = R(31);
        BL(0x809B5700u, hle_fn_3_12280);
        R(0) = gm_u32(R(31) + 2540);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(31) + 2460);
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
        R(0) = gm_u32(R(31) + 2512);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 2492);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 2492, R(0));
            }
            R(0) = gm_u32(R(31) + 2492);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = 1;
            gm_set_u32(R(31) + 2512, R(0));
            return;
        }
        if (CMPS(R(0), 1) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + 2524));
            R(0) = R(3) + 2;
            st16(base, (R(31) + 2524), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), 2048) >= 0) {
                R(0) = 2048;
                st16(base, (R(31) + 2524), R(0));
            }
            R(4) = (int16_t)ld16(base, (R(31) + 2524));
            R(0) = (int16_t)ld16(base, (R(31) + 2516));
            R(0) = R(0) - R(4);
            st16(base, (R(31) + 2516), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), -5461) <= 0) {
                R(3) = 0;
                R(0) = (uint32_t)-(int32_t)R(4);
                R(5) = -5461;
                R(4) = 2;
                st16(base, (R(31) + 2516), R(5));
                gm_set_u32(R(31) + 2512, R(4));
                gm_set_u32(R(31) + 2528, R(3));
                gm_set_u32(R(31) + 2492, R(3));
                st16(base, (R(31) + 2524), R(0));
            }
            R(3) = R(31);
            BL(0x809B57C0u, hle_fn_3_12260);
            return;
        }
        if (CMPS(R(0), 2) != 0) {
            return;
        }
        R(3) = (int16_t)ld16(base, (R(31) + 2524));
        R(0) = R(3) + 24;
        st16(base, (R(31) + 2524), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 2048) >= 0) {
            R(0) = 2048;
            st16(base, (R(31) + 2524), R(0));
        }
        R(3) = (int16_t)ld16(base, (R(31) + 2524));
        R(0) = (int16_t)ld16(base, (R(31) + 2516));
        R(0) = R(0) - R(3);
        st16(base, (R(31) + 2516), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), -5461) <= 0) {
            R(3) = -5461;
            R(0) = 3;
            st16(base, (R(31) + 2516), R(3));
            gm_set_u32(R(31) + 2512, R(0));
        }
        R(3) = R(31);
        BL(0x809B5820u, hle_fn_3_12260);
        return;
    }
    R(0) = gm_u32(R(31) + 2488);
    if (CMPU(R(0), 0x2u) != 0) {
        R(0) = gm_u32(R(31) + 2508);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBI_SID_DOWNMOVEAGAIN;
            ctx->ctr = R(12);
            { ctx->lr = 0x809B5858u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B586Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809B5874u, hle_fn_3_12020);
}

/* 0x809B58A0: daEnBigIcicle_c::initializeState_DownMoveAgain (its StateID's, sinit) */
static void ebi_initializeState_DownMoveAgain(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x809B58B0: daEnBigIcicle_c::finalizeState_DownMoveAgain (its StateID's, sinit) */
static void ebi_finalizeState_DownMoveAgain(GM_CTX) {
    return;
}

/* 0x809B58C0: daEnBigIcicle_c::executeState_DownMoveAgain (its StateID's, sinit) */
static void ebi_executeState_DownMoveAgain(GM_CTX) {
    I2_FN(0x809B58C0u);
    NV_R(31, R(3));
    BL(0x809B58D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B58E0u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 2488);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 2460);
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(0) = R(3) + 128;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = (int16_t)ld16(base, (R(31) + 2516));
            R(0) = R(3) - 256;
            st16(base, (R(31) + 2516), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + 2516));
            R(0) = R(3) + 256;
            st16(base, (R(31) + 2516), R(0));
        }
        R(3) = R(31);
        BL(0x809B5928u, hle_fn_3_12260);
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(3) - 128;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B594Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809B5960: daEnBigIcicle_c::initializeState_DieFall (vtable 0x80AD83A0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809B5960u);
    NV_R(31, R(3));
    BL(0x809B5978u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_5);
    FS(0, F(1) * F(0));
    STFS(R(31) + AC_SPEED_Y, 0);
}

/* 0x809B59A0: daEnBigIcicle_c::finalizeState_DieFall (vtable 0x80AD83A0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809B59B0: daEnBigIcicle_c::executeState_DieFall (vtable 0x80AD83A0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebi_executeState_DieFall(GM_CTX) {
    I2_FN(0x809B59B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(7) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(7)) == 0) {
        R(5) = 0x80430000u;
        R(6) = (int16_t)ld16(base, (D_8042C2DC));
        R(0) = rotl32(R(7), 1) & 0x1FEu;
        R(4) = EBI_RO_DC4C;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(5) = rotl32(R(6), 1) & 0x1u;
        R(4) = R(5) + R(6);
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        R(0) = (uint32_t)-(int32_t)R(0);
        R(5) = (int16_t)R(4);
        R(7) = (int16_t)R(0);
    } else {
        R(5) = 0x80430000u;
        R(6) = (int16_t)ld16(base, (D_8042C2DC));
        R(0) = rotl32(R(7), 1) & 0x1FEu;
        R(4) = EBI_RO_DC4C;
        R(5) = rotl32(R(6), 1) & 0x1u;
        R(7) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = R(5) + R(6);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(0) = (uint32_t)-(int32_t)R(0);
        R(5) = (int16_t)R(0);
    }
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(5) = 0x80AD0000u;
        { uint32_t ea_ = (R(5) - 9136); FU(2) = ld64(base, ea_); }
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
    R(0) = R(0) + R(7);
    st16(base, (R(3) + 258), R(0));
    R(3) = R(31);
    BL(0x809B5A98u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B5AA0u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_DBC4);
    R(4) = R(31) + AC_POS_X;
    BL(0x809B5AB4u, hle_DoStuffAndMarkDead);
}

/* 0x809B5AD0: daEnBigIcicle_c::dtor (vtable 0x80AD83A0 + 0x48) */
static void ebi_dtor(GM_CTX) {
    I2_FN(0x809B5AD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2388;
        BL(0x809B5B00u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x91Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B5B10u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1416;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 4;
        BL(0x809B5B28u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x809B5B34u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x809B5B40u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809B5B4Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809B5B5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809B5B80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebi_sinit(GM_CTX) {
    I2_FN(0x809B5B80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(28, EBI_PROFILE);
    R(3) = R(28) + 840;
    NV_R(27, gm_u32(R(28) + 840));
    R(6) = R(28) + 852;
    R(5) = R(28) + 864;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EBI_BSS_1EE8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1164;
    R(10) = gm_u32(R(28) + 852);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 864);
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
    BL(0x809B5C04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 320));
    NV_R(30, EBI_DATA_8904);
    R(12) = gm_u32(sp + 324);
    NV_R(31, 0x809B0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = R(31) + 25216;
    R(10) = gm_u32(sp + 308);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x809B5C6Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 876;
    R(6) = R(28) + 888;
    R(5) = R(28) + 900;
    NV_R(27, gm_u32(R(28) + 876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1200;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 900);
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
    BL(0x809B5CCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x809B5D28u, __register_global_object_809A2E40);
    R(3) = R(28) + 912;
    R(6) = R(28) + 924;
    R(5) = R(28) + 936;
    NV_R(27, gm_u32(R(28) + 912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1240;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 936);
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
    BL(0x809B5D88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809B5DE4u, __register_global_object_809A2E40);
    R(3) = R(28) + 948;
    R(6) = R(28) + 960;
    R(5) = R(28) + 972;
    NV_R(27, gm_u32(R(28) + 948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1284;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 972);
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
    BL(0x809B5E44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809B5EA0u, __register_global_object_809A2E40);
    R(3) = R(28) + 984;
    R(6) = R(28) + 996;
    R(5) = R(28) + 1008;
    NV_R(27, gm_u32(R(28) + 984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1008);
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
    BL(0x809B5F00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809B5F5Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1020;
    R(6) = R(28) + 1032;
    R(5) = R(28) + 1044;
    NV_R(27, gm_u32(R(28) + 1020));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1356;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1032);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1044);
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
    BL(0x809B5FBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809B6018u, __register_global_object_809A2E40);
    R(3) = R(28) + 1056;
    R(6) = R(28) + 1068;
    R(5) = R(28) + 1080;
    NV_R(27, gm_u32(R(28) + 1056));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1068);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1080);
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
    BL(0x809B6078u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809B60D4u, __register_global_object_809A2E40);
    R(3) = R(28) + 1092;
    R(6) = R(28) + 1104;
    R(5) = R(28) + 1116;
    NV_R(27, gm_u32(R(28) + 1092));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1428;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1104);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1116);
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
    BL(0x809B6134u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 25216;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x809B6190u, __register_global_object_809A2E40);
    R(5) = R(28) + 1128;
    R(4) = R(28) + 1140;
    R(3) = R(28) + 1152;
    R(11) = gm_u32(R(28) + 1128);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1468);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1140);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1152);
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
    BL(0x809B61ECu, hle_fn_3_13570);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(29) + 524;
    BL(0x809B61FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 524;
    NV_R(30, gm_u32(sp + 32));
    NV_R(28, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBI_DATA_88D0;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809B62E0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(29) + 512;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(28));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 524, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x809B6268u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x809B6340: not read further (by use): no calls */
static void ebi_b6340(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809B6630: the profile's build (EN_BIG_MET): new daEnBigMet_c, its constructor inlined (the vtable 0x80AD8960) */
static void ebm_build(GM_CTX) {
    I2_FN(0x809B6630u);
    R(3) = 1944;
    BL(0x809B664Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B665Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EBM_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809B6670u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809B6680u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809B668Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1468;
        R(4) = EBM_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809B66A0u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(31) + 1560;
        BL(0x809B66A8u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(31) + 1652;
        BL(0x809B66B0u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(31) + 1744;
        BL(0x809B66B8u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(31) + 1836;
        BL(0x809B66C0u, __ct__21RideableActorColliderFv_800DB450);
    }
    R(3) = R(31);
}

/* 0x809B66E0: daEnBigMet_c::create (vtable 0x80AD8960 + 0x8) */
static void ebm_create(GM_CTX) {
    I2_FN(0x809B66E0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(29, EBM_RO_DC60);
    NV_R(28, R(3));
    LFS(3, R(29) + 160);
    R(5) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(0));
    R(4) = rotl32(R(5), 28) & 0xFu;
    { uint32_t ea_ = (R(29) + 216); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = R(5) & 0xFu;
    CR0(ctx, R(4));
    LFS(0, R(29) + 164);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    STFS(R(3) + 220, 3);
    FS(1, F(1) - F(2));
    STFS(R(3) + 224, 3);
    FS(0, F(0) * F(1));
    STFS(R(3) + 228, 3);
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    gm_set_u32(R(3) + 1928, R(4));
    STFS(R(3) + 1936, 0);
    if (!CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(3) + 1936, 0);
    }
    LFS(2, R(29) + 168);
    R(0) = 0;
    LFS(3, R(3) + 1936);
    R(4) = R(28);
    LFS(1, R(29) + 172);
    R(5) = R(29) + 128;
    LFS(0, R(29) + 176);
    R(7) = R(29) + 144;
    STFS(R(3) + 232, 3);
    R(6) = 0;
    STFS(R(3) + 236, 2);
    STFS(R(3) + 240, 2);
    STFS(R(3) + 244, 2);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + 276, 0);
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
    R(3) = R(3) + 492;
    BL(0x809B67A8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(28) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(28);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
    BL(0x809B67C8u, hle_fn_3_13D70);
    NV_R(30, 0x80430000u);
    LFS(1, R(29) + 180);
    R(0) = gm_u8(D_80429D28);
    NV_R(31, 3);
    gm_set_u8(R(28) + 1542, (uint8_t)R(0));
    R(4) = R(28);
    LFS(2, R(29) + 184);
    R(3) = R(28) + 1744;
    gm_set_u8(R(28) + 1537, (uint8_t)R(31));
    LFS(3, R(29) + 188);
    LFS(4, R(29) + 192);
    BL(0x809B67F8u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    LFS(1, R(29) + 196);
    R(4) = R(28);
    LFS(2, R(29) + 192);
    R(3) = R(28) + 1836;
    LFS(3, R(29) + 200);
    LFS(4, R(29) + 184);
    BL(0x809B6814u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    LFS(2, R(29) + 208);
    R(4) = R(28);
    LFS(1, R(29) + 204);
    R(3) = R(28) + 1468;
    FU(4) = FU(2);
    LFS(3, R(29) + 212);
    BL(0x809B6830u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    LFS(1, R(29) + 188);
    R(4) = R(28);
    LFS(2, R(29) + 192);
    R(3) = R(28) + 1560;
    LFS(3, R(29) + 204);
    LFS(4, R(29) + 208);
    BL(0x809B684Cu, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    LFS(1, R(29) + 212);
    R(4) = R(28);
    LFS(2, R(29) + 208);
    R(3) = R(28) + 1652;
    LFS(3, R(29) + 196);
    LFS(4, R(29) + 192);
    BL(0x809B6868u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = R(29) + 88;
    BL(0x809B6878u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(30) - 25304);
    R(3) = R(28) + 1836;
    gm_set_u8(R(28) + 1818, (uint8_t)R(0));
    gm_set_u8(R(28) + 1813, (uint8_t)R(31));
    R(0) = gm_u8(R(30) - 25304);
    gm_set_u8(R(28) + 1910, (uint8_t)R(0));
    gm_set_u8(R(28) + 1905, (uint8_t)R(31));
    R(0) = gm_u8(R(30) - 25304);
    gm_set_u8(R(28) + 1634, (uint8_t)R(0));
    gm_set_u8(R(28) + 1629, (uint8_t)R(31));
    R(0) = gm_u8(R(30) - 25304);
    gm_set_u8(R(28) + 1726, (uint8_t)R(0));
    gm_set_u8(R(28) + 1721, (uint8_t)R(31));
    BL(0x809B68B0u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(28) + 1744;
    BL(0x809B68B8u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(28) + 1468;
    BL(0x809B68C0u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(28) + 1652;
    BL(0x809B68C8u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(28) + 1560;
    BL(0x809B68D0u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(28) + 328;
    BL(0x809B68D8u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBM_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809B68F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B6920: daEnBigMet_c::execute (vtable 0x80AD8960 + 0x20) */
static void ebm_execute(GM_CTX) {
    I2_FN(0x809B6920u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B6948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B695Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1744);
    R(3) = R(31) + 1744;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6970u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1836);
    R(3) = R(31) + 1836;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6984u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1560);
    R(3) = R(31) + 1560;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1652);
    R(3) = R(31) + 1652;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B69ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809B69B8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B69D0: daEnBigMet_c::draw (vtable 0x80AD8960 + 0x2C) */
static void ebm_draw(GM_CTX) {
    I2_FN(0x809B69D0u);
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
    BL(0x809B6A24u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809B6A38u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809B6A4Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809B6A60u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809B6A74u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809B6A80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809B6AA4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809B6AB0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809B6AE0: daEnBigMet_c::doDelete (vtable 0x80AD8960 + 0x14) */
static void ebm_doDelete(GM_CTX) {
    I2_FN(0x809B6AE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1468;
    BL(0x809B6AFCu, fn_800DAED0);
    R(3) = R(31) + 1744;
    BL(0x809B6B04u, fn_800DAED0);
    R(3) = R(31) + 1836;
    BL(0x809B6B0Cu, fn_800DAED0);
    R(3) = R(31) + 1560;
    BL(0x809B6B14u, fn_800DAED0);
    R(3) = R(31) + 1652;
    BL(0x809B6B1Cu, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B6B40: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1936 (by use) */
static void ebm_createModel_6b40(GM_CTX) {
    I2_FN(0x809B6B40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EBM_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B6B80u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 28;
    R(3) = R(3) + 4;
    BL(0x809B6B98u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 28;
    BL(0x809B6BA8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809B6BCCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809B6BD4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 32;
    BL(0x809B6BE0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809B6C04u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809B6C1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(0, R(29) + 1936);
    R(3) = R(29) + 1412;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(1) = frsp(F(0));
    BL(0x809B6C30u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_DD40);
    R(4) = R(29) + 1412;
    BL(0x809B6C44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1316;
    BL(0x809B6C4Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809B6C70: daEnBigMet_c::Normal_VsEnHitCheck (vtable 0x80AD8960 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x809B6C70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B6CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBM_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_DD08);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_2 = 1;
    }
    if (!skip_2) {
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_DD08);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBM_SID_TURN;
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809B6D40: daEnBigMet_c::initializeState_Move (its StateID's, sinit) */
static void ebm_initializeState_Move(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_DD08);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x809B6D60: daEnBigMet_c::finalizeState_Move (its StateID's, sinit) */
static void ebm_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809B6D70: daEnBigMet_c::executeState_Move (its StateID's, sinit) */
static void ebm_executeState_Move(GM_CTX) {
    I2_FN(0x809B6D70u);
    NV_R(31, R(3));
    BL(0x809B6D88u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B6D90u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x809B6D98u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBM_SID_TURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B6DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809B6DF0: daEnBigMet_c::initializeState_Turn (its StateID's, sinit) */
static void ebm_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_DD08);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x809B6E10: daEnBigMet_c::finalizeState_Turn (its StateID's, sinit) */
static void ebm_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x809B6E20: daEnBigMet_c::executeState_Turn (its StateID's, sinit) */
static void ebm_executeState_Turn(GM_CTX) {
    I2_FN(0x809B6E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809B6E38u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B6E40u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x809B6E48u, hle_SomeStrangeModification);
    LFS(1, R(31) + 1936);
    R(3) = 0x80AD0000u;
    LFS(0, F_1024);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(3) = R(31);
    R(4) = D_8042C1A4;
    R(5) = sp + 8;
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)R(0);
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, sp + 10, R(0));
    BL(0x809B6E90u, hle_fn_80097B30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBM_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B6EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 1936);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(31) + 1936, 0);
        F(0) = frsp(F(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B6EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809B6EF0: daEnBigMet_c::hitCallback_Ice (vtable 0x80AD8960 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Ice(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F00: daEnBigMet_c::hitCallback_Fire (vtable 0x80AD8960 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Fire(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F10: daEnBigMet_c::hitCallback_Shell (vtable 0x80AD8960 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Shell(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F20: daEnBigMet_c::block_hit_init (vtable 0x80AD8960 + 0x64) */
static void ebm_block_hit_init(GM_CTX) {
    return;
}

/* 0x809B6F30: daEnBigMet_c::hitCallback_PenguinSlide (vtable 0x80AD8960 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_PenguinSlide(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F40: daEnBigMet_c::hitCallback_Screw (vtable 0x80AD8960 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Screw(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F50: daEnBigMet_c::hitCallback_HipAttk (vtable 0x80AD8960 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_HipAttk(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F60: daEnBigMet_c::hitCallback_WireNet (vtable 0x80AD8960 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_WireNet(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F70: daEnBigMet_c::hitCallback_Rolling (vtable 0x80AD8960 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Rolling(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F80: daEnBigMet_c::hitCallback_Spin (vtable 0x80AD8960 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Spin(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6F90: daEnBigMet_c::hitCallback_Large (vtable 0x80AD8960 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Large(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6FA0: daEnBigMet_c::hitCallback_Slip (vtable 0x80AD8960 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Slip(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6FB0: daEnBigMet_c::hitCallback_Star (vtable 0x80AD8960 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebm_hitCallback_Star(GM_CTX) {
    R(3) = 1;
}

/* 0x809B6FC0: daEnBigMet_c::dtor (vtable 0x80AD8960 + 0x48) */
static void ebm_dtor(GM_CTX) {
    I2_FN(0x809B6FC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x72Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B6FF4u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x6D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B7004u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x674u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B7014u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x618u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B7024u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x5BCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B7034u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809B7044u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809B7050u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809B705Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809B7068u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809B7078u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809B70A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebm_sinit(GM_CTX) {
    I2_FN(0x809B70A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EBM_PROFILE);
    R(3) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 704));
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EBM_BSS_2128);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 776;
    R(10) = gm_u32(R(29) + 716);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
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
    BL(0x809B7124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EBM_DATA_8C78);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809B0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 29280;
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
    BL(0x809B718Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 804;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x809B71ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 29280;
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
    BL(0x809B7248u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809B73E0: the profile's build (EN_BIG_TOGETEKKYU): new daEnBigTogetekkyu_c, its constructor inlined (the vtable 0x80AD8D20) */
static void ebt_build(GM_CTX) {
    I2_FN(0x809B73E0u);
    R(3) = 1944;
    BL(0x809B7400u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B7410u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EBT_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809B7424u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809B7434u, hle_fn_8016A2F0);
        R(3) = R(30) + 1388;
        BL(0x809B743Cu, __ct__5dBc_cFv_8006CF40);
        NV_R(29, R(30) + 1628);
        R(3) = R(29);
        BL(0x809B7448u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B7480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
}

/* 0x809B74A0: daEnBigTogetekkyu_c::create (vtable 0x80AD8D20 + 0x8) */
static void ebt_create(GM_CTX) {
    I2_FN(0x809B74A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, EBT_RO_DD48);
    NV_R(28, R(3));
    BL(0x809B74CCu, hle_fn_3_14900);
    R(3) = R(28);
    BL(0x809B74D4u, hle_fn_3_14970);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        BL(0x809B74E4u, hle_Delete__7fBase_cFv);
        R(3) = 0;
        return;
    }
    R(3) = R(28);
    BL(0x809B74F4u, hle_fn_3_14850);
    R(3) = 0x80430000u;
    LFS(2, R(29) + 132);
    LFS(0, F_80);
    R(4) = 0x80430000u;
    LFS(1, R(29) + 128);
    NV_R(30, 0);
    LFS(4, F_256);
    R(0) = 8192;
    FS(3, F(1) + F(0));
    LFS(5, R(29) + 124);
    LFS(1, R(29) + 136);
    R(4) = R(28);
    LFS(0, R(29) + 140);
    R(3) = R(28) + 328;
    st16(base, (R(28) + AC_ANGLE_Y), R(30));
    R(5) = R(29) + 48;
    st16(base, (R(28) + AC_ANGLE_Z), R(0));
    STFS(R(28) + AC_SCALE_X, 5);
    STFS(R(28) + AC_SCALE_Y, 5);
    STFS(R(28) + AC_SCALE_Z, 5);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    STFS(R(28) + 800, 2);
    STFS(R(28) + 804, 2);
    STFS(R(28) + 792, 1);
    STFS(R(28) + 796, 1);
    STFS(R(28) + 824, 4);
    STFS(R(28) + 828, 4);
    STFS(R(28) + 832, 3);
    STFS(R(28) + 836, 3);
    STFS(R(28) + 208, 2);
    STFS(R(28) + 212, 0);
    STFS(R(28) + 216, 2);
    BL(0x809B7584u, hle_ActivePhysics_InitWithStruct);
    NV_R(31, 1);
    gm_set_u8(R(28) + 486, (uint8_t)R(31));
    R(3) = R(28) + 328;
    BL(0x809B7594u, hle_ActivePhysics_AddToList);
    R(4) = R(28);
    R(3) = R(28) + 492;
    R(5) = R(29) + 16;
    R(6) = R(29) + 0;
    R(7) = R(29) + 32;
    BL(0x809B75ACu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(28) + 492;
    BL(0x809B75B4u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(28) + 492;
    BL(0x809B75BCu, isFoot__5dBc_cFv_80070CB0);
    gm_set_u32(R(28) + 1376, R(3));
    R(3) = R(28) + 492;
    BL(0x809B75C8u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u8(R(28) + 1380, (uint8_t)R(30));
    } else {
        gm_set_u8(R(28) + 1380, (uint8_t)R(31));
    }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBT_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809B75F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809B7620: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ebt_createModel_7620(GM_CTX) {
    I2_FN(0x809B7620u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EBT_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B765Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x809B7674u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 44;
    BL(0x809B7684u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809B76A4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x809B76ACu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x809B76B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809B76D0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 4 */
static void ebt_b76d0(GM_CTX) {
    I2_FN(0x809B76D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x3u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
            return;
        }
        R(4) = R(3) + 172;
        BL(0x809B771Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x809B7740: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 840 */
static void ebt_b7740(GM_CTX) {
    I2_FN(0x809B7740u);
    gptr sp = gm_frame_sp;
    R(4) = D_80429D18;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 1);
    if (CMPS(R(0), 0) != 0) {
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
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = sp + 8;
        NV_R(30, 1);
        BL(0x809B77C0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(1, sp + 8);
            LFS(0, F_0_DDCC);
            cr_fcmp(ctx, 0, F(1), F(0));
            R(0) = ctx->cr;
            NV_R(30, rotl32(R(0), 1) & 0x1u);
        }
        R(0) = gm_u8(R(31) + 840);
        if (CMPU(R(30), R(0)) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x809B7810: daEnBigTogetekkyu_c::hitCallback_Shell (vtable 0x80AD8D20 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809B7810u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(5) + 4));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + 208);
    LFS(1, R(29) + 172);
    LFS(0, R(29) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x809B7850u, hle_fn_80064A30);
    R(0) = ld16(base, (R(29) + 8));
    R(4) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x5Au) == 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(28) + AC_SPEED_X);
        LFS(0, F_0_DDCC);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0xFFu;
        if (CMPU(R(4), R(0)) == 0) {
            R(0) = gm_u32(R(28) + 1384);
            FU(0) = FU(1) ^ 0x8000000000000000ull;
            R(3) = gm_u8(R(28) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(28) + AC_SPEED_X, 0);
            R(0) = R(3) ^ 0x1u;
            gm_set_u8(R(28) + 840, (uint8_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x809B78B4u, hle_fn_3_14CF0);
                R(4) = 0x80430000u;
                NV_R(31, R(3));
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = R(28) + AC_POS_X;
                BL(0x809B78CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(6) = (int16_t)R(31);
                R(4) = 726;
                R(7) = 0;
                BL(0x809B78E4u, YetAnotherSoundPlayer_80198FC0);
                R(0) = 1;
                gm_set_u32(R(28) + 1384, R(0));
                gm_set_u32(R(29) + 1384, R(0));
            }
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809B7920: daEnBigTogetekkyu_c::execute (vtable 0x80AD8D20 + 0x20) */
static void ebt_execute(GM_CTX) {
    I2_FN(0x809B7920u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1384, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B794Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809B7958u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B7970: daEnBigTogetekkyu_c::draw (vtable 0x80AD8D20 + 0x2C) */
static void ebt_draw(GM_CTX) {
    I2_FN(0x809B7970u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B798Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809B79A0: daEnBigTogetekkyu_c::deleteReady (vtable 0x80AD8D20 + 0x38) */
static void ebt_deleteReady(GM_CTX) {
    return;
}

/* 0x809B79B0: daEnBigTogetekkyu_c::doDelete (vtable 0x80AD8D20 + 0x14) */
static void ebt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809B79C0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 912 (by use) */
static void ebt_calcModel_79c0(GM_CTX) {
    I2_FN(0x809B79C0u);
    gptr sp = gm_frame_sp;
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
    R(0) = gm_u8(R(3) + 912);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_5800);
        STFS(sp + 36, 0);
    }
    R(3) = sp + 28;
    R(4) = sp + 20;
    R(5) = 1;
    BL(0x809B7A2Cu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809B7A40u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809B7A54u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809B7A68u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809B7A7Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809B7A88u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809B7A94u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809B7AA0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809B7AC0: not read further (by use): no calls; fields + 232, + 236 */
static void ebt_b7ac0(GM_CTX) {
    GM_FN(0x809B7AC0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_SPEED_X);
    LFS(1, R(3) + AC_SPEED_Y);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(0));
    F(0) = frsp(F(1));
    if (!wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    R(3) = 0x80AD0000u;
    LFS(0, F_10_DDDC);
    FS(0, F(0) * F(2));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x809B7B10: daEnBigTogetekkyu_c::initializeState_Move (its StateID's, sinit) */
static void ebt_initializeState_Move(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(7) = EBT_RO_DD48;
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(4), 3) & 0x18u;
    LFS(1, R(7) + 152);
    R(5) = R(7) + 88;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(6);
    LFS(0, R(7) + 132);
    LFS(2, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 0);
}

/* 0x809B7B50: daEnBigTogetekkyu_c::finalizeState_Move (its StateID's, sinit) */
static void ebt_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809B7B60: daEnBigTogetekkyu_c::executeState_Move (its StateID's, sinit) */
static void ebt_executeState_Move(GM_CTX) {
    I2_FN(0x809B7B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, EBT_RO_DD48);
    BL(0x809B7B8Cu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809B7B94u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B7B9Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809B7BA4u, isFoot__5dBc_cFv_80070CB0);
    gm_set_u32(R(31) + 1376, R(3));
    R(3) = R(31) + 492;
    BL(0x809B7BB0u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = gm_u8(R(31) + 1380);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + 156);
        R(3) = R(31);
        LFS(2, R(29) + 124);
        LFS(3, R(29) + 160);
        BL(0x809B7BD0u, hle_stuffRelatingToCollisions__5dEn_cFfff);
        LFS(1, R(29) + 132);
        LFS(0, R(31) + AC_SPEED_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 1380, (uint8_t)R(0));
        }
    }
    LFS(2, R(31) + AC_POS_X);
    LFS(1, R(31) + AC_LAST_POS_X);
    LFS(0, R(29) + 132);
    FS(1, F(2) - F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(3) = R(31) + 492;
    BL(0x809B7C20u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1376);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x809B7C3Cu, hle_fn_3_14CF0);
            R(4) = 0x80430000u;
            NV_R(30, R(3));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(31) + AC_POS_X;
            BL(0x809B7C54u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(6) = (int16_t)R(30);
            R(4) = 726;
            R(7) = 0;
            BL(0x809B7C6Cu, YetAnotherSoundPlayer_80198FC0);
            R(3) = R(31);
            BL(0x809B7C74u, hle_fn_3_15170);
            R(0) = 1;
            gm_set_u8(R(31) + 1380, (uint8_t)R(0));
        }
        LFS(1, R(29) + 132);
        LFS(0, R(31) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x809B7C94u, hle_fn_3_15100);
        }
        LFS(0, R(29) + 132);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x809B7CA4u, hle_fn_3_153A0);
    } else {
        LFS(0, R(29) + 132);
        STFS(R(31) + AC_ACCEL_F, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x809B7CBCu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 132);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809B7CD8u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 1388;
    R(4) = 0;
    BL(0x809B7CE4u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        BL(0x809B7D04u, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1380, (uint8_t)R(0));
        }
        R(3) = R(31);
        BL(0x809B7D1Cu, hle_fn_3_150F0);
        R(3) = R(31);
        BL(0x809B7D24u, hle_fn_3_15220);
    }
    R(3) = R(31);
    BL(0x809B7D2Cu, hle_fn_3_152F0);
    LFS(1, R(29) + 132);
    LFS(0, R(31) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809B7D44u, hle_fn_3_14CF0);
        R(4) = 0x80430000u;
        NV_R(30, R(3));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        NV_R(28, gm_u32(R(31) + 0));
        R(4) = R(31) + AC_POS_X;
        BL(0x809B7D60u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(28);
        R(6) = sp + 8;
        R(7) = (int16_t)R(30);
        R(4) = 725;
        R(8) = 0;
        BL(0x809B7D7Cu, fn_801995A0);
    }
}

/* 0x809B7DA0: daEnBigTogetekkyu_c::initializeState_DieFall (vtable 0x80AD8D20 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_initializeState_DieFall(GM_CTX) {
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x809B7DB0: daEnBigTogetekkyu_c::finalizeState_DieFall (vtable 0x80AD8D20 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809B7DC0: daEnBigTogetekkyu_c::executeState_DieFall (vtable 0x80AD8D20 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_executeState_DieFall(GM_CTX) {
    I2_FN(0x809B7DC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(6) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(6)) == 0) {
        R(5) = 0x80430000u;
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(5) = (int16_t)ld16(base, (R(5) - 15652));
        R(4) = EBT_RO_DDEC;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (int16_t)R(0);
    } else {
        R(5) = 0x80430000u;
        R(5) = (int16_t)ld16(base, (R(5) - 15652));
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(4) = EBT_RO_DDEC;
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
        { uint32_t ea_ = (R(5) - 8712); FU(2) = ld64(base, ea_); }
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
    BL(0x809B7E8Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809B7E94u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_2);
    R(4) = R(31) + AC_POS_X;
    BL(0x809B7EA8u, hle_DoStuffAndMarkDead);
}

/* 0x809B7EC0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebt_noop_b7ec0(GM_CTX) {
    return;
}

/* 0x809B7ED0: not read further (by use): no calls; fields + 172, + 176 */
static void ebt_b7ed0(GM_CTX) {
    I2_FN(0x809B7ED0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(0, F_27);
    R(4) = EBT_DATA_8CEC;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = sp + 8;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    FS(1, F(1) - F(0));
    LFS(0, F_5500);
    STFS(sp + 8, 2);
    R(5) = 0;
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1628; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B7F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809B7F40: probably an effect created; calls getFootAttr__5dBc_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void ebt_effect_7f40(GM_CTX) {
    I2_FN(0x809B7F40u);
    gptr sp = gm_frame_sp;
    R(4) = EBT_RO_DD48;
    LFS(1, R(4) + 184);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    FS(2, F(2) - F(1));
    LFS(0, R(4) + 192);
    LFS(1, R(4) + 188);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x809B7F8Cu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0xCu) == 0) {
        R(5) = sp + 20;
        R(3) = EBT_DATA_8CF8;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x809B7FB4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(5) = sp + 20;
        R(3) = EBT_DATA_8D0C;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x809B7FD4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x809B7FF0: not read further (by use): calls ebt_b7ac0, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer; fields + 4, + 232, + 244, + 840 */
static void ebt_b7ff0(GM_CTX) {
    I2_FN(0x809B7FF0u);
    gptr sp = gm_frame_sp;
    R(4) = EBT_RO_DE10;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_SPEED_MAX_X);
    R(0) = rotl32(R(0), 22) & 0x4u;
    LFS(1, R(3) + AC_SPEED_X);
    FU(2) = FU(0) & ~0x8000000000000000ull;
    LFS(0, R(4) + R(0));
    R(5) = gm_u8(R(3) + 840);
    FS(0, F(1) * F(0));
    R(0) = R(5) ^ 0x1u;
    F(2) = frsp(F(2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 232, 0);
        STFS(R(3) + 244, 2);
    } else {
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        FU(0) = FU(2) ^ 0x8000000000000000ull;
        STFS(R(3) + 232, 1);
        STFS(R(3) + 244, 0);
    }
    R(3) = R(29);
    BL(0x809B8074u, hle_fn_3_14CF0);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809B808Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(6) = (int16_t)R(31);
    R(4) = 726;
    R(7) = 0;
    BL(0x809B80A4u, YetAnotherSoundPlayer_80198FC0);
}

/* 0x809B80C0: not read further (by use): calls fn_801C1650, sqrt__Q23EGG7Math_f_Ff; fields + 172, + 184, + 260 */
static void ebt_b80c0(GM_CTX) {
    I2_FN(0x809B80C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBT_RO_DD48);
    NV_R(30, R(3));
    R(3) = R(3) + AC_POS_X;
    R(4) = R(30) + AC_LAST_POS_X;
    BL(0x809B80ECu, fn_801C1650);
    BL(0x809B80F0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(0) = FU(1) & ~0x8000000000000000ull;
    LFS(4, R(31) + 160);
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_LAST_POS_X);
    F(5) = frsp(F(0));
    LFS(3, R(31) + 208);
    FS(1, F(2) - F(1));
    LFS(0, R(31) + 132);
    FS(2, F(5) * F(4));
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(0, F(3) * F(2));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(0) - R(3);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(0) + R(3);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    }
}

/* 0x809B8170: not read further (by use): calls getSakaType__5dBc_cFv, getSakaDir__5dBc_cFv; fields + 4, + 840 */
static void ebt_b8170(GM_CTX) {
    I2_FN(0x809B8170u);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x809B8190u, getSakaType__5dBc_cFv_80070760);
    NV_R(31, R(3) & 0xFFu);
    R(3) = R(30) + 492;
    BL(0x809B819Cu, getSakaDir__5dBc_cFv_800707E0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = rotl32(R(31), 2) & 0x3FCu;
    R(3) = EBT_RO_DE1C;
    R(5) = R(0) & 0x3u;
    CR0(ctx, R(5));
    LFS(0, R(3) + R(4));
    STFS(R(30) + AC_ACCEL_F, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(5) = rotl32(R(5), 3) & 0xFFFFFFF8u;
        R(4) = EBT_RO_DDA0;
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = R(4) + R(5);
        LFS(0, R(3) + R(0));
        STFS(R(30) + AC_SPEED_MAX_X, 0);
        return;
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30) + 492;
        BL(0x809B81F0u, getSakaDir__5dBc_cFv_800707E0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = EBT_RO_DDA0;
        R(3) = R(4) + R(0);
        LFS(0, R(3) + 24);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
    }
}

/* 0x809B8220: daEnBigTogetekkyu_c::finalUpdate (vtable 0x80AD8D20 + 0x5C) */
static void ebt_finalUpdate(GM_CTX) {
    hle_fn_3_14BF0(ctx, base); return;
}

/* 0x809B8230: daEnBigTogetekkyu_c::hitCallback_Ice (vtable 0x80AD8D20 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809B8230u);
    BL(0x809B8240u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809B8260: daEnBigTogetekkyu_c::hitCallback_Fire (vtable 0x80AD8D20 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809B8260u);
    BL(0x809B8270u, hle_fn_80097E50);
    R(3) = 1;
}

/* 0x809B8290: daEnBigTogetekkyu_c::hitCallback_HipAttk (vtable 0x80AD8D20 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebt_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x809B82A0: daEnBigTogetekkyu_c::dtor (vtable 0x80AD8D20 + 0x48) */
static void ebt_dtor(GM_CTX) {
    I2_FN(0x809B82A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x65Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809B82E8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809B82FCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1388;
    R(4) = -1;
    BL(0x809B8308u, __dt__5dBc_cFv_8006CFA0);
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809B8314u, hle_fn_8016A340);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809B8320u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809B832Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809B833Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809B8360: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebt_sinit(GM_CTX) {
    I2_FN(0x809B8360u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBT_PROFILE);
    R(3) = R(31) + 752;
    R(6) = R(31) + 764;
    R(5) = R(31) + 776;
    NV_R(30, EBT_BSS_21A8);
    R(4) = R(31) + 824;
    NV_R(28, gm_u32(R(31) + 752));
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(30) + 16;
    R(10) = gm_u32(R(31) + 764);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(31) + 776);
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
    BL(0x809B83ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 16;
    NV_R(28, gm_u32(sp + 68));
    NV_R(29, EBT_DATA_9068);
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    R(4) = D_809B8550;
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
    BL(0x809B8454u, __register_global_object_809A2E40);
    R(5) = R(31) + 788;
    R(4) = R(31) + 800;
    R(3) = R(31) + 812;
    R(11) = gm_u32(R(31) + 788);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(31) + 860);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 800);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 812);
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
    BL(0x809B84B0u, hle_fn_3_15840);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = R(30) + 76;
    BL(0x809B84C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 76;
    NV_R(29, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBT_DATA_9034;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809B85B0;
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
    BL(0x809B852Cu, __register_global_object_809A2E40);
}

/* 0x809B8610: not read further (by use): no calls */
static void ebt_b8610(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809B8900: the profile's build (EN_BIGBLOCK): new daEnBigBlock_c, its constructor inlined (the vtable 0x80AD9158) */
static void eb_build(GM_CTX) {
    I2_FN(0x809B8900u);
    R(3) = 2080;
    BL(0x809B8918u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B8928u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809B893Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809B8950u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1716, R(0));
        R(3) = R(31) + 1720;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 5;
        BL(0x809B8978u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x809B8990: daEnBigBlock_c::create (vtable 0x80AD9158 + 0x8) */
static void eb_create(GM_CTX) {
    I2_FN(0x809B8990u);
    NV_R(31, R(3));
    NV_R(30, EB_RO_DE38);
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(4), 28) & 0xFu;
    CR0(ctx, R(0));
    R(4) = R(4) & 0xFu;
    gm_set_u8(R(3) + 2068, (uint8_t)R(4));
    gm_set_u8(R(3) + 2069, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 2069, (uint8_t)R(0));
    }
    R(4) = gm_u8(R(3) + 2069);
    R(0) = 0;
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 176);
    R(4) = R(4) - 1;
    LFS(0, R(3) + 180);
    gm_set_u8(R(3) + 2070, (uint8_t)R(4));
    STFS(R(3) + 2052, 2);
    STFS(R(3) + 2056, 1);
    STFS(R(3) + 2060, 0);
    gm_set_u8(R(3) + 2071, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x809B8A04u, hle_fn_3_15FE0);
    LFS(0, R(30) + 12);
    STFS(R(31) + AC_SCALE_X, 0);
    R(4) = R(31);
    R(7) = gm_u8(R(31) + 911);
    R(3) = R(31) + 1332;
    STFS(R(31) + AC_SCALE_Y, 0);
    R(5) = EB_DATA_90AC;
    R(8) = R(31) + 2040;
    R(6) = 3;
    STFS(R(31) + AC_SCALE_Z, 0);
    STFS(R(31) + 2040, 0);
    STFS(R(31) + 2044, 0);
    STFS(R(31) + 2048, 0);
    BL(0x809B8A40u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 608;
    gm_set_u32(R(31) + 1540, R(0));
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31);
    BL(0x809B8A54u, blockInit__15daEnBlockMain_cFf_80021690);
    LFS(1, R(30) + 16);
    LFS(0, R(30) + 20);
    R(3) = D_80429D18;
    STFS(R(31) + 208, 1);
    STFS(R(31) + 212, 1);
    STFS(R(31) + 216, 1);
    STFS(R(31) + 800, 1);
    STFS(R(31) + 804, 0);
    R(0) = gm_u8(R(3) + 1);
    gm_set_u8(R(31) + 2074, (uint8_t)R(0));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        R(3) = R(4) - 25312;
        R(0) = gm_u32(D_80429D20);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(3) = gm_u32(R(3) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_OFFDISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x809B8AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(0) = 1;
    gm_set_u32(R(31) + 2064, R(0));
    R(3) = R(31) + 1332;
    BL(0x809B8AECu, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(SCSTAGE_P);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(31) + 2052);
    LFS(2, R(31) + 2056);
    BL(0x809B8B0Cu, RestoreObjectState_800B0FD0);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809B8B1Cu, hle_Delete__7fBase_cFv);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809B8B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809B8B60: daEnBigBlock_c::execute (vtable 0x80AD9158 + 0x20) */
static void eb_execute(GM_CTX) {
    I2_FN(0x809B8B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809B8B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2064);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1332;
        BL(0x809B8B9Cu, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(31);
    BL(0x809B8BA4u, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809B8BB0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809B8BD0: daEnBigBlock_c::draw (vtable 0x80AD9158 + 0x2C) */
static void eb_draw(GM_CTX) {
    I2_FN(0x809B8BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB_RO_DE38);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2064);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        NV_R(30, gm_u8(R(3) + 2071));
        R(4) = sp + 20;
        LFS(0, R(3) + 180);
        R(5) = 1;
        LFS(1, R(3) + 176);
        LFS(2, R(3) + 172);
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        st16(base, sp + 20, R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        st16(base, sp + 22, R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        R(3) = sp + 28;
        st16(base, sp + 24, R(0));
        BL(0x809B8C4Cu, hle_fn_80064AF0);
        LFS(1, R(31) + 24);
        R(3) = R(29) + 124;
        LFS(0, sp + 32);
        LFS(3, sp + 36);
        FS(2, F(1) + F(0));
        LFS(1, sp + 28);
        BL(0x809B8C68u, PSMTXTrans_801C0BD0);
        LFS(1, R(29) + AC_SCALE_X);
        R(3) = sp + 136;
        LFS(2, R(29) + AC_SCALE_Y);
        LFS(3, R(29) + AC_SCALE_Z);
        BL(0x809B8C7Cu, PSMTXScale_801C0C60);
        R(3) = R(29) + 124;
        R(4) = sp + 136;
        R(5) = R(3);
        BL(0x809B8C8Cu, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 22);
        R(3) = R(29) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x809B8CA0u, hle_applyRotationY__4mMtxFPs);
        LFS(1, R(31) + 16);
        R(3) = sp + 88;
        LFS(2, R(31) + 24);
        FU(3) = FU(1);
        BL(0x809B8CB4u, PSMTXTrans_801C0BD0);
        R(3) = R(29) + 124;
        R(4) = sp + 88;
        R(5) = R(3);
        BL(0x809B8CC4u, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 20);
        R(3) = R(29) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x809B8CD8u, hle_applyRotationX__4mMtxFPs);
        LFS(1, R(31) + 16);
        R(3) = sp + 40;
        LFS(2, R(31) + 28);
        FU(3) = FU(1);
        BL(0x809B8CECu, PSMTXTrans_801C0BD0);
        R(3) = R(29) + 124;
        R(4) = sp + 40;
        R(5) = R(3);
        BL(0x809B8CFCu, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 24);
        R(3) = R(29) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x809B8D10u, hle_applyRotationZ__4mMtxFPs);
        R(0) = rotl32(R(30), 6) & 0x3FC0u;
        R(4) = R(29) + 124;
        R(3) = R(29) + R(0);
        NV_R(31, R(3) + 1720);
        R(3) = R(31);
        BL(0x809B8D28u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31);
        R(4) = 0;
        BL(0x809B8D34u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B8D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x809B8D70: daEnBigBlock_c::doDelete (vtable 0x80AD9158 + 0x14) */
static void eb_doDelete(GM_CTX) {
    I2_FN(0x809B8D70u);
    R(0) = gm_u32(R(3) + 2064);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1332;
        BL(0x809B8D90u, hle_release__9dBg_ctr_cFv);
    }
    R(3) = 1;
}

/* 0x809B8DB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void eb_createModel_8db0(GM_CTX) {
    I2_FN(0x809B8DB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EB_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809B8DF4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 140;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 168;
    R(3) = R(3) + 4;
    BL(0x809B8E0Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1716, R(3));
    NV_R(31, R(31) + 120);
    NV_R(30, R(28) + 1720);
    NV_R(29, 0);
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(28) + 1716;
        BL(0x809B8E28u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 1688;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x809B8E48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x809B8E50u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 64);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 5);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28) + 1688;
    BL(0x809B8E6Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809B8E90: not read further (by use): calls fn_80092830, StoreObjectState, Delete__7fBase_cFv, eb_b90f0; fields + 96, + 1640, + 1641, + 1642, + 1643, + 1661, + 1663, + 1664 */
static void eb_b8e90(GM_CTX) {
    I2_FN(0x809B8E90u);
    NV_R(31, R(3));
    NV_R(30, EB_BSS_2228);
    R(0) = gm_u8(R(3) + 1661);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = R(31) + AC_POS_X;
        R(3) = gm_u32(R(3) - 24856);
        R(5) = 0;
        R(6) = -1;
        BL(0x809B8ED4u, fn_80092830);
        R(3) = 0x80430000u;
        R(6) = 0x80430000u;
        R(4) = gm_u32(SCSTAGE_P);
        R(5) = 1;
        R(3) = gm_u32(D_80429F30);
        R(4) = gm_u8(R(4) + 4622);
        LFS(1, R(31) + 2052);
        LFS(2, R(31) + 2056);
        BL(0x809B8EF8u, StoreObjectState_800B1100);
        R(3) = R(31);
        BL(0x809B8F00u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B8F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(30) + 16;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B8F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 1663);
    R(3) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 2075, (uint8_t)R(0));
        R(3) = gm_u8(R(31) + 1640);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1641);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1642);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1643);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(0) = 2;
        gm_set_u8(R(31) + 2072, (uint8_t)R(0));
        R(3) = 1;
    }
    R(0) = gm_u8(R(31) + 1664);
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 2075, (uint8_t)R(0));
        R(3) = gm_u8(R(31) + 1640);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1641);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1642);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(3) = gm_u8(R(31) + 1643);
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(31) + 2075, (uint8_t)R(3));
        }
        R(0) = 3;
        gm_set_u8(R(31) + 2072, (uint8_t)R(0));
        R(3) = 2;
    }
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 2070);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = R(31) + AC_POS_X;
        R(3) = gm_u32(R(3) - 24856);
        R(5) = 0;
        R(6) = -1;
        BL(0x809B904Cu, fn_80092830);
        R(3) = R(31);
        R(4) = 0;
        BL(0x809B9058u, hle_fn_3_16320);
        R(3) = 0x80430000u;
        R(6) = 0x80430000u;
        R(4) = gm_u32(SCSTAGE_P);
        R(5) = 1;
        R(3) = gm_u32(D_80429F30);
        R(4) = gm_u8(R(4) + 4622);
        LFS(1, R(31) + 2052);
        LFS(2, R(31) + 2056);
        BL(0x809B907Cu, StoreObjectState_800B1100);
        R(3) = R(31);
        BL(0x809B9084u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    if (CMPU(R(3), 0x1u) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30) + 140;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B90A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = R(30) + 204;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809B90C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809B90F0: not read further (by use): calls fn_800223C0, fn_80021910, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 2068 */
static void eb_b90f0(GM_CTX) {
    I2_FN(0x809B90F0u);
    gptr sp = gm_frame_sp;
    R(4) = EB_RO_DE58;
    NV_R(30, R(3));
    R(6) = gm_u8(R(3) + 2068);
    R(5) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(5));
    if (CMPU(R(0), 0x6u) == 0) {
        return;
    }
    LFS(2, R(3) + 176);
    R(4) = EB_RO_DE98;
    LFS(1, R(3) + 180);
    LFS(0, R(4) + R(5));
    cr_cmp_u(ctx, 0, R(6), 0x9u);
    LFS(3, R(3) + 172);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809B915Cu, fn_800223C0);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(0) = 3;
        gm_set_u8(R(30) + 2068, (uint8_t)R(0));
        skip_3 = 1;
        if (!skip_3) {
            return;
        }
    }
    if (!skip_3) {
        if (CMPU(R(6), 0xEu) == 0) {
            R(4) = 3;
            BL(0x809B9184u, fn_80021910);
            return;
        }
        if (CMPU(R(6), 0xAu) == 0) {
            NV_R(30, 0);
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31) | 0xCu;
                R(5) = sp + 8;
                R(3) = 401;
                R(6) = 0;
                R(7) = 0;
                BL(0x809B91B0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                NV_R(30, R(30) + 1);
                NV_R(31, R(31) + 16);
                if (CMPS(R(30), 5) >= 0) break;
                GM_LOOP();
            }
            return;
        }
    }
    R(4) = gm_u8(R(30) + 2068);
    R(0) = gm_u8(R(30) + 2073);
    R(3) = EB_RO_DE58;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = gm_u8(R(30) + 2072);
    R(0) = rotl32(R(0), 31) & 0x80000000u;
    R(3) = gm_u32(R(3) + R(4));
    R(0) = R(0) | 0x80000u;
    R(4) = rotl32(R(5), 5) & 0xFFFFFFE0u;
    R(0) = R(3) | R(0);
    R(5) = sp + 8;
    R(4) = R(4) | R(0);
    R(3) = 60;
    R(6) = 0;
    R(7) = 0;
    BL(0x809B9208u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809B9220: not read further (by use): no calls */
static void eb_b9220(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_3);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809B9230: a tail call to upMove_End__15daEnBlockMain_cFv (no StateID or vtable here refers to it) (by use) */
static void eb_thunk_b9230(GM_CTX) {
    upMove_End__15daEnBlockMain_cFv_80022E90(ctx, base); return;
}

/* 0x809B9240: not read further (by use): calls updateScale__15daEnBlockMain_cFb, UpdateObjectPosBasedOnSpeedValues_real; fields + 96, + 176, + 236, + 1584, + 2070 */
static void eb_b9240(GM_CTX) {
    I2_FN(0x809B9240u);
    NV_R(31, EB_RO_DE38);
    NV_R(30, R(3));
    LFS(1, R(31) + 164);
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(0, R(31) + 168);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    if (wm_fle(GM_PASS, 1, 0)) {
        LFS(0, R(31) + 160);
        STFS(R(3) + 236, 0);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x809B9294u, updateScale__15daEnBlockMain_cFb_80022DC0);
    R(3) = R(30);
    BL(0x809B929Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + 1584);
    LFS(0, R(30) + AC_POS_Y);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(5) = gm_u8(R(30) + 2070);
        R(6) = 0;
        LFS(0, R(31) + 12);
        R(0) = R(5) - 1;
        STFS(R(30) + AC_POS_Y, 1);
        R(3) = R(30);
        R(4) = EB_SID_WAIT;
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        gm_set_u8(R(30) + 1653, (uint8_t)R(6));
        gm_set_u8(R(30) + 1654, (uint8_t)R(6));
        gm_set_u8(R(30) + 1655, (uint8_t)R(6));
        gm_set_u8(R(30) + 1656, (uint8_t)R(6));
        gm_set_u8(R(30) + 2071, (uint8_t)R(5));
        gm_set_u8(R(30) + 2070, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B9304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B9320: not read further (by use): no calls */
static void eb_b9320(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M3);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809B9330: a tail call to downMove_End__15daEnBlockMain_cFv (no StateID or vtable here refers to it) (by use) */
static void eb_thunk_b9330(GM_CTX) {
    downMove_End__15daEnBlockMain_cFv_80022F70(ctx, base); return;
}

/* 0x809B9340: not read further (by use): calls updateScale__15daEnBlockMain_cFb, UpdateObjectPosBasedOnSpeedValues_real; fields + 96, + 176, + 236, + 1584, + 2070 */
static void eb_b9340(GM_CTX) {
    I2_FN(0x809B9340u);
    NV_R(31, EB_RO_DE38);
    NV_R(30, R(3));
    LFS(1, R(31) + 164);
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(0, R(31) + 160);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(3) + 236, 0);
    }
    R(3) = R(30);
    R(4) = 1;
    BL(0x809B9390u, updateScale__15daEnBlockMain_cFb_80022DC0);
    R(3) = R(30);
    BL(0x809B9398u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + 1584);
    LFS(0, R(30) + AC_POS_Y);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(5) = gm_u8(R(30) + 2070);
        R(6) = 0;
        LFS(0, R(31) + 12);
        R(0) = R(5) - 1;
        STFS(R(30) + AC_POS_Y, 1);
        R(3) = R(30);
        R(4) = EB_SID_WAIT;
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        gm_set_u8(R(30) + 1653, (uint8_t)R(6));
        gm_set_u8(R(30) + 1654, (uint8_t)R(6));
        gm_set_u8(R(30) + 1655, (uint8_t)R(6));
        gm_set_u8(R(30) + 1656, (uint8_t)R(6));
        gm_set_u8(R(30) + 2071, (uint8_t)R(5));
        gm_set_u8(R(30) + 2070, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809B9400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809B9420: daEnBigBlock_c::initializeState_Wait (its StateID's, sinit) */
static void eb_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809B9430: daEnBigBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void eb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809B9440: daEnBigBlock_c::executeState_Wait (its StateID's, sinit) */
static void eb_executeState_Wait(GM_CTX) {
    I2_FN(0x809B9440u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2074);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(R(3) + 856);
        R(6) = gm_u32(SWITCHFLAGMNG_P);
        R(4) = gm_u32(R(3) + 860);
        R(5) = gm_u32(R(6) + 0);
        R(6) = gm_u32(R(6) + 4);
        R(0) = R(5) & R(0);
        R(4) = R(6) & R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 1332;
            BL(0x809B9490u, hle_release__9dBg_ctr_cFv);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_OFFDISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x809B94ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(0) = gm_u32(R(3) + 2064);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x809B94C4u, hle_fn_3_160C0);
    }
}

/* 0x809B94E0: daEnBigBlock_c::initializeState_OffDisp (its StateID's, sinit) */
static void eb_initializeState_OffDisp(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2064, R(0));
}

/* 0x809B94F0: daEnBigBlock_c::finalizeState_OffDisp (its StateID's, sinit) */
static void eb_finalizeState_OffDisp(GM_CTX) {
    return;
}

/* 0x809B9500: daEnBigBlock_c::executeState_OffDisp (its StateID's, sinit) */
static void eb_executeState_OffDisp(GM_CTX) {
    I2_FN(0x809B9500u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(0) = gm_u32(R(3) + 856);
    R(5) = gm_u32(R(6) + 0);
    R(4) = gm_u32(R(3) + 860);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2064, R(0));
        R(3) = R(3) + 1332;
        BL(0x809B954Cu, hle_entry__9dBg_ctr_cFv);
        R(3) = 0x80430000u;
        R(5) = 0x80430000u;
        R(4) = gm_u32(SCSTAGE_P);
        R(3) = gm_u32(D_80429F30);
        R(4) = gm_u8(R(4) + 4622);
        LFS(1, R(31) + 2052);
        LFS(2, R(31) + 2056);
        BL(0x809B956Cu, RestoreObjectState_800B0FD0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x809B957Cu, hle_Delete__7fBase_cFv);
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809B959Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809B95B0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b95b0(GM_CTX) {
    return;
}

/* 0x809B95C0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b95c0(GM_CTX) {
    return;
}

/* 0x809B95D0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b95d0(GM_CTX) {
    return;
}

/* 0x809B95E0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b95e0(GM_CTX) {
    return;
}

/* 0x809B95F0: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b95f0(GM_CTX) {
    return;
}

/* 0x809B9600: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b9600(GM_CTX) {
    return;
}

/* 0x809B9610: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b9610(GM_CTX) {
    return;
}

/* 0x809B9620: (empty; no StateID or vtable here refers to it) (by use) */
static void eb_noop_b9620(GM_CTX) {
    return;
}

/* 0x809B9630: daEnBigBlock_c::dtor (vtable 0x80AD9158 + 0x48) */
static void eb_dtor(GM_CTX) {
    I2_FN(0x809B9630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 64;
        R(4) = D_80169D20;
        R(6) = 5;
        R(3) = R(3) + 1720;
        BL(0x809B966Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x809B9678u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x809B968Cu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809B9698u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809B96A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809B96D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb_sinit(GM_CTX) {
    I2_FN(0x809B96D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    NV_R(28, EB_PROFILE);
    R(3) = R(28) + 932;
    NV_R(25, gm_u32(R(28) + 932));
    R(6) = R(28) + 944;
    R(5) = R(28) + 956;
    R(12) = gm_u32(R(3) + 4);
    NV_R(27, EB_BSS_2228);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, EB_RO_DE38);
    R(10) = gm_u32(R(28) + 944);
    R(4) = R(28) + 1076;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(27) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 956);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 132, R(25));
    gm_set_u32(sp + 136, R(12));
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(0));
    BL(0x809B975Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 16;
    NV_R(25, gm_u32(sp + 156));
    NV_R(31, EB_DATA_9590);
    R(12) = gm_u32(sp + 160);
    NV_R(30, 0x809C0000u);
    R(11) = gm_u32(sp + 164);
    R(4) = R(30) - 26000;
    R(10) = gm_u32(sp + 144);
    R(5) = R(27) + 0;
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(R(27) + 16, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809B97C4u, __register_global_object_809A2E40);
    R(3) = R(28) + 968;
    R(6) = R(28) + 980;
    R(5) = R(28) + 992;
    NV_R(25, gm_u32(R(28) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(28) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 992);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 96, R(25));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(0));
    BL(0x809B9824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(25, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = R(30) - 26000;
    R(11) = gm_u32(sp + 128);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(R(27) + 80, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809B9880u, __register_global_object_809A2E40);
    R(5) = R(28) + 1004;
    R(4) = R(28) + 1016;
    R(3) = R(28) + 1028;
    R(11) = gm_u32(R(28) + 1004);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(28) + 1144);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1016);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1028);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 60, R(11));
    gm_set_u32(sp + 64, R(10));
    gm_set_u32(sp + 68, R(9));
    gm_set_u32(sp + 72, R(8));
    gm_set_u32(sp + 76, R(7));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(5));
    gm_set_u32(sp + 88, R(4));
    gm_set_u32(sp + 92, R(0));
    BL(0x809B98DCu, hle_fn_3_16D70);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(27) + 140;
    BL(0x809B98ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(25, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(11) = gm_u32(sp + 92);
    NV_R(30, EB_DATA_955C);
    R(10) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(9) = gm_u32(sp + 76);
    R(4) = R(31) - 25904;
    R(8) = gm_u32(sp + 80);
    R(5) = R(27) + 128;
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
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
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809B9958u, __register_global_object_809A2E40);
    R(5) = R(28) + 1040;
    R(4) = R(28) + 1052;
    R(3) = R(28) + 1064;
    R(11) = gm_u32(R(28) + 1040);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 1176);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1052);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1064);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(sp + 28, R(10));
    gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8));
    gm_set_u32(sp + 40, R(7));
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(5));
    gm_set_u32(sp + 52, R(4));
    gm_set_u32(sp + 56, R(0));
    BL(0x809B99B4u, hle_fn_3_16D60);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x809B99C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(26, gm_u32(sp + 48));
    R(12) = gm_u32(sp + 52);
    R(4) = R(31) - 25904;
    R(11) = gm_u32(sp + 56);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 36);
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(3) + 12, R(26));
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
    BL(0x809B9A24u, __register_global_object_809A2E40);
    LFS(3, R(29) + 28);
    R(3) = R(28) + 12;
    LFS(2, R(29) + 172);
    R(11) = sp + 208;
    LFS(1, R(29) + 24);
    LFS(0, R(29) + 16);
    STFS(R(28) + 12, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x809B9B30: not read further (by use): no calls */
static void eb_b9b30(GM_CTX) {
    R(3) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
}

/* 0x809B9B40: not read further (by use): no calls */
static void eb_b9b40(GM_CTX) {
    R(3) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
}

/* 0x809B9E30: the profile's build (EN_BIGPILE_LEFT): new daEnBigpileLeft_c, its constructor inlined (the vtable 0x80AD95D8) */
static void ebl_build(GM_CTX) {
    I2_FN(0x809B9E30u);
    gptr sp = gm_frame_sp;
    R(3) = 1744;
    BL(0x809B9E50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809B9E60u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80301BF8;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809B9E74u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809B9E84u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x809B9EA4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x809B9ECCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1544;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x809B9EE4u, hle___ct__13ActivePhysicsFv);
        R(3) = EBL_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809B9F10: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList, setFrameForEntry__Q23m3d11anmTexSrt_cFfi */
static void ebl_b9f10(GM_CTX) {
    I2_FN(0x809B9F10u);
    NV_R(31, EBL_RO_DEE8);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 0;
    R(3) = R(3) + 328;
    BL(0x809B9F40u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1544;
    R(5) = R(31) + 36;
    BL(0x809B9F50u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 72);
    R(0) = 2;
    LFS(2, R(31) + 76);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 80);
    LFS(0, R(31) + 84);
    gm_set_u8(R(30) + 1702, (uint8_t)R(0));
    STFS(R(30) + 1608, 3);
    STFS(R(30) + 1612, 2);
    STFS(R(30) + 1616, 1);
    STFS(R(30) + 1620, 0);
    BL(0x809B9F80u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1544;
    BL(0x809B9F88u, hle_ActivePhysics_AddToList);
    LFS(1, R(31) + 72);
    R(3) = R(30) + 1464;
    R(4) = 0;
    BL(0x809B9F98u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x809B9FB0: not read further (by use): no calls */
static void ebl_b9fb0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = EBL_RO_DEE8;
    R(5) = 0x80430000u;
    LFS(1, R(6) + 88);
    LFS(0, F_80);
    FS(2, F(1) + F(0));
    LFS(3, F_256);
    LFS(1, R(6) + 92);
    LFS(0, R(6) + 96);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 824, 3);
    STFS(R(3) + 828, 3);
    STFS(R(3) + 832, 2);
    STFS(R(3) + 836, 2);
}

/* 0x809BA010: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 841 */
static void ebl_ba010(GM_CTX) {
    I2_FN(0x809BA010u);
    gptr sp = gm_frame_sp;
    R(6) = EBL_RO_DEE8;
    R(7) = R(6) + 104;
    LFS(1, R(6) + 120);
    LFS(0, R(6) + 124);
    R(4) = sp + 24;
    R(9) = gm_u32(R(6) + 104);
    R(5) = sp + 8;
    R(8) = gm_u32(R(7) + 4);
    R(6) = gm_u32(R(7) + 8);
    R(0) = gm_u32(R(7) + 12);
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x809BA074u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BA090: daEnBigpileLeft_c::hitCallback_Rolling (vtable 0x80AD95D8 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebl_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x809BA090u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBL_RO_DEE8);
    NV_R(29, R(4));
    R(4) = 30;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    R(5) = 0;
    R(3) = R(30);
    BL(0x809BA0D0u, hle_fn_801472B0);
    R(0) = gm_u32(R(28) + 1732);
    if (CMPU(R(29), R(0)) == 0) {
        LFS(2, R(30) + 176);
        LFS(0, R(28) + AC_POS_Y);
        LFS(1, R(30) + 232);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(2, R(31) + 128);
            R(3) = R(30);
            BL(0x809BA0FCu, hle_fn_80128EA0);
            NV_R(31, gm_u32(sp + 28));
            R(3) = 1;
            return;
        }
        LFS(2, R(31) + 132);
        R(3) = R(30);
        BL(0x809BA10Cu, hle_fn_80128EA0);
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    LFS(1, R(31) + 136);
    R(3) = R(30);
    LFS(2, R(31) + 140);
    BL(0x809BA120u, hle_fn_80128EA0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809BA150: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_ba150(GM_CTX) {
    return;
}

/* 0x809BA160: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_ba160(GM_CTX) {
    return;
}

/* 0x809BA170: daEnBigpileLeft_c::hitCallback_Ice (vtable 0x80AD95D8 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebl_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809BA170u);
    BL(0x809BA180u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x809BA1A0: daEnBigpileLeft_c::hitCallback_Fire (vtable 0x80AD95D8 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebl_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809BA1A0u);
    BL(0x809BA1B0u, hle_fn_80097E50);
    R(3) = 0;
}

/* 0x809BA1D0: daEnBigpileLeft_c::YoshiDamageCheck (vtable 0x80AD95D8 + 0xEC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebl_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809BA1E0: daEnBigpileLeft_c::EnDamageCheck (vtable 0x80AD95D8 + 0xE4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebl_EnDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809BA1F0: not read further (by use): no calls */
static void ebl_ba1f0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, R(4) + 0);
    LFS(0, F_224);
    R(0) = -16384;
    FS(0, F(1) + F(0));
    STFS(R(4) + 0, 0);
    st16(base, (R(5) + 4), R(0));
}

/* 0x809BA210: not read further (by use): no calls; fields + 172, + 184 */
static void ebl_ba210(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_LAST_POS_X);
    FS(1, F(1) - F(0));
}

/* 0x809BA220: not read further (by use): no calls; fields + 1512 */
static void ebl_ba220(GM_CTX) {
    LFS(0, R(3) + 1512);
    FS(0, F(0) - F(1));
    STFS(R(3) + AC_POS_X, 0);
}

/* 0x809BA230: daEnBigpileLeft_c::dtor (vtable 0x80AD95D8 + 0x48) */
static void ebl_dtor(GM_CTX) {
    I2_FN(0x809BA230u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1544;
            BL(0x809BA264u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x809BA270u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x809BA27Cu, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809BA288u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809BA294u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809BA2A0u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BA2B0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BA2D0: the profile's build (EN_BIGPILE_RIGHT): new daEnBigpileRight_c, its constructor inlined (the vtable 0x80AD9888) */
static void ebr_build(GM_CTX) {
    I2_FN(0x809BA2D0u);
    gptr sp = gm_frame_sp;
    R(3) = 1744;
    BL(0x809BA2F0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BA300u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80301BF8;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809BA314u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809BA324u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x809BA344u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x809BA36Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1544;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x809BA384u, hle___ct__13ActivePhysicsFv);
        R(3) = EBR_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809BA3B0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList, setFrameForEntry__Q23m3d11anmTexSrt_cFfi */
static void ebr_ba3b0(GM_CTX) {
    I2_FN(0x809BA3B0u);
    NV_R(31, EBR_RO_DF78);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 0;
    R(3) = R(3) + 328;
    BL(0x809BA3E0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1544;
    R(5) = R(31) + 36;
    BL(0x809BA3F0u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 72);
    R(0) = 2;
    LFS(2, R(31) + 76);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 80);
    LFS(0, R(31) + 84);
    gm_set_u8(R(30) + 1702, (uint8_t)R(0));
    STFS(R(30) + 1608, 3);
    STFS(R(30) + 1612, 2);
    STFS(R(30) + 1616, 1);
    STFS(R(30) + 1620, 0);
    BL(0x809BA420u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1544;
    BL(0x809BA428u, hle_ActivePhysics_AddToList);
    LFS(1, R(31) + 80);
    R(3) = R(30) + 1464;
    R(4) = 0;
    BL(0x809BA438u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x809BA450: not read further (by use): no calls */
static void ebr_ba450(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = EBR_RO_DF78;
    R(5) = 0x80430000u;
    LFS(1, R(6) + 88);
    LFS(0, F_80);
    FS(2, F(1) + F(0));
    LFS(3, F_256);
    LFS(1, R(6) + 92);
    LFS(0, R(6) + 96);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 824, 3);
    STFS(R(3) + 828, 3);
    STFS(R(3) + 832, 2);
    STFS(R(3) + 836, 2);
}

/* 0x809BA4B0: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 841 */
static void ebr_ba4b0(GM_CTX) {
    I2_FN(0x809BA4B0u);
    gptr sp = gm_frame_sp;
    R(6) = EBR_RO_DF78;
    R(7) = R(6) + 104;
    LFS(1, R(6) + 120);
    LFS(0, R(6) + 124);
    R(4) = sp + 24;
    R(9) = gm_u32(R(6) + 104);
    R(5) = sp + 8;
    R(8) = gm_u32(R(7) + 4);
    R(6) = gm_u32(R(7) + 8);
    R(0) = gm_u32(R(7) + 12);
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x809BA514u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BA530: daEnBigpileRight_c::hitCallback_Rolling (vtable 0x80AD9888 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebr_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x809BA530u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBR_RO_DF78);
    NV_R(29, R(4));
    R(4) = 30;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    R(5) = 0;
    R(3) = R(30);
    BL(0x809BA570u, hle_fn_801472B0);
    R(0) = gm_u32(R(28) + 1732);
    if (CMPU(R(29), R(0)) == 0) {
        LFS(2, R(30) + 176);
        LFS(0, R(28) + AC_POS_Y);
        LFS(1, R(30) + 232);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(2, R(31) + 128);
            R(3) = R(30);
            BL(0x809BA59Cu, hle_fn_80128EA0);
            NV_R(31, gm_u32(sp + 28));
            R(3) = 1;
            return;
        }
        LFS(2, R(31) + 132);
        R(3) = R(30);
        BL(0x809BA5ACu, hle_fn_80128EA0);
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    LFS(1, R(31) + 136);
    R(3) = R(30);
    LFS(2, R(31) + 140);
    BL(0x809BA5C0u, hle_fn_80128EA0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809BA5F0: not read further (by use): no calls; fields + 172, + 184 */
static void ebr_ba5f0(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_LAST_POS_X);
    FS(1, F(1) - F(0));
}

/* 0x809BA600: not read further (by use): no calls */
static void ebr_ba600(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, R(4) + 0);
    LFS(0, F_224_E008);
    R(0) = 16384;
    FS(0, F(1) - F(0));
    STFS(R(4) + 0, 0);
    st16(base, (R(5) + 4), R(0));
}

/* 0x809BA620: not read further (by use): no calls; fields + 1512 */
static void ebr_ba620(GM_CTX) {
    LFS(0, R(3) + 1512);
    FS(0, F(0) + F(1));
    STFS(R(3) + AC_POS_X, 0);
}

/* 0x809BA630: daEnBigpileRight_c::dtor (vtable 0x80AD9888 + 0x48) */
static void ebr_dtor(GM_CTX) {
    I2_FN(0x809BA630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1544;
            BL(0x809BA664u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x809BA670u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x809BA67Cu, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809BA688u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809BA694u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809BA6A0u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BA6B0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BA6D0: the profile's build (EN_BIGPILE_UNDER): new daEnBigpileUnder_c, its constructor inlined (the vtable 0x80AD9B38) */
static void ebu_build(GM_CTX) {
    I2_FN(0x809BA6D0u);
    gptr sp = gm_frame_sp;
    R(3) = 1744;
    BL(0x809BA6F0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BA700u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80301BF8;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809BA714u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809BA724u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x809BA744u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x809BA76Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1544;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x809BA784u, hle___ct__13ActivePhysicsFv);
        R(3) = EBU_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809BA7B0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void ebu_ba7b0(GM_CTX) {
    I2_FN(0x809BA7B0u);
    NV_R(31, EBU_RO_E010);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 0;
    R(3) = R(3) + 328;
    BL(0x809BA7E0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1544;
    R(5) = R(31) + 36;
    BL(0x809BA7F0u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 72);
    R(0) = 3;
    LFS(2, R(31) + 76);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 80);
    LFS(0, R(31) + 84);
    gm_set_u8(R(30) + 1702, (uint8_t)R(0));
    STFS(R(30) + 1608, 3);
    STFS(R(30) + 1612, 2);
    STFS(R(30) + 1616, 1);
    STFS(R(30) + 1620, 0);
    BL(0x809BA820u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1544;
    BL(0x809BA828u, hle_ActivePhysics_AddToList);
}

/* 0x809BA840: not read further (by use): no calls */
static void ebu_ba840(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = EBU_RO_E010;
    R(4) = 0x80430000u;
    LFS(1, R(6) + 88);
    LFS(0, F_256);
    FS(3, F(1) + F(0));
    LFS(2, F_80);
    LFS(1, R(6) + 92);
    LFS(0, R(6) + 96);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 824, 3);
    STFS(R(3) + 828, 3);
    STFS(R(3) + 832, 2);
    STFS(R(3) + 836, 2);
}

/* 0x809BA8A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebu_noop_ba8a0(GM_CTX) {
    return;
}

/* 0x809BA8B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebu_noop_ba8b0(GM_CTX) {
    return;
}

/* 0x809BA8C0: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 841 */
static void ebu_ba8c0(GM_CTX) {
    I2_FN(0x809BA8C0u);
    gptr sp = gm_frame_sp;
    R(6) = EBU_RO_E010;
    R(7) = R(6) + 104;
    LFS(1, R(6) + 120);
    LFS(0, R(6) + 124);
    R(4) = sp + 24;
    R(9) = gm_u32(R(6) + 104);
    R(5) = sp + 8;
    R(8) = gm_u32(R(7) + 4);
    R(6) = gm_u32(R(7) + 8);
    R(0) = gm_u32(R(7) + 12);
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x809BA924u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BA940: not read further (by use): no calls */
static void ebu_ba940(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, R(4) + 4);
    LFS(0, F_224_E070);
    R(0) = 0;
    FS(0, F(1) + F(0));
    STFS(R(4) + 4, 0);
    st16(base, (R(5) + 4), R(0));
}

/* 0x809BA960: not read further (by use): no calls; fields + 176, + 188 */
static void ebu_ba960(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_LAST_POS_Y);
    FS(1, F(1) - F(0));
}

/* 0x809BA970: not read further (by use): no calls; fields + 1516 */
static void ebu_ba970(GM_CTX) {
    LFS(0, R(3) + 1516);
    FS(0, F(0) - F(1));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x809BA980: daEnBigpileUnder_c::dtor (vtable 0x80AD9B38 + 0x48) */
static void ebu_dtor(GM_CTX) {
    I2_FN(0x809BA980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1544;
            BL(0x809BA9B4u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x809BA9C0u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x809BA9CCu, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809BA9D8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809BA9E4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809BA9F0u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BAA00u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BAA20: the profile's build (EN_BIGPILE_UPPER): new daEnBigpileUpper_c, its constructor inlined (the vtable 0x80AD9DE8) */
static void en_build(GM_CTX) {
    I2_FN(0x809BAA20u);
    gptr sp = gm_frame_sp;
    R(3) = 1744;
    BL(0x809BAA40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BAA50u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = D_80301BF8;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809BAA64u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809BAA74u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x809BAA94u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x809BAABCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1544;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x809BAAD4u, hle___ct__13ActivePhysicsFv);
        R(3) = EN_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809BAB00: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void en_bab00(GM_CTX) {
    I2_FN(0x809BAB00u);
    NV_R(31, EN_RO_E090);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 0;
    R(3) = R(3) + 328;
    BL(0x809BAB30u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1544;
    R(5) = R(31) + 36;
    BL(0x809BAB40u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 72);
    R(0) = 3;
    LFS(2, R(31) + 76);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 80);
    LFS(0, R(31) + 84);
    gm_set_u8(R(30) + 1702, (uint8_t)R(0));
    STFS(R(30) + 1608, 3);
    STFS(R(30) + 1612, 2);
    STFS(R(30) + 1616, 1);
    STFS(R(30) + 1620, 0);
    BL(0x809BAB70u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1544;
    BL(0x809BAB78u, hle_ActivePhysics_AddToList);
}

/* 0x809BAB90: not read further (by use): no calls */
static void en_bab90(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = EN_RO_E090;
    R(4) = 0x80430000u;
    LFS(1, R(6) + 88);
    LFS(0, F_256);
    FS(3, F(1) + F(0));
    LFS(2, F_80);
    LFS(1, R(6) + 92);
    LFS(0, R(6) + 96);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 824, 3);
    STFS(R(3) + 828, 3);
    STFS(R(3) + 832, 2);
    STFS(R(3) + 836, 2);
}

/* 0x809BABF0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_babf0(GM_CTX) {
    return;
}

/* 0x809BAC00: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_bac00(GM_CTX) {
    return;
}

/* 0x809BAC10: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 841 */
static void en_bac10(GM_CTX) {
    I2_FN(0x809BAC10u);
    gptr sp = gm_frame_sp;
    R(6) = EN_RO_E090;
    R(7) = R(6) + 104;
    LFS(1, R(6) + 120);
    LFS(0, R(6) + 124);
    R(4) = sp + 24;
    R(9) = gm_u32(R(6) + 104);
    R(5) = sp + 8;
    R(8) = gm_u32(R(7) + 4);
    R(6) = gm_u32(R(7) + 8);
    R(0) = gm_u32(R(7) + 12);
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x809BAC74u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BAC90: not read further (by use): no calls */
static void en_bac90(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, R(4) + 4);
    LFS(0, F_224_E110);
    R(0) = -32768;
    FS(0, F(1) - F(0));
    STFS(R(4) + 4, 0);
    st16(base, (R(5) + 4), R(0));
}

/* 0x809BACB0: not read further (by use): no calls; fields + 176, + 188 */
static void en_bacb0(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_LAST_POS_Y);
    FS(1, F(1) - F(0));
}

/* 0x809BACC0: not read further (by use): no calls; fields + 1516 */
static void en_bacc0(GM_CTX) {
    LFS(0, R(3) + 1516);
    FS(0, F(0) + F(1));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x809BACD0: daEnBigpileUpper_c::dtor (vtable 0x80AD9DE8 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x809BACD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1544;
            BL(0x809BAD04u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x809BAD10u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x809BAD1Cu, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809BAD28u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809BAD34u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809BAD40u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BAD50u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BAD70: the profile's build (EN_MORTON_BIGPILE): new daEnMortonBigPile_c, its constructor inlined (the vtable 0x80ADA0C8) */
static void emb_build(GM_CTX) {
    I2_FN(0x809BAD70u);
    gptr sp = gm_frame_sp;
    R(3) = 1704;
    BL(0x809BAD90u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BADA0u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EMB_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809BADB4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809BADC4u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x809BADE4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x809BAE0Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1520;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x809BAE24u, hle___ct__13ActivePhysicsFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809BAE50: not read further (by use): no calls */
static void emb_bae50(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAE60: not read further (by use): no calls */
static void emb_bae60(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAE70: not read further (by use): no calls */
static void emb_bae70(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAE80: not read further (by use): no calls */
static void emb_bae80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAE90: not read further (by use): no calls */
static void emb_bae90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAEA0: not read further (by use): no calls */
static void emb_baea0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x809BAEB0: daEnMortonBigPile_c::create (vtable 0x80ADA0C8 + 0x8) */
static void emb_create(GM_CTX) {
    I2_FN(0x809BAEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809BAEC8u, hle_fn_3_18190);
    R(5) = gm_u32(R(31) + FB_PARAM);
    R(3) = 0x80AD0000u;
    LFS(3, F_1_E174);
    R(3) = R(31);
    LFS(2, R(31) + AC_POS_X);
    R(4) = rotl32(R(5), 16) & 0xFFu;
    R(0) = rotl32(R(5), 20) & 0xFF0u;
    R(6) = R(5) & 0xFFu;
    LFS(1, R(31) + AC_POS_Y);
    R(5) = rotl32(R(5), 24) & 0xFFu;
    LFS(0, R(31) + AC_POS_Z);
    R(0) = R(0) - R(4);
    STFS(R(31) + AC_SCALE_X, 3);
    STFS(R(31) + AC_SCALE_Y, 3);
    STFS(R(31) + AC_SCALE_Z, 3);
    STFS(R(31) + 1508, 2);
    STFS(R(31) + 1512, 1);
    STFS(R(31) + 1516, 0);
    gm_set_u32(R(31) + 1688, R(6));
    gm_set_u32(R(31) + 1692, R(5));
    gm_set_u32(R(31) + 1684, R(0));
    BL(0x809BAF20u, hle_fn_3_185B0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EMB_SID_STOP;
    ctx->ctr = R(12);
    { ctx->lr = 0x809BAF3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BAF60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4, + 1460 (by use) */
static void emb_createModel_af60(GM_CTX) {
    I2_FN(0x809BAF60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809BAF98u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AE0000u);
    R(5) = EMB_DATA_A094;
    R(4) = R(31) - 24408;
    R(3) = R(3) + 4;
    BL(0x809BAFB8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) - 24408;
    BL(0x809BAFC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809BAFECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809BAFF4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(31) - 24408;
    BL(0x809BB000u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1460, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1464;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(30));
    BL(0x809BB028u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1348;
    LFS(1, F_1_E174);
    R(4) = R(29) + 1464;
    BL(0x809BB03Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1460);
    R(3) = R(29) + 1464;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x809BB05Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(0) = rotl32(R(0), 7) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(31) - 7820);
        R(3) = R(29) + 1464;
        R(4) = 0;
        BL(0x809BB07Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1464;
        LFS(1, F_0_E178);
        R(4) = 0;
        BL(0x809BB094u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29) + 1344;
    R(4) = EMB_DATA_A0A8;
    BL(0x809BB0A4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x809BB0CCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1416;
    R(4) = 0;
    R(5) = 0;
    BL(0x809BB0DCu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_E174);
    R(4) = R(29) + 1416;
    BL(0x809BB0F0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1416;
    LFS(1, F_0_E178);
    R(4) = 0;
    BL(0x809BB104u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x809BB10Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809BB130: daEnMortonBigPile_c::execute (vtable 0x80ADA0C8 + 0x20) */
static void emb_execute(GM_CTX) {
    I2_FN(0x809BB130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BB158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809BB160u, hle_fn_3_18560);
    R(3) = R(31);
    BL(0x809BB168u, hle_fn_3_18470);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BB180: daEnMortonBigPile_c::draw (vtable 0x80ADA0C8 + 0x2C) */
static void emb_draw(GM_CTX) {
    I2_FN(0x809BB180u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BB19Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809BB1B0: daEnMortonBigPile_c::deleteReady (vtable 0x80ADA0C8 + 0x38) */
static void emb_deleteReady(GM_CTX) {
    return;
}

/* 0x809BB1C0: daEnMortonBigPile_c::doDelete (vtable 0x80ADA0C8 + 0x14) */
static void emb_doDelete(GM_CTX) {
    I2_FN(0x809BB1C0u);
    R(3) = R(3) + 1520;
    BL(0x809BB1D4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x809BB1F0: daEnMortonBigPile_c::postExecute (vtable 0x80ADA0C8 + 0x28) */
static void emb_postExecute(GM_CTX) {
    I2_FN(0x809BB1F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1520;
        BL(0x809BB21Cu, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x809BB228u, hle_afterExecute__5dEn_cFi);
}

/* 0x809BB240: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void emb_calcModel_b240(GM_CTX) {
    I2_FN(0x809BB240u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, F_224_E17C);
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x809BB2A0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809BB2B4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809BB2C8u, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809BB2DCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809BB2F0u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809BB2FCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809BB308u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809BB314u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809BB330: not read further (by use): no calls; fields + 176, + 188, + 258 */
static void emb_bb330(GM_CTX) {
    GM_FN(0x809BB330u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_512);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_LAST_POS_Y);
    FS(1, F(2) - F(1));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(0) = (int16_t)R(4);
    if (CMPS(R(0), 2560) > 0) {
        R(4) = 2560;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = R(0) + R(4);
    st16(base, (R(3) + 258), R(0));
}

/* 0x809BB380: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void emb_bb380(GM_CTX) {
    I2_FN(0x809BB380u);
    NV_R(31, EMB_RO_E118);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 20;
    R(3) = R(3) + 328;
    BL(0x809BB3B0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1520;
    R(5) = R(31) + 56;
    BL(0x809BB3C0u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 108);
    R(0) = 3;
    LFS(2, R(31) + 112);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 116);
    LFS(0, R(31) + 92);
    gm_set_u8(R(30) + 1678, (uint8_t)R(0));
    STFS(R(30) + 1584, 3);
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x809BB3F0u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1520;
    BL(0x809BB3F8u, hle_ActivePhysics_AddToList);
}

/* 0x809BB410: not read further (by use): calls fn_8015F470 */
static void emb_bb410(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(3) = R(3) + AC_SPEED_F;
    R(4) = R(5) - 7912;
    LFS(2, F_0_1);
    LFS(1, R(4) + 4);
    fn_8015F470(ctx, base); return;
}

/* 0x809BB430: not read further (by use): calls fn_8015F470 */
static void emb_bb430(GM_CTX) {
    R(3) = R(3) + AC_SPEED_F;
    R(4) = EMB_RO_E118;
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 8);
    fn_8015F470(ctx, base); return;
}

/* 0x809BB450: not read further (by use): calls startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib */
static void emb_bb450(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 2;
    R(3) = gm_u32(R(3) - 24568);
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60(ctx, base); return;
}

/* 0x809BB470: probably a sound at a position (startSound / holdSound); calls fn_800B30C0, getDispCenterY__8dGameComFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 180 (by use) */
static void emb_playSound_b470(GM_CTX) {
    I2_FN(0x809BB470u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809BB48Cu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x809BB494u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    LFS(0, R(30) + AC_POS_Z);
    R(4) = sp + 16;
    STFS(sp + 24, 0);
    BL(0x809BB4B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 734;
    R(6) = 0;
    BL(0x809BB4C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809BB4E0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void emb_effect_b4e0(GM_CTX) {
    I2_FN(0x809BB4E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(0, F_5500_E190);
    R(4) = 0;
    LFS(2, R(3) + AC_POS_Y);
    R(7) = 0;
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 8, 1);
    R(3) = EMB_DATA_A0B4;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x809BB524u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x809BB540: not read further (by use): no calls */
static void emb_bb540(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24816);
    R(3) = gm_u32(R(3) + 352);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BB560: not read further (by use): no calls */
static void emb_bb560(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24816);
    R(3) = gm_u32(R(3) + 352);
    R(0) = R(3) - 2;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809BB580: daEnMortonBigPile_c::EtcDamageCheck (vtable 0x80ADA0C8 + 0xF0; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_EtcDamageCheck(GM_CTX) {
    I2_FN(0x809BB580u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 304);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB5C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(0) = gm_u8(R(31) + 45);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + 308);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB5F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809BB630: daEnMortonBigPile_c::hitCallback_Fire (vtable 0x80ADA0C8 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809BB630u);
    BL(0x809BB640u, hle_fn_80097E50);
    R(3) = 1;
}

/* 0x809BB660: daEnMortonBigPile_c::hitCallback_Ice (vtable 0x80ADA0C8 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809BB660u);
    BL(0x809BB670u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809BB690: not read further (by use): no calls; fields + 916, + 1280, + 1684, + 1692 */
static void emb_bb690(GM_CTX) {
    I2_FN(0x809BB690u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BB6B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EMB_SID_STOP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BB6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1684);
        st16(base, (R(31) + 1280), R(0));
    } else {
        R(0) = gm_u32(R(31) + 1692);
        st16(base, (R(31) + 1280), R(0));
    }
}

/* 0x809BB700: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bb700(GM_CTX) {
    return;
}

/* 0x809BB710: not read further (by use): calls emb_bb560; fields + 96, + 1280 */
static void emb_bb710(GM_CTX) {
    I2_FN(0x809BB710u);
    NV_R(31, R(3));
    BL(0x809BB728u, hle_fn_3_18790);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_FADEOUT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB74Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_GOMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809BB790: not read further (by use): no calls */
static void emb_bb790(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0_E178);
    STFS(R(3) + AC_SPEED_F, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x809BB7B0: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bb7b0(GM_CTX) {
    return;
}

/* 0x809BB7C0: not read further (by use): calls emb_bb560, emb_bb410; fields + 96, + 176, + 268, + 864, + 1280, + 1512 */
static void emb_bb7c0(GM_CTX) {
    I2_FN(0x809BB7C0u);
    NV_R(31, EMB_RO_E118);
    NV_R(30, R(3));
    BL(0x809BB7E4u, hle_fn_3_18790);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_FADEOUT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB808u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = 3;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30);
            BL(0x809BB898u, hle_fn_3_18640);
            LFS(3, R(30) + AC_POS_Y);
            LFS(2, R(30) + AC_SPEED_F);
            LFS(1, R(30) + 1512);
            LFS(0, R(31) + 128);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            STFS(R(30) + AC_POS_Y, 2);
            if (wm_fle(GM_PASS, 2, 0)) {
                STFS(R(30) + AC_POS_Y, 0);
                R(3) = R(30);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = EMB_SID_RETWAIT;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809BB8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x809BB834u, hle_fn_3_18640);
    LFS(3, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_SPEED_F);
    LFS(1, R(30) + 1512);
    LFS(0, R(31) + 124);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    STFS(R(30) + AC_POS_Y, 2);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    LFS(0, R(31) + 96);
    R(3) = 60;
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    STFS(R(30) + AC_SPEED_F, 0);
    STFS(R(30) + AC_POS_Y, 1);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809BB900: not read further (by use): calls emb_playSound_b470, emb_bb450, emb_effect_b4e0; fields + 1280, + 1688 */
static void emb_bb900(GM_CTX) {
    I2_FN(0x809BB900u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1688);
    st16(base, (R(3) + 1280), R(0));
    BL(0x809BB920u, hle_fn_3_186A0);
    R(3) = R(31);
    BL(0x809BB928u, hle_fn_3_18680);
    R(3) = R(31);
    BL(0x809BB930u, hle_fn_3_18710);
}

/* 0x809BB950: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bb950(GM_CTX) {
    return;
}

/* 0x809BB960: not read further (by use): calls emb_bb560; fields + 96, + 1280 */
static void emb_bb960(GM_CTX) {
    I2_FN(0x809BB960u);
    NV_R(31, R(3));
    BL(0x809BB978u, hle_fn_3_18790);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_FADEOUT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB99Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_RETMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BB9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809BB9E0: not read further (by use): no calls */
static void emb_bb9e0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_E178);
    STFS(R(3) + AC_SPEED_F, 0);
}

/* 0x809BB9F0: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bb9f0(GM_CTX) {
    return;
}

/* 0x809BBA00: not read further (by use): calls emb_bb560, emb_bb430; fields + 96, + 176, + 268, + 1512 */
static void emb_bba00(GM_CTX) {
    I2_FN(0x809BBA00u);
    NV_R(31, R(3));
    BL(0x809BBA18u, hle_fn_3_18790);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_FADEOUT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BBA3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31);
    BL(0x809BBA48u, hle_fn_3_18660);
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, R(31) + 1512);
    FS(1, F(2) + F(1));
    STFS(R(31) + AC_POS_Y, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = EMB_SID_GOWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BBA88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809BBAA0: not read further (by use): no calls */
static void emb_bbaa0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_E178);
    STFS(R(3) + AC_SPEED_F, 0);
}

/* 0x809BBAB0: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bbab0(GM_CTX) {
    return;
}

/* 0x809BBAC0: not read further (by use): calls emb_bb540; fields + 96 */
static void emb_bbac0(GM_CTX) {
    I2_FN(0x809BBAC0u);
    NV_R(31, R(3));
    BL(0x809BBAD8u, hle_fn_3_18770);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EMB_SID_GOWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BBAFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809BBB10: not read further (by use): calls removeFromList__13ActivePhysicsFv */
static void emb_bbb10(GM_CTX) {
    I2_FN(0x809BBB10u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x809BBB2Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1520;
    BL(0x809BBB34u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_0_E178);
    STFS(R(31) + AC_SPEED_F, 0);
}

/* 0x809BBB60: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bbb60(GM_CTX) {
    return;
}

/* 0x809BBB70: not read further (by use): calls Delete__7fBase_cFv; fields + 176 */
static void emb_bbb70(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    R(5) = EMB_RO_E118;
    R(4) = 0x80430000u;
    LFS(0, R(5) + 16);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, R(4) + 60);
    if (!wm_fge(GM_PASS, 0, 1)) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x809BBBA4: (empty; no StateID or vtable here refers to it) (by use) */
static void emb_noop_bbba4(GM_CTX) {
    return;
}

/* 0x809BBBB0: daEnMortonBigPile_c::YoshiDamageCheck (vtable 0x80ADA0C8 + 0xEC; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809BBBC0: daEnMortonBigPile_c::PlDamageCheck (vtable 0x80ADA0C8 + 0xE8; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_PlDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809BBBD0: daEnMortonBigPile_c::EnDamageCheck (vtable 0x80ADA0C8 + 0xE4; the slot's name from NSMBW-Decomp's dEn_c) */
static void emb_EnDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809BBBE0: daEnMortonBigPile_c::dtor (vtable 0x80ADA0C8 + 0x48) */
static void emb_dtor(GM_CTX) {
    I2_FN(0x809BBBE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1520;
        BL(0x809BBC10u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1464;
        R(4) = -1;
        BL(0x809BBC1Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x809BBC28u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809BBC34u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809BBC40u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809BBC4Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BBC5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BBC80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void emb_sinit(GM_CTX) {
    I2_FN(0x809BBC80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, EMB_PROFILE);
    R(5) = R(29) + 776;
    R(11) = gm_u32(R(29) + 776);
    R(4) = R(29) + 788;
    R(3) = R(29) + 800;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, EMB_BSS_2328);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 992);
    R(8) = gm_u32(R(29) + 788);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 800);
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
    BL(0x809BBD00u, hle_fn_3_18080);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x809BBD10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(11) = gm_u32(sp + 220);
    NV_R(30, EMB_DATA_A54C);
    R(10) = gm_u32(sp + 200);
    NV_R(31, 0x809C0000u);
    R(9) = gm_u32(sp + 204);
    R(4) = R(31) - 15888;
    R(8) = gm_u32(sp + 208);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809BBD7Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 812;
    R(4) = R(29) + 824;
    R(3) = R(29) + 836;
    R(11) = gm_u32(R(29) + 812);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1028);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 824);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 836);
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
    BL(0x809BBDD8u, hle_fn_3_18090);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x809BBDE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 15888;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809BBE48u, __register_global_object_809A2E40);
    R(5) = R(29) + 848;
    R(4) = R(29) + 860;
    R(3) = R(29) + 872;
    R(11) = gm_u32(R(29) + 848);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1064);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 860);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 872);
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
    BL(0x809BBEA4u, hle_fn_3_180A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x809BBEB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 15888;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809BBF14u, __register_global_object_809A2E40);
    R(5) = R(29) + 884;
    R(4) = R(29) + 896;
    R(3) = R(29) + 908;
    R(11) = gm_u32(R(29) + 884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1100);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 908);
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
    BL(0x809BBF70u, hle_fn_3_180B0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x809BBF80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 15888;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x809BBFE0u, __register_global_object_809A2E40);
    R(5) = R(29) + 920;
    R(4) = R(29) + 932;
    R(3) = R(29) + 944;
    R(11) = gm_u32(R(29) + 920);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1140);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 932);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 944);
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
    BL(0x809BC03Cu, hle_fn_3_180C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x809BC04Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 15888;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809BC0ACu, __register_global_object_809A2E40);
    R(5) = R(29) + 956;
    R(4) = R(29) + 968;
    R(3) = R(29) + 980;
    R(11) = gm_u32(R(29) + 956);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1180);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 968);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 980);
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
    BL(0x809BC108u, hle_fn_3_180D0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x809BC118u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 15888;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809BC178u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x809BC530: the profile's build (EN_BIRIKYU): new daEnBirikyu_c, its constructor inlined (the vtable 0x80ADA5F8) */
static void enb_build(GM_CTX) {
    I2_FN(0x809BC530u);
    R(3) = 1840;
    BL(0x809BC550u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BC560u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = ENB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809BC574u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809BC584u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809BC590u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = ENB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x809BC5B8u, hle___ct__12mAllocator_cFv);
        NV_R(29, R(30) + 1524);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x809BC5D4u, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80AD0000u;
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        LFS(0, F_0_E1A0);
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 1824, R(31));
        STFS(R(30) + 1828, 0);
    }
    R(3) = R(30);
}

/* 0x809BC630: daEnBirikyu_c::create (vtable 0x80ADA5F8 + 0x8) */
static void enb_create(GM_CTX) {
    I2_FN(0x809BC630u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809BC64Cu, hle_fn_3_19980);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_POS_X);
        LFS(0, F_8);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 27) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, F_8);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(6) = gm_u32(R(30) + FB_PARAM);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    R(0) = rotl32(R(6), 2) & 0x4u;
    R(5) = D_8042BB20;
    LFS(1, F_0_E1A0);
    R(4) = R(6) & 0x1u;
    LFS(2, R(5) + R(0));
    NV_R(31, 0);
    LFS(0, F_8);
    R(3) = R(30) + 1156;
    gm_set_u8(R(30) + 913, (uint8_t)R(4));
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    STFS(R(30) + AC_POS_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    st16(base, (R(30) + AC_ANGLE_Y), R(31));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    BL(0x809BC700u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    LFS(2, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + 1512, 2);
    STFS(R(30) + 1516, 1);
    STFS(R(30) + 1520, 0);
    gm_set_u8(R(30) + 877, (uint8_t)R(31));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BC730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BC750: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void enb_createModel_c750(GM_CTX) {
    I2_FN(0x809BC750u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, ENB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809BC790u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x809BC7A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 32;
    BL(0x809BC7B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x809BC7DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809BC7E4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 40;
    BL(0x809BC7F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(30));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809BC810u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 32;
    BL(0x809BC81Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1468;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809BC844u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BC85Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 28, R(31));
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x809BC878u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1468;
    LFS(1, F_1_E1D8);
    R(4) = 0;
    BL(0x809BC88Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(29) + 1316;
    BL(0x809BC894u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809BC8B0: daEnBirikyu_c::execute (vtable 0x80ADA5F8 + 0x20) */
static void enb_execute(GM_CTX) {
    I2_FN(0x809BC8B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BC8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809BC8E8u, hle_fn_3_19D00);
    R(0) = gm_u8(R(29) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BC908u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BC920u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_4 = 1;
    }
    if (!skip_4) {
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1468;
        LFS(1, F_0_E1A0);
        R(4) = 0;
        BL(0x809BC944u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    } else {
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 8;
        R(4) = R(29) + AC_POS_X;
        BL(0x809BC960u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 462;
        R(7) = 0;
        BL(0x809BC978u, fn_80198660);
        R(12) = gm_u32(R(29) + 1468);
        R(3) = R(29) + 1468;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BC98Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809BC998u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809BC9C0: daEnBirikyu_c::draw (vtable 0x80ADA5F8 + 0x2C) */
static void enb_draw(GM_CTX) {
    I2_FN(0x809BC9C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BC9DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809BC9F0: daEnBirikyu_c::deleteReady (vtable 0x80ADA5F8 + 0x38) */
static void enb_deleteReady(GM_CTX) {
    return;
}

/* 0x809BCA00: daEnBirikyu_c::doDelete (vtable 0x80ADA5F8 + 0x14) */
static void enb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809BCA10: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 96, + 913 */
static void enb_bca10(GM_CTX) {
    I2_FN(0x809BCA10u);
    NV_R(31, ENB_RO_E1A0);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = R(31) + 4;
    R(3) = R(3) + 328;
    BL(0x809BCA40u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809BCA48u, hle_ActivePhysics_AddToList);
    R(0) = gm_u8(R(30) + 913);
    R(7) = D_8042BB18;
    R(6) = 0x80430000u;
    LFS(0, R(31) + 56);
    R(5) = 0x80430000u;
    LFS(4, R(31) + 0);
    LFS(3, R(31) + 60);
    R(3) = R(30);
    R(0) = gm_u8(R(7) + R(0));
    R(4) = ENB_SID_WAIT;
    LFS(2, F_80);
    LFS(1, F_256);
    gm_set_u8(R(30) + 487, (uint8_t)R(0));
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 2);
    STFS(R(30) + 812, 1);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BCAB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809BCAD0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1828 (by use) */
static void enb_calcModel_cad0(GM_CTX) {
    I2_FN(0x809BCAD0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + 1828);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x809BCB2Cu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809BCB40u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809BCB54u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809BCB68u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809BCB7Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809BCB88u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809BCB94u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809BCBA0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x809BCBA8u, hle_fn_3_19E40);
}

/* 0x809BCBC0: not read further (by use): no calls; fields + 1824, + 1828 */
static void enb_bcbc0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1824);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1824, R(0));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1828);
        LFS(0, F_0_125);
        FS(0, F(1) - F(0));
        STFS(R(3) + 1828, 0);
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1828);
    LFS(0, F_0_125);
    FS(0, F(1) + F(0));
    STFS(R(3) + 1828, 0);
}

/* 0x809BCC10: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void enb_bcc10(GM_CTX) {
    I2_FN(0x809BCC10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809BCC2Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 0;
    BL(0x809BCC3Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1512;
    BL(0x809BCC48u, hle_fn_8016F130);
}

/* 0x809BCC60: daEnBirikyu_c::createIceActor (vtable 0x80ADA5F8 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_createIceActor(GM_CTX) {
    I2_FN(0x809BCC60u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(5) = ENB_RO_E1A0;
    LFS(2, R(5) + 72);
    R(0) = 4096;
    R(4) = sp + 32;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + 1828);
    LFS(5, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    FS(1, F(1) + F(0));
    LFS(0, R(5) + 68);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 36, R(6));
    FS(4, F(1) - F(0));
    LFS(1, R(5) + 76);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(5) + 0);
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
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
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
    BL(0x809BCD44u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809BCD60u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809BCD80: daEnBirikyu_c::Normal_VsPlHitCheck (vtable 0x80ADA5F8 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809BCD80u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BCDB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BCDC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 4);
        R(4) = R(30);
        R(5) = 9;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BCDF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENB_SID_ATTACK;
            ctx->ctr = R(12);
            { ctx->lr = 0x809BCE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809BCE30: daEnBirikyu_c::Normal_VsYoshiHitCheck (vtable 0x80ADA5F8 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809BCE30u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BCE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BCE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 4);
        R(4) = R(30);
        R(5) = 9;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BCEA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENB_SID_ATTACK;
            ctx->ctr = R(12);
            { ctx->lr = 0x809BCEC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809BCEE0: daEnBirikyu_c::initializeState_Wait (its StateID's, sinit) */
static void enb_initializeState_Wait(GM_CTX) {
    I2_FN(0x809BCEE0u);
    gptr sp = gm_frame_sp;
    R(4) = ENB_DATA_A5E0;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809BCF08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809BCF20u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_1_E1D8);
    R(4) = R(30) + 1412;
    BL(0x809BCF34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 7720);
    R(3) = R(30) + 1412;
    BL(0x809BCF40u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809BCF60: daEnBirikyu_c::finalizeState_Wait (its StateID's, sinit) */
static void enb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809BCF70: daEnBirikyu_c::executeState_Wait (its StateID's, sinit) */
static void enb_executeState_Wait(GM_CTX) {
    I2_FN(0x809BCF70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809BCF98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809BCFA0u, hle_fn_3_19DF0);
    R(12) = gm_u32(R(31) + 1524);
    R(3) = R(31) + 1524;
    R(6) = R(31) + 1512;
    R(12) = gm_u32(R(12) + 160);
    R(4) = ENB_DATA_A9C8;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809BCFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809BCFE0: daEnBirikyu_c::initializeState_Attack (its StateID's, sinit) */
static void enb_initializeState_Attack(GM_CTX) {
    I2_FN(0x809BCFE0u);
    gptr sp = gm_frame_sp;
    R(4) = ENB_DATA_A5EC;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809BD008u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809BD020u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_1_E1D8);
    R(4) = R(30) + 1412;
    BL(0x809BD034u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 7720);
    R(3) = R(30) + 1412;
    BL(0x809BD040u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u8(R(30) + 910);
    R(0) = 120;
    gm_set_u32(R(30) + 1820, R(0));
    R(0) = R(3) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 910, (uint8_t)R(0));
}

/* 0x809BD070: daEnBirikyu_c::finalizeState_Attack (its StateID's, sinit) */
static void enb_finalizeState_Attack(GM_CTX) {
    R(0) = gm_u8(R(3) + 910);
    R(0) = R(0) | 0x8u;
    gm_set_u8(R(3) + 910, (uint8_t)R(0));
}

/* 0x809BD080: daEnBirikyu_c::executeState_Attack (its StateID's, sinit) */
static void enb_executeState_Attack(GM_CTX) {
    I2_FN(0x809BD080u);
    NV_R(31, R(3));
    BL(0x809BD098u, hle_fn_3_19DF0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BD0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x809BD0B4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1820);
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 1820, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x809BD0E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = R(3);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809BD0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809BD110: daEnBirikyu_c::initializeState_DieFall (vtable 0x80ADA5F8 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809BD110u);
    gptr sp = gm_frame_sp;
    R(4) = ENB_DATA_A5E0;
    NV_R(31, ENB_RO_E1A0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809BD140u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809BD158u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 56);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809BD168u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1412;
    BL(0x809BD174u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1412;
    BL(0x809BD180u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = gm_u8(R(30) + 1072);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(7));
    R(8) = 0;
    R(5) = gm_u32(R(30) + 1064);
    R(3) = R(31) + 40;
    R(4) = (int8_t)R(4);
    LFS(1, R(31) + 0);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    LFS(4, R(30) + 1056);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = (R(31) + 96); FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(2, R(31) + 40);
    FS(3, F(0) - F(3));
    LFS(0, R(3) + 4);
    R(6) = gm_u8(R(30) + 1073);
    gm_set_u32(R(30) + 628, R(8));
    FS(2, F(3) * F(2));
    R(6) = (int8_t)R(6);
    gm_set_u8(R(30) + 1113, (uint8_t)R(7));
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + AC_ACCEL_Y, 4);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 0);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(3) = gm_u32(R(3) - 24496);
            R(4) = R(30);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x809BD234u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPS(R(6), 50) == 0) {
                R(3) = 0x80430000u;
                LFS(2, R(31) + 80);
                R(3) = gm_u32(R(3) - 24496);
                R(4) = R(30);
                BL(0x809BD254u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(0) = gm_u8(R(30) + 913);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(0, R(31) + 84);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        LFS(0, R(31) + 88);
        STFS(R(30) + AC_POS_Z, 0);
    }
}

/* 0x809BD290: daEnBirikyu_c::finalizeState_DieFall (vtable 0x80ADA5F8 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809BD2A0: daEnBirikyu_c::executeState_DieFall (vtable 0x80ADA5F8 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_executeState_DieFall(GM_CTX) {
    I2_FN(0x809BD2A0u);
    R(5) = D_8042C1A0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1113);
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(5) = gm_u8(R(5) + R(0));
    R(4) = R(4) - 100;
    st16(base, (R(3) + AC_ANGLE_X), R(4));
    R(5) = (int8_t)R(5);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(4) = ((int32_t)R(5) * 2500);
    R(4) = (int16_t)R(4);
    R(0) = R(0) + R(4);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BD2F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809BD300u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809BD308u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_E1D8);
    R(4) = R(31) + AC_POS_X;
    BL(0x809BD31Cu, hle_DoStuffAndMarkDead);
}

/* 0x809BD330: daEnBirikyu_c::hitCallback_WireNet (vtable 0x80ADA5F8 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_WireNet(GM_CTX) {
    R(3) = 1;
}

/* 0x809BD340: daEnBirikyu_c::hitCallback_Cannon (vtable 0x80ADA5F8 + 0x128; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_Cannon(GM_CTX) {
    R(3) = 0;
}

/* 0x809BD350: daEnBirikyu_c::hitCallback_HipAttk (vtable 0x80ADA5F8 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x809BD360: daEnBirikyu_c::dtor (vtable 0x80ADA5F8 + 0x48) */
static void enb_dtor(GM_CTX) {
    I2_FN(0x809BD360u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5F4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809BD3A4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809BD3B8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1468;
    R(4) = -1;
    BL(0x809BD3C4u, hle___dt__Q23m3d8anmClr_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809BD3D4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809BD3E0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809BD3ECu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809BD3F8u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809BD408u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809BD430: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enb_sinit(GM_CTX) {
    I2_FN(0x809BD430u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ENB_PROFILE);
    R(3) = R(29) + 736;
    NV_R(27, gm_u32(R(29) + 736));
    R(6) = R(29) + 748;
    R(5) = R(29) + 760;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENB_BSS_24A8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 844;
    R(10) = gm_u32(R(29) + 748);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 760);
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
    BL(0x809BD4B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, ENB_DATA_A994);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 10544;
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
    BL(0x809BD51Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 772;
    R(6) = R(29) + 784;
    R(5) = R(29) + 796;
    NV_R(27, gm_u32(R(29) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 796);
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
    BL(0x809BD57Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 10544;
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
    BL(0x809BD5D8u, __register_global_object_809A2E40);
    R(5) = R(29) + 808;
    R(4) = R(29) + 820;
    R(3) = R(29) + 832;
    R(11) = gm_u32(R(29) + 808);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 904);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 820);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 832);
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
    BL(0x809BD634u, hle_fn_3_1A9C0);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x809BD644u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ENB_DATA_A960;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809BD730;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x809BD6B0u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x809BD790: not read further (by use): no calls */
static void enb_bd790(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809BDA80: the profile's build (EN_BIRIKYU_MAKER): new daEnBirikyuMaker_c, its constructor inlined (the vtable 0x80ADA9E8) */
static void enbm_build(GM_CTX) {
    I2_FN(0x809BDA80u);
    R(3) = 1584;
    BL(0x809BDA98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BDAA8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = ENBM_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809BDABCu, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 1552, R(0));
    }
    R(3) = R(31);
}

/* 0x809BDAE0: not read further (by use): calls __dl__FPv */
static void enbm_bdae0(GM_CTX) {
    I2_FN(0x809BDAE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809BDB08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809BDB20: not read further (by use): calls __dl__FPv */
static void enbm_bdb20(GM_CTX) {
    I2_FN(0x809BDB20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809BDB48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809BDB60: not read further (by use): calls __dl__FPv */
static void enbm_bdb60(GM_CTX) {
    I2_FN(0x809BDB60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809BDB88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809BDBA0: not read further (by use): calls __dl__FPv */
static void enbm_bdba0(GM_CTX) {
    I2_FN(0x809BDBA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809BDBC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809BDBE0: not read further (by use): calls __dl__FPv */
static void enbm_bdbe0(GM_CTX) {
    I2_FN(0x809BDBE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809BDC08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809BDC20: daEnBirikyuMaker_c::create (vtable 0x80ADA9E8 + 0x8) */
static void enbm_create(GM_CTX) {
    I2_FN(0x809BDC20u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(5) - 7656); FU(2) = ld64(base, ea_); }
    NV_R(31, R(3));
    LFS(0, R(4) - 7664);
    R(6) = gm_u32(R(3) + 4);
    LFS(4, R(3) + 172);
    R(6) = rotl32(R(6), 24) & 0xFu;
    LFS(3, R(3) + 176);
    R(6) = R(6) + 1;
    gm_set_u32(sp + 12, R(6));
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    STFS(R(3) + 1572, 4);
    FS(1, F(1) - F(2));
    LFS(2, R(3) + 180);
    STFS(R(3) + 1576, 3);
    FS(0, F(0) * F(1));
    STFS(R(3) + 1580, 2);
    STFS(R(3) + 1568, 0);
    BL(0x809BDC88u, hle_fn_3_1AF70);
    R(3) = R(31);
    BL(0x809BDC90u, hle_fn_3_1AFE0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809BDCB0: daEnBirikyuMaker_c::execute (vtable 0x80ADA9E8 + 0x20) */
static void enbm_execute(GM_CTX) {
    I2_FN(0x809BDCB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 1556));
    if (CMPU(R(0), 0xFFFFu) == 0) {
        BL(0x809BDCD4u, hle_fn_3_1B1F0);
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(3) + 1552);
    R(4) = rotl32(R(0), 20) & 0xFu;
    R(0) = R(4) + 1;
    if (CMPS(R(5), R(0)) < 0) {
        BL(0x809BDCF4u, hle_fn_3_1B210);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 1552);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 1552, R(0));
        }
    }
    R(3) = R(31);
    BL(0x809BDD10u, hle_fn_3_1B190);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BDD30: daEnBirikyuMaker_c::doDelete (vtable 0x80ADA9E8 + 0x14) */
static void enbm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809BDD40: not read further (by use): calls fn_800C10F0, fn_800C1580; fields + 4, + 172, + 176 */
static void enbm_bdd40(GM_CTX) {
    I2_FN(0x809BDD40u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(8) = ENBM_RO_E220;
    R(4) = sp + 8;
    R(6) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(3) = R(3) + 1316;
    R(0) = rotl32(R(7), 21) & 0x20u;
    R(7) = rotl32(R(7), 10) & 0x1Cu;
    R(0) = R(8) + R(0);
    LFS(1, R(7) + R(0));
    BL(0x809BDD94u, fn_800C10F0);
    R(3) = R(31) + 1316;
    BL(0x809BDD9Cu, fn_800C1580);
}

/* 0x809BDDB0: not read further (by use): no calls; fields + 4, + 1556, + 1558 */
static void enbm_bddb0(GM_CTX) {
    I2_FN(0x809BDDB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(4) = 0x10000u;
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1556), R(0));
    R(4) = rotl32(R(5), 20) & 0xFu;
    R(5) = 0;
    R(4) = R(4) + 1;
    st16(base, (R(3) + 1558), R(0));
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 5)) {
        R(11) = sp + 32;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 8);
    R(7) = R(4) - 8;
    if (CR_BIT(ctx, 1)) {
        R(8) = 0;
        if (!CR_BIT(ctx, 4)) {
            R(6) = 0x80000000u;
            R(0) = R(6) - 2;
            if (CMPS(R(4), R(0)) <= 0) {
                R(8) = 1;
            }
        }
        if (CMPS(R(8), 0) != 0) {
            R(6) = R(7) + 7;
            R(0) = 1;
            R(6) = rotl32(R(6), 29) & 0x1FFFFFFFu;
            ctx->ctr = R(6);
            if (CMPS(R(7), 0) > 0) {
                for (;;) {
                    R(6) = R(5) + 1;
                    { uint32_t s_ = R(5) & 63; R(7) = s_ > 31 ? 0 : R(0) << s_; }
                    { uint32_t s_ = R(6) & 63; R(8) = s_ > 31 ? 0 : R(0) << s_; }
                    R(9) = R(5) + 4;
                    R(6) = R(5) + 3;
                    R(10) = ~(R(7) | R(7));
                    R(7) = R(5) + 2;
                    R(11) = ~(R(8) | R(8));
                    { uint32_t s_ = R(6) & 63; R(6) = s_ > 31 ? 0 : R(0) << s_; }
                    R(8) = R(5) + 5;
                    { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(0) << s_; }
                    { uint32_t s_ = R(9) & 63; R(9) = s_ > 31 ? 0 : R(0) << s_; }
                    NV_R(31, ~(R(6) | R(6)));
                    R(6) = R(5) + 7;
                    R(12) = ~(R(7) | R(7));
                    R(7) = R(5) + 6;
                    { uint32_t s_ = R(8) & 63; R(8) = s_ > 31 ? 0 : R(0) << s_; }
                    { uint32_t s_ = R(6) & 63; R(6) = s_ > 31 ? 0 : R(0) << s_; }
                    NV_R(29, ~(R(8) | R(8)));
                    { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(0) << s_; }
                    NV_R(27, ~(R(6) | R(6)));
                    R(8) = ld16(base, (R(3) + 1556));
                    NV_R(28, ~(R(7) | R(7)));
                    R(7) = R(10) & 0xFFFFu;
                    R(10) = R(8) & R(7);
                    R(8) = R(11) & 0xFFFFu;
                    R(6) = ld16(base, (R(3) + 1558));
                    NV_R(30, ~(R(9) | R(9)));
                    R(11) = R(31) & 0xFFFFu;
                    R(5) = R(5) + 8;
                    R(9) = R(6) & R(7);
                    R(6) = R(10) & R(8);
                    R(7) = R(12) & 0xFFFFu;
                    R(10) = R(30) & 0xFFFFu;
                    R(8) = R(9) & R(8);
                    R(9) = R(29) & 0xFFFFu;
                    R(6) = R(6) & R(7);
                    R(12) = R(8) & R(7);
                    R(8) = R(28) & 0xFFFFu;
                    R(6) = R(6) & R(11);
                    R(7) = R(27) & 0xFFFFu;
                    R(6) = R(6) & R(10);
                    R(11) = R(12) & R(11);
                    R(6) = R(6) & R(9);
                    R(10) = R(11) & R(10);
                    R(6) = R(6) & R(8);
                    R(9) = R(10) & R(9);
                    R(6) = R(6) & R(7);
                    st16(base, (R(3) + 1556), R(6));
                    R(8) = R(9) & R(8);
                    R(6) = R(8) & R(7);
                    st16(base, (R(3) + 1558), R(6));
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(0) = R(4) - R(5);
    R(7) = 1;
    ctx->ctr = R(0);
    if (CMPS(R(5), R(4)) < 0) {
        for (;;) {
            { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(7) << s_; }
            R(4) = ld16(base, (R(3) + 1556));
            R(6) = ~(R(0) | R(0));
            R(0) = ld16(base, (R(3) + 1558));
            R(6) = R(6) & 0xFFFFu;
            R(5) = R(5) + 1;
            R(4) = R(4) & R(6);
            st16(base, (R(3) + 1556), R(4));
            R(0) = R(0) & R(6);
            st16(base, (R(3) + 1558), R(0));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 32;
}

/* 0x809BDF60: not read further (by use): calls fn_800C1230, fn_800C12B0 */
static void enbm_bdf60(GM_CTX) {
    I2_FN(0x809BDF60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    BL(0x809BDF7Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1316;
    BL(0x809BDF88u, fn_800C12B0);
    LFS(1, sp + 8);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    STFS(R(31) + AC_POS_X, 1);
    NV_R(31, gm_u32(sp + 28));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
}

/* 0x809BDFC0: not read further (by use): calls Delete__13dStageActor_cFUc; fields + 1558 */
static void enbm_bdfc0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1558));
    R(0) = R(0) ^ 0xFFFFu;
    R(0) = cntlzw(R(0));
    R(4) = rotl32(R(0), 27) & 0xFFu;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x809BDFE0: not read further (by use): calls enbm_be0d0, PSVECMag; fields + 1552, + 1560, + 1562, + 1564, + 1568 */
static void enbm_bdfe0(GM_CTX) {
    I2_FN(0x809BDFE0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1552);
    if (CMPS(R(0), 0) == 0) {
        BL(0x809BE00Cu, hle_fn_3_1B300);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            return;
        }
        R(3) = 0x80AD0000u;
        R(0) = 0;
        LFS(0, F_0_E260);
        NV_R(31, 1);
        st16(base, (R(30) + 1560), R(0));
        STFS(R(30) + 1564, 0);
        R(3) = R(31);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = ld16(base, (R(3) + 1560));
        R(0) = R(4) + 1;
        st16(base, (R(3) + 1560), R(0));
        R(3) = R(3) + 196;
        BL(0x809BE04Cu, PSVECMag_801C14C0);
        LFS(2, R(30) + 1564);
        LFS(0, R(30) + 1568);
        FS(1, F(2) + F(1));
        STFS(R(30) + 1564, 1);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(3) = R(31);
            return;
        }
        R(3) = R(30);
        BL(0x809BE070u, hle_fn_3_1B300);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            return;
        }
        R(0) = ld16(base, (R(30) + 1560));
        NV_R(31, 1);
        st16(base, (R(30) + 1562), R(0));
        R(3) = R(31);
        return;
    }
    R(4) = ld16(base, (R(3) + 1560));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1560), R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(3) + 1562));
        st16(base, (R(3) + 1560), R(0));
        BL(0x809BE0A8u, hle_fn_3_1B300);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x809BE0D0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_3_BC520; fields + 0, + 4, + 1552, + 1572, + 1576, + 1580 */
static void enbm_be0d0(GM_CTX) {
    I2_FN(0x809BE0D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x7010000u;
    R(6) = 0;
    R(0) = R(4) + 1;
    R(7) = 0;
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + 1580);
    LFS(1, R(3) + 1576);
    R(4) = R(5) & R(0);
    LFS(2, R(3) + 1572);
    R(5) = sp + 8;
    STFS(sp + 8, 2);
    R(3) = 142;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809BE124u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + 0);
        BL(0x809BE138u, hle_fn_3_BC520);
        R(0) = gm_u32(R(30) + 1552);
        gm_set_u32(R(31) + 2080, R(0));
    }
    R(3) = R(31);
}

/* 0x809BE160: daEnBirikyuMaker_c::draw (vtable 0x80ADA9E8 + 0x2C) */
static void enbm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809BE170: daEnBirikyuMaker_c::dtor (vtable 0x80ADA9E8 + 0x48) */
static void enbm_dtor(GM_CTX) {
    I2_FN(0x809BE170u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x524u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x809BE1CCu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x809BE1E8u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 7;
        BL(0x809BE200u, __destroy_arr_802DCA98);
    }
    R(3) = R(28);
    R(4) = 0;
    BL(0x809BE20Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809BE21Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809BE240: the profile's build (EN_BLACK_PAKKUN): new daEnBlackPakkun_c, its constructor inlined (the vtable 0x80ADACA8) */
static void ebp_build(GM_CTX) {
    I2_FN(0x809BE240u);
    R(3) = 1536;
    BL(0x809BE260u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BE270u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EBP_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809BE284u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809BE294u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809BE2A0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EBP_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x809BE2C8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1468, R(3));
        gm_set_u32(R(30) + 1508, R(31));
    }
    R(3) = R(30);
}

/* 0x809BE300: daEnBlackPakkun_c::create (vtable 0x80ADACA8 + 0x8) */
static void ebp_create(GM_CTX) {
    I2_FN(0x809BE300u);
    gptr sp = gm_frame_sp;
    NV_R(30, EBP_RO_E268);
    NV_R(29, R(3));
    LFS(2, R(30) + 4);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_X);
    R(0) = R(0) & 0xFu;
    LFS(0, R(3) + AC_POS_Y);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 1512, 1);
    STFS(R(3) + 1516, 0);
    STFS(R(3) + 1520, 2);
    gm_set_u32(R(3) + 1524, R(0));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(3) = 0x80430000u;
        FU(1) = fctiw_bits(F(1), 1);
        NV_R(31, 0x80430000u);
        R(3) = gm_u32(R(3) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(6) = gm_u8(R(31) - 25304);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 28);
        R(5) = gm_u32(sp + 36);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809BE38Cu, hle_CoinGetBitCheck__5dBg_cFUsUsi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(29) + 1524, R(0));
        } else {
            LFS(0, R(29) + 1520);
            R(4) = R(29);
            LFS(1, R(29) + 1516);
            R(6) = sp + 8;
            LFS(2, R(29) + 1512);
            R(3) = 565;
            STFS(sp + 8, 2);
            R(5) = 0;
            R(8) = gm_u8(R(31) - 25304);
            R(7) = 0;
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x809BE3D4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        }
    }
    R(3) = R(29);
    BL(0x809BE3DCu, hle_fn_3_1B890);
    R(0) = gm_u32(R(29) + 1524);
    R(4) = 0;
    LFS(0, R(30) + 8);
    R(3) = -16384;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(29) + AC_SCALE_X, 0);
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    st16(base, (R(29) + AC_ANGLE_X), R(4));
    st16(base, (R(29) + AC_ANGLE_Y), R(3));
    st16(base, (R(29) + AC_ANGLE_Z), R(4));
    gm_set_u8(R(29) + 877, (uint8_t)R(4));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 12);
        STFS(R(29) + AC_SCALE_X, 0);
        R(3) = R(29);
        R(4) = EBP_SID_ICEWAIT;
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BE43Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29);
        BL(0x809BE448u, hle_fn_3_1BA40);
        R(3) = R(29);
        BL(0x809BE450u, hle_fn_3_1B820);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBP_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BE46Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809BE490: daEnBlackPakkun_c::execute (vtable 0x80ADACA8 + 0x20) */
static void ebp_execute(GM_CTX) {
    I2_FN(0x809BE490u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809BE4B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809BE4C4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BE4E0: daEnBlackPakkun_c::draw (vtable 0x80ADACA8 + 0x2C) */
static void ebp_draw(GM_CTX) {
    I2_FN(0x809BE4E0u);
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
    BL(0x809BE534u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809BE548u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809BE55Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809BE570u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809BE584u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809BE590u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809BE59Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809BE5A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BE5BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809BE5E0: daEnBlackPakkun_c::doDelete (vtable 0x80ADACA8 + 0x14) */
static void ebp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809BE5F0: not read further (by use): calls __cvt_fp2unsigned, setCurrentFrame__Q23m3d6fanm_cFf; fields + 1452 */
static void ebp_be5f0(GM_CTX) {
    I2_FN(0x809BE5F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + 1452);
    BL(0x809BE60Cu, __cvt_fp2unsigned_802DCC4C);
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    R(5) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = divwu(R(5), R(3));
    { uint32_t ea_ = (R(4) - 7560); FU(1) = ld64(base, ea_); }
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(31) + 1412;
    R(0) = R(5) - R(0);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x809BE644u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809BE660: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1524 (by use) */
static void ebp_createModel_e660(GM_CTX) {
    I2_FN(0x809BE660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(28, EBP_PROFILE);
    NV_R(29, EBP_RO_E268);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x809BE6A4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 36;
    R(3) = R(3) + 4;
    BL(0x809BE6BCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1344, R(3));
    R(3) = R(27) + 1344;
    R(4) = R(28) + 36;
    BL(0x809BE6CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(27) + 1524);
    R(5) = R(29) + 24;
    NV_R(30, R(3));
    R(4) = sp + 24;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 24, R(3));
    R(6) = gm_u32(R(5) + R(0));
    R(3) = R(27) + 1348;
    R(5) = R(27) + 1316;
    R(7) = 1;
    R(8) = 0;
    BL(0x809BE6FCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1348;
    BL(0x809BE704u, hle_sub_80064BD0);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 52;
    BL(0x809BE710u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x809BE734u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(27) + 1412;
    R(4) = R(27) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x809BE74Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 8);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1412;
    BL(0x809BE75Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(27) + 1524);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(27) + 1344;
        R(4) = R(28) + 36;
        BL(0x809BE774u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(27) + 1468;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(27) + 1316;
        R(7) = 0;
        R(8) = 1;
        BL(0x809BE79Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        gm_set_u32(sp + 28, R(31));
        R(3) = R(27) + 1468;
        R(4) = R(27) + 1348;
        R(5) = sp + 28;
        R(6) = 0;
        R(7) = 1;
        BL(0x809BE7B8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(27) + 1348);
        R(3) = R(27) + 1348;
        R(4) = R(27) + 1468;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x809BE7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(29) + 8);
        R(3) = R(27) + 1468;
        R(4) = 0;
        BL(0x809BE7E0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(29) + 4);
        R(3) = R(27) + 1468;
        R(4) = 0;
        BL(0x809BE7F0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(27) + 1316;
    BL(0x809BE7F8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x809BE810: not read further (by use): calls placeTile__8BgGmBaseFUsUsii; fields + 1512, + 1516 */
static void ebp_be810(GM_CTX) {
    I2_FN(0x809BE810u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(6) = 0;
    LFS(2, F_16);
    R(4) = 0x80430000u;
    LFS(0, R(3) + 1516);
    R(7) = 148;
    LFS(1, R(3) + 1512);
    FS(2, F(2) + F(0));
    LFS(0, F_8_E28C);
    R(3) = gm_u32(DBG_C_M_BG_P);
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
    BL(0x809BE874u, hle_placeTile__8BgGmBaseFUsUsii);
}

/* 0x809BE890: daEnBlackPakkun_c::initializeState_IceWait (its StateID's, sinit) */
static void ebp_initializeState_IceWait(GM_CTX) {
    return;
}

/* 0x809BE8A0: daEnBlackPakkun_c::finalizeState_IceWait (its StateID's, sinit) */
static void ebp_finalizeState_IceWait(GM_CTX) {
    return;
}

/* 0x809BE8B0: daEnBlackPakkun_c::executeState_IceWait (its StateID's, sinit) */
static void ebp_executeState_IceWait(GM_CTX) {
    I2_FN(0x809BE8B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x809BE8D0u, hle_fn_801625B0);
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
        BL(0x809BE8F4u, hle_fn_801625D0);
    }
    if (CMPS(R(31), 2) == 0) {
        R(0) = gm_u32(R(30) + 1524);
        R(3) = 0x80AD0000u;
        LFS(0, F_1_E270);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(30) + 1468;
            LFS(1, F_0_E26C);
            R(4) = 0;
            BL(0x809BE938u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        LFS(0, R(30) + 1516);
        R(3) = 0x80430000u;
        LFS(1, R(30) + 1512);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(3) - 25136);
        FU(1) = fctiw_bits(F(1), 1);
        R(6) = gm_u8(R(30) + 911);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809BE97Cu, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(3) = R(30);
        BL(0x809BE984u, hle_fn_3_1BA40);
        R(3) = R(30);
        BL(0x809BE98Cu, hle_fn_3_1B820);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBP_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BE9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809BE9C0: daEnBlackPakkun_c::initializeState_Move (its StateID's, sinit) */
static void ebp_initializeState_Move(GM_CTX) {
    return;
}

/* 0x809BE9D0: daEnBlackPakkun_c::finalizeState_Move (its StateID's, sinit) */
static void ebp_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809BE9E0: daEnBlackPakkun_c::executeState_Move (its StateID's, sinit) */
static void ebp_executeState_Move(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809BE9F0: daEnBlackPakkun_c::dtor (vtable 0x80ADACA8 + 0x48) */
static void ebp_dtor(GM_CTX) {
    I2_FN(0x809BE9F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1468;
        BL(0x809BEA20u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809BEA30u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809BEA3Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809BEA48u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809BEA54u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809BEA64u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809BEA80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebp_sinit(GM_CTX) {
    I2_FN(0x809BEA80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EBP_PROFILE);
    R(3) = R(29) + 728;
    NV_R(27, gm_u32(R(29) + 728));
    R(6) = R(29) + 740;
    R(5) = R(29) + 752;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EBP_BSS_2568);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 800;
    R(10) = gm_u32(R(29) + 740);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 752);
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
    BL(0x809BEB04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EBP_DATA_AFD0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 5056;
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
    BL(0x809BEB6Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 764;
    R(6) = R(29) + 776;
    R(5) = R(29) + 788;
    NV_R(27, gm_u32(R(29) + 764));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 776);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 788);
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
    BL(0x809BEBCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 5056;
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
    BL(0x809BEC28u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e2_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en02) */
GM_HLE_INT (fn_3_F130, A(0), EBH_SIZE) { ebh_build(GM_PASS); }
GM_HLE_INT (__dt__Q23m3d8anmVis_cFv, A(0), EBH_SIZE) { ebh_m3d_banm_dtor(GM_PASS); }
GM_HLE_INT (fn_3_F3A0, A(0), EBH_SIZE) { ebh_create(GM_PASS); }
GM_HLE_VOID(fn_3_F4B0, A(0), EBH_SIZE) { ebh_b2280(GM_PASS); }
GM_HLE_VOID(fn_3_F520, A(0), EBH_SIZE) { ebh_b22f0(GM_PASS); }
GM_HLE_VOID(fn_3_F7C0, A(0), EBH_SIZE) { ebh_b2590(GM_PASS); }
GM_HLE_INT (fn_3_F880, A(0), EBH_SIZE) { ebh_execute(GM_PASS); }
GM_HLE_VOID(fn_3_F920, A(0), EBH_SIZE) { ebh_postExecute(GM_PASS); }
GM_HLE_INT (fn_3_F9B0, A(0), EBH_SIZE) { ebh_draw(GM_PASS); }
GM_HLE_VOID(fn_3_FA40, A(0), EBH_SIZE) { ebh_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_FA50, A(0), EBH_SIZE) { ebh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_FB10, A(0), EBH_SIZE) { ebh_FumiJumpSet(GM_PASS); }
GM_HLE_VOID(fn_3_FB20, A(0), EBH_SIZE) { ebh_YoshiFumiJumpSet(GM_PASS); }
GM_HLE_VOID(BigHanaPlayer, A(0), EBH_SIZE) { ebh_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_FD30, A(0), EBH_SIZE) { ebh_boyonBegin(GM_PASS); }
GM_HLE_VOID(BigHanaYoshi, A(0), EBH_SIZE) { ebh_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_FEE0, A(0), EBH_SIZE) { ebh_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_INT (fn_3_FF50, A(0), EBH_SIZE) { ebh_hitCallback_Star(GM_PASS); }
GM_HLE_INT (BigHanaGroundPound, A(0), EBH_SIZE) { ebh_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (BigHanaWeirdGP, A(0), EBH_SIZE) { ebh_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_10080, A(0), EBH_SIZE) { ebh_b2e50(GM_PASS); }
GM_HLE_VOID(fn_3_100E0, A(0), EBH_SIZE) { ebh_noop_b2eb0(GM_PASS); }
GM_HLE_INT (fn_3_100F0, A(0), EBH_SIZE) { ebh_b2ec0(GM_PASS); }
GM_HLE_VOID(fn_3_10130, A(0), EBH_SIZE) { ebh_b2f00(GM_PASS); }
GM_HLE_VOID(fn_3_10320, A(0), EBH_SIZE) { ebh_b30f0(GM_PASS); }
GM_HLE_VOID(fn_3_104A0, A(0), EBH_SIZE) { ebh_b3270(GM_PASS); }
GM_HLE_VOID(fn_3_10540, A(0), EBH_SIZE) { ebh_b3310(GM_PASS); }
GM_HLE_VOID(fn_3_105D0, A(0), EBH_SIZE) { ebh_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_10640, A(0), EBH_SIZE) { ebh_b3410(GM_PASS); }
GM_HLE_VOID(fn_3_106C0, A(0), EBH_SIZE) { ebh_initializeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_10780, A(0), EBH_SIZE) { ebh_finalizeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_10790, A(0), EBH_SIZE) { ebh_executeState_Dush(GM_PASS); }
GM_HLE_VOID(fn_3_10B40, A(0), EBH_SIZE) { ebh_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_10B50, A(0), EBH_SIZE) { ebh_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_10B60, A(0), EBH_SIZE) { ebh_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_10C80, A(0), EBH_SIZE) { ebh_isQuakeDamage(GM_PASS); }
GM_HLE_INT (BigHanaIceball, A(0), EBH_SIZE) { ebh_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (BigHanaFireball, A(0), EBH_SIZE) { ebh_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_10CF0, A(0), EBH_SIZE) { ebh_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_10D00, A(0), EBH_SIZE) { ebh_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_10D10, A(0), EBH_SIZE) { ebh_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_10D20, A(0), EBH_SIZE) { ebh_hitCallback_Screw(GM_PASS); }
GM_HLE_VOID(fn_3_10D30, A(0), EBH_SIZE) { ebh_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_10D40, A(0), EBH_SIZE) { ebh_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_10D50, A(0), EBH_SIZE) { ebh_hitCallback_Slip(GM_PASS); }
GM_HLE_VOID(fn_3_10D60, A(0), EBH_SIZE) { ebh_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_3_10D70, A(0), EBH_SIZE) { ebh_dtor(GM_PASS); }
GM_HLE_INT (vf0C__Q23m3d8anmVis_cFv, A(0), EBH_SIZE) { ebh_m3d_banm_getType_3c60(GM_PASS); }
GM_HLE_VOID(timingC__Q33m3d5mdl_c10callback_cFPQ34nw4r4math5MTX34Q34nw4r3g3d6ResMdl, A(0), EBH_SIZE) { ebh_mvt81C8_14(GM_PASS); }
GM_HLE_VOID(timingB__Q33m3d5mdl_c10callback_cFUlPQ34nw4r3g3d13WorldMtxManipQ34nw4r3g3d6ResMdl, A(0), EBH_SIZE) { ebh_mvt81C8_10(GM_PASS); }
GM_HLE_VOID(timingA__Q33m3d5mdl_c10callback_cFUlPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdl, A(0), EBH_SIZE) { ebh_mvt81C8_C(GM_PASS); }
GM_HLE_VOID(fn_3_10ED0, A(0), EBH_SIZE) { ebh_sinit(GM_PASS); }
GM_HLE_INT (fn_3_11180, A(0), EBH_SIZE) { ebh_b3f50(GM_PASS); }
GM_HLE_INT (fn_3_11470, A(0), EBI_SIZE) { ebi_build(GM_PASS); }
GM_HLE_INT (fn_3_11550, A(0), EBI_SIZE) { ebi_create(GM_PASS); }
GM_HLE_INT (fn_3_11920, A(0), EBI_SIZE) { ebi_execute(GM_PASS); }
GM_HLE_INT (fn_3_119C0, A(0), EBI_SIZE) { ebi_draw(GM_PASS); }
GM_HLE_INT (fn_3_11B60, A(0), EBI_SIZE) { ebi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_11BC0, A(0), EBI_SIZE) { ebi_b4990(GM_PASS); }
GM_HLE_VOID(fn_3_11C40, A(0), EBI_SIZE) { ebi_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_11CC0, A(0), EBI_SIZE) { ebi_hitCallback_Slip(GM_PASS); }
GM_HLE_VOID(fn_3_11CF0, A(0), EBI_SIZE) { ebi_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_11D30, A(0), EBI_SIZE) { ebi_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_11D60, A(0), EBI_SIZE) { ebi_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_11DE0, A(0), EBI_SIZE) { ebi_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_11DF0, A(0), EBI_SIZE) { ebi_createModel_4bc0(GM_PASS); }
GM_HLE_VOID(fn_3_11F80, A(0), EBI_SIZE) { ebi_setAnim_4d50(GM_PASS); }
GM_HLE_VOID(fn_3_12020, A(0), EBI_SIZE) { ebi_b4df0(GM_PASS); }
GM_HLE_INT (fn_3_12030, A(0), EBI_SIZE) { ebi_b4e00(GM_PASS); }
GM_HLE_INT (fn_3_12110, A(0), EBI_SIZE) { ebi_b4ee0(GM_PASS); }
GM_HLE_INT (fn_3_12150, A(0), EBI_SIZE) { ebi_b4f20(GM_PASS); }
GM_HLE_VOID(fn_3_12200, A(0), EBI_SIZE) { ebi_b4fd0(GM_PASS); }
GM_HLE_VOID(fn_3_12260, A(0), EBI_SIZE) { ebi_b5030(GM_PASS); }
GM_HLE_VOID(fn_3_12280, A(0), EBI_SIZE) { ebi_b5050(GM_PASS); }
GM_HLE_VOID(fn_3_12308, A(0), EBI_SIZE) { ebi_noop_b50d8(GM_PASS); }
GM_HLE_VOID(fn_3_12310, A(0), EBI_SIZE) { ebi_initializeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_12320, A(0), EBI_SIZE) { ebi_finalizeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_12330, A(0), EBI_SIZE) { e2_selftest(GM_PASS); ebi_executeState_ParentWait(GM_PASS); }
GM_HLE_VOID(fn_3_123E0, A(0), EBI_SIZE) { ebi_initializeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_12420, A(0), EBI_SIZE) { ebi_finalizeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_12430, A(0), EBI_SIZE) { ebi_executeState_ParentChildDel(GM_PASS); }
GM_HLE_VOID(fn_3_124C0, A(0), EBI_SIZE) { ebi_initializeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_124D0, A(0), EBI_SIZE) { ebi_finalizeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_124E0, A(0), EBI_SIZE) { ebi_executeState_ParentCreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_124F0, A(0), EBI_SIZE) { ebi_initializeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_12500, A(0), EBI_SIZE) { ebi_finalizeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_12510, A(0), EBI_SIZE) { ebi_executeState_AnmWait(GM_PASS); }
GM_HLE_VOID(fn_3_125E0, A(0), EBI_SIZE) { ebi_initializeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_125F0, A(0), EBI_SIZE) { ebi_finalizeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_12600, A(0), EBI_SIZE) { ebi_executeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_12660, A(0), EBI_SIZE) { ebi_initializeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_12670, A(0), EBI_SIZE) { ebi_finalizeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_12680, A(0), EBI_SIZE) { ebi_executeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_12730, A(0), EBI_SIZE) { ebi_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_127D0, A(0), EBI_SIZE) { ebi_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_127E0, A(0), EBI_SIZE) { ebi_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_12AD0, A(0), EBI_SIZE) { ebi_initializeState_DownMoveAgain(GM_PASS); }
GM_HLE_VOID(fn_3_12AE0, A(0), EBI_SIZE) { ebi_finalizeState_DownMoveAgain(GM_PASS); }
GM_HLE_VOID(fn_3_12AF0, A(0), EBI_SIZE) { ebi_executeState_DownMoveAgain(GM_PASS); }
GM_HLE_VOID(fn_3_12B90, A(0), EBI_SIZE) { ebi_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_12BD0, A(0), EBI_SIZE) { ebi_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_12BE0, A(0), EBI_SIZE) { ebi_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_12D00, A(0), EBI_SIZE) { ebi_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_12DB0, A(0), EBI_SIZE) { ebi_sinit(GM_PASS); }
GM_HLE_INT (fn_3_13570, A(0), EBI_SIZE) { ebi_b6340(GM_PASS); }
GM_HLE_INT (fn_3_13860, A(0), EBM_SIZE) { ebm_build(GM_PASS); }
GM_HLE_INT (fn_3_13910, A(0), EBM_SIZE) { ebm_create(GM_PASS); }
GM_HLE_INT (fn_3_13B50, A(0), EBM_SIZE) { ebm_execute(GM_PASS); }
GM_HLE_INT (fn_3_13C00, A(0), EBM_SIZE) { ebm_draw(GM_PASS); }
GM_HLE_INT (fn_3_13D10, A(0), EBM_SIZE) { ebm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_13D70, A(0), EBM_SIZE) { ebm_createModel_6b40(GM_PASS); }
GM_HLE_VOID(fn_3_13EA0, A(0), EBM_SIZE) { ebm_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_13F70, A(0), EBM_SIZE) { ebm_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_13F90, A(0), EBM_SIZE) { ebm_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_13FA0, A(0), EBM_SIZE) { ebm_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_14020, A(0), EBM_SIZE) { ebm_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_14040, A(0), EBM_SIZE) { ebm_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_14050, A(0), EBM_SIZE) { ebm_executeState_Turn(GM_PASS); }
GM_HLE_INT (fn_3_14120, A(0), EBM_SIZE) { ebm_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_14130, A(0), EBM_SIZE) { ebm_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_14140, A(0), EBM_SIZE) { ebm_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_14150, A(0), EBM_SIZE) { ebm_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_14160, A(0), EBM_SIZE) { ebm_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_14170, A(0), EBM_SIZE) { ebm_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_3_14180, A(0), EBM_SIZE) { ebm_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_14190, A(0), EBM_SIZE) { ebm_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_141A0, A(0), EBM_SIZE) { ebm_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_3_141B0, A(0), EBM_SIZE) { ebm_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_141C0, A(0), EBM_SIZE) { ebm_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_141D0, A(0), EBM_SIZE) { ebm_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_141E0, A(0), EBM_SIZE) { ebm_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_141F0, A(0), EBM_SIZE) { ebm_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_142D0, A(0), EBM_SIZE) { ebm_sinit(GM_PASS); }
GM_HLE_INT (fn_3_14610, A(0), EBT_SIZE) { ebt_build(GM_PASS); }
GM_HLE_INT (fn_3_146D0, A(0), EBT_SIZE) { ebt_create(GM_PASS); }
GM_HLE_VOID(fn_3_14850, A(0), EBT_SIZE) { ebt_createModel_7620(GM_PASS); }
GM_HLE_VOID(fn_3_14900, A(0), EBT_SIZE) { ebt_b76d0(GM_PASS); }
GM_HLE_INT (fn_3_14970, A(0), EBT_SIZE) { ebt_b7740(GM_PASS); }
GM_HLE_INT (fn_3_14A40, A(0), EBT_SIZE) { ebt_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_14B50, A(0), EBT_SIZE) { ebt_execute(GM_PASS); }
GM_HLE_INT (fn_3_14BA0, A(0), EBT_SIZE) { ebt_draw(GM_PASS); }
GM_HLE_VOID(fn_3_14BD0, A(0), EBT_SIZE) { ebt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_14BE0, A(0), EBT_SIZE) { ebt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_14BF0, A(0), EBT_SIZE) { ebt_calcModel_79c0(GM_PASS); }
GM_HLE_INT (fn_3_14CF0, A(0), EBT_SIZE) { ebt_b7ac0(GM_PASS); }
GM_HLE_VOID(fn_3_14D40, A(0), EBT_SIZE) { ebt_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_14D80, A(0), EBT_SIZE) { ebt_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_14D90, A(0), EBT_SIZE) { ebt_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_14FD0, A(0), EBT_SIZE) { ebt_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_14FE0, A(0), EBT_SIZE) { ebt_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_14FF0, A(0), EBT_SIZE) { ebt_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_150F0, A(0), EBT_SIZE) { ebt_noop_b7ec0(GM_PASS); }
GM_HLE_VOID(fn_3_15100, A(0), EBT_SIZE) { ebt_b7ed0(GM_PASS); }
GM_HLE_VOID(fn_3_15170, A(0), EBT_SIZE) { ebt_effect_7f40(GM_PASS); }
GM_HLE_VOID(fn_3_15220, A(0), EBT_SIZE) { ebt_b7ff0(GM_PASS); }
GM_HLE_VOID(fn_3_152F0, A(0), EBT_SIZE) { ebt_b80c0(GM_PASS); }
GM_HLE_VOID(fn_3_153A0, A(0), EBT_SIZE) { ebt_b8170(GM_PASS); }
GM_HLE_VOID(fn_3_15450, A(0), EBT_SIZE) { ebt_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_15460, A(0), EBT_SIZE) { ebt_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_15490, A(0), EBT_SIZE) { ebt_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_154C0, A(0), EBT_SIZE) { ebt_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_154D0, A(0), EBT_SIZE) { ebt_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_15590, A(0), EBT_SIZE) { ebt_sinit(GM_PASS); }
GM_HLE_INT (fn_3_15840, A(0), EBT_SIZE) { ebt_b8610(GM_PASS); }
GM_HLE_INT (fn_3_15B30, A(0), EB_SIZE) { eb_build(GM_PASS); }
GM_HLE_INT (fn_3_15BC0, A(0), EB_SIZE) { eb_create(GM_PASS); }
GM_HLE_INT (fn_3_15D90, A(0), EB_SIZE) { eb_execute(GM_PASS); }
GM_HLE_INT (fn_3_15E00, A(0), EB_SIZE) { eb_draw(GM_PASS); }
GM_HLE_INT (fn_3_15FA0, A(0), EB_SIZE) { eb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_15FE0, A(0), EB_SIZE) { eb_createModel_8db0(GM_PASS); }
GM_HLE_INT (fn_3_160C0, A(0), EB_SIZE) { eb_b8e90(GM_PASS); }
GM_HLE_VOID(fn_3_16320, A(0), EB_SIZE) { eb_b90f0(GM_PASS); }
GM_HLE_VOID(fn_3_16450, A(0), EB_SIZE) { eb_b9220(GM_PASS); }
GM_HLE_VOID(fn_3_16460, A(0), EB_SIZE) { eb_thunk_b9230(GM_PASS); }
GM_HLE_VOID(fn_3_16470, A(0), EB_SIZE) { eb_b9240(GM_PASS); }
GM_HLE_VOID(fn_3_16550, A(0), EB_SIZE) { eb_b9320(GM_PASS); }
GM_HLE_VOID(fn_3_16560, A(0), EB_SIZE) { eb_thunk_b9330(GM_PASS); }
GM_HLE_VOID(fn_3_16570, A(0), EB_SIZE) { eb_b9340(GM_PASS); }
GM_HLE_VOID(fn_3_16650, A(0), EB_SIZE) { eb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_16660, A(0), EB_SIZE) { eb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_16670, A(0), EB_SIZE) { eb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_16710, A(0), EB_SIZE) { eb_initializeState_OffDisp(GM_PASS); }
GM_HLE_VOID(fn_3_16720, A(0), EB_SIZE) { eb_finalizeState_OffDisp(GM_PASS); }
GM_HLE_VOID(fn_3_16730, A(0), EB_SIZE) { eb_executeState_OffDisp(GM_PASS); }
GM_HLE_VOID(fn_3_167E0, A(0), EB_SIZE) { eb_noop_b95b0(GM_PASS); }
GM_HLE_VOID(fn_3_167F0, A(0), EB_SIZE) { eb_noop_b95c0(GM_PASS); }
GM_HLE_VOID(fn_3_16800, A(0), EB_SIZE) { eb_noop_b95d0(GM_PASS); }
GM_HLE_VOID(fn_3_16810, A(0), EB_SIZE) { eb_noop_b95e0(GM_PASS); }
GM_HLE_VOID(fn_3_16820, A(0), EB_SIZE) { eb_noop_b95f0(GM_PASS); }
GM_HLE_VOID(fn_3_16830, A(0), EB_SIZE) { eb_noop_b9600(GM_PASS); }
GM_HLE_VOID(fn_3_16840, A(0), EB_SIZE) { eb_noop_b9610(GM_PASS); }
GM_HLE_VOID(fn_3_16850, A(0), EB_SIZE) { eb_noop_b9620(GM_PASS); }
GM_HLE_INT (fn_3_16860, A(0), EB_SIZE) { eb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_16900, A(0), EB_SIZE) { eb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_16D60, A(0), EB_SIZE) { eb_b9b30(GM_PASS); }
GM_HLE_INT (fn_3_16D70, A(0), EB_SIZE) { eb_b9b40(GM_PASS); }
GM_HLE_INT (fn_3_17060, A(0), EBL_SIZE) { ebl_build(GM_PASS); }
GM_HLE_VOID(fn_3_17140, A(0), EBL_SIZE) { ebl_b9f10(GM_PASS); }
GM_HLE_VOID(fn_3_171E0, A(0), EBL_SIZE) { ebl_b9fb0(GM_PASS); }
GM_HLE_INT (fn_3_17240, A(0), EBL_SIZE) { ebl_ba010(GM_PASS); }
GM_HLE_INT (fn_3_172C0, A(0), EBL_SIZE) { ebl_hitCallback_Rolling(GM_PASS); }
GM_HLE_VOID(fn_3_17380, A(0), EBL_SIZE) { ebl_noop_ba150(GM_PASS); }
GM_HLE_VOID(fn_3_17390, A(0), EBL_SIZE) { ebl_noop_ba160(GM_PASS); }
GM_HLE_INT (fn_3_173A0, A(0), EBL_SIZE) { ebl_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_173D0, A(0), EBL_SIZE) { ebl_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_17400, A(0), EBL_SIZE) { ebl_YoshiDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_17410, A(0), EBL_SIZE) { ebl_EnDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_3_17420, A(0), EBL_SIZE) { ebl_ba1f0(GM_PASS); }
GM_HLE_VOID(fn_3_17440, A(0), EBL_SIZE) { ebl_ba210(GM_PASS); }
GM_HLE_VOID(fn_3_17450, A(0), EBL_SIZE) { ebl_ba220(GM_PASS); }
GM_HLE_INT (fn_3_17460, A(0), EBL_SIZE) { ebl_dtor(GM_PASS); }
GM_HLE_INT (fn_3_17500, A(0), EBR_SIZE) { ebr_build(GM_PASS); }
GM_HLE_VOID(fn_3_175E0, A(0), EBR_SIZE) { ebr_ba3b0(GM_PASS); }
GM_HLE_VOID(fn_3_17680, A(0), EBR_SIZE) { ebr_ba450(GM_PASS); }
GM_HLE_INT (fn_3_176E0, A(0), EBR_SIZE) { ebr_ba4b0(GM_PASS); }
GM_HLE_INT (fn_3_17760, A(0), EBR_SIZE) { ebr_hitCallback_Rolling(GM_PASS); }
GM_HLE_VOID(fn_3_17820, A(0), EBR_SIZE) { ebr_ba5f0(GM_PASS); }
GM_HLE_VOID(fn_3_17830, A(0), EBR_SIZE) { ebr_ba600(GM_PASS); }
GM_HLE_VOID(fn_3_17850, A(0), EBR_SIZE) { ebr_ba620(GM_PASS); }
GM_HLE_INT (fn_3_17860, A(0), EBR_SIZE) { ebr_dtor(GM_PASS); }
GM_HLE_INT (fn_3_17900, A(0), EBU_SIZE) { ebu_build(GM_PASS); }
GM_HLE_VOID(fn_3_179E0, A(0), EBU_SIZE) { ebu_ba7b0(GM_PASS); }
GM_HLE_VOID(fn_3_17A70, A(0), EBU_SIZE) { ebu_ba840(GM_PASS); }
GM_HLE_VOID(fn_3_17AD0, A(0), EBU_SIZE) { ebu_noop_ba8a0(GM_PASS); }
GM_HLE_VOID(fn_3_17AE0, A(0), EBU_SIZE) { ebu_noop_ba8b0(GM_PASS); }
GM_HLE_INT (fn_3_17AF0, A(0), EBU_SIZE) { ebu_ba8c0(GM_PASS); }
GM_HLE_VOID(fn_3_17B70, A(0), EBU_SIZE) { ebu_ba940(GM_PASS); }
GM_HLE_VOID(fn_3_17B90, A(0), EBU_SIZE) { ebu_ba960(GM_PASS); }
GM_HLE_VOID(fn_3_17BA0, A(0), EBU_SIZE) { ebu_ba970(GM_PASS); }
GM_HLE_INT (fn_3_17BB0, A(0), EBU_SIZE) { ebu_dtor(GM_PASS); }
GM_HLE_INT (fn_3_17C50, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_VOID(fn_3_17D30, A(0), EN_SIZE) { en_bab00(GM_PASS); }
GM_HLE_VOID(fn_3_17DC0, A(0), EN_SIZE) { en_bab90(GM_PASS); }
GM_HLE_VOID(fn_3_17E20, A(0), EN_SIZE) { en_noop_babf0(GM_PASS); }
GM_HLE_VOID(fn_3_17E30, A(0), EN_SIZE) { en_noop_bac00(GM_PASS); }
GM_HLE_INT (fn_3_17E40, A(0), EN_SIZE) { en_bac10(GM_PASS); }
GM_HLE_VOID(fn_3_17EC0, A(0), EN_SIZE) { en_bac90(GM_PASS); }
GM_HLE_VOID(fn_3_17EE0, A(0), EN_SIZE) { en_bacb0(GM_PASS); }
GM_HLE_VOID(fn_3_17EF0, A(0), EN_SIZE) { en_bacc0(GM_PASS); }
GM_HLE_INT (fn_3_17F00, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_INT (fn_3_17FA0, A(0), EMB_SIZE) { emb_build(GM_PASS); }
GM_HLE_INT (fn_3_18080, A(0), EMB_SIZE) { emb_bae50(GM_PASS); }
GM_HLE_INT (fn_3_18090, A(0), EMB_SIZE) { emb_bae60(GM_PASS); }
GM_HLE_INT (fn_3_180A0, A(0), EMB_SIZE) { emb_bae70(GM_PASS); }
GM_HLE_INT (fn_3_180B0, A(0), EMB_SIZE) { emb_bae80(GM_PASS); }
GM_HLE_INT (fn_3_180C0, A(0), EMB_SIZE) { emb_bae90(GM_PASS); }
GM_HLE_INT (fn_3_180D0, A(0), EMB_SIZE) { emb_baea0(GM_PASS); }
GM_HLE_INT (fn_3_180E0, A(0), EMB_SIZE) { emb_create(GM_PASS); }
GM_HLE_VOID(fn_3_18190, A(0), EMB_SIZE) { emb_createModel_af60(GM_PASS); }
GM_HLE_INT (fn_3_18360, A(0), EMB_SIZE) { emb_execute(GM_PASS); }
GM_HLE_INT (fn_3_183B0, A(0), EMB_SIZE) { emb_draw(GM_PASS); }
GM_HLE_VOID(fn_3_183E0, A(0), EMB_SIZE) { emb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_183F0, A(0), EMB_SIZE) { emb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_18420, A(0), EMB_SIZE) { emb_postExecute(GM_PASS); }
GM_HLE_VOID(fn_3_18470, A(0), EMB_SIZE) { emb_calcModel_b240(GM_PASS); }
GM_HLE_VOID(fn_3_18560, A(0), EMB_SIZE) { emb_bb330(GM_PASS); }
GM_HLE_VOID(fn_3_185B0, A(0), EMB_SIZE) { emb_bb380(GM_PASS); }
GM_HLE_VOID(fn_3_18640, A(0), EMB_SIZE) { emb_bb410(GM_PASS); }
GM_HLE_VOID(fn_3_18660, A(0), EMB_SIZE) { emb_bb430(GM_PASS); }
GM_HLE_VOID(fn_3_18680, A(0), EMB_SIZE) { emb_bb450(GM_PASS); }
GM_HLE_VOID(fn_3_186A0, A(0), EMB_SIZE) { emb_playSound_b470(GM_PASS); }
GM_HLE_VOID(fn_3_18710, A(0), EMB_SIZE) { emb_effect_b4e0(GM_PASS); }
GM_HLE_INT (fn_3_18770, A(0), EMB_SIZE) { emb_bb540(GM_PASS); }
GM_HLE_INT (fn_3_18790, A(0), EMB_SIZE) { emb_bb560(GM_PASS); }
GM_HLE_INT (fn_3_187B0, A(0), EMB_SIZE) { emb_EtcDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_18860, A(0), EMB_SIZE) { emb_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_18890, A(0), EMB_SIZE) { emb_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_188C0, A(0), EMB_SIZE) { emb_bb690(GM_PASS); }
GM_HLE_VOID(fn_3_18930, A(0), EMB_SIZE) { emb_noop_bb700(GM_PASS); }
GM_HLE_VOID(fn_3_18940, A(0), EMB_SIZE) { emb_bb710(GM_PASS); }
GM_HLE_VOID(fn_3_189C0, A(0), EMB_SIZE) { emb_bb790(GM_PASS); }
GM_HLE_VOID(fn_3_189E0, A(0), EMB_SIZE) { emb_noop_bb7b0(GM_PASS); }
GM_HLE_VOID(fn_3_189F0, A(0), EMB_SIZE) { emb_bb7c0(GM_PASS); }
GM_HLE_VOID(fn_3_18B30, A(0), EMB_SIZE) { emb_bb900(GM_PASS); }
GM_HLE_VOID(fn_3_18B80, A(0), EMB_SIZE) { emb_noop_bb950(GM_PASS); }
GM_HLE_VOID(fn_3_18B90, A(0), EMB_SIZE) { emb_bb960(GM_PASS); }
GM_HLE_VOID(fn_3_18C10, A(0), EMB_SIZE) { emb_bb9e0(GM_PASS); }
GM_HLE_VOID(fn_3_18C20, A(0), EMB_SIZE) { emb_noop_bb9f0(GM_PASS); }
GM_HLE_VOID(fn_3_18C30, A(0), EMB_SIZE) { emb_bba00(GM_PASS); }
GM_HLE_VOID(fn_3_18CD0, A(0), EMB_SIZE) { emb_bbaa0(GM_PASS); }
GM_HLE_VOID(fn_3_18CE0, A(0), EMB_SIZE) { emb_noop_bbab0(GM_PASS); }
GM_HLE_VOID(fn_3_18CF0, A(0), EMB_SIZE) { emb_bbac0(GM_PASS); }
GM_HLE_VOID(fn_3_18D40, A(0), EMB_SIZE) { emb_bbb10(GM_PASS); }
GM_HLE_VOID(fn_3_18D90, A(0), EMB_SIZE) { emb_noop_bbb60(GM_PASS); }
GM_HLE_VOID(fn_3_18DA0, A(0), EMB_SIZE) { emb_bbb70(GM_PASS); }
GM_HLE_VOID(fn_3_18DD4, A(0), EMB_SIZE) { emb_noop_bbba4(GM_PASS); }
GM_HLE_INT (fn_3_18DE0, A(0), EMB_SIZE) { emb_YoshiDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_18DF0, A(0), EMB_SIZE) { emb_PlDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_18E00, A(0), EMB_SIZE) { emb_EnDamageCheck(GM_PASS); }
GM_HLE_INT (fn_3_18E10, A(0), EMB_SIZE) { emb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_18EB0, A(0), EMB_SIZE) { emb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_19760, A(0), ENB_SIZE) { enb_build(GM_PASS); }
GM_HLE_INT (fn_3_19860, A(0), ENB_SIZE) { enb_create(GM_PASS); }
GM_HLE_VOID(fn_3_19980, A(0), ENB_SIZE) { enb_createModel_c750(GM_PASS); }
GM_HLE_INT (fn_3_19AE0, A(0), ENB_SIZE) { enb_execute(GM_PASS); }
GM_HLE_INT (fn_3_19BF0, A(0), ENB_SIZE) { enb_draw(GM_PASS); }
GM_HLE_VOID(fn_3_19C20, A(0), ENB_SIZE) { enb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_19C30, A(0), ENB_SIZE) { enb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_19C40, A(0), ENB_SIZE) { enb_bca10(GM_PASS); }
GM_HLE_VOID(fn_3_19D00, A(0), ENB_SIZE) { enb_calcModel_cad0(GM_PASS); }
GM_HLE_VOID(fn_3_19DF0, A(0), ENB_SIZE) { enb_bcbc0(GM_PASS); }
GM_HLE_VOID(fn_3_19E40, A(0), ENB_SIZE) { enb_bcc10(GM_PASS); }
GM_HLE_INT (fn_3_19E90, A(0), ENB_SIZE) { enb_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_19FB0, A(0), ENB_SIZE) { enb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_1A060, A(0), ENB_SIZE) { enb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_1A110, A(0), ENB_SIZE) { enb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1A190, A(0), ENB_SIZE) { enb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1A1A0, A(0), ENB_SIZE) { enb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1A210, A(0), ENB_SIZE) { enb_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_1A2A0, A(0), ENB_SIZE) { enb_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_1A2B0, A(0), ENB_SIZE) { enb_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_1A340, A(0), ENB_SIZE) { enb_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_1A4C0, A(0), ENB_SIZE) { enb_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_1A4D0, A(0), ENB_SIZE) { enb_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_1A560, A(0), ENB_SIZE) { enb_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_1A570, A(0), ENB_SIZE) { enb_hitCallback_Cannon(GM_PASS); }
GM_HLE_INT (fn_3_1A580, A(0), ENB_SIZE) { enb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_1A590, A(0), ENB_SIZE) { enb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1A660, A(0), ENB_SIZE) { enb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_1A9C0, A(0), ENB_SIZE) { enb_bd790(GM_PASS); }
GM_HLE_INT (fn_3_1ACB0, A(0), ENBM_SIZE) { enbm_build(GM_PASS); }
GM_HLE_INT (fn_3_1AD10, A(0), ENBM_SIZE) { enbm_bdae0(GM_PASS); }
GM_HLE_INT (fn_3_1AD50, A(0), ENBM_SIZE) { enbm_bdb20(GM_PASS); }
GM_HLE_INT (fn_3_1AD90, A(0), ENBM_SIZE) { enbm_bdb60(GM_PASS); }
GM_HLE_INT (fn_3_1ADD0, A(0), ENBM_SIZE) { enbm_bdba0(GM_PASS); }
GM_HLE_INT (fn_3_1AE10, A(0), ENBM_SIZE) { enbm_bdbe0(GM_PASS); }
GM_HLE_INT (fn_3_1AE50, A(0), ENBM_SIZE) { enbm_create(GM_PASS); }
GM_HLE_INT (fn_3_1AEE0, A(0), ENBM_SIZE) { enbm_execute(GM_PASS); }
GM_HLE_INT (fn_3_1AF60, A(0), ENBM_SIZE) { enbm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1AF70, A(0), ENBM_SIZE) { enbm_bdd40(GM_PASS); }
GM_HLE_VOID(fn_3_1AFE0, A(0), ENBM_SIZE) { enbm_bddb0(GM_PASS); }
GM_HLE_VOID(fn_3_1B190, A(0), ENBM_SIZE) { enbm_bdf60(GM_PASS); }
GM_HLE_VOID(fn_3_1B1F0, A(0), ENBM_SIZE) { enbm_bdfc0(GM_PASS); }
GM_HLE_INT (fn_3_1B210, A(0), ENBM_SIZE) { enbm_bdfe0(GM_PASS); }
GM_HLE_INT (fn_3_1B300, A(0), ENBM_SIZE) { enbm_be0d0(GM_PASS); }
GM_HLE_INT (fn_3_1B390, A(0), ENBM_SIZE) { enbm_draw(GM_PASS); }
GM_HLE_INT (fn_3_1B3A0, A(0), ENBM_SIZE) { enbm_dtor(GM_PASS); }
GM_HLE_INT (fn_3_1B470, A(0), EBP_SIZE) { ebp_build(GM_PASS); }
GM_HLE_INT (fn_3_1B530, A(0), EBP_SIZE) { ebp_create(GM_PASS); }
GM_HLE_INT (fn_3_1B6C0, A(0), EBP_SIZE) { ebp_execute(GM_PASS); }
GM_HLE_INT (fn_3_1B710, A(0), EBP_SIZE) { ebp_draw(GM_PASS); }
GM_HLE_INT (fn_3_1B810, A(0), EBP_SIZE) { ebp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1B820, A(0), EBP_SIZE) { ebp_be5f0(GM_PASS); }
GM_HLE_VOID(fn_3_1B890, A(0), EBP_SIZE) { ebp_createModel_e660(GM_PASS); }
GM_HLE_VOID(fn_3_1BA40, A(0), EBP_SIZE) { ebp_be810(GM_PASS); }
GM_HLE_VOID(fn_3_1BAC0, A(0), EBP_SIZE) { ebp_initializeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_1BAD0, A(0), EBP_SIZE) { ebp_finalizeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_1BAE0, A(0), EBP_SIZE) { ebp_executeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_1BBF0, A(0), EBP_SIZE) { ebp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_1BC00, A(0), EBP_SIZE) { ebp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_1BC10, A(0), EBP_SIZE) { ebp_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_1BC20, A(0), EBP_SIZE) { ebp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1BCB0, A(0), EBP_SIZE) { ebp_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en02)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-02.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E2_SCRATCH          0x80380000u
#define E2_SCRATCH_LEN      0x2000
#define E2_S_PTR            (E2_SCRATCH + 0x1FF0)
#define E2_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E2_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E2_LOWMEM_LEN       0x20000
static const gm_test_t e2_tests[] = {
    GM_TEST(fn_3_FA40, 0, ""), GM_TEST(fn_3_FD30, 0, ""), GM_TEST(fn_3_FF50, 0, ""), GM_TEST(fn_3_100E0, 0, ""),
    GM_TEST(fn_3_10780, 0, ""), GM_TEST(fn_3_10C80, 0, ""), GM_TEST(fn_3_10CF0, 0, ""), GM_TEST(fn_3_10D00, 0, ""),
    GM_TEST(fn_3_10D10, 0, ""), GM_TEST(fn_3_10D20, 0, ""), GM_TEST(fn_3_10D40, 0, ""), GM_TEST(fn_3_10D50, 0, ""),
    GM_TEST(fn_3_10D60, 0, ""), GM_TEST(vf0C__Q23m3d8anmVis_cFv, 0, ""), GM_TEST(timingC__Q33m3d5mdl_c10callback_cFPQ34nw4r4math5MTX34Q34nw4r3g3d6ResMdl, 0, ""), GM_TEST(timingB__Q33m3d5mdl_c10callback_cFUlPQ34nw4r3g3d13WorldMtxManipQ34nw4r3g3d6ResMdl, 0, ""),
    GM_TEST(timingA__Q33m3d5mdl_c10callback_cFUlPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdl, 0, ""), GM_TEST(fn_3_11180, 0, ""), GM_TEST(fn_3_11DE0, 0, ""), GM_TEST(fn_3_12308, 0, ""),
    GM_TEST(fn_3_12310, 0, ""), GM_TEST(fn_3_12320, 0, ""), GM_TEST(fn_3_12420, 0, ""), GM_TEST(fn_3_124C0, 0, ""),
    GM_TEST(fn_3_124D0, 0, ""), GM_TEST(fn_3_124E0, 0, ""), GM_TEST(fn_3_124F0, 0, ""), GM_TEST(fn_3_12500, 0, ""),
    GM_TEST(fn_3_125E0, 0, ""), GM_TEST(fn_3_125F0, 0, ""), GM_TEST(fn_3_12660, 0, ""), GM_TEST(fn_3_12670, 0, ""),
    GM_TEST(fn_3_127D0, 0, ""), GM_TEST(fn_3_12AD0, 0, "i"), GM_TEST(fn_3_12AE0, 0, ""), GM_TEST(fn_3_13570, 0, ""),
    GM_TEST(fn_3_13F70, 0, "i"), GM_TEST(fn_3_13F90, 0, ""), GM_TEST(fn_3_14020, 0, "i"), GM_TEST(fn_3_14040, 0, ""),
    GM_TEST(fn_3_14120, 0, ""), GM_TEST(fn_3_14130, 0, ""), GM_TEST(fn_3_14140, 0, ""), GM_TEST(fn_3_14150, 0, ""),
    GM_TEST(fn_3_14160, 0, ""), GM_TEST(fn_3_14170, 0, ""), GM_TEST(fn_3_14180, 0, ""), GM_TEST(fn_3_14190, 0, ""),
    GM_TEST(fn_3_141A0, 0, ""), GM_TEST(fn_3_141B0, 0, ""), GM_TEST(fn_3_141C0, 0, ""), GM_TEST(fn_3_141D0, 0, ""),
    GM_TEST(fn_3_141E0, 0, ""), GM_TEST(fn_3_14BD0, 0, ""), GM_TEST(fn_3_14BE0, 0, ""), GM_TEST(fn_3_14D40, 0, "ii"),
    GM_TEST(fn_3_14D80, 0, ""), GM_TEST(fn_3_14FE0, 0, ""), GM_TEST(fn_3_150F0, 0, ""), GM_TEST(fn_3_154C0, 0, ""),
    GM_TEST(fn_3_15840, 0, ""), GM_TEST(fn_3_16450, 0, "i"), GM_TEST(fn_3_16550, 0, "i"), GM_TEST(fn_3_16650, 0, ""),
    GM_TEST(fn_3_16660, 0, ""), GM_TEST(fn_3_16710, 0, ""), GM_TEST(fn_3_16720, 0, ""), GM_TEST(fn_3_167E0, 0, ""),
    GM_TEST(fn_3_167F0, 0, ""), GM_TEST(fn_3_16800, 0, ""), GM_TEST(fn_3_16810, 0, ""), GM_TEST(fn_3_16820, 0, ""),
    GM_TEST(fn_3_16830, 0, ""), GM_TEST(fn_3_16840, 0, ""), GM_TEST(fn_3_16850, 0, ""), GM_TEST(fn_3_16D60, 0, ""),
    GM_TEST(fn_3_16D70, 0, ""), GM_TEST(fn_3_17380, 0, ""), GM_TEST(fn_3_17390, 0, ""), GM_TEST(fn_3_17400, 0, ""),
    GM_TEST(fn_3_17410, 0, ""), GM_TEST(fn_3_17440, 0, ""), GM_TEST(fn_3_17450, 0, ""), GM_TEST(fn_3_17820, 0, ""),
    GM_TEST(fn_3_17850, 0, ""), GM_TEST(fn_3_17AD0, 0, ""), GM_TEST(fn_3_17AE0, 0, ""), GM_TEST(fn_3_17B90, 0, ""),
    GM_TEST(fn_3_17BA0, 0, ""), GM_TEST(fn_3_17E20, 0, ""), GM_TEST(fn_3_17E30, 0, ""), GM_TEST(fn_3_17EE0, 0, ""),
    GM_TEST(fn_3_17EF0, 0, ""), GM_TEST(fn_3_18080, 0, ""), GM_TEST(fn_3_18090, 0, ""), GM_TEST(fn_3_180A0, 0, ""),
    GM_TEST(fn_3_180B0, 0, ""), GM_TEST(fn_3_180C0, 0, ""), GM_TEST(fn_3_180D0, 0, ""), GM_TEST(fn_3_183E0, 0, ""),
    GM_TEST(fn_3_18770, 0, ""), GM_TEST(fn_3_18790, 0, ""), GM_TEST(fn_3_18930, 0, ""), GM_TEST(fn_3_189C0, 0, "i"),
    GM_TEST(fn_3_189E0, 0, ""), GM_TEST(fn_3_18B80, 0, ""), GM_TEST(fn_3_18C10, 0, "i"), GM_TEST(fn_3_18C20, 0, ""),
    GM_TEST(fn_3_18CD0, 0, "i"), GM_TEST(fn_3_18CE0, 0, ""), GM_TEST(fn_3_18D90, 0, ""), GM_TEST(fn_3_18DD4, 0, ""),
    GM_TEST(fn_3_18DE0, 0, ""), GM_TEST(fn_3_18DF0, 0, ""), GM_TEST(fn_3_18E00, 0, ""), GM_TEST(fn_3_19C20, 0, ""),
    GM_TEST(fn_3_19C30, 0, ""), GM_TEST(fn_3_19DF0, 0, "i"), GM_TEST(fn_3_1A190, 0, ""), GM_TEST(fn_3_1A2A0, 0, ""),
    GM_TEST(fn_3_1A4C0, 0, ""), GM_TEST(fn_3_1A560, 0, ""), GM_TEST(fn_3_1A570, 0, ""), GM_TEST(fn_3_1A580, 0, ""),
    GM_TEST(fn_3_1A9C0, 0, ""), GM_TEST(fn_3_1AF60, 0, ""), GM_TEST(fn_3_1B390, 0, ""), GM_TEST(fn_3_1B810, 0, ""),
    GM_TEST(fn_3_1BAC0, 0, ""), GM_TEST(fn_3_1BAD0, 0, ""), GM_TEST(fn_3_1BBF0, 0, ""), GM_TEST(fn_3_1BC00, 0, ""),
};
static void e2_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E2_SCRATCH_LEN; a += 4)
        gm_set_u32(E2_SCRATCH + a, gm_rand() % 2 ? E2_SCRATCH + (gm_rand() % E2_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e2_arg(char k) {
    if (k == 'P') return E2_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e2_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en02")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E2_SCRATCH, E2_SCRATCH_LEN, E2_LOWMEM, E2_LOWMEM_LEN };
    const gm_selftest_t t = { "en02", e2_tests, (int)(sizeof e2_tests / sizeof *e2_tests), 300, r, 2, e2_randomize, e2_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
