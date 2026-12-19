/* gm_boss_03.c - d_en_bossNP's boss units (linked 0x80B34EF0-0x80B45F1F), the profiles built at
 * 0x80B34EF0-0x80B3DF20: daEnBossIggy_c (EN_BOSS_IGGY), daEnBossKameck_c (EN_BOSS_KAMECK),
 * daEnBossKoopa_c (EN_BOSS_KOOPA): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_boss-03.md). Functions that were in gm_eb_boss.c (the module's transliteration)
 * or recompiled only moved here.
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

#define EBI_SIZE            3712        /* daEnBossIggy_c */
#define EBK_SIZE            4664        /* daEnBossKameck_c */
#define EN_SIZE             5576        /* daEnBossKoopa_c */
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
#define ACTIVEPHYSICS___CT  0x8008C200u /* ActivePhysics::__ct */
#define ACTIVEPHYSICS___DT  0x8008C260u /* ActivePhysics::__dt */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_803576B4          0x803576B4u /* (by use) */
#define D_803576F4          0x803576F4u /* (by use) */
#define D_80357734          0x80357734u /* (by use) */
#define D_803577B4          0x803577B4u /* (by use) */
#define D_803577F4          0x803577F4u /* (by use) */
#define D_80358144          0x80358144u /* (by use) */
#define D_80358184          0x80358184u /* (by use) */
#define D_803581C4          0x803581C4u /* (by use) */
#define D_80358204          0x80358204u /* (by use) */
#define D_80358244          0x80358244u /* (by use) */
#define D_803582C4          0x803582C4u /* (by use) */
#define D_80358304          0x80358304u /* (by use) */
#define D_80358344          0x80358344u /* (by use) */
#define D_80358384          0x80358384u /* (by use) */
#define D_803583C4          0x803583C4u /* (by use) */
#define D_80358404          0x80358404u /* (by use) */
#define D_80358444          0x80358444u /* (by use) */
#define D_80358504          0x80358504u /* (by use) */
#define D_80358584          0x80358584u /* (by use) */
#define D_803585C4          0x803585C4u /* (by use) */
#define D_80358604          0x80358604u /* (by use) */
#define D_803586C4          0x803586C4u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358744          0x80358744u /* (by use) */
#define D_80358784          0x80358784u /* (by use) */
#define D_803587C4          0x803587C4u /* (by use) */
#define D_80358804          0x80358804u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8099D688          0x8099D688u /* (by use) */
#define D_8099D694          0x8099D694u /* (by use) */
#define D_8099D69C          0x8099D69Cu /* (by use) */
#define D_80B1CB60          0x80B1CB60u /* (by use) */
#define D_80B1CF90          0x80B1CF90u /* (by use) */
#define D_80B215D0          0x80B215D0u /* (by use) */
#define D_80B215E0          0x80B215E0u /* (by use) */
#define D_80B21620          0x80B21620u /* (by use) */
#define EBI_BSS_B240        0x80B8B240u /* (daEnBossIggy_c's bss, by use) */
#define EBI_DATA_BB24       0x80B7BB24u /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_BB30       0x80B7BB30u /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_BB38       0x80B7BB38u /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_BB64       0x80B7BB64u /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_BB6C       0x80B7BB6Cu /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_C198       0x80B7C198u /* (daEnBossIggy_c's data, by use) */
#define EBI_DATA_C768       0x80B7C768u /* (daEnBossIggy_c's data, by use) */
#define EBI_PROFILE         0x80B7B728u /* the profile EN_BOSS_IGGY (its build first) and the unit's data after it */
#define EBI_RO_4248         0x80B74248u /* (daEnBossIggy_c's rodata, by use) */
#define EBI_RO_430C         0x80B7430Cu /* (daEnBossIggy_c's rodata, by use) */
#define EBI_SID_DEMOAWAKE_WAIT 0x80B8B4CCu /* daEnBossIggy_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBI_SID_DEMOESCAPE_JUMP 0x80B8B68Cu /* daEnBossIggy_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBI_SID_DEMOESCAPE_READY 0x80B8B64Cu /* daEnBossIggy_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBI_SID_DEMOFALL    0x80B8B58Cu /* daEnBossIggy_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBI_SID_DEMOFALLED  0x80B8B5CCu /* daEnBossIggy_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EBI_SID_DEMOIKAKU_WAIT 0x80B8B54Cu /* daEnBossIggy_c StateID_DemoIkaku_Wait (sFStateID_c, its static init) */
#define EBI_SID_SHELLATK_ED 0x80B8B34Cu /* daEnBossIggy_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBI_VTABLE          0x80B7BB78u /* daEnBossIggy_c's vtable */
#define EBK_BSS_B6C0        0x80B8B6C0u /* (daEnBossKameck_c's bss, by use) */
#define EBK_BSS_B6D0        0x80B8B6D0u /* (daEnBossKameck_c's bss, by use) */
#define EBK_DATA_C958       0x80B7C958u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C964       0x80B7C964u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C974       0x80B7C974u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C980       0x80B7C980u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C98C       0x80B7C98Cu /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C994       0x80B7C994u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C9A4       0x80B7C9A4u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C9B8       0x80B7C9B8u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_C9FC       0x80B7C9FCu /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_CA00       0x80B7CA00u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_CA0C       0x80B7CA0Cu /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_CA10       0x80B7CA10u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_CA18       0x80B7CA18u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_CA20       0x80B7CA20u /* (daEnBossKameck_c's data, by use) */
#define EBK_DATA_D9E0       0x80B7D9E0u /* (daEnBossKameck_c's data, by use) */
#define EBK_M3D_BANM_VT_D2C0 0x80B7D2C0u /* an m3d::banm_c-derived member's vtable (its destructor, getType, then m3d::banm_c's) */
#define EBK_MEMBER_VT_D170  0x80B7D170u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define EBK_PROFILE         0x80B7C7D0u /* the profile EN_BOSS_KAMECK (its build first) and the unit's data after it */
#define EBK_RO_4500         0x80B74500u /* (daEnBossKameck_c's rodata, by use) */
#define EBK_SID_APPEAR      0x80B8B8D4u /* daEnBossKameck_c StateID_Appear (sFStateID_c, its static init) */
#define EBK_SID_ATTACKSEARCH 0x80B8B914u /* daEnBossKameck_c StateID_AttackSearch (sFStateID_c, its static init) */
#define EBK_SID_DEMOAWAKE_WAIT 0x80B8B7D4u /* daEnBossKameck_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBK_SID_DEMOESCAPE_JUMP 0x80B8BD14u /* daEnBossKameck_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBK_SID_DEMOESCAPE_READY 0x80B8BCD4u /* daEnBossKameck_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBK_SID_DEMOFALL    0x80B8BC14u /* daEnBossKameck_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBK_SID_DEMOFALL_ED 0x80B8BC54u /* daEnBossKameck_c StateID_DemoFall_Ed (sFStateID_c, its static init) */
#define EBK_SID_DIEFUMI_ST  0x80B8BB94u /* daEnBossKameck_c StateID_DieFumi_St (sFStateID_c, its static init) */
#define EBK_SID_DISAPPEAR   0x80B8B854u /* daEnBossKameck_c StateID_Disappear (sFStateID_c, its static init) */
#define EBK_SID_DISAPPEAR_ST 0x80B8B814u /* daEnBossKameck_c StateID_Disappear_St (sFStateID_c, its static init) */
#define EBK_SID_FUMIHIT     0x80B8B9D4u /* daEnBossKameck_c StateID_FumiHit (sFStateID_c, its static init) */
#define EBK_SID_VANISH      0x80B8B894u /* daEnBossKameck_c StateID_Vanish (sFStateID_c, its static init) */
#define EBK_VTABLE          0x80B7CB2Cu /* daEnBossKameck_c's vtable */
#define EN_BSS_BD50         0x80B8BD50u /* (daEnBossKoopa_c's bss, by use) */
#define EN_DATA_DAB8        0x80B7DAB8u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB04        0x80B7DB04u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB10        0x80B7DB10u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB1C        0x80B7DB1Cu /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB28        0x80B7DB28u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB54        0x80B7DB54u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DB68        0x80B7DB68u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DBE0        0x80B7DBE0u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DC10        0x80B7DC10u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DC18        0x80B7DC18u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DC28        0x80B7DC28u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DC3C        0x80B7DC3Cu /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DC70        0x80B7DC70u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DCC0        0x80B7DCC0u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DCE8        0x80B7DCE8u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DCFC        0x80B7DCFCu /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DD10        0x80B7DD10u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DD24        0x80B7DD24u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DD2C        0x80B7DD2Cu /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_DD38        0x80B7DD38u /* (daEnBossKoopa_c's data, by use) */
#define EN_DATA_F180        0x80B7F180u /* (daEnBossKoopa_c's data, by use) */
#define EN_MEMBER_VT_E710   0x80B7E710u /* a member's vtable (its destructor, then 9 of this unit's functions) (by use) */
#define EN_MEMBER_VT_EBA8   0x80B7EBA8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define EN_PROFILE          0x80B7DA48u /* the profile EN_BOSS_KOOPA (its build first) and the unit's data after it */
#define EN_RO_4648          0x80B74648u /* (daEnBossKoopa_c's rodata, by use) */
#define EN_SID_SINK         0x80B8C0DCu /* daEnBossKoopa_c StateID_Sink (sFStateID_c, its static init) */
#define EN_VTABLE           0x80B7E750u /* daEnBossKoopa_c's vtable */
#define FN_EN_3E0D0         0x80B3E0D0u /* en_3e0d0 (a function pointer) */
#define FN_EN_3E130         0x80B3E130u /* en_3e130 (a function pointer) */
#define FN_EN_3E1A0         0x80B3E1A0u /* en_3e1a0 (a function pointer) */
#define F_0                 0x80B7437Cu /* 0f */
#define F_0_00390625        0x80B74558u /* 0.00390625f */
#define F_0_3               0x80B743D0u /* 0.3f */
#define F_0_454C            0x80B7454Cu /* 0f */
#define F_0_4648            0x80B74648u /* 0f */
#define F_0_9               0x80B7CA20u /* 0.9f */
#define F_1                 0x80B74378u /* 1f */
#define F_10                0x80B743C8u /* 10f */
#define F_100               0x80B74570u /* 100f */
#define F_10_456C           0x80B7456Cu /* 10f */
#define F_15                0x80B74588u /* 15f */
#define F_1_2               0x80B7430Cu /* 1.2f */
#define F_1_4568            0x80B74568u /* 1f */
#define F_1_4660            0x80B74660u /* 1f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_5               0x80B743D4u /* 2.5f */
#define F_320               0x80B746C4u /* 320f */
#define F_48                0x80B743ECu /* 48f */
#define F_5                 0x80B7457Cu /* 5f */
#define F_5500              0x80B743A8u /* 5500f */
#define F_5500_46B4         0x80B746B4u /* 5500f */
#define F_5_46B0            0x80B746B0u /* 5f */
#define F_6500              0x80B746C0u /* 6500f */
#define F_80                0x8042BB08u /* 80f */
#define F_M1                0x80B746ACu /* -1f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */

/* 0x80B34EF0: the profile's build (EN_BOSS_IGGY): new daEnBossIggy_c, its constructor inlined (the vtable 0x80B7BB78) */
static void ebi_build(GM_CTX) {
    I2_FN(0x80B34EF0u);
    R(3) = 3712;
    BL(0x80B34F08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B34F18u, hle_fn_800A88A0);
        R(4) = EBI_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBI_DATA_C198;
        gm_set_u32(R(31) + 3700, R(3));
        gm_set_u32(R(31) + 3704, R(31));
    }
    R(3) = R(31);
}

/* 0x80B34F50: not read further (by use): no calls */
static void ebi_34f50(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B34F60: not read further (by use): no calls */
static void ebi_34f60(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B34F70: not read further (by use): no calls */
static void ebi_34f70(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B34F80: not read further (by use): no calls */
static void ebi_34f80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B34F90: not read further (by use): no calls */
static void ebi_34f90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B34FA0: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 258 */
static void ebi_34fa0(GM_CTX) {
    I2_FN(0x80B34FA0u);
    NV_R(31, EBI_RO_4248);
    NV_R(30, EBI_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(29) + 3700;
    BL(0x80B34FD8u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(6, R(31) + 304);
    R(3) = R(29);
    LFS(5, R(31) + 308);
    R(4) = R(29) + AC_POS_X;
    LFS(4, R(31) + 312);
    LFS(3, R(31) + 316);
    LFS(2, F_80);
    LFS(1, F_256);
    LFS(0, R(31) + 320);
    STFS(R(29) + AC_SCALE_X, 6);
    STFS(R(29) + AC_SCALE_Y, 6);
    STFS(R(29) + AC_SCALE_Z, 6);
    STFS(R(29) + 800, 5);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 4);
    STFS(R(29) + 808, 2);
    STFS(R(29) + 812, 1);
    STFS(R(29) + 208, 5);
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 5);
    BL(0x80B35038u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    BL(0x80B35054u, hle_fn_800B30C0);
    LFS(1, R(31) + 324);
    R(9) = R(30) + 32;
    LFS(0, R(31) + 328);
    R(8) = R(30) + 72;
    R(7) = R(30) + 188;
    R(6) = R(30) + 288;
    R(0) = R(30) + 440;
    STFS(R(29) + 2112, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    STFS(R(29) + 2116, 0);
    R(5) = R(31) + 84;
    gm_set_u32(R(29) + 1872, R(9));
    gm_set_u32(R(29) + 1876, R(8));
    gm_set_u32(R(29) + 1880, R(7));
    gm_set_u32(R(29) + 1884, R(6));
    gm_set_u32(R(29) + 1888, R(0));
    BL(0x80B3509Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x80B350A4u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(31) + 12;
    R(6) = R(31) + 0;
    R(7) = R(31) + 24;
    BL(0x80B350BCu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(0) = 0;
    R(3) = R(31) + 120;
    R(4) = R(30) + 816;
    gm_set_u32(R(29) + 2800, R(3));
    R(3) = 1;
    gm_set_u32(R(29) + 3692, R(4));
    gm_set_u32(R(29) + 2772, R(0));
    gm_set_u32(R(29) + 2768, R(0));
}

/* 0x80B35100: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void ebi_createModel_5100(GM_CTX) {
    I2_FN(0x80B35100u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBI_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 936;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 952;
    R(3) = R(6) + 4;
    BL(0x80B3513Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 952;
    BL(0x80B3514Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B35170u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B35178u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 960;
    BL(0x80B35184u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B351A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 968;
    BL(0x80B351B0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B351D8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B351F8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 984;
    BL(0x80B35204u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B35228u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B35250u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 992;
    BL(0x80B3525Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B35280u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B35288u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1004;
    BL(0x80B35294u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B352B4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B352D0: daEnBossIggy_c::execute (vtable 0x80B7BB78 + 0x20) */
static void ebi_execute(GM_CTX) {
    I2_FN(0x80B352D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B352F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B35304u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B35320: daEnBossIggy_c::deleteReady (vtable 0x80B7BB78 + 0x38) */
static void ebi_deleteReady(GM_CTX) {
    return;
}

/* 0x80B35330: daEnBossIggy_c::doDelete (vtable 0x80B7BB78 + 0x14) */
static void ebi_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B35340: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebi_calcModel_5340(GM_CTX) {
    I2_FN(0x80B35340u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBI_RO_4248);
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
    BL(0x80B353A0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B353B4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B353C8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 308);
    R(3) = sp + 88;
    LFS(2, R(31) + 312);
    FU(3) = FU(1);
    BL(0x80B353DCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B353ECu, hle_PSMTXConcat);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B35400u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 308);
    R(3) = sp + 40;
    LFS(2, R(31) + 332);
    FU(3) = FU(1);
    BL(0x80B35414u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B35424u, hle_PSMTXConcat);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B35438u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B35444u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B35450u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B3545Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B35480: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebi_calcModel_5480(GM_CTX) {
    I2_FN(0x80B35480u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBI_RO_4248);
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
    BL(0x80B354E0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B354F4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B35508u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 308);
    R(3) = sp + 88;
    LFS(2, R(31) + 336);
    FU(3) = FU(1);
    BL(0x80B3551Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B3552Cu, hle_PSMTXConcat);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B35540u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 308);
    R(3) = sp + 40;
    LFS(2, R(31) + 340);
    FU(3) = FU(1);
    BL(0x80B35554u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B35564u, hle_PSMTXConcat);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B35578u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B35584u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B35590u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B3559Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B355C0: not read further (by use): no calls */
static void ebi_355c0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B355D0: not read further (by use): no calls */
static void ebi_355d0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B355E0: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebi_355e0(GM_CTX) {
    I2_FN(0x80B355E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B35604u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B35614u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B35620u, hle_fn_8016F130);
}

/* 0x80B35640: not read further (by use): no calls; fields + 840 */
static void ebi_35640(GM_CTX) {
    GM_FN(0x80B35640u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(5) = gm_u8(R(3) + 840);
    R(6) = EBI_RO_430C;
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
    { uint32_t ea_ = (R(4) + 17312); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 360, 2);
    FS(0, F(0) - F(1));
    LFS(1, R(6) + 80);
    STFS(R(3) + 364, 3);
    FS(0, F(0) * F(1));
    STFS(R(3) + 368, 4);
    STFS(R(3) + 356, 0);
}

/* 0x80B356B0: not read further (by use): no calls; fields + 1876 */
static void ebi_356b0(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B70000u;
    LFS(0, F_1_2);
    R(5) = R(4) + 17164;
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

/* 0x80B35730: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebi_setAnim_5730(GM_CTX) {
    I2_FN(0x80B35730u);
    gptr sp = gm_frame_sp;
    R(4) = EBI_DATA_BB24;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B35754u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B35770u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35788u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B357A0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 232, + 244, + 2788, + 2792, + 2800, + 3100, + 3396 (by use) */
static void ebi_effect_57a0(GM_CTX) {
    I2_FN(0x80B357A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(6) = 0x80B70000u;
    LFS(0, F_0);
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
    int skip_1 = 0;
    if (CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(3) + 2800);
        R(4) = gm_u32(R(4) + 40);
        if (CMPS(R(4), 0) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(12) = gm_u32(R(3) + 3100);
            R(6) = R(3) + 2788;
            R(5) = 0;
            R(7) = 0;
            R(12) = gm_u32(R(12) + 160);
            R(8) = 0;
            ctx->ctr = R(12);
            R(3) = R(3) + 3100;
            { ctx->lr = 0x80B35820u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_1 = 1;
        }
    }
    if (!skip_1) {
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
                { ctx->lr = 0x80B35860u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_SPEED_MAX_X);
        LFS(0, F_0);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(30) + 2800);
            R(3) = gm_u32(R(3) + 48);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(30) + 2788;
                R(4) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B358A4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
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
                BL(0x80B358D0u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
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
        { ctx->lr = 0x80B35904u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B35920: not read further (by use): calls querySomething__Q23m3d6fanm_cFv; fields + 1348 */
static void ebi_35920(GM_CTX) {
    I2_FN(0x80B35920u);
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    LFS(1, R(31) + 356);
    R(3) = R(3) + 1604;
    BL(0x80B3594Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1288;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35970u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 360);
    R(3) = R(30) + 1604;
    BL(0x80B35980u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1384;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B359A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 364);
    R(3) = R(30) + 1604;
    BL(0x80B359B4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1384;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B359D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 368);
    R(3) = R(30) + 1604;
    BL(0x80B359E8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1288;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B35A30: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1892 */
static void ebi_35a30(GM_CTX) {
    I2_FN(0x80B35A30u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(0) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(0) | 0x210u;
    LFS(2, R(3) + AC_POS_X);
    R(3) = 262;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B35A74u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B35AA0: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebi_35aa0(GM_CTX) {
    I2_FN(0x80B35AA0u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B35AC4u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B35AF0: not read further (by use): no calls */
static void ebi_35af0(GM_CTX) {
    R(3) = EBI_RO_430C;
    LFS(1, R(3) + 48);
}

/* 0x80B35B00: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, Actor_GetVec3WithValuesAdded; fields + 1892, + 1904 */
static void ebi_35b00(GM_CTX) {
    I2_FN(0x80B35B00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B35B20u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1904);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        } else {
            BL(0x80B35B44u, hle_search__7fBase_cFUi);
            NV_R(31, R(3));
        }
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80B35B5Cu, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + 296);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B35B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B35B90: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebi_35b90(GM_CTX) {
    R(4) = R(3);
    R(7) = EBI_RO_4248;
    LFS(1, R(7) + 372);
    R(5) = R(7) + 12;
    LFS(2, R(7) + 308);
    R(6) = R(7) + 0;
    LFS(0, R(7) + 316);
    R(7) = R(7) + 24;
    STFS(R(3) + 356, 2);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B35BD0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebi_35bd0(GM_CTX) {
    R(4) = R(3);
    R(7) = EBI_RO_4248;
    LFS(0, R(7) + 316);
    R(5) = R(7) + 48;
    LFS(1, R(7) + 308);
    R(6) = R(7) + 36;
    STFS(R(3) + 356, 1);
    R(7) = R(7) + 72;
    STFS(R(3) + 360, 0);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 0);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B35C10: not read further (by use): no calls; fields + 1528 */
static void ebi_35c10(GM_CTX) {
    I2_FN(0x80B35C10u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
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

/* 0x80B35C90: not read further (by use): no calls */
static void ebi_35c90(GM_CTX) {
    R(3) = 0;
}

/* 0x80B35CA0: not read further (by use): no calls */
static void ebi_35ca0(GM_CTX) {
    R(3) = EBI_RO_430C;
    LFS(1, R(3) + 96);
}

/* 0x80B35CB0: not read further (by use): no calls */
static void ebi_35cb0(GM_CTX) {
    R(4) = EBI_RO_430C;
    LFS(0, R(4) + 100);
    STFS(R(3) + 2764, 0);
}

/* 0x80B35CD0: not read further (by use): no calls */
static void ebi_35cd0(GM_CTX) {
    R(4) = EBI_RO_430C;
    LFS(2, R(4) + 64);
    LFS(1, R(4) + 68);
    LFS(0, R(4) + 72);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B35D00: not read further (by use): no calls */
static void ebi_35d00(GM_CTX) {
    R(3) = 20;
}

/* 0x80B35D10: not read further (by use): no calls */
static void ebi_35d10(GM_CTX) {
    R(3) = 8192;
}

/* 0x80B35D20: not read further (by use): no calls; fields + 1528 */
static void ebi_35d20(GM_CTX) {
    I2_FN(0x80B35D20u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35D50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBI_RO_430C;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBI_RO_430C;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B35DC0: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebi_35dc0(GM_CTX) {
    I2_FN(0x80B35DC0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35DE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1375;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1374;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B35E40: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebi_35e40(GM_CTX) {
    I2_FN(0x80B35E40u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B35E68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1175;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1174;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B35EC0: not read further (by use): no calls; fields + 840 */
static void ebi_35ec0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = EBI_RO_4248;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(5) + 384);
    R(4) = R(5) + 376;
    LFS(0, R(5) + 388);
    LFS(2, R(4) + R(0));
    STFS(R(3) + 1976, 2);
    STFS(R(3) + 1980, 1);
    STFS(R(3) + 1984, 0);
    STFS(R(3) + 1988, 1);
}

/* 0x80B35F00: a tail call to fn_800AC7A0 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_35f00(GM_CTX) {
    hle_fn_800AC7A0(ctx, base); return;
}

/* 0x80B35F10: a tail call to fn_800AC840 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_35f10(GM_CTX) {
    hle_fn_800AC840(ctx, base); return;
}

/* 0x80B35F20: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, search__7fBase_cFUi, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA6A0 ..; fields + 96, + 840, + 864, + 1540, + 1880, + 1904, + 1944 */
static void ebi_35f20(GM_CTX) {
    I2_FN(0x80B35F20u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B35F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B35F54u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B35F5Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B35F64u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u32(R(30) + 1904);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 0);
    } else {
        BL(0x80B35F90u, hle_search__7fBase_cFUi);
        NV_R(31, R(3));
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(30) + 864, R(0));
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 1604;
            BL(0x80B36098u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 1944);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(30) + 1944, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_803582C4;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B360CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80358384;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B360ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80B35FC8u, hle_fn_800AA6A0);
    R(3) = R(30);
    BL(0x80B35FD0u, hle_fn_800AB700);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(30);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        BL(0x80B35FE8u, hle_fn_4_19470);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1260);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B35FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1256);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36010u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1420);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36024u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 1904, R(0));
        R(3) = gm_u32(R(30) + 1880);
        R(0) = gm_u32(R(3) + 16);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0x80B70000u;
            R(3) = R(30) + 1660;
            LFS(1, F_0);
            R(4) = 1;
            BL(0x80B36050u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
        R(0) = 2;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B36064u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80B70000u;
    LFS(0, F_10);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3608Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B36110: not read further (by use): calls fn_800AC470, ebi_35e40 */
static void ebi_36110(GM_CTX) {
    I2_FN(0x80B36110u);
    NV_R(31, R(3));
    BL(0x80B36128u, hle_fn_800AC470);
    R(3) = R(31);
    BL(0x80B36130u, hle_fn_4_193F0);
}

/* 0x80B36150: a tail call to fn_800AC550 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36150(GM_CTX) {
    hle_fn_800AC550(ctx, base); return;
}

/* 0x80B36160: a tail call to fn_800AC560 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36160(GM_CTX) {
    hle_fn_800AC560(ctx, base); return;
}

/* 0x80B36170: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 288, + 1280 */
static void ebi_36170(GM_CTX) {
    I2_FN(0x80B36170u);
    gptr sp = gm_frame_sp;
    R(4) = 360;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    st16(base, (R(3) + 1280), R(4));
    R(4) = R(3) + AC_POS_X;
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    BL(0x80B361A0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = 0x80B70000u;
    R(4) = EBI_RO_430C;
    LFS(1, F_0_3);
    LFS(0, R(4) + 56);
    R(0) = 1;
    STFS(sp + 8, 0);
    R(5) = rotl32(R(3), 2) & 0x3FCu;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(4) = sp + 8;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    STFS(sp + 12, 0);
    LFS(0, R(4) + R(5));
    STFS(R(31) + AC_ACCEL_F, 1);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B36200: not read further (by use): no calls; fields + 288 */
static void ebi_36200(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B36210: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, isFoot__5dBc_cFv, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf ..; fields + 96, + 232, + 244, + 258, + 840, + 864, + 1280, + 1348 */
static void ebi_36210(GM_CTX) {
    I2_FN(0x80B36210u);
    NV_R(30, R(3));
    BL(0x80B3622Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B36234u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B3623Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B36244u, hle_isFoot__5dBc_cFv);
    NV_R(31, R(3));
    R(3) = R(30) + 492;
    BL(0x80B36250u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1380);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B36280u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36294u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    NV_R(31, 0);
    R(4) = 0;
    BL(0x80B362A4u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1377;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B362C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80B362D0u, hle_fn_800AAF80);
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
    { ctx->lr = 0x80B3630Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(31);
    R(3) = R(30);
    R(0) = R(0) | R(31);
    R(4) = rotl32(R(0), 1) & 0x1u;
    BL(0x80B36320u, hle_fn_4_18D50);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36334u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
            R(4) = EBI_SID_SHELLATK_ED;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B36390u; ppc_call_indirect(ctx, base, ctx->ctr); }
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

/* 0x80B363B0: not read further (by use): no calls */
static void ebi_363b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1376;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B363D0: not read further (by use): no calls; fields + 232, + 260 */
static void ebi_363d0(GM_CTX) {
    GM_FN(0x80B363D0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 40;
    R(4) = R(0) ^ 0x80000000u;
    R(5) = 0x80B70000u;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    R(6) = 0x80B70000u;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    LFS(2, F_0);
    gm_set_u32(sp + 8, R(0));
    R(4) = 0;
    { uint32_t ea_ = (R(5) + 17312); FU(1) = ld64(base, ea_); }
    F(3) = frsp(F(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 244, 2);
    FS(0, F(0) - F(1));
    st16(base, (R(3) + 260), R(4));
    FS(0, F(3) / F(0));
    STFS(R(3) + 284, 0);
}

/* 0x80B36430: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_36430(GM_CTX) {
    return;
}

/* 0x80B36440: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, isFoot__5dBc_cFv, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf ..; fields + 96, + 232, + 258, + 840, + 1348, + 2752 */
static void ebi_36440(GM_CTX) {
    I2_FN(0x80B36440u);
    NV_R(31, R(3));
    BL(0x80B3645Cu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B36464u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B3646Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B36474u, hle_isFoot__5dBc_cFv);
    NV_R(30, R(3));
    R(3) = R(31) + 492;
    BL(0x80B36480u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1380);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B364B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B364BCu, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1377;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B364E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B36504u, hle_fn_4_18D50);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 3584) < 0) {
        R(0) = 3584;
        st16(base, (R(31) + 2752), R(0));
    }
    LFS(0, R(31) + AC_SPEED_X);
    R(3) = EBI_RO_430C;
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
        LFS(0, F_0);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B36580u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36598u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80B365D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B365F0: not read further (by use): calls fn_800AB870; fields + 1348 */
static void ebi_365f0(GM_CTX) {
    I2_FN(0x80B365F0u);
    NV_R(31, R(3));
    BL(0x80B36608u, hle_fn_800AB870);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1177;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36624u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B36640: a tail call to fn_800AB910 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36640(GM_CTX) {
    hle_fn_800AB910(ctx, base); return;
}

/* 0x80B36650: a tail call to fn_800AB920 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36650(GM_CTX) {
    hle_fn_800AB920(ctx, base); return;
}

/* 0x80B36660: a tail call to fn_800AB9F0 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36660(GM_CTX) {
    hle_fn_800AB9F0(ctx, base); return;
}

/* 0x80B36670: a tail call to fn_800ABB80 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_36670(GM_CTX) {
    hle_fn_800ABB80(ctx, base); return;
}

/* 0x80B36680: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA150, fn_800AA620, checkFoot__5dBc_cFv, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540 */
static void ebi_36680(GM_CTX) {
    I2_FN(0x80B36680u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B366A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B366B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B366B8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B366CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B366D4u, hle_fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B366E0u, hle_fn_800AA620);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = R(31) + 492;
        BL(0x80B36700u, hle_checkFoot__5dBc_cFv);
    } else {
        R(3) = R(31) + 492;
        BL(0x80B3670Cu, hle_checkFootEnm__5dBc_cFv);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358244;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B36750: not read further (by use): calls fn_800ABC30; fields + 1348 */
static void ebi_36750(GM_CTX) {
    I2_FN(0x80B36750u);
    NV_R(31, R(3));
    BL(0x80B36768u, hle_fn_800ABC30);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1177;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36784u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B367A0: a tail call to fn_800ABCD0 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_367a0(GM_CTX) {
    hle_fn_800ABCD0(ctx, base); return;
}

/* 0x80B367B0: a tail call to fn_800ABCE0 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_367b0(GM_CTX) {
    hle_fn_800ABCE0(ctx, base); return;
}

/* 0x80B367C0: a tail call to fn_800ABDB0 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_367c0(GM_CTX) {
    hle_fn_800ABDB0(ctx, base); return;
}

/* 0x80B367D0: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebi_thunk_367d0(GM_CTX) {
    hle_fn_800ABF20(ctx, base); return;
}

/* 0x80B367E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA150, fn_800AA620, checkFoot__5dBc_cFv, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540 */
static void ebi_367e0(GM_CTX) {
    I2_FN(0x80B367E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B36808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B36810u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B36818u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3682Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B36834u, hle_fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B36840u, hle_fn_800AA620);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = R(31) + 492;
        BL(0x80B36860u, hle_checkFoot__5dBc_cFv);
    } else {
        R(3) = R(31) + 492;
        BL(0x80B3686Cu, hle_checkFootEnm__5dBc_cFv);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358244;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B368B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258 (by use) */
static void ebi_setAnim_68b0(GM_CTX) {
    I2_FN(0x80B368B0u);
    gptr sp = gm_frame_sp;
    R(4) = EBI_DATA_BB30;
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B368E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B368F8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 308);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B36908u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 304);
    R(3) = R(30) + 1604;
    BL(0x80B36914u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 308);
    R(3) = R(30);
    LFS(0, R(31) + 388);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    BL(0x80B36964u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(4) = D_8042C1A4;
    R(3) = (int16_t)ld16(base, (R(4) + R(5)));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    gm_set_u32(R(30) + 1940, R(0));
}

/* 0x80B369A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_369a0(GM_CTX) {
    return;
}

/* 0x80B369B0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540 */
static void ebi_369b0(GM_CTX) {
    I2_FN(0x80B369B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B369D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B369E0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B369E8u, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_2_5);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B36A30: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebi_setAnim_6a30(GM_CTX) {
    I2_FN(0x80B36A30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 4);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B36A5Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B36A74u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0);
        R(4) = R(31) + 1604;
        BL(0x80B36A88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1);
        BL(0x80B36A98u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B36AB0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_36ab0(GM_CTX) {
    return;
}

/* 0x80B36AC0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA400, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebi_36ac0(GM_CTX) {
    I2_FN(0x80B36AC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B36AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1500);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1404);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B36B18u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B36B20u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B36B28u, hle_fn_800AA400);
    R(3) = R(31) + 492;
    BL(0x80B36B30u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B36B4Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_DEMOAWAKE_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B36B90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebi_setAnim_6b90(GM_CTX) {
    I2_FN(0x80B36B90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 8);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B36BBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B36BD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0);
        R(4) = R(31) + 1604;
        BL(0x80B36BE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1);
        BL(0x80B36BF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80B36C10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_36c10(GM_CTX) {
    return;
}

/* 0x80B36C20: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA400, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebi_36c20(GM_CTX) {
    I2_FN(0x80B36C20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B36C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B36C50u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B36C58u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B36C60u, hle_fn_800AA400);
    R(3) = R(31) + 492;
    BL(0x80B36C68u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B36C90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1348, + 1888 (by use) */
static void ebi_setAnim_6c90(GM_CTX) {
    I2_FN(0x80B36C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B36CBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B36CD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_0);
        R(4) = R(31) + 1604;
        BL(0x80B36CE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_1);
        BL(0x80B36CF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1383;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B36D30: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_36d30(GM_CTX) {
    return;
}

/* 0x80B36D40: probably an effect created; calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, querySomething__Q23m3d6fanm_cFv, fn_80168230, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 96, + 1540 (by use) */
static void ebi_effect_6d40(GM_CTX) {
    I2_FN(0x80B36D40u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B36D74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1504);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1368);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1408);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B36DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B36DB8u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B36DC0u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B36DC8u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 308);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    LFS(1, R(31) + 360);
    R(3) = R(30) + 1604;
    BL(0x80B36DE4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1156);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1540;
        R(5) = sp + 8;
        R(4) = 15;
        BL(0x80B36E10u, hle_fn_80168230);
        LFS(0, R(31) + 352);
        STFS(sp + 16, 0);
        R(3) = EBI_DATA_BB38;
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B36E34u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
    R(3) = R(30) + 1604;
    BL(0x80B36E3Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_DEMOIKAKU_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B36E60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B36E6Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 400);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(30);
        BL(0x80B36E80u, hle_fn_800AA400);
    }
}

/* 0x80B36EA0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1888 (by use) */
static void ebi_setAnim_6ea0(GM_CTX) {
    I2_FN(0x80B36EA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(4) = gm_u32(R(4) + 16);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B36ED8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B36EF0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 308);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B36F00u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 304);
        R(3) = R(30) + 1604;
        BL(0x80B36F0Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    LFS(0, R(31) + 404);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80B36F30: not read further (by use): no calls; fields + 1938 */
static void ebi_36f30(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1938), R(0));
}

/* 0x80B36F40: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA400, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebi_36f40(GM_CTX) {
    I2_FN(0x80B36F40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B36F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B36F70u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B36F78u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B36F80u, hle_fn_800AA400);
    R(3) = R(31) + 492;
    BL(0x80B36F88u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B36FB0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. (by use) */
static void ebi_setAnim_6fb0(GM_CTX) {
    I2_FN(0x80B36FB0u);
    gptr sp = gm_frame_sp;
    R(0) = 30;
    R(4) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    NV_R(31, 0x80B80000u);
    NV_R(30, EBI_RO_4248);
    gm_set_u32(sp + 20, R(4));
    R(4) = R(31) - 17680;
    { uint32_t ea_ = (R(30) + 344); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    NV_R(29, R(3));
    FS(31, F(0) - F(1));
    R(3) = R(3) + 1536;
    BL(0x80B3700Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B37024u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B37034u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 304);
    R(3) = R(29) + 1604;
    BL(0x80B37040u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) - 17680;
    BL(0x80B3704Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B3706Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 308);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B3707Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 304);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B3708Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 408);
    STFS(R(29) + 180, 0);
}

/* 0x80B370C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_370c0(GM_CTX) {
    return;
}

/* 0x80B370D0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1540, + 1708 */
static void ebi_370d0(GM_CTX) {
    I2_FN(0x80B370D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B370F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3710Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B37114u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B3711Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B37124u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBI_SID_DEMOFALLED;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B37170: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348 (by use) */
static void ebi_setAnim_7170(GM_CTX) {
    I2_FN(0x80B37170u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) - 17596;
    NV_R(30, EBI_RO_4248);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B371A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B371BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 308);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B371CCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 304);
    R(3) = R(29) + 1604;
    BL(0x80B371D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) - 17596;
    BL(0x80B371E4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B37204u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 308);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B37214u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 304);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B37224u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 308);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(1, R(30) + 304);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3724Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1385;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B37268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    LFS(0, R(30) + 412);
    R(0) = 1;
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B372B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_372b0(GM_CTX) {
    return;
}

/* 0x80B372C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1540, + 1708 */
static void ebi_372c0(GM_CTX) {
    I2_FN(0x80B372C0u);
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B372F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B37308u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B37310u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B37318u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3732Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 416);
    R(3) = R(30) + 1604;
    BL(0x80B37338u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 304);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37358u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1386;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 420);
        R(3) = R(30) + 1604;
        BL(0x80B37384u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 304);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B373A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1387;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B373C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B373C8u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 308);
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
    BL(0x80B373F8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B37408u, hle_fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B37460: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 288, + 900 (by use) */
static void ebi_setAnim_7460(GM_CTX) {
    I2_FN(0x80B37460u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 17580;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B37490u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B374A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(28) + 1540;
    LFS(1, F_0);
    R(4) = R(28) + 1604;
    BL(0x80B374BCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(28) + 1604;
    LFS(1, F_1);
    BL(0x80B374CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1536;
    R(4) = R(29) - 17580;
    BL(0x80B374D8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1704, R(3));
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1708;
    R(7) = 1;
    BL(0x80B374F8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 17276);
    R(3) = R(28) + 1540;
    R(4) = R(28) + 1708;
    BL(0x80B37508u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 17272);
    R(3) = R(28) + 1708;
    R(4) = 0;
    BL(0x80B37518u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(0) = 1;
    LFS(0, R(30) + 17276);
    R(3) = gm_u32(R(28) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(28) + AC_SPEED_X, 0);
    R(3) = R(3) & 0xFFFFFFFCu;
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u32(R(28) + AC_PROPERTIES, R(4));
    gm_set_u32(R(28) + 900, R(3));
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B37570: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_37570(GM_CTX) {
    return;
}

/* 0x80B37580: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1540, + 1708 */
static void ebi_37580(GM_CTX) {
    I2_FN(0x80B37580u);
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B375B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B375C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B375D0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B375D8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B375ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    BL(0x80B375F4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 308);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B3760Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBI_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37630u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 424);
    R(3) = R(30) + 1604;
    BL(0x80B37640u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1387;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37664u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 428);
    R(3) = R(30) + 1604;
    BL(0x80B37674u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1388;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B376B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876 (by use) */
static void ebi_setAnim_76b0(GM_CTX) {
    I2_FN(0x80B376B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_4248);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B376E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B37700u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 316);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B37710u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 304);
        R(3) = R(30) + 1604;
        BL(0x80B3771Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    LFS(0, R(31) + 308);
    R(0) = 0;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
}

/* 0x80B37750: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_37750(GM_CTX) {
    return;
}

/* 0x80B37760: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebi_37760(GM_CTX) {
    I2_FN(0x80B37760u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3778Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B37794u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B3779Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B377A4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B377CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B377DCu, hle_fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B377E8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBI_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B37814u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B37830: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1876, + 2112, + 2116 (by use) */
static void ebi_setAnim_7830(GM_CTX) {
    I2_FN(0x80B37830u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBI_RO_4248);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1536;
        R(4) = EBI_DATA_BB64;
        BL(0x80B3787Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B37894u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 308);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B378A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 304);
        R(3) = R(29) + 1604;
        BL(0x80B378B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B378B4u, hle_fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B378C0u, hle_fn_800B30C0);
    LFS(0, R(29) + 2116);
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 304);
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
    LFS(0, R(31) + 308);
    LFS(1, R(31) + 480);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 484);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        LFS(0, R(31) + 484);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 488);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
                skip_2 = 1;
            }
        }
        if (!skip_2) {
            LFS(0, R(31) + 488);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 492);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 2);
                    skip_2 = 1;
                }
            }
            if (!skip_2) {
                NV_R(30, 3);
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B37988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 464;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 448;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 432;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 308);
    R(3) = R(29) + 1348;
    st16(base, (R(29) + 1280), R(0));
    R(4) = 1389;
    R(5) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B379DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B379F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B37A20: (empty; no StateID or vtable here refers to it) (by use) */
static void ebi_noop_37a20(GM_CTX) {
    return;
}

/* 0x80B37A30: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebi_37a30(GM_CTX) {
    I2_FN(0x80B37A30u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B37A68u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B37A70u, hle_doSpriteMovement);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B37A84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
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

/* 0x80B37AF0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebi_37af0(GM_CTX) {
    I2_FN(0x80B37AF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B37B1Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBI_DATA_BB6C;
    BL(0x80B37B40u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 17312); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B37B88u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B37BA0u, hle_fn_80241AA0);
    }
}

/* 0x80B37BC0: not read further (by use): no calls; fields + 96 */
static void ebi_37bc0(GM_CTX) {
    I2_FN(0x80B37BC0u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B37BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B37C00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebi_sinit(GM_CTX) {
    I2_FN(0x80B37C00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 768;
    NV_R(31, EBI_PROFILE);
    R(6) = EBI_RO_4248;
    R(11) = gm_u32(R(31) + 2848);
    LFS(4, R(6) + 304);
    R(3) = R(31) + 72;
    R(5) = R(31) + 2848;
    LFS(3, R(6) + 512);
    LFS(2, R(6) + 388);
    R(4) = R(31) + 2860;
    LFS(1, R(6) + 516);
    R(12) = R(31) + 2872;
    LFS(0, R(6) + 520);
    NV_R(15, 1190);
    R(10) = gm_u32(R(5) + 4);
    NV_R(17, R(31) + 816);
    R(9) = gm_u32(R(5) + 8);
    NV_R(16, 1191);
    R(8) = gm_u32(R(31) + 2860);
    NV_R(18, 1097);
    R(7) = gm_u32(R(4) + 4);
    NV_R(19, 1193);
    R(6) = gm_u32(R(4) + 8);
    NV_R(20, 1194);
    R(5) = gm_u32(R(31) + 2872);
    NV_R(21, 1195);
    R(4) = gm_u32(R(12) + 4);
    NV_R(22, 1176);
    R(0) = gm_u32(R(12) + 8);
    NV_R(23, 1178);
    NV_R(24, 1182);
    NV_R(25, 1183);
    NV_R(26, 1184);
    NV_R(27, 1185);
    NV_R(28, 1186);
    R(12) = 1187;
    NV_R(14, 1188);
    STFS(sp + 32, 4);
    NV_R(30, EBI_BSS_B240);
    NV_R(29, R(31) + 3496);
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
    gm_set_u32(R(31) + 816, R(15));
    gm_set_u32(R(17) + 8, R(16));
    gm_set_u32(R(17) + 16, R(18));
    gm_set_u32(R(17) + 24, R(19));
    gm_set_u32(R(17) + 32, R(20));
    gm_set_u32(R(17) + 40, R(21));
    gm_set_u32(R(17) + 48, R(22));
    gm_set_u32(R(17) + 56, R(23));
    gm_set_u32(R(17) + 64, R(24));
    gm_set_u32(R(17) + 72, R(25));
    gm_set_u32(R(17) + 80, R(26));
    gm_set_u32(R(17) + 88, R(27));
    gm_set_u32(R(17) + 96, R(28));
    gm_set_u32(R(17) + 104, R(12));
    gm_set_u32(R(17) + 112, R(14));
    gm_set_u32(sp + 652, R(11));
    gm_set_u32(sp + 656, R(10));
    gm_set_u32(sp + 660, R(9));
    gm_set_u32(sp + 664, R(8));
    gm_set_u32(sp + 668, R(7));
    gm_set_u32(sp + 672, R(6));
    gm_set_u32(sp + 676, R(5));
    gm_set_u32(sp + 680, R(4));
    gm_set_u32(sp + 684, R(0));
    BL(0x80B37D5Cu, hle_fn_4_1C2B0);
    NV_R(17, R(3));
    R(4) = R(29);
    R(3) = R(30) + 12;
    BL(0x80B37D6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 12;
    NV_R(16, gm_u32(sp + 676));
    R(12) = gm_u32(sp + 680);
    R(11) = gm_u32(sp + 684);
    NV_R(15, EBI_DATA_C768);
    R(10) = gm_u32(sp + 664);
    NV_R(14, 0x80B40000u);
    R(9) = gm_u32(sp + 668);
    R(4) = R(14) - 29728;
    R(8) = gm_u32(sp + 672);
    R(5) = R(30) + 0;
    R(7) = gm_u32(sp + 652);
    R(6) = gm_u32(sp + 656);
    R(0) = gm_u32(sp + 660);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 12, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B37DD8u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 2884;
    R(4) = R(31) + 2896;
    R(3) = R(31) + 2908;
    R(11) = gm_u32(R(31) + 2884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3528);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 2896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 2908);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 616, R(11));
    gm_set_u32(sp + 620, R(10));
    gm_set_u32(sp + 624, R(9));
    gm_set_u32(sp + 628, R(8));
    gm_set_u32(sp + 632, R(7));
    gm_set_u32(sp + 636, R(6));
    gm_set_u32(sp + 640, R(5));
    gm_set_u32(sp + 644, R(4));
    gm_set_u32(sp + 648, R(0));
    BL(0x80B37E34u, hle_fn_4_1C2A0);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 76;
    BL(0x80B37E44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 76;
    NV_R(16, gm_u32(sp + 640));
    R(12) = gm_u32(sp + 644);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 648);
    R(5) = R(30) + 64;
    R(10) = gm_u32(sp + 628);
    R(9) = gm_u32(sp + 632);
    R(8) = gm_u32(sp + 636);
    R(7) = gm_u32(sp + 616);
    R(6) = gm_u32(sp + 620);
    R(0) = gm_u32(sp + 624);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 76, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B37EA4u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 2920;
    R(4) = R(31) + 2932;
    R(3) = R(31) + 2944;
    R(11) = gm_u32(R(31) + 2920);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3560);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 2932);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 2944);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 580, R(11));
    gm_set_u32(sp + 584, R(10));
    gm_set_u32(sp + 588, R(9));
    gm_set_u32(sp + 592, R(8));
    gm_set_u32(sp + 596, R(7));
    gm_set_u32(sp + 600, R(6));
    gm_set_u32(sp + 604, R(5));
    gm_set_u32(sp + 608, R(4));
    gm_set_u32(sp + 612, R(0));
    BL(0x80B37F00u, hle_fn_4_1C290);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 140;
    BL(0x80B37F10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 140;
    NV_R(16, gm_u32(sp + 604));
    R(12) = gm_u32(sp + 608);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 612);
    R(5) = R(30) + 128;
    R(10) = gm_u32(sp + 592);
    R(9) = gm_u32(sp + 596);
    R(8) = gm_u32(sp + 600);
    R(7) = gm_u32(sp + 580);
    R(6) = gm_u32(sp + 584);
    R(0) = gm_u32(sp + 588);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 140, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B37F70u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 2956;
    R(4) = R(31) + 2968;
    R(3) = R(31) + 2980;
    R(11) = gm_u32(R(31) + 2956);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3600);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 2968);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 2980);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 544, R(11));
    gm_set_u32(sp + 548, R(10));
    gm_set_u32(sp + 552, R(9));
    gm_set_u32(sp + 556, R(8));
    gm_set_u32(sp + 560, R(7));
    gm_set_u32(sp + 564, R(6));
    gm_set_u32(sp + 568, R(5));
    gm_set_u32(sp + 572, R(4));
    gm_set_u32(sp + 576, R(0));
    BL(0x80B37FCCu, hle_fn_4_1C280);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 204;
    BL(0x80B37FDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 204;
    NV_R(16, gm_u32(sp + 568));
    R(12) = gm_u32(sp + 572);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 576);
    R(5) = R(30) + 192;
    R(10) = gm_u32(sp + 556);
    R(9) = gm_u32(sp + 560);
    R(8) = gm_u32(sp + 564);
    R(7) = gm_u32(sp + 544);
    R(6) = gm_u32(sp + 548);
    R(0) = gm_u32(sp + 552);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 204, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B3803Cu, __register_global_object_80B1CAC0);
    R(5) = R(31) + 2992;
    R(4) = R(31) + 3004;
    R(3) = R(31) + 3016;
    R(11) = gm_u32(R(31) + 2992);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3636);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3004);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3016);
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
    BL(0x80B38098u, hle_fn_4_18500);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 268;
    BL(0x80B380A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 268;
    NV_R(16, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 540);
    R(5) = R(30) + 256;
    R(10) = gm_u32(sp + 520);
    R(9) = gm_u32(sp + 524);
    R(8) = gm_u32(sp + 528);
    R(7) = gm_u32(sp + 508);
    R(6) = gm_u32(sp + 512);
    R(0) = gm_u32(sp + 516);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 268, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38108u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3028;
    R(4) = R(31) + 3040;
    R(3) = R(31) + 3052;
    R(11) = gm_u32(R(31) + 3028);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3672);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3040);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3052);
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
    BL(0x80B38164u, hle_fn_4_1C270);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 332;
    BL(0x80B38174u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 332;
    NV_R(16, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 504);
    R(5) = R(30) + 320;
    R(10) = gm_u32(sp + 484);
    R(9) = gm_u32(sp + 488);
    R(8) = gm_u32(sp + 492);
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 332, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B381D4u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3064;
    R(4) = R(31) + 3076;
    R(3) = R(31) + 3088;
    R(11) = gm_u32(R(31) + 3064);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3704);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3076);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3088);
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
    BL(0x80B38230u, hle_fn_4_1C260);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 396;
    BL(0x80B38240u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 396;
    NV_R(16, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 468);
    R(5) = R(30) + 384;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 396, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B382A0u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3100;
    R(4) = R(31) + 3112;
    R(3) = R(31) + 3124;
    R(11) = gm_u32(R(31) + 3100);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3112);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3124);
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
    BL(0x80B382FCu, hle_fn_4_1C250);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 460;
    BL(0x80B3830Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 460;
    NV_R(16, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 432);
    R(5) = R(30) + 448;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 460, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B3836Cu, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3136;
    R(4) = R(31) + 3148;
    R(3) = R(31) + 3160;
    R(11) = gm_u32(R(31) + 3136);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3776);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3148);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3160);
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
    BL(0x80B383C8u, hle_fn_4_1C240);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 524;
    BL(0x80B383D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 524;
    NV_R(16, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 396);
    R(5) = R(30) + 512;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 524, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38438u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3172;
    R(4) = R(31) + 3184;
    R(3) = R(31) + 3196;
    R(11) = gm_u32(R(31) + 3172);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3808);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3184);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3196);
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
    BL(0x80B38494u, hle_fn_4_1C230);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 588;
    BL(0x80B384A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 588;
    NV_R(16, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 360);
    R(5) = R(30) + 576;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 588, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38504u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3208;
    R(4) = R(31) + 3220;
    R(3) = R(31) + 3232;
    R(11) = gm_u32(R(31) + 3208);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3844);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3220);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3232);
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
    BL(0x80B38560u, hle_fn_4_1C220);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 652;
    BL(0x80B38570u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 652;
    NV_R(16, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 324);
    R(5) = R(30) + 640;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 652, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B385D0u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3244;
    R(4) = R(31) + 3256;
    R(3) = R(31) + 3268;
    R(11) = gm_u32(R(31) + 3244);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3884);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3256);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3268);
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
    BL(0x80B3862Cu, hle_fn_4_1C210);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 716;
    BL(0x80B3863Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 716;
    NV_R(16, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 288);
    R(5) = R(30) + 704;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 716, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B3869Cu, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3280;
    R(4) = R(31) + 3292;
    R(3) = R(31) + 3304;
    R(11) = gm_u32(R(31) + 3280);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3920);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3292);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3304);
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
    BL(0x80B386F8u, hle_fn_4_1C200);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 780;
    BL(0x80B38708u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 780;
    NV_R(16, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 252);
    R(5) = R(30) + 768;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 780, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38768u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3316;
    R(4) = R(31) + 3328;
    R(3) = R(31) + 3340;
    R(11) = gm_u32(R(31) + 3316);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3960);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3328);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3340);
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
    BL(0x80B387C4u, hle_fn_4_18510);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 844;
    BL(0x80B387D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 844;
    NV_R(16, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 216);
    R(5) = R(30) + 832;
    R(10) = gm_u32(sp + 196);
    R(9) = gm_u32(sp + 200);
    R(8) = gm_u32(sp + 204);
    R(7) = gm_u32(sp + 184);
    R(6) = gm_u32(sp + 188);
    R(0) = gm_u32(sp + 192);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 844, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38834u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3352;
    R(4) = R(31) + 3364;
    R(3) = R(31) + 3376;
    R(11) = gm_u32(R(31) + 3352);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 3996);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3364);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3376);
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
    BL(0x80B38890u, hle_fn_4_18520);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 908;
    BL(0x80B388A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 908;
    NV_R(16, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 180);
    R(5) = R(30) + 896;
    R(10) = gm_u32(sp + 160);
    R(9) = gm_u32(sp + 164);
    R(8) = gm_u32(sp + 168);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 908, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38900u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3388;
    R(4) = R(31) + 3400;
    R(3) = R(31) + 3412;
    R(11) = gm_u32(R(31) + 3388);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 4032);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3400);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3412);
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
    BL(0x80B3895Cu, hle_fn_4_1C1F0);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 972;
    BL(0x80B3896Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 972;
    NV_R(16, gm_u32(sp + 136));
    R(12) = gm_u32(sp + 140);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 144);
    R(5) = R(30) + 960;
    R(10) = gm_u32(sp + 124);
    R(9) = gm_u32(sp + 128);
    R(8) = gm_u32(sp + 132);
    R(7) = gm_u32(sp + 112);
    R(6) = gm_u32(sp + 116);
    R(0) = gm_u32(sp + 120);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 972, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B389CCu, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3424;
    R(4) = R(31) + 3436;
    R(3) = R(31) + 3448;
    R(11) = gm_u32(R(31) + 3424);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 4072);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3436);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3448);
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
    BL(0x80B38A28u, hle_fn_4_18530);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 1036;
    BL(0x80B38A38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 1036;
    NV_R(16, gm_u32(sp + 100));
    R(12) = gm_u32(sp + 104);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 108);
    R(5) = R(30) + 1024;
    R(10) = gm_u32(sp + 88);
    R(9) = gm_u32(sp + 92);
    R(8) = gm_u32(sp + 96);
    R(7) = gm_u32(sp + 76);
    R(6) = gm_u32(sp + 80);
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 1036, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38A98u, __register_global_object_80B1CAC0);
    R(5) = R(31) + 3460;
    R(4) = R(31) + 3472;
    R(3) = R(31) + 3484;
    R(11) = gm_u32(R(31) + 3460);
    R(10) = gm_u32(R(5) + 4);
    NV_R(16, R(31) + 4120);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 3472);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 3484);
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
    BL(0x80B38AF4u, hle_fn_4_18540);
    NV_R(17, R(3));
    R(4) = R(16);
    R(3) = R(30) + 1100;
    BL(0x80B38B04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 1100;
    NV_R(16, gm_u32(sp + 64));
    R(12) = gm_u32(sp + 68);
    R(4) = R(14) - 29728;
    R(11) = gm_u32(sp + 72);
    R(5) = R(30) + 1088;
    R(10) = gm_u32(sp + 52);
    R(9) = gm_u32(sp + 56);
    R(8) = gm_u32(sp + 60);
    R(7) = gm_u32(sp + 40);
    R(6) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(3) + 12, R(16));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 1100, R(15));
    gm_set_u32(R(3) + 48, R(17));
    BL(0x80B38B64u, __register_global_object_80B1CAC0);
    R(11) = sp + 768;
}

/* 0x80B38C40: not read further (by use): no calls */
static void ebi_38c40(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B38C50: not read further (by use): no calls */
static void ebi_38c50(GM_CTX) {
    R(3) = D_803587C4;
}

/* 0x80B38C60: not read further (by use): no calls */
static void ebi_38c60(GM_CTX) {
    R(3) = D_80358784;
}

/* 0x80B38C70: not read further (by use): no calls */
static void ebi_38c70(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B38C80: not read further (by use): no calls */
static void ebi_38c80(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B38C90: not read further (by use): no calls */
static void ebi_38c90(GM_CTX) {
    R(3) = D_80358204;
}

/* 0x80B38CA0: not read further (by use): no calls */
static void ebi_38ca0(GM_CTX) {
    R(3) = D_803581C4;
}

/* 0x80B38CB0: not read further (by use): no calls */
static void ebi_38cb0(GM_CTX) {
    R(3) = D_80358184;
}

/* 0x80B38CC0: not read further (by use): no calls */
static void ebi_38cc0(GM_CTX) {
    R(3) = D_80358144;
}

/* 0x80B38CD0: not read further (by use): no calls */
static void ebi_38cd0(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B38CE0: not read further (by use): no calls */
static void ebi_38ce0(GM_CTX) {
    R(3) = D_80358304;
}

/* 0x80B38CF0: not read further (by use): no calls */
static void ebi_38cf0(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B38D00: not read further (by use): no calls */
static void ebi_38d00(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B38FF0: the profile's build (EN_BOSS_KAMECK): new daEnBossKameck_c, its constructor inlined (the vtable 0x80B7CB2C) */
static void ebk_build(GM_CTX) {
    I2_FN(0x80B38FF0u);
    R(3) = 4664;
    BL(0x80B39004u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B39010u, hle_fn_4_1C650);
    }
}

/* 0x80B39020: not read further (by use): no calls */
static void ebk_39020(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39030: not read further (by use): no calls */
static void ebk_39030(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39040: not read further (by use): no calls */
static void ebk_39040(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39050: not read further (by use): no calls */
static void ebk_39050(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39060: not read further (by use): no calls */
static void ebk_39060(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39070: not read further (by use): no calls */
static void ebk_39070(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39080: not read further (by use): no calls */
static void ebk_39080(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B39090: not read further (by use): no calls */
static void ebk_39090(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B390A0: daEnBossKameck_c::daEnBossKameck_c (by use: the build's constructor, the vtable 0x80B7CB2C) */
static void ebk_ctor(GM_CTX) {
    I2_FN(0x80B390A0u);
    NV_R(30, R(3));
    BL(0x80B390BCu, hle_fn_800A88A0);
    R(3) = EBK_VTABLE;
    R(0) = 0;
    R(4) = EBK_MEMBER_VT_D170;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(30) + 4240;
    gm_set_u32(R(30) + 3700, R(0));
    gm_set_u32(R(30) + 3704, R(4));
    gm_set_u32(R(30) + 3708, R(30));
    BL(0x80B390E8u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(30) + 4304);
    R(3) = R(31);
    BL(0x80B390F4u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = EBK_M3D_BANM_VT_D2C0;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(30) + 4372;
    R(4) = D_80B215E0;
    R(5) = D_80B21620;
    R(6) = 276;
    R(7) = 1;
    BL(0x80B39120u, __construct_array_802DC9A0);
    R(4) = 0x80B70000u;
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(0, F_0_454C);
    STFS(R(30) + 4648, 1);
    STFS(R(30) + 4652, 2);
    STFS(R(30) + 4656, 0);
}

/* 0x80B39160: a member (vtable 0x80B7D170)'s destructor (this, flags; vtable 0x80B7D170) (by use) */
static void ebk_mvtD170_dtor(GM_CTX) {
    I2_FN(0x80B39160u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B39188u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B391A0: an m3d::banm_c member's destructor (this, flags; vtable 0x80B7D2C0) (by use) */
static void ebk_m3d_banm_dtor(GM_CTX) {
    I2_FN(0x80B391A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B391CCu, hle___dt__Q23m3d6fanm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B391DCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B39200: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540 (by use) */
static void ebk_createModel_9200(GM_CTX) {
    I2_FN(0x80B39200u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBK_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 312;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 332;
    R(3) = R(6) + 4;
    BL(0x80B3923Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 332;
    BL(0x80B3924Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 36;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B39270u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B39278u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 340;
    BL(0x80B39284u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 32;
    R(5) = sp + 28;
    gm_set_u32(sp + 32, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B392A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 348;
    BL(0x80B392B0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B392D4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B392ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B392FCu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 356;
    BL(0x80B39308u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 4240;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B3932Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 372;
    BL(0x80B39338u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 4304;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B39358u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B39380: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ActivePhysics_InitWithStruct, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, ebk_3a050; fields + 96, + 208, + 212, + 256, + 258, + 260, + 840, + 1940 */
static void ebk_39380(GM_CTX) {
    I2_FN(0x80B39380u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1540;
    NV_R(31, EBK_RO_4500);
    R(4) = R(30) + 3704;
    NV_R(27, EBK_PROFILE);
    BL(0x80B393B4u, hle_fn_8016A000);
    NV_R(29, 0x80B80000u);
    R(3) = R(30);
    LFS(0, F_0_9);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80B393D4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B393ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    NV_R(28, 0);
    R(0) = gm_u8(R(4) + R(0));
    NV_R(29, R(29) - 13792);
    LFS(0, R(31) + 80);
    R(7) = R(27) + 64;
    R(0) = (int8_t)R(0);
    st16(base, (R(30) + AC_ANGLE_X), R(28));
    R(3) = ((int32_t)R(0) * (int32_t)R(3));
    R(6) = R(27) + 96;
    st16(base, (R(30) + AC_ANGLE_Z), R(28));
    R(0) = R(27) + 152;
    R(4) = R(30);
    STFS(R(30) + AC_POS_Z, 0);
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    R(3) = R(30) + 328;
    R(5) = R(27) + 196;
    LFS(0, R(29) + 196);
    STFS(R(30) + 208, 0);
    LFS(0, R(29) + 200);
    STFS(R(30) + 212, 0);
    LFS(0, R(29) + 204);
    STFS(R(30) + 216, 0);
    gm_set_u32(R(30) + 1880, R(7));
    gm_set_u32(R(30) + 1884, R(6));
    gm_set_u32(R(30) + 1888, R(0));
    BL(0x80B39460u, hle_ActivePhysics_InitWithStruct);
    LFS(1, R(29) + 132);
    LFS(0, R(29) + 128);
    R(4) = R(30);
    STFS(R(30) + 356, 0);
    R(3) = R(30) + 492;
    R(5) = EBK_BSS_B6C0;
    R(6) = R(27) + 184;
    STFS(R(30) + 360, 1);
    R(7) = 0;
    LFS(1, R(29) + 140);
    LFS(0, R(29) + 136);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 1);
    BL(0x80B3949Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(0) = gm_u32(R(30) + 1940);
    R(5) = 0x809A0000u;
    LFS(2, R(31) + 84);
    R(4) = R(5) - 10616;
    LFS(3, R(30) + 212);
    R(0) = R(0) & 0xFFFFFFFCu;
    LFS(0, R(30) + 208);
    R(3) = 0x809A0000u;
    STFS(R(30) + 800, 0);
    NV_R(27, R(30));
    LFS(1, R(30) + 4648);
    NV_R(29, 0);
    STFS(R(30) + 804, 3);
    LFS(0, R(31) + 76);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 2);
    gm_set_u32(R(30) + 1940, R(0));
    gm_set_u8(R(30) + 4360, (uint8_t)R(28));
    gm_set_u8(R(30) + 877, (uint8_t)R(28));
    STFS(D_8099D688, 1);
    LFS(1, R(30) + 4652);
    STFS(R(4) + 4, 1);
    LFS(1, R(30) + 4656);
    STFS(R(4) + 8, 1);
    STFS(D_8099D69C, 0);
    for (;;) {
        R(4) = R(29) & 0xFFu;
        R(3) = 502;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B39518u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(27) + 3712, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 64);
        NV_R(27, R(27) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(30);
    BL(0x80B39534u, hle_fn_4_1D600);
    R(5) = 0;
    gm_set_u32(R(30) + 4224, R(3));
    R(0) = R(31) + 0;
    R(4) = EBK_BSS_B6D0;
    R(11) = sp + 32;
    st16(base, (R(30) + 4660), R(5));
    R(3) = 1;
    gm_set_u32(R(30) + 2800, R(0));
    gm_set_u32(R(30) + 3692, R(4));
    gm_set_u32(R(30) + 2768, R(5));
}

/* 0x80B39580: daEnBossKameck_c::preExecute (vtable 0x80B7CB2C + 0x24) */
static void ebk_preExecute(GM_CTX) {
    I2_FN(0x80B39580u);
    NV_R(31, R(3));
    BL(0x80B39598u, hle_fn_80098830);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) > 0) {
        R(4) = (int16_t)ld16(base, (R(31) + 1938));
        R(3) = R(31) + 1936;
        R(5) = 768;
        BL(0x80B395C8u, hle_SmoothRotation__FPsss);
    }
    R(3) = 1;
}

/* 0x80B395E0: daEnBossKameck_c::execute (vtable 0x80B7CB2C + 0x20) */
static void ebk_execute(GM_CTX) {
    I2_FN(0x80B395E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B39608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 4228);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 4228, R(0));
}

/* 0x80B39630: daEnBossKameck_c::postDraw (vtable 0x80B7CB2C + 0x34) */
static void ebk_postDraw(GM_CTX) {
    hle_afterDraw__13dStageActor_cFi(ctx, base); return;
}

/* 0x80B39640: probably the model's matrix (setDrawMatrix / calcWorld); calls SinFIdx__Q24nw4r4mathFf, fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916, + 3700 (by use) */
static void ebk_calcModel_9640(GM_CTX) {
    I2_FN(0x80B39640u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 32, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 34, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 36, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 4660));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80B70000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80B396A4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, sp + 44);
    R(4) = EBK_DATA_CA20;
    R(3) = sp + 40;
    LFS(2, R(4) + 248);
    R(4) = sp + 32;
    R(5) = 1;
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(sp + 44, 0);
    BL(0x80B396D0u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80B396E4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 34);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80B396F8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B3970Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B39720u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 124;
    BL(0x80B3972Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1540;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80B39738u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1540;
    R(4) = 0;
    BL(0x80B39744u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B39758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBK_SID_DISAPPEAR;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B39770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39794u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBK_SID_APPEAR;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B397ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_3 = 1;
    }
    if (!skip_3) {
        R(7) = gm_u32(R(31) + 3700);
        R(0) = 0;
        gm_set_u8(sp + 24, (uint8_t)R(0));
        R(5) = sp + 28;
        R(3) = R(31) + 1540;
        R(4) = 0;
        gm_set_u8(sp + 25, (uint8_t)R(0));
        R(6) = 0;
        gm_set_u8(sp + 26, (uint8_t)R(0));
        gm_set_u8(sp + 27, (uint8_t)R(7));
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 28, R(0));
        BL(0x80B397F0u, hle_fn_801689B0);
    }
    R(0) = gm_u8(R(31) + 4360);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 4240;
        R(4) = R(31) + 124;
        BL(0x80B39808u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 4240;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80B39814u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 4240;
        R(4) = 0;
        BL(0x80B39820u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80B39840: daEnBossKameck_c::draw (vtable 0x80B7CB2C + 0x2C) */
static void ebk_draw(GM_CTX) {
    hle_fn_800A8E10(ctx, base); return;
}

/* 0x80B39850: not read further (by use): no calls; fields + 1540, + 4240, + 4360 */
static void ebk_39850(GM_CTX) {
    I2_FN(0x80B39850u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B39878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 4360);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 4240);
        R(3) = R(31) + 4240;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B398B0: not read further (by use): no calls; fields + 96 */
static void ebk_398b0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DISAPPEAR_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B398D0: daEnBossKameck_c::deleteReady (vtable 0x80B7CB2C + 0x38) */
static void ebk_deleteReady(GM_CTX) {
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(D_8099D694, R(0));
}

/* 0x80B398E0: daEnBossKameck_c::doDelete (vtable 0x80B7CB2C + 0x14) */
static void ebk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B398F0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 0, + 172, + 176, + 180, + 1892 */
static void ebk_398f0(GM_CTX) {
    I2_FN(0x80B398F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_CA20;
    R(0) = gm_u8(R(4) + 20);
    R(4) = 0;
    R(5) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(5) | 0x10u;
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(3);
        R(6) = sp + 8;
        R(3) = 212;
        R(7) = 0;
        R(8) = 0;
        BL(0x80B3994Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        R(4) = R(3);
    }
    if (CMPS(R(4), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(4) + 0);
    }
}

/* 0x80B39980: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi; fields + 1892, + 1904 */
static void ebk_39980(GM_CTX) {
    I2_FN(0x80B39980u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B399A0u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1904);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            BL(0x80B399C4u, hle_search__7fBase_cFUi);
        }
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 180);
            R(4) = sp + 8;
            LFS(1, R(31) + 176);
            LFS(2, R(31) + 172);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 296);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B399F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B39A10: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebk_39a10(GM_CTX) {
    I2_FN(0x80B39A10u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B39A34u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B39A60: not read further (by use): no calls */
static void ebk_39a60(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    LFS(1, R(3) + 16);
}

/* 0x80B39A70: not read further (by use): no calls */
static void ebk_39a70(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    R(3) = (int16_t)ld16(base, (R(3) + 6));
}

/* 0x80B39A80: not read further (by use): no calls */
static void ebk_39a80(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    R(3) = (int16_t)ld16(base, (R(3) + 8));
}

/* 0x80B39A90: not read further (by use): no calls; fields + 1528 */
static void ebk_39a90(GM_CTX) {
    I2_FN(0x80B39A90u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B39AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBK_DATA_CA20;
        R(3) = (int16_t)ld16(base, (R(3) + 10));
    } else {
        R(3) = EBK_DATA_CA20;
        R(3) = (int16_t)ld16(base, (R(3) + 12));
    }
}

/* 0x80B39B30: not read further (by use): no calls */
static void ebk_39b30(GM_CTX) {
    R(4) = EBK_DATA_CA20;
    LFS(0, R(4) + 104);
    LFS(1, R(4) + 100);
    LFS(2, R(4) + 96);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B39B60: not read further (by use): no calls */
static void ebk_39b60(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    R(3) = (int16_t)ld16(base, (R(3) + 22));
}

/* 0x80B39B70: not read further (by use): no calls */
static void ebk_39b70(GM_CTX) {
    R(4) = EBK_DATA_CA20;
    LFS(2, R(4) + 32);
    LFS(1, R(4) + 28);
    LFS(0, R(4) + 24);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 2);
}

/* 0x80B39BA0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebk_setAnim_9ba0(GM_CTX) {
    I2_FN(0x80B39BA0u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C958;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B39BC4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B39BE0u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B39BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B39C10: not read further (by use): no calls; fields + 96 */
static void ebk_39c10(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_VANISH;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B39C30: not read further (by use): no calls; fields + 4648, + 4652 */
static void ebk_39c30(GM_CTX) {
    LFS(1, R(3) + 4648);
    R(5) = EBK_DATA_CA20;
    LFS(2, R(4) + 0);
    LFS(0, R(5) + 68);
    R(0) = 0;
    FS(0, F(1) + F(0));
    if (wm_fge(GM_PASS, 2, 0)) {
        LFS(0, R(5) + 76);
        FS(0, F(1) + F(0));
        if (wm_fle(GM_PASS, 2, 0)) {
            LFS(1, R(3) + 4652);
            LFS(0, R(5) + 72);
            LFS(2, R(4) + 4);
            FS(0, F(1) + F(0));
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(5) + 80);
                FS(0, F(1) + F(0));
                if (wm_fle(GM_PASS, 2, 0)) {
                    R(0) = 1;
                }
            }
        }
    }
    R(3) = R(0);
}

/* 0x80B39CB0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, Actor_GetVec3WithValuesAdded */
static void ebk_39cb0(GM_CTX) {
    I2_FN(0x80B39CB0u);
    gptr sp = gm_frame_sp;
    R(3) = EBK_DATA_CA20;
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(4) = 0;
    LFS(31, R(3) + 240);
    R(3) = R(29);
    BL(0x80B39CF4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        LFS(1, R(28) + 0);
        NV_R(31, 0);
        LFS(0, R(30) + 172);
        FS(0, F(1) - F(0));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80B39D28u, hle_Actor_GetVec3WithValuesAdded);
            LFS(1, R(28) + 4);
            LFS(0, sp + 12);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(31, 1);
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80B39D58u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
    R(3) = 1;
}

/* 0x80B39D90: not read further (by use): calls fn_2_10FFA0; fields + 3712 */
static void ebk_39d90(GM_CTX) {
    I2_FN(0x80B39D90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(6) = 0x80B70000u;
    R(5) = 0x80B70000u;
    { uint32_t ea_ = (R(6) + 17760); FU(30) = ld64(base, ea_); }
    NV_R(29, R(3));
    LFS(31, R(5) + 17756);
    NV_R(26, R(4));
    NV_R(27, 0);
    NV_R(30, 0x809A0000u);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(3) = gm_u32(R(29) + 3712);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) - 10512;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, gm_u32(R(29) + 3712));
            LFS(1, R(26) + 0);
            LFS(0, R(28) + 172);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(3) = R(28);
                BL(0x80B39E30u, hle_fn_2_10FFA0);
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFS(1, R(28) + 172);
                gm_set_u32(sp + 8, R(31));
                LFS(0, R(26) + 0);
                { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
                FS(2, F(2) - F(30));
                FS(2, F(31) * F(2));
                FS(1, F(1) + F(2));
                if (wm_fle(GM_PASS, 0, 1)) {
                    R(3) = 0;
                    R(11) = sp + 48;
                    return;
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 64) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1;
    R(11) = sp + 48;
}

/* 0x80B39EB0: not read further (by use): calls fn_2_10FFA0, fn_2_10FFD0; fields + 3712 */
static void ebk_39eb0(GM_CTX) {
    I2_FN(0x80B39EB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(6) = 0x80B70000u;
    R(7) = EBK_DATA_CA20;
    R(5) = 0x80B70000u;
    LFS(3, R(4) + 4);
    NV_R(29, R(3));
    LFS(1, R(7) + 256);
    NV_R(27, 0);
    LFS(0, R(7) + 264);
    NV_R(30, 0x809A0000u);
    FS(4, F(3) + F(1));
    LFS(2, R(4) + 0);
    FS(3, F(3) + F(0));
    LFS(1, R(7) + 252);
    LFS(0, R(7) + 260);
    NV_R(31, 0x43300000u);
    FS(1, F(2) + F(1));
    STFS(sp + 20, 4);
    FS(0, F(2) + F(0));
    { uint32_t ea_ = (R(6) + 17760); FU(30) = ld64(base, ea_); }
    STFS(sp + 16, 1);
    LFS(31, R(5) + 17756);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    for (;;) {
        R(3) = gm_u32(R(29) + 3712);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) - 10576;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B39F5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, gm_u32(R(29) + 3712));
            LFS(1, sp + 8);
            LFS(0, R(28) + 172);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(28);
                BL(0x80B39F88u, hle_fn_2_10FFA0);
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 28, R(0));
                LFS(1, R(28) + 172);
                gm_set_u32(sp + 24, R(31));
                LFS(0, sp + 16);
                { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
                FS(2, F(2) - F(30));
                FS(2, F(31) * F(2));
                FS(1, F(1) + F(2));
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    NV_R(28, gm_u32(R(29) + 3712));
                    R(3) = R(28);
                    BL(0x80B39FC0u, hle_fn_2_10FFD0);
                    R(0) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 28, R(0));
                    LFS(1, R(28) + 176);
                    gm_set_u32(sp + 24, R(31));
                    LFS(0, sp + 12);
                    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
                    FS(2, F(2) - F(30));
                    FS(2, F(31) * F(2));
                    FS(1, F(1) - F(2));
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 1)) {
                        R(3) = gm_u32(R(29) + 3712);
                        LFS(1, sp + 20);
                        LFS(0, R(3) + 176);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0;
                            R(11) = sp + 64;
                            return;
                        }
                    }
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 64) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80B3A050: not read further (by use): calls fn_800B2ED0 */
static void ebk_3a050(GM_CTX) {
    I2_FN(0x80B3A050u);
    R(3) = EBK_DATA_CA20;
    NV_R(31, gm_u32(R(3) + 112));
    R(3) = gm_u32(R(3) + 116);
    if (CMPS(R(3), R(31)) > 0) {
        R(0) = R(3) + 1;
        R(3) = R(0) - R(31);
        BL(0x80B3A084u, hle_fn_800B2ED0);
    } else {
        R(3) = 0;
    }
    R(3) = R(31) + R(3);
}

/* 0x80B3A0B0: not read further (by use): no calls */
static void ebk_3a0b0(GM_CTX) {
    R(3) = 0x80B80000u;
    LFS(1, F_0_9);
}

/* 0x80B3A0C0: not read further (by use): no calls */
static void ebk_3a0c0(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    R(3) = gm_u32(R(3) + 36);
}

/* 0x80B3A0D0: not read further (by use): no calls */
static void ebk_3a0d0(GM_CTX) {
    R(3) = EBK_DATA_CA20;
    R(3) = gm_u32(R(3) + 44);
}

/* 0x80B3A0E0: not read further (by use): no calls; fields + 1348, + 1528 */
static void ebk_3a0e0(GM_CTX) {
    I2_FN(0x80B3A0E0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1243;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3A12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A144u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1244;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3A168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B3A180: not read further (by use): calls removeFromList__13ActivePhysicsFv; fields + 1940 */
static void ebk_3a180(GM_CTX) {
    I2_FN(0x80B3A180u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80B3A19Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0xFFFFFFFEu;
    gm_set_u32(R(31) + 1940, R(0));
}

/* 0x80B3A1C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_1103F0, fn_2_1103E0; fields + 3712 */
static void ebk_3a1c0(GM_CTX) {
    I2_FN(0x80B3A1C0u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 30;
    BL(0x80B3A1ECu, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B3A1F8u, hle_fn_2_ABB10);
        FU(31) = FU(1);
    } else {
        R(3) = 0x80B70000u;
        LFS(31, F_0_454C);
    }
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 3712);
        BL(0x80B3A214u, hle_fn_2_1103F0);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (!CR_BIT(ctx, 0)) {
            FU(1) = FU(31);
        }
        R(3) = gm_u32(R(30) + 3712);
        BL(0x80B3A22Cu, hle_fn_2_1103E0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(31), 64) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80B3A260: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a260(GM_CTX) {
    return;
}

/* 0x80B3A270: not read further (by use): no calls; fields + 1940 */
static void ebk_3a270(GM_CTX) {
    R(4) = 0x809A0000u;
    R(0) = 1;
    gm_set_u32(D_8099D694, R(0));
    R(0) = gm_u32(R(3) + 1940);
    R(0) = R(0) & 0xFFFFFFFEu;
    gm_set_u32(R(3) + 1940, R(0));
}

/* 0x80B3A290: not read further (by use): no calls; fields + 96 */
static void ebk_3a290(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DEMOAWAKE_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3A2B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a2b0(GM_CTX) {
    return;
}

/* 0x80B3A2C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a2c0(GM_CTX) {
    return;
}

/* 0x80B3A2D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a2d0(GM_CTX) {
    return;
}

/* 0x80B3A2E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a2e0(GM_CTX) {
    return;
}

/* 0x80B3A2F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2764 (by use) */
static void ebk_setAnim_a2f0(GM_CTX) {
    I2_FN(0x80B3A2F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C964;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3A318u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B3A330u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_454C);
    R(4) = R(30) + 1604;
    BL(0x80B3A344u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 2764);
    R(3) = R(30) + 1604;
    BL(0x80B3A350u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 17740);
    R(3) = EBK_DATA_CA20;
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(30) + 3700, R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80B3A390: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv; fields + 96, + 1540 */
static void ebk_3a390(GM_CTX) {
    I2_FN(0x80B3A390u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3A3B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B3A3C0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 492;
        BL(0x80B3A3D0u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBK_SID_DISAPPEAR;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A3F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3A410: not read further (by use): no calls; fields + 256 */
static void ebk_3a410(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
}

/* 0x80B3A420: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 172, + 176, + 180, + 1348, + 2764, + 4372 (by use) */
static void ebk_setAnim_a420(GM_CTX) {
    I2_FN(0x80B3A420u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C974;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3A448u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B3A460u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_454C);
    R(4) = R(30) + 1604;
    BL(0x80B3A474u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 2764);
    R(3) = R(30) + 1604;
    BL(0x80B3A480u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = EBK_DATA_CA20;
    LFS(0, R(31) + 17740);
    R(0) = gm_u32(R(3) + 60);
    R(3) = R(30) + 4372;
    gm_set_u32(R(30) + 3700, R(0));
    R(4) = EBK_DATA_C980;
    LFS(1, R(30) + AC_POS_Z);
    R(6) = sp + 12;
    STFS(R(30) + AC_SPEED_X, 0);
    R(5) = 0;
    LFS(2, R(30) + AC_POS_Y);
    R(7) = 0;
    STFS(R(30) + AC_SPEED_Y, 0);
    R(8) = 0;
    LFS(3, R(30) + AC_POS_X);
    STFS(R(30) + AC_SPEED_Z, 0);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    R(12) = gm_u32(R(30) + 4372);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A4E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1422;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A500u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u32(R(30) + 4228, R(0));
}

/* 0x80B3A520: not read further (by use): calls checkFootEnm__5dBc_cFv, removeFromList__13ActivePhysicsFv, fn_80166110, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 172, + 176, + 180, + 288, + 1540, + 1700, + 3700 */
static void ebk_3a520(GM_CTX) {
    I2_FN(0x80B3A520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3A548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3700);
    R(4) = EBK_DATA_CA20;
    R(3) = gm_u32(R(4) + 52);
    R(4) = gm_u32(R(4) + 56);
    R(0) = R(0) - R(3);
    if (CMPS(R(0), R(4)) < 0) {
        R(0) = R(4);
    }
    gm_set_u32(R(31) + 3700, R(0));
    R(3) = R(31) + 492;
    BL(0x80B3A578u, hle_checkFootEnm__5dBc_cFv);
    R(4) = gm_u32(R(31) + 4228);
    R(3) = EBK_DATA_CA20;
    R(0) = gm_u32(R(3) + 88);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = R(31) + 328;
        BL(0x80B3A598u, hle_removeFromList__13ActivePhysicsFv);
        R(0) = gm_u32(R(31) + AC_PROPERTIES);
        R(0) = R(0) & 0xFFFFFFF7u;
        gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    }
    R(4) = gm_u32(R(31) + 4228);
    R(3) = EBK_DATA_CA20;
    R(0) = gm_u32(R(3) + 92);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = gm_u32(R(31) + 1700);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1344, R(0));
            R(3) = R(31) + 1660;
            R(4) = 0;
            BL(0x80B3A5E0u, fn_80166110);
        }
        R(3) = gm_u32(R(31) + 1700);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31) + 1660;
            R(4) = 1;
            BL(0x80B3A5FCu, fn_80166110);
        }
    }
    LFS(0, R(31) + AC_POS_Z);
    R(3) = R(31) + 4372;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 8;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 0;
    STFS(sp + 8, 2);
    R(6) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(31) + 4372);
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3A634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B3A63Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBK_SID_VANISH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3A660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B3A680: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3a680(GM_CTX) {
    return;
}

/* 0x80B3A690: not read further (by use): calls fn_800B2ED0, ebk_3a8a0, removeFromList__13ActivePhysicsFv; fields + 256, + 288, + 1940 */
static void ebk_3a690(GM_CTX) {
    I2_FN(0x80B3A690u);
    R(6) = 0;
    R(4) = EBK_DATA_CA20;
    R(11) = 0;
    NV_R(31, R(3));
    R(10) = R(31);
    R(0) = gm_u32(R(3) + 1940);
    st16(base, (R(3) + AC_ANGLE_X), R(6));
    R(5) = R(0) & 0xFFFFFFFEu;
    R(0) = 2;
    gm_set_u32(R(3) + 1940, R(5));
    R(4) = gm_u32(R(4) + 56);
    gm_set_u32(R(3) + 3700, R(4));
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(10) + 3968, R(11));
        R(9) = R(11) + 1;
        R(8) = R(11) + 2;
        R(7) = R(11) + 3;
        gm_set_u32(R(10) + 3972, R(9));
        R(6) = R(11) + 4;
        R(5) = R(11) + 5;
        R(4) = R(11) + 6;
        gm_set_u32(R(10) + 3976, R(8));
        R(0) = R(11) + 7;
        R(9) = R(11) + 9;
        R(8) = R(11) + 10;
        gm_set_u32(R(10) + 3980, R(7));
        R(7) = R(11) + 11;
        gm_set_u32(R(10) + 3984, R(6));
        R(6) = R(11) + 12;
        gm_set_u32(R(10) + 3988, R(5));
        R(5) = R(11) + 13;
        gm_set_u32(R(10) + 3992, R(4));
        R(4) = R(11) + 14;
        gm_set_u32(R(10) + 3996, R(0));
        R(0) = R(11) + 15;
        R(11) = R(11) + 8;
        gm_set_u32(R(10) + 4000, R(11));
        gm_set_u32(R(10) + 4004, R(9));
        R(9) = R(11) + 9;
        gm_set_u32(R(10) + 4008, R(8));
        R(8) = R(11) + 10;
        gm_set_u32(R(10) + 4012, R(7));
        R(7) = R(11) + 11;
        gm_set_u32(R(10) + 4016, R(6));
        R(6) = R(11) + 12;
        gm_set_u32(R(10) + 4020, R(5));
        R(5) = R(11) + 13;
        gm_set_u32(R(10) + 4024, R(4));
        R(4) = R(11) + 14;
        gm_set_u32(R(10) + 4028, R(0));
        R(0) = R(11) + 15;
        R(11) = R(11) + 8;
        gm_set_u32(R(10) + 4032, R(11));
        gm_set_u32(R(10) + 4036, R(9));
        R(9) = R(11) + 9;
        gm_set_u32(R(10) + 4040, R(8));
        R(8) = R(11) + 10;
        gm_set_u32(R(10) + 4044, R(7));
        R(7) = R(11) + 11;
        gm_set_u32(R(10) + 4048, R(6));
        R(6) = R(11) + 12;
        gm_set_u32(R(10) + 4052, R(5));
        R(5) = R(11) + 13;
        gm_set_u32(R(10) + 4056, R(4));
        R(4) = R(11) + 14;
        gm_set_u32(R(10) + 4060, R(0));
        R(0) = R(11) + 15;
        R(11) = R(11) + 8;
        gm_set_u32(R(10) + 4064, R(11));
        R(11) = R(11) + 8;
        gm_set_u32(R(10) + 4068, R(9));
        gm_set_u32(R(10) + 4072, R(8));
        gm_set_u32(R(10) + 4076, R(7));
        gm_set_u32(R(10) + 4080, R(6));
        gm_set_u32(R(10) + 4084, R(5));
        gm_set_u32(R(10) + 4088, R(4));
        gm_set_u32(R(10) + 4092, R(0));
        R(10) = R(10) + 128;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    NV_R(30, R(3) + 3968);
    NV_R(29, 0);
    for (;;) {
        R(3) = 64;
        BL(0x80B3A7F8u, hle_fn_800B2ED0);
        R(0) = R(3);
        R(3) = R(30);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(31) + R(0);
        R(4) = R(4) + 3968;
        BL(0x80B3A810u, hle_fn_4_1DE50);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 64) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31) + 328;
    BL(0x80B3A828u, hle_removeFromList__13ActivePhysicsFv);
    R(4) = gm_u32(R(31) + AC_PROPERTIES);
    R(0) = -1;
    gm_set_u32(R(31) + 4228, R(0));
    R(0) = R(4) & 0xFFFFFFF7u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    R(3) = EBK_DATA_CA20;
    NV_R(29, gm_u32(R(3) + 120));
    R(0) = gm_u32(R(3) + 124);
    if (CMPS(R(0), R(29)) > 0) {
        R(3) = R(0) - R(29);
        BL(0x80B3A85Cu, hle_fn_800B2ED0);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + R(3);
    gm_set_u32(R(31) + 4232, R(4));
    R(3) = EBK_DATA_CA20;
    R(0) = gm_u32(R(3) + 208);
    R(0) = R(4) + R(0);
    gm_set_u32(R(31) + 4236, R(0));
}

/* 0x80B3A8A0: not read further (by use): no calls; fields + 0 */
static void ebk_3a8a0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x80B3A8C0: not read further (by use): calls fn_2_10FFA0, fn_800B2ED0, getPlayer__9daPyMng_cFi, ebk_39c30, ebk_39cb0, ebk_39d90 ..; fields + 96, + 4224, + 4228, + 4232, + 4236 */
static void ebk_3a8c0(GM_CTX) {
    I2_FN(0x80B3A8C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = gm_u32(R(3) + 4228);
    NV_R(22, R(3));
    R(0) = gm_u32(R(3) + 4232);
    if (CMPS(R(4), R(0)) >= 0) {
        R(4) = 0x80B70000u;
        R(3) = 0x80B70000u;
        { uint32_t ea_ = (R(4) + 17760); FU(30) = ld64(base, ea_); }
        NV_R(25, R(22));
        LFS(31, R(3) + 17756);
        NV_R(31, sp + 40);
        NV_R(23, 0);
        NV_R(30, 0x80B80000u);
        NV_R(26, 0x809A0000u);
        NV_R(27, 0x809A0000u);
        NV_R(28, 0x43300000u);
        NV_R(29, 0);
        NV_R(21, 3);
        for (;;) {
            R(0) = gm_u32(R(25) + 3968);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(24, R(22) + R(0));
            R(3) = gm_u32(R(24) + 3712);
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B3A94Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(26) - 10384;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B3A960u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            int skip_4 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(24) + 3712);
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3A984u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(27) - 10512;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3A998u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(24) + 3712);
                    BL(0x80B3A9B0u, hle_fn_2_10FFA0);
                    R(3) = R(3) - 1;
                    BL(0x80B3A9B8u, hle_fn_800B2ED0);
                    R(0) = R(3) + 1;
                    R(3) = gm_u32(R(24) + 3712);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 60, R(0));
                    LFS(0, R(3) + 172);
                    NV_R(24, 0);
                    gm_set_u32(sp + 56, R(28));
                    LFS(2, R(3) + 176);
                    { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
                    STFS(sp + 36, 2);
                    FS(1, F(1) - F(30));
                    gm_set_u32(sp + 40, R(29));
                    FS(1, F(31) * F(1));
                    gm_set_u32(sp + 44, R(29));
                    gm_set_u32(sp + 48, R(29));
                    FS(0, F(1) + F(0));
                    STFS(sp + 32, 0);
                    for (;;) {
                        R(3) = R(24);
                        BL(0x80B3AA04u, hle_getPlayer__9daPyMng_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            LFS(3, sp + 36);
                            R(4) = R(30) - 13792;
                            LFS(2, R(3) + 176);
                            R(5) = 0;
                            LFS(1, sp + 32);
                            LFS(0, R(3) + 172);
                            FS(2, F(3) - F(2));
                            FS(0, F(1) - F(0));
                            STFS(sp + 28, 2);
                            STFS(sp + 24, 0);
                            F(1) = frsp(F(0));
                            ctx->ctr = R(21);
                            F(0) = frsp(F(2));
                            for (;;) {
                                LFS(3, R(4) + 144);
                                LFS(2, R(4) + 148);
                                cr_fcmp(ctx, 0, F(3), F(1));
                                LFS(4, R(4) + 172);
                                LFS(5, R(4) + 168);
                                STFS(sp + 16, 3);
                                STFS(sp + 20, 2);
                                STFS(sp + 8, 5);
                                STFS(sp + 12, 4);
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    if (wm_fle(GM_PASS, 1, 5)) {
                                        if (wm_fle(GM_PASS, 2, 0)) {
                                            if (wm_fle(GM_PASS, 0, 4)) {
                                                R(5) = R(5) + 1;
                                            }
                                        }
                                    }
                                }
                                R(4) = R(4) + 8;
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 3);
                            R(0) = 3;
                            if (!CR_BIT(ctx, 1)) {
                                R(0) = R(5);
                            }
                            if (CMPS(R(0), 1) >= 0) {
                                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                R(4) = R(31) + R(0);
                                R(3) = gm_u32(R(4) - 4);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(4) - 4, R(0));
                            }
                        }
                        NV_R(24, R(24) + 1);
                        if (CMPS(R(24), 4) >= 0) break;
                        GM_LOOP();
                    }
                    R(0) = gm_u32(sp + 48);
                    if (CMPS(R(0), 0) <= 0) {
                        R(3) = gm_u32(R(22) + 4236);
                        R(4) = gm_u32(R(22) + 4228);
                        if (CMPS(R(4), R(3)) < 0) {
                            R(0) = gm_u32(sp + 44);
                            if (CMPS(R(0), 0) > 0) {
                                skip_4 = 1;
                            }
                        }
                        if (!skip_4) {
                            if (CMPS(R(4), R(3)) < 0) {
                                R(0) = gm_u32(R(22) + 4224);
                                if (CMPS(R(0), 0) <= 0) {
                                    R(0) = gm_u32(sp + 40);
                                    if (CMPS(R(0), 0) > 0) {
                                        skip_4 = 1;
                                    }
                                }
                            }
                            if (!skip_4) {
                                R(3) = R(22);
                                R(4) = sp + 32;
                                BL(0x80B3AB28u, hle_fn_4_1D1E0);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = R(22);
                                    R(4) = sp + 32;
                                    R(5) = 133;
                                    BL(0x80B3AB40u, hle_fn_4_1D260);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(3) = R(22);
                                        R(4) = sp + 32;
                                        R(5) = 81;
                                        BL(0x80B3AB58u, hle_fn_4_1D260);
                                        if (CMPS(R(3), 0) != 0) {
                                            R(3) = R(22);
                                            R(4) = sp + 32;
                                            BL(0x80B3AB6Cu, hle_fn_4_1D340);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(3) = R(22);
                                                R(4) = sp + 32;
                                                BL(0x80B3AB80u, hle_fn_4_1D460);
                                                if (CMPS(R(3), 0) != 0) {
                                                    LFS(0, sp + 32);
                                                    STFS(R(22) + AC_POS_X, 0);
                                                    R(3) = R(22);
                                                    R(4) = EBK_SID_APPEAR;
                                                    LFS(0, sp + 36);
                                                    STFS(R(22) + AC_POS_Y, 0);
                                                    R(12) = gm_u32(R(22) + FB_VTABLE);
                                                    R(12) = gm_u32(R(12) + 212);
                                                    ctx->ctr = R(12);
                                                    { ctx->lr = 0x80B3ABB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            NV_R(23, R(23) + 1);
            NV_R(25, R(25) + 4);
            if (CMPS(R(23), 64) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 112;
}

/* 0x80B3ABF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3abf0(GM_CTX) {
    return;
}

/* 0x80B3AC00: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_80166110; fields + 96, + 172, + 176, + 180, + 258, + 288, + 840, + 1348 (by use) */
static void ebk_setAnim_ac00(GM_CTX) {
    I2_FN(0x80B3AC00u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C98C;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3AC24u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B3AC3Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0_454C);
    R(4) = R(31) + 1604;
    BL(0x80B3AC50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_4568);
    BL(0x80B3AC60u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B3AC6Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3AC84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    R(4) = gm_u8(R(4) + R(0));
    R(6) = EBK_DATA_CA20;
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(5) = 0;
    R(7) = (int8_t)R(4);
    R(4) = gm_u32(R(31) + 1700);
    R(3) = ((int32_t)R(7) * (int32_t)R(3));
    R(0) = R(0) | 0x8u;
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    R(3) = gm_u32(R(6) + 56);
    gm_set_u32(R(31) + 3700, R(3));
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    gm_set_u32(R(31) + 896, R(5));
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(31) + 1344, R(5));
        R(3) = R(31) + 1660;
        R(4) = 0;
        BL(0x80B3ACE4u, fn_80166110);
    }
    R(3) = gm_u32(R(31) + 1700);
    R(0) = gm_u32(R(3) + 60);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1660;
        R(4) = 1;
        BL(0x80B3AD00u, fn_80166110);
    }
    LFS(0, R(31) + AC_POS_Z);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 4372;
    LFS(2, R(31) + AC_POS_X);
    R(4) = EBK_DATA_C980;
    STFS(sp + 12, 2);
    R(6) = sp + 12;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    R(8) = 0;
    STFS(sp + 20, 0);
    R(12) = gm_u32(R(31) + 4372);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3AD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1423;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3AD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(31) + 1940, R(0));
}

/* 0x80B3AD80: not read further (by use): calls checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, ebk_39cb0, ebk_39d90, ebk_3a050; fields + 96, + 172, + 176, + 180, + 1540, + 3700, + 4224, + 4372 */
static void ebk_3ad80(GM_CTX) {
    I2_FN(0x80B3AD80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3ADA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 3700);
    R(4) = EBK_DATA_CA20;
    R(0) = gm_u32(R(4) + 48);
    R(4) = gm_u32(R(4) + 60);
    R(0) = R(3) + R(0);
    if (CMPS(R(0), R(4)) > 0) {
        R(0) = R(4);
    }
    gm_set_u32(R(31) + 3700, R(0));
    R(3) = R(31) + 492;
    BL(0x80B3ADD8u, hle_checkFootEnm__5dBc_cFv);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = R(31) + 4372;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 16;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 0;
    STFS(sp + 16, 2);
    R(6) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(31) + 4372);
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3AE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B3AE18u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(0) = gm_u32(R(31) + 4224);
    if (CMPS(R(0), 0) <= 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        R(5) = 133;
        BL(0x80B3AE4Cu, hle_fn_4_1D260);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = sp + 8;
            R(5) = 81;
            BL(0x80B3AE64u, hle_fn_4_1D260);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = sp + 8;
                BL(0x80B3AE78u, hle_fn_4_1D340);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x80B3AEB4u, hle_fn_4_1D600);
                    gm_set_u32(R(31) + 4224, R(3));
                    R(3) = R(31);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 1200);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B3AECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EBK_SID_ATTACKSEARCH;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B3AEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    }
    R(5) = gm_u32(R(31) + 4224);
    R(3) = R(31);
    R(0) = R(5) - 1;
    gm_set_u32(R(31) + 4224, R(0));
    R(4) = EBK_SID_DISAPPEAR;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3AEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3AF00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3af00(GM_CTX) {
    return;
}

/* 0x80B3AF10: not read further (by use): calls fn_800AC470, ActivePhysics_AddToList */
static void ebk_3af10(GM_CTX) {
    I2_FN(0x80B3AF10u);
    NV_R(31, R(3));
    BL(0x80B3AF28u, hle_fn_800AC470);
    R(3) = R(31) + 328;
    R(4) = EBK_DATA_CA20;
    R(0) = gm_u32(R(4) + 60);
    gm_set_u32(R(31) + 3700, R(0));
    BL(0x80B3AF40u, hle_ActivePhysics_AddToList);
}

/* 0x80B3AF60: not read further (by use): calls checkFoot__5dBc_cFv, ebk_39cb0, ebk_39d90, fn_800AC560, search__7fBase_cFUi, Delete__7fBase_cFv; fields + 96, + 172, + 176, + 1904 */
static void ebk_3af60(GM_CTX) {
    I2_FN(0x80B3AF60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x80B3AF8Cu, hle_checkFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        R(5) = 81;
        BL(0x80B3AFA4u, hle_fn_4_1D260);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x80B3AFB8u, hle_fn_4_1D340);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x80B3B008u, hle_fn_800AC560);
                return;
            }
        }
    }
    R(3) = gm_u32(R(31) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B3AFD8u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B3AFE4u, hle_Delete__7fBase_cFv);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBK_SID_DISAPPEAR;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B000u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B3B008u, hle_fn_800AC560);
}

/* 0x80B3B020: a tail call to fn_800AC550 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b020(GM_CTX) {
    hle_fn_800AC550(ctx, base); return;
}

/* 0x80B3B030: a tail call to fn_800AC7A0 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b030(GM_CTX) {
    hle_fn_800AC7A0(ctx, base); return;
}

/* 0x80B3B040: not read further (by use): calls checkFoot__5dBc_cFv, ebk_39cb0, ebk_39d90, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv ..; fields + 96, + 172, + 176, + 840, + 864, + 1540, + 1880, + 1904 */
static void ebk_3b040(GM_CTX) {
    I2_FN(0x80B3B040u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x80B3B078u, hle_checkFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = 81;
        BL(0x80B3B090u, hle_fn_4_1D260);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x80B3B0A4u, hle_fn_4_1D340);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 1540);
                R(3) = R(30) + 1540;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B104u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(30);
                BL(0x80B3B10Cu, hle_HandleYSpeed);
                R(3) = R(30);
                BL(0x80B3B114u, hle_doSpriteMovement);
                R(3) = R(30) + 492;
                BL(0x80B3B11Cu, hle_checkFootEnm__5dBc_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x80B70000u;
                    LFS(0, F_0_454C);
                    STFS(R(30) + AC_SPEED_Y, 0);
                }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1300);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B144u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = 0x80B70000u;
                R(3) = R(30) + 1604;
                LFS(0, F_10_456C);
                FS(31, F(1) - F(0));
                BL(0x80B3B158u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                if (wm_fle(GM_PASS, 1, 31)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 1400);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B3B178u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(3) = gm_u32(R(30) + 1904);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(31, 0);
                } else {
                    BL(0x80B3B190u, hle_search__7fBase_cFUi);
                    NV_R(31, R(3));
                }
                if (CMPS(R(31), 0) == 0) {
                    R(0) = 2;
                    gm_set_u32(R(30) + 864, R(0));
                }
                R(0) = gm_u32(R(30) + 864);
                if (CMPS(R(0), 1) != 0) {
                    if (CMPS(R(0), 2) == 0) {
                        R(3) = R(30) + 1604;
                        BL(0x80B3B25Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = gm_u32(R(30) + 1944);
                            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                            CR0(ctx, R(0));
                            gm_set_u32(R(30) + 1944, R(0));
                            if (CR_BIT(ctx, 1)) {
                                R(12) = gm_u32(R(30) + FB_VTABLE);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 212);
                                R(4) = D_803582C4;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80B3B290u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            } else {
                                R(12) = gm_u32(R(30) + FB_VTABLE);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 212);
                                R(4) = D_80358384;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80B3B2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                        return;
                    }
                    return;
                }
                R(3) = R(30);
                R(4) = R(31);
                BL(0x80B3B1C8u, hle_fn_800AA6A0);
                R(3) = R(30);
                BL(0x80B3B1D0u, hle_fn_800AB700);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
                R(0) = gm_u8(R(30) + 840);
                R(3) = R(30);
                gm_set_u8(R(31) + 840, (uint8_t)R(0));
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 1260);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B1F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1256);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B208u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1420);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B21Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u32(R(30) + 1904, R(0));
                R(3) = gm_u32(R(30) + 1880);
                R(0) = gm_u32(R(3) + 16);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = 0x80B70000u;
                    R(3) = R(30) + 1660;
                    LFS(1, F_0_454C);
                    R(4) = 1;
                    BL(0x80B3B248u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                }
                R(0) = 2;
                gm_set_u32(R(30) + 864, R(0));
                return;
            }
        }
    }
    R(3) = gm_u32(R(30) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B3B0C4u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B3B0D0u, hle_Delete__7fBase_cFv);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBK_SID_DISAPPEAR;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3B2D0: not read further (by use): no calls */
static void ebk_3b2d0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1420;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B2F0: a tail call to fn_800AC840 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b2f0(GM_CTX) {
    hle_fn_800AC840(ctx, base); return;
}

/* 0x80B3B300: a tail call to fn_800ACA40 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b300(GM_CTX) {
    hle_fn_800ACA40(ctx, base); return;
}

/* 0x80B3B310: not read further (by use): calls checkFoot__5dBc_cFv, ebk_39cb0, ebk_39d90, fn_800ACB00; fields + 96, + 172, + 176 */
static void ebk_3b310(GM_CTX) {
    I2_FN(0x80B3B310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x80B3B33Cu, hle_checkFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        R(5) = 81;
        BL(0x80B3B354u, hle_fn_4_1D260);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x80B3B368u, hle_fn_4_1D340);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x80B3B394u, hle_fn_800ACB00);
                return;
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBK_SID_DISAPPEAR;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B38Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B3B394u, hle_fn_800ACB00);
}

/* 0x80B3B3B0: a tail call to fn_800ACAF0 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b3b0(GM_CTX) {
    hle_fn_800ACAF0(ctx, base); return;
}

/* 0x80B3B3C0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii, setFrameForEntry__Q23m3d8anmClrFfi, fn_800ACC20; fields + 1540 (by use) */
static void ebk_setAnim_b3c0(GM_CTX) {
    I2_FN(0x80B3B3C0u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C958;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3B3E4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B3B400u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1660;
    LFS(1, F_0_454C);
    R(4) = 0;
    BL(0x80B3B42Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(31);
    BL(0x80B3B434u, hle_fn_800ACC20);
}

/* 0x80B3B450: not read further (by use): calls checkFootEnm__5dBc_cFv; fields + 96, + 220, + 224, + 228, + 864, + 916, + 1280, + 1540 */
static void ebk_3b450(GM_CTX) {
    I2_FN(0x80B3B450u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3B478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B3B480u, hle_checkFootEnm__5dBc_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1208);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B494u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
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
                R(4) = EBK_SID_DISAPPEAR;
                STFS(R(31) + AC_SCALE_Z, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B5E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B5F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    LFS(3, R(31) + 2732);
    R(3) = R(31);
    LFS(2, R(31) + 2728);
    LFS(0, R(31) + 2724);
    FS(3, F(1) - F(3));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FS(2, F(1) - F(2));
    FS(0, F(1) - F(0));
    STFS(sp + 28, 3);
    R(12) = gm_u32(R(12) + 1224);
    STFS(sp + 20, 0);
    STFS(sp + 24, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B4F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) <= 0) {
        LFS(2, sp + 20);
        LFS(1, sp + 24);
        LFS(0, sp + 28);
        STFS(R(31) + 2736, 2);
        STFS(R(31) + 2740, 1);
        STFS(R(31) + 2744, 0);
    } else {
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 36, R(3));
        R(4) = 0x80B70000u;
        { uint32_t ea_ = (R(4) + 17760); FU(1) = ld64(base, ea_); }
        R(3) = 0x80B70000u;
        gm_set_u32(sp + 32, R(0));
        LFS(3, F_1_4568);
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        LFS(2, sp + 28);
        FS(4, F(0) - F(1));
        LFS(1, sp + 24);
        LFS(0, sp + 20);
        FS(3, F(3) / F(4));
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        FS(0, F(0) * F(3));
        STFS(sp + 16, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(R(31) + 2736, 0);
        STFS(R(31) + 2740, 1);
        STFS(R(31) + 2744, 2);
    }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B3B610: a tail call to fn_800ACD60 (no StateID or vtable here refers to it) (by use) */
static void ebk_thunk_3b610(GM_CTX) {
    hle_fn_800ACD60(ctx, base); return;
}

/* 0x80B3B620: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b620(GM_CTX) {
    return;
}

/* 0x80B3B630: not read further (by use): no calls; fields + 96 */
static void ebk_3b630(GM_CTX) {
    I2_FN(0x80B3B630u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1340);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B654u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBK_SID_FUMIHIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B670u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3B690: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b690(GM_CTX) {
    return;
}

/* 0x80B3B6A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b6a0(GM_CTX) {
    return;
}

/* 0x80B3B6B0: not read further (by use): no calls; fields + 96 */
static void ebk_3b6b0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_FUMIHIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B6D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b6d0(GM_CTX) {
    return;
}

/* 0x80B3B6E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b6e0(GM_CTX) {
    return;
}

/* 0x80B3B6F0: not read further (by use): no calls; fields + 96 */
static void ebk_3b6f0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_FUMIHIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B710: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b710(GM_CTX) {
    return;
}

/* 0x80B3B720: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b720(GM_CTX) {
    return;
}

/* 0x80B3B730: not read further (by use): no calls; fields + 96 */
static void ebk_3b730(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DIEFUMI_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B750: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b750(GM_CTX) {
    return;
}

/* 0x80B3B760: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b760(GM_CTX) {
    return;
}

/* 0x80B3B770: not read further (by use): no calls; fields + 96 */
static void ebk_3b770(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DIEFUMI_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B790: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b790(GM_CTX) {
    return;
}

/* 0x80B3B7A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b7a0(GM_CTX) {
    return;
}

/* 0x80B3B7B0: not read further (by use): no calls; fields + 96 */
static void ebk_3b7b0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DIEFUMI_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3B7D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b7d0(GM_CTX) {
    return;
}

/* 0x80B3B7E0: not read further (by use): calls ebk_setAnim_b3c0 */
static void ebk_3b7e0(GM_CTX) {
    I2_FN(0x80B3B7E0u);
    BL(0x80B3B7F0u, hle_fn_4_1E970);
    R(3) = 0x809A0000u;
    R(0) = 3;
    gm_set_u32(D_8099D694, R(0));
}

/* 0x80B3B810: not read further (by use): calls checkFootEnm__5dBc_cFv; fields + 96, + 220, + 224, + 228, + 864, + 916, + 1280, + 1540 */
static void ebk_3b810(GM_CTX) {
    I2_FN(0x80B3B810u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3B838u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B3B840u, hle_checkFootEnm__5dBc_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1208);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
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
                R(4) = EBK_SID_DEMOFALL_ED;
                STFS(R(31) + AC_SCALE_Z, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B9A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3B9B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    LFS(3, R(31) + 2732);
    R(3) = R(31);
    LFS(2, R(31) + 2728);
    LFS(0, R(31) + 2724);
    FS(3, F(1) - F(3));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FS(2, F(1) - F(2));
    FS(0, F(1) - F(0));
    STFS(sp + 28, 3);
    R(12) = gm_u32(R(12) + 1224);
    STFS(sp + 20, 0);
    STFS(sp + 24, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3B8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) <= 0) {
        LFS(2, sp + 20);
        LFS(1, sp + 24);
        LFS(0, sp + 28);
        STFS(R(31) + 2736, 2);
        STFS(R(31) + 2740, 1);
        STFS(R(31) + 2744, 0);
    } else {
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 36, R(3));
        R(4) = 0x80B70000u;
        { uint32_t ea_ = (R(4) + 17760); FU(1) = ld64(base, ea_); }
        R(3) = 0x80B70000u;
        gm_set_u32(sp + 32, R(0));
        LFS(3, F_1_4568);
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        LFS(2, sp + 28);
        FS(4, F(0) - F(1));
        LFS(1, sp + 24);
        LFS(0, sp + 20);
        FS(3, F(3) / F(4));
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        FS(0, F(0) * F(3));
        STFS(sp + 16, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(R(31) + 2736, 0);
        STFS(R(31) + 2740, 1);
        STFS(R(31) + 2744, 2);
    }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B3B9D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b9d0(GM_CTX) {
    return;
}

/* 0x80B3B9E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3b9e0(GM_CTX) {
    return;
}

/* 0x80B3B9F0: not read further (by use): no calls; fields + 96 */
static void ebk_3b9f0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DEMOFALL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3BA10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3ba10(GM_CTX) {
    return;
}

/* 0x80B3BA20: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3ba20(GM_CTX) {
    return;
}

/* 0x80B3BA30: not read further (by use): no calls; fields + 96 */
static void ebk_3ba30(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBK_SID_DEMOFALL_ED;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3BA50: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3ba50(GM_CTX) {
    return;
}

/* 0x80B3BA60: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, querySomething__Q23m3d6fanm_cFv; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1348, + 4660 (by use) */
static void ebk_effect_ba60(GM_CTX) {
    I2_FN(0x80B3BA60u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C994;
    NV_R(30, EBK_RO_4500);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3BA94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1540;
    LFS(1, R(30) + 76);
    R(4) = R(29) + 1604;
    LFS(2, R(30) + 104);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B3BAB4u, hle_fn_800E7970);
    NV_R(31, 0);
    st16(base, (R(29) + AC_ANGLE_X), R(31));
    R(8) = 0x80430000u;
    st16(base, (R(29) + AC_ANGLE_Y), R(31));
    R(0) = 1;
    R(3) = EBK_DATA_C9A4;
    R(5) = sp + 12;
    st16(base, (R(29) + AC_ANGLE_Z), R(31));
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = gm_u32(R(8) - 25280);
    R(8) = gm_u32(R(8) + 24);
    gm_set_u32(R(8) + 980, R(0));
    LFS(0, R(29) + AC_POS_Z);
    LFS(1, R(29) + AC_POS_Y);
    LFS(2, R(29) + AC_POS_X);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80B3BB0Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    st16(base, (R(29) + 4660), R(31));
    R(3) = R(29) + 1604;
    LFS(1, R(30) + 112);
    BL(0x80B3BB1Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1432;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3BB40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B3BB70: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, checkFoot__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 864, + 1280, + 1348, + 1540, + 4660 */
static void ebk_3bb70(GM_CTX) {
    I2_FN(0x80B3BB70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3BB98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_100);
    BL(0x80B3BBA8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1432;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3BBCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 492;
            BL(0x80B3BC10u, hle_checkFoot__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(4) = (int16_t)ld16(base, (R(31) + 4660));
                R(3) = EBK_DATA_CA20;
                R(0) = (int16_t)ld16(base, (R(3) + 244));
                R(0) = R(4) + R(0);
                st16(base, (R(31) + 4660), R(0));
            }
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                R(0) = gm_u32(R(3) + 992);
                R(0) = R(0) | 0x1u;
                gm_set_u32(R(3) + 992, R(0));
            }
            return;
        }
        return;
    }
    R(3) = R(31) + 1604;
    BL(0x80B3BBECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = 20;
    R(0) = 2;
    st16(base, (R(31) + 1280), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B3BC70: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3bc70(GM_CTX) {
    return;
}

/* 0x80B3BC80: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 288, + 900, + 1940 */
static void ebk_3bc80(GM_CTX) {
    I2_FN(0x80B3BC80u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C9B8;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3BCA4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, F_0_454C);
    R(4) = R(31) + 1604;
    LFS(2, F_1_4568);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B3BCCCu, hle_fn_800E7970);
    R(4) = gm_u32(R(31) + AC_PROPERTIES);
    R(3) = gm_u32(R(31) + 900);
    R(0) = gm_u32(R(31) + 1940);
    R(4) = R(4) | 0x8u;
    R(3) = R(3) | 0x3u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(4));
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(31) + 900, R(3));
    gm_set_u32(R(31) + 1940, R(0));
}

/* 0x80B3BD10: not read further (by use): calls checkFoot__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540, + 4660 */
static void ebk_3bd10(GM_CTX) {
    I2_FN(0x80B3BD10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3BD38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B3BD40u, hle_checkFoot__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(4) = (int16_t)ld16(base, (R(31) + 4660));
        R(3) = EBK_DATA_CA20;
        R(0) = (int16_t)ld16(base, (R(3) + 244));
        R(0) = R(4) + R(0);
        st16(base, (R(31) + 4660), R(0));
    }
    R(3) = R(31) + 1604;
    BL(0x80B3BD68u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBK_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3BD8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B3BDA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3bda0(GM_CTX) {
    return;
}

/* 0x80B3BDB0: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, Actor_GetVec3WithValuesAdded, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 256, + 258, + 260, + 1280, + 1348, + 4660 (by use) */
static void ebk_effect_bdb0(GM_CTX) {
    I2_FN(0x80B3BDB0u);
    gptr sp = gm_frame_sp;
    NV_R(30, EBK_PROFILE);
    NV_R(29, EBK_RO_4500);
    R(4) = R(30) + 504;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3BDECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1540;
    LFS(1, R(29) + 76);
    R(4) = R(28) + 1604;
    LFS(2, R(29) + 104);
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B3BE0Cu, hle_fn_800E7970);
    R(3) = R(28) + 1536;
    R(4) = R(30) + 520;
    BL(0x80B3BE18u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 4240;
    LFS(1, R(29) + 76);
    R(4) = R(28) + 4304;
    LFS(2, R(29) + 104);
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B3BE38u, hle_fn_800E7970);
    LFS(0, R(29) + 116);
    R(5) = 0;
    STFS(R(28) + AC_POS_Z, 0);
    NV_R(31, EBK_DATA_CA20);
    R(0) = 1;
    st16(base, (R(28) + 4660), R(5));
    R(4) = R(28);
    R(3) = sp + 28;
    R(6) = (int16_t)ld16(base, (R(31) + 216));
    st16(base, (R(28) + AC_ANGLE_Y), R(6));
    st16(base, (R(28) + AC_ANGLE_X), R(5));
    st16(base, (R(28) + AC_ANGLE_Z), R(5));
    gm_set_u8(R(28) + 4360, (uint8_t)R(0));
    BL(0x80B3BE74u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(28);
    R(3) = sp + 16;
    BL(0x80B3BE80u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, sp + 20);
    R(3) = R(30) + 536;
    LFS(1, sp + 28);
    R(5) = sp + 40;
    LFS(0, R(29) + 120);
    R(4) = 0;
    STFS(sp + 40, 1);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    BL(0x80B3BEB0u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = 1433;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3BECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 212);
    st16(base, (R(28) + 1280), R(0));
}

/* 0x80B3BF00: not read further (by use): no calls; fields + 96, + 1280, + 1540, + 4240 */
static void ebk_3bf00(GM_CTX) {
    I2_FN(0x80B3BF00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3BF28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 4240);
    R(3) = R(31) + 4240;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3BF3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBK_SID_DEMOESCAPE_JUMP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3BF64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B3BF80: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3bf80(GM_CTX) {
    return;
}

/* 0x80B3BF90: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 172, + 176, + 1348 */
static void ebk_3bf90(GM_CTX) {
    I2_FN(0x80B3BF90u);
    gptr sp = gm_frame_sp;
    R(4) = EBK_DATA_C9FC;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3BFBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, 0x80B70000u);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1540;
    LFS(1, F_5);
    R(4) = R(29) + 1604;
    LFS(2, F_0_454C);
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B3BFE4u, hle_fn_800E7970);
    R(3) = R(29) + 1536;
    R(4) = EBK_DATA_CA00;
    BL(0x80B3BFF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 4240;
    LFS(1, R(30) + 17788);
    R(4) = R(29) + 4304;
    LFS(2, R(31) + 17740);
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B3C014u, hle_fn_800E7970);
    LFS(2, R(29) + AC_POS_Y);
    R(6) = EBK_DATA_CA20;
    LFS(1, R(29) + AC_POS_X);
    LFS(0, R(6) + 220);
    R(3) = R(29) + 1348;
    STFS(R(29) + AC_SPEED_X, 0);
    R(4) = 1246;
    R(5) = 0;
    LFS(0, R(6) + 228);
    STFS(R(29) + AC_SPEED_MAX_X, 0);
    LFS(0, R(6) + 224);
    STFS(R(29) + AC_ACCEL_F, 0);
    STFS(R(29) + 4364, 1);
    STFS(R(29) + 4368, 2);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3C060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1428;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3C07Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3C0A0: not read further (by use): calls HandleXSpeed, getDispCenterY__8dGameComFv, fn_800B30C0, hle_fn_800E7810, fn_4_13470, setUpdateRate__Q23m3d6banm_cFf ..; fields + 172, + 232, + 1348, + 1540, + 4240, + 4364, + 4368 */
static void ebk_3c0a0(GM_CTX) {
    I2_FN(0x80B3C0A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3C0D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 4240);
    R(3) = R(31) + 4240;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3C0E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B3C0ECu, hle_HandleXSpeed);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + AC_SPEED_X);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x80B3C100u, hle_getDispCenterY__8dGameComFv);
    FU(31) = FU(1);
    BL(0x80B3C108u, hle_fn_800B30C0);
    F(4) = frsp(F(31));
    R(3) = EBK_DATA_CA20;
    F(0) = frsp(F(1));
    LFS(5, R(3) + 236);
    LFS(3, R(3) + 232);
    LFS(2, R(31) + 4364);
    FS(4, F(5) + F(4));
    FS(3, F(3) + F(0));
    STFS(sp + 32, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(sp + 36, 31);
    STFS(sp + 24, 3);
    STFS(sp + 28, 4);
    if (!CR_BIT(ctx, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 4368);
    R(3) = sp + 16;
    LFS(1, R(31) + 4364);
    R(4) = sp + 8;
    LFS(3, sp + 28);
    LFS(4, sp + 24);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    LFS(1, R(31) + AC_POS_X);
    BL(0x80B3C17Cu, hle_fn_800E7810);
    STFS(R(31) + AC_POS_Y, 1);
    R(3) = R(31) + AC_SPEED_X;
    R(5) = R(31) + AC_SPEED_MAX_X;
    R(4) = EBK_DATA_CA0C;
    BL(0x80B3C194u, hle_fn_4_13470);
    FU(31) = FU(1);
    R(3) = R(31) + 1604;
    BL(0x80B3C1A0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(31) + 4304;
    BL(0x80B3C1ACu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1428;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3C1C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B3C1D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80B3C1F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c1f0(GM_CTX) {
    return;
}

/* 0x80B3C200: a member's virtual (its vtable 0x80B7D170 + 0xC) (by use) */
static void ebk_mvtD170_C(GM_CTX) {
    I2_FN(0x80B3C200u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = R(6);
    BL(0x80B3C234u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(3) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = EBK_DATA_CA10;
    BL(0x80B3C25Cu, hle_strcmp);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(31) + R(30);
        } else {
            R(3) = 0;
        }
        R(4) = EBK_DATA_CA18;
        BL(0x80B3C284u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(28) + 4);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 24, R(0));
            R(4) = 0x80B70000u;
            R(0) = (int16_t)ld16(base, (R(3) + 1936));
            R(3) = R(29);
            { uint32_t ea_ = (R(4) + 17760); FU(1) = ld64(base, ea_); }
            R(4) = sp + 8;
            R(0) = ((int32_t)R(0) * 90);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
            { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(31, F(0) - F(1));
            BL(0x80B3C2CCu, hle_fn_80241710);
            LFS(0, sp + 16);
            R(3) = R(29);
            R(4) = sp + 8;
            FS(0, F(0) + F(31));
            STFS(sp + 16, 0);
            BL(0x80B3C2E4u, hle_fn_80241AA0);
        }
    }
}

/* 0x80B3C310: not read further (by use): no calls */
static void ebk_3c310(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_454C);
}

/* 0x80B3C320: not read further (by use): no calls */
static void ebk_3c320(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_454C);
}

/* 0x80B3C330: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c330(GM_CTX) {
    return;
}

/* 0x80B3C340: not read further (by use): no calls */
static void ebk_3c340(GM_CTX) {
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B3C360: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c360(GM_CTX) {
    return;
}

/* 0x80B3C370: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c370(GM_CTX) {
    return;
}

/* 0x80B3C380: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c380(GM_CTX) {
    return;
}

/* 0x80B3C390: not read further (by use): no calls */
static void ebk_3c390(GM_CTX) {
    R(3) = 0;
}

/* 0x80B3C3A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c3a0(GM_CTX) {
    return;
}

/* 0x80B3C3B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebk_noop_3c3b0(GM_CTX) {
    return;
}

/* 0x80B3C3C0: not read further (by use): calls allEnemyDeath__11dActorMng_cFi */
static void ebk_3c3c0(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25280);
    hle_allEnemyDeath__11dActorMng_cFi(ctx, base); return;
}

/* 0x80B3C3D0: not read further (by use): no calls */
static void ebk_3c3d0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15);
}

/* 0x80B3C3E0: not read further (by use): no calls */
static void ebk_3c3e0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_456C);
}

/* 0x80B3C3F0: daEnBossKameck_c::dtor (vtable 0x80B7CB2C + 0x48) */
static void ebk_dtor(GM_CTX) {
    I2_FN(0x80B3C3F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 276;
        R(4) = D_80B21620;
        R(6) = 1;
        R(3) = R(3) + 4372;
        BL(0x80B3C42Cu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x10D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B3C43Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 4240;
        R(4) = -1;
        BL(0x80B3C448u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B3C454u, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B3C464u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B3C480: the m3d::banm_c member's getType (vtable 0x80B7D2C0 + 0xC) (by use) */
static void ebk_m3d_banm_getType_c480(GM_CTX) {
    R(3) = 0;
}

/* 0x80B3C490: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebk_sinit(GM_CTX) {
    I2_FN(0x80B3C490u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 1056;
    NV_R(29, EBK_PROFILE);
    R(5) = R(29) + 2848;
    NV_R(27, EBK_BSS_B6C0);
    R(4) = R(29) + 2860;
    R(3) = R(29) + 2872;
    R(11) = gm_u32(R(29) + 2848);
    NV_R(26, 1097);
    NV_R(25, R(27) + 16);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    NV_R(24, 1243);
    R(8) = gm_u32(R(29) + 2860);
    R(12) = 1245;
    R(7) = gm_u32(R(4) + 4);
    NV_R(28, EBK_RO_4500);
    R(6) = gm_u32(R(4) + 8);
    NV_R(30, R(29) + 3712);
    R(5) = gm_u32(R(29) + 2872);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(27) + 16, R(26));
    gm_set_u32(R(25) + 8, R(26));
    gm_set_u32(R(25) + 16, R(26));
    gm_set_u32(R(25) + 24, R(26));
    gm_set_u32(R(25) + 32, R(26));
    gm_set_u32(R(25) + 40, R(26));
    gm_set_u32(R(25) + 48, R(26));
    gm_set_u32(R(25) + 56, R(26));
    gm_set_u32(R(25) + 64, R(26));
    gm_set_u32(R(25) + 72, R(24));
    gm_set_u32(R(25) + 80, R(12));
    gm_set_u32(R(25) + 88, R(26));
    gm_set_u32(R(25) + 96, R(26));
    gm_set_u32(R(25) + 104, R(26));
    gm_set_u32(R(25) + 112, R(26));
    gm_set_u32(sp + 976, R(11));
    gm_set_u32(sp + 980, R(10));
    gm_set_u32(sp + 984, R(9));
    gm_set_u32(sp + 988, R(8));
    gm_set_u32(sp + 992, R(7));
    gm_set_u32(sp + 996, R(6));
    gm_set_u32(sp + 1000, R(5));
    gm_set_u32(sp + 1004, R(4));
    gm_set_u32(sp + 1008, R(0));
    BL(0x80B3C5B4u, hle_fn_4_211E0);
    NV_R(25, R(3));
    R(4) = R(30);
    R(3) = R(27) + 148;
    BL(0x80B3C5C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 148;
    NV_R(24, gm_u32(sp + 1000));
    R(12) = gm_u32(sp + 1004);
    R(11) = gm_u32(sp + 1008);
    NV_R(30, EBK_DATA_D9E0);
    R(10) = gm_u32(sp + 988);
    NV_R(31, 0x80B40000u);
    R(9) = gm_u32(sp + 992);
    R(4) = R(31) - 9504;
    R(8) = gm_u32(sp + 996);
    R(5) = R(27) + 136;
    R(7) = gm_u32(sp + 976);
    R(6) = gm_u32(sp + 980);
    R(0) = gm_u32(sp + 984);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 148, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3C630u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 2884;
    R(4) = R(29) + 2896;
    R(3) = R(29) + 2908;
    R(11) = gm_u32(R(29) + 2884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3748);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 2896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 2908);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 940, R(11));
    gm_set_u32(sp + 944, R(10));
    gm_set_u32(sp + 948, R(9));
    gm_set_u32(sp + 952, R(8));
    gm_set_u32(sp + 956, R(7));
    gm_set_u32(sp + 960, R(6));
    gm_set_u32(sp + 964, R(5));
    gm_set_u32(sp + 968, R(4));
    gm_set_u32(sp + 972, R(0));
    BL(0x80B3C68Cu, hle_fn_4_211D0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 212;
    BL(0x80B3C69Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 212;
    NV_R(24, gm_u32(sp + 964));
    R(12) = gm_u32(sp + 968);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 972);
    R(5) = R(27) + 200;
    R(10) = gm_u32(sp + 952);
    R(9) = gm_u32(sp + 956);
    R(8) = gm_u32(sp + 960);
    R(7) = gm_u32(sp + 940);
    R(6) = gm_u32(sp + 944);
    R(0) = gm_u32(sp + 948);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 212, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3C6FCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 2920;
    R(4) = R(29) + 2932;
    R(3) = R(29) + 2944;
    R(11) = gm_u32(R(29) + 2920);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3784);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 2932);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 2944);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 904, R(11));
    gm_set_u32(sp + 908, R(10));
    gm_set_u32(sp + 912, R(9));
    gm_set_u32(sp + 916, R(8));
    gm_set_u32(sp + 920, R(7));
    gm_set_u32(sp + 924, R(6));
    gm_set_u32(sp + 928, R(5));
    gm_set_u32(sp + 932, R(4));
    gm_set_u32(sp + 936, R(0));
    BL(0x80B3C758u, hle_fn_4_211C0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 276;
    BL(0x80B3C768u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 276;
    NV_R(24, gm_u32(sp + 928));
    R(12) = gm_u32(sp + 932);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 936);
    R(5) = R(27) + 264;
    R(10) = gm_u32(sp + 916);
    R(9) = gm_u32(sp + 920);
    R(8) = gm_u32(sp + 924);
    R(7) = gm_u32(sp + 904);
    R(6) = gm_u32(sp + 908);
    R(0) = gm_u32(sp + 912);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 276, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3C7C8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 2956;
    R(4) = R(29) + 2968;
    R(3) = R(29) + 2980;
    R(11) = gm_u32(R(29) + 2956);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3828);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 2968);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 2980);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 868, R(11));
    gm_set_u32(sp + 872, R(10));
    gm_set_u32(sp + 876, R(9));
    gm_set_u32(sp + 880, R(8));
    gm_set_u32(sp + 884, R(7));
    gm_set_u32(sp + 888, R(6));
    gm_set_u32(sp + 892, R(5));
    gm_set_u32(sp + 896, R(4));
    gm_set_u32(sp + 900, R(0));
    BL(0x80B3C824u, hle_fn_4_1C5D0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 340;
    BL(0x80B3C834u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 340;
    NV_R(24, gm_u32(sp + 892));
    R(12) = gm_u32(sp + 896);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 900);
    R(5) = R(27) + 328;
    R(10) = gm_u32(sp + 880);
    R(9) = gm_u32(sp + 884);
    R(8) = gm_u32(sp + 888);
    R(7) = gm_u32(sp + 868);
    R(6) = gm_u32(sp + 872);
    R(0) = gm_u32(sp + 876);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 340, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3C894u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 2992;
    R(4) = R(29) + 3004;
    R(3) = R(29) + 3016;
    R(11) = gm_u32(R(29) + 2992);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3868);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3004);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3016);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 832, R(11));
    gm_set_u32(sp + 836, R(10));
    gm_set_u32(sp + 840, R(9));
    gm_set_u32(sp + 844, R(8));
    gm_set_u32(sp + 848, R(7));
    gm_set_u32(sp + 852, R(6));
    gm_set_u32(sp + 856, R(5));
    gm_set_u32(sp + 860, R(4));
    gm_set_u32(sp + 864, R(0));
    BL(0x80B3C8F0u, hle_fn_4_1C5E0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 404;
    BL(0x80B3C900u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 404;
    NV_R(24, gm_u32(sp + 856));
    R(12) = gm_u32(sp + 860);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 864);
    R(5) = R(27) + 392;
    R(10) = gm_u32(sp + 844);
    R(9) = gm_u32(sp + 848);
    R(8) = gm_u32(sp + 852);
    R(7) = gm_u32(sp + 832);
    R(6) = gm_u32(sp + 836);
    R(0) = gm_u32(sp + 840);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 404, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3C960u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3028;
    R(4) = R(29) + 3040;
    R(3) = R(29) + 3052;
    R(11) = gm_u32(R(29) + 3028);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3904);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3040);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3052);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 796, R(11));
    gm_set_u32(sp + 800, R(10));
    gm_set_u32(sp + 804, R(9));
    gm_set_u32(sp + 808, R(8));
    gm_set_u32(sp + 812, R(7));
    gm_set_u32(sp + 816, R(6));
    gm_set_u32(sp + 820, R(5));
    gm_set_u32(sp + 824, R(4));
    gm_set_u32(sp + 828, R(0));
    BL(0x80B3C9BCu, hle_fn_4_1C5F0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 468;
    BL(0x80B3C9CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 468;
    NV_R(24, gm_u32(sp + 820));
    R(12) = gm_u32(sp + 824);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 828);
    R(5) = R(27) + 456;
    R(10) = gm_u32(sp + 808);
    R(9) = gm_u32(sp + 812);
    R(8) = gm_u32(sp + 816);
    R(7) = gm_u32(sp + 796);
    R(6) = gm_u32(sp + 800);
    R(0) = gm_u32(sp + 804);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 468, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CA2Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3064;
    R(4) = R(29) + 3076;
    R(3) = R(29) + 3088;
    R(11) = gm_u32(R(29) + 3064);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3940);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3076);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3088);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 760, R(11));
    gm_set_u32(sp + 764, R(10));
    gm_set_u32(sp + 768, R(9));
    gm_set_u32(sp + 772, R(8));
    gm_set_u32(sp + 776, R(7));
    gm_set_u32(sp + 780, R(6));
    gm_set_u32(sp + 784, R(5));
    gm_set_u32(sp + 788, R(4));
    gm_set_u32(sp + 792, R(0));
    BL(0x80B3CA88u, hle_fn_4_1C600);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 532;
    BL(0x80B3CA98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 532;
    NV_R(24, gm_u32(sp + 784));
    R(12) = gm_u32(sp + 788);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 792);
    R(5) = R(27) + 520;
    R(10) = gm_u32(sp + 772);
    R(9) = gm_u32(sp + 776);
    R(8) = gm_u32(sp + 780);
    R(7) = gm_u32(sp + 760);
    R(6) = gm_u32(sp + 764);
    R(0) = gm_u32(sp + 768);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 532, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CAF8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3100;
    R(4) = R(29) + 3112;
    R(3) = R(29) + 3124;
    R(11) = gm_u32(R(29) + 3100);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 3976);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3112);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3124);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 724, R(11));
    gm_set_u32(sp + 728, R(10));
    gm_set_u32(sp + 732, R(9));
    gm_set_u32(sp + 736, R(8));
    gm_set_u32(sp + 740, R(7));
    gm_set_u32(sp + 744, R(6));
    gm_set_u32(sp + 748, R(5));
    gm_set_u32(sp + 752, R(4));
    gm_set_u32(sp + 756, R(0));
    BL(0x80B3CB54u, hle_fn_4_211B0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 596;
    BL(0x80B3CB64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 596;
    NV_R(24, gm_u32(sp + 748));
    R(12) = gm_u32(sp + 752);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 756);
    R(5) = R(27) + 584;
    R(10) = gm_u32(sp + 736);
    R(9) = gm_u32(sp + 740);
    R(8) = gm_u32(sp + 744);
    R(7) = gm_u32(sp + 724);
    R(6) = gm_u32(sp + 728);
    R(0) = gm_u32(sp + 732);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 596, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CBC4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3136;
    R(4) = R(29) + 3148;
    R(3) = R(29) + 3160;
    R(11) = gm_u32(R(29) + 3136);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4016);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3148);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3160);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 688, R(11));
    gm_set_u32(sp + 692, R(10));
    gm_set_u32(sp + 696, R(9));
    gm_set_u32(sp + 700, R(8));
    gm_set_u32(sp + 704, R(7));
    gm_set_u32(sp + 708, R(6));
    gm_set_u32(sp + 712, R(5));
    gm_set_u32(sp + 716, R(4));
    gm_set_u32(sp + 720, R(0));
    BL(0x80B3CC20u, hle_fn_4_211A0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 660;
    BL(0x80B3CC30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 660;
    NV_R(24, gm_u32(sp + 712));
    R(12) = gm_u32(sp + 716);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 720);
    R(5) = R(27) + 648;
    R(10) = gm_u32(sp + 700);
    R(9) = gm_u32(sp + 704);
    R(8) = gm_u32(sp + 708);
    R(7) = gm_u32(sp + 688);
    R(6) = gm_u32(sp + 692);
    R(0) = gm_u32(sp + 696);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 660, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CC90u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3172;
    R(4) = R(29) + 3184;
    R(3) = R(29) + 3196;
    R(11) = gm_u32(R(29) + 3172);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4052);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3184);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3196);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 652, R(11));
    gm_set_u32(sp + 656, R(10));
    gm_set_u32(sp + 660, R(9));
    gm_set_u32(sp + 664, R(8));
    gm_set_u32(sp + 668, R(7));
    gm_set_u32(sp + 672, R(6));
    gm_set_u32(sp + 676, R(5));
    gm_set_u32(sp + 680, R(4));
    gm_set_u32(sp + 684, R(0));
    BL(0x80B3CCECu, hle_fn_4_21190);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 724;
    BL(0x80B3CCFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 724;
    NV_R(24, gm_u32(sp + 676));
    R(12) = gm_u32(sp + 680);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 684);
    R(5) = R(27) + 712;
    R(10) = gm_u32(sp + 664);
    R(9) = gm_u32(sp + 668);
    R(8) = gm_u32(sp + 672);
    R(7) = gm_u32(sp + 652);
    R(6) = gm_u32(sp + 656);
    R(0) = gm_u32(sp + 660);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 724, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CD5Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3208;
    R(4) = R(29) + 3220;
    R(3) = R(29) + 3232;
    R(11) = gm_u32(R(29) + 3208);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3220);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3232);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 616, R(11));
    gm_set_u32(sp + 620, R(10));
    gm_set_u32(sp + 624, R(9));
    gm_set_u32(sp + 628, R(8));
    gm_set_u32(sp + 632, R(7));
    gm_set_u32(sp + 636, R(6));
    gm_set_u32(sp + 640, R(5));
    gm_set_u32(sp + 644, R(4));
    gm_set_u32(sp + 648, R(0));
    BL(0x80B3CDB8u, hle_fn_4_21180);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 788;
    BL(0x80B3CDC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 788;
    NV_R(24, gm_u32(sp + 640));
    R(12) = gm_u32(sp + 644);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 648);
    R(5) = R(27) + 776;
    R(10) = gm_u32(sp + 628);
    R(9) = gm_u32(sp + 632);
    R(8) = gm_u32(sp + 636);
    R(7) = gm_u32(sp + 616);
    R(6) = gm_u32(sp + 620);
    R(0) = gm_u32(sp + 624);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 788, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CE28u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3244;
    R(4) = R(29) + 3256;
    R(3) = R(29) + 3268;
    R(11) = gm_u32(R(29) + 3244);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4124);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3256);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3268);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 580, R(11));
    gm_set_u32(sp + 584, R(10));
    gm_set_u32(sp + 588, R(9));
    gm_set_u32(sp + 592, R(8));
    gm_set_u32(sp + 596, R(7));
    gm_set_u32(sp + 600, R(6));
    gm_set_u32(sp + 604, R(5));
    gm_set_u32(sp + 608, R(4));
    gm_set_u32(sp + 612, R(0));
    BL(0x80B3CE84u, hle_fn_4_21170);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 852;
    BL(0x80B3CE94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 852;
    NV_R(24, gm_u32(sp + 604));
    R(12) = gm_u32(sp + 608);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 612);
    R(5) = R(27) + 840;
    R(10) = gm_u32(sp + 592);
    R(9) = gm_u32(sp + 596);
    R(8) = gm_u32(sp + 600);
    R(7) = gm_u32(sp + 580);
    R(6) = gm_u32(sp + 584);
    R(0) = gm_u32(sp + 588);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 852, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CEF4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3280;
    R(4) = R(29) + 3292;
    R(3) = R(29) + 3304;
    R(11) = gm_u32(R(29) + 3280);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3292);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3304);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 544, R(11));
    gm_set_u32(sp + 548, R(10));
    gm_set_u32(sp + 552, R(9));
    gm_set_u32(sp + 556, R(8));
    gm_set_u32(sp + 560, R(7));
    gm_set_u32(sp + 564, R(6));
    gm_set_u32(sp + 568, R(5));
    gm_set_u32(sp + 572, R(4));
    gm_set_u32(sp + 576, R(0));
    BL(0x80B3CF50u, hle_fn_4_21160);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 916;
    BL(0x80B3CF60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 916;
    NV_R(24, gm_u32(sp + 568));
    R(12) = gm_u32(sp + 572);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 576);
    R(5) = R(27) + 904;
    R(10) = gm_u32(sp + 556);
    R(9) = gm_u32(sp + 560);
    R(8) = gm_u32(sp + 564);
    R(7) = gm_u32(sp + 544);
    R(6) = gm_u32(sp + 548);
    R(0) = gm_u32(sp + 552);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 916, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3CFC0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3316;
    R(4) = R(29) + 3328;
    R(3) = R(29) + 3340;
    R(11) = gm_u32(R(29) + 3316);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4196);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3328);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3340);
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
    BL(0x80B3D01Cu, hle_fn_4_21150);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 980;
    BL(0x80B3D02Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 980;
    NV_R(24, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 540);
    R(5) = R(27) + 968;
    R(10) = gm_u32(sp + 520);
    R(9) = gm_u32(sp + 524);
    R(8) = gm_u32(sp + 528);
    R(7) = gm_u32(sp + 508);
    R(6) = gm_u32(sp + 512);
    R(0) = gm_u32(sp + 516);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 980, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D08Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3352;
    R(4) = R(29) + 3364;
    R(3) = R(29) + 3376;
    R(11) = gm_u32(R(29) + 3352);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4232);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3364);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3376);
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
    BL(0x80B3D0E8u, hle_fn_4_21140);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1044;
    BL(0x80B3D0F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1044;
    NV_R(24, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 504);
    R(5) = R(27) + 1032;
    R(10) = gm_u32(sp + 484);
    R(9) = gm_u32(sp + 488);
    R(8) = gm_u32(sp + 492);
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1044, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D158u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3388;
    R(4) = R(29) + 3400;
    R(3) = R(29) + 3412;
    R(11) = gm_u32(R(29) + 3388);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4268);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3400);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3412);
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
    BL(0x80B3D1B4u, hle_fn_4_21130);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1108;
    BL(0x80B3D1C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1108;
    NV_R(24, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 468);
    R(5) = R(27) + 1096;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1108, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D224u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3424;
    R(4) = R(29) + 3436;
    R(3) = R(29) + 3448;
    R(11) = gm_u32(R(29) + 3424);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4304);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3436);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3448);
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
    BL(0x80B3D280u, hle_fn_4_21120);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1172;
    BL(0x80B3D290u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1172;
    NV_R(24, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 432);
    R(5) = R(27) + 1160;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1172, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D2F0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3460;
    R(4) = R(29) + 3472;
    R(3) = R(29) + 3484;
    R(11) = gm_u32(R(29) + 3460);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4340);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3472);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3484);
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
    BL(0x80B3D34Cu, hle_fn_4_21110);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1236;
    BL(0x80B3D35Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1236;
    NV_R(24, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 396);
    R(5) = R(27) + 1224;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1236, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D3BCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3496;
    R(4) = R(29) + 3508;
    R(3) = R(29) + 3520;
    R(11) = gm_u32(R(29) + 3496);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4380);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3508);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3520);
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
    BL(0x80B3D418u, hle_fn_4_21100);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1300;
    BL(0x80B3D428u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1300;
    NV_R(24, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 360);
    R(5) = R(27) + 1288;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1300, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D488u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3532;
    R(4) = R(29) + 3544;
    R(3) = R(29) + 3556;
    R(11) = gm_u32(R(29) + 3532);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4416);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3544);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3556);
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
    BL(0x80B3D4E4u, hle_fn_4_1C610);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1364;
    BL(0x80B3D4F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1364;
    NV_R(24, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 324);
    R(5) = R(27) + 1352;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1364, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D554u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3568;
    R(4) = R(29) + 3580;
    R(3) = R(29) + 3592;
    R(11) = gm_u32(R(29) + 3568);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4452);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3580);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3592);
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
    BL(0x80B3D5B0u, hle_fn_4_1C620);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1428;
    BL(0x80B3D5C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1428;
    NV_R(24, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 288);
    R(5) = R(27) + 1416;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1428, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D620u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3604;
    R(4) = R(29) + 3616;
    R(3) = R(29) + 3628;
    R(11) = gm_u32(R(29) + 3604);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4496);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3616);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3628);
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
    BL(0x80B3D67Cu, hle_fn_4_210F0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1492;
    BL(0x80B3D68Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1492;
    NV_R(24, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 252);
    R(5) = R(27) + 1480;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1492, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D6ECu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3640;
    R(4) = R(29) + 3652;
    R(3) = R(29) + 3664;
    R(11) = gm_u32(R(29) + 3640);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4536);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3652);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3664);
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
    BL(0x80B3D748u, hle_fn_4_1C630);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1556;
    BL(0x80B3D758u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1556;
    NV_R(25, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 216);
    R(5) = R(27) + 1544;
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
    gm_set_u32(R(27) + 1556, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B3D7B8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3676;
    R(4) = R(29) + 3688;
    R(3) = R(29) + 3700;
    R(11) = gm_u32(R(29) + 3676);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 4580);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3688);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3700);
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
    BL(0x80B3D814u, hle_fn_4_1C640);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1620;
    BL(0x80B3D824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1620;
    NV_R(26, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(31) - 9504;
    R(11) = gm_u32(sp + 180);
    R(5) = R(27) + 1608;
    R(10) = gm_u32(sp + 160);
    R(9) = gm_u32(sp + 164);
    R(8) = gm_u32(sp + 168);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 1620, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3D884u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 1672);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(28, R(28) + 76);
        R(3) = R(29) + 592;
        LFS(22, R(28) + 140);
        R(0) = 1;
        LFS(30, R(28) + 168);
        LFS(8, R(28) + 192);
        LFS(6, R(28) + 200);
        LFS(4, R(28) + 208);
        LFS(3, R(28) + 92);
        LFS(0, R(28) + 216);
        LFS(23, R(28) + 144);
        LFS(24, R(28) + 148);
        LFS(25, R(28) + 152);
        LFS(26, R(28) + 156);
        LFS(27, R(28) + 160);
        LFS(29, R(28) + 164);
        LFS(31, R(28) + 136);
        LFS(13, R(28) + 172);
        LFS(12, R(28) + 176);
        LFS(11, R(28) + 180);
        LFS(10, R(28) + 184);
        LFS(9, R(28) + 188);
        LFS(7, R(28) + 196);
        LFS(5, R(28) + 204);
        LFS(2, R(28) + 212);
        LFS(1, R(28) + 84);
        STFS(sp + 136, 22);
        STFS(sp + 140, 23);
        STFS(sp + 144, 22);
        STFS(R(3) + 24, 22);
        STFS(R(3) + 28, 23);
        STFS(R(3) + 32, 22);
        STFS(sp + 104, 24);
        STFS(sp + 108, 25);
        STFS(R(3) + 68, 24);
        STFS(R(3) + 72, 25);
        STFS(sp + 96, 26);
        STFS(sp + 100, 27);
        STFS(R(3) + 76, 26);
        STFS(R(3) + 80, 27);
        STFS(sp + 124, 28);
        STFS(sp + 128, 29);
        STFS(sp + 132, 28);
        STFS(R(3) + 96, 28);
        STFS(R(3) + 100, 29);
        STFS(R(3) + 104, 28);
        STFS(sp + 88, 28);
        STFS(sp + 92, 30);
        STFS(R(3) + 128, 28);
        STFS(R(3) + 132, 30);
        STFS(sp + 80, 31);
        STFS(sp + 84, 30);
        STFS(R(3) + 136, 31);
        STFS(R(3) + 140, 30);
        STFS(sp + 72, 13);
        STFS(sp + 76, 12);
        STFS(R(3) + 144, 13);
        STFS(R(3) + 148, 12);
        STFS(sp + 64, 11);
        STFS(sp + 68, 10);
        STFS(R(3) + 152, 11);
        STFS(R(3) + 156, 10);
        STFS(sp + 56, 9);
        STFS(sp + 60, 8);
        STFS(R(3) + 160, 9);
        STFS(R(3) + 164, 8);
        STFS(sp + 48, 7);
        STFS(sp + 52, 6);
        STFS(R(3) + 168, 7);
        STFS(R(3) + 172, 6);
        STFS(sp + 40, 5);
        STFS(sp + 44, 4);
        STFS(R(3) + 176, 5);
        STFS(R(3) + 180, 4);
        STFS(sp + 32, 3);
        STFS(sp + 36, 6);
        STFS(R(3) + 184, 3);
        STFS(R(3) + 188, 6);
        STFS(sp + 112, 28);
        STFS(sp + 116, 3);
        STFS(sp + 120, 28);
        STFS(R(3) + 196, 28);
        STFS(R(3) + 200, 3);
        STFS(R(3) + 204, 28);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 1);
        STFS(sp + 16, 8);
        STFS(sp + 20, 0);
        STFS(R(3) + 252, 8);
        STFS(R(3) + 256, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 4);
        STFS(R(3) + 260, 0);
        STFS(R(3) + 264, 4);
        gm_set_u8(R(27) + 1672, (uint8_t)R(0));
    }
    R(11) = sp + 1056;
}

/* 0x80B3DB40: not read further (by use): no calls */
static void ebk_3db40(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B3DB50: not read further (by use): no calls */
static void ebk_3db50(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B3DB60: not read further (by use): no calls */
static void ebk_3db60(GM_CTX) {
    R(3) = D_80358604;
}

/* 0x80B3DB70: not read further (by use): no calls */
static void ebk_3db70(GM_CTX) {
    R(3) = D_803577F4;
}

/* 0x80B3DB80: not read further (by use): no calls */
static void ebk_3db80(GM_CTX) {
    R(3) = D_803577B4;
}

/* 0x80B3DB90: not read further (by use): no calls */
static void ebk_3db90(GM_CTX) {
    R(3) = D_80357734;
}

/* 0x80B3DBA0: not read further (by use): no calls */
static void ebk_3dba0(GM_CTX) {
    R(3) = D_80358504;
}

/* 0x80B3DBB0: not read further (by use): no calls */
static void ebk_3dbb0(GM_CTX) {
    R(3) = D_80358444;
}

/* 0x80B3DBC0: not read further (by use): no calls */
static void ebk_3dbc0(GM_CTX) {
    R(3) = D_80358404;
}

/* 0x80B3DBD0: not read further (by use): no calls */
static void ebk_3dbd0(GM_CTX) {
    R(3) = D_803583C4;
}

/* 0x80B3DBE0: not read further (by use): no calls */
static void ebk_3dbe0(GM_CTX) {
    R(3) = D_80358384;
}

/* 0x80B3DBF0: not read further (by use): no calls */
static void ebk_3dbf0(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B3DC00: not read further (by use): no calls */
static void ebk_3dc00(GM_CTX) {
    R(3) = D_80358304;
}

/* 0x80B3DC10: not read further (by use): no calls */
static void ebk_3dc10(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B3DC20: not read further (by use): no calls */
static void ebk_3dc20(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B3DC30: not read further (by use): no calls */
static void ebk_3dc30(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B3DF20: the profile's build (EN_BOSS_KOOPA): new daEnBossKoopa_c, its constructor inlined (the vtable 0x80B7E750) */
static void en_build(GM_CTX) {
    I2_FN(0x80B3DF20u);
    gptr sp = gm_frame_sp;
    R(3) = 5576;
    BL(0x80B3DF44u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B3DF54u, hle_fn_800983C0);
        NV_R(30, 0);
        R(3) = EN_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(29) + 1540;
        gm_set_u32(R(29) + 1536, R(30));
        BL(0x80B3DF70u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1604);
        R(3) = R(28);
        BL(0x80B3DF7Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EBK_M3D_BANM_VT_D2C0;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1660, R(31));
        R(3) = R(29) + 1672;
        gm_set_u32(R(29) + 1664, R(30));
        gm_set_u32(R(29) + 1668, R(30));
        BL(0x80B3DFA4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1660, R(3));
        R(3) = R(29) + 1716;
        gm_set_u32(R(29) + 1700, R(30));
        gm_set_u32(R(29) + 1704, R(31));
        gm_set_u32(R(29) + 1708, R(30));
        gm_set_u32(R(29) + 1712, R(30));
        BL(0x80B3DFC8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1704, R(3));
        R(3) = R(29) + 1760;
        gm_set_u32(R(29) + 1744, R(30));
        gm_set_u32(R(29) + 1748, R(31));
        gm_set_u32(R(29) + 1752, R(30));
        gm_set_u32(R(29) + 1756, R(30));
        BL(0x80B3DFECu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1748, R(3));
        gm_set_u32(R(29) + 1788, R(30));
        R(6) = EN_MEMBER_VT_EBA8;
        R(3) = R(29) + 1936;
        R(4) = FN_EN_3E0D0;
        gm_set_u32(R(29) + 1796, R(6));
        R(5) = D_80B1CF90;
        R(6) = 296;
        R(7) = 6;
        gm_set_u32(R(29) + 1800, R(29));
        BL(0x80B3E02Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 3712;
        R(6) = 276;
        R(4) = D_80B215E0;
        R(5) = D_80B21620;
        R(7) = 1;
        BL(0x80B3E04Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 4288;
        R(6) = 320;
        R(4) = FN_EN_3E130;
        R(5) = FN_EN_3E1A0;
        R(7) = 4;
        BL(0x80B3E06Cu, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B3E090: a member (vtable 0x80B7EBA8)'s destructor (this, flags; vtable 0x80B7EBA8) (by use) */
static void en_mvtEBA8_dtor(GM_CTX) {
    I2_FN(0x80B3E090u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B3E0B8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B3E0D0: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void en_3e0d0(GM_CTX) {
    I2_FN(0x80B3E0D0u);
    NV_R(31, R(3));
    BL(0x80B3E0E8u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(4) = D_80310ED8;
    gm_set_u32(R(31) + AC_ACCEL_Y, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + AC_MAX_FALL_SPEED, R(0));
    gm_set_u8(R(31) + AC_ACCEL_F, (uint8_t)R(0));
    gm_set_u8(R(31) + 285, (uint8_t)R(0));
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    gm_set_u32(R(31) + AC_VISIBLE, R(0));
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x80B3E130: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void en_3e130(GM_CTX) {
    I2_FN(0x80B3E130u);
    NV_R(31, R(3) + 24);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80B3E154u, hle___ct__Q23EGG6EffectFv);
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
}

/* 0x80B3E1A0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void en_3e1a0(GM_CTX) {
    I2_FN(0x80B3E1A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x18u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B3E1E8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B3E1FCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B3E20Cu, hle___dl__FPv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B3E230: not read further (by use): no calls */
static void en_3e230(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E240: not read further (by use): no calls */
static void en_3e240(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E250: not read further (by use): no calls */
static void en_3e250(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E260: not read further (by use): no calls */
static void en_3e260(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E270: not read further (by use): no calls */
static void en_3e270(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E280: not read further (by use): no calls */
static void en_3e280(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E290: not read further (by use): no calls */
static void en_3e290(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2A0: not read further (by use): no calls */
static void en_3e2a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2B0: not read further (by use): no calls */
static void en_3e2b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2C0: not read further (by use): no calls */
static void en_3e2c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2D0: not read further (by use): no calls */
static void en_3e2d0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2E0: not read further (by use): no calls */
static void en_3e2e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E2F0: not read further (by use): no calls */
static void en_3e2f0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E300: not read further (by use): no calls */
static void en_3e300(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E310: not read further (by use): no calls */
static void en_3e310(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E320: not read further (by use): no calls */
static void en_3e320(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B3E330: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi .. (by use) */
static void en_createModel_e330(GM_CTX) {
    I2_FN(0x80B3E330u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EN_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 80;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 96;
    R(3) = R(6) + 4;
    BL(0x80B3E36Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 96;
    BL(0x80B3E37Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 40;
    R(5) = R(29) + 1316;
    R(6) = 815;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B3E3A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B3E3A8u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 104;
    BL(0x80B3E3B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 36, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B3E3D4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 112;
    BL(0x80B3E3E0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B3E404u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 104;
    BL(0x80B3E410u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1704;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80B3E434u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 124;
    BL(0x80B3E440u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1748;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80B3E464u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1796;
    BL(0x80B3E470u, hle_fn_8016A000);
}

/* 0x80B3E490: not read further (by use): calls __nw__FUl, __nwa__FUl, __construct_new_array */
static void en_3e490(GM_CTX) {
    I2_FN(0x80B3E490u);
    NV_R(30, R(3));
    R(3) = 8;
    BL(0x80B3E4B0u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 30;
        gm_set_u32(R(3) + 4, R(0));
        R(4) = EN_MEMBER_VT_E710;
        gm_set_u32(R(3) + 0, R(4));
    }
    gm_set_u32(R(30) + 1528, R(3));
    R(4) = EN_DATA_DD38;
    NV_R(31, gm_u32(R(4) + 164));
    R(3) = ((int32_t)R(31) * 164);
    R(3) = R(3) + 16;
    BL(0x80B3E4E8u, hle___nwa__FUl);
    R(7) = R(31);
    R(6) = 164;
    R(4) = ACTIVEPHYSICS___CT;
    R(5) = ACTIVEPHYSICS___DT;
    BL(0x80B3E504u, __construct_new_array_802DC7E0);
    gm_set_u32(R(30) + 3988, R(3));
}

/* 0x80B3E520: not read further (by use): calls hle_fn_800E7880, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, hle_fn_800E77C0; fields + 96, + 220, + 224, + 256, + 258, + 260, + 911, + 1860 */
static void en_3e520(GM_CTX) {
    I2_FN(0x80B3E520u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(5) = 0;
    NV_R(30, 1);
    gm_set_u32(R(3) + 1900, R(5));
    R(6) = 0x43300000u;
    NV_R(24, 0x80B80000u);
    gm_set_u32(R(3) + 1904, R(30));
    NV_R(28, EN_RO_4648);
    R(4) = 0x80430000u;
    NV_R(29, 0x80B80000u);
    { uint32_t ea_ = R(24) - 8904; F(30) = ctx->ps1[30] = ldfs(base, ea_); R(24) = ea_; }
    R(4) = R(4) - 15968;
    STFS(R(3) + 220, 30);
    NV_R(23, R(3));
    R(0) = gm_u8(R(4) + 1);
    NV_R(29, R(29) - 9656);
    STFS(R(3) + 224, 30);
    LFS(1, R(28) + 0);
    R(0) = (int8_t)R(0);
    STFS(R(3) + 228, 30);
    LFS(0, R(28) + 4);
    LFS(2, R(24) + 12);
    gm_set_u32(sp + 24, R(6));
    FS(2, F(2) * F(30));
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 2);
    STFS(R(3) + 216, 1);
    gm_set_u8(R(3) + 840, (uint8_t)R(30));
    R(4) = (int16_t)ld16(base, (R(24) + 8));
    gm_set_u32(sp + 32, R(6));
    R(0) = ((int32_t)R(4) * (int32_t)R(0));
    st16(base, (R(3) + 256), R(5));
    st16(base, (R(3) + 260), R(5));
    st16(base, (R(3) + 258), R(0));
    STFS(R(3) + 180, 0);
    STFS(R(3) + 1880, 1);
    STFS(R(3) + 1892, 1);
    STFS(R(3) + 1884, 1);
    STFS(R(3) + 1896, 1);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 912);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3E5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(25, gm_u32(R(24) + 164));
    NV_R(27, R(24) + 168);
    LFS(31, R(28) + 0);
    NV_R(24, 0);
    NV_R(26, 0);
    NV_R(31, 0x80370000u);
    for (;;) {
        if (CMPS(R(24), R(25)) >= 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(27) + 0);
        R(3) = sp + 8;
        R(4) = R(23) + 1540;
        R(6) = R(31) + 32200;
        BL(0x80B3E620u, hle_fn_800E7880);
        R(0) = gm_u32(R(23) + 3988);
        R(4) = R(23);
        R(5) = R(29) + 12;
        R(3) = R(0) + R(26);
        BL(0x80B3E634u, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u32(R(23) + 3988);
        R(3) = R(0) + R(26);
        gm_set_u8(R(3) + 158, (uint8_t)R(30));
        R(0) = gm_u32(R(23) + 3988);
        R(4) = gm_u8(R(23) + 911);
        R(3) = R(0) + R(26);
        gm_set_u8(R(3) + 160, (uint8_t)R(4));
        R(0) = gm_u32(R(23) + 3988);
        R(3) = R(0) + R(26);
        STFS(R(3) + 28, 31);
        STFS(R(3) + 32, 31);
        LFS(0, R(27) + 4);
        R(0) = gm_u32(R(23) + 3988);
        FS(0, F(0) * F(30));
        R(3) = R(0) + R(26);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 40, 0);
        R(0) = gm_u32(R(23) + 3988);
        R(3) = R(0) + R(26);
        BL(0x80B3E684u, hle_ActivePhysics_AddToList);
        NV_R(27, R(27) + 12);
        NV_R(26, R(26) + 164);
        NV_R(24, R(24) + 1);
    }
    cr_cmp_s(ctx, 1, (int32_t)R(25), 0);
    R(8) = 0;
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(25), 8);
        R(4) = R(25) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(3) = 0x80000000u;
                R(0) = R(3) - 2;
                if (CMPS(R(25), R(0)) <= 0) {
                    R(5) = 1;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(0) = R(4) + 7;
                R(7) = R(23);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPS(R(4), 0) > 0) {
                    for (;;) {
                        gm_set_u32(R(7) + 3992, R(8));
                        R(3) = R(8) + 1;
                        R(0) = R(8) + 2;
                        R(6) = R(8) + 3;
                        gm_set_u32(R(7) + 3996, R(3));
                        R(5) = R(8) + 4;
                        R(4) = R(8) + 5;
                        R(3) = R(8) + 6;
                        gm_set_u32(R(7) + 4000, R(0));
                        R(0) = R(8) + 7;
                        R(8) = R(8) + 8;
                        gm_set_u32(R(7) + 4004, R(6));
                        gm_set_u32(R(7) + 4008, R(5));
                        gm_set_u32(R(7) + 4012, R(4));
                        gm_set_u32(R(7) + 4016, R(3));
                        gm_set_u32(R(7) + 4020, R(0));
                        R(7) = R(7) + 32;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
        R(0) = R(25) - R(8);
        R(3) = R(23) + R(3);
        ctx->ctr = R(0);
        if (CMPS(R(8), R(25)) < 0) {
            for (;;) {
                gm_set_u32(R(3) + 3992, R(8));
                R(3) = R(3) + 4;
                R(8) = R(8) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(0) = gm_u32(R(29) + 48);
    R(9) = R(29) + 48;
    gm_set_u32(R(23) + 1832, R(0));
    R(8) = R(29) + 64;
    { uint32_t ea_ = (R(28) + 16); FU(4) = ld64(base, ea_); }
    R(4) = R(23);
    R(0) = gm_u32(R(9) + 4);
    R(3) = R(23) + 492;
    LFS(3, R(28) + 8);
    R(5) = R(23) + 1832;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFS(2, R(23) + 220);
    R(7) = R(23) + 1848;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(6) = 0;
    LFS(1, R(23) + 224);
    FS(0, F(0) - F(4));
    FS(0, F(0) / F(3));
    FS(0, F(0) * F(2));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 44);
    gm_set_u32(R(23) + 1836, R(0));
    R(0) = gm_u32(R(9) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(4));
    FS(0, F(0) / F(3));
    FS(0, F(0) * F(2));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(23) + 1840, R(0));
    R(0) = gm_u32(R(9) + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(4));
    FS(0, F(0) / F(3));
    FS(0, F(0) * F(1));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(23) + 1844, R(0));
    R(0) = gm_u32(R(29) + 64);
    gm_set_u32(R(23) + 1848, R(0));
    R(0) = gm_u32(R(8) + 4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(4));
    FS(0, F(0) / F(3));
    FS(0, F(0) * F(1));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(23) + 1852, R(0));
    R(0) = gm_u32(R(8) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(4));
    FS(0, F(0) / F(3));
    FS(0, F(0) * F(2));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 76);
    gm_set_u32(R(23) + 1856, R(0));
    BL(0x80B3E88Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    LFS(0, R(23) + 224);
    NV_R(24, EN_DATA_DD38);
    LFS(1, R(23) + 220);
    LFS(3, R(24) + 20);
    R(5) = 1;
    LFS(2, R(24) + 16);
    R(0) = 0;
    FS(3, F(3) * F(0));
    LFS(0, R(28) + 0);
    FS(1, F(2) * F(1));
    STFS(R(23) + 800, 0);
    R(3) = R(24) + 2380;
    R(4) = R(24) + 2384;
    STFS(R(23) + 804, 0);
    STFS(R(23) + 792, 1);
    STFS(R(23) + 796, 3);
    gm_set_u8(R(23) + 1792, (uint8_t)R(5));
    gm_set_u8(R(23) + 877, (uint8_t)R(0));
    gm_set_u32(R(23) + 1916, R(0));
    st16(base, (R(23) + 1860), R(0));
    gm_set_u8(R(23) + 1862, (uint8_t)R(0));
    gm_set_u32(R(23) + 1920, R(0));
    st16(base, (R(23) + 1876), R(0));
    gm_set_u32(R(23) + 1804, R(0));
    gm_set_u8(R(23) + 1816, (uint8_t)R(0));
    gm_set_u32(R(23) + 1924, R(5));
    BL(0x80B3E8FCu, hle_fn_800E77C0);
    gm_set_u32(R(23) + 1928, R(3));
    R(3) = 1;
    R(0) = gm_u32(R(24) + 2500);
    gm_set_u32(R(23) + 4288, R(0));
    gm_set_u32(R(23) + 4608, R(0));
    gm_set_u32(R(23) + 4928, R(0));
    gm_set_u32(R(23) + 5248, R(0));
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 128;
}

/* 0x80B3E940: daEnBossKoopa_c::execute (vtable 0x80B7E750 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x80B3E940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B3E96Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1900);
    if (CMPS(R(0), 0) == 0) {
        NV_R(26, 0);
        NV_R(29, EN_DATA_DD38);
        NV_R(28, 0);
        NV_R(27, gm_u32(R(29) + 164));
        NV_R(30, 0x80370000u);
        for (;;) {
            if (CMPS(R(26), R(27)) >= 0) break;
            GM_LOOP();
            R(5) = gm_u32(R(29) + 168);
            R(3) = sp + 8;
            R(4) = R(31) + 1540;
            R(6) = R(30) + 32200;
            BL(0x80B3E9A8u, hle_fn_800E7880);
            LFS(1, sp + 8);
            NV_R(29, R(29) + 12);
            LFS(0, R(31) + AC_POS_X);
            NV_R(26, R(26) + 1);
            R(0) = gm_u32(R(31) + 3988);
            FS(2, F(1) - F(0));
            LFS(1, sp + 12);
            LFS(0, R(31) + AC_POS_Y);
            R(3) = R(0) + R(28);
            NV_R(28, R(28) + 164);
            STFS(R(3) + 28, 2);
            FS(0, F(1) - F(0));
            STFS(R(3) + 32, 0);
        }
    }
    R(0) = gm_u32(R(31) + 1900);
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(31) + 1748);
        R(3) = R(31) + 1748;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3EA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1660);
        R(3) = R(31) + 1660;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3EA18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 1900);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x80B3EA2Cu, hle_fn_4_22BB0);
    }
    R(0) = gm_u32(R(31) + 1900);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x80B3EA40u, hle_fn_4_23BE0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1904);
            R(4) = EN_DATA_DD38;
            LFS(1, R(3) + 172);
            R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(4) + R(5);
            LFS(0, R(4) + 2132);
            R(4) = R(31) + R(5);
            LFS(2, R(4) + 1880);
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 1)) {
                FU(2) = FU(0);
            }
            R(0) = gm_u8(R(31) + 1816);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(31) + 1820);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 0)) {
                    FU(2) = FU(0);
                }
                STFS(R(31) + 1820, 2);
            } else {
                LFS(1, R(3) + 172);
                LFS(0, R(31) + AC_POS_X);
                R(4) = EN_DATA_DD38;
                R(3) = R(4) + R(5);
                FS(0, F(1) - F(0));
                LFS(1, R(3) + 2116);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 1)) {
                    R(0) = gm_u32(R(31) + 1908);
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) != 0) {
                            R(3) = 1;
                            R(0) = 3;
                            STFS(R(31) + 1820, 2);
                            gm_set_u8(R(31) + 1816, (uint8_t)R(3));
                            gm_set_u32(R(31) + 1908, R(0));
                        }
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 912);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3EB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B3EB10u, hle_fn_4_23590);
    R(3) = R(31);
    BL(0x80B3EB18u, hle_fn_4_238D0);
    R(5) = gm_u32(R(31) + 1808);
    R(3) = EN_DATA_DD38;
    R(4) = 0;
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + 1808, R(0));
    R(3) = gm_u32(R(3) + 1056);
    cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 5)) {
        R(11) = sp + 48;
        R(3) = 1;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
    R(6) = R(3) - 8;
    if (CR_BIT(ctx, 1)) {
        R(7) = 0;
        if (!CR_BIT(ctx, 4)) {
            R(5) = 0x80000000u;
            R(0) = R(5) - 2;
            if (CMPS(R(3), R(0)) <= 0) {
                R(7) = 1;
            }
        }
        if (CMPS(R(7), 0) != 0) {
            R(0) = R(6) + 7;
            R(7) = R(31);
            R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
            ctx->ctr = R(0);
            if (CMPS(R(6), 0) > 0) {
                for (;;) {
                    R(5) = gm_u32(R(7) + 3992);
                    R(4) = R(4) + 8;
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 3992, R(0));
                    R(5) = gm_u32(R(7) + 3996);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 3996, R(0));
                    R(5) = gm_u32(R(7) + 4000);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4000, R(0));
                    R(5) = gm_u32(R(7) + 4004);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4004, R(0));
                    R(5) = gm_u32(R(7) + 4008);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4008, R(0));
                    R(5) = gm_u32(R(7) + 4012);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4012, R(0));
                    R(5) = gm_u32(R(7) + 4016);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4016, R(0));
                    R(5) = gm_u32(R(7) + 4020);
                    R(0) = R(5) + 1;
                    gm_set_u32(R(7) + 4020, R(0));
                    R(7) = R(7) + 32;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(3) - R(4);
    R(5) = R(31) + R(5);
    ctx->ctr = R(0);
    if (CMPS(R(4), R(3)) < 0) {
        for (;;) {
            R(3) = gm_u32(R(5) + 3992);
            R(0) = R(3) + 1;
            gm_set_u32(R(5) + 3992, R(0));
            R(5) = R(5) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x80B3EC40: daEnBossKoopa_c::postExecute (vtable 0x80B7E750 + 0x28) */
static void en_postExecute(GM_CTX) {
    I2_FN(0x80B3EC40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 2)) {
        NV_R(29, 0);
        R(3) = EN_DATA_DD38;
        NV_R(31, 0);
        NV_R(30, gm_u32(R(3) + 164));
        for (;;) {
            if (CMPS(R(29), R(30)) >= 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(27) + 3988);
            R(3) = R(0) + R(31);
            BL(0x80B3EC88u, hle_clear__13ActivePhysicsFv);
            NV_R(31, R(31) + 164);
            NV_R(29, R(29) + 1);
        }
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x80B3ECA4u, hle_fn_80098900);
    R(11) = sp + 32;
}

/* 0x80B3ECC0: not read further (by use): calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 220, + 224, + 228, + 256, + 258 */
static void en_3ecc0(GM_CTX) {
    I2_FN(0x80B3ECC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 28;
    NV_R(30, EN_PROFILE);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 28, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 30, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 48;
    st16(base, sp + 32, R(0));
    BL(0x80B3ED2Cu, hle_fn_80064AF0);
    LFS(1, sp + 48);
    R(3) = R(29) + 124;
    LFS(2, sp + 52);
    LFS(3, sp + 56);
    BL(0x80B3ED40u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 30);
    R(3) = R(29) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B3ED54u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 28);
    R(3) = R(29) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B3ED68u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(29) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B3ED7Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 124;
    BL(0x80B3ED88u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(0, R(29) + 228);
    R(3) = R(29) + 1540;
    LFS(1, R(29) + 224);
    R(4) = sp + 36;
    LFS(2, R(29) + 220);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    BL(0x80B3EDACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1540;
    R(4) = 0;
    BL(0x80B3EDB8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(29) + 1876;
    R(4) = R(30) + 136;
    R(5) = R(30) + 138;
    BL(0x80B3EDC8u, hle_fn_4_22490);
    R(3) = R(30) + 140;
    R(4) = R(30) + 144;
    BL(0x80B3EDD4u, hle_fn_4_5BC0);
    FU(31) = FU(1);
    R(3) = R(29) + 1540;
    BL(0x80B3EDE0u, hle_fn_80168400);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, 0);
    NV_R(29, gm_u32(R(29) + 1544));
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 20, R(4));
        R(4) = sp + 20;
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3EE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        NV_R(29, 0);
    }
    R(3) = sp + 24;
    R(4) = R(30) + 148;
    BL(0x80B3EE40u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(29);
    R(3) = sp + 112;
    BL(0x80B3EE50u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 112;
    R(4) = 0;
    BL(0x80B3EE5Cu, hle_fn_8025C470);
    R(0) = gm_u32(R(3) + 0);
    NV_R(31, 0x80B70000u);
    LFS(0, F_0_4648);
    R(4) = R(30) + 160;
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + 24, 31);
    STFS(R(3) + 20, 0);
    R(3) = sp + 24;
    BL(0x80B3EE84u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(29);
    R(3) = sp + 60;
    BL(0x80B3EE94u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 60;
    R(4) = 0;
    BL(0x80B3EEA0u, hle_fn_8025C470);
    R(0) = gm_u32(R(3) + 0);
    LFS(0, R(31) + 17992);
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + 24, 31);
    STFS(R(3) + 20, 0);
}

/* 0x80B3EEE0: not read further (by use): no calls */
static void en_3eee0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = (int16_t)ld16(base, (R(5) + 0));
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 1, (int32_t)R(4), (int32_t)R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80B70000u;
        LFS(1, F_0_4648);
        return;
    }
    if (CR_BIT(ctx, 4)) {
        R(0) = (int16_t)ld16(base, (R(3) + 0));
        if (CMPS(R(0), R(4)) > 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(0), R(5)) >= 0) {
                    R(3) = 0x80B70000u;
                    LFS(1, F_1_4660);
                    return;
                }
                R(3) = R(0) - R(4);
                R(0) = R(5) - R(4);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(3) = 0x80B70000u;
                { uint32_t ea_ = (R(3) + 18008); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80B70000u;
        LFS(1, F_0_4648);
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 0));
    if (CMPS(R(0), R(4)) < 0) {
        if (!CR_BIT(ctx, 6)) {
            if (CMPS(R(0), R(5)) <= 0) {
                R(3) = 0x80B70000u;
                LFS(1, F_1_4660);
                return;
            }
            R(3) = R(0) - R(4);
            R(0) = R(5) - R(4);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = 0x80B70000u;
            { uint32_t ea_ = (R(3) + 18008); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80B70000u;
    LFS(1, F_0_4648);
}

/* 0x80B3EFF0: daEnBossKoopa_c::draw (vtable 0x80B7E750 + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x80B3EFF0u);
    NV_R(31, R(3));
    BL(0x80B3F008u, hle_onDraw__7fBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 1792);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1540);
        R(3) = R(31) + 1540;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3F038u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80B3F050: daEnBossKoopa_c::postDraw (vtable 0x80B7E750 + 0x34) */
static void en_postDraw(GM_CTX) {
    hle_afterDraw__13dStageActor_cFi(ctx, base); return;
}

/* 0x80B3F060: daEnBossKoopa_c::deleteReady (vtable 0x80B7E750 + 0x38) */
static void en_deleteReady(GM_CTX) {
    return;
}

/* 0x80B3F070: daEnBossKoopa_c::doDelete (vtable 0x80B7E750 + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x80B3F070u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DD38;
    NV_R(31, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(4) + 164));
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(28) + 3988);
        R(3) = R(0) + R(31);
        BL(0x80B3F0B4u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        NV_R(29, R(29) + 1);
    }
    R(3) = gm_u32(R(28) + 3988);
    R(4) = ACTIVEPHYSICS___DT;
    BL(0x80B3F0D4u, __destroy_new_array_802DCB10);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B3F100: not read further (by use): no calls */
static void en_3f100(GM_CTX) {
    I2_FN(0x80B3F100u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3F154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 2;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3F174u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B3F190: not read further (by use): no calls */
static void en_3f190(GM_CTX) {
    I2_FN(0x80B3F190u);
    NV_R(30, R(3));
    R(4) = R(30);
    NV_R(31, gm_u32(R(5) + 4));
    R(5) = 3;
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1016);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F1C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 4);
    R(5) = 35;
    R(3) = 1;
    R(0) = rotl32(R(0), 1) & 0x1Eu;
    R(4) = R(30) + R(0);
    st16(base, (R(4) + 1284), R(5));
}

/* 0x80B3F200: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1900 */
static void en_3f200(GM_CTX) {
    R(0) = gm_u32(R(3) + 1900);
    R(5) = R(4);
    R(3) = 261;
    R(6) = 0;
    R(0) = cntlzw(R(0));
    R(7) = 0;
    R(0) = rotl32(R(0), 27) & 0x1u;
    R(4) = (uint32_t)-(int32_t)R(0);
    R(4) = R(4) + 17;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80B3F230: a tail call to fn_4_23EE0 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_3f230(GM_CTX) {
    hle_fn_4_23EE0(ctx, base); return;
}

/* 0x80B3F240: not read further (by use): calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7B10 */
static void en_3f240(GM_CTX) {
    I2_FN(0x80B3F240u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DAB8;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B3F264u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    R(5) = 0x80B70000u;
    R(4) = EN_DATA_DD38;
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(4) + 24);
    R(4) = R(31) + 1660;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B3F294u, hle_fn_800E7B10);
}

/* 0x80B3F2B0: not read further (by use): no calls */
static void en_3f2b0(GM_CTX) {
    R(3) = EN_DATA_DD38;
    R(3) = gm_u32(R(3) + 2452);
}

/* 0x80B3F2C0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_3f2c0(GM_CTX) {
    return;
}

/* 0x80B3F2D0: not read further (by use): calls ScoreSet__11dScoreMng_cFP8dActor_cUliff; fields + 172, + 1348 */
static void en_3f2d0(GM_CTX) {
    I2_FN(0x80B3F2D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    NV_R(31, (int8_t)R(31));
    if (CMPU(R(31), 0x3u) <= 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(4) = R(30);
        R(3) = gm_u32(R(3) - 24496);
        R(6) = R(31);
        R(5) = 6;
        BL(0x80B3F33Cu, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1272;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(10) = 0x80B70000u;
    { uint32_t ea_ = R(10) + 18024; R(9) = ld32(base, ea_); R(10) = ea_; }
    LFS(1, R(30) + AC_POS_X);
    LFS(0, R(29) + 172);
    R(8) = gm_u32(R(10) + 4);
    R(7) = gm_u32(R(10) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(6) = gm_u32(R(10) + 12);
    R(5) = gm_u32(R(10) + 16);
    R(4) = gm_u32(R(10) + 20);
    R(3) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 8, R(9));
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(6));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 28, R(4));
    gm_set_u32(sp + 32, R(3));
    gm_set_u32(sp + 36, R(0));
    if (CR_BIT(ctx, 0)) {
        R(6) = 0;
    } else {
        R(6) = 1;
    }
    LFS(2, sp + 12);
    R(5) = 1;
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(4) = gm_u32(sp + 24);
    R(3) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u8(R(30) + 1074, (uint8_t)R(5));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(4));
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(R(30) + 1068, R(0));
    gm_set_u8(R(30) + 1072, (uint8_t)R(6));
    gm_set_u8(R(30) + 1073, (uint8_t)R(31));
    gm_set_u8(sp + 37, (uint8_t)R(31));
    NV_R(31, gm_u32(sp + 60));
    NV_R(30, gm_u32(sp + 56));
    NV_R(29, gm_u32(sp + 52));
    gm_set_u8(sp + 36, (uint8_t)R(6));
}

/* 0x80B3F430: not read further (by use): no calls */
static void en_3f430(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1270;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B3F450: not read further (by use): calls UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 1348 */
static void en_3f450(GM_CTX) {
    I2_FN(0x80B3F450u);
    gptr sp = gm_frame_sp;
    R(5) = 6;
    NV_R(31, EN_RO_4648);
    NV_R(30, R(3));
    R(3) = 0x80430000u;
    LFS(1, R(31) + 0);
    R(3) = gm_u32(R(3) - 24496);
    R(4) = R(30);
    LFS(2, R(31) + 96);
    BL(0x80B3F48Cu, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1271;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(10) = R(31) + 64;
    R(12) = gm_u32(R(31) + 64);
    R(11) = gm_u32(R(10) + 4);
    R(3) = R(30);
    R(9) = gm_u32(R(10) + 8);
    R(4) = R(30) + AC_POS_X;
    R(8) = gm_u32(R(10) + 12);
    R(7) = gm_u32(R(10) + 16);
    R(6) = gm_u32(R(10) + 20);
    R(5) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 8, R(12));
    gm_set_u32(sp + 12, R(11));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(0));
    BL(0x80B3F4F8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(2, sp + 12);
    R(7) = 1;
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(6) = gm_u32(sp + 24);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    R(0) = gm_u8(sp + 37);
    gm_set_u8(R(30) + 1074, (uint8_t)R(7));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(6));
    gm_set_u32(R(30) + 1064, R(5));
    gm_set_u32(R(30) + 1068, R(4));
    gm_set_u8(R(30) + 1072, (uint8_t)R(3));
    gm_set_u8(R(30) + 1073, (uint8_t)R(0));
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    gm_set_u8(sp + 36, (uint8_t)R(3));
}

/* 0x80B3F560: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_3f560(GM_CTX) {
    return;
}

/* 0x80B3F570: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void en_3f570(GM_CTX) {
    I2_FN(0x80B3F570u);
    R(3) = 23;
    R(4) = 0;
    BL(0x80B3F588u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 284);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3F598u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B3F5B0: daEnBossKoopa_c::getLookatPos (vtable 0x80B7E750 + 0x70) */
static void en_getLookatPos(GM_CTX) {
    I2_FN(0x80B3F5B0u);
    gptr sp = gm_frame_sp;
    R(5) = 22;
    R(6) = D_80377DC8;
    R(4) = R(4) + 1540;
    NV_R(31, R(3));
    R(3) = sp + 8;
    BL(0x80B3F5DCu, hle_fn_800E7880);
    LFS(1, sp + 12);
    LFS(0, sp + 8);
    STFS(R(31) + 0, 0);
    STFS(R(31) + FB_PARAM, 1);
}

/* 0x80B3F600: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, __construct_array, hle_fn_800E7880, fn_2_5C880, fn_800B2ED0, __destroy_arr ..; fields + 172, + 220, + 916 */
static void en_3f600(GM_CTX) {
    I2_FN(0x80B3F600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 800;
    R(0) = 0x80B70000u;
    NV_R(15, R(3));
    R(3) = R(0);
    R(4) = 0;
    R(3) = R(3) + 17992;
    gm_set_u32(sp + 716, R(3));
    R(3) = 23;
    BL(0x80B3F65Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    gm_set_u32(sp + 712, R(3));
    R(3) = sp + 576;
    R(4) = D_80B215D0;
    NV_R(19, 0);
    R(5) = D_80B1CB60;
    R(6) = 12;
    R(7) = 10;
    BL(0x80B3F684u, __construct_array_802DC9A0);
    R(3) = gm_u32(sp + 716);
    NV_R(23, EN_DATA_DD38);
    NV_R(22, R(15));
    LFS(27, R(3) + 4);
    NV_R(21, R(23));
    NV_R(14, gm_u32(R(23) + 1056));
    NV_R(25, sp + 416);
    NV_R(18, 0);
    NV_R(28, 0x80990000u);
    NV_R(29, 0x809A0000u);
    NV_R(30, 0x809A0000u);
    NV_R(31, 0x809A0000u);
    NV_R(26, 0x80430000u);
    NV_R(27, 1);
    for (;;) {
        if (CMPS(R(18), R(14)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(22) + 3992);
        R(0) = gm_u32(R(21) + 1068);
        if (CMPS(R(3), R(0)) >= 0) {
            NV_R(17, gm_u32(R(21) + 1060));
            R(5) = 0x80370000u;
            R(6) = R(5) + 32200;
            R(3) = sp + 260;
            R(4) = R(15) + 1540;
            R(5) = R(17);
            BL(0x80B3F6F0u, hle_fn_800E7880);
            R(12) = gm_u32(R(15) + 916);
            R(3) = R(15) + 916;
            LFS(1, R(15) + AC_SCALE_X);
            LFS(0, R(21) + 1064);
            R(12) = gm_u32(R(12) + 40);
            FS(29, F(1) * F(0));
            ctx->ctr = R(12);
            { ctx->lr = 0x80B3F710u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = EN_SID_SINK;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B3F728u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = sp + 456;
                R(6) = 12;
                R(4) = D_80B215D0;
                R(5) = D_80B1CB60;
                R(7) = 10;
                BL(0x80B3F758u, __construct_array_802DC9A0);
                FU(3) = FU(29);
                LFS(1, sp + 260);
                LFS(2, sp + 264);
                R(5) = sp + 456;
                R(3) = gm_u32(sp + 712);
                R(4) = 10;
                BL(0x80B3F774u, hle_fn_2_5C880);
                NV_R(24, R(3));
                NV_R(20, sp + 456);
                NV_R(16, 0);
                for (;;) {
                    if (CMPS(R(16), R(24)) >= 0) break;
                    if (CMPS(R(16), 10) >= 0) break;
                    GM_LOOP();
                    cr_cmp_s(ctx, 0, (int32_t)R(19), 10);
                    R(3) = R(19);
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = 10;
                        BL(0x80B3F798u, hle_fn_800B2ED0);
                    }
                    R(0) = ((int32_t)R(3) * 12);
                    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    LFS(2, R(20) + 0);
                    R(4) = sp + 576;
                    LFS(1, R(20) + 4);
                    NV_R(19, R(19) + 1);
                    { uint32_t ea_ = R(4) + R(0); stfs(base, ea_, F(2)); R(4) = ea_; }
                    NV_R(16, R(16) + 1);
                    LFS(0, R(20) + 8);
                    NV_R(20, R(20) + 12);
                    STFS(R(4) + 4, 1);
                    gm_set_u32(R(25) + R(3), R(17));
                    STFS(R(4) + 8, 0);
                }
                R(3) = sp + 456;
                R(4) = D_80B1CB60;
                R(5) = 12;
                R(6) = 10;
                BL(0x80B3F7F4u, __destroy_arr_802DCA98);
            }
            R(0) = gm_u8(R(23) + 2340);
            if (CMPS(R(0), 0) != 0) {
                NV_R(16, 0);
                for (;;) {
                    R(0) = R(16) & 0xFFu;
                    R(3) = gm_u8(R(26) - 25432);
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(27) << s_; }
                    R(0) = R(3) & R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(16);
                        BL(0x80B3F820u, hle_getPlayer__9daPyMng_cFi);
                        NV_R(17, R(3));
                        R(3) = sp + 176;
                        R(4) = R(17);
                        BL(0x80B3F830u, hle_Actor_GetVec3WithValuesAdded);
                        R(4) = R(17);
                        R(3) = sp + 164;
                        BL(0x80B3F83Cu, hle_Actor_GetVec3WithValuesAdded);
                        LFS(2, sp + 264);
                        LFS(0, sp + 168);
                        LFS(1, sp + 260);
                        FS(2, F(2) - F(0));
                        LFS(0, sp + 176);
                        FS(1, F(1) - F(0));
                        STFS(sp + 52, 2);
                        FS(0, F(2) * F(2));
                        STFS(sp + 48, 1);
                        FS(1, F(1) * F(1));
                        FS(1, F(1) + F(0));
                        BL(0x80B3F86Cu, hle_fn_802E8868);
                        F(0) = frsp(F(1));
                        cr_fcmp(ctx, 0, F(0), F(29));
                        if (!CR_BIT(ctx, 1)) {
                            R(12) = gm_u32(R(17) + 96);
                            R(3) = R(17);
                            R(12) = gm_u32(R(12) + 980);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80B3F88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(17) + 96);
                                R(3) = R(17);
                                R(4) = R(15);
                                R(5) = 3;
                                R(12) = gm_u32(R(12) + 1016);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80B3F8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            } else {
                                R(12) = gm_u32(R(17) + 96);
                                R(3) = R(17);
                                R(4) = R(15);
                                R(5) = 1;
                                R(12) = gm_u32(R(12) + 1012);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80B3F8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    }
                    NV_R(16, R(16) + 1);
                    if (CMPS(R(16), 4) >= 0) break;
                    GM_LOOP();
                }
            }
            R(3) = 2;
            R(4) = 0;
            BL(0x80B3F8E8u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(16, R(3));
            if (!CR_BIT(ctx, 2)) {
                for (;;) {
                    if (CMPS(R(16), 0) == 0) break;
                    GM_LOOP();
                    R(4) = R(16);
                    R(3) = sp + 152;
                    BL(0x80B3F904u, hle_Actor_GetVec3WithValuesAdded);
                    R(4) = R(16);
                    R(3) = sp + 140;
                    BL(0x80B3F910u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(2, sp + 264);
                    LFS(0, sp + 144);
                    LFS(1, sp + 260);
                    FS(2, F(2) - F(0));
                    LFS(0, sp + 152);
                    FS(1, F(1) - F(0));
                    STFS(sp + 44, 2);
                    FS(0, F(2) * F(2));
                    STFS(sp + 40, 1);
                    FS(1, F(1) * F(1));
                    FS(1, F(1) + F(0));
                    BL(0x80B3F940u, hle_fn_802E8868);
                    F(0) = frsp(F(1));
                    cr_fcmp(ctx, 0, F(0), F(29));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = ld16(base, (R(16) + 8));
                        if (CMPU(R(0), 0x113u) == 0) {
                            LFS(0, R(16) + 180);
                            cr_fcmp(ctx, 0, F(27), F(0));
                            if (CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(16) + 916);
                                R(3) = R(16) + 916;
                                R(4) = R(28) + 28700;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80B3F97Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        } else {
                            if (CMPU(R(0), 0x105u) == 0) {
                                LFS(2, R(15) + AC_POS_X);
                                LFS(1, R(23) + 160);
                                LFS(0, R(16) + 172);
                                FS(1, F(2) + F(1));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    R(12) = gm_u32(R(16) + 916);
                                    R(3) = R(16) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80B3F9B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = R(29) - 22684;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80B3F9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(16) + 916);
                                        R(3) = R(16) + 916;
                                        R(4) = R(29) - 22684;
                                        R(12) = gm_u32(R(12) + 24);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80B3F9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            } else {
                                if (CMPU(R(0), 0x1C9u) == 0) {
                                    LFS(2, R(15) + AC_POS_X);
                                    LFS(1, R(23) + 156);
                                    LFS(0, R(16) + 172);
                                    FS(1, F(2) + F(1));
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 1)) {
                                        R(12) = gm_u32(R(16) + 916);
                                        R(3) = R(16) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80B3FA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = R(30) - 18416;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80B3FA3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            R(12) = gm_u32(R(16) + 916);
                                            R(3) = R(16) + 916;
                                            R(4) = R(30) - 18416;
                                            R(12) = gm_u32(R(12) + 24);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x80B3FA64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        }
                                    }
                                } else {
                                    if (CMPU(R(0), 0x1B0u) == 0) {
                                        LFS(2, R(15) + AC_POS_X);
                                        LFS(1, R(23) + 156);
                                        LFS(0, R(16) + 172);
                                        FS(1, F(2) + F(1));
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 1)) {
                                            R(12) = gm_u32(R(16) + 916);
                                            R(3) = R(16) + 916;
                                            R(12) = gm_u32(R(12) + 40);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x80B3FA9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            R(12) = gm_u32(R(3) + 0);
                                            R(4) = R(31) - 18888;
                                            R(12) = gm_u32(R(12) + 20);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x80B3FAB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            R(0) = (uint32_t)-(int32_t)R(3);
                                            R(0) = R(0) | R(3);
                                            R(0) = rotl32(R(0), 1) & 0x1u;
                                            CR0(ctx, R(0));
                                            if (CR_BIT(ctx, 2)) {
                                                R(12) = gm_u32(R(16) + 916);
                                                R(3) = R(16) + 916;
                                                R(4) = R(31) - 18888;
                                                R(12) = gm_u32(R(12) + 24);
                                                ctx->ctr = R(12);
                                                { ctx->lr = 0x80B3FAD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    R(4) = R(16);
                    R(3) = 2;
                    BL(0x80B3FAE4u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
                    NV_R(16, R(3));
                }
            }
            R(0) = 0;
            gm_set_u32(R(22) + 3992, R(0));
        }
        NV_R(22, R(22) + 4);
        NV_R(21, R(21) + 12);
        NV_R(18, R(18) + 1);
    }
    NV_R(18, sp + 368);
    R(3) = EN_DATA_DD38;
    NV_R(16, R(15));
    NV_R(25, gm_u32(R(3) + 2500));
    NV_R(20, R(18));
    NV_R(26, gm_u32(R(3) + 2508));
    NV_R(17, R(15) + 4296);
    NV_R(21, R(15) + 4312);
    NV_R(22, 0);
    NV_R(14, 0x80B80000u);
    for (;;) {
        R(3) = gm_u32(R(16) + 4288);
        R(0) = R(3) + 1;
        gm_set_u32(R(16) + 4288, R(0));
        if (CMPS(R(0), R(25)) < 0) {
            R(5) = gm_u32(R(16) + 4292);
            R(6) = R(17);
            R(3) = sp + 128;
            R(4) = R(15) + 1540;
            BL(0x80B3FB60u, hle_fn_800E7880);
            LFS(0, sp + 128);
            STFS(R(18) + 0, 0);
            LFS(0, sp + 132);
            STFS(R(18) + 4, 0);
            LFS(0, sp + 136);
            STFS(R(18) + 8, 0);
            R(0) = gm_u32(R(16) + 4308);
            if (CMPS(R(0), R(26)) >= 0) {
                R(12) = gm_u32(R(21) + 0);
                R(3) = R(21);
                R(6) = R(20);
                R(4) = R(14) - 9484;
                R(12) = gm_u32(R(12) + 160);
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B3FBACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(22, R(22) + 1);
        NV_R(17, R(17) + 320);
        cr_cmp_s(ctx, 0, (int32_t)R(22), 4);
        NV_R(18, R(18) + 12);
        NV_R(20, R(20) + 12);
        NV_R(21, R(21) + 320);
        NV_R(16, R(16) + 320);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(sp + 716);
    NV_R(18, EN_DATA_DD38);
    LFS(0, R(15) + AC_SCALE_X);
    LFS(29, R(3) + 24);
    NV_R(20, sp + 576);
    NV_R(27, gm_u32(R(18) + 2512));
    NV_R(21, sp + 416);
    FS(28, F(29) / F(0));
    LFS(27, R(18) + 2504);
    LFS(30, R(3) + 0);
    NV_R(22, R(25) - R(27));
    { uint32_t ea_ = (R(3) + 16); FU(31) = ld64(base, ea_); }
    NV_R(28, 0);
    NV_R(17, 0x43300000u);
    NV_R(16, -1);
    NV_R(14, 1);
    NV_R(31, 4);
    for (int again_5 = 0;; again_5 = 1) {   /* (entered at its test: the first pass skips the head) */
        if (again_5) {
            NV_R(23, R(15));
            NV_R(24, sp + 368);
            NV_R(29, 0);
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(23) + 4288);
                if (CMPS(R(0), R(25)) < 0) {
                    LFS(3, R(20) + 4);
                    R(3) = sp + 248;
                    LFS(2, R(24) + 4);
                    LFS(1, R(20) + 0);
                    LFS(0, R(24) + 0);
                    FS(2, F(3) - F(2));
                    STFS(sp + 256, 30);
                    FS(0, F(1) - F(0));
                    STFS(sp + 252, 2);
                    STFS(sp + 248, 0);
                    BL(0x80B3FC60u, PSVECMag_801C14C0);
                    cr_fcmp(ctx, 0, F(1), F(27));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = ((int32_t)R(30) * 320);
                        NV_R(23, R(15) + R(0));
                        R(0) = gm_u32(R(23) + 4308);
                        if (CMPS(R(0), R(26)) < 0) {
                            R(0) = gm_u8(R(18) + 2516);
                            if (CMPS(R(0), 0) == 0) {
                                R(4) = gm_u32(R(21) + 0);
                                R(3) = R(15) + 1540;
                                R(5) = sp + 320;
                                BL(0x80B3FC98u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
                                R(3) = sp + 320;
                                R(4) = sp + 236;
                                BL(0x80B3FCA4u, hle_fn_8016F130);
                                R(3) = sp + 320;
                                R(4) = sp + 32;
                                BL(0x80B3FCB0u, hle_fn_8016F050);
                                LFS(1, R(20) + 4);
                                R(3) = sp + 224;
                                LFS(0, sp + 240);
                                R(4) = sp + 20;
                                R(0) = (int16_t)ld16(base, sp + 34);
                                FS(2, F(1) - F(0));
                                LFS(1, R(20) + 0);
                                LFS(0, sp + 236);
                                R(0) = (uint32_t)-(int32_t)R(0);
                                STFS(sp + 228, 2);
                                FS(0, F(1) - F(0));
                                STFS(sp + 232, 30);
                                STFS(sp + 224, 0);
                                st16(base, sp + 20, R(0));
                                BL(0x80B3FCECu, hle_fn_80170B40);
                                R(0) = (int16_t)ld16(base, sp + 32);
                                R(3) = sp + 224;
                                R(4) = sp + 16;
                                R(0) = (uint32_t)-(int32_t)R(0);
                                st16(base, sp + 16, R(0));
                                BL(0x80B3FD04u, hle_fn_80170A90);
                                R(4) = gm_u32(R(23) + 4308);
                                R(6) = R(23) + 4296;
                                LFS(0, sp + 224);
                                R(3) = R(4) + 1;
                                R(0) = R(4) ^ 0x80000000u;
                                R(3) = R(3) ^ 0x80000000u;
                                gm_set_u32(sp + 700, R(3));
                                FS(7, F(0) * F(28));
                                LFS(0, sp + 228);
                                gm_set_u32(sp + 696, R(17));
                                R(3) = sp + 80;
                                FS(6, F(0) * F(28));
                                LFS(0, sp + 232);
                                { uint32_t ea_ = sp + 696; FU(1) = ld64(base, ea_); }
                                FS(5, F(0) * F(28));
                                gm_set_u32(sp + 708, R(0));
                                R(4) = R(15) + 1540;
                                FS(2, F(1) - F(31));
                                LFS(0, R(23) + 4296);
                                gm_set_u32(sp + 704, R(17));
                                LFS(1, R(23) + 4300);
                                FS(8, F(29) / F(2));
                                { uint32_t ea_ = sp + 704; FU(3) = ld64(base, ea_); }
                                LFS(2, R(23) + 4304);
                                STFS(sp + 124, 5);
                                STFS(sp + 116, 7);
                                STFS(sp + 120, 6);
                                FS(3, F(3) - F(31));
                                FS(4, F(0) * F(3));
                                FS(1, F(1) * F(3));
                                FS(0, F(2) * F(3));
                                STFS(sp + 212, 4);
                                FS(3, F(4) + F(7));
                                FS(2, F(1) + F(6));
                                STFS(sp + 216, 1);
                                FS(1, F(0) + F(5));
                                FS(5, F(3) * F(8));
                                STFS(sp + 220, 0);
                                FS(4, F(2) * F(8));
                                STFS(R(23) + 4296, 5);
                                FS(0, F(1) * F(8));
                                STFS(R(23) + 4300, 4);
                                STFS(R(23) + 4304, 0);
                                STFS(sp + 104, 3);
                                R(5) = gm_u32(R(23) + 4292);
                                STFS(sp + 108, 2);
                                STFS(sp + 112, 1);
                                STFS(sp + 92, 5);
                                STFS(sp + 96, 4);
                                STFS(sp + 100, 0);
                                BL(0x80B3FDD0u, hle_fn_800E7880);
                                R(0) = ((int32_t)R(30) * 12);
                                LFS(2, sp + 80);
                                R(3) = sp + 368;
                                LFS(1, sp + 84);
                                LFS(0, sp + 88);
                                { uint32_t ea_ = R(3) + R(0); stfs(base, ea_, F(2)); R(3) = ea_; }
                                STFS(R(3) + 4, 1);
                                STFS(R(3) + 8, 0);
                            }
                            R(0) = gm_u32(R(23) + 4288);
                            R(3) = R(0) - R(27);
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) & ~R(3);
                            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
                            R(0) = R(3) & R(0);
                            gm_set_u32(R(23) + 4288, R(0));
                        } else {
                            gm_set_u32(R(23) + 4288, R(16));
                        }
                        R(3) = gm_u32(R(23) + 4308);
                        NV_R(29, 1);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(23) + 4308, R(0));
                        break;
                    }
                }
                NV_R(30, R(30) + 1);
                NV_R(24, R(24) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                NV_R(23, R(23) + 320);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            if (CMPS(R(29), 0) == 0) {
                R(3) = R(15);
                NV_R(23, 0);
                ctx->ctr = R(31);
                for (;;) {
                    R(0) = gm_u32(R(3) + 4288);
                    if (CMPS(R(0), R(25)) >= 0) {
                        R(4) = gm_u32(R(21) + 0);
                        R(3) = R(15) + 1540;
                        R(5) = sp + 272;
                        BL(0x80B3FE6Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
                        R(3) = sp + 272;
                        R(4) = sp + 200;
                        BL(0x80B3FE78u, hle_fn_8016F130);
                        R(3) = sp + 272;
                        R(4) = sp + 24;
                        BL(0x80B3FE84u, hle_fn_8016F050);
                        LFS(1, R(20) + 4);
                        R(3) = sp + 188;
                        LFS(0, sp + 204);
                        R(4) = sp + 12;
                        R(0) = (int16_t)ld16(base, sp + 26);
                        FS(2, F(1) - F(0));
                        LFS(1, R(20) + 0);
                        LFS(0, sp + 200);
                        R(0) = (uint32_t)-(int32_t)R(0);
                        STFS(sp + 192, 2);
                        FS(0, F(1) - F(0));
                        STFS(sp + 196, 30);
                        STFS(sp + 188, 0);
                        st16(base, sp + 12, R(0));
                        BL(0x80B3FEC0u, hle_fn_80170B40);
                        R(0) = (int16_t)ld16(base, sp + 24);
                        R(3) = sp + 188;
                        R(4) = sp + 8;
                        R(0) = (uint32_t)-(int32_t)R(0);
                        st16(base, sp + 8, R(0));
                        BL(0x80B3FED8u, hle_fn_80170A90);
                        R(5) = ((int32_t)R(23) * 320);
                        R(0) = gm_u32(R(21) + 0);
                        R(3) = sp + 56;
                        R(4) = R(15) + 1540;
                        R(5) = R(15) + R(5);
                        gm_set_u32(R(5) + 4308, R(14));
                        R(6) = R(5) + 4296;
                        gm_set_u32(R(5) + 4288, R(22));
                        gm_set_u32(R(5) + 4292, R(0));
                        LFS(0, sp + 188);
                        LFS(1, sp + 196);
                        FS(2, F(0) * F(28));
                        LFS(0, sp + 192);
                        FS(1, F(1) * F(28));
                        FS(0, F(0) * F(28));
                        STFS(R(5) + 4296, 2);
                        STFS(R(5) + 4300, 0);
                        STFS(R(5) + 4304, 1);
                        STFS(sp + 68, 2);
                        R(5) = gm_u32(R(5) + 4292);
                        STFS(sp + 72, 0);
                        STFS(sp + 76, 1);
                        BL(0x80B3FF34u, hle_fn_800E7880);
                        R(0) = ((int32_t)R(23) * 12);
                        LFS(2, sp + 56);
                        R(3) = sp + 368;
                        LFS(1, sp + 60);
                        LFS(0, sp + 64);
                        { uint32_t ea_ = R(3) + R(0); stfs(base, ea_, F(2)); R(3) = ea_; }
                        STFS(R(3) + 4, 1);
                        STFS(R(3) + 8, 0);
                        break;
                    }
                    R(3) = R(3) + 320;
                    NV_R(23, R(23) + 1);
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
            NV_R(20, R(20) + 12);
            NV_R(21, R(21) + 4);
            NV_R(28, R(28) + 1);
        }
        if (CMPS(R(28), R(19)) < 0) {
            if (CMPS(R(28), 10) < 0) { GM_LOOP(); continue; }
        }
        R(3) = sp + 576;
        R(4) = D_80B1CB60;
        R(5) = 12;
        R(6) = 10;
        BL(0x80B3FF98u, __destroy_arr_802DCA98);
        R(11) = sp + 800;
        return;
    }
}

/* 0x80B3FFE0: not read further (by use): calls Actor_GetVec3WithValuesAdded, hle_fn_800E7880, fn_801611C0, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80170980, fn_802E8608 ..; fields + 840, + 1860, + 1862, + 1864, + 1868, + 1872, + 1916 */
static void en_3ffe0(GM_CTX) {
    I2_FN(0x80B3FFE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u8(R(3) + 1862);
    if (CMPS(R(0), 0) != 0) {
        LFS(2, R(3) + 1864);
        NV_R(30, 1);
        LFS(1, R(3) + 1868);
        LFS(0, R(3) + 1872);
        STFS(sp + 84, 2);
        STFS(sp + 88, 1);
        STFS(sp + 92, 0);
    } else {
        R(4) = gm_u32(R(3) + 1916);
        if (CMPS(R(4), 0) != 0) {
            R(3) = sp + 36;
            BL(0x80B4003Cu, hle_Actor_GetVec3WithValuesAdded);
            LFS(2, sp + 36);
            NV_R(30, 1);
            LFS(1, sp + 40);
            LFS(0, sp + 44);
            STFS(sp + 84, 2);
            STFS(sp + 88, 1);
            STFS(sp + 92, 0);
        }
    }
    R(0) = 0;
    R(4) = EN_DATA_DD38;
    R(5) = gm_u32(R(4) + 32);
    R(3) = sp + 72;
    st16(base, sp + 8, R(0));
    R(4) = R(31) + 1540;
    R(6) = D_80377DC8;
    BL(0x80B40080u, hle_fn_800E7880);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, sp + 84);
        LFS(0, sp + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        int skip_6 = 0;
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(31) + 840);
            if (CMPU(R(0), 0x1u) == 0) skip_6 = 1;
        }
        if (!skip_6) {
            LFS(1, sp + 84);
            LFS(0, sp + 72);
            if (!wm_fge(GM_PASS, 1, 0)) {
                skip_7 = 1;
            }
            if (!skip_7) {
                R(0) = gm_u8(R(31) + 840);
                if (CMPS(R(0), 0) != 0) {
                    skip_7 = 1;
                }
            }
        }
        if (!skip_7) {
            LFS(2, sp + 84);
            LFS(0, sp + 72);
            LFS(1, sp + 88);
            FS(2, F(2) - F(0));
            LFS(0, sp + 76);
            FS(1, F(1) - F(0));
            FU(0) = FU(2) & ~0x8000000000000000ull;
            F(2) = frsp(F(0));
            BL(0x80B400E8u, hle_fn_801611C0);
            st16(base, sp + 8, R(3));
        }
    }
    R(3) = (int16_t)ld16(base, sp + 8);
    if (CMPS(R(3), 4096) > 0) {
        R(0) = 4096;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -4096);
        R(0) = -4096;
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(3);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    st16(base, sp + 8, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = EN_DATA_DD38;
        R(0) = gm_u8(R(3) + 48);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31) + 1540;
            R(5) = sp + 144;
            R(4) = 21;
            BL(0x80B40140u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(0, sp + 144);
            R(3) = sp + 60;
            LFS(1, sp + 160);
            LFS(2, sp + 176);
            STFS(sp + 24, 0);
            STFS(sp + 28, 1);
            STFS(sp + 32, 2);
            STFS(sp + 60, 0);
            STFS(sp + 64, 1);
            STFS(sp + 68, 2);
            BL(0x80B4016Cu, hle_fn_80170980);
            R(3) = R(31) + 1540;
            R(5) = sp + 96;
            R(4) = 22;
            BL(0x80B4017Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(0, sp + 96);
            R(3) = sp + 48;
            LFS(1, sp + 112);
            LFS(2, sp + 128);
            STFS(sp + 12, 0);
            STFS(sp + 16, 1);
            STFS(sp + 20, 2);
            STFS(sp + 48, 0);
            STFS(sp + 52, 1);
            STFS(sp + 56, 2);
            BL(0x80B401A8u, hle_fn_80170980);
            LFS(3, sp + 60);
            R(3) = 0x80B70000u;
            LFS(2, sp + 48);
            LFS(1, sp + 64);
            LFS(0, sp + 52);
            FS(2, F(3) * F(2));
            LFS(4, sp + 68);
            FS(0, F(1) * F(0));
            LFS(3, sp + 56);
            LFS(1, F_1_4660);
            FS(3, F(4) * F(3));
            FS(0, F(2) + F(0));
            FS(0, F(3) + F(0));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                R(3) = 0x80B70000u;
                LFS(1, F_M1);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 0)) {
                    FU(1) = FU(0);
                }
            }
            BL(0x80B40204u, fn_802E8608);
            F(1) = frsp(F(1));
            BL(0x80B4020Cu, hle_fn_80161120);
            R(3) = (uint32_t)-(int32_t)R(3);
            R(4) = EN_DATA_DD38;
            R(0) = R(3) + 16384;
            R(3) = (int16_t)ld16(base, (R(4) + 44));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), R(3)) < 0) {
                R(3) = R(3) - R(0);
                R(0) = (int16_t)ld16(base, (R(31) + 1860));
                R(3) = (int16_t)R(3);
                R(0) = R(0) + R(3);
                st16(base, (R(31) + 1860), R(0));
                R(0) = (int16_t)ld16(base, sp + 8);
                R(0) = R(0) + R(3);
                st16(base, sp + 8, R(0));
            }
        }
    }
    R(3) = R(31) + 1860;
    NV_R(30, EN_DATA_DD38);
    R(4) = sp + 8;
    R(5) = (int16_t)ld16(base, (R(30) + 36));
    BL(0x80B40264u, hle_fn_4_126A0);
    st16(base, sp + 8, R(3));
    R(3) = R(31) + 1860;
    LFS(1, R(30) + 40);
    R(4) = sp + 8;
    BL(0x80B40278u, hle_fn_4_23850);
    st16(base, (R(31) + 1860), R(3));
}

/* 0x80B402A0: not read further (by use): no calls; fields + 0 */
static void en_402a0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    LFS(0, F_0_4648);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = (int16_t)ld16(base, (R(3) + 0));
        return;
    }
    R(5) = 0x80B70000u;
    LFS(0, F_1_4660);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(4) + 0));
        return;
    }
    R(5) = (int16_t)ld16(base, (R(3) + 0));
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    R(3) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) - R(5);
    { uint32_t ea_ = (R(3) + 18008); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = R(5) + R(0);
    R(3) = (int16_t)R(0);
}

/* 0x80B40320: not read further (by use): calls hle_fn_800E7880, Actor_GetVec3WithValuesAdded, fn_801611C0, fn_4_126A0; fields + 840, + 1876, + 1920 */
static void en_40320(GM_CTX) {
    I2_FN(0x80B40320u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(6) = D_80377DC8;
    NV_R(31, EN_DATA_DD38);
    NV_R(28, R(3));
    R(3) = sp + 72;
    st16(base, sp + 8, R(0));
    R(4) = R(28) + 1540;
    R(5) = gm_u32(R(31) + 32);
    BL(0x80B40368u, hle_fn_800E7880);
    R(5) = gm_u32(R(31) + 2480);
    R(3) = sp + 60;
    R(4) = R(28) + 1540;
    R(6) = R(31) + 2484;
    BL(0x80B4037Cu, hle_fn_800E7880);
    R(4) = gm_u32(R(28) + 1920);
    NV_R(31, 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = sp + 48;
        NV_R(30, 1);
        NV_R(29, 0);
        BL(0x80B4039Cu, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 48);
        LFS(0, sp + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(28) + 840);
            if (CMPU(R(0), 0x1u) == 0) {
                NV_R(29, 1);
            }
        }
        if (CMPS(R(29), 0) == 0) {
            R(4) = gm_u32(R(28) + 1920);
            R(3) = sp + 36;
            NV_R(29, 0);
            BL(0x80B403D4u, hle_Actor_GetVec3WithValuesAdded);
            LFS(1, sp + 36);
            LFS(0, sp + 72);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(0) = gm_u8(R(28) + 840);
                if (CMPS(R(0), 0) == 0) {
                    NV_R(29, 1);
                }
            }
            if (CMPS(R(29), 0) == 0) {
                NV_R(30, 0);
            }
        }
        if (CMPS(R(30), 0) != 0) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(4) = gm_u32(R(28) + 1920);
        R(3) = sp + 24;
        BL(0x80B40424u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = gm_u32(R(28) + 1920);
        R(3) = sp + 12;
        BL(0x80B40430u, hle_Actor_GetVec3WithValuesAdded);
        LFS(2, sp + 12);
        LFS(0, sp + 60);
        LFS(1, sp + 28);
        FS(2, F(2) - F(0));
        LFS(0, sp + 64);
        FS(1, F(1) - F(0));
        FU(0) = FU(2) & ~0x8000000000000000ull;
        F(2) = frsp(F(0));
        BL(0x80B40454u, hle_fn_801611C0);
        st16(base, sp + 8, R(3));
    }
    R(3) = (int16_t)ld16(base, sp + 8);
    if (CMPS(R(3), 8192) > 0) {
        R(0) = 8192;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -8192);
        R(0) = -8192;
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(3);
        }
    }
    st16(base, sp + 8, R(0));
    R(4) = EN_DATA_DD38;
    R(3) = R(28) + 1876;
    R(5) = (int16_t)ld16(base, (R(4) + 2496));
    R(4) = sp + 8;
    BL(0x80B40498u, hle_fn_4_126A0);
    st16(base, (R(28) + 1876), R(3));
}

/* 0x80B404C0: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 1900 */
static void en_404c0(GM_CTX) {
    I2_FN(0x80B404C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80B70000u;
    NV_R(27, R(3));
    LFS(27, F_0_4648);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    FU(28) = FU(27);
    NV_R(31, 1);
    FU(29) = FU(27);
    FU(31) = FU(27);
    FU(30) = FU(27);
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(30) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        int skip_10 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80B40544u, hle_getPlayer__9daPyMng_cFi);
            R(0) = gm_u32(R(27) + 1900);
            LFS(1, R(3) + 172);
            LFS(0, R(27) + AC_POS_X);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            FS(0, F(1) - F(0));
            int skip_9 = 0;
            if (!CR_BIT(ctx, 2)) {
                skip_9 = 1;
            }
            if (!skip_9) {
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                int skip_8 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (wm_fge(GM_PASS, 0, 28)) {
                        cr_fcmp(ctx, 0, F(27), F(28));
                        if (CR_BIT(ctx, 0)) {
                            skip_8 = 1;
                        }
                    }
                    if (!skip_8) {
                        if (wm_fge(GM_PASS, 0, 29)) {
                            if (wm_fge(GM_PASS, 27, 29)) {
                                cr_fcmp(ctx, 0, F(0), F(27));
                                if (CR_BIT(ctx, 0)) {
                                    skip_8 = 1;
                                }
                            }
                        }
                        if (!skip_8) {
                            cr_fcmp(ctx, 0, F(0), F(30));
                            if (!CR_BIT(ctx, 0)) {
                                skip_10 = 1;
                            }
                            if (!skip_10) {
                                cr_fcmp(ctx, 0, F(27), F(30));
                                if (!CR_BIT(ctx, 0)) {
                                    skip_10 = 1;
                                }
                                if (!skip_10) {
                                    cr_fcmp(ctx, 0, F(0), F(27));
                                    if (!CR_BIT(ctx, 0)) {
                                        skip_10 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
                if (!skip_10) {
                    FU(27) = FU(0);
                    NV_R(29, R(3));
                }
            } else {
                if (wm_fge(GM_PASS, 0, 31)) {
                    if (CMPS(R(29), 0) != 0) {
                        cr_fcmp(ctx, 0, F(0), F(27));
                        if (!CR_BIT(ctx, 0)) {
                            skip_10 = 1;
                        }
                    }
                    if (!skip_10) {
                        FU(27) = FU(0);
                        NV_R(29, R(3));
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(29);
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[27].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x80B40630: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void en_40630(GM_CTX) {
    I2_FN(0x80B40630u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80B70000u;
    NV_R(27, R(3));
    LFS(30, F_0_4648);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    FU(31) = FU(30);
    NV_R(31, 1);
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(30) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        int skip_11 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80B40690u, hle_getPlayer__9daPyMng_cFi);
            LFS(1, R(3) + 172);
            LFS(0, R(27) + AC_POS_X);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(0), F(31));
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(29), 0) != 0) {
                    cr_fcmp(ctx, 0, F(0), F(30));
                    if (CR_BIT(ctx, 0)) {
                        skip_11 = 1;
                    }
                }
                if (!skip_11) {
                    FU(30) = FU(0);
                    NV_R(29, R(3));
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

/* 0x80B40700: not read further (by use): no calls */
static void en_40700(GM_CTX) {
    R(0) = 4;
    gm_set_u32(R(3) + 1908, R(0));
}

/* 0x80B40710: not read further (by use): no calls; fields + 0, + 96, + 172, + 916, + 1904 */
static void en_40710(GM_CTX) {
    I2_FN(0x80B40710u);
    R(5) = EN_DATA_DD38;
    NV_R(31, EN_BSS_BD50);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1904);
    LFS(0, R(5) + 2236);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + AC_POS_X);
    R(4) = R(3) + R(0);
    LFS(3, R(5) + 2240);
    LFS(2, R(4) + 1880);
    FS(0, F(0) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40770u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 332;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40784u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B407A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 780;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B407BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 5;
                gm_set_u32(R(30) + 1908, R(0));
                return;
            }
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 908;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B407E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 5;
        gm_set_u32(R(30) + 1908, R(0));
        return;
    }
    FS(0, F(3) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40804u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 332;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40818u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 5;
            gm_set_u32(R(30) + 1908, R(0));
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 780;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40840u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 5;
        gm_set_u32(R(30) + 1908, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B40854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 332;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B40868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1904);
        R(3) = 1;
        gm_set_u8(R(30) + 1816, (uint8_t)R(3));
        R(3) = R(30);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(31) + 844;
        R(5) = R(30) + R(0);
        LFS(0, R(5) + 1880);
        STFS(R(30) + 1820, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B408ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 5;
        gm_set_u32(R(30) + 1908, R(0));
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B408C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 780;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B408D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1904);
        R(3) = 1;
        gm_set_u8(R(30) + 1816, (uint8_t)R(3));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        LFS(0, R(3) + 1880);
        STFS(R(30) + 1820, 0);
    }
    R(0) = 5;
    gm_set_u32(R(30) + 1908, R(0));
}

/* 0x80B40930: not read further (by use): calls fn_800B2ED0, en_404c0, hle_fn_800E77C0, fn_800B2EF0, en_40d50; fields + 96, + 172, + 840, + 1804, + 1888, + 1900, + 1904, + 1908 */
static void en_40930(GM_CTX) {
    I2_FN(0x80B40930u);
    NV_R(31, EN_BSS_BD50);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1900);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 1904);
        R(3) = EN_DATA_DD38;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        NV_R(28, gm_u32(R(3) + 56));
        R(3) = gm_u32(R(3) + 64);
        if (CMPS(R(3), R(28)) > 0) {
            R(0) = R(3) + 1;
            R(3) = R(0) - R(28);
            BL(0x80B40BC0u, hle_fn_800B2ED0);
        } else {
            R(3) = 0;
        }
        R(0) = gm_u32(R(30) + 1908);
        R(4) = R(28) + R(3);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 1804);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 1804, R(0));
                R(3) = R(30);
                R(4) = R(31) + 332;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B40C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            gm_set_u32(R(30) + 1804, R(4));
            R(3) = R(30);
            R(4) = R(31) + 780;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B40C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            gm_set_u32(R(30) + 1804, R(4));
            R(3) = R(30);
            R(4) = R(31) + 844;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B40C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 1908, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 140;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B40C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(30) + 1888);
            R(3) = 1;
            R(0) = 3;
            gm_set_u8(R(30) + 1816, (uint8_t)R(3));
            STFS(R(30) + 1820, 0);
            gm_set_u32(R(30) + 1904, R(3));
            gm_set_u32(R(30) + 1908, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(0) = gm_u32(R(30) + 1904);
            R(3) = EN_DATA_DD38;
            LFS(1, R(30) + AC_POS_X);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(2, R(3) + 2236);
            R(5) = R(30) + R(0);
            LFS(0, R(5) + 1880);
            FS(0, F(2) + F(0));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
                gm_set_u8(R(30) + 1816, (uint8_t)R(0));
                R(3) = R(30);
                R(4) = R(31) + 844;
                LFS(0, R(5) + 1880);
                STFS(R(30) + 1820, 0);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B40CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = R(31) + 908;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B40D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 6;
                gm_set_u32(R(30) + 1908, R(0));
            }
        }
        return;
    }
    R(0) = gm_u8(R(3) + 840);
    NV_R(29, (int8_t)R(0));
    BL(0x80B40980u, hle_fn_4_23A70);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(29, 1);
        } else {
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0);
            }
        }
    }
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(29), R(0)) != 0) {
        R(0) = 0;
        gm_set_u32(R(30) + 1924, R(0));
        R(3) = R(30);
        R(4) = R(31) + 204;
        gm_set_u8(R(30) + 840, (uint8_t)R(29));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B409DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(30) + 1924);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1924, R(0));
        R(3) = R(30);
        R(4) = R(31) + 268;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(30) + 1928);
    if (CMPS(R(3), 0) <= 0) {
        R(0) = 1;
        R(4) = EN_DATA_DD38;
        gm_set_u32(R(30) + 1924, R(0));
        R(3) = R(4) + 2380;
        R(4) = R(4) + 2384;
        BL(0x80B40B68u, hle_fn_800E77C0);
        gm_set_u32(R(30) + 1928, R(3));
        R(3) = R(30);
        R(4) = R(31) + 524;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(3) - 1;
    R(3) = 1;
    gm_set_u32(R(30) + 1924, R(3));
    gm_set_u32(R(30) + 1928, R(0));
    BL(0x80B40A30u, hle_fn_800B2EF0);
    R(3) = 0x80B70000u;
    FU(31) = FU(1);
    LFS(30, F_0_4648);
    R(3) = R(30);
    NV_R(29, gm_u8(R(30) + 840));
    NV_R(28, 4);
    BL(0x80B40A4Cu, hle_fn_4_24300);
    R(0) = (int8_t)R(3);
    R(0) = R(0) - R(29);
    R(0) = cntlzw(R(0));
    R(3) = EN_DATA_DD38;
    R(0) = rotl32(R(0), 31) & 0x7FFFFFF0u;
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 2348);
    FS(30, F(30) + F(0));
    cr_fcmp(ctx, 0, F(30), F(31));
    int skip_12 = 0;
    if (CR_BIT(ctx, 1)) {
        NV_R(28, 0);
        skip_12 = 1;
    }
    if (!skip_12) {
        LFS(0, R(3) + 2352);
        FS(30, F(30) + F(0));
        cr_fcmp(ctx, 0, F(30), F(31));
        if (CR_BIT(ctx, 1)) {
            NV_R(28, 1);
            skip_12 = 1;
        }
        if (!skip_12) {
            LFS(0, R(3) + 2356);
            FS(30, F(30) + F(0));
            cr_fcmp(ctx, 0, F(30), F(31));
            if (CR_BIT(ctx, 1)) {
                NV_R(28, 2);
                skip_12 = 1;
            }
            if (!skip_12) {
                LFS(0, R(3) + 2360);
                FS(30, F(30) + F(0));
                cr_fcmp(ctx, 0, F(30), F(31));
                if (CR_BIT(ctx, 1)) {
                    NV_R(28, 3);
                }
            }
        }
    }
    if (CMPS(R(28), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 332;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(28), 1) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 396;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(28), 2) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 460;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B40B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 76;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B40B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B40D50: not read further (by use): calls fn_800B30C0; fields + 172, + 840, + 1900 */
static void en_40d50(GM_CTX) {
    I2_FN(0x80B40D50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1900);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 840);
        if (CMPU(R(0), 0x1u) == 0) {
            R(3) = EN_DATA_DD38;
            LFS(31, R(3) + 1956);
        } else {
            R(3) = EN_DATA_DD38;
            LFS(31, R(3) + 1960);
        }
        BL(0x80B40DA4u, hle_fn_800B30C0);
        FS(1, F(31) + F(1));
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80B40DF0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0, removeFromList__13ActivePhysicsFv; fields + 288, + 3988 */
static void en_40df0(GM_CTX) {
    I2_FN(0x80B40DF0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 9552;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B40E20u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_0_4648);
    R(3) = R(28) + 1540;
    LFS(2, R(31) + 24);
    R(4) = R(28) + 1604;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B40E4Cu, hle_fn_800E7970);
    R(3) = R(28) + 1536;
    R(4) = R(29) - 9552;
    BL(0x80B40E58u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1540;
    LFS(1, R(30) + 17992);
    R(4) = R(28) + 1704;
    LFS(2, R(31) + 24);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B40E7Cu, hle_fn_800E79F0);
    NV_R(30, gm_u32(R(31) + 164));
    NV_R(31, 0);
    NV_R(29, 0);
    for (;;) {
        if (CMPS(R(31), R(30)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(28) + 3988);
        R(3) = R(0) + R(29);
        BL(0x80B40E98u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(29, R(29) + 164);
        NV_R(31, R(31) + 1);
    }
    R(0) = gm_u32(R(28) + AC_PROPERTIES);
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u32(R(28) + AC_PROPERTIES, R(0));
}

/* 0x80B40EE0: not read further (by use): calls en_404c0; fields + 1540, + 1704 */
static void en_40ee0(GM_CTX) {
    I2_FN(0x80B40EE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B40F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1704);
    R(3) = R(31) + 1704;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B40F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B40F24u, hle_fn_4_23A70);
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    gm_set_u32(R(31) + 1920, R(3));
    gm_set_u8(R(31) + 1862, (uint8_t)R(0));
}

/* 0x80B40F50: not read further (by use): calls ActivePhysics_AddToList; fields + 3988 */
static void en_40f50(GM_CTX) {
    I2_FN(0x80B40F50u);
    R(4) = EN_DATA_DD38;
    NV_R(31, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(4) + 164));
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(28) + 3988);
        R(3) = R(0) + R(31);
        BL(0x80B40F94u, hle_ActivePhysics_AddToList);
        NV_R(31, R(31) + 164);
        NV_R(29, R(29) + 1);
    }
}

/* 0x80B40FD0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0 */
static void en_40fd0(GM_CTX) {
    I2_FN(0x80B40FD0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 9468;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B41000u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_5_46B0);
    R(3) = R(28) + 1540;
    LFS(2, R(31) + 24);
    R(4) = R(28) + 1604;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B4102Cu, hle_fn_800E7970);
    R(3) = R(28) + 1536;
    R(4) = R(29) - 9468;
    BL(0x80B41038u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1540;
    LFS(1, R(30) + 18096);
    R(4) = R(28) + 1704;
    LFS(2, R(31) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B4105Cu, hle_fn_800E79F0);
    R(0) = 0;
    gm_set_u32(R(28) + 1916, R(0));
    gm_set_u32(R(28) + 1920, R(0));
    gm_set_u8(R(28) + 1862, (uint8_t)R(0));
    gm_set_u32(R(28) + 1912, R(0));
}

/* 0x80B41090: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv, fn_800D8960, hle_fn_800E7880, fn_800D8A80, isAnimationDone__Q23m3d6fanm_cFv, en_40930; fields + 1348, + 1704, + 1900, + 1912, + 3712 */
static void en_41090(GM_CTX) {
    I2_FN(0x80B41090u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B410C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1704);
    R(3) = R(31) + 1704;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B410DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    R(4) = EN_DATA_DD38;
    NV_R(29, gm_u32(R(4) + 2388));
    BL(0x80B410F0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    if (CMPS(R(29), R(0)) == 0) {
        R(0) = gm_u32(R(31) + 1900);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            R(4) = 7;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            BL(0x80B41128u, hle_fn_800D8960);
        }
        R(3) = sp + 44;
        NV_R(30, EN_DATA_DD38);
        R(4) = R(31) + 1540;
        R(6) = R(30) + 2424;
        R(5) = 49;
        BL(0x80B41144u, hle_fn_800E7880);
        R(0) = gm_u32(R(31) + 1900);
        R(3) = R(31) + 3712;
        R(6) = sp + 44;
        R(0) = ((int32_t)R(0) * 12);
        R(4) = EN_DATA_DB10;
        R(8) = sp + 32;
        R(5) = 0;
        R(9) = R(30) + R(0);
        R(7) = 0;
        LFS(0, R(9) + 2408);
        LFS(1, R(9) + 2404);
        LFS(2, R(9) + 2400);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        R(12) = gm_u32(R(31) + 3712);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41194u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 1900);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1273;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B411BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(0), 1) == 0) {
                R(12) = gm_u32(R(31) + 1348);
                R(3) = R(31) + 1348;
                R(4) = 1280;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B411E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = R(31) + 1604;
    R(4) = EN_DATA_DD38;
    NV_R(30, gm_u32(R(4) + 2392));
    BL(0x80B411F8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    if (CMPS(R(30), R(0)) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24568);
        BL(0x80B41218u, hle_fn_800D8A80);
    }
    R(3) = R(31) + 1604;
    BL(0x80B41220u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    if (CMPS(R(0), R(29)) >= 0) {
        R(3) = R(31) + 1604;
        BL(0x80B4123Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 60);
        if (CMPS(R(0), R(30)) <= 0) {
            R(3) = sp + 20;
            NV_R(30, EN_DATA_DD38);
            R(4) = R(31) + 1540;
            R(6) = R(30) + 2424;
            R(5) = 49;
            BL(0x80B4126Cu, hle_fn_800E7880);
            R(0) = gm_u32(R(31) + 1900);
            R(3) = R(31) + 3712;
            R(4) = sp + 20;
            R(6) = sp + 8;
            R(0) = ((int32_t)R(0) * 12);
            R(5) = 0;
            R(7) = R(30) + R(0);
            LFS(0, R(7) + 2408);
            LFS(1, R(7) + 2404);
            LFS(2, R(7) + 2400);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            R(12) = gm_u32(R(31) + 3712);
            R(12) = gm_u32(R(12) + 176);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B412B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B412B8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24568);
        BL(0x80B412CCu, hle_fn_800D8A80);
        R(3) = R(31);
        BL(0x80B412D4u, hle_fn_4_23EE0);
    }
}

/* 0x80B412F0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_412f0(GM_CTX) {
    return;
}

/* 0x80B41300: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, en_404c0, removeFromList__13ActivePhysicsFv, hle_fn_800E7880; fields + 176, + 212, + 3988 */
static void en_41300(GM_CTX) {
    I2_FN(0x80B41300u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DB1C;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B41330u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(28) + 1540;
    LFS(2, R(31) + 24);
    R(4) = R(28) + 1604;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B4135Cu, hle_fn_800E7970);
    R(3) = R(28);
    BL(0x80B41364u, hle_fn_4_23A70);
    R(0) = 0;
    gm_set_u32(R(28) + 1916, R(3));
    NV_R(29, 0);
    NV_R(30, 0);
    gm_set_u32(R(28) + 1920, R(3));
    gm_set_u8(R(28) + 1862, (uint8_t)R(0));
    NV_R(31, gm_u32(R(31) + 164));
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(28) + 3988);
        R(3) = R(0) + R(30);
        BL(0x80B41390u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(30, R(30) + 164);
        NV_R(29, R(29) + 1);
    }
    R(3) = sp + 12;
    R(4) = R(28) + 1540;
    R(5) = 20;
    R(6) = D_80377DC8;
    BL(0x80B413B8u, hle_fn_800E7880);
    LFS(2, sp + 16);
    LFS(1, R(28) + 212);
    LFS(0, R(28) + AC_POS_Y);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(28) + AC_POS_Y, 1);
    }
    R(3) = -1;
    R(0) = 0;
    gm_set_u32(R(28) + 1808, R(3));
    gm_set_u32(R(28) + 1912, R(0));
}

/* 0x80B41410: not read further (by use): calls fn_4_126A0; fields + 258, + 1348, + 1912 */
static void en_41410(GM_CTX) {
    I2_FN(0x80B41410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41440u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1489;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4145Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = 0x80430000u;
        { uint32_t ea_ = R(5) - 15968; R(4) = ld8(base, ea_); R(5) = ea_; }
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(8) = EN_DATA_DD38;
        R(0) = gm_u8(R(5) + 0);
        R(6) = (int8_t)R(4);
        R(7) = (int16_t)ld16(base, (R(8) + 8));
        R(3) = R(31) + AC_ANGLE_Y;
        R(5) = (int16_t)ld16(base, (R(8) + 10));
        R(0) = (int8_t)R(0);
        R(6) = ((int32_t)R(7) * (int32_t)R(6));
        R(4) = sp + 8;
        st16(base, sp + 8, R(6));
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(5) = (int16_t)R(0);
        BL(0x80B414A4u, hle_fn_4_126A0);
        st16(base, (R(31) + AC_ANGLE_Y), R(3));
        R(0) = (int16_t)R(3);
        R(3) = (int16_t)ld16(base, sp + 8);
        if (CMPS(R(3), R(0)) != 0) {
            return;
        }
        R(0) = 1;
        st16(base, (R(31) + AC_ANGLE_Y), R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B414D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1489;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B414F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B41510: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_41510(GM_CTX) {
    return;
}

/* 0x80B41520: not read further (by use): calls en_404c0 */
static void en_41520(GM_CTX) {
    I2_FN(0x80B41520u);
    NV_R(31, R(3));
    BL(0x80B41538u, hle_fn_4_23A70);
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    gm_set_u32(R(31) + 1920, R(3));
    gm_set_u8(R(31) + 1862, (uint8_t)R(0));
    gm_set_u32(R(31) + 1912, R(0));
}

/* 0x80B41560: probably an effect created; calls querySomething__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi ..; fields + 176, + 796, + 1348, + 1808, + 1912 (by use) */
static void en_effect_1560(GM_CTX) {
    I2_FN(0x80B41560u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B415A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        NV_R(30, EN_DATA_DD38);
        LFS(1, R(30) + 2460);
        BL(0x80B415B8u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(31) + 1536;
        R(4) = EN_DATA_DB28;
        BL(0x80B415D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1540;
        LFS(1, R(30) + 2464);
        R(4) = R(31) + 1604;
        LFS(2, R(30) + 24);
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B415F0u, hle_fn_800E7970);
        R(3) = 0x80B70000u;
        R(0) = 0;
        LFS(0, F_0_4648);
        R(3) = R(31) + 1348;
        gm_set_u32(R(31) + 1916, R(0));
        R(4) = 1490;
        R(5) = 0;
        gm_set_u32(R(31) + 1920, R(0));
        gm_set_u8(R(31) + 1862, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
        STFS(R(31) + AC_SPEED_Y, 0);
        STFS(R(31) + AC_SPEED_Z, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41630u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1274;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4164Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41678u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B41680u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B41688u, hle_doSpriteMovement);
        R(4) = 0x80430000u;
        R(3) = R(31);
        R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(4) = 2;
        LFS(31, R(5) + 60);
        LFS(30, R(5) + 68);
        BL(0x80B416A4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) == 0) {
            LFS(2, R(31) + 796);
            FS(0, F(31) - F(30));
            LFS(1, R(31) + AC_POS_Y);
            FS(1, F(1) + F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
        R(0) = 2;
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(R(3) + 1808);
        R(4) = EN_DATA_DD38;
        R(0) = gm_u32(R(4) + 2468);
        if (CMPS(R(3), R(0)) < 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 21;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 3;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B4170Cu, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1491;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41728u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 3;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        R(5) = gm_u32(R(3) + 1808);
        R(4) = EN_DATA_DD38;
        R(0) = gm_u32(R(4) + 2472);
        if (CMPS(R(5), R(0)) == 0) {
            R(4) = 0x80430000u;
            R(6) = 0x80B70000u;
            R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(4) = 0x80B80000u;
            LFS(2, R(3) + 172);
            R(3) = R(4) - 9416;
            LFS(1, R(7) + 60);
            R(5) = sp + 12;
            LFS(3, R(7) + 64);
            R(4) = 0;
            LFS(0, F_5500_46B4);
            R(6) = 0;
            FS(1, F(1) - F(3));
            STFS(sp + 12, 2);
            R(7) = 0;
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
            BL(0x80B417A4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        }
        R(4) = gm_u32(R(31) + 1808);
        R(3) = EN_DATA_DD38;
        R(0) = gm_u32(R(3) + 2476);
        if (CMPS(R(4), R(0)) >= 0) {
            R(0) = 4;
            gm_set_u32(R(31) + 1912, R(0));
        }
    }
}

/* 0x80B417F0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_417f0(GM_CTX) {
    return;
}

/* 0x80B41800: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7A80 ..; fields + 256, + 258, + 260, + 1348 */
static void en_41800(GM_CTX) {
    I2_FN(0x80B41800u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = 1;
    NV_R(28, 0);
    NV_R(31, 0x80B80000u);
    gm_set_u32(R(3) + 1900, R(0));
    NV_R(27, R(3));
    gm_set_u32(R(3) + 1904, R(28));
    R(4) = R(31) - 9400;
    R(3) = R(3) + 1536;
    BL(0x80B41840u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(29, 0x80B70000u);
    NV_R(30, EN_DATA_DD38);
    gm_set_u32(sp + 20, R(3));
    LFS(1, F_0_4648);
    R(3) = R(27) + 1540;
    LFS(2, R(30) + 24);
    R(4) = R(27) + 1604;
    R(5) = sp + 20;
    R(6) = 1;
    BL(0x80B4186Cu, hle_fn_800E7970);
    R(3) = R(27) + 1536;
    R(4) = R(31) - 9400;
    BL(0x80B41878u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(27) + 1540;
    LFS(1, R(29) + 17992);
    R(4) = R(27) + 1704;
    LFS(2, R(30) + 24);
    R(5) = sp + 16;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B4189Cu, hle_fn_800E79F0);
    NV_R(31, 0x80B80000u);
    R(3) = R(27) + 1536;
    R(4) = R(31) - 9532;
    BL(0x80B418ACu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27) + 1540;
    LFS(1, R(29) + 17992);
    R(4) = R(27) + 1748;
    LFS(2, R(30) + 24);
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B418D0u, hle_fn_800E7A80);
    R(3) = R(27) + 1536;
    R(4) = R(31) - 9532;
    BL(0x80B418DCu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1540;
    LFS(1, R(29) + 17992);
    R(4) = R(27) + 1660;
    LFS(2, R(30) + 24);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80B41900u, hle_fn_800E7B10);
    gm_set_u32(R(27) + 1916, R(28));
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_8042C1A0);
    NV_R(31, 0x80430000u);
    gm_set_u32(R(27) + 1920, R(28));
    LFS(2, R(29) + 17992);
    R(3) = (int8_t)R(0);
    gm_set_u8(R(27) + 1862, (uint8_t)R(28));
    LFS(3, R(30) + 4);
    STFS(R(27) + AC_SCALE_X, 3);
    STFS(R(27) + AC_SCALE_Y, 3);
    STFS(R(27) + AC_SCALE_Z, 3);
    LFS(0, R(30) + 12);
    FS(0, F(3) * F(0));
    STFS(R(27) + 208, 2);
    STFS(R(27) + 212, 0);
    STFS(R(27) + 216, 2);
    gm_set_u8(R(27) + 840, (uint8_t)R(28));
    R(0) = (int16_t)ld16(base, (R(30) + 8));
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    st16(base, (R(27) + AC_ANGLE_X), R(28));
    st16(base, (R(27) + AC_ANGLE_Z), R(28));
    st16(base, (R(27) + AC_ANGLE_Y), R(0));
    LFS(1, R(30) + 20);
    LFS(0, R(30) + 16);
    FS(1, F(3) * F(1));
    FS(0, F(3) * F(0));
    STFS(R(27) + 800, 2);
    STFS(R(27) + 804, 2);
    STFS(R(27) + 792, 0);
    STFS(R(27) + 796, 1);
    R(0) = gm_u32(R(30) + 72);
    gm_set_u32(R(27) + 1804, R(0));
    R(3) = gm_u32(QUAKE_P);
    BL(0x80B4198Cu, hle_fn_800D8A80);
    R(3) = gm_u32(R(31) - 24568);
    R(4) = 19;
    R(5) = 3;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B419A4u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
    R(12) = gm_u32(R(27) + 1348);
    R(3) = R(27) + 1348;
    R(4) = 1279;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B419C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80B419C4u, hle_getDispCenterY__8dGameComFv);
    FU(31) = FU(1);
    BL(0x80B419CCu, hle_fn_800B30C0);
    R(3) = 0x80430000u;
    STFS(sp + 32, 1);
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 24;
    STFS(sp + 36, 31);
    R(4) = sp + 32;
    BL(0x80B419E8u, hle_cvtSndObjctPos__6dAudioFRC7mVec2_c);
    R(3) = R(29);
    R(5) = sp + 24;
    R(4) = 1493;
    R(6) = 0;
    BL(0x80B419FCu, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = -1;
    gm_set_u32(R(27) + 1808, R(0));
    gm_set_u32(R(27) + 1912, R(28));
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x80B41A30: not read further (by use): calls fn_800B2ED0, fn_800B2F50, fn_800B2EF0, fn_4_5BC0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, hle_fn_800E7880 ..; fields + 172, + 1348, + 1704, + 1808, + 1900, + 1912, + 2528, + 3712 */
static void en_41a30(GM_CTX) {
    I2_FN(0x80B41A30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(0) = gm_u32(R(3) + 1912);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, EN_RO_4648);
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 160;
        return;
    }
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B41A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1704;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B41A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B80000u;
    R(4) = gm_u32(R(29) + 1808);
    NV_R(27, R(3) - 8904);
    R(0) = gm_u32(R(27) + 2152);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = 0x80430000u;
        NV_R(26, 0);
        R(3) = gm_u32(R(3) - 25088);
        NV_R(28, 0x80990000u);
        LFS(0, R(3) + 60);
        LFS(1, R(3) + 68);
        FS(30, F(0) - F(1));
        for (;;) {
            R(3) = 2;
            BL(0x80B41ACCu, hle_fn_800B2ED0);
            LFS(31, R(27) + 2156);
            NV_R(30, R(3));
            BL(0x80B41AD8u, hle_fn_800B2F50);
            LFS(2, R(27) + 2160);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(29) + AC_POS_X);
            FS(2, F(1) * F(2));
            LFS(3, R(27) + 2164);
            FS(1, F(31) + F(0));
            FS(0, F(3) + F(30));
            FS(1, F(2) + F(1));
            STFS(sp + 108, 0);
            STFS(sp + 104, 1);
            int skip_13 = 0;
            if (CR_BIT(ctx, 2)) {
                LFS(4, R(31) + 112);
                skip_13 = 1;
            }
            if (!skip_13) {
                if (CMPS(R(30), 1) == 0) {
                    LFS(4, R(31) + 116);
                    skip_13 = 1;
                }
                if (!skip_13) {
                    LFS(4, R(31) + 4);
                }
            }
            LFS(0, R(27) + 2172);
            LFS(1, R(27) + 2168);
            LFS(2, R(27) + 2180);
            LFS(3, R(27) + 2176);
            STFS(sp + 112, 4);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            STFS(sp + 16, 3);
            STFS(sp + 20, 2);
            BL(0x80B41B48u, hle_fn_800B2EF0);
            R(3) = sp + 28;
            R(4) = sp + 20;
            BL(0x80B41B54u, hle_fn_4_5BC0);
            FU(31) = FU(1);
            BL(0x80B41B5Cu, hle_fn_800B2EF0);
            R(3) = sp + 24;
            R(4) = sp + 16;
            BL(0x80B41B68u, hle_fn_4_5BC0);
            F(0) = frsp(F(31));
            STFS(sp + 8, 1);
            F(2) = frsp(F(1));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            STFS(sp + 12, 31);
            FU(0) = fctiw_bits(F(0), 1);
            FU(1) = fctiw_bits(F(2), 1);
            { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
            { uint32_t ea_ = sp + 120; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 132);
            R(3) = gm_u32(sp + 124);
            R(0) = (int8_t)R(0);
            R(3) = (int8_t)R(3);
            R(4) = rotl32(R(3), 16) & 0xFFFF0000u;
            R(3) = rotl32(R(0), 8) & 0xFFFFFF00u;
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = R(26) - 1;
                R(0) = cntlzw(R(0));
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            }
            R(0) = R(3) | R(0);
            R(5) = sp + 104;
            R(4) = R(4) | R(0);
            R(3) = 275;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B41BD8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(28) + 28572;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B41BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 2) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = gm_u32(R(29) + 1808);
    NV_R(28, EN_DATA_DD38);
    R(0) = gm_u32(R(28) + 2184);
    NV_R(26, gm_u32(R(28) + 2188));
    if (CMPS(R(3), R(0)) >= 0) {
        if (CMPS(R(3), R(26)) <= 0) {
            R(3) = sp + 92;
            R(4) = R(29) + 1540;
            R(5) = 17;
            R(6) = D_80377DC8;
            BL(0x80B41C34u, hle_fn_800E7880);
            LFS(0, R(31) + 108);
            STFS(sp + 100, 0);
            R(3) = R(29) + 2528;
            R(4) = EN_DATA_DB54;
            R(6) = sp + 92;
            R(12) = gm_u32(R(29) + 2528);
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B41C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(28) + 2204);
            R(3) = R(29) + 2528;
            LFS(1, R(28) + 2200);
            R(4) = sp + 80;
            LFS(2, R(28) + 2196);
            R(5) = 0;
            STFS(sp + 80, 2);
            R(6) = 3;
            STFS(sp + 84, 1);
            STFS(sp + 88, 0);
            R(12) = gm_u32(R(29) + 2528);
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B41CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 2528);
            R(3) = R(29) + 2528;
            LFS(1, R(28) + 2192);
            R(4) = 3;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B41CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(29) + 1808);
            if (CMPS(R(0), R(26)) == 0) {
                R(3) = 0x80430000u;
                R(4) = 20;
                R(3) = gm_u32(R(3) - 24568);
                R(5) = 3;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B41CE4u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
            }
        }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2208);
    if (CMPS(R(4), R(0)) == 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1280;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B41D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(4) = gm_u32(R(3) + 2212);
    NV_R(30, gm_u32(R(3) + 2216));
    cr_cmp_s(ctx, 1, (int32_t)R(0), (int32_t)R(4));
    if (!CR_BIT(ctx, 4)) {
        if (CMPS(R(0), R(30)) <= 0) {
            if (CR_BIT(ctx, 6)) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24568);
                R(0) = gm_u8(R(3) + 56);
                if (CMPS(R(0), 0) != 0) {
                    BL(0x80B41D58u, hle_fn_800D8A80);
                }
                R(3) = 0x80430000u;
                R(4) = 0;
                R(3) = gm_u32(R(3) - 24568);
                R(5) = 3;
                R(6) = 0;
                BL(0x80B41D70u, hle_fn_800D8960);
                R(4) = 0x10000000u;
                R(3) = 121;
                R(4) = R(4) + 1;
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B41D8Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                R(3) = sp + 68;
                NV_R(28, EN_DATA_DD38);
                R(4) = R(29) + 1540;
                R(6) = R(28) + 2424;
                R(5) = 49;
                BL(0x80B41DA8u, hle_fn_800E7880);
                R(0) = gm_u32(R(29) + 1900);
                R(3) = R(29) + 3712;
                R(6) = sp + 68;
                R(0) = ((int32_t)R(0) * 12);
                R(4) = EN_DATA_DB68;
                R(8) = sp + 56;
                R(5) = 0;
                R(9) = R(28) + R(0);
                R(7) = 0;
                LFS(0, R(9) + 2408);
                LFS(1, R(9) + 2404);
                LFS(2, R(9) + 2400);
                STFS(sp + 56, 2);
                STFS(sp + 60, 1);
                STFS(sp + 64, 0);
                R(12) = gm_u32(R(29) + 3712);
                R(12) = gm_u32(R(12) + 160);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B41DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = sp + 44;
            NV_R(28, EN_DATA_DD38);
            R(4) = R(29) + 1540;
            R(6) = R(28) + 2424;
            R(5) = 49;
            BL(0x80B41E14u, hle_fn_800E7880);
            R(0) = gm_u32(R(29) + 1900);
            R(3) = R(29) + 3712;
            R(4) = sp + 44;
            R(6) = sp + 32;
            R(0) = ((int32_t)R(0) * 12);
            R(5) = 0;
            R(7) = R(28) + R(0);
            LFS(0, R(7) + 2408);
            LFS(1, R(7) + 2404);
            LFS(2, R(7) + 2400);
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            R(12) = gm_u32(R(29) + 3712);
            R(12) = gm_u32(R(12) + 176);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B41E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(29) + 1808);
            if (CMPS(R(0), R(30)) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24568);
                BL(0x80B41E70u, hle_fn_800D8A80);
                R(3) = 121;
                R(4) = 0;
                BL(0x80B41E7Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                BL(0x80B41E80u, hle_Delete__7fBase_cFv);
            }
        }
    }
    R(3) = R(29) + 1604;
    BL(0x80B41E88u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 0);
        R(4) = EN_DATA_DD38;
        R(3) = 0x80430000u;
        LFS(2, R(4) + 4);
        STFS(R(29) + AC_SCALE_X, 2);
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 2);
        LFS(1, R(4) + 12);
        FS(1, F(2) * F(1));
        STFS(R(29) + 208, 0);
        STFS(R(29) + 212, 1);
        STFS(R(29) + 216, 0);
        R(3) = gm_u32(R(3) - 24568);
        BL(0x80B41ECCu, hle_fn_800D8A80);
        R(0) = 1;
        gm_set_u32(R(29) + 1912, R(0));
    }
    R(11) = sp + 160;
}

/* 0x80B41F00: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_41f00(GM_CTX) {
    return;
}

/* 0x80B41F10: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0; fields + 1348 */
static void en_41f10(GM_CTX) {
    I2_FN(0x80B41F10u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 9352;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B41F40u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_5_46B0);
    R(3) = R(28) + 1540;
    LFS(2, R(31) + 24);
    R(4) = R(28) + 1604;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B41F6Cu, hle_fn_800E7970);
    R(3) = R(28) + 1536;
    R(4) = R(29) - 9352;
    BL(0x80B41F78u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1540;
    LFS(1, R(30) + 18096);
    R(4) = R(28) + 1704;
    LFS(2, R(31) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B41F9Cu, hle_fn_800E79F0);
    R(0) = 0;
    gm_set_u32(R(28) + 1916, R(0));
    R(3) = R(28) + 1348;
    R(4) = 1281;
    gm_set_u32(R(28) + 1920, R(0));
    R(5) = 0;
    gm_set_u8(R(28) + 1862, (uint8_t)R(0));
    R(12) = gm_u32(R(28) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B41FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = -1;
    R(0) = 3;
    gm_set_u32(R(28) + 1808, R(3));
    gm_set_u32(R(28) + 1912, R(0));
}

/* 0x80B42000: probably an effect created; calls checkWater__5dBc_cFffUcPf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_800D8A80 ..; fields + 172, + 176, + 911, + 1348, + 1704, + 1808, + 1904, + 1912 (by use) */
static void en_effect_2000(GM_CTX) {
    I2_FN(0x80B42000u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(0) = gm_u32(R(3) + 1912);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    NV_R(30, EN_RO_4648);
    NV_R(31, EN_PROFILE);
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 144;
        return;
    }
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B42054u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1704;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B42068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2332);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = 0x80430000u;
        LFS(1, R(29) + AC_POS_X);
        R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = R(29) + 3120;
        LFS(0, R(30) + 108);
        R(4) = R(31) + 308;
        LFS(2, R(5) + 60);
        R(6) = sp + 100;
        STFS(sp + 104, 2);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 100, 1);
        STFS(sp + 108, 0);
        R(12) = gm_u32(R(29) + 3120);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B420C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(29) + 1808);
    R(4) = EN_DATA_DD38;
    R(0) = gm_u32(R(4) + 2248);
    if (CMPS(R(3), R(0)) < 0) {
        R(0) = gm_u32(R(29) + 1904);
        R(3) = R(29) + 3416;
        LFS(1, R(4) + 2144);
        R(4) = R(31) + 328;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(3, R(29) + AC_POS_X);
        R(5) = R(29) + R(0);
        LFS(0, R(30) + 120);
        LFS(2, R(5) + 1892);
        R(6) = sp + 88;
        R(5) = 0;
        R(7) = 0;
        FS(1, F(2) + F(1));
        STFS(sp + 88, 3);
        R(8) = 0;
        STFS(sp + 92, 1);
        STFS(sp + 96, 0);
        R(12) = gm_u32(R(29) + 3416);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B42134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2252);
    if (CMPS(R(4), R(0)) == 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1282;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B42168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2256);
    if (CMPS(R(4), R(0)) == 0) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1283;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4219Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2260);
    if (CMPS(R(4), R(0)) == 0) {
        LFS(2, R(29) + AC_POS_Y);
        R(4) = sp + 20;
        STFS(sp + 20, 2);
        LFS(1, R(29) + AC_POS_X);
        R(3) = gm_u8(R(29) + 911);
        BL(0x80B421CCu, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 3) == 0) {
            LFS(1, R(29) + AC_POS_X);
            R(3) = R(31) + 344;
            LFS(2, sp + 20);
            R(5) = sp + 76;
            LFS(0, R(30) + 120);
            R(4) = 0;
            STFS(sp + 76, 1);
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 80, 2);
            STFS(sp + 84, 0);
            BL(0x80B42204u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            R(3) = 0x80430000u;
            R(4) = 18;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 7;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B42220u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
            R(4) = 0x80430000u;
            R(3) = sp + 32;
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = sp + 76;
            BL(0x80B42234u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(27);
            R(5) = sp + 32;
            R(4) = 1495;
            R(6) = 0;
            BL(0x80B42248u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
        }
    }
    R(0) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(4) = gm_u32(R(3) + 2316);
    NV_R(26, gm_u32(R(3) + 2320));
    cr_cmp_s(ctx, 1, (int32_t)R(0), (int32_t)R(4));
    NV_R(28, gm_u32(R(3) + 2324));
    if (!CR_BIT(ctx, 4)) {
        if (CMPS(R(0), R(28)) <= 0) {
            if (CR_BIT(ctx, 6)) {
                NV_R(27, 0x80430000u);
                R(3) = gm_u32(QUAKE_P);
                BL(0x80B42280u, hle_fn_800D8A80);
                R(3) = gm_u32(R(27) - 24568);
                R(4) = 1;
                R(5) = 3;
                R(6) = 0;
                BL(0x80B42294u, hle_fn_800D8960);
                R(3) = gm_u32(R(27) - 24568);
                R(4) = 17;
                R(5) = 7;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B422ACu, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
                R(12) = gm_u32(R(29) + 1348);
                R(3) = R(29) + 1348;
                R(4) = 1284;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B422C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = gm_u32(R(29) + 1808);
            if (CMPS(R(0), R(26)) == 0) {
                NV_R(27, 0x80430000u);
                R(3) = gm_u32(QUAKE_P);
                BL(0x80B422E0u, hle_fn_800D8A80);
                R(3) = gm_u32(R(27) - 24568);
                R(4) = 2;
                R(5) = 3;
                R(6) = 0;
                BL(0x80B422F4u, hle_fn_800D8960);
            }
            R(0) = gm_u32(R(29) + 1808);
            if (CMPS(R(0), R(28)) == 0) {
                NV_R(27, 0x80430000u);
                R(3) = gm_u32(QUAKE_P);
                BL(0x80B4230Cu, hle_fn_800D8A80);
                R(3) = gm_u32(R(27) - 24568);
                R(4) = 22;
                R(5) = 3;
                R(6) = 0;
                R(7) = 0;
                BL(0x80B42324u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
                R(12) = gm_u32(R(29) + 1348);
                R(3) = R(29) + 1348;
                R(4) = 1491;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B42340u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2264);
    if (CMPS(R(4), R(0)) == 0) {
        LFS(2, R(29) + AC_POS_Y);
        R(4) = sp + 16;
        STFS(sp + 16, 2);
        LFS(1, R(29) + AC_POS_X);
        R(3) = gm_u8(R(29) + 911);
        BL(0x80B42370u, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 3) == 0) {
            LFS(1, R(29) + AC_POS_X);
            R(3) = R(31) + 364;
            LFS(2, sp + 16);
            R(5) = sp + 64;
            LFS(0, R(30) + 120);
            R(4) = 0;
            STFS(sp + 64, 1);
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 68, 2);
            STFS(sp + 72, 0);
            BL(0x80B423A8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = sp + 64;
            BL(0x80B423BCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(27);
            R(5) = sp + 24;
            R(4) = 1496;
            R(6) = 0;
            BL(0x80B423D0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
        }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 2328);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0x80430000u;
        LFS(2, R(29) + AC_POS_X);
        R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = R(31) + 384;
        LFS(0, R(30) + 108);
        R(5) = sp + 52;
        LFS(1, R(6) + 60);
        R(4) = 0;
        LFS(3, R(6) + 64);
        R(6) = 0;
        R(7) = 0;
        FS(1, F(1) - F(3));
        STFS(sp + 52, 2);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
        BL(0x80B42428u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
    NV_R(25, 0);
    NV_R(26, EN_DATA_DD38);
    NV_R(28, 0x80430000u);
    NV_R(31, 0x80990000u);
    for (;;) {
        R(3) = gm_u32(R(29) + 1808);
        R(0) = gm_u32(R(26) + 2268);
        R(4) = gm_u32(R(26) + 2300);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        R(5) = gm_u32(R(26) + 2276);
        if (!CR_BIT(ctx, 0)) {
            if (CMPS(R(3), R(4)) < 0) {
                R(0) = divw((int32_t)R(3), (int32_t)R(5));
                R(0) = ((int32_t)R(0) * (int32_t)R(5));
                R(0) = R(3) - R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 3;
                    BL(0x80B42474u, hle_fn_800B2ED0);
                    R(4) = gm_u32(R(28) - 25088);
                    NV_R(27, R(3));
                    LFS(1, R(26) + 2292);
                    LFS(0, R(4) + 60);
                    LFS(30, R(26) + 2284);
                    FS(31, F(1) + F(0));
                    BL(0x80B42490u, hle_fn_800B2F50);
                    FS(1, F(30) * F(1));
                    LFS(0, R(29) + AC_POS_X);
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    STFS(sp + 44, 31);
                    FS(0, F(0) + F(1));
                    STFS(sp + 40, 0);
                    int skip_14 = 0;
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(30) + 112);
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        if (CMPS(R(27), 1) == 0) {
                            LFS(0, R(30) + 4);
                            skip_14 = 1;
                        }
                        if (!skip_14) {
                            if (CMPS(R(27), 2) == 0) {
                                LFS(0, R(30) + 116);
                                skip_14 = 1;
                            }
                            if (!skip_14) {
                                LFS(0, R(30) + 4);
                            }
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                    STFS(sp + 48, 0);
                    R(3) = 275;
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 0;
                    } else {
                        R(0) = R(25) - 1;
                        R(0) = cntlzw(R(0));
                        R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    }
                    R(5) = sp + 40;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x80B4250Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                    R(4) = R(31) + 28636;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B42520u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(26, R(26) + 4);
        if (CMPS(R(25), 2) >= 0) break;
        GM_LOOP();
    }
    R(4) = EN_DATA_DD38;
    R(3) = gm_u32(R(4) + 2308);
    R(0) = gm_u32(R(4) + 2312);
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(29) + 1808);
    if (CMPS(R(0), R(3)) == 0) {
        R(3) = 0x80430000u;
        LFS(1, R(29) + AC_POS_X);
        R(3) = gm_u32(R(3) - 25136);
        R(4) = 11;
        LFS(2, R(29) + AC_POS_Y);
        BL(0x80B4256Cu, hle_setWaterInWave__5dBg_cFffUc);
    }
    R(3) = 23;
    R(4) = 0;
    BL(0x80B42578u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(27, R(3));
    R(3) = R(29) + 1808;
    R(4) = sp + 8;
    R(5) = sp + 12;
    BL(0x80B4258Cu, hle_fn_4_25BC0);
    R(3) = R(27) + 0x10000u;
    STFS(R(3) - 25400, 1);
    R(4) = EN_DATA_DD38;
    R(3) = R(29) + 1604;
    NV_R(25, gm_u32(R(4) + 2336));
    BL(0x80B425A8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 1808);
        if (CMPS(R(0), R(25)) >= 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24568);
            BL(0x80B425C8u, hle_fn_800D8A80);
            R(3) = R(27) + 0x10000u;
            LFS(0, R(30) + 0);
            STFS(R(3) - 25400, 0);
            R(3) = 6;
            R(0) = 4;
            gm_set_u32(R(29) + 1908, R(3));
            gm_set_u32(R(29) + 1912, R(0));
        }
    }
    R(11) = sp + 144;
}

/* 0x80B42610: not read further (by use): no calls */
static void en_42610(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(5) + 0);
    R(0) = 0x43300000u;
    R(4) = gm_u32(R(4) + 0);
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 1, (int32_t)R(4), (int32_t)R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80B70000u;
        LFS(1, F_0_4648);
        return;
    }
    if (CR_BIT(ctx, 4)) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), R(4)) > 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(0), R(5)) >= 0) {
                    R(3) = 0x80B70000u;
                    LFS(1, F_1_4660);
                    return;
                }
                R(3) = R(0) - R(4);
                R(0) = R(5) - R(4);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(3) = 0x80B70000u;
                { uint32_t ea_ = (R(3) + 18008); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80B70000u;
        LFS(1, F_0_4648);
        return;
    }
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), R(4)) < 0) {
        if (!CR_BIT(ctx, 6)) {
            if (CMPS(R(0), R(5)) <= 0) {
                R(3) = 0x80B70000u;
                LFS(1, F_1_4660);
                return;
            }
            R(3) = R(0) - R(4);
            R(0) = R(5) - R(4);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = 0x80B70000u;
            { uint32_t ea_ = (R(3) + 18008); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80B70000u;
    LFS(1, F_0_4648);
}

/* 0x80B42720: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_42720(GM_CTX) {
    return;
}

/* 0x80B42730: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0 */
static void en_42730(GM_CTX) {
    I2_FN(0x80B42730u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 9552;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B42760u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_0_4648);
    R(3) = R(28) + 1540;
    LFS(2, R(31) + 24);
    R(4) = R(28) + 1604;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B4278Cu, hle_fn_800E7970);
    R(3) = R(28) + 1536;
    R(4) = R(29) - 9552;
    BL(0x80B42798u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1540;
    LFS(1, R(30) + 17992);
    R(4) = R(28) + 1704;
    LFS(2, R(31) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B427BCu, hle_fn_800E79F0);
}

/* 0x80B427E0: not read further (by use): calls en_404c0, isAnimationDone__Q23m3d6fanm_cFv, en_40930; fields + 1540, + 1704 */
static void en_427e0(GM_CTX) {
    I2_FN(0x80B427E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B42808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1704);
    R(3) = R(31) + 1704;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4281Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B42824u, hle_fn_4_23A70);
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    gm_set_u32(R(31) + 1920, R(3));
    R(3) = R(31) + 1604;
    gm_set_u8(R(31) + 1862, (uint8_t)R(0));
    BL(0x80B4283Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B4284Cu, hle_fn_4_23EE0);
    }
}

/* 0x80B42860: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_42860(GM_CTX) {
    return;
}

/* 0x80B42870: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, en_404c0; fields + 172 */
static void en_42870(GM_CTX) {
    I2_FN(0x80B42870u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DBE0;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B42894u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(5) = 0x80B70000u;
    R(4) = EN_DATA_DD38;
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(4) + 2344);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B428C0u, hle_fn_800E7970);
    R(3) = R(31);
    BL(0x80B428C8u, hle_fn_4_23A70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    R(4) = 1;
    gm_set_u32(R(31) + 1920, R(3));
    gm_set_u8(R(31) + 1862, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 172);
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 0;
        }
    }
    R(0) = -1;
    gm_set_u8(R(31) + 840, (uint8_t)R(4));
    gm_set_u32(R(31) + 1808, R(0));
}

/* 0x80B42920: probably an effect created; calls fn_4_126A0, getUpdateRate__Q23m3d6banm_cFv, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, hle_fn_800E78E0, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, en_40930; fields + 258, + 840, + 1348, + 1540, + 1808 (by use) */
static void en_effect_2920(GM_CTX) {
    I2_FN(0x80B42920u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(12) = gm_u32(R(3) + 1540);
    NV_R(29, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(30, EN_PROFILE);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4295Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 840);
    R(3) = D_8042C1A0;
    R(4) = 0x80B80000u;
    R(0) = gm_u8(R(3) + R(0));
    NV_R(31, R(4) - 8904);
    R(4) = (int16_t)ld16(base, (R(31) + 8));
    R(3) = R(29) + AC_ANGLE_Y;
    R(6) = (int8_t)R(0);
    R(0) = (int16_t)ld16(base, (R(31) + 10));
    R(5) = ((int32_t)R(4) * (int32_t)R(6));
    R(4) = sp + 8;
    st16(base, sp + 8, R(5));
    R(0) = ((int32_t)R(0) * (int32_t)R(6));
    R(5) = (int16_t)R(0);
    BL(0x80B4299Cu, hle_fn_4_126A0);
    st16(base, (R(29) + AC_ANGLE_Y), R(3));
    R(3) = 0x80B70000u;
    { uint32_t ea_ = (R(3) + 18008); FU(31) = ld64(base, ea_); }
    NV_R(25, R(31));
    NV_R(24, gm_u32(R(31) + 1964));
    NV_R(23, 0);
    NV_R(27, 0x80430000u);
    NV_R(28, 0x80370000u);
    NV_R(26, 0x43300000u);
    for (;;) {
        if (CMPS(R(23), R(24)) >= 0) break;
        GM_LOOP();
        R(3) = R(29) + 1604;
        BL(0x80B429CCu, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(0) = gm_u32(R(25) + 1968);
        gm_set_u32(sp + 24, R(26));
        R(3) = R(0) ^ 0x80000000u;
        R(0) = gm_u32(R(29) + 1808);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(0) / F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 36);
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = gm_u32(R(27) - 24568);
            R(5) = 1;
            R(4) = gm_u32(R(31) + 1976);
            R(6) = 0;
            R(7) = 0;
            BL(0x80B42A18u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
            cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
            R(3) = sp + 12;
            R(4) = R(29) + 1540;
            if (CR_BIT(ctx, 2)) {
                R(5) = R(30) + 416;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(23), 1);
                R(5) = R(30) + 432;
                if (CR_BIT(ctx, 2)) {
                    R(5) = R(30) + 424;
                }
            }
            R(6) = R(28) + 32200;
            BL(0x80B42A48u, hle_fn_800E78E0);
            R(3) = R(30) + 440;
            R(5) = sp + 12;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B42A60u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            R(12) = gm_u32(R(29) + 1348);
            R(3) = R(29) + 1348;
            R(4) = 1476;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B42A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(25, R(25) + 4);
        NV_R(23, R(23) + 1);
    }
    R(3) = (int16_t)ld16(base, sp + 8);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    if (CMPS(R(3), R(0)) == 0) {
        R(3) = R(29);
        BL(0x80B42AA4u, hle_fn_4_23EE0);
    }
    R(11) = sp + 80;
}

/* 0x80B42AD0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_42ad0(GM_CTX) {
    return;
}

/* 0x80B42AE0: not read further (by use): calls en_40d50, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 220, + 840, + 1932 */
static void en_42ae0(GM_CTX) {
    I2_FN(0x80B42AE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80B42B00u, hle_fn_4_24300);
    R(4) = R(3) & 0xFFu;
    R(0) = gm_u8(R(29) + 840);
    R(4) = (int8_t)R(4);
    gm_set_u8(R(29) + 1932, (uint8_t)R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    NV_R(30, 3);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    }
    R(3) = R(29) + 1536;
    R(4) = EN_DATA_DBE0;
    BL(0x80B42B30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    NV_R(31, EN_DATA_DD38);
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(6) = R(30);
    LFS(2, R(31) + 24);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    R(5) = sp + 8;
    BL(0x80B42B5Cu, hle_fn_800E7970);
    R(5) = gm_u8(R(29) + 1932);
    R(4) = 0x80B70000u;
    R(0) = 0x43300000u;
    R(5) = (int8_t)R(5);
    R(3) = D_8042C1A0;
    R(5) = gm_u8(R(3) + R(5));
    R(3) = 0;
    gm_set_u32(sp + 16, R(0));
    R(0) = -1;
    R(5) = (int8_t)R(5);
    { uint32_t ea_ = (R(4) + 18008); FU(3) = ld64(base, ea_); }
    R(4) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    LFS(1, R(31) + 1952);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(0, R(29) + AC_SCALE_X);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    FS(0, F(1) * F(0));
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(0, R(31) + 2100);
    STFS(R(29) + AC_SPEED_MAX_Y, 0);
    LFS(0, R(31) + 2096);
    STFS(R(29) + AC_ACCEL_Y, 0);
    gm_set_u8(R(29) + 1862, (uint8_t)R(3));
    gm_set_u32(R(29) + 1808, R(0));
}

/* 0x80B42BF0: probably an effect created; calls en_404c0, HandleYSpeed, doSpriteMovement, checkWallEnm__5dBc_cFPf, checkFootEnm__5dBc_cFv, getUpdateRate__Q23m3d6banm_cFv ..; fields + 840, + 1348, + 1540, + 1808, + 1932 (by use) */
static void en_effect_2bf0(GM_CTX) {
    I2_FN(0x80B42BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(12) = gm_u32(R(3) + 1540);
    NV_R(26, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(30, EN_PROFILE);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B42C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26);
    BL(0x80B42C34u, hle_fn_4_23A70);
    gm_set_u32(R(26) + 1916, R(3));
    gm_set_u32(R(26) + 1920, R(3));
    R(3) = R(26);
    BL(0x80B42C44u, hle_HandleYSpeed);
    R(3) = R(26);
    BL(0x80B42C4Cu, hle_doSpriteMovement);
    R(3) = R(26) + 492;
    R(4) = 0;
    BL(0x80B42C58u, hle_checkWallEnm__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4648);
        STFS(R(26) + AC_SPEED_X, 0);
    }
    R(3) = R(26) + 492;
    BL(0x80B42C74u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4648);
        STFS(R(26) + AC_SPEED_Y, 0);
    }
    R(3) = 0x80B70000u;
    NV_R(31, EN_DATA_DD38);
    { uint32_t ea_ = (R(3) + 18008); FU(31) = ld64(base, ea_); }
    NV_R(28, gm_u32(R(31) + 1964));
    NV_R(29, R(31));
    NV_R(27, 0);
    NV_R(25, 0x80430000u);
    NV_R(24, 0x43300000u);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        R(3) = R(26) + 1604;
        BL(0x80B42CB8u, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(0) = gm_u32(R(29) + 1968);
        gm_set_u32(sp + 24, R(24));
        R(3) = R(0) ^ 0x80000000u;
        R(0) = gm_u32(R(26) + 1808);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(0) / F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 36);
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = gm_u32(R(25) - 24568);
            R(5) = 1;
            R(4) = gm_u32(R(31) + 1976);
            R(6) = 0;
            R(7) = 0;
            BL(0x80B42D04u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
            R(7) = gm_u8(R(26) + 1932);
            R(3) = 0;
            R(6) = gm_u8(R(26) + 840);
            R(0) = (int8_t)R(7);
            if (CMPS(R(0), R(6)) == 0) {
                if (CMPS(R(27), 0) == 0) {
                    R(3) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(3) = sp + 8;
            R(4) = R(26) + 1540;
            int skip_15 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(30) + 416;
                skip_15 = 1;
            }
            if (!skip_15) {
                R(0) = (int8_t)R(7);
                R(5) = 0;
                if (CMPS(R(0), R(6)) == 0) {
                    if (CMPS(R(27), 1) == 0) {
                        R(5) = 1;
                    }
                }
                if (CMPS(R(5), 0) != 0) {
                    R(5) = R(30) + 424;
                    skip_15 = 1;
                }
                if (!skip_15) {
                    R(0) = (int8_t)R(7);
                    R(5) = 0;
                    if (CMPS(R(0), R(6)) != 0) {
                        if (CMPS(R(27), 0) == 0) {
                            R(5) = 1;
                        }
                    }
                    if (CMPS(R(5), 0) != 0) {
                        R(5) = R(30) + 424;
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        R(0) = (int8_t)R(7);
                        R(5) = 0;
                        if (CMPS(R(0), R(6)) != 0) {
                            if (CMPS(R(27), 1) == 0) {
                                R(5) = 1;
                            }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        R(5) = R(30) + 432;
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(30) + 416;
                        }
                    }
                }
            }
            R(6) = R(31) + 1980;
            BL(0x80B42DCCu, hle_fn_800E78E0);
            R(3) = R(30) + 440;
            R(5) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B42DE4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            R(12) = gm_u32(R(26) + 1348);
            R(3) = R(26) + 1348;
            R(4) = 1476;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B42E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(26) + 1604;
    BL(0x80B42E18u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(26);
        BL(0x80B42E28u, hle_fn_4_23EE0);
    }
    R(11) = sp + 80;
}

/* 0x80B42E50: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_42e50(GM_CTX) {
    return;
}

/* 0x80B42E60: not read further (by use): calls en_40d50, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 220, + 1348, + 1904, + 1932 */
static void en_42e60(GM_CTX) {
    I2_FN(0x80B42E60u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80B42E7Cu, hle_fn_4_24300);
    gm_set_u8(R(30) + 1932, (uint8_t)R(3));
    R(3) = R(30) + 1536;
    R(4) = EN_DATA_DC10;
    BL(0x80B42E90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, EN_DATA_DD38);
    R(3) = R(30) + 1540;
    LFS(1, R(31) + 2068);
    R(4) = R(30) + 1604;
    LFS(2, R(31) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B42EB8u, hle_fn_800E7970);
    R(5) = gm_u8(R(30) + 1932);
    R(3) = 0x43300000u;
    R(0) = gm_u32(R(30) + 1904);
    R(5) = (int8_t)R(5);
    R(4) = D_8042C1A0;
    R(5) = gm_u8(R(4) + R(5));
    R(4) = 0x80B70000u;
    gm_set_u32(sp + 16, R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (int8_t)R(5);
    { uint32_t ea_ = (R(4) + 18008); FU(3) = ld64(base, ea_); }
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + R(0);
    LFS(0, R(30) + AC_SCALE_X);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    R(3) = R(30) + 1348;
    LFS(1, R(4) + 1992);
    R(4) = 1487;
    FS(2, F(2) - F(3));
    R(5) = 0;
    FS(1, F(2) * F(1));
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
    LFS(0, R(31) + 2100);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    LFS(0, R(31) + 2096);
    STFS(R(30) + AC_ACCEL_Y, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B42F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0;
    R(0) = -1;
    gm_set_u8(R(30) + 1862, (uint8_t)R(3));
    gm_set_u32(R(30) + 1808, R(0));
}

/* 0x80B42F70: not read further (by use): calls en_404c0, HandleYSpeed, doSpriteMovement, en_40930, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, setWaterInWave__5dBg_cFffUc ..; fields + 172, + 176, + 911, + 1348, + 1540, + 1808, + 1904, + 1908 */
static void en_42f70(GM_CTX) {
    I2_FN(0x80B42F70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = gm_u32(R(3) + 1540);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B42FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(0));
    R(3) = R(31);
    BL(0x80B42FB4u, hle_fn_4_23A70);
    gm_set_u32(R(31) + 1920, R(3));
    R(3) = R(31);
    BL(0x80B42FC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B42FC8u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 1904);
    LFS(1, R(31) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    LFS(0, R(3) + 1892);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(0) = gm_u32(R(31) + 1904);
    LFS(1, R(31) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    LFS(0, R(3) + 1880);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(31) + 1908);
    if (CMPS(R(0), 5) == 0) {
        R(0) = gm_u32(R(31) + 1904);
        R(3) = EN_DATA_DD38;
        LFS(0, R(31) + AC_POS_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, R(3) + 2236);
        R(3) = R(31) + R(0);
        LFS(1, R(3) + 1880);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            BL(0x80B4304Cu, hle_fn_4_23EE0);
            R(11) = sp + 64;
            return;
        }
    }
    NV_R(27, 0);
    NV_R(29, EN_DATA_DD38);
    NV_R(30, 0x80430000u);
    NV_R(28, gm_u32(R(29) + 2000));
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 1808);
        R(0) = gm_u32(R(29) + 2004);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = gm_u32(R(30) - 24568);
            R(4) = 6;
            R(5) = 1;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B43090u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
            R(0) = gm_u32(R(31) + 1904);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + 1348);
                R(3) = R(31) + 1348;
                R(4) = 1477;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B430B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(12) = gm_u32(R(31) + 1348);
                    R(3) = R(31) + 1348;
                    R(4) = 1478;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 36);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B430E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    NV_R(28, 0);
    NV_R(30, EN_DATA_DD38);
    NV_R(27, gm_u32(R(30) + 2016));
    for (;;) {
        if (CMPS(R(28), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 1808);
        R(0) = gm_u32(R(30) + 2020);
        if (CMPS(R(3), R(0)) == 0) {
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = gm_u32(R(30) + 2036);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B43130u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, R(30) + 4);
        NV_R(28, R(28) + 1);
    }
    R(0) = gm_u32(R(31) + 1904);
    if (CMPS(R(0), 1) == 0) {
        R(4) = gm_u32(R(31) + 1808);
        R(3) = EN_DATA_DD38;
        R(0) = gm_u32(R(3) + 2052);
        if (CMPS(R(4), R(0)) == 0) {
            LFS(1, R(3) + 2056);
            R(3) = 0x80430000u;
            LFS(0, R(31) + AC_POS_X);
            R(4) = 10;
            R(3) = gm_u32(R(3) - 25136);
            FS(1, F(1) + F(0));
            LFS(2, R(31) + AC_POS_Y);
            BL(0x80B43184u, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
    R(0) = gm_u32(R(31) + 1904);
    if (CMPS(R(0), 1) == 0) {
        LFS(2, R(31) + AC_POS_Y);
        R(4) = sp + 12;
        STFS(sp + 12, 2);
        LFS(1, R(31) + AC_POS_X);
        R(3) = gm_u8(R(31) + 911);
        BL(0x80B431A8u, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 3) == 0) {
            LFS(1, R(31) + AC_POS_X);
            R(3) = 0x80B70000u;
            LFS(0, F_6500);
            LFS(2, sp + 12);
            R(3) = R(31) + 2824;
            STFS(sp + 28, 1);
            R(4) = EN_DATA_DC18;
            R(6) = sp + 28;
            R(5) = 0;
            STFS(sp + 32, 2);
            R(7) = 0;
            R(8) = 0;
            STFS(sp + 36, 0);
            R(12) = gm_u32(R(31) + 2824);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B431F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u32(R(31) + 1904);
    NV_R(30, EN_DATA_DD38);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(4) = gm_u32(R(30) + 2064);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1808);
        R(0) = divw((int32_t)R(3), (int32_t)R(4));
        R(0) = ((int32_t)R(0) * (int32_t)R(4));
        R(0) = R(3) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            BL(0x80B43228u, hle_fn_800B2F50);
            LFS(0, R(30) + 2060);
            R(4) = sp + 8;
            LFS(2, R(31) + AC_POS_Y);
            FS(1, F(1) * F(0));
            LFS(0, R(31) + AC_POS_X);
            STFS(sp + 8, 2);
            FS(31, F(0) + F(1));
            R(3) = gm_u8(R(31) + 911);
            FU(1) = FU(31);
            BL(0x80B43250u, hle_checkWater__5dBc_cFffUcPf);
            if (CMPS(R(3), 3) == 0) {
                R(3) = 0x80B70000u;
                LFS(1, sp + 8);
                LFS(0, F_6500);
                STFS(sp + 16, 31);
                R(3) = R(31) + 2824;
                R(4) = EN_DATA_DC28;
                R(6) = sp + 16;
                STFS(sp + 20, 1);
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                STFS(sp + 24, 0);
                R(12) = gm_u32(R(31) + 2824);
                R(12) = gm_u32(R(12) + 160);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B4329Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B432A4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B432B4u, hle_fn_4_23EE0);
    }
    R(11) = sp + 64;
}

/* 0x80B432E0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_432e0(GM_CTX) {
    return;
}

/* 0x80B432F0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, en_404c0 */
static void en_432f0(GM_CTX) {
    I2_FN(0x80B432F0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DC3C;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4331Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    NV_R(30, EN_DATA_DD38);
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(29) + 1540;
    LFS(2, R(30) + 2084);
    R(4) = R(29) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B43348u, hle_fn_800E7970);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1916, R(31));
    R(3) = R(29);
    BL(0x80B43358u, hle_fn_4_23A70);
    gm_set_u32(R(29) + 1920, R(3));
    gm_set_u8(R(29) + 1862, (uint8_t)R(31));
    LFS(0, R(30) + 2096);
    STFS(R(29) + AC_ACCEL_Y, 0);
    gm_set_u32(R(29) + 1912, R(31));
}

/* 0x80B43390: probably an effect created; calls isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, en_40d50, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, HandleYSpeed ..; fields + 172, + 176, + 180, + 1348, + 1912 (by use) */
static void en_effect_3390(GM_CTX) {
    I2_FN(0x80B43390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, EN_PROFILE);
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B433D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        BL(0x80B433D8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(31) + 1536;
        R(4) = R(29) + 512;
        BL(0x80B433ECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        R(4) = 0x80B70000u;
        NV_R(30, EN_DATA_DD38);
        gm_set_u32(sp + 12, R(3));
        LFS(1, F_0_4648);
        R(3) = R(31) + 1540;
        LFS(2, R(30) + 24);
        R(4) = R(31) + 1604;
        R(5) = sp + 12;
        R(6) = 1;
        BL(0x80B43418u, hle_fn_800E7970);
        LFS(0, R(30) + 2092);
        R(3) = R(31);
        LFS(1, R(30) + 2088);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        BL(0x80B43430u, hle_fn_4_24300);
        R(0) = R(3) & 0xFFu;
        R(5) = (int8_t)R(0);
        R(6) = 0x80B70000u;
        R(4) = D_8042C1A0;
        R(0) = 0x43300000u;
        R(7) = gm_u8(R(4) + R(5));
        R(5) = sp + 36;
        { uint32_t ea_ = (R(6) + 18008); FU(2) = ld64(base, ea_); }
        R(4) = 0;
        R(7) = (int8_t)R(7);
        gm_set_u32(sp + 48, R(0));
        R(0) = R(7) ^ 0x80000000u;
        LFS(3, sp + 20);
        gm_set_u32(sp + 52, R(0));
        R(6) = 0;
        LFS(0, sp + 16);
        R(7) = 0;
        { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
        gm_set_u8(R(31) + 1932, (uint8_t)R(3));
        R(3) = R(29) + 520;
        FS(1, F(1) - F(2));
        LFS(2, R(31) + AC_POS_Z);
        STFS(R(31) + AC_SPEED_Y, 3);
        LFS(3, R(31) + AC_POS_Y);
        FS(0, F(0) * F(1));
        LFS(1, R(31) + AC_POS_X);
        STFS(R(31) + AC_SPEED_X, 0);
        LFS(0, R(30) + 2100);
        STFS(R(31) + AC_SPEED_MAX_Y, 0);
        STFS(sp + 36, 1);
        STFS(sp + 40, 3);
        STFS(sp + 44, 2);
        BL(0x80B434B8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1269;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B434D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B434F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B43500u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B43508u, hle_doSpriteMovement);
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80B43514u, hle_checkWallEnm__5dBc_cFPf);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80B70000u;
            LFS(0, F_0_4648);
            STFS(R(31) + AC_SPEED_X, 0);
        }
        R(3) = R(31) + 492;
        BL(0x80B43530u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        NV_R(30, 0x80B70000u);
        R(3) = R(31) + 1536;
        LFS(0, F_0_4648);
        R(4) = R(29) + 536;
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x80B43550u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(4) = EN_DATA_DD38;
        LFS(1, R(30) + 17992);
        LFS(2, R(4) + 2112);
        R(3) = R(31) + 1540;
        R(4) = R(31) + 1604;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B43578u, hle_fn_800E7970);
        LFS(0, R(31) + AC_POS_Z);
        R(3) = R(29) + 520;
        LFS(1, R(31) + AC_POS_Y);
        R(5) = sp + 24;
        LFS(2, R(31) + AC_POS_X);
        R(4) = 0;
        STFS(sp + 24, 2);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        BL(0x80B435A8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1479;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B435C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B435F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        R(4) = EN_DATA_DD38;
        NV_R(29, gm_u32(R(4) + 2104));
        BL(0x80B43604u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        if (CMPS(R(29), R(0)) == 0) {
            R(3) = 0x80430000u;
            R(4) = 6;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B43634u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
        }
        R(3) = R(31) + 1604;
        BL(0x80B4363Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80B4364Cu, hle_fn_4_23EE0);
        }
    }
}

/* 0x80B43670: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_43670(GM_CTX) {
    return;
}

/* 0x80B43680: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, en_404c0 */
static void en_43680(GM_CTX) {
    I2_FN(0x80B43680u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DC70;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B436ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, EN_DATA_DD38);
    R(3) = R(29) + 1540;
    LFS(1, R(30) + 2148);
    R(4) = R(29) + 1604;
    LFS(2, R(30) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B436D4u, hle_fn_800E7970);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1916, R(31));
    R(3) = R(29);
    BL(0x80B436E4u, hle_fn_4_23A70);
    gm_set_u32(R(29) + 1920, R(3));
    gm_set_u8(R(29) + 1862, (uint8_t)R(31));
    LFS(0, R(30) + 2096);
    STFS(R(29) + AC_ACCEL_Y, 0);
    gm_set_u32(R(29) + 1912, R(31));
}

/* 0x80B43720: probably an effect created; calls isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, HandleYSpeed, doSpriteMovement, setWaterInWave__5dBg_cFffUc ..; fields + 172, + 176, + 276, + 1348, + 1808, + 1820, + 1824, + 1904 (by use) */
static void en_effect_3720(GM_CTX) {
    I2_FN(0x80B43720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, EN_PROFILE);
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B43760u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        BL(0x80B43768u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(31) + 1536;
        R(4) = R(29) + 560;
        BL(0x80B4377Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        R(4) = 0x80B70000u;
        NV_R(30, EN_DATA_DD38);
        gm_set_u32(sp + 12, R(3));
        LFS(1, F_0_4648);
        R(3) = R(31) + 1540;
        LFS(2, R(30) + 24);
        R(4) = R(31) + 1604;
        R(5) = sp + 12;
        R(6) = 1;
        BL(0x80B437A8u, hle_fn_800E7970);
        LFS(4, R(30) + 2124);
        R(0) = 0;
        LFS(2, R(31) + AC_POS_Y);
        FU(1) = FU(4);
        gm_set_u32(R(31) + 1824, R(0));
        for (;;) {
            R(0) = gm_u32(R(31) + 1904);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            LFS(0, R(3) + 1892);
            if (!wm_fge(GM_PASS, 2, 0)) break;
            GM_LOOP();
            LFS(0, R(31) + AC_ACCEL_Y);
            R(3) = gm_u32(R(31) + 1824);
            FS(1, F(1) + F(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 1824, R(0));
            FS(2, F(2) + F(1));
        }
        R(0) = gm_u32(R(31) + 1824);
        R(5) = 1;
        if (CMPS(R(0), 1) >= 0) {
            R(5) = R(0);
        }
        R(3) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 36, R(3));
        R(4) = 0x80B70000u;
        { uint32_t ea_ = (R(4) + 18008); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 32, R(0));
        R(6) = EN_DATA_DD38;
        LFS(3, R(31) + 1820);
        R(3) = R(31) + 1348;
        LFS(2, R(31) + AC_POS_X);
        R(4) = 1276;
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(2, F(3) - F(2));
        gm_set_u32(R(31) + 1824, R(5));
        FS(0, F(0) - F(1));
        R(5) = 0;
        STFS(R(31) + AC_SPEED_Y, 4);
        FS(0, F(2) / F(0));
        STFS(R(31) + AC_SPEED_X, 0);
        LFS(0, R(6) + 2100);
        STFS(R(31) + AC_SPEED_MAX_Y, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B43870u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4389Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 1824);
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), R(3)) < 0) {
            R(3) = R(3) - R(0);
            R(0) = 0x43300000u;
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(3));
            R(3) = 0x80B70000u;
            LFS(3, R(31) + 1820);
            gm_set_u32(sp + 32, R(0));
            LFS(2, R(31) + AC_POS_X);
            { uint32_t ea_ = (R(3) + 18008); FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            FS(2, F(3) - F(2));
            FS(0, F(0) - F(1));
            FS(0, F(2) / F(0));
            STFS(R(31) + AC_SPEED_X, 0);
        }
        R(3) = R(31);
        BL(0x80B438ECu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B438F4u, hle_doSpriteMovement);
        R(0) = gm_u32(R(31) + 1904);
        LFS(1, R(31) + AC_POS_Y);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(31) + R(0);
        LFS(0, R(5) + 1892);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        NV_R(30, 0x80B70000u);
        R(3) = R(31) + 1536;
        LFS(0, F_0_4648);
        R(4) = R(29) + 568;
        STFS(R(31) + AC_SPEED_Y, 0);
        LFS(0, R(5) + 1892);
        STFS(R(31) + AC_POS_Y, 0);
        BL(0x80B43930u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(4) = EN_DATA_DD38;
        LFS(1, R(30) + 17992);
        LFS(2, R(4) + 24);
        R(3) = R(31) + 1540;
        R(4) = R(31) + 1604;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B43958u, hle_fn_800E7970);
        R(0) = gm_u32(R(31) + 1904);
        if (CMPS(R(0), 1) == 0) {
            NV_R(30, 0x80430000u);
            LFS(1, R(31) + AC_POS_X);
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(4) = 10;
            LFS(2, R(31) + AC_POS_Y);
            BL(0x80B4397Cu, hle_setWaterInWave__5dBg_cFffUc);
            R(3) = gm_u32(R(30) - 25136);
            R(4) = 10;
            LFS(1, R(31) + AC_POS_X);
            LFS(2, R(31) + AC_POS_Y);
            BL(0x80B43990u, hle_setWaterInWave__5dBg_cFffUc);
        }
        R(0) = gm_u32(R(31) + 1904);
        if (CMPS(R(0), 1) == 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(31) + R(0);
            R(4) = 0x80B70000u;
            R(3) = EN_DATA_DD38;
            LFS(1, R(5) + 1892);
            LFS(0, R(3) + 2144);
            R(3) = R(29) + 576;
            LFS(2, R(31) + AC_POS_X);
            R(5) = sp + 16;
            FS(1, F(1) + F(0));
            LFS(0, F_6500);
            STFS(sp + 16, 2);
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x80B439E8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        }
        R(0) = gm_u32(R(31) + 1904);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1480;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B43A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(0), 1) == 0) {
                R(12) = gm_u32(R(31) + 1348);
                R(3) = R(31) + 1348;
                R(4) = 1481;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B43A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B43A64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        R(4) = EN_DATA_DD38;
        NV_R(29, gm_u32(R(4) + 2104));
        BL(0x80B43A78u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 36);
        if (CMPS(R(29), R(0)) == 0) {
            R(3) = 0x80430000u;
            R(4) = 20;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 3;
            R(6) = 0;
            R(7) = 0;
            BL(0x80B43AA8u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
        }
        R(3) = R(31) + 1604;
        BL(0x80B43AB0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 1816, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x80B43AC8u, hle_fn_4_23EE0);
        }
    }
}

/* 0x80B43AF0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_43af0(GM_CTX) {
    return;
}

/* 0x80B43B00: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 1900 */
static void en_43b00(GM_CTX) {
    I2_FN(0x80B43B00u);
    gptr sp = gm_frame_sp;
    R(5) = EN_PROFILE;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1900);
    R(3) = R(3) + 1536;
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(5) + 596;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        R(4) = R(5) + 432;
        if (CR_BIT(ctx, 2)) {
            R(4) = R(5) + 608;
        }
    }
    BL(0x80B43B48u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(5) = 0x80B70000u;
    R(4) = EN_DATA_DD38;
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(4) + 24);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B43B74u, hle_fn_800E7970);
    R(0) = -1;
    gm_set_u32(R(31) + 1808, R(0));
}

/* 0x80B43B90: not read further (by use): calls en_404c0, hle_fn_800E7880, Actor_GetVec3WithValuesAdded, fn_801611C0, en_43d60, en_3f200 ..; fields + 840, + 1540, + 1808, + 1916 */
static void en_43b90(GM_CTX) {
    I2_FN(0x80B43B90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EN_PROFILE);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B43BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1808);
    R(3) = EN_DATA_DD38;
    NV_R(29, gm_u32(R(3) + 52));
    if (CMPS(R(0), R(29)) <= 0) {
        R(3) = R(31);
        BL(0x80B43BE8u, hle_fn_4_23A70);
        R(0) = 0;
        gm_set_u32(R(31) + 1916, R(3));
        gm_set_u32(R(31) + 1920, R(3));
        gm_set_u8(R(31) + 1862, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + 1808);
    if (CMPS(R(0), R(29)) == 0) {
        R(3) = sp + 36;
        R(6) = EN_DATA_DD38;
        R(4) = R(31) + 1540;
        R(5) = gm_u32(R(6) + 80);
        R(6) = R(6) + 84;
        BL(0x80B43C20u, hle_fn_800E7880);
        R(4) = gm_u8(R(31) + 840);
        R(3) = 0x10000u;
        R(0) = R(3) - 32768;
        R(3) = cntlzw(R(4));
        R(3) = rotl32(R(3), 27) & 0x1u;
        R(3) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) & ~R(3);
        st16(base, sp + 8, R(0));
        R(4) = gm_u32(R(31) + 1916);
        if (CMPS(R(4), 0) != 0) {
            R(3) = sp + 24;
            BL(0x80B43C54u, hle_Actor_GetVec3WithValuesAdded);
            LFS(3, sp + 28);
            LFS(1, sp + 40);
            LFS(2, sp + 24);
            LFS(0, sp + 36);
            FS(1, F(3) - F(1));
            FS(2, F(2) - F(0));
            BL(0x80B43C70u, hle_fn_801611C0);
            st16(base, sp + 8, R(3));
        }
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) == 0) {
            R(3) = sp + 8;
            R(4) = R(30) + 614;
            R(5) = R(30) + 616;
            BL(0x80B43C90u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = R(30) + 618;
            R(5) = R(30) + 620;
            BL(0x80B43CA4u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
        } else {
            R(3) = sp + 8;
            R(4) = R(30) + 622;
            R(5) = R(30) + 624;
            BL(0x80B43CBCu, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = R(30) + 626;
            R(5) = R(30) + 628;
            BL(0x80B43CD0u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
        }
        R(3) = R(31);
        R(4) = sp + 36;
        BL(0x80B43CE0u, hle_fn_4_227B0);
        R(4) = (int16_t)ld16(base, sp + 8);
        BL(0x80B43CE8u, hle_fn_2_BAD90);
        R(4) = gm_u32(R(31) + 1916);
        if (CMPS(R(4), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1862, (uint8_t)R(0));
            R(3) = sp + 12;
            BL(0x80B43D04u, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 12);
            STFS(R(31) + 1864, 0);
            LFS(0, sp + 16);
            STFS(R(31) + 1868, 0);
            LFS(0, sp + 20);
            STFS(R(31) + 1872, 0);
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B43D24u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1862, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x80B43D3Cu, hle_fn_4_23EE0);
    }
}

/* 0x80B43D60: not read further (by use): no calls; fields + 0 */
static void en_43d60(GM_CTX) {
    R(5) = (int16_t)ld16(base, (R(5) + 0));
    R(0) = (int16_t)ld16(base, (R(4) + 0));
    if (CMPS(R(0), R(5)) < 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 0));
        if (CMPS(R(4), R(0)) >= 0) {
            if (CMPS(R(4), R(5)) <= 0) {
                R(3) = R(0);
                return;
            }
        }
    }
    if (CMPS(R(0), R(5)) <= 0) {
        R(3) = (int16_t)ld16(base, (R(3) + 0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 0));
    if (CMPS(R(4), R(0)) > 0) {
        R(3) = (int16_t)ld16(base, (R(3) + 0));
        return;
    }
    if (CMPS(R(4), R(5)) < 0) {
        R(3) = (int16_t)ld16(base, (R(3) + 0));
        return;
    }
    R(3) = R(0);
}

/* 0x80B43DB0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_43db0(GM_CTX) {
    return;
}

/* 0x80B43DC0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970 */
static void en_43dc0(GM_CTX) {
    I2_FN(0x80B43DC0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DCC0;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B43DE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(5) = 0x80B70000u;
    R(4) = EN_DATA_DD38;
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(4) + 148);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B43E10u, hle_fn_800E7970);
    R(0) = -1;
    gm_set_u32(R(31) + 1808, R(0));
}

/* 0x80B43E30: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, en_404c0, hle_fn_800E7880, Actor_GetVec3WithValuesAdded, fn_801611C0, en_43d60 ..; fields + 172, + 176, + 180, + 840, + 1348, + 1540, + 1808, + 1916 (by use) */
static void en_effect_3e30(GM_CTX) {
    I2_FN(0x80B43E30u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_PROFILE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B43E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    NV_R(30, gm_u32(R(3) + 132));
    if (CMPS(R(0), R(30)) == 0) {
        LFS(0, R(29) + AC_POS_Z);
        R(3) = R(31) + 520;
        LFS(1, R(29) + AC_POS_Y);
        R(5) = sp + 60;
        LFS(2, R(29) + AC_POS_X);
        R(4) = 0;
        STFS(sp + 60, 2);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 64, 1);
        STFS(sp + 68, 0);
        BL(0x80B43EB4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1268;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B43ED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    NV_R(28, gm_u32(R(3) + 136));
    if (CMPS(R(0), R(28)) <= 0) {
        R(3) = R(29);
        BL(0x80B43EF0u, hle_fn_4_23A70);
        R(0) = 0;
        gm_set_u32(R(29) + 1916, R(3));
        gm_set_u32(R(29) + 1920, R(3));
        gm_set_u8(R(29) + 1862, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(29) + 1808);
    if (CMPS(R(0), R(28)) == 0) {
        R(3) = sp + 48;
        R(6) = EN_DATA_DD38;
        R(4) = R(29) + 1540;
        R(5) = gm_u32(R(6) + 80);
        R(6) = R(6) + 84;
        BL(0x80B43F28u, hle_fn_800E7880);
        R(4) = gm_u8(R(29) + 840);
        R(3) = 0x10000u;
        R(0) = R(3) - 32768;
        R(3) = cntlzw(R(4));
        R(3) = rotl32(R(3), 27) & 0x1u;
        R(3) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) & ~R(3);
        st16(base, sp + 8, R(0));
        R(4) = gm_u32(R(29) + 1916);
        if (CMPS(R(4), 0) != 0) {
            R(3) = sp + 36;
            BL(0x80B43F5Cu, hle_Actor_GetVec3WithValuesAdded);
            LFS(3, sp + 40);
            LFS(1, sp + 52);
            LFS(2, sp + 36);
            LFS(0, sp + 48);
            FS(1, F(3) - F(1));
            FS(2, F(2) - F(0));
            BL(0x80B43F78u, hle_fn_801611C0);
            st16(base, sp + 8, R(3));
        }
        R(0) = gm_u8(R(29) + 840);
        if (CMPS(R(0), 0) == 0) {
            R(3) = sp + 8;
            R(4) = R(31) + 642;
            R(5) = R(31) + 644;
            BL(0x80B43F98u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = R(31) + 646;
            R(5) = R(31) + 648;
            BL(0x80B43FACu, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
        } else {
            R(3) = sp + 8;
            R(4) = R(31) + 650;
            R(5) = R(31) + 652;
            BL(0x80B43FC4u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = R(31) + 654;
            R(5) = R(31) + 656;
            BL(0x80B43FD8u, hle_fn_4_27310);
            st16(base, sp + 8, R(3));
        }
        R(3) = R(29);
        R(4) = sp + 48;
        BL(0x80B43FE8u, hle_fn_4_227B0);
        R(4) = (int16_t)ld16(base, sp + 8);
        BL(0x80B43FF0u, hle_fn_2_BAD90);
        R(4) = gm_u32(R(29) + 1916);
        if (CMPS(R(4), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(29) + 1862, (uint8_t)R(0));
            R(3) = sp + 12;
            BL(0x80B4400Cu, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 12);
            STFS(R(29) + 1864, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 1868, 0);
            LFS(0, sp + 20);
            STFS(R(29) + 1872, 0);
        }
    }
    R(4) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    R(0) = gm_u32(R(3) + 144);
    if (CMPS(R(4), R(0)) == 0) {
        LFS(1, R(3) + 152);
        R(3) = R(29) + 1604;
        BL(0x80B44048u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(0) = gm_u32(R(29) + 1808);
    R(3) = EN_DATA_DD38;
    NV_R(28, gm_u32(R(3) + 140));
    if (CMPS(R(0), R(28)) == 0) {
        R(3) = 0x80430000u;
        R(4) = 6;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 1;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B4407Cu, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
        LFS(0, R(29) + AC_POS_Z);
        R(3) = R(31) + 520;
        LFS(1, R(29) + AC_POS_Y);
        R(5) = sp + 24;
        LFS(2, R(29) + AC_POS_X);
        R(4) = 0;
        STFS(sp + 24, 2);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        BL(0x80B440ACu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1479;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B440C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 492;
    BL(0x80B440D0u, hle_checkFootEnm__5dBc_cFv);
    R(0) = gm_u32(R(29) + 1808);
    if (CMPS(R(0), R(30)) > 0) {
        if (CMPS(R(0), R(28)) < 0) {
            R(0) = 0;
            gm_set_u32(R(29) + 628, R(0));
        }
    }
    R(3) = R(29) + 1604;
    BL(0x80B440F4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(29) + 1862, (uint8_t)R(0));
        R(3) = R(29);
        BL(0x80B4410Cu, hle_fn_4_23EE0);
    }
}

/* 0x80B44130: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44130(GM_CTX) {
    return;
}

/* 0x80B44140: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970 */
static void en_44140(GM_CTX) {
    I2_FN(0x80B44140u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_DB04;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B44164u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(5) = 0x80B70000u;
    R(4) = EN_DATA_DD38;
    gm_set_u32(sp + 8, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(4) + 24);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B44190u, hle_fn_800E7970);
    R(3) = 0;
    R(0) = -1;
    gm_set_u32(R(31) + 1916, R(3));
    gm_set_u32(R(31) + 1920, R(3));
    gm_set_u8(R(31) + 1862, (uint8_t)R(3));
    gm_set_u32(R(31) + 1812, R(3));
    gm_set_u32(R(31) + 1808, R(0));
}

/* 0x80B441C0: not read further (by use): calls hle_fn_800E7880, en_3f200, fn_2_BAD90, isAnimationDone__Q23m3d6fanm_cFv, en_40930; fields + 840, + 1540, + 1808, + 1812 */
static void en_441c0(GM_CTX) {
    I2_FN(0x80B441C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B441ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1812);
    NV_R(30, EN_DATA_DD38);
    R(0) = gm_u32(R(30) + 96);
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    R(3) = gm_u32(R(3) + 100);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), R(3)) == 0) {
            R(5) = gm_u32(R(30) + 80);
            R(3) = sp + 8;
            R(4) = R(31) + 1540;
            R(6) = R(30) + 84;
            BL(0x80B44230u, hle_fn_800E7880);
            R(0) = gm_u32(R(31) + 1812);
            R(6) = gm_u8(R(31) + 840);
            R(4) = D_8042C1A0;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 0x10000u;
            R(3) = R(30) + R(0);
            R(4) = gm_u8(R(4) + R(6));
            R(0) = (int16_t)ld16(base, (R(3) + 120));
            R(6) = cntlzw(R(6));
            R(3) = (int8_t)R(4);
            R(5) = R(5) - 32768;
            R(0) = ((int32_t)R(3) * (int32_t)R(0));
            R(4) = rotl32(R(6), 27) & 0x1u;
            R(3) = R(31);
            R(6) = (uint32_t)-(int32_t)R(4);
            R(4) = sp + 8;
            R(5) = R(5) & ~R(6);
            R(5) = (int16_t)R(5);
            R(0) = (int16_t)R(0);
            R(0) = R(5) + R(0);
            NV_R(30, (int16_t)R(0));
            BL(0x80B4428Cu, hle_fn_4_227B0);
            R(4) = R(30);
            BL(0x80B44294u, hle_fn_2_BAD90);
            R(3) = gm_u32(R(31) + 1812);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 1812, R(0));
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B442A8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B442B8u, hle_fn_4_23EE0);
    }
}

/* 0x80B442D0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_442d0(GM_CTX) {
    return;
}

/* 0x80B442E0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0, removeFromList__13ActivePhysicsFv; fields + 258, + 1072, + 3988 */
static void en_442e0(GM_CTX) {
    I2_FN(0x80B442E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(28, 0x80B80000u);
    NV_R(31, R(3));
    R(4) = R(28) - 8996;
    R(3) = R(3) + 1536;
    BL(0x80B44308u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(29, 0x80B70000u);
    NV_R(30, EN_DATA_DD38);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_0_4648);
    R(3) = R(31) + 1540;
    LFS(2, R(30) + 24);
    R(4) = R(31) + 1604;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B44334u, hle_fn_800E7970);
    R(3) = R(31) + 1536;
    R(4) = R(28) - 8996;
    BL(0x80B44340u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, R(29) + 17992);
    R(4) = R(31) + 1704;
    LFS(2, R(30) + 24);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B44364u, hle_fn_800E79F0);
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(0));
    NV_R(27, 0);
    NV_R(28, 0);
    gm_set_u32(R(31) + 1920, R(0));
    gm_set_u8(R(31) + 1862, (uint8_t)R(0));
    gm_set_u8(R(31) + 1074, (uint8_t)R(0));
    NV_R(29, gm_u32(R(30) + 164));
    for (;;) {
        if (CMPS(R(27), R(29)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 3988);
        R(3) = R(0) + R(28);
        BL(0x80B44394u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(28, R(28) + 164);
        NV_R(27, R(27) + 1);
    }
    R(4) = gm_u8(R(31) + 1072);
    R(3) = D_8042C1A0;
    R(0) = gm_u8(R(3) + R(4));
    R(7) = EN_DATA_DD38;
    gm_set_u8(R(31) + 840, (uint8_t)R(4));
    R(3) = 0x80B70000u;
    R(0) = (int8_t)R(0);
    LFS(0, F_0_4648);
    R(6) = (int16_t)ld16(base, (R(7) + 8));
    R(4) = 0x80430000u;
    R(5) = 1;
    R(3) = -1;
    R(6) = ((int32_t)R(6) * (int32_t)R(0));
    R(0) = 0;
    R(11) = sp + 48;
    st16(base, (R(31) + AC_ANGLE_Y), R(6));
    LFS(1, R(7) + 2456);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(0, R(7) + 2096);
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(4) = gm_u32(R(4) - 24464);
    gm_set_u8(R(4) + 12, (uint8_t)R(5));
    gm_set_u32(R(31) + 1808, R(3));
    gm_set_u32(R(31) + 1912, R(0));
}

/* 0x80B44430: probably an effect created; calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 176, + 288, + 1348, + 1704, + 1808, + 1912 (by use) */
static void en_effect_4430(GM_CTX) {
    I2_FN(0x80B44430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1912);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B44470u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1704);
        R(3) = R(31) + 1704;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B44484u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B4448Cu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B44494u, hle_doSpriteMovement);
        R(4) = 0x80430000u;
        R(3) = R(31);
        R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(4) = 2;
        LFS(31, R(5) + 60);
        LFS(30, R(5) + 68);
        BL(0x80B444B0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80B70000u;
            LFS(1, R(31) + AC_POS_Y);
            LFS(2, F_320);
            FS(0, F(31) - F(30));
            FS(1, F(2) + F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
        R(3) = gm_u32(R(31) + AC_PROPERTIES);
        R(0) = 1;
        gm_set_u32(R(31) + 1912, R(0));
        R(0) = R(3) & 0xFFFFFFF7u;
        gm_set_u32(R(31) + AC_PROPERTIES, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(3) + 1808);
        R(4) = EN_DATA_DD38;
        R(0) = gm_u32(R(4) + 2468);
        if (CMPS(R(3), R(0)) < 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 21;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 3;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B44528u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1491;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B44544u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1912, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(5) = gm_u32(R(3) + 1808);
        R(4) = EN_DATA_DD38;
        R(0) = gm_u32(R(4) + 2472);
        if (CMPS(R(5), R(0)) == 0) {
            R(4) = 0x80430000u;
            R(6) = 0x80B70000u;
            R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(4) = 0x80B80000u;
            LFS(2, R(3) + 172);
            R(3) = R(4) - 9416;
            LFS(1, R(7) + 60);
            R(5) = sp + 8;
            LFS(3, R(7) + 64);
            R(4) = 0;
            LFS(0, F_5500_46B4);
            R(6) = 0;
            FS(1, F(1) - F(3));
            STFS(sp + 8, 2);
            R(7) = 0;
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x80B445C0u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
        }
        R(4) = gm_u32(R(31) + 1808);
        R(3) = EN_DATA_DD38;
        R(0) = gm_u32(R(3) + 2476);
        if (CMPS(R(4), R(0)) >= 0) {
            R(0) = 3;
            gm_set_u32(R(31) + 1912, R(0));
        }
    }
}

/* 0x80B44610: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44610(GM_CTX) {
    return;
}

/* 0x80B44620: probably an effect created; calls en_442e0, Actor_GetVec3WithValuesAdded, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void en_effect_4620(GM_CTX) {
    I2_FN(0x80B44620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B44638u, hle_fn_4_27890);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B44644u, hle_Actor_GetVec3WithValuesAdded);
    R(5) = sp + 8;
    R(3) = EN_DATA_DCE8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B44660u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}

/* 0x80B44680: not read further (by use): calls en_effect_4430, Actor_GetVec3WithValuesAdded; fields + 1936, + 2232 */
static void en_44680(GM_CTX) {
    I2_FN(0x80B44680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B44698u, hle_fn_4_279E0);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B446A4u, hle_Actor_GetVec3WithValuesAdded);
    R(12) = gm_u32(R(31) + 1936);
    R(3) = R(31) + 1936;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EN_DATA_DCFC;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B446D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2232);
    R(3) = R(31) + 2232;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EN_DATA_DD10;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B446FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B44710: a tail call to fn_4_27BC0 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_44710(GM_CTX) {
    hle_fn_4_27BC0(ctx, base); return;
}

/* 0x80B44720: a member's virtual (its vtable 0x80B7EBA8 + 0xC) (by use) */
static void en_mvtEBA8_C(GM_CTX) {
    I2_FN(0x80B44720u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = R(6);
    BL(0x80B44754u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(3) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = EN_DATA_DD24;
    BL(0x80B4477Cu, hle_strcmp);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(31) + R(30);
        } else {
            R(3) = 0;
        }
        R(4) = EN_DATA_DD2C;
        BL(0x80B447A4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(28) + 4);
            R(0) = 0x43300000u;
            R(4) = 0x80B70000u;
            R(6) = 0x80B70000u;
            R(7) = (int16_t)ld16(base, (R(3) + 1860));
            R(5) = 0x80B70000u;
            gm_set_u32(sp + 24, R(0));
            R(3) = R(29);
            R(0) = R(7) ^ 0x80000000u;
            { uint32_t ea_ = (R(4) + 18008); FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            R(4) = sp + 8;
            LFS(1, R(6) + 18120);
            { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
            LFS(0, R(5) + 18124);
            FS(2, F(2) - F(3));
            FS(1, F(1) * F(2));
            FS(31, F(1) / F(0));
            BL(0x80B447F8u, hle_fn_80241710);
            LFS(0, sp + 16);
            R(3) = R(29);
            R(4) = sp + 8;
            FS(0, F(0) + F(31));
            STFS(sp + 16, 0);
            BL(0x80B44810u, hle_fn_80241AA0);
        }
    }
}

/* 0x80B44840: not read further (by use): no calls */
static void en_44840(GM_CTX) {
    R(3) = 10;
}

/* 0x80B44850: not read further (by use): no calls */
static void en_44850(GM_CTX) {
    R(3) = 0;
}

/* 0x80B44860: not read further (by use): no calls */
static void en_44860(GM_CTX) {
    R(3) = 0;
}

/* 0x80B44870: a member's virtual (its vtable 0x80B7E710 + 0x2C) (by use) */
static void en_mvtE710_2C(GM_CTX) {
    R(3) = 0;
}

/* 0x80B44880: a member's virtual (its vtable 0x80B7E710 + 0x28) (by use) */
static void en_mvtE710_28(GM_CTX) {
    R(3) = 0;
}

/* 0x80B44890: a member's virtual (its vtable 0x80B7E710 + 0x24) (by use) */
static void en_mvtE710_24(GM_CTX) {
    R(3) = 0;
}

/* 0x80B448A0: a member's virtual (its vtable 0x80B7E710 + 0x20) (by use) */
static void en_mvtE710_20(GM_CTX) {
    R(3) = 0;
}

/* 0x80B448B0: a member's virtual (its vtable 0x80B7E710 + 0x1C) (by use) */
static void en_mvtE710_1C(GM_CTX) {
    R(3) = 1;
}

/* 0x80B448C0: a member's virtual (its vtable 0x80B7E710 + 0x18) (by use) */
static void en_mvtE710_18(GM_CTX) {
    R(3) = 0;
}

/* 0x80B448D0: a member's virtual (its vtable 0x80B7E710 + 0x14) (by use) */
static void en_mvtE710_14(GM_CTX) {
    R(3) = 0;
}

/* 0x80B448E0: a member's virtual (its vtable 0x80B7E710 + 0x10) (by use) */
static void en_mvtE710_10(GM_CTX) {
    R(3) = 0;
}

/* 0x80B448F0: a member's virtual (its vtable 0x80B7E710 + 0xC) (by use) */
static void en_mvtE710_C(GM_CTX) {
    R(3) = 1;
}

/* 0x80B44900: a member (vtable 0x80B7E710)'s destructor (this, flags; vtable 0x80B7E710) (by use) */
static void en_mvtE710_dtor(GM_CTX) {
    I2_FN(0x80B44900u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B44928u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B44940: daEnBossKoopa_c::finalUpdate (vtable 0x80B7E750 + 0x5C) */
static void en_finalUpdate(GM_CTX) {
    return;
}

/* 0x80B44950: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44950(GM_CTX) {
    return;
}

/* 0x80B44960: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44960(GM_CTX) {
    return;
}

/* 0x80B44970: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44970(GM_CTX) {
    return;
}

/* 0x80B44980: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_44980(GM_CTX) {
    return;
}

/* 0x80B44990: not read further (by use): no calls */
static void en_44990(GM_CTX) {
    R(3) = 0;
}

/* 0x80B449A0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_449a0(GM_CTX) {
    return;
}

/* 0x80B449B0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_449b0(GM_CTX) {
    return;
}

/* 0x80B449C0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_449c0(GM_CTX) {
    return;
}

/* 0x80B449D0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_449d0(GM_CTX) {
    return;
}

/* 0x80B449E0: not read further (by use): no calls */
static void en_449e0(GM_CTX) {
    R(3) = 40;
}

/* 0x80B449F0: not read further (by use): calls fn_80098AD0; fields + 1900 */
static void en_449f0(GM_CTX) {
    I2_FN(0x80B449F0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x80B44A10u, hle_fn_80098AD0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1900);
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x80B44A50: not read further (by use): no calls */
static void en_44a50(GM_CTX) {
    R(3) = 1;
}

/* 0x80B44A60: not read further (by use): no calls */
static void en_44a60(GM_CTX) {
    R(3) = 1;
}

/* 0x80B44A70: not read further (by use): no calls */
static void en_44a70(GM_CTX) {
    R(3) = 1;
}

/* 0x80B44A80: not read further (by use): no calls */
static void en_44a80(GM_CTX) {
    R(3) = 1;
}

/* 0x80B44A90: not read further (by use): calls setFrameForEntry__Q23m3d8anmClrFfi */
static void en_44a90(GM_CTX) {
    R(4) = 0x80B70000u;
    R(3) = R(3) + 1660;
    LFS(1, F_0_4648);
    R(4) = 0;
    hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base); return;
}

/* 0x80B44AB0: not read further (by use): calls fn_80166280 */
static void en_44ab0(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 1660;
    hle_fn_80166280(ctx, base); return;
}

/* 0x80B44AC0: daEnBossKoopa_c::dtor (vtable 0x80B7E750 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x80B44AC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 320;
        R(4) = FN_EN_3E1A0;
        R(6) = 4;
        R(3) = R(3) + 4288;
        BL(0x80B44AFCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 3712;
        R(4) = D_80B21620;
        R(5) = 276;
        R(6) = 1;
        BL(0x80B44B14u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1936;
        R(4) = D_80B1CF90;
        R(5) = 296;
        R(6) = 6;
        BL(0x80B44B2Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1748;
        R(4) = -1;
        BL(0x80B44B38u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1704;
        R(4) = -1;
        BL(0x80B44B44u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1660;
        R(4) = -1;
        BL(0x80B44B50u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x644u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B44B60u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1540;
        R(4) = -1;
        BL(0x80B44B6Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B44B78u, hle_fn_800985B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B44B88u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B44BB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x80B44BB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 800;
    NV_R(29, EN_PROFILE);
    R(5) = R(29) + 4768;
    R(11) = gm_u32(R(29) + 4768);
    R(4) = R(29) + 4780;
    R(3) = R(29) + 4792;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EN_BSS_BD50);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, EN_RO_4648);
    R(8) = gm_u32(R(29) + 4780);
    NV_R(24, R(29) + 5380);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4792);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 724, R(11));
    gm_set_u32(sp + 728, R(10));
    gm_set_u32(sp + 732, R(9));
    gm_set_u32(sp + 736, R(8));
    gm_set_u32(sp + 740, R(7));
    gm_set_u32(sp + 744, R(6));
    gm_set_u32(sp + 748, R(5));
    gm_set_u32(sp + 752, R(4));
    gm_set_u32(sp + 756, R(0));
    BL(0x80B44C60u, hle_fn_4_291E0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B44C70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 748));
    R(12) = gm_u32(sp + 752);
    R(11) = gm_u32(sp + 756);
    NV_R(30, EN_DATA_F180);
    R(10) = gm_u32(sp + 736);
    NV_R(31, 0x80B40000u);
    R(9) = gm_u32(sp + 740);
    R(4) = R(31) + 23504;
    R(8) = gm_u32(sp + 744);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 724);
    R(6) = gm_u32(sp + 728);
    R(0) = gm_u32(sp + 732);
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
    BL(0x80B44CDCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4804;
    R(4) = R(29) + 4816;
    R(3) = R(29) + 4828;
    R(11) = gm_u32(R(29) + 4804);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5416);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4816);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4828);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 688, R(11));
    gm_set_u32(sp + 692, R(10));
    gm_set_u32(sp + 696, R(9));
    gm_set_u32(sp + 700, R(8));
    gm_set_u32(sp + 704, R(7));
    gm_set_u32(sp + 708, R(6));
    gm_set_u32(sp + 712, R(5));
    gm_set_u32(sp + 716, R(4));
    gm_set_u32(sp + 720, R(0));
    BL(0x80B44D38u, hle_fn_4_217E0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B44D48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 712));
    R(12) = gm_u32(sp + 716);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 720);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 700);
    R(9) = gm_u32(sp + 704);
    R(8) = gm_u32(sp + 708);
    R(7) = gm_u32(sp + 688);
    R(6) = gm_u32(sp + 692);
    R(0) = gm_u32(sp + 696);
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
    BL(0x80B44DA8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4840;
    R(4) = R(29) + 4852;
    R(3) = R(29) + 4864;
    R(11) = gm_u32(R(29) + 4840);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5448);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4864);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 652, R(11));
    gm_set_u32(sp + 656, R(10));
    gm_set_u32(sp + 660, R(9));
    gm_set_u32(sp + 664, R(8));
    gm_set_u32(sp + 668, R(7));
    gm_set_u32(sp + 672, R(6));
    gm_set_u32(sp + 676, R(5));
    gm_set_u32(sp + 680, R(4));
    gm_set_u32(sp + 684, R(0));
    BL(0x80B44E04u, hle_fn_4_217F0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B44E14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(24, gm_u32(sp + 676));
    R(12) = gm_u32(sp + 680);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 684);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 664);
    R(9) = gm_u32(sp + 668);
    R(8) = gm_u32(sp + 672);
    R(7) = gm_u32(sp + 652);
    R(6) = gm_u32(sp + 656);
    R(0) = gm_u32(sp + 660);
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
    BL(0x80B44E74u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4876;
    R(4) = R(29) + 4888;
    R(3) = R(29) + 4900;
    R(11) = gm_u32(R(29) + 4876);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5480);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4888);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4900);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 616, R(11));
    gm_set_u32(sp + 620, R(10));
    gm_set_u32(sp + 624, R(9));
    gm_set_u32(sp + 628, R(8));
    gm_set_u32(sp + 632, R(7));
    gm_set_u32(sp + 636, R(6));
    gm_set_u32(sp + 640, R(5));
    gm_set_u32(sp + 644, R(4));
    gm_set_u32(sp + 648, R(0));
    BL(0x80B44ED0u, hle_fn_4_21800);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x80B44EE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(24, gm_u32(sp + 640));
    R(12) = gm_u32(sp + 644);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 648);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 628);
    R(9) = gm_u32(sp + 632);
    R(8) = gm_u32(sp + 636);
    R(7) = gm_u32(sp + 616);
    R(6) = gm_u32(sp + 620);
    R(0) = gm_u32(sp + 624);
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
    BL(0x80B44F40u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4912;
    R(4) = R(29) + 4924;
    R(3) = R(29) + 4936;
    R(11) = gm_u32(R(29) + 4912);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5512);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4924);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4936);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 580, R(11));
    gm_set_u32(sp + 584, R(10));
    gm_set_u32(sp + 588, R(9));
    gm_set_u32(sp + 592, R(8));
    gm_set_u32(sp + 596, R(7));
    gm_set_u32(sp + 600, R(6));
    gm_set_u32(sp + 604, R(5));
    gm_set_u32(sp + 608, R(4));
    gm_set_u32(sp + 612, R(0));
    BL(0x80B44F9Cu, hle_fn_4_21810);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 268;
    BL(0x80B44FACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(24, gm_u32(sp + 604));
    R(12) = gm_u32(sp + 608);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 612);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 592);
    R(9) = gm_u32(sp + 596);
    R(8) = gm_u32(sp + 600);
    R(7) = gm_u32(sp + 580);
    R(6) = gm_u32(sp + 584);
    R(0) = gm_u32(sp + 588);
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
    BL(0x80B4500Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4948;
    R(4) = R(29) + 4960;
    R(3) = R(29) + 4972;
    R(11) = gm_u32(R(29) + 4948);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5544);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4960);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 4972);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 544, R(11));
    gm_set_u32(sp + 548, R(10));
    gm_set_u32(sp + 552, R(9));
    gm_set_u32(sp + 556, R(8));
    gm_set_u32(sp + 560, R(7));
    gm_set_u32(sp + 564, R(6));
    gm_set_u32(sp + 568, R(5));
    gm_set_u32(sp + 572, R(4));
    gm_set_u32(sp + 576, R(0));
    BL(0x80B45068u, hle_fn_4_21820);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 332;
    BL(0x80B45078u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 332;
    NV_R(24, gm_u32(sp + 568));
    R(12) = gm_u32(sp + 572);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 576);
    R(5) = R(27) + 320;
    R(10) = gm_u32(sp + 556);
    R(9) = gm_u32(sp + 560);
    R(8) = gm_u32(sp + 564);
    R(7) = gm_u32(sp + 544);
    R(6) = gm_u32(sp + 548);
    R(0) = gm_u32(sp + 552);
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
    BL(0x80B450D8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 4984;
    R(4) = R(29) + 4996;
    R(3) = R(29) + 5008;
    R(11) = gm_u32(R(29) + 4984);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5576);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 4996);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5008);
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
    BL(0x80B45134u, hle_fn_4_21830);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 396;
    BL(0x80B45144u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 396;
    NV_R(24, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 540);
    R(5) = R(27) + 384;
    R(10) = gm_u32(sp + 520);
    R(9) = gm_u32(sp + 524);
    R(8) = gm_u32(sp + 528);
    R(7) = gm_u32(sp + 508);
    R(6) = gm_u32(sp + 512);
    R(0) = gm_u32(sp + 516);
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
    BL(0x80B451A4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5020;
    R(4) = R(29) + 5032;
    R(3) = R(29) + 5044;
    R(11) = gm_u32(R(29) + 5020);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5612);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5044);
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
    BL(0x80B45200u, hle_fn_4_21840);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 460;
    BL(0x80B45210u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 460;
    NV_R(24, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 504);
    R(5) = R(27) + 448;
    R(10) = gm_u32(sp + 484);
    R(9) = gm_u32(sp + 488);
    R(8) = gm_u32(sp + 492);
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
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
    BL(0x80B45270u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5056;
    R(4) = R(29) + 5068;
    R(3) = R(29) + 5080;
    R(11) = gm_u32(R(29) + 5056);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5644);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5068);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5080);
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
    BL(0x80B452CCu, hle_fn_4_21850);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 524;
    BL(0x80B452DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 524;
    NV_R(24, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 468);
    R(5) = R(27) + 512;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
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
    BL(0x80B4533Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5092;
    R(4) = R(29) + 5104;
    R(3) = R(29) + 5116;
    R(11) = gm_u32(R(29) + 5092);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5676);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5104);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5116);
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
    BL(0x80B45398u, hle_fn_4_21860);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 588;
    BL(0x80B453A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 588;
    NV_R(24, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 432);
    R(5) = R(27) + 576;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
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
    BL(0x80B45408u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5128;
    R(4) = R(29) + 5140;
    R(3) = R(29) + 5152;
    R(11) = gm_u32(R(29) + 5128);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5712);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5140);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5152);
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
    BL(0x80B45464u, hle_fn_4_21870);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 652;
    BL(0x80B45474u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 652;
    NV_R(24, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 396);
    R(5) = R(27) + 640;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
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
    BL(0x80B454D4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5164;
    R(4) = R(29) + 5176;
    R(3) = R(29) + 5188;
    R(11) = gm_u32(R(29) + 5164);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5744);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5176);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5188);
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
    BL(0x80B45530u, hle_fn_4_21880);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 716;
    BL(0x80B45540u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 716;
    NV_R(24, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 360);
    R(5) = R(27) + 704;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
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
    BL(0x80B455A0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5200;
    R(4) = R(29) + 5212;
    R(3) = R(29) + 5224;
    R(11) = gm_u32(R(29) + 5200);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5776);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5212);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5224);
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
    BL(0x80B455FCu, hle_fn_4_21890);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 780;
    BL(0x80B4560Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 780;
    NV_R(24, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 324);
    R(5) = R(27) + 768;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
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
    BL(0x80B4566Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5236;
    R(4) = R(29) + 5248;
    R(3) = R(29) + 5260;
    R(11) = gm_u32(R(29) + 5236);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5808);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5248);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5260);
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
    BL(0x80B456C8u, hle_fn_4_218A0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 844;
    BL(0x80B456D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 844;
    NV_R(24, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 288);
    R(5) = R(27) + 832;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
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
    BL(0x80B45738u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5272;
    R(4) = R(29) + 5284;
    R(3) = R(29) + 5296;
    R(11) = gm_u32(R(29) + 5272);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5844);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5284);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5296);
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
    BL(0x80B45794u, hle_fn_4_218B0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 908;
    BL(0x80B457A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 908;
    NV_R(24, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 252);
    R(5) = R(27) + 896;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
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
    BL(0x80B45804u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5308;
    R(4) = R(29) + 5320;
    R(3) = R(29) + 5332;
    R(11) = gm_u32(R(29) + 5308);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5876);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5320);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5332);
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
    BL(0x80B45860u, hle_fn_4_218C0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 972;
    BL(0x80B45870u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 972;
    NV_R(25, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 216);
    R(5) = R(27) + 960;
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
    gm_set_u32(R(27) + 972, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B458D0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 5344;
    R(4) = R(29) + 5356;
    R(3) = R(29) + 5368;
    R(11) = gm_u32(R(29) + 5344);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 5912);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 5356);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 5368);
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
    BL(0x80B4592Cu, hle_fn_4_218D0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1036;
    BL(0x80B4593Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1036;
    NV_R(26, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(31) + 23504;
    R(11) = gm_u32(sp + 180);
    R(5) = R(27) + 1024;
    R(10) = gm_u32(sp + 160);
    R(9) = gm_u32(sp + 164);
    R(8) = gm_u32(sp + 168);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(R(3) + 12, R(26));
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
    BL(0x80B4599Cu, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 1088);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(30, R(28) + 0);
        R(5) = R(29) + 752;
        LFS(9, R(28) + 164);
        R(4) = 1277;
        LFS(5, R(28) + 24);
        R(3) = 1278;
        LFS(27, R(28) + 136);
        R(0) = 1;
        LFS(28, R(28) + 104);
        LFS(29, R(28) + 140);
        LFS(31, R(28) + 144);
        LFS(13, R(28) + 148);
        LFS(12, R(28) + 152);
        LFS(11, R(28) + 156);
        LFS(10, R(28) + 160);
        LFS(8, R(28) + 168);
        LFS(7, R(28) + 172);
        LFS(6, R(28) + 176);
        LFS(4, R(28) + 180);
        LFS(3, R(28) + 184);
        LFS(2, R(28) + 188);
        LFS(1, R(28) + 192);
        LFS(0, R(28) + 196);
        STFS(sp + 32, 27);
        STFS(sp + 36, 27);
        STFS(R(5) + 16, 27);
        STFS(R(5) + 20, 27);
        STFS(sp + 136, 28);
        STFS(sp + 140, 29);
        STFS(sp + 144, 30);
        STFS(R(5) + 84, 28);
        STFS(R(5) + 88, 29);
        STFS(R(5) + 92, 30);
        STFS(sp + 124, 31);
        STFS(sp + 128, 13);
        STFS(sp + 132, 30);
        STFS(R(5) + 1980, 31);
        STFS(R(5) + 1984, 13);
        STFS(R(5) + 1988, 30);
        gm_set_u32(R(5) + 2036, R(4));
        gm_set_u32(R(5) + 2040, R(3));
        STFS(sp + 24, 12);
        STFS(sp + 28, 11);
        STFS(R(5) + 2088, 12);
        STFS(R(5) + 2092, 11);
        STFS(sp + 16, 10);
        STFS(sp + 20, 9);
        STFS(R(5) + 2168, 10);
        STFS(R(5) + 2172, 9);
        STFS(sp + 8, 8);
        STFS(sp + 12, 7);
        STFS(R(5) + 2176, 8);
        STFS(R(5) + 2180, 7);
        STFS(sp + 112, 27);
        STFS(sp + 116, 6);
        STFS(sp + 120, 5);
        STFS(R(5) + 2196, 27);
        STFS(R(5) + 2200, 6);
        STFS(R(5) + 2204, 5);
        STFS(sp + 100, 30);
        STFS(sp + 104, 30);
        STFS(sp + 108, 30);
        STFS(R(5) + 2224, 30);
        STFS(R(5) + 2228, 30);
        STFS(R(5) + 2232, 30);
        STFS(sp + 88, 5);
        STFS(sp + 92, 5);
        STFS(sp + 96, 5);
        STFS(R(5) + 2400, 5);
        STFS(R(5) + 2404, 5);
        STFS(R(5) + 2408, 5);
        STFS(sp + 76, 9);
        STFS(sp + 80, 9);
        STFS(sp + 84, 9);
        STFS(R(5) + 2412, 9);
        STFS(R(5) + 2416, 9);
        STFS(R(5) + 2420, 9);
        STFS(sp + 64, 28);
        STFS(sp + 68, 4);
        STFS(sp + 72, 30);
        STFS(R(5) + 2424, 28);
        STFS(R(5) + 2428, 4);
        STFS(R(5) + 2432, 30);
        STFS(sp + 52, 30);
        STFS(sp + 56, 3);
        STFS(sp + 60, 30);
        STFS(R(5) + 2440, 30);
        STFS(R(5) + 2444, 3);
        STFS(R(5) + 2448, 30);
        STFS(sp + 40, 2);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        STFS(R(5) + 2484, 2);
        STFS(R(5) + 2488, 1);
        STFS(R(5) + 2492, 0);
        gm_set_u8(R(27) + 1088, (uint8_t)R(0));
    }
    R(11) = sp + 800;
}

/* 0x80B45C30: not read further (by use): no calls */
static void en_45c30(GM_CTX) {
    R(3) = D_803576B4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void z3_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=boss03) */
GM_HLE_INT (fn_4_184A0, A(0), EBI_SIZE) { ebi_build(GM_PASS); }
GM_HLE_INT (fn_4_18500, A(0), EBI_SIZE) { ebi_34f50(GM_PASS); }
GM_HLE_INT (fn_4_18510, A(0), EBI_SIZE) { ebi_34f60(GM_PASS); }
GM_HLE_INT (fn_4_18520, A(0), EBI_SIZE) { ebi_34f70(GM_PASS); }
GM_HLE_INT (fn_4_18530, A(0), EBI_SIZE) { ebi_34f80(GM_PASS); }
GM_HLE_INT (fn_4_18540, A(0), EBI_SIZE) { ebi_34f90(GM_PASS); }
GM_HLE_VOID(fn_4_18550, A(0), EBI_SIZE) { ebi_34fa0(GM_PASS); }
GM_HLE_VOID(fn_4_186B0, A(0), EBI_SIZE) { ebi_createModel_5100(GM_PASS); }
GM_HLE_INT (fn_4_18880, A(0), EBI_SIZE) { z3_selftest(GM_PASS); ebi_execute(GM_PASS); }
GM_HLE_VOID(fn_4_188D0, A(0), EBI_SIZE) { ebi_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_188E0, A(0), EBI_SIZE) { ebi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_188F0, A(0), EBI_SIZE) { ebi_calcModel_5340(GM_PASS); }
GM_HLE_VOID(fn_4_18A30, A(0), EBI_SIZE) { ebi_calcModel_5480(GM_PASS); }
GM_HLE_VOID(fn_4_18B70, A(0), EBI_SIZE) { ebi_355c0(GM_PASS); }
GM_HLE_VOID(fn_4_18B80, A(0), EBI_SIZE) { ebi_355d0(GM_PASS); }
GM_HLE_VOID(fn_4_18B90, A(0), EBI_SIZE) { ebi_355e0(GM_PASS); }
GM_HLE_VOID(fn_4_18BF0, A(0), EBI_SIZE) { ebi_35640(GM_PASS); }
GM_HLE_VOID(fn_4_18C60, A(0), EBI_SIZE) { ebi_356b0(GM_PASS); }
GM_HLE_VOID(fn_4_18CE0, A(0), EBI_SIZE) { ebi_setAnim_5730(GM_PASS); }
GM_HLE_VOID(fn_4_18D50, A(0), EBI_SIZE) { ebi_effect_57a0(GM_PASS); }
GM_HLE_VOID(fn_4_18ED0, A(0), EBI_SIZE) { ebi_35920(GM_PASS); }
GM_HLE_INT (fn_4_18FE0, A(0), EBI_SIZE) { ebi_35a30(GM_PASS); }
GM_HLE_VOID(fn_4_19050, A(0), EBI_SIZE) { ebi_35aa0(GM_PASS); }
GM_HLE_VOID(fn_4_190A0, A(0), EBI_SIZE) { ebi_35af0(GM_PASS); }
GM_HLE_VOID(fn_4_190B0, A(0), EBI_SIZE) { ebi_35b00(GM_PASS); }
GM_HLE_VOID(fn_4_19140, A(0), EBI_SIZE) { ebi_35b90(GM_PASS); }
GM_HLE_VOID(fn_4_19180, A(0), EBI_SIZE) { ebi_35bd0(GM_PASS); }
GM_HLE_INT (fn_4_191C0, A(0), EBI_SIZE) { ebi_35c10(GM_PASS); }
GM_HLE_INT (fn_4_19240, A(0), EBI_SIZE) { ebi_35c90(GM_PASS); }
GM_HLE_VOID(fn_4_19250, A(0), EBI_SIZE) { ebi_35ca0(GM_PASS); }
GM_HLE_VOID(fn_4_19260, A(0), EBI_SIZE) { ebi_35cb0(GM_PASS); }
GM_HLE_VOID(fn_4_19280, A(0), EBI_SIZE) { ebi_35cd0(GM_PASS); }
GM_HLE_INT (fn_4_192B0, A(0), EBI_SIZE) { ebi_35d00(GM_PASS); }
GM_HLE_INT (fn_4_192C0, A(0), EBI_SIZE) { ebi_35d10(GM_PASS); }
GM_HLE_VOID(fn_4_192D0, A(0), EBI_SIZE) { ebi_35d20(GM_PASS); }
GM_HLE_VOID(fn_4_19370, A(0), EBI_SIZE) { ebi_35dc0(GM_PASS); }
GM_HLE_VOID(fn_4_193F0, A(0), EBI_SIZE) { ebi_35e40(GM_PASS); }
GM_HLE_VOID(fn_4_19470, A(0), EBI_SIZE) { ebi_35ec0(GM_PASS); }
GM_HLE_VOID(fn_4_194B0, A(0), EBI_SIZE) { ebi_thunk_35f00(GM_PASS); }
GM_HLE_VOID(fn_4_194C0, A(0), EBI_SIZE) { ebi_thunk_35f10(GM_PASS); }
GM_HLE_VOID(fn_4_194D0, A(0), EBI_SIZE) { ebi_35f20(GM_PASS); }
GM_HLE_VOID(fn_4_196C0, A(0), EBI_SIZE) { ebi_36110(GM_PASS); }
GM_HLE_VOID(fn_4_19700, A(0), EBI_SIZE) { ebi_thunk_36150(GM_PASS); }
GM_HLE_VOID(fn_4_19710, A(0), EBI_SIZE) { ebi_thunk_36160(GM_PASS); }
GM_HLE_VOID(fn_4_19720, A(0), EBI_SIZE) { ebi_36170(GM_PASS); }
GM_HLE_VOID(fn_4_197B0, A(0), EBI_SIZE) { ebi_36200(GM_PASS); }
GM_HLE_VOID(fn_4_197C0, A(0), EBI_SIZE) { ebi_36210(GM_PASS); }
GM_HLE_VOID(fn_4_19960, A(0), EBI_SIZE) { ebi_363b0(GM_PASS); }
GM_HLE_VOID(fn_4_19980, A(0), EBI_SIZE) { ebi_363d0(GM_PASS); }
GM_HLE_VOID(fn_4_199E0, A(0), EBI_SIZE) { ebi_noop_36430(GM_PASS); }
GM_HLE_VOID(fn_4_199F0, A(0), EBI_SIZE) { ebi_36440(GM_PASS); }
GM_HLE_VOID(fn_4_19BA0, A(0), EBI_SIZE) { ebi_365f0(GM_PASS); }
GM_HLE_VOID(fn_4_19BF0, A(0), EBI_SIZE) { ebi_thunk_36640(GM_PASS); }
GM_HLE_VOID(fn_4_19C00, A(0), EBI_SIZE) { ebi_thunk_36650(GM_PASS); }
GM_HLE_VOID(fn_4_19C10, A(0), EBI_SIZE) { ebi_thunk_36660(GM_PASS); }
GM_HLE_VOID(fn_4_19C20, A(0), EBI_SIZE) { ebi_thunk_36670(GM_PASS); }
GM_HLE_VOID(fn_4_19C30, A(0), EBI_SIZE) { ebi_36680(GM_PASS); }
GM_HLE_VOID(fn_4_19D00, A(0), EBI_SIZE) { ebi_36750(GM_PASS); }
GM_HLE_VOID(fn_4_19D50, A(0), EBI_SIZE) { ebi_thunk_367a0(GM_PASS); }
GM_HLE_VOID(fn_4_19D60, A(0), EBI_SIZE) { ebi_thunk_367b0(GM_PASS); }
GM_HLE_VOID(fn_4_19D70, A(0), EBI_SIZE) { ebi_thunk_367c0(GM_PASS); }
GM_HLE_VOID(fn_4_19D80, A(0), EBI_SIZE) { ebi_thunk_367d0(GM_PASS); }
GM_HLE_VOID(fn_4_19D90, A(0), EBI_SIZE) { ebi_367e0(GM_PASS); }
GM_HLE_VOID(fn_4_19E60, A(0), EBI_SIZE) { ebi_setAnim_68b0(GM_PASS); }
GM_HLE_VOID(fn_4_19F50, A(0), EBI_SIZE) { ebi_noop_369a0(GM_PASS); }
GM_HLE_VOID(fn_4_19F60, A(0), EBI_SIZE) { ebi_369b0(GM_PASS); }
GM_HLE_VOID(fn_4_19FE0, A(0), EBI_SIZE) { ebi_setAnim_6a30(GM_PASS); }
GM_HLE_VOID(fn_4_1A060, A(0), EBI_SIZE) { ebi_noop_36ab0(GM_PASS); }
GM_HLE_VOID(fn_4_1A070, A(0), EBI_SIZE) { ebi_36ac0(GM_PASS); }
GM_HLE_VOID(fn_4_1A140, A(0), EBI_SIZE) { ebi_setAnim_6b90(GM_PASS); }
GM_HLE_VOID(fn_4_1A1C0, A(0), EBI_SIZE) { ebi_noop_36c10(GM_PASS); }
GM_HLE_VOID(fn_4_1A1D0, A(0), EBI_SIZE) { ebi_36c20(GM_PASS); }
GM_HLE_VOID(fn_4_1A240, A(0), EBI_SIZE) { ebi_setAnim_6c90(GM_PASS); }
GM_HLE_VOID(fn_4_1A2E0, A(0), EBI_SIZE) { ebi_noop_36d30(GM_PASS); }
GM_HLE_VOID(fn_4_1A2F0, A(0), EBI_SIZE) { ebi_effect_6d40(GM_PASS); }
GM_HLE_VOID(fn_4_1A450, A(0), EBI_SIZE) { ebi_setAnim_6ea0(GM_PASS); }
GM_HLE_VOID(fn_4_1A4E0, A(0), EBI_SIZE) { ebi_36f30(GM_PASS); }
GM_HLE_VOID(fn_4_1A4F0, A(0), EBI_SIZE) { ebi_36f40(GM_PASS); }
GM_HLE_VOID(fn_4_1A560, A(0), EBI_SIZE) { ebi_setAnim_6fb0(GM_PASS); }
GM_HLE_VOID(fn_4_1A670, A(0), EBI_SIZE) { ebi_noop_370c0(GM_PASS); }
GM_HLE_VOID(fn_4_1A680, A(0), EBI_SIZE) { ebi_370d0(GM_PASS); }
GM_HLE_VOID(fn_4_1A720, A(0), EBI_SIZE) { ebi_setAnim_7170(GM_PASS); }
GM_HLE_VOID(fn_4_1A860, A(0), EBI_SIZE) { ebi_noop_372b0(GM_PASS); }
GM_HLE_VOID(fn_4_1A870, A(0), EBI_SIZE) { ebi_372c0(GM_PASS); }
GM_HLE_VOID(fn_4_1AA10, A(0), EBI_SIZE) { ebi_setAnim_7460(GM_PASS); }
GM_HLE_VOID(fn_4_1AB20, A(0), EBI_SIZE) { ebi_noop_37570(GM_PASS); }
GM_HLE_VOID(fn_4_1AB30, A(0), EBI_SIZE) { ebi_37580(GM_PASS); }
GM_HLE_VOID(fn_4_1AC60, A(0), EBI_SIZE) { ebi_setAnim_76b0(GM_PASS); }
GM_HLE_VOID(fn_4_1AD00, A(0), EBI_SIZE) { ebi_noop_37750(GM_PASS); }
GM_HLE_VOID(fn_4_1AD10, A(0), EBI_SIZE) { ebi_37760(GM_PASS); }
GM_HLE_VOID(fn_4_1ADE0, A(0), EBI_SIZE) { ebi_setAnim_7830(GM_PASS); }
GM_HLE_VOID(fn_4_1AFD0, A(0), EBI_SIZE) { ebi_noop_37a20(GM_PASS); }
GM_HLE_VOID(fn_4_1AFE0, A(0), EBI_SIZE) { ebi_37a30(GM_PASS); }
GM_HLE_VOID(fn_4_1B0A0, A(0), EBI_SIZE) { ebi_37af0(GM_PASS); }
GM_HLE_INT (fn_4_1B170, A(0), EBI_SIZE) { ebi_37bc0(GM_PASS); }
GM_HLE_VOID(fn_4_1B1B0, A(0), EBI_SIZE) { ebi_sinit(GM_PASS); }
GM_HLE_INT (fn_4_1C1F0, A(0), EBI_SIZE) { ebi_38c40(GM_PASS); }
GM_HLE_INT (fn_4_1C200, A(0), EBI_SIZE) { ebi_38c50(GM_PASS); }
GM_HLE_INT (fn_4_1C210, A(0), EBI_SIZE) { ebi_38c60(GM_PASS); }
GM_HLE_INT (fn_4_1C220, A(0), EBI_SIZE) { ebi_38c70(GM_PASS); }
GM_HLE_INT (fn_4_1C230, A(0), EBI_SIZE) { ebi_38c80(GM_PASS); }
GM_HLE_INT (fn_4_1C240, A(0), EBI_SIZE) { ebi_38c90(GM_PASS); }
GM_HLE_INT (fn_4_1C250, A(0), EBI_SIZE) { ebi_38ca0(GM_PASS); }
GM_HLE_INT (fn_4_1C260, A(0), EBI_SIZE) { ebi_38cb0(GM_PASS); }
GM_HLE_INT (fn_4_1C270, A(0), EBI_SIZE) { ebi_38cc0(GM_PASS); }
GM_HLE_INT (fn_4_1C280, A(0), EBI_SIZE) { ebi_38cd0(GM_PASS); }
GM_HLE_INT (fn_4_1C290, A(0), EBI_SIZE) { ebi_38ce0(GM_PASS); }
GM_HLE_INT (fn_4_1C2A0, A(0), EBI_SIZE) { ebi_38cf0(GM_PASS); }
GM_HLE_INT (fn_4_1C2B0, A(0), EBI_SIZE) { ebi_38d00(GM_PASS); }
GM_HLE_VOID(fn_4_1C5A0, A(0), EBK_SIZE) { ebk_build(GM_PASS); }
GM_HLE_INT (fn_4_1C5D0, A(0), EBK_SIZE) { ebk_39020(GM_PASS); }
GM_HLE_INT (fn_4_1C5E0, A(0), EBK_SIZE) { ebk_39030(GM_PASS); }
GM_HLE_INT (fn_4_1C5F0, A(0), EBK_SIZE) { ebk_39040(GM_PASS); }
GM_HLE_INT (fn_4_1C600, A(0), EBK_SIZE) { ebk_39050(GM_PASS); }
GM_HLE_INT (fn_4_1C610, A(0), EBK_SIZE) { ebk_39060(GM_PASS); }
GM_HLE_INT (fn_4_1C620, A(0), EBK_SIZE) { ebk_39070(GM_PASS); }
GM_HLE_INT (fn_4_1C630, A(0), EBK_SIZE) { ebk_39080(GM_PASS); }
GM_HLE_INT (fn_4_1C640, A(0), EBK_SIZE) { ebk_39090(GM_PASS); }
GM_HLE_VOID(fn_4_1C650, A(0), EBK_SIZE) { ebk_ctor(GM_PASS); }
GM_HLE_INT (fn_4_1C710, A(0), EBK_SIZE) { ebk_mvtD170_dtor(GM_PASS); }
GM_HLE_INT (fn_4_1C750, A(0), EBK_SIZE) { ebk_m3d_banm_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_1C7B0, A(0), EBK_SIZE) { ebk_createModel_9200(GM_PASS); }
GM_HLE_VOID(fn_4_1C930, A(0), EBK_SIZE) { ebk_39380(GM_PASS); }
GM_HLE_INT (fn_4_1CB30, A(0), EBK_SIZE) { ebk_preExecute(GM_PASS); }
GM_HLE_VOID(fn_4_1CB90, A(0), EBK_SIZE) { ebk_execute(GM_PASS); }
GM_HLE_VOID(fn_4_1CBE0, A(0), EBK_SIZE) { ebk_postDraw(GM_PASS); }
GM_HLE_VOID(fn_4_1CBF0, A(0), EBK_SIZE) { ebk_calcModel_9640(GM_PASS); }
GM_HLE_VOID(fn_4_1CDF0, A(0), EBK_SIZE) { ebk_draw(GM_PASS); }
GM_HLE_VOID(fn_4_1CE00, A(0), EBK_SIZE) { ebk_39850(GM_PASS); }
GM_HLE_VOID(fn_4_1CE60, A(0), EBK_SIZE) { ebk_398b0(GM_PASS); }
GM_HLE_VOID(fn_4_1CE80, A(0), EBK_SIZE) { ebk_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_1CE90, A(0), EBK_SIZE) { ebk_doDelete(GM_PASS); }
GM_HLE_INT (fn_4_1CEA0, A(0), EBK_SIZE) { ebk_398f0(GM_PASS); }
GM_HLE_VOID(fn_4_1CF30, A(0), EBK_SIZE) { ebk_39980(GM_PASS); }
GM_HLE_VOID(fn_4_1CFC0, A(0), EBK_SIZE) { ebk_39a10(GM_PASS); }
GM_HLE_VOID(fn_4_1D010, A(0), EBK_SIZE) { ebk_39a60(GM_PASS); }
GM_HLE_INT (fn_4_1D020, A(0), EBK_SIZE) { ebk_39a70(GM_PASS); }
GM_HLE_INT (fn_4_1D030, A(0), EBK_SIZE) { ebk_39a80(GM_PASS); }
GM_HLE_INT (fn_4_1D040, A(0), EBK_SIZE) { ebk_39a90(GM_PASS); }
GM_HLE_VOID(fn_4_1D0E0, A(0), EBK_SIZE) { ebk_39b30(GM_PASS); }
GM_HLE_INT (fn_4_1D110, A(0), EBK_SIZE) { ebk_39b60(GM_PASS); }
GM_HLE_VOID(fn_4_1D120, A(0), EBK_SIZE) { ebk_39b70(GM_PASS); }
GM_HLE_VOID(fn_4_1D150, A(0), EBK_SIZE) { ebk_setAnim_9ba0(GM_PASS); }
GM_HLE_VOID(fn_4_1D1C0, A(0), EBK_SIZE) { ebk_39c10(GM_PASS); }
GM_HLE_INT (fn_4_1D1E0, A(0), EBK_SIZE) { ebk_39c30(GM_PASS); }
GM_HLE_INT (fn_4_1D260, A(0), EBK_SIZE) { ebk_39cb0(GM_PASS); }
GM_HLE_VOID(fn_4_1D340, A(0), EBK_SIZE) { ebk_39d90(GM_PASS); }
GM_HLE_VOID(fn_4_1D460, A(0), EBK_SIZE) { ebk_39eb0(GM_PASS); }
GM_HLE_INT (fn_4_1D600, A(0), EBK_SIZE) { ebk_3a050(GM_PASS); }
GM_HLE_VOID(fn_4_1D660, A(0), EBK_SIZE) { ebk_3a0b0(GM_PASS); }
GM_HLE_INT (fn_4_1D670, A(0), EBK_SIZE) { ebk_3a0c0(GM_PASS); }
GM_HLE_INT (fn_4_1D680, A(0), EBK_SIZE) { ebk_3a0d0(GM_PASS); }
GM_HLE_VOID(fn_4_1D690, A(0), EBK_SIZE) { ebk_3a0e0(GM_PASS); }
GM_HLE_VOID(fn_4_1D730, A(0), EBK_SIZE) { ebk_3a180(GM_PASS); }
GM_HLE_VOID(fn_4_1D770, A(0), EBK_SIZE) { ebk_3a1c0(GM_PASS); }
GM_HLE_VOID(fn_4_1D810, A(0), EBK_SIZE) { ebk_noop_3a260(GM_PASS); }
GM_HLE_VOID(fn_4_1D820, A(0), EBK_SIZE) { ebk_3a270(GM_PASS); }
GM_HLE_VOID(fn_4_1D840, A(0), EBK_SIZE) { ebk_3a290(GM_PASS); }
GM_HLE_VOID(fn_4_1D860, A(0), EBK_SIZE) { ebk_noop_3a2b0(GM_PASS); }
GM_HLE_VOID(fn_4_1D870, A(0), EBK_SIZE) { ebk_noop_3a2c0(GM_PASS); }
GM_HLE_VOID(fn_4_1D880, A(0), EBK_SIZE) { ebk_noop_3a2d0(GM_PASS); }
GM_HLE_VOID(fn_4_1D890, A(0), EBK_SIZE) { ebk_noop_3a2e0(GM_PASS); }
GM_HLE_VOID(fn_4_1D8A0, A(0), EBK_SIZE) { ebk_setAnim_a2f0(GM_PASS); }
GM_HLE_VOID(fn_4_1D940, A(0), EBK_SIZE) { ebk_3a390(GM_PASS); }
GM_HLE_VOID(fn_4_1D9C0, A(0), EBK_SIZE) { ebk_3a410(GM_PASS); }
GM_HLE_VOID(fn_4_1D9D0, A(0), EBK_SIZE) { ebk_setAnim_a420(GM_PASS); }
GM_HLE_VOID(fn_4_1DAD0, A(0), EBK_SIZE) { ebk_3a520(GM_PASS); }
GM_HLE_VOID(fn_4_1DC30, A(0), EBK_SIZE) { ebk_noop_3a680(GM_PASS); }
GM_HLE_VOID(fn_4_1DC40, A(0), EBK_SIZE) { ebk_3a690(GM_PASS); }
GM_HLE_VOID(fn_4_1DE50, A(0), EBK_SIZE) { ebk_3a8a0(GM_PASS); }
GM_HLE_VOID(fn_4_1DE70, A(0), EBK_SIZE) { ebk_3a8c0(GM_PASS); }
GM_HLE_VOID(fn_4_1E1A0, A(0), EBK_SIZE) { ebk_noop_3abf0(GM_PASS); }
GM_HLE_VOID(fn_4_1E1B0, A(0), EBK_SIZE) { ebk_setAnim_ac00(GM_PASS); }
GM_HLE_VOID(fn_4_1E330, A(0), EBK_SIZE) { ebk_3ad80(GM_PASS); }
GM_HLE_VOID(fn_4_1E4B0, A(0), EBK_SIZE) { ebk_noop_3af00(GM_PASS); }
GM_HLE_VOID(fn_4_1E4C0, A(0), EBK_SIZE) { ebk_3af10(GM_PASS); }
GM_HLE_VOID(fn_4_1E510, A(0), EBK_SIZE) { ebk_3af60(GM_PASS); }
GM_HLE_VOID(fn_4_1E5D0, A(0), EBK_SIZE) { ebk_thunk_3b020(GM_PASS); }
GM_HLE_VOID(fn_4_1E5E0, A(0), EBK_SIZE) { ebk_thunk_3b030(GM_PASS); }
GM_HLE_VOID(fn_4_1E5F0, A(0), EBK_SIZE) { ebk_3b040(GM_PASS); }
GM_HLE_VOID(fn_4_1E880, A(0), EBK_SIZE) { ebk_3b2d0(GM_PASS); }
GM_HLE_VOID(fn_4_1E8A0, A(0), EBK_SIZE) { ebk_thunk_3b2f0(GM_PASS); }
GM_HLE_VOID(fn_4_1E8B0, A(0), EBK_SIZE) { ebk_thunk_3b300(GM_PASS); }
GM_HLE_VOID(fn_4_1E8C0, A(0), EBK_SIZE) { ebk_3b310(GM_PASS); }
GM_HLE_VOID(fn_4_1E960, A(0), EBK_SIZE) { ebk_thunk_3b3b0(GM_PASS); }
GM_HLE_VOID(fn_4_1E970, A(0), EBK_SIZE) { ebk_setAnim_b3c0(GM_PASS); }
GM_HLE_VOID(fn_4_1EA00, A(0), EBK_SIZE) { ebk_3b450(GM_PASS); }
GM_HLE_VOID(fn_4_1EBC0, A(0), EBK_SIZE) { ebk_thunk_3b610(GM_PASS); }
GM_HLE_VOID(fn_4_1EBD0, A(0), EBK_SIZE) { ebk_noop_3b620(GM_PASS); }
GM_HLE_VOID(fn_4_1EBE0, A(0), EBK_SIZE) { ebk_3b630(GM_PASS); }
GM_HLE_VOID(fn_4_1EC40, A(0), EBK_SIZE) { ebk_noop_3b690(GM_PASS); }
GM_HLE_VOID(fn_4_1EC50, A(0), EBK_SIZE) { ebk_noop_3b6a0(GM_PASS); }
GM_HLE_VOID(fn_4_1EC60, A(0), EBK_SIZE) { ebk_3b6b0(GM_PASS); }
GM_HLE_VOID(fn_4_1EC80, A(0), EBK_SIZE) { ebk_noop_3b6d0(GM_PASS); }
GM_HLE_VOID(fn_4_1EC90, A(0), EBK_SIZE) { ebk_noop_3b6e0(GM_PASS); }
GM_HLE_VOID(fn_4_1ECA0, A(0), EBK_SIZE) { ebk_3b6f0(GM_PASS); }
GM_HLE_VOID(fn_4_1ECC0, A(0), EBK_SIZE) { ebk_noop_3b710(GM_PASS); }
GM_HLE_VOID(fn_4_1ECD0, A(0), EBK_SIZE) { ebk_noop_3b720(GM_PASS); }
GM_HLE_VOID(fn_4_1ECE0, A(0), EBK_SIZE) { ebk_3b730(GM_PASS); }
GM_HLE_VOID(fn_4_1ED00, A(0), EBK_SIZE) { ebk_noop_3b750(GM_PASS); }
GM_HLE_VOID(fn_4_1ED10, A(0), EBK_SIZE) { ebk_noop_3b760(GM_PASS); }
GM_HLE_VOID(fn_4_1ED20, A(0), EBK_SIZE) { ebk_3b770(GM_PASS); }
GM_HLE_VOID(fn_4_1ED40, A(0), EBK_SIZE) { ebk_noop_3b790(GM_PASS); }
GM_HLE_VOID(fn_4_1ED50, A(0), EBK_SIZE) { ebk_noop_3b7a0(GM_PASS); }
GM_HLE_VOID(fn_4_1ED60, A(0), EBK_SIZE) { ebk_3b7b0(GM_PASS); }
GM_HLE_VOID(fn_4_1ED80, A(0), EBK_SIZE) { ebk_noop_3b7d0(GM_PASS); }
GM_HLE_VOID(fn_4_1ED90, A(0), EBK_SIZE) { ebk_3b7e0(GM_PASS); }
GM_HLE_VOID(fn_4_1EDC0, A(0), EBK_SIZE) { ebk_3b810(GM_PASS); }
GM_HLE_VOID(fn_4_1EF80, A(0), EBK_SIZE) { ebk_noop_3b9d0(GM_PASS); }
GM_HLE_VOID(fn_4_1EF90, A(0), EBK_SIZE) { ebk_noop_3b9e0(GM_PASS); }
GM_HLE_VOID(fn_4_1EFA0, A(0), EBK_SIZE) { ebk_3b9f0(GM_PASS); }
GM_HLE_VOID(fn_4_1EFC0, A(0), EBK_SIZE) { ebk_noop_3ba10(GM_PASS); }
GM_HLE_VOID(fn_4_1EFD0, A(0), EBK_SIZE) { ebk_noop_3ba20(GM_PASS); }
GM_HLE_VOID(fn_4_1EFE0, A(0), EBK_SIZE) { ebk_3ba30(GM_PASS); }
GM_HLE_VOID(fn_4_1F000, A(0), EBK_SIZE) { ebk_noop_3ba50(GM_PASS); }
GM_HLE_VOID(fn_4_1F010, A(0), EBK_SIZE) { ebk_effect_ba60(GM_PASS); }
GM_HLE_VOID(fn_4_1F120, A(0), EBK_SIZE) { ebk_3bb70(GM_PASS); }
GM_HLE_VOID(fn_4_1F220, A(0), EBK_SIZE) { ebk_noop_3bc70(GM_PASS); }
GM_HLE_VOID(fn_4_1F230, A(0), EBK_SIZE) { ebk_3bc80(GM_PASS); }
GM_HLE_VOID(fn_4_1F2C0, A(0), EBK_SIZE) { ebk_3bd10(GM_PASS); }
GM_HLE_VOID(fn_4_1F350, A(0), EBK_SIZE) { ebk_noop_3bda0(GM_PASS); }
GM_HLE_VOID(fn_4_1F360, A(0), EBK_SIZE) { ebk_effect_bdb0(GM_PASS); }
GM_HLE_VOID(fn_4_1F4B0, A(0), EBK_SIZE) { ebk_3bf00(GM_PASS); }
GM_HLE_VOID(fn_4_1F530, A(0), EBK_SIZE) { ebk_noop_3bf80(GM_PASS); }
GM_HLE_VOID(fn_4_1F540, A(0), EBK_SIZE) { ebk_3bf90(GM_PASS); }
GM_HLE_VOID(fn_4_1F650, A(0), EBK_SIZE) { ebk_3c0a0(GM_PASS); }
GM_HLE_VOID(fn_4_1F7A0, A(0), EBK_SIZE) { ebk_noop_3c1f0(GM_PASS); }
GM_HLE_VOID(fn_4_1F7B0, A(0), EBK_SIZE) { ebk_mvtD170_C(GM_PASS); }
GM_HLE_VOID(fn_4_1F8C0, A(0), EBK_SIZE) { ebk_3c310(GM_PASS); }
GM_HLE_VOID(fn_4_1F8D0, A(0), EBK_SIZE) { ebk_3c320(GM_PASS); }
GM_HLE_VOID(fn_4_1F8E0, A(0), EBK_SIZE) { ebk_noop_3c330(GM_PASS); }
GM_HLE_VOID(fn_4_1F8F0, A(0), EBK_SIZE) { ebk_3c340(GM_PASS); }
GM_HLE_VOID(fn_4_1F910, A(0), EBK_SIZE) { ebk_noop_3c360(GM_PASS); }
GM_HLE_VOID(fn_4_1F920, A(0), EBK_SIZE) { ebk_noop_3c370(GM_PASS); }
GM_HLE_VOID(fn_4_1F930, A(0), EBK_SIZE) { ebk_noop_3c380(GM_PASS); }
GM_HLE_INT (fn_4_1F940, A(0), EBK_SIZE) { ebk_3c390(GM_PASS); }
GM_HLE_VOID(fn_4_1F950, A(0), EBK_SIZE) { ebk_noop_3c3a0(GM_PASS); }
GM_HLE_VOID(fn_4_1F960, A(0), EBK_SIZE) { ebk_noop_3c3b0(GM_PASS); }
GM_HLE_VOID(fn_4_1F970, A(0), EBK_SIZE) { ebk_3c3c0(GM_PASS); }
GM_HLE_VOID(fn_4_1F980, A(0), EBK_SIZE) { ebk_3c3d0(GM_PASS); }
GM_HLE_VOID(fn_4_1F990, A(0), EBK_SIZE) { ebk_3c3e0(GM_PASS); }
GM_HLE_INT (fn_4_1F9A0, A(0), EBK_SIZE) { ebk_dtor(GM_PASS); }
GM_HLE_INT (fn_4_1FA30, A(0), EBK_SIZE) { ebk_m3d_banm_getType_c480(GM_PASS); }
GM_HLE_VOID(fn_4_1FA40, A(0), EBK_SIZE) { ebk_sinit(GM_PASS); }
GM_HLE_INT (fn_4_210F0, A(0), EBK_SIZE) { ebk_3db40(GM_PASS); }
GM_HLE_INT (fn_4_21100, A(0), EBK_SIZE) { ebk_3db50(GM_PASS); }
GM_HLE_INT (fn_4_21110, A(0), EBK_SIZE) { ebk_3db60(GM_PASS); }
GM_HLE_INT (fn_4_21120, A(0), EBK_SIZE) { ebk_3db70(GM_PASS); }
GM_HLE_INT (fn_4_21130, A(0), EBK_SIZE) { ebk_3db80(GM_PASS); }
GM_HLE_INT (fn_4_21140, A(0), EBK_SIZE) { ebk_3db90(GM_PASS); }
GM_HLE_INT (fn_4_21150, A(0), EBK_SIZE) { ebk_3dba0(GM_PASS); }
GM_HLE_INT (fn_4_21160, A(0), EBK_SIZE) { ebk_3dbb0(GM_PASS); }
GM_HLE_INT (fn_4_21170, A(0), EBK_SIZE) { ebk_3dbc0(GM_PASS); }
GM_HLE_INT (fn_4_21180, A(0), EBK_SIZE) { ebk_3dbd0(GM_PASS); }
GM_HLE_INT (fn_4_21190, A(0), EBK_SIZE) { ebk_3dbe0(GM_PASS); }
GM_HLE_INT (fn_4_211A0, A(0), EBK_SIZE) { ebk_3dbf0(GM_PASS); }
GM_HLE_INT (fn_4_211B0, A(0), EBK_SIZE) { ebk_3dc00(GM_PASS); }
GM_HLE_INT (fn_4_211C0, A(0), EBK_SIZE) { ebk_3dc10(GM_PASS); }
GM_HLE_INT (fn_4_211D0, A(0), EBK_SIZE) { ebk_3dc20(GM_PASS); }
GM_HLE_INT (fn_4_211E0, A(0), EBK_SIZE) { ebk_3dc30(GM_PASS); }
GM_HLE_INT (fn_4_214D0, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_4_21640, A(0), EN_SIZE) { en_mvtEBA8_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_21680, A(0), EN_SIZE) { en_3e0d0(GM_PASS); }
GM_HLE_VOID(fn_4_216E0, A(0), EN_SIZE) { en_3e130(GM_PASS); }
GM_HLE_INT (fn_4_21750, A(0), EN_SIZE) { en_3e1a0(GM_PASS); }
GM_HLE_INT (fn_4_217E0, A(0), EN_SIZE) { en_3e230(GM_PASS); }
GM_HLE_INT (fn_4_217F0, A(0), EN_SIZE) { en_3e240(GM_PASS); }
GM_HLE_INT (fn_4_21800, A(0), EN_SIZE) { en_3e250(GM_PASS); }
GM_HLE_INT (fn_4_21810, A(0), EN_SIZE) { en_3e260(GM_PASS); }
GM_HLE_INT (fn_4_21820, A(0), EN_SIZE) { en_3e270(GM_PASS); }
GM_HLE_INT (fn_4_21830, A(0), EN_SIZE) { en_3e280(GM_PASS); }
GM_HLE_INT (fn_4_21840, A(0), EN_SIZE) { en_3e290(GM_PASS); }
GM_HLE_INT (fn_4_21850, A(0), EN_SIZE) { en_3e2a0(GM_PASS); }
GM_HLE_INT (fn_4_21860, A(0), EN_SIZE) { en_3e2b0(GM_PASS); }
GM_HLE_INT (fn_4_21870, A(0), EN_SIZE) { en_3e2c0(GM_PASS); }
GM_HLE_INT (fn_4_21880, A(0), EN_SIZE) { en_3e2d0(GM_PASS); }
GM_HLE_INT (fn_4_21890, A(0), EN_SIZE) { en_3e2e0(GM_PASS); }
GM_HLE_INT (fn_4_218A0, A(0), EN_SIZE) { en_3e2f0(GM_PASS); }
GM_HLE_INT (fn_4_218B0, A(0), EN_SIZE) { en_3e300(GM_PASS); }
GM_HLE_INT (fn_4_218C0, A(0), EN_SIZE) { en_3e310(GM_PASS); }
GM_HLE_INT (fn_4_218D0, A(0), EN_SIZE) { en_3e320(GM_PASS); }
GM_HLE_VOID(fn_4_218E0, A(0), EN_SIZE) { en_createModel_e330(GM_PASS); }
GM_HLE_VOID(fn_4_21A40, A(0), EN_SIZE) { en_3e490(GM_PASS); }
GM_HLE_VOID(fn_4_21AD0, A(0), EN_SIZE) { en_3e520(GM_PASS); }
GM_HLE_INT (fn_4_21EF0, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_VOID(fn_4_221F0, A(0), EN_SIZE) { en_postExecute(GM_PASS); }
GM_HLE_VOID(fn_4_22270, A(0), EN_SIZE) { en_3ecc0(GM_PASS); }
GM_HLE_VOID(fn_4_22490, A(0), EN_SIZE) { en_3eee0(GM_PASS); }
GM_HLE_INT (fn_4_225A0, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_VOID(fn_4_22600, A(0), EN_SIZE) { en_postDraw(GM_PASS); }
GM_HLE_VOID(fn_4_22610, A(0), EN_SIZE) { en_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_22620, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_226B0, A(0), EN_SIZE) { en_3f100(GM_PASS); }
GM_HLE_VOID(fn_4_22740, A(0), EN_SIZE) { en_3f190(GM_PASS); }
GM_HLE_VOID(fn_4_227B0, A(0), EN_SIZE) { en_3f200(GM_PASS); }
GM_HLE_VOID(fn_4_227E0, A(0), EN_SIZE) { en_thunk_3f230(GM_PASS); }
GM_HLE_VOID(BowserDamageAnmClr, A(0), EN_SIZE) { en_3f240(GM_PASS); }
GM_HLE_INT (fn_4_22860, A(0), EN_SIZE) { en_3f2b0(GM_PASS); }
GM_HLE_VOID(fn_4_22870, A(0), EN_SIZE) { en_noop_3f2c0(GM_PASS); }
GM_HLE_VOID(fn_4_22880, A(0), EN_SIZE) { en_3f2d0(GM_PASS); }
GM_HLE_VOID(fn_4_229E0, A(0), EN_SIZE) { en_3f430(GM_PASS); }
GM_HLE_VOID(fn_4_22A00, A(0), EN_SIZE) { en_3f450(GM_PASS); }
GM_HLE_VOID(fn_4_22B10, A(0), EN_SIZE) { en_noop_3f560(GM_PASS); }
GM_HLE_VOID(BowserDamageEnd, A(0), EN_SIZE) { en_3f570(GM_PASS); }
GM_HLE_VOID(fn_4_22B60, A(0), EN_SIZE) { en_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_4_22BB0, A(0), EN_SIZE) { en_3f600(GM_PASS); }
GM_HLE_VOID(fn_4_23590, A(0), EN_SIZE) { en_3ffe0(GM_PASS); }
GM_HLE_INT (fn_4_23850, A(0), EN_SIZE) { en_402a0(GM_PASS); }
GM_HLE_VOID(fn_4_238D0, A(0), EN_SIZE) { en_40320(GM_PASS); }
GM_HLE_VOID(fn_4_23A70, A(0), EN_SIZE) { en_404c0(GM_PASS); }
GM_HLE_VOID(fn_4_23BE0, A(0), EN_SIZE) { en_40630(GM_PASS); }
GM_HLE_VOID(fn_4_23CB0, A(0), EN_SIZE) { en_40700(GM_PASS); }
GM_HLE_VOID(fn_4_23CC0, A(0), EN_SIZE) { en_40710(GM_PASS); }
GM_HLE_VOID(fn_4_23EE0, A(0), EN_SIZE) { en_40930(GM_PASS); }
GM_HLE_INT (fn_4_24300, A(0), EN_SIZE) { en_40d50(GM_PASS); }
GM_HLE_VOID(fn_4_243A0, A(0), EN_SIZE) { en_40df0(GM_PASS); }
GM_HLE_VOID(fn_4_24490, A(0), EN_SIZE) { en_40ee0(GM_PASS); }
GM_HLE_VOID(fn_4_24500, A(0), EN_SIZE) { en_40f50(GM_PASS); }
GM_HLE_VOID(fn_4_24580, A(0), EN_SIZE) { en_40fd0(GM_PASS); }
GM_HLE_VOID(fn_4_24640, A(0), EN_SIZE) { en_41090(GM_PASS); }
GM_HLE_VOID(fn_4_248A0, A(0), EN_SIZE) { en_noop_412f0(GM_PASS); }
GM_HLE_VOID(fn_4_248B0, A(0), EN_SIZE) { en_41300(GM_PASS); }
GM_HLE_VOID(fn_4_249C0, A(0), EN_SIZE) { en_41410(GM_PASS); }
GM_HLE_VOID(fn_4_24AC0, A(0), EN_SIZE) { en_noop_41510(GM_PASS); }
GM_HLE_VOID(fn_4_24AD0, A(0), EN_SIZE) { en_41520(GM_PASS); }
GM_HLE_VOID(fn_4_24B10, A(0), EN_SIZE) { en_effect_1560(GM_PASS); }
GM_HLE_VOID(fn_4_24DA0, A(0), EN_SIZE) { en_noop_417f0(GM_PASS); }
GM_HLE_VOID(fn_4_24DB0, A(0), EN_SIZE) { en_41800(GM_PASS); }
GM_HLE_VOID(fn_4_24FE0, A(0), EN_SIZE) { en_41a30(GM_PASS); }
GM_HLE_VOID(fn_4_254B0, A(0), EN_SIZE) { en_noop_41f00(GM_PASS); }
GM_HLE_VOID(fn_4_254C0, A(0), EN_SIZE) { en_41f10(GM_PASS); }
GM_HLE_VOID(fn_4_255B0, A(0), EN_SIZE) { en_effect_2000(GM_PASS); }
GM_HLE_VOID(fn_4_25BC0, A(0), EN_SIZE) { en_42610(GM_PASS); }
GM_HLE_VOID(fn_4_25CD0, A(0), EN_SIZE) { en_noop_42720(GM_PASS); }
GM_HLE_VOID(fn_4_25CE0, A(0), EN_SIZE) { en_42730(GM_PASS); }
GM_HLE_VOID(fn_4_25D90, A(0), EN_SIZE) { en_427e0(GM_PASS); }
GM_HLE_VOID(fn_4_25E10, A(0), EN_SIZE) { en_noop_42860(GM_PASS); }
GM_HLE_VOID(fn_4_25E20, A(0), EN_SIZE) { en_42870(GM_PASS); }
GM_HLE_VOID(fn_4_25ED0, A(0), EN_SIZE) { en_effect_2920(GM_PASS); }
GM_HLE_VOID(fn_4_26080, A(0), EN_SIZE) { en_noop_42ad0(GM_PASS); }
GM_HLE_VOID(fn_4_26090, A(0), EN_SIZE) { en_42ae0(GM_PASS); }
GM_HLE_VOID(fn_4_261A0, A(0), EN_SIZE) { en_effect_2bf0(GM_PASS); }
GM_HLE_VOID(fn_4_26400, A(0), EN_SIZE) { en_noop_42e50(GM_PASS); }
GM_HLE_VOID(fn_4_26410, A(0), EN_SIZE) { en_42e60(GM_PASS); }
GM_HLE_VOID(fn_4_26520, A(0), EN_SIZE) { en_42f70(GM_PASS); }
GM_HLE_VOID(fn_4_26890, A(0), EN_SIZE) { en_noop_432e0(GM_PASS); }
GM_HLE_VOID(fn_4_268A0, A(0), EN_SIZE) { en_432f0(GM_PASS); }
GM_HLE_VOID(fn_4_26940, A(0), EN_SIZE) { en_effect_3390(GM_PASS); }
GM_HLE_VOID(fn_4_26C20, A(0), EN_SIZE) { en_noop_43670(GM_PASS); }
GM_HLE_VOID(fn_4_26C30, A(0), EN_SIZE) { en_43680(GM_PASS); }
GM_HLE_VOID(fn_4_26CD0, A(0), EN_SIZE) { en_effect_3720(GM_PASS); }
GM_HLE_VOID(fn_4_270A0, A(0), EN_SIZE) { en_noop_43af0(GM_PASS); }
GM_HLE_VOID(fn_4_270B0, A(0), EN_SIZE) { en_43b00(GM_PASS); }
GM_HLE_VOID(fn_4_27140, A(0), EN_SIZE) { en_43b90(GM_PASS); }
GM_HLE_INT (fn_4_27310, A(0), EN_SIZE) { en_43d60(GM_PASS); }
GM_HLE_VOID(fn_4_27360, A(0), EN_SIZE) { en_noop_43db0(GM_PASS); }
GM_HLE_VOID(fn_4_27370, A(0), EN_SIZE) { en_43dc0(GM_PASS); }
GM_HLE_VOID(fn_4_273E0, A(0), EN_SIZE) { en_effect_3e30(GM_PASS); }
GM_HLE_VOID(fn_4_276E0, A(0), EN_SIZE) { en_noop_44130(GM_PASS); }
GM_HLE_VOID(fn_4_276F0, A(0), EN_SIZE) { en_44140(GM_PASS); }
GM_HLE_VOID(fn_4_27770, A(0), EN_SIZE) { en_441c0(GM_PASS); }
GM_HLE_VOID(fn_4_27880, A(0), EN_SIZE) { en_noop_442d0(GM_PASS); }
GM_HLE_VOID(fn_4_27890, A(0), EN_SIZE) { en_442e0(GM_PASS); }
GM_HLE_VOID(fn_4_279E0, A(0), EN_SIZE) { en_effect_4430(GM_PASS); }
GM_HLE_VOID(fn_4_27BC0, A(0), EN_SIZE) { en_noop_44610(GM_PASS); }
GM_HLE_VOID(fn_4_27BD0, A(0), EN_SIZE) { en_effect_4620(GM_PASS); }
GM_HLE_VOID(fn_4_27C30, A(0), EN_SIZE) { en_44680(GM_PASS); }
GM_HLE_VOID(fn_4_27CC0, A(0), EN_SIZE) { en_thunk_44710(GM_PASS); }
GM_HLE_VOID(fn_4_27CD0, A(0), EN_SIZE) { en_mvtEBA8_C(GM_PASS); }
GM_HLE_INT (fn_4_27DF0, A(0), EN_SIZE) { en_44840(GM_PASS); }
GM_HLE_INT (fn_4_27E00, A(0), EN_SIZE) { en_44850(GM_PASS); }
GM_HLE_INT (fn_4_27E10, A(0), EN_SIZE) { en_44860(GM_PASS); }
GM_HLE_INT (fn_4_27E20, A(0), EN_SIZE) { en_mvtE710_2C(GM_PASS); }
GM_HLE_INT (fn_4_27E30, A(0), EN_SIZE) { en_mvtE710_28(GM_PASS); }
GM_HLE_INT (fn_4_27E40, A(0), EN_SIZE) { en_mvtE710_24(GM_PASS); }
GM_HLE_INT (fn_4_27E50, A(0), EN_SIZE) { en_mvtE710_20(GM_PASS); }
GM_HLE_INT (fn_4_27E60, A(0), EN_SIZE) { en_mvtE710_1C(GM_PASS); }
GM_HLE_INT (fn_4_27E70, A(0), EN_SIZE) { en_mvtE710_18(GM_PASS); }
GM_HLE_INT (fn_4_27E80, A(0), EN_SIZE) { en_mvtE710_14(GM_PASS); }
GM_HLE_INT (fn_4_27E90, A(0), EN_SIZE) { en_mvtE710_10(GM_PASS); }
GM_HLE_INT (fn_4_27EA0, A(0), EN_SIZE) { en_mvtE710_C(GM_PASS); }
GM_HLE_INT (fn_4_27EB0, A(0), EN_SIZE) { en_mvtE710_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_27EF0, A(0), EN_SIZE) { en_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_4_27F00, A(0), EN_SIZE) { en_noop_44950(GM_PASS); }
GM_HLE_VOID(fn_4_27F10, A(0), EN_SIZE) { en_noop_44960(GM_PASS); }
GM_HLE_VOID(fn_4_27F20, A(0), EN_SIZE) { en_noop_44970(GM_PASS); }
GM_HLE_VOID(fn_4_27F30, A(0), EN_SIZE) { en_noop_44980(GM_PASS); }
GM_HLE_INT (fn_4_27F40, A(0), EN_SIZE) { en_44990(GM_PASS); }
GM_HLE_VOID(fn_4_27F50, A(0), EN_SIZE) { en_noop_449a0(GM_PASS); }
GM_HLE_VOID(fn_4_27F60, A(0), EN_SIZE) { en_noop_449b0(GM_PASS); }
GM_HLE_VOID(fn_4_27F70, A(0), EN_SIZE) { en_noop_449c0(GM_PASS); }
GM_HLE_VOID(fn_4_27F80, A(0), EN_SIZE) { en_noop_449d0(GM_PASS); }
GM_HLE_INT (fn_4_27F90, A(0), EN_SIZE) { en_449e0(GM_PASS); }
GM_HLE_INT (fn_4_27FA0, A(0), EN_SIZE) { en_449f0(GM_PASS); }
GM_HLE_INT (fn_4_28000, A(0), EN_SIZE) { en_44a50(GM_PASS); }
GM_HLE_INT (fn_4_28010, A(0), EN_SIZE) { en_44a60(GM_PASS); }
GM_HLE_INT (fn_4_28020, A(0), EN_SIZE) { en_44a70(GM_PASS); }
GM_HLE_INT (fn_4_28030, A(0), EN_SIZE) { en_44a80(GM_PASS); }
GM_HLE_VOID(fn_4_28040, A(0), EN_SIZE) { en_44a90(GM_PASS); }
GM_HLE_VOID(fn_4_28060, A(0), EN_SIZE) { en_44ab0(GM_PASS); }
GM_HLE_INT (fn_4_28070, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_28160, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_4_291E0, A(0), EN_SIZE) { en_45c30(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=boss03)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_boss-03.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define Z3_SCRATCH          0x80380000u
#define Z3_SCRATCH_LEN      0x2000
#define Z3_S_PTR            (Z3_SCRATCH + 0x1FF0)
#define Z3_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define Z3_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define Z3_LOWMEM_LEN       0x20000
static const gm_test_t z3_tests[] = {
    GM_TEST(fn_4_18500, 0, ""), GM_TEST(fn_4_18510, 0, ""), GM_TEST(fn_4_18520, 0, ""), GM_TEST(fn_4_18530, 0, ""),
    GM_TEST(fn_4_18540, 0, ""), GM_TEST(fn_4_188D0, 0, ""), GM_TEST(fn_4_188E0, 0, ""), GM_TEST(fn_4_18C60, 0, "iP"),
    GM_TEST(fn_4_190A0, 0, ""), GM_TEST(fn_4_19240, 0, ""), GM_TEST(fn_4_19250, 0, ""), GM_TEST(fn_4_19260, 0, "P"),
    GM_TEST(fn_4_19280, 0, "P"), GM_TEST(fn_4_192B0, 0, ""), GM_TEST(fn_4_192C0, 0, ""), GM_TEST(fn_4_19470, 0, "iP"),
    GM_TEST(fn_4_197B0, 0, ""), GM_TEST(fn_4_199E0, 0, ""), GM_TEST(fn_4_19F50, 0, ""), GM_TEST(fn_4_1A060, 0, ""),
    GM_TEST(fn_4_1A1C0, 0, ""), GM_TEST(fn_4_1A2E0, 0, ""), GM_TEST(fn_4_1A670, 0, ""), GM_TEST(fn_4_1A860, 0, ""),
    GM_TEST(fn_4_1AB20, 0, ""), GM_TEST(fn_4_1AD00, 0, ""), GM_TEST(fn_4_1AFD0, 0, ""), GM_TEST(fn_4_1C1F0, 0, ""),
    GM_TEST(fn_4_1C200, 0, ""), GM_TEST(fn_4_1C210, 0, ""), GM_TEST(fn_4_1C220, 0, ""), GM_TEST(fn_4_1C230, 0, ""),
    GM_TEST(fn_4_1C240, 0, ""), GM_TEST(fn_4_1C250, 0, ""), GM_TEST(fn_4_1C260, 0, ""), GM_TEST(fn_4_1C270, 0, ""),
    GM_TEST(fn_4_1C280, 0, ""), GM_TEST(fn_4_1C290, 0, ""), GM_TEST(fn_4_1C2A0, 0, ""), GM_TEST(fn_4_1C2B0, 0, ""),
    GM_TEST(fn_4_1C5D0, 0, ""), GM_TEST(fn_4_1C5E0, 0, ""), GM_TEST(fn_4_1C5F0, 0, ""), GM_TEST(fn_4_1C600, 0, ""),
    GM_TEST(fn_4_1C610, 0, ""), GM_TEST(fn_4_1C620, 0, ""), GM_TEST(fn_4_1C630, 0, ""), GM_TEST(fn_4_1C640, 0, ""),
    GM_TEST(fn_4_1CE90, 0, ""), GM_TEST(fn_4_1D010, 0, ""), GM_TEST(fn_4_1D020, 0, ""), GM_TEST(fn_4_1D030, 0, ""),
    GM_TEST(fn_4_1D0E0, 0, "P"), GM_TEST(fn_4_1D110, 0, ""), GM_TEST(fn_4_1D120, 0, "P"), GM_TEST(fn_4_1D1E0, 0, "PP"),
    GM_TEST(fn_4_1D660, 0, ""), GM_TEST(fn_4_1D670, 0, ""), GM_TEST(fn_4_1D680, 0, ""), GM_TEST(fn_4_1D810, 0, ""),
    GM_TEST(fn_4_1D860, 0, ""), GM_TEST(fn_4_1D870, 0, ""), GM_TEST(fn_4_1D880, 0, ""), GM_TEST(fn_4_1D890, 0, ""),
    GM_TEST(fn_4_1DC30, 0, ""), GM_TEST(fn_4_1DE50, 0, "Pi"), GM_TEST(fn_4_1E1A0, 0, ""), GM_TEST(fn_4_1E4B0, 0, ""),
    GM_TEST(fn_4_1EBD0, 0, ""), GM_TEST(fn_4_1EC40, 0, ""), GM_TEST(fn_4_1EC50, 0, ""), GM_TEST(fn_4_1EC80, 0, ""),
    GM_TEST(fn_4_1EC90, 0, ""), GM_TEST(fn_4_1ECC0, 0, ""), GM_TEST(fn_4_1ECD0, 0, ""), GM_TEST(fn_4_1ED00, 0, ""),
    GM_TEST(fn_4_1ED10, 0, ""), GM_TEST(fn_4_1ED40, 0, ""), GM_TEST(fn_4_1ED50, 0, ""), GM_TEST(fn_4_1ED80, 0, ""),
    GM_TEST(fn_4_1EF80, 0, ""), GM_TEST(fn_4_1EF90, 0, ""), GM_TEST(fn_4_1EFC0, 0, ""), GM_TEST(fn_4_1EFD0, 0, ""),
    GM_TEST(fn_4_1F000, 0, ""), GM_TEST(fn_4_1F220, 0, ""), GM_TEST(fn_4_1F350, 0, ""), GM_TEST(fn_4_1F530, 0, ""),
    GM_TEST(fn_4_1F7A0, 0, ""), GM_TEST(fn_4_1F8C0, 0, ""), GM_TEST(fn_4_1F8D0, 0, ""), GM_TEST(fn_4_1F8E0, 0, ""),
    GM_TEST(fn_4_1F8F0, 0, "P"), GM_TEST(fn_4_1F910, 0, ""), GM_TEST(fn_4_1F920, 0, ""), GM_TEST(fn_4_1F930, 0, ""),
    GM_TEST(fn_4_1F940, 0, ""), GM_TEST(fn_4_1F950, 0, ""), GM_TEST(fn_4_1F960, 0, ""), GM_TEST(fn_4_1F980, 0, ""),
    GM_TEST(fn_4_1F990, 0, ""), GM_TEST(fn_4_1FA30, 0, ""), GM_TEST(fn_4_210F0, 0, ""), GM_TEST(fn_4_21100, 0, ""),
    GM_TEST(fn_4_21110, 0, ""), GM_TEST(fn_4_21120, 0, ""), GM_TEST(fn_4_21130, 0, ""), GM_TEST(fn_4_21140, 0, ""),
    GM_TEST(fn_4_21150, 0, ""), GM_TEST(fn_4_21160, 0, ""), GM_TEST(fn_4_21170, 0, ""), GM_TEST(fn_4_21180, 0, ""),
    GM_TEST(fn_4_21190, 0, ""), GM_TEST(fn_4_211A0, 0, ""), GM_TEST(fn_4_211B0, 0, ""), GM_TEST(fn_4_211C0, 0, ""),
    GM_TEST(fn_4_211D0, 0, ""), GM_TEST(fn_4_211E0, 0, ""), GM_TEST(fn_4_217E0, 0, ""), GM_TEST(fn_4_217F0, 0, ""),
    GM_TEST(fn_4_21800, 0, ""), GM_TEST(fn_4_21810, 0, ""), GM_TEST(fn_4_21820, 0, ""), GM_TEST(fn_4_21830, 0, ""),
    GM_TEST(fn_4_21840, 0, ""), GM_TEST(fn_4_21850, 0, ""), GM_TEST(fn_4_21860, 0, ""), GM_TEST(fn_4_21870, 0, ""),
    GM_TEST(fn_4_21880, 0, ""), GM_TEST(fn_4_21890, 0, ""), GM_TEST(fn_4_218A0, 0, ""), GM_TEST(fn_4_218B0, 0, ""),
    GM_TEST(fn_4_218C0, 0, ""), GM_TEST(fn_4_218D0, 0, ""), GM_TEST(fn_4_22610, 0, ""), GM_TEST(fn_4_22860, 0, ""),
    GM_TEST(fn_4_22870, 0, ""), GM_TEST(fn_4_22B10, 0, ""), GM_TEST(fn_4_23CB0, 0, ""), GM_TEST(fn_4_248A0, 0, ""),
    GM_TEST(fn_4_24AC0, 0, ""), GM_TEST(fn_4_24DA0, 0, ""), GM_TEST(fn_4_254B0, 0, ""), GM_TEST(fn_4_25CD0, 0, ""),
    GM_TEST(fn_4_25E10, 0, ""), GM_TEST(fn_4_26080, 0, ""), GM_TEST(fn_4_26400, 0, ""), GM_TEST(fn_4_26890, 0, ""),
    GM_TEST(fn_4_26C20, 0, ""), GM_TEST(fn_4_270A0, 0, ""), GM_TEST(fn_4_27310, 0, "PP"), GM_TEST(fn_4_27360, 0, ""),
    GM_TEST(fn_4_276E0, 0, ""), GM_TEST(fn_4_27880, 0, ""), GM_TEST(fn_4_27BC0, 0, ""), GM_TEST(fn_4_27DF0, 0, ""),
    GM_TEST(fn_4_27E00, 0, ""), GM_TEST(fn_4_27E10, 0, ""), GM_TEST(fn_4_27E20, 0, ""), GM_TEST(fn_4_27E30, 0, ""),
    GM_TEST(fn_4_27E40, 0, ""), GM_TEST(fn_4_27E50, 0, ""), GM_TEST(fn_4_27E60, 0, ""), GM_TEST(fn_4_27E70, 0, ""),
    GM_TEST(fn_4_27E80, 0, ""), GM_TEST(fn_4_27E90, 0, ""), GM_TEST(fn_4_27EA0, 0, ""), GM_TEST(fn_4_27EF0, 0, ""),
    GM_TEST(fn_4_27F00, 0, ""), GM_TEST(fn_4_27F10, 0, ""), GM_TEST(fn_4_27F20, 0, ""), GM_TEST(fn_4_27F30, 0, ""),
    GM_TEST(fn_4_27F40, 0, ""), GM_TEST(fn_4_27F50, 0, ""), GM_TEST(fn_4_27F60, 0, ""), GM_TEST(fn_4_27F70, 0, ""),
    GM_TEST(fn_4_27F80, 0, ""), GM_TEST(fn_4_27F90, 0, ""), GM_TEST(fn_4_28000, 0, ""), GM_TEST(fn_4_28010, 0, ""),
    GM_TEST(fn_4_28020, 0, ""), GM_TEST(fn_4_28030, 0, ""), GM_TEST(fn_4_291E0, 0, ""),
};
static void z3_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < Z3_SCRATCH_LEN; a += 4)
        gm_set_u32(Z3_SCRATCH + a, gm_rand() % 2 ? Z3_SCRATCH + (gm_rand() % Z3_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t z3_arg(char k) {
    if (k == 'P') return Z3_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void z3_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("boss03")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { Z3_SCRATCH, Z3_SCRATCH_LEN, Z3_LOWMEM, Z3_LOWMEM_LEN };
    const gm_selftest_t t = { "boss03", z3_tests, (int)(sizeof z3_tests / sizeof *z3_tests), 300, r, 2, z3_randomize, z3_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
