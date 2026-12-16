/* gm_boss_01.c - d_en_bossNP's boss units (linked 0x80B1CBA0-0x80B26A2F), the profiles built at
 * 0x80B1CBA0-0x80B234E0: daEnBossCastleIggy_c (EN_BOSS_CASTLE_IGGY), daEnBossCastleLarry_c
 * (EN_BOSS_CASTLE_LARRY), daEnBossCastleLemmy_c (EN_BOSS_CASTLE_LEMMY): the game's own code (track
 * B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_boss-01.md). Functions that were in
 * gm_eb_boss.c (the module's transliteration) or recompiled only moved here.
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

#define EBCI_SIZE           4264        /* daEnBossCastleIggy_c */
#define EBCL_SIZE           4360        /* daEnBossCastleLarry_c */
#define EN_SIZE             4408        /* daEnBossCastleLemmy_c */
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
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_803576F4          0x803576F4u /* (by use) */
#define D_80358184          0x80358184u /* (by use) */
#define D_803581C4          0x803581C4u /* (by use) */
#define D_80358204          0x80358204u /* (by use) */
#define D_80358284          0x80358284u /* (by use) */
#define D_803582C4          0x803582C4u /* (by use) */
#define D_80358304          0x80358304u /* (by use) */
#define D_80358344          0x80358344u /* (by use) */
#define D_80358384          0x80358384u /* (by use) */
#define D_803583C4          0x803583C4u /* (by use) */
#define D_80358404          0x80358404u /* (by use) */
#define D_80358444          0x80358444u /* (by use) */
#define D_80358484          0x80358484u /* (by use) */
#define D_803585C4          0x803585C4u /* (by use) */
#define D_803586C4          0x803586C4u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358744          0x80358744u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_80997A98          0x80997A98u /* (by use) */
#define D_80997AD8          0x80997AD8u /* (by use) */
#define D_80997B58          0x80997B58u /* (by use) */
#define D_80997B98          0x80997B98u /* (by use) */
#define D_80997BD8          0x80997BD8u /* (by use) */
#define D_80999CAC          0x80999CACu /* (by use) */
#define D_8099D450          0x8099D450u /* (by use) */
#define D_8099D518          0x8099D518u /* (by use) */
#define D_8099D618          0x8099D618u /* (by use) */
#define D_8099D7E8          0x8099D7E8u /* (by use) */
#define D_8099D7F4          0x8099D7F4u /* (by use) */
#define D_80B1CB60          0x80B1CB60u /* (by use) */
#define EBCI_BSS_9AD8       0x80B89AD8u /* (daEnBossCastleIggy_c's bss, by use) */
#define EBCI_DATA_5E2C      0x80B75E2Cu /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E38      0x80B75E38u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E4C      0x80B75E4Cu /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E58      0x80B75E58u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E64      0x80B75E64u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E74      0x80B75E74u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E84      0x80B75E84u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5E98      0x80B75E98u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5EB0      0x80B75EB0u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_5EC0      0x80B75EC0u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_64F0      0x80B764F0u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_64FC      0x80B764FCu /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_6B2C      0x80B76B2Cu /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_6B60      0x80B76B60u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_DATA_C198      0x80B7C198u /* (daEnBossCastleIggy_c's data, by use) */
#define EBCI_MEMBER_VT_6508 0x80B76508u /* a member's vtable (its destructor, then 9 of this unit's functions) (by use) */
#define EBCI_PROFILE        0x80B75CE8u /* the profile EN_BOSS_CASTLE_IGGY (its build first) and the unit's data after it */
#define EBCI_RO_3AF8        0x80B73AF8u /* (daEnBossCastleIggy_c's rodata, by use) */
#define EBCI_RO_3B1C        0x80B73B1Cu /* (daEnBossCastleIggy_c's rodata, by use) */
#define EBCI_SID_ATTACK     0x80B89CE4u /* daEnBossCastleIggy_c StateID_Attack (sFStateID_c, its static init) */
#define EBCI_SID_ATTACKBEGIN 0x80B89C64u /* daEnBossCastleIggy_c StateID_AttackBegin (sFStateID_c, its static init) */
#define EBCI_SID_ATTACKEND  0x80B89D24u /* daEnBossCastleIggy_c StateID_AttackEnd (sFStateID_c, its static init) */
#define EBCI_SID_ATTACKREADY 0x80B89C24u /* daEnBossCastleIggy_c StateID_AttackReady (sFStateID_c, its static init) */
#define EBCI_SID_ATTACKSEARCH 0x80B89CA4u /* daEnBossCastleIggy_c StateID_AttackSearch (sFStateID_c, its static init) */
#define EBCI_SID_DEMOAWAKEEND 0x80B89F28u /* daEnBossCastleIggy_c StateID_DemoAwakeEnd (sFStateID_c, its static init) */
#define EBCI_SID_DEMOWAIT   0x80B89EA4u /* daEnBossCastleIggy_c StateID_DemoWait (sFStateID_c, its static init) */
#define EBCI_SID_DRIVING    0x80B89B28u /* daEnBossCastleIggy_c StateID_Driving (sFStateID_c, its static init) */
#define EBCI_SID_DRIVING_ST 0x80B89AE8u /* daEnBossCastleIggy_c StateID_Driving_St (sFStateID_c, its static init) */
#define EBCI_SID_UPSIDEDOWN 0x80B89BE8u /* daEnBossCastleIggy_c StateID_UpsideDown (sFStateID_c, its static init) */
#define EBCI_VTABLE         0x80B75ED0u /* daEnBossCastleIggy_c's vtable */
#define EBCL_BSS_9F58       0x80B89F58u /* (daEnBossCastleLarry_c's bss, by use) */
#define EBCL_BSS_C9BC       0x80B8C9BCu /* (daEnBossCastleLarry_c's bss, by use) */
#define EBCL_BSS_CB3C       0x80B8CB3Cu /* (daEnBossCastleLarry_c's bss, by use) */
#define EBCL_BSS_CB7C       0x80B8CB7Cu /* (daEnBossCastleLarry_c's bss, by use) */
#define EBCL_DATA_24C8      0x80B824C8u /* (daEnBossCastleLarry_c's data, by use) */
#define EBCL_DATA_6BA4      0x80B76BA4u /* (daEnBossCastleLarry_c's data, by use) */
#define EBCL_DATA_7298      0x80B77298u /* (daEnBossCastleLarry_c's data, by use) */
#define EBCL_DATA_75D4      0x80B775D4u /* (daEnBossCastleLarry_c's data, by use) */
#define EBCL_PROFILE        0x80B76B98u /* the profile EN_BOSS_CASTLE_LARRY (its build first) and the unit's data after it */
#define EBCL_RO_3C38        0x80B73C38u /* (daEnBossCastleLarry_c's rodata, by use) */
#define EBCL_SID_DEMOAWAKE_WAIT 0x80B89FE4u /* daEnBossCastleLarry_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBCL_VTABLE         0x80B76BE0u /* daEnBossCastleLarry_c's vtable */
#define EN_BSS_A160         0x80B8A160u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CBC4         0x80B8CBC4u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CC04         0x80B8CC04u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CC44         0x80B8CC44u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CC84         0x80B8CC84u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CCC4         0x80B8CCC4u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CE44         0x80B8CE44u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CE84         0x80B8CE84u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CEC4         0x80B8CEC4u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_BSS_CF04         0x80B8CF04u /* (daEnBossCastleLemmy_c's bss, by use) */
#define EN_DATA_2C10        0x80B82C10u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_2D40        0x80B82D40u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_33B0        0x80B833B0u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_7650        0x80B77650u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76B0        0x80B776B0u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76B8        0x80B776B8u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76CC        0x80B776CCu /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76E0        0x80B776E0u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76E8        0x80B776E8u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_76F0        0x80B776F0u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_8120        0x80B78120u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_DATA_8154        0x80B78154u /* (daEnBossCastleLemmy_c's data, by use) */
#define EN_PROFILE          0x80B77640u /* the profile EN_BOSS_CASTLE_LEMMY (its build first) and the unit's data after it */
#define EN_RO_3CE8          0x80B73CE8u /* (daEnBossCastleLemmy_c's rodata, by use) */
#define EN_RO_3D08          0x80B73D08u /* (daEnBossCastleLemmy_c's rodata, by use) */
#define EN_SID_CHASE        0x80B8A22Cu /* daEnBossCastleLemmy_c StateID_Chase (sFStateID_c, its static init) */
#define EN_SID_CHASE_ED     0x80B8A26Cu /* daEnBossCastleLemmy_c StateID_Chase_Ed (sFStateID_c, its static init) */
#define EN_SID_CHASE_LST    0x80B8A1B0u /* daEnBossCastleLemmy_c StateID_Chase_Lst (sFStateID_c, its static init) */
#define EN_SID_CHASE_ST     0x80B8A1ECu /* daEnBossCastleLemmy_c StateID_Chase_St (sFStateID_c, its static init) */
#define EN_SID_DEMOAWAKEEND 0x80B8A370u /* daEnBossCastleLemmy_c StateID_DemoAwakeEnd (sFStateID_c, its static init) */
#define EN_SID_DEMOWAIT     0x80B8A2ECu /* daEnBossCastleLemmy_c StateID_DemoWait (sFStateID_c, its static init) */
#define EN_SID_FILLAIR      0x80B8A170u /* daEnBossCastleLemmy_c StateID_FillAir (sFStateID_c, its static init) */
#define EN_SID_SHELLOUT     0x80B8A2ACu /* daEnBossCastleLemmy_c StateID_ShellOut (sFStateID_c, its static init) */
#define EN_VTABLE           0x80B776F8u /* daEnBossCastleLemmy_c's vtable */
#define FN_EBCI_1CE60       0x80B1CE60u /* ebci_1ce60 (a function pointer) */
#define FN_EBCI_STATEIF64F0_DTOR 0x80B1CEB0u /* ebci_stateIf64F0_dtor (a function pointer) */
#define FN_EBCL_215E0       0x80B215E0u /* ebcl_215e0 (a function pointer) */
#define FN_EBCL_NOOP_215D0  0x80B215D0u /* ebcl_noop_215d0 (a function pointer) */
#define FN_EBCL_STATEIF7298_DTOR 0x80B21620u /* ebcl_stateIf7298_dtor (a function pointer) */
#define F_0                 0x80B73B58u /* 0f */
#define F_0_3               0x80B73C6Cu /* 0.3f */
#define F_0_3C38            0x80B73C38u /* 0f */
#define F_0_3CF0            0x80B73CF0u /* 0f */
#define F_1                 0x80B73B8Cu /* 1f */
#define F_10                0x80B73BB0u /* 10f */
#define F_10_3C78           0x80B73C78u /* 10f */
#define F_10_3D44           0x80B73D44u /* 10f */
#define F_11                0x80B73D5Cu /* 11f */
#define F_12                0x80B73C80u /* 12f */
#define F_15                0x80B73B5Cu /* 15f */
#define F_1500              0x80B73C58u /* 1500f */
#define F_15_3C90           0x80B73C90u /* 15f */
#define F_15_3D54           0x80B73D54u /* 15f */
#define F_16                0x80B74EF0u /* 16f */
#define F_1628              0x80B73B88u /* 1628f */
#define F_17                0x80B73C84u /* 17f */
#define F_18                0x80B73BCCu /* 18f */
#define F_1_3C70            0x80B73C70u /* 1f */
#define F_1_3D1C            0x80B73D1Cu /* 1f */
#define F_20                0x80B73BD0u /* 20f */
#define F_22                0x80B73D58u /* 22f */
#define F_2_75              0x80B73BB4u /* 2.75f */
#define F_3                 0x80B73D18u /* 3f */
#define F_3_40282e38        0x80B73C68u /* 3.40282e+38f */
#define F_4500              0x80B73BB8u /* 4500f */
#define F_4500_3C74         0x80B73C74u /* 4500f */
#define F_5                 0x80B73CF8u /* 5f */
#define F_5500              0x80B73B90u /* 5500f */
#define F_64                0x80B73B84u /* 64f */
#define F_64_3C8C           0x80B73C8Cu /* 64f */
#define F_64_3D48           0x80B73D48u /* 64f */
#define F_M0_1875           0x80B73BBCu /* -0.1875f */
#define F_M0_1875_3D50      0x80B73D50u /* -0.1875f */
#define F_M1                0x80B73BD4u /* -1f */
#define F_M1_3C88           0x80B73C88u /* -1f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */

/* 0x80B1CBA0: the profile's build (EN_BOSS_CASTLE_IGGY): new daEnBossCastleIggy_c, its constructor inlined (the vtable 0x80B75ED0) */
static void ebci_build(GM_CTX) {
    I2_FN(0x80B1CBA0u);
    R(3) = 4264;
    BL(0x80B1CBC0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B1CBD0u, hle_fn_800A88A0);
        R(3) = EBCI_DATA_C198;
        gm_set_u32(R(30) + 3700, R(3));
        R(9) = R(30) + 3760;
        gm_set_u32(R(30) + 3704, R(30));
        R(4) = EBCI_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        R(3) = D_80350068;
        R(0) = R(9) + 12;
        gm_set_u32(R(30) + 3772, R(3));
        NV_R(31, 0);
        R(8) = EBCI_DATA_64FC;
        R(3) = R(30) + 3788;
        gm_set_u32(R(30) + 3768, R(0));
        R(4) = FN_EBCI_1CE60;
        R(5) = FN_EBCI_STATEIF64F0_DTOR;
        R(6) = 24;
        gm_set_u32(R(30) + 3764, R(31));
        R(7) = 6;
        gm_set_u32(R(9) + 16, R(9));
        gm_set_u32(R(30) + 3780, R(31));
        gm_set_u32(R(30) + 3784, R(31));
        gm_set_u32(R(30) + 3760, R(8));
        BL(0x80B1CC44u, __construct_array_802DC9A0);
        R(3) = R(30) + 3932;
        BL(0x80B1CC4Cu, hle_fn_800E8130);
        NV_R(29, R(30) + 3960);
        R(3) = R(29);
        BL(0x80B1CC58u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80B1CCA0: a member (vtable 0x80B76588)'s destructor (this, flags; vtable 0x80B76588) (by use) */
static void ebci_mvt6588_dtor(GM_CTX) {
    I2_FN(0x80B1CCA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B1CCC8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B1CCE0: not read further (by use): calls __dl__FPv */
static void ebci_1cce0(GM_CTX) {
    I2_FN(0x80B1CCE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B1CD08u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B1CD20: not read further (by use): calls fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebci_1cd20(GM_CTX) {
    I2_FN(0x80B1CD20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B1CD4Cu, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B1CD5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B1CD80: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B765A0) (by use) */
static void ebci_stateIf65A0_dtor(GM_CTX) {
    I2_FN(0x80B1CD80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 12;
        BL(0x80B1CDB0u, hle_fn_802BE7C0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B1CDBCu, hle_fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B1CDCCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B1CDF0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B764FC) (by use) */
static void ebci_stateIf64FC_dtor(GM_CTX) {
    I2_FN(0x80B1CDF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x80B1CE24u, hle_fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B1CE30u, hle_fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B1CE40u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B1CE60: not read further (by use): calls fn_800E8300 */
static void ebci_1ce60(GM_CTX) {
    I2_FN(0x80B1CE60u);
    R(0) = 0;
    R(4) = EBCI_DATA_64F0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 12;
    BL(0x80B1CE94u, hle_fn_800E8300);
    R(3) = R(31);
}

/* 0x80B1CEB0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B764F0) (by use) */
static void ebci_stateIf64F0_dtor(GM_CTX) {
    I2_FN(0x80B1CEB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B1CEDCu, hle_fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B1CEECu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B1CF10: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void ebci_1cf10(GM_CTX) {
    I2_FN(0x80B1CF10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x80B1CF44u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B1CF58u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B1CF68u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B1CF90: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void ebci_1cf90(GM_CTX) {
    I2_FN(0x80B1CF90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x80B1CFC8u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B1CFDCu, hle___dt__Q23EGG6EffectFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80B1CFECu, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80B1D010: not read further (by use): calls fn_4_18550, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, ebci_1d2e0, ebci_1d260, fn_2_10A610, __nw__FUl ..; fields + 172, + 176, + 180, + 288, + 3712, + 3716, + 3756, + 3758 */
static void ebci_1d010(GM_CTX) {
    I2_FN(0x80B1D010u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(5, R(3) + AC_POS_X);
    NV_R(31, EBCI_RO_3AF8);
    LFS(4, R(3) + AC_POS_Y);
    LFS(1, R(31) + 88);
    LFS(0, R(31) + 92);
    NV_R(30, R(3));
    FS(2, F(1) + F(5));
    LFS(3, R(3) + AC_POS_Z);
    FS(1, F(4) - F(0));
    LFS(0, R(31) + 96);
    STFS(R(3) + 3720, 5);
    NV_R(29, EBCI_PROFILE);
    STFS(R(3) + 3724, 4);
    STFS(R(3) + 3728, 3);
    STFS(R(3) + 3732, 2);
    STFS(R(3) + 3736, 1);
    STFS(R(3) + 3740, 0);
    BL(0x80B1D074u, hle_fn_4_18550);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 12;
    R(6) = R(31) + 0;
    R(7) = R(31) + 24;
    BL(0x80B1D08Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(3) = R(30);
    BL(0x80B1D094u, hle_fn_4_890);
    R(3) = R(30);
    BL(0x80B1D09Cu, hle_fn_4_810);
    R(3) = gm_u32(R(30) + 3712);
    R(4) = gm_u32(R(30) + 3716);
    LFS(0, R(3) + 1764);
    STFS(R(4) + 1580, 0);
    LFS(0, R(3) + 1768);
    STFS(R(4) + 1584, 0);
    LFS(0, R(3) + 1772);
    STFS(R(4) + 1588, 0);
    R(3) = gm_u32(R(30) + 3712);
    R(4) = gm_u32(R(30) + 3716);
    BL(0x80B1D0C8u, hle_fn_2_10A610);
    R(3) = 20;
    BL(0x80B1D0D0u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(5) = R(29) + 312;
        R(7) = gm_u32(R(29) + 312);
        R(6) = gm_u32(R(5) + 4);
        R(0) = gm_u32(R(5) + 8);
        R(4) = EBCI_DATA_5EC0;
        R(5) = gm_u32(R(30) + 3712);
        gm_set_u32(sp + 8, R(7));
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(5));
        gm_set_u32(R(3) + 8, R(7));
        gm_set_u32(R(3) + 12, R(6));
        gm_set_u32(sp + 12, R(6));
        gm_set_u32(sp + 16, R(0));
        gm_set_u32(R(3) + 16, R(0));
    }
    R(4) = gm_u32(R(30) + 3716);
    gm_set_u32(R(30) + 3956, R(3));
    gm_set_u32(R(4) + 2832, R(3));
    R(3) = R(30);
    BL(0x80B1D128u, hle_fn_4_C60);
    R(3) = R(31) + 36;
    LFS(8, R(31) + 96);
    LFS(0, R(3) + 12);
    R(7) = R(29) + 32;
    LFS(1, R(31) + 124);
    R(6) = R(29) + 120;
    FU(0) = fctiw_bits(F(0), 1);
    R(5) = R(29) + 280;
    LFS(7, R(31) + 100);
    R(3) = 0;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = 6;
    LFS(6, R(31) + 104);
    NV_R(29, R(30) + 3772);
    R(4) = gm_u32(sp + 28);
    NV_R(28, R(30) + 3788);
    LFS(5, R(31) + 108);
    NV_R(27, 0);
    LFS(4, R(31) + 112);
    LFS(3, R(31) + 116);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 128);
    STFS(R(30) + 3744, 8);
    STFS(R(30) + 3748, 8);
    STFS(R(30) + 3752, 8);
    gm_set_u32(R(30) + 1872, R(7));
    gm_set_u32(R(30) + 1880, R(6));
    gm_set_u32(R(30) + 1888, R(5));
    st16(base, (R(30) + 3756), R(4));
    st16(base, (R(30) + 3758), R(3));
    gm_set_u32(R(30) + 1304, R(0));
    STFS(R(30) + 3808, 8);
    STFS(R(30) + 3832, 7);
    STFS(R(30) + 3856, 6);
    STFS(R(30) + 3880, 5);
    STFS(R(30) + 3904, 4);
    STFS(R(30) + 3928, 3);
    STFS(R(30) + 3800, 8);
    STFS(R(30) + 3824, 2);
    STFS(R(30) + 3848, 1);
    STFS(R(30) + 3872, 1);
    STFS(R(30) + 3896, 0);
    STFS(R(30) + 3920, 8);
    for (;;) {
        R(3) = R(29);
        R(4) = R(28);
        BL(0x80B1D1E0u, hle_fn_802BE800);
        R(3) = gm_u32(R(30) + 3784);
        NV_R(27, R(27) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 6);
        NV_R(28, R(28) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 3784, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 96);
    R(3) = R(30) + 3932;
    LFS(2, R(31) + 116);
    BL(0x80B1D20Cu, hle_fn_800E81A0);
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(11) = sp + 64;
    R(3) = 1;
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
}

/* 0x80B1D240: not read further (by use): no calls; fields + 96 */
static void ebci_1d240(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_8099D450;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1D260: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 3732, + 3736, + 3740 */
static void ebci_1d260(GM_CTX) {
    I2_FN(0x80B1D260u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    NV_R(31, R(3));
    LFS(0, R(3) + 3732);
    STFS(sp + 8, 0);
    LFS(0, R(3) + 3736);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 3740);
    R(3) = 269;
    STFS(sp + 16, 0);
    BL(0x80B1D2A4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(31) + 3716, R(3));
    LFS(0, sp + 8);
    STFS(R(3) + 1580, 0);
    LFS(0, sp + 12);
    STFS(R(3) + 1584, 0);
    LFS(0, sp + 16);
    STFS(R(3) + 1588, 0);
}

/* 0x80B1D2E0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 3732, + 3736, + 3740 */
static void ebci_1d2e0(GM_CTX) {
    I2_FN(0x80B1D2E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    NV_R(31, R(3));
    LFS(0, R(3) + 3732);
    STFS(sp + 8, 0);
    LFS(0, R(3) + 3736);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 3740);
    R(3) = 268;
    STFS(sp + 16, 0);
    BL(0x80B1D324u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(31) + 3712, R(3));
}

/* 0x80B1D340: not read further (by use): no calls */
static void ebci_1d340(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1D350: not read further (by use): no calls; fields + 96, + 3716 */
static void ebci_1d350(GM_CTX) {
    I2_FN(0x80B1D350u);
    R(4) = EBCI_SID_DRIVING;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 3716);
    R(4) = D_8099D518;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D398u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1D3B0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebci_1d3b0(GM_CTX) {
    R(4) = R(3);
    R(7) = EBCI_RO_3AF8;
    R(6) = R(7) + 36;
    LFS(1, R(7) + 96);
    LFS(0, R(7) + 132);
    R(5) = R(7) + 12;
    LFS(3, R(6) + 36);
    LFS(2, R(6) + 32);
    R(6) = R(7) + 0;
    STFS(R(3) + 356, 1);
    R(7) = R(7) + 24;
    STFS(R(3) + 360, 0);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 3);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B1D400: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void ebci_1d400(GM_CTX) {
    I2_FN(0x80B1D400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B1D41Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B1D42Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B1D438u, hle_fn_8016F130);
    LFS(3, sp + 12);
    LFS(2, R(31) + AC_POS_Y);
    R(3) = EBCI_RO_3B1C;
    LFS(1, sp + 8);
    FS(2, F(3) - F(2));
    LFS(0, R(31) + AC_POS_X);
    LFS(3, R(3) + 36);
    FS(0, F(1) - F(0));
    LFS(1, R(3) + 32);
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 3);
}

/* 0x80B1D490: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 176, + 180, + 3716 */
static void ebci_1d490(GM_CTX) {
    I2_FN(0x80B1D490u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(27, R(3));
    NV_R(31, EBCI_RO_3AF8);
    R(3) = 0;
    BL(0x80B1D4B8u, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(3) + 180);
    R(0) = 0;
    LFS(1, R(3) + 176);
    NV_R(30, sp + 20);
    LFS(2, R(3) + 172);
    NV_R(29, sp + 8);
    STFS(sp + 44, 2);
    NV_R(28, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    gm_set_u32(R(27) + 1892, R(0));
    for (;;) {
        R(3) = R(28);
        BL(0x80B1D4ECu, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(4, R(27) + AC_POS_Y);
            LFS(0, sp + 48);
            LFS(3, R(3) + 176);
            FS(7, F(4) - F(0));
            LFS(2, R(27) + AC_POS_X);
            FS(5, F(4) - F(3));
            LFS(1, R(3) + 172);
            LFS(0, sp + 44);
            FS(6, F(2) - F(1));
            FS(8, F(2) - F(0));
            STFS(sp + 24, 5);
            LFS(4, R(27) + AC_POS_Z);
            STFS(sp + 20, 6);
            LFS(2, R(3) + 180);
            LFS(0, sp + 52);
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 6, ea_, 0, 0); }
            FS(5, F(4) - F(2));
            FS(0, F(4) - F(0));
            STFS(sp + 8, 8);
            { double a_ = frsp(F(6) * F(6)), b_ = frsp(ctx->ps1[6] * ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
            STFS(sp + 12, 7);
            { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 7, ea_, 0, 0); }
            { double a_ = frsp(F(5) * F(5) + F(6)), b_ = frsp(ctx->ps1[5] * ctx->ps1[5] + ctx->ps1[6]); F(4) = a_; ctx->ps1[4] = b_; }
            STFS(sp + 16, 0);
            { double a_ = frsp(F(7) * F(7)), b_ = frsp(ctx->ps1[7] * ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
            { double a_ = frsp(F(4) + ctx->ps1[6]), b_ = frsp(ctx->ps1[6]); F(4) = a_; ctx->ps1[4] = b_; }
            STFS(sp + 28, 5);
            { double a_ = frsp(F(0) * F(0) + F(7)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[7]); F(0) = a_; ctx->ps1[0] = b_; }
            { double a_ = frsp(F(0) + ctx->ps1[7]), b_ = frsp(ctx->ps1[7]); F(0) = a_; ctx->ps1[0] = b_; }
            cr_fcmp(ctx, 0, F(4), F(0));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                STFS(sp + 44, 1);
                STFS(sp + 48, 3);
                STFS(sp + 52, 2);
                gm_set_u32(R(27) + 1892, R(28));
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    LFS(1, sp + 48);
    LFS(0, R(27) + AC_POS_Y);
    R(3) = gm_u32(R(27) + 3716);
    FS(3, F(1) - F(0));
    LFS(2, sp + 44);
    LFS(0, R(27) + AC_POS_X);
    R(0) = gm_u32(R(3) + 1756);
    FS(2, F(2) - F(0));
    LFS(1, R(31) + 96);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 36, 3);
    STFS(sp + 40, 1);
    STFS(sp + 32, 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1760);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x1u) <= 0) {
            LFS(0, R(31) + 136);
            cr_fcmp(ctx, 0, F(3), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = 0;
                R(11) = sp + 80;
                return;
            }
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0;
                R(11) = sp + 80;
                return;
            }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(3), 5) != 0) {
                R(3) = 0;
                R(11) = sp + 80;
                return;
            }
        }
        LFS(1, sp + 36);
        LFS(0, R(31) + 140);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
            R(11) = sp + 80;
            return;
        }
        LFS(1, sp + 32);
        LFS(0, R(31) + 96);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            R(11) = sp + 80;
            return;
        }
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    R(3) = gm_u32(R(3) + 1760);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 5) != 0) {
            R(0) = R(3) - 2;
            if (CMPU(R(0), 0x1u) <= 0) {
                LFS(0, R(31) + 140);
                cr_fcmp(ctx, 0, F(3), F(0));
                if (CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(2), F(1));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 1;
                        R(11) = sp + 80;
                        return;
                    }
                }
            }
            R(3) = 0;
            R(11) = sp + 80;
            return;
        }
    }
    LFS(1, sp + 36);
    LFS(0, R(31) + 136);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    LFS(1, sp + 32);
    LFS(0, R(31) + 96);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80B1D6B0: not read further (by use): calls hle_fn_800E81E0, fn_800E85A0; fields + 3712, + 3932 */
static void ebci_1d6b0(GM_CTX) {
    I2_FN(0x80B1D6B0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 3712);
    LFS(0, R(4) + 1764);
    STFS(R(3) + AC_POS_X, 0);
    R(3) = R(3) + 3932;
    BL(0x80B1D6DCu, hle_fn_800E81E0);
    LFS(1, R(30) + 3932);
    R(3) = R(30) + 3760;
    NV_R(31, gm_u32(R(30) + 3712));
    BL(0x80B1D6ECu, hle_fn_800E85A0);
    LFS(2, R(31) + 1768);
    R(3) = 0x80B70000u;
    LFS(0, F_1628);
    FS(1, F(2) + F(1));
    STFS(R(30) + AC_POS_Z, 0);
    STFS(R(30) + AC_POS_Y, 1);
}

/* 0x80B1D720: not read further (by use): no calls */
static void ebci_1d720(GM_CTX) {
    R(3) = EBCI_RO_3B1C;
    LFS(1, R(3) + 40);
}

/* 0x80B1D730: not read further (by use): no calls */
static void ebci_1d730(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(3) = EBCI_RO_3B1C;
    LFS(0, R(3) + 20);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x80B1D760: not read further (by use): no calls */
static void ebci_1d760(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(3) = EBCI_RO_3B1C;
    LFS(0, R(3) + 24);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x80B1D790: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1892 */
static void ebci_1d790(GM_CTX) {
    I2_FN(0x80B1D790u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(0) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(5) = R(0) | 0x200u;
    LFS(2, R(3) + AC_POS_X);
    R(3) = 262;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B1D7D4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B1D800: not read further (by use): calls hle_fn_800E81C0; fields + 1348 */
static void ebci_1d800(GM_CTX) {
    I2_FN(0x80B1D800u);
    R(4) = 0x80B70000u;
    LFS(1, F_1);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 3932;
    BL(0x80B1D828u, hle_fn_800E81C0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1382;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D844u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1D860: not read further (by use): no calls; fields + 490, + 916, + 1524, + 1940 */
static void ebci_1d860(GM_CTX) {
    I2_FN(0x80B1D860u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBCI_SID_DEMOWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 490);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D904u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803585C4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D91Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80B1D950: probably the model's matrix (setDrawMatrix / calcWorld); calls calcWorld__Q23m3d5mdl_cFb, fn_80168230; fields + 3396 (by use) */
static void ebci_calcModel_d950(GM_CTX) {
    I2_FN(0x80B1D950u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B1D970u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 0;
    BL(0x80B1D980u, hle_fn_80168230);
    R(3) = 0x80B70000u;
    LFS(0, F_5500);
    R(3) = R(31) + 3396;
    STFS(sp + 16, 0);
    R(4) = EBCI_DATA_5E2C;
    R(6) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 3396);
    R(7) = 0;
    R(8) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1D9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1D9D0: daEnBossCastleIggy_c::execute (vtable 0x80B75ED0 + 0x20) */
static void ebci_execute(GM_CTX) {
    I2_FN(0x80B1D9D0u);
    R(4) = ld16(base, (R(3) + 3756));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 3756), R(0));
    }
    R(4) = ld16(base, (R(3) + 3758));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 3758), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DA14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80B1DA30: daEnBossCastleIggy_c::postExecute (vtable 0x80B75ED0 + 0x28) */
static void ebci_postExecute(GM_CTX) {
    I2_FN(0x80B1DA30u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80B1DA58u, hle_fn_4_1030);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80B1DA64u, hle_fn_800A8D90);
}

/* 0x80B1DA80: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebci_calcModel_da80(GM_CTX) {
    I2_FN(0x80B1DA80u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBCI_RO_3AF8);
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
    BL(0x80B1DAE0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B1DAF4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B1DB08u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 88;
    LFS(2, R(31) + 132);
    FU(3) = FU(1);
    BL(0x80B1DB1Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B1DB2Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B1DB40u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 40;
    LFS(2, R(31) + 136);
    FU(3) = FU(1);
    BL(0x80B1DB54u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B1DB64u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B1DB78u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B1DB84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B1DB90u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B1DB9Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B1DBC0: daEnBossCastleIggy_c::draw (vtable 0x80B75ED0 + 0x2C) */
static void ebci_draw(GM_CTX) {
    I2_FN(0x80B1DBC0u);
    BL(0x80B1DBD0u, hle_fn_800A8E10);
    R(3) = 1;
}

/* 0x80B1DBF0: daEnBossCastleIggy_c::deleteReady (vtable 0x80B75ED0 + 0x38) */
static void ebci_deleteReady(GM_CTX) {
    return;
}

/* 0x80B1DC00: daEnBossCastleIggy_c::doDelete (vtable 0x80B75ED0 + 0x14) */
static void ebci_doDelete(GM_CTX) {
    I2_FN(0x80B1DC00u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 3956);
    BL(0x80B1DC1Cu, hle___dl__FPv);
    R(3) = R(31);
    BL(0x80B1DC24u, hle_fn_4_188E0);
}

/* 0x80B1DC40: not read further (by use): calls fn_2_10C200; fields + 3716, + 3960 */
static void ebci_1dc40(GM_CTX) {
    I2_FN(0x80B1DC40u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(4) = EBCI_DATA_5E38;
    R(6) = sp + 8;
    R(8) = 0;
    NV_R(31, EBCI_RO_3AF8);
    NV_R(30, R(3));
    LFS(0, R(31) + 152);
    R(5) = gm_u32(R(3) + 3716);
    LFS(1, R(5) + 176);
    LFS(2, R(5) + 172);
    R(5) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 3960; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DCA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 3716);
    BL(0x80B1DCACu, hle_fn_2_10C200);
    STFS(sp + 20, 1);
    R(3) = gm_u32(R(30) + 3716);
    BL(0x80B1DCB8u, hle_fn_2_10C200);
    LFS(0, R(31) + 148);
    R(3) = R(30) + 3960;
    STFS(sp + 24, 1);
    R(4) = sp + 20;
    R(5) = 0;
    R(6) = 3;
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(30) + 3960);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DCE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 3960);
    R(3) = R(30) + 3960;
    LFS(1, R(31) + 156);
    R(4) = 3;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1DD20: daEnBossCastleIggy_c::initializeState_Driving_St (its StateID's, sinit) */
static void ebci_initializeState_Driving_St(GM_CTX) {
    return;
}

/* 0x80B1DD30: daEnBossCastleIggy_c::finalizeState_Driving_St (its StateID's, sinit) */
static void ebci_finalizeState_Driving_St(GM_CTX) {
    return;
}

/* 0x80B1DD40: daEnBossCastleIggy_c::executeState_Driving_St (its StateID's, sinit) */
static void ebci_executeState_Driving_St(GM_CTX) {
    I2_FN(0x80B1DD40u);
    R(4) = EBCI_SID_DRIVING;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DD6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1DD74u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1DD8Cu, hle_fn_4_DB0);
    }
}

/* 0x80B1DDA0: daEnBossCastleIggy_c::initializeState_Driving (its StateID's, sinit) */
static void ebci_initializeState_Driving(GM_CTX) {
    I2_FN(0x80B1DDA0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCI_DATA_5E4C;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B1DDC8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B1DDE0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B1DDF4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B1DE04u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 15192);
    R(3) = R(30) + 1348;
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = 1179;
    R(5) = 0;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DE30u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1DE50: daEnBossCastleIggy_c::finalizeState_Driving (its StateID's, sinit) */
static void ebci_finalizeState_Driving(GM_CTX) {
    return;
}

/* 0x80B1DE60: daEnBossCastleIggy_c::executeState_Driving (its StateID's, sinit) */
static void ebci_executeState_Driving(GM_CTX) {
    I2_FN(0x80B1DE60u);
    NV_R(31, EBCI_BSS_9AD8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1DE94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1DE9Cu, hle_fn_4_C60);
    R(3) = gm_u32(R(30) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        BL(0x80B1DEB4u, hle_fn_4_DB0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1DECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(30) + 3948);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x80B1DEE4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1DEFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1DF04u, hle_fn_800AA400);
    R(3) = R(30);
    BL(0x80B1DF0Cu, hle_fn_4_A40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(30) + 3756));
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 1528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1DF34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = R(31) + 332;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1DF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(3) = R(30);
    BL(0x80B1DF60u, hle_fn_4_A40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(30) + 3758));
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 144;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1DF8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B1DFB0: daEnBossCastleIggy_c::initializeState_FunnyAction (its StateID's, sinit) */
static void ebci_initializeState_FunnyAction(GM_CTX) {
    I2_FN(0x80B1DFB0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCI_DATA_5E58;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B1DFD4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B1DFECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0);
    R(4) = R(31) + 1604;
    BL(0x80B1E000u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1);
    BL(0x80B1E010u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1180;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1E040: daEnBossCastleIggy_c::finalizeState_FunnyAction (its StateID's, sinit) */
static void ebci_finalizeState_FunnyAction(GM_CTX) {
    GM_FN(0x80B1E040u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(5) = 0x80B70000u;
    R(4) = ld16(base, (R(3) + 3756));
    R(6) = EBCI_RO_3B1C;
    gm_set_u32(sp + 20, R(4));
    R(4) = 0x80B70000u;
    { uint32_t ea_ = (R(5) + 15264); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    LFS(1, R(6) + 12);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(0, R(4) + 15256);
    FS(2, F(2) - F(3));
    LFS(3, R(6) + 16);
    FS(0, F(1) * F(0));
    FU(1) = fctiw_bits(F(3), 1);
    FS(0, F(2) + F(0));
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 12);
    FU(0) = fctiw_bits(F(0), 1);
    st16(base, (R(3) + 3758), R(0));
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(3) + 3756), R(0));
}

/* 0x80B1E0B0: daEnBossCastleIggy_c::executeState_FunnyAction (its StateID's, sinit) */
static void ebci_executeState_FunnyAction(GM_CTX) {
    I2_FN(0x80B1E0B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E0E0u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E0F8u, hle_fn_4_DB0);
    }
    R(0) = gm_u8(R(31) + 3948);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80B1E110u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E130u, hle_fn_800AA400);
    R(3) = R(31) + 1604;
    BL(0x80B1E138u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_DRIVING_ST;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B1E170: daEnBossCastleIggy_c::initializeState_Topple (its StateID's, sinit) */
static void ebci_initializeState_Topple(GM_CTX) {
    I2_FN(0x80B1E170u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBCI_DATA_5E64);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 3712);
    BL(0x80B1E198u, hle_fn_2_10A5C0);
    R(0) = gm_u8(R(30) + 840);
    R(0) = R(0) ^R(3);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, EBCI_DATA_5E74);
    }
    R(4) = R(31);
    R(3) = R(30) + 1536;
    BL(0x80B1E1B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B1E1D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B1E1E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B1E1F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B1E200u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
}

/* 0x80B1E220: daEnBossCastleIggy_c::finalizeState_Topple (its StateID's, sinit) */
static void ebci_finalizeState_Topple(GM_CTX) {
    return;
}

/* 0x80B1E230: daEnBossCastleIggy_c::executeState_Topple (its StateID's, sinit) */
static void ebci_executeState_Topple(GM_CTX) {
    I2_FN(0x80B1E230u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E260u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E278u, hle_fn_4_DB0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E28Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E294u, hle_fn_800AA400);
    R(3) = R(31) + 1604;
    BL(0x80B1E29Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_DRIVING;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E2C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80B1E2C8u, hle_fn_4_A40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(31) + 3756));
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCI_SID_ATTACKREADY;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1E2F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B1E310: a tail call to fn_800AC1A0 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1e310(GM_CTX) {
    hle_fn_800AC1A0(ctx, base); return;
}

/* 0x80B1E320: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1e320(GM_CTX) {
    return;
}

/* 0x80B1E330: not read further (by use): calls ebci_1d6b0, ebci_1d800, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800AA400, fn_800AA620; fields + 96, + 1540, + 3712, + 3948 */
static void ebci_1e330(GM_CTX) {
    I2_FN(0x80B1E330u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E360u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E378u, hle_fn_4_DB0);
    }
    R(0) = gm_u8(R(31) + 3948);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80B1E390u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E3B0u, hle_fn_800AA400);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B1E3D4u, hle_fn_800AA620);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1200);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E3F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803582C4;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E40Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B1E420: a tail call to fn_800AC310 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1e420(GM_CTX) {
    hle_fn_800AC310(ctx, base); return;
}

/* 0x80B1E430: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1e430(GM_CTX) {
    return;
}

/* 0x80B1E440: not read further (by use): calls fn_800AA2A0, ebci_1d6b0, ebci_1d800, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800AA400, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540, + 3712, + 3948 */
static void ebci_1e440(GM_CTX) {
    I2_FN(0x80B1E440u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E470u, hle_fn_800AA2A0);
    gm_set_u32(R(31) + 1892, R(3));
    R(3) = R(31);
    BL(0x80B1E47Cu, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E494u, hle_fn_4_DB0);
    }
    R(0) = gm_u8(R(31) + 3948);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80B1E4ACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E4C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E4CCu, hle_fn_800AA400);
    R(3) = R(31) + 1604;
    BL(0x80B1E4D4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_ATTACKSEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B1E510: a tail call to fn_4_196C0 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1e510(GM_CTX) {
    hle_fn_4_196C0(ctx, base); return;
}

/* 0x80B1E520: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1e520(GM_CTX) {
    return;
}

/* 0x80B1E530: not read further (by use): calls fn_80166280, fn_800AA2A0, ebci_1d6b0, ebci_1d800, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800AA400 ..; fields + 96, + 864, + 1528, + 1540, + 1880, + 1896, + 1904, + 1944 */
static void ebci_1e530(GM_CTX) {
    I2_FN(0x80B1E530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E558u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1880);
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1660;
        R(4) = 1;
        BL(0x80B1E574u, hle_fn_80166280);
    }
    R(3) = R(31);
    BL(0x80B1E57Cu, hle_fn_800AA2A0);
    gm_set_u32(R(31) + 1892, R(3));
    R(3) = R(31);
    BL(0x80B1E588u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E5A0u, hle_fn_4_DB0);
    }
    R(0) = gm_u8(R(31) + 3948);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80B1E5B8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E5D8u, hle_fn_800AA400);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E5ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(31) + 1904);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0;
            } else {
                BL(0x80B1E6E8u, hle_search__7fBase_cFUi);
                R(4) = R(3);
            }
            R(3) = R(31);
            BL(0x80B1E6F4u, hle_fn_800AA6A0);
            R(3) = gm_u32(R(31) + 1896);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 1896, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCI_SID_ATTACK;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1E720u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80B1E60Cu, hle_fn_800AB650);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(31) + 1904, R(3));
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1944);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1192);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1E668u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (int16_t)R(3);
            gm_set_u32(R(31) + 1896, R(0));
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80B70000u;
    LFS(0, R(31) + 2764);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 15272); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) / F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    gm_set_u32(R(31) + 1896, R(0));
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B1E740: a tail call to fn_800AC7A0 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1e740(GM_CTX) {
    hle_fn_800AC7A0(ctx, base); return;
}

/* 0x80B1E750: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1e750(GM_CTX) {
    return;
}

/* 0x80B1E760: not read further (by use): calls ebci_1d6b0, ebci_1d800, search__7fBase_cFUi, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA6A0, fn_800AB700 ..; fields + 96, + 840, + 864, + 1540, + 1880, + 1904, + 1944, + 3712 */
static void ebci_1e760(GM_CTX) {
    I2_FN(0x80B1E760u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E78Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1E794u, hle_fn_4_C60);
    R(3) = gm_u32(R(30) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        BL(0x80B1E7ACu, hle_fn_4_DB0);
    }
    R(3) = gm_u32(R(30) + 1904);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 0);
    } else {
        BL(0x80B1E7C4u, hle_search__7fBase_cFUi);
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
            BL(0x80B1E8C4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 1944);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(30) + 1944, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EBCI_SID_ATTACKBEGIN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B1E8F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EBCI_SID_ATTACKEND;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B1E918u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80B1E7FCu, hle_fn_800AA6A0);
    R(3) = R(30);
    BL(0x80B1E804u, hle_fn_800AB700);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(30);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1260);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E828u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1256);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1420);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1E850u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 1904, R(0));
        R(3) = gm_u32(R(30) + 1880);
        R(0) = gm_u32(R(3) + 16);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0x80B70000u;
            R(3) = R(30) + 1660;
            LFS(1, F_0);
            R(4) = 1;
            BL(0x80B1E87Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
        R(0) = 2;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B1E890u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80B70000u;
    LFS(0, F_10);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1E8B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1E930: a tail call to fn_800ACA40 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1e930(GM_CTX) {
    hle_fn_800ACA40(ctx, base); return;
}

/* 0x80B1E940: not read further (by use): no calls; fields + 3756, + 3758 */
static void ebci_1e940(GM_CTX) {
    GM_FN(0x80B1E940u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(5) = 0x80B70000u;
    R(4) = ld16(base, (R(3) + 3758));
    R(6) = EBCI_RO_3B1C;
    gm_set_u32(sp + 20, R(4));
    R(4) = 0x80B70000u;
    { uint32_t ea_ = (R(5) + 15264); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    LFS(1, R(6) + 16);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(0, R(4) + 15256);
    FS(2, F(2) - F(3));
    LFS(3, R(6) + 12);
    FS(0, F(1) * F(0));
    FU(1) = fctiw_bits(F(3), 1);
    FS(0, F(2) + F(0));
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 12);
    FU(0) = fctiw_bits(F(0), 1);
    st16(base, (R(3) + 3756), R(0));
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(3) + 3758), R(0));
}

/* 0x80B1E9B0: not read further (by use): calls ebci_1d6b0, ebci_1d800; fields + 96, + 864, + 1280, + 1540, + 1920, + 1938, + 3712 */
static void ebci_1e9b0(GM_CTX) {
    I2_FN(0x80B1E9B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1E9D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1E9E0u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1E9F8u, hle_fn_4_DB0);
    }
    R(0) = gm_u32(R(31) + 1920);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1216);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1EA18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCI_SID_DRIVING_ST;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1EA98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1184);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1EA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0;
    R(0) = 2;
    st16(base, (R(31) + 1280), R(3));
    st16(base, (R(31) + 1938), R(4));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B1EAB0: not read further (by use): no calls */
static void ebci_1eab0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1EAC0: not read further (by use): no calls */
static void ebci_1eac0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1EAD0: a tail call to fn_800ACC20 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ead0(GM_CTX) {
    hle_fn_800ACC20(ctx, base); return;
}

/* 0x80B1EAE0: a tail call to fn_800ACD60 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1eae0(GM_CTX) {
    hle_fn_800ACD60(ctx, base); return;
}

/* 0x80B1EAF0: not read further (by use): calls ebci_1d6b0, ebci_1d800; fields + 96, + 220, + 224, + 228, + 864, + 916, + 1280, + 1540 */
static void ebci_1eaf0(GM_CTX) {
    I2_FN(0x80B1EAF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1EB20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1208);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1EB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    FU(31) = FU(1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_1 = 0;
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        if (!skip_1) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1224);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1EB64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) != 0) {
                skip_2 = 1;
            }
            if (!skip_2) {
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
                { uint32_t ea_ = (R(5) + 15272); FU(5) = ld64(base, ea_); }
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
                skip_2 = 1;
            }
        }
        if (!skip_2) {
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
                R(4) = EBCI_SID_UPSIDEDOWN;
                STFS(R(31) + AC_SCALE_Z, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1EC50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1EC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = R(31);
    BL(0x80B1EC6Cu, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1EC84u, hle_fn_4_DB0);
    }
}

/* 0x80B1ECA0: a tail call to fn_800ACF20 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1eca0(GM_CTX) {
    hle_fn_800ACF20(ctx, base); return;
}

/* 0x80B1ECB0: a tail call to fn_800ACFF0 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ecb0(GM_CTX) {
    hle_fn_800ACFF0(ctx, base); return;
}

/* 0x80B1ECC0: not read further (by use): calls HandleYSpeed, ebci_1d6b0; fields + 96, + 236, + 916, + 1540 */
static void ebci_1ecc0(GM_CTX) {
    I2_FN(0x80B1ECC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1ECE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1ECF0u, hle_HandleYSpeed);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1340);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1ED04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_2_75);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_UPSIDEDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1ED38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1ED4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80B1ED54u, hle_fn_4_C60);
}

/* 0x80B1ED70: a tail call to fn_800AD090 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ed70(GM_CTX) {
    hle_fn_800AD090(ctx, base); return;
}

/* 0x80B1ED80: a tail call to fn_800AD150 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ed80(GM_CTX) {
    hle_fn_800AD150(ctx, base); return;
}

/* 0x80B1ED90: not read further (by use): calls HandleYSpeed, ebci_1d6b0, ebci_1d800; fields + 96, + 236, + 916, + 1540, + 3712 */
static void ebci_1ed90(GM_CTX) {
    I2_FN(0x80B1ED90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1EDB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1EDC0u, hle_HandleYSpeed);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_2_75);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_UPSIDEDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1EDF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1EE08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80B1EE10u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1EE28u, hle_fn_4_DB0);
    }
}

/* 0x80B1EE40: a tail call to fn_800AD250 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ee40(GM_CTX) {
    hle_fn_800AD250(ctx, base); return;
}

/* 0x80B1EE50: a tail call to fn_800AD310 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ee50(GM_CTX) {
    hle_fn_800AD310(ctx, base); return;
}

/* 0x80B1EE60: not read further (by use): calls HandleYSpeed, ebci_1d6b0, ebci_1d800; fields + 96, + 236, + 916, + 1540, + 3712 */
static void ebci_1ee60(GM_CTX) {
    I2_FN(0x80B1EE60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1EE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1EE90u, hle_HandleYSpeed);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_2_75);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCI_SID_UPSIDEDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1EEC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1EED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80B1EEE0u, hle_fn_4_C60);
    R(3) = gm_u32(R(31) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80B1EEF8u, hle_fn_4_DB0);
    }
}

/* 0x80B1EF10: not read further (by use): calls fn_4_19E60, fn_2_10C140; fields + 3716 */
static void ebci_1ef10(GM_CTX) {
    I2_FN(0x80B1EF10u);
    NV_R(31, R(3));
    BL(0x80B1EF28u, hle_fn_4_19E60);
    R(4) = 0x80B70000u;
    R(3) = 0x80B70000u;
    LFS(0, F_M0_1875);
    LFS(1, F_4500);
    STFS(R(31) + AC_POS_Z, 1);
    R(3) = gm_u32(R(31) + 3716);
    STFS(R(31) + AC_ACCEL_Y, 0);
    BL(0x80B1EF48u, hle_fn_2_10C140);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B1EF70: a tail call to fn_4_19F50 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1ef70(GM_CTX) {
    hle_fn_4_19F50(ctx, base); return;
}

/* 0x80B1EF80: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkZoneBoundaries__13dStageActor_cFUi; fields + 96, + 236, + 864, + 1348, + 1540 */
static void ebci_1ef80(GM_CTX) {
    I2_FN(0x80B1EF80u);
    NV_R(31, EBCI_RO_3AF8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1EFB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1EFBCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B1EFC4u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1EFD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x80B1F044u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 148);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1F064u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1385;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1F080u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            LFS(1, R(31) + 128);
            LFS(0, R(31) + 200);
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
            BL(0x80B1F0B4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            return;
        }
        return;
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 96);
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

/* 0x80B1F0D0: daEnBossCastleIggy_c::initializeState_UpsideDown (its StateID's, sinit) */
static void ebci_initializeState_UpsideDown(GM_CTX) {
    I2_FN(0x80B1F0D0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCI_DATA_5E84;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B1F0F8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B1F110u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B1F124u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B1F134u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(30) + 3716);
    NV_R(31, 1);
    gm_set_u8(R(3) + 1772, (uint8_t)R(31));
    R(3) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 3716);
        gm_set_u8(R(3) + 1773, (uint8_t)R(31));
    }
    R(4) = 1;
    R(3) = 0;
    R(0) = 300;
    gm_set_u32(R(30) + 864, R(4));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B1F1A0: daEnBossCastleIggy_c::finalizeState_UpsideDown (its StateID's, sinit) */
static void ebci_finalizeState_UpsideDown(GM_CTX) {
    return;
}

/* 0x80B1F1B0: daEnBossCastleIggy_c::executeState_UpsideDown (its StateID's, sinit) */
static void ebci_executeState_UpsideDown(GM_CTX) {
    I2_FN(0x80B1F1B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBCI_RO_3AF8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1F1E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1F1ECu, hle_fn_4_C60);
    R(3) = gm_u32(R(30) + 3712);
    R(0) = gm_u8(R(3) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        BL(0x80B1F204u, hle_fn_4_DB0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30);
            BL(0x80B1F28Cu, hle_fn_4_F00);
            R(3) = gm_u32(R(30) + 3716);
            R(0) = gm_u8(R(3) + 1937);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(3) = R(30) + 1536;
            R(4) = EBCI_DATA_5EB0;
            BL(0x80B1F2B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 1604;
            R(4) = R(30) + 1540;
            R(5) = sp + 8;
            R(6) = 1;
            BL(0x80B1F2D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 96);
            R(3) = R(30) + 1540;
            R(4) = R(30) + 1604;
            BL(0x80B1F2E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 148);
            R(3) = R(30) + 1604;
            BL(0x80B1F2ECu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1292;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B1F308u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 3;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            LFS(1, R(31) + 204);
            R(3) = R(30) + 1604;
            BL(0x80B1F320u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1181;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1F344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 156);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1F358u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(30) + 1604;
            BL(0x80B1F360u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCI_SID_DRIVING_ST;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B1F384u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B1F22Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1536;
    R(4) = EBCI_DATA_5E98;
    BL(0x80B1F244u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B1F25Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B1F26Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 148);
    R(3) = R(30) + 1604;
    BL(0x80B1F278u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B1F3A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, removeFromList__13ActivePhysicsFv; fields + 96, + 258, + 840 (by use) */
static void ebci_setAnim_f3a0(GM_CTX) {
    I2_FN(0x80B1F3A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCI_DATA_5E4C;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B1F3C8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B1F3E0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B1F3F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B1F404u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 15192);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80B1F420u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F438u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, 1);
    R(0) = gm_u8(R(4) + R(0));
    gm_set_u32(R(30) + 1940, R(31));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30) + 328;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x80B1F464u, hle_removeFromList__13ActivePhysicsFv);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x80B1F480: not read further (by use): calls fn_800AE500, ActivePhysics_AddToList */
static void ebci_1f480(GM_CTX) {
    I2_FN(0x80B1F480u);
    NV_R(31, R(3));
    BL(0x80B1F498u, hle_fn_800AE500);
    R(3) = R(31) + 328;
    BL(0x80B1F4A0u, hle_ActivePhysics_AddToList);
}

/* 0x80B1F4C0: not read further (by use): calls ebci_1d6b0, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_ABAF0, fn_800B95B0, ebci_1dc40; fields + 864, + 1280, + 1540, + 3716 */
static void ebci_1f4c0(GM_CTX) {
    I2_FN(0x80B1F4C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1F4ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B1F4F4u, hle_fn_4_C60);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B1F500u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(3), 0) != 0) {
                R(3) = 30;
                R(4) = 0;
                BL(0x80B1F584u, hle_search__7fBase_cF6ActorsP7fBase_c);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(3));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x80B1F594u, hle_fn_2_ABB10);
                    R(3) = 191;
                    R(0) = 0x43300000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(3));
                    R(4) = 0x80B70000u;
                    gm_set_u32(sp + 8, R(0));
                    R(3) = R(31);
                    { uint32_t ea_ = (R(4) + 15272); FU(2) = ld64(base, ea_); }
                    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(2));
                    FS(0, F(0) * F(1));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                    NV_R(31, gm_u32(sp + 20));
                    BL(0x80B1F5D0u, hle_fn_2_ABAF0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 191);
                    }
                    R(3) = gm_u32(R(30) + 3716);
                    R(4) = R(31) & 0xFFu;
                    gm_set_u8(R(3) + 1564, (uint8_t)R(31));
                    R(3) = R(3) + 1652;
                    BL(0x80B1F5F0u, hle_fn_800B95B0);
                }
            }
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                BL(0x80B1F604u, hle_fn_4_11F0);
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
    { ctx->lr = 0x80B1F530u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80999CAC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(30) + 864);
    R(0) = 110;
    st16(base, (R(30) + 1280), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B1F620: not read further (by use): no calls; fields + 288, + 3716 */
static void ebci_1f620(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(4) = D_8099D618;
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    R(3) = gm_u32(R(3) + 3716);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1F650: a tail call to fn_800AE660 (no StateID or vtable here refers to it) (by use) */
static void ebci_thunk_1f650(GM_CTX) {
    hle_fn_800AE660(ctx, base); return;
}

/* 0x80B1F660: not read further (by use): calls ebci_1d6b0, ebci_1dc40; fields + 96, + 1348, + 1540 */
static void ebci_1f660(GM_CTX) {
    I2_FN(0x80B1F660u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1F688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1F690u, hle_fn_4_C60);
    R(3) = R(31);
    BL(0x80B1F698u, hle_fn_4_11F0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1192;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F6B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBCI_SID_DEMOAWAKEEND;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B1F6F0: daEnBossCastleIggy_c::initializeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebci_initializeState_DemoAwakeEnd(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80B1F700: daEnBossCastleIggy_c::finalizeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebci_finalizeState_DemoAwakeEnd(GM_CTX) {
    R(3) = gm_u32(R(3) + 3716);
    R(0) = 0;
    R(4) = 0;
    gm_set_u8(R(3) + 1564, (uint8_t)R(0));
    R(3) = R(3) + 1652;
    hle_fn_800B95B0(ctx, base); return;
}

/* 0x80B1F720: daEnBossCastleIggy_c::executeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebci_executeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B1F720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B1F748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B1F750u, hle_fn_4_C60);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(7) = gm_u32(R(31) + 3716);
            R(0) = 0x43300000u;
            R(5) = 0x80B70000u;
            R(4) = 0x80B70000u;
            R(6) = gm_u8(R(7) + 1564);
            R(3) = R(7) + 1652;
            gm_set_u32(sp + 12, R(6));
            { uint32_t ea_ = (R(5) + 15264); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 8, R(0));
            LFS(0, R(4) + 15304);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            gm_set_u8(R(7) + 1564, (uint8_t)R(0));
            R(4) = R(0) & 0xFFu;
            BL(0x80B1F800u, hle_fn_800B95B0);
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80B1F770u, hle_fn_4_11F0);
    R(3) = gm_u32(R(31) + 3716);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8099D618;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B1F820: daEnBossCastleIggy_c::GetActorType (vtable 0x80B75ED0 + 0x58) */
static void ebci_GetActorType(GM_CTX) {
    R(3) = 8;
}

/* 0x80B1F830: daEnBossCastleIggy_c::funsuiMoveX (vtable 0x80B75ED0 + 0xB8) */
static void ebci_funsuiMoveX(GM_CTX) {
    return;
}

/* 0x80B1F840: daEnBossCastleIggy_c::setCarryFall (vtable 0x80B75ED0 + 0x7C) */
static void ebci_setCarryFall(GM_CTX) {
    return;
}

/* 0x80B1F850: daEnBossCastleIggy_c::isSpinLiftUpEnable (vtable 0x80B75ED0 + 0x74) */
static void ebci_isSpinLiftUpEnable(GM_CTX) {
    R(3) = 1;
}

/* 0x80B1F860: daEnBossCastleIggy_c::getPlrNo (vtable 0x80B75ED0 + 0x6C) */
static void ebci_getPlrNo(GM_CTX) {
    R(3) = R(3) + 909;
}

/* 0x80B1F870: daEnBossCastleIggy_c::vf68 (vtable 0x80B75ED0 + 0x68) */
static void ebci_vf68(GM_CTX) {
    R(3) = 1;
}

/* 0x80B1F880: not read further (by use): no calls */
static void ebci_1f880(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1F890: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1f890(GM_CTX) {
    return;
}

/* 0x80B1F8A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1f8a0(GM_CTX) {
    return;
}

/* 0x80B1F8B0: not read further (by use): calls HandlesOverallScale */
static void ebci_1f8b0(GM_CTX) {
    R(3) = R(3) + 1124;
    hle_HandlesOverallScale(ctx, base); return;
}

/* 0x80B1F8C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1f8c0(GM_CTX) {
    return;
}

/* 0x80B1F8D0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1f8d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1F8F0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1f8f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1F910: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1f910(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1304;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1F930: not read further (by use): no calls; fields + 1348, + 1520, + 1528 */
static void ebci_1f930(GM_CTX) {
    I2_FN(0x80B1F930u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B1F958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        R(4) = 1303;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1F980u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        R(4) = 1302;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B1F9A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B1F9C0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B76558) (by use) */
static void ebci_stateIf6558_dtor(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1F9D0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1f9d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1308;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1F9F0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1f9f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1307;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FA10: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fa10(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FA30: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fa30(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FA50: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fa50(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1300;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FA70: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fa70(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1299;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FA90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fa90(GM_CTX) {
    return;
}

/* 0x80B1FAA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1faa0(GM_CTX) {
    return;
}

/* 0x80B1FAB0: not read further (by use): no calls */
static void ebci_1fab0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1FAC0: not read further (by use): no calls */
static void ebci_1fac0(GM_CTX) {
    R(3) = 1;
}

/* 0x80B1FAD0: not read further (by use): no calls */
static void ebci_1fad0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1FAE0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fae0(GM_CTX) {
    return;
}

/* 0x80B1FAF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1faf0(GM_CTX) {
    return;
}

/* 0x80B1FB00: not read further (by use): no calls; fields + 96 */
static void ebci_1fb00(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FB10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fb10(GM_CTX) {
    return;
}

/* 0x80B1FB20: not read further (by use): no calls; fields + 96 */
static void ebci_1fb20(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 756);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FB30: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fb30(GM_CTX) {
    return;
}

/* 0x80B1FB40: not read further (by use): no calls */
static void ebci_1fb40(GM_CTX) {
    R(3) = 40;
}

/* 0x80B1FB50: not read further (by use): calls __nw__FUl; fields + 1528 */
static void ebci_1fb50(GM_CTX) {
    I2_FN(0x80B1FB50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1528);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 8;
        BL(0x80B1FB78u, hle___nw__FUl);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 18;
            gm_set_u32(R(3) + 4, R(0));
            R(4) = EBCI_MEMBER_VT_6508;
            gm_set_u32(R(3) + 0, R(4));
        }
        gm_set_u32(R(31) + 1528, R(3));
    }
}

/* 0x80B1FBB0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B76548) (by use) */
static void ebci_stateIf6548_dtor(GM_CTX) {
    I2_FN(0x80B1FBB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B1FBD8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B1FBF0: not read further (by use): no calls */
static void ebci_1fbf0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1FC00: not read further (by use): no calls */
static void ebci_1fc00(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1FC10: not read further (by use): calls fn_80097EA0 */
static void ebci_1fc10(GM_CTX) {
    I2_FN(0x80B1FC10u);
    BL(0x80B1FC20u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x80B1FC40: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fc40(GM_CTX) {
    return;
}

/* 0x80B1FC50: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fc50(GM_CTX) {
    return;
}

/* 0x80B1FC60: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fc60(GM_CTX) {
    return;
}

/* 0x80B1FC70: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fc70(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1292;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FC90: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fc90(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1291;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FCB0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fcb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1293;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FCD0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fcd0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1288;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FCF0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebci_1fcf0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1286;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FD10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fd10(GM_CTX) {
    return;
}

/* 0x80B1FD20: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fd20(GM_CTX) {
    return;
}

/* 0x80B1FD30: not read further (by use): no calls */
static void ebci_1fd30(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10);
}

/* 0x80B1FD40: not read further (by use): calls setFrameForEntry__Q23m3d8anmClrFfi; fields + 1700 */
static void ebci_1fd40(GM_CTX) {
    R(4) = gm_u32(R(3) + 1700);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80B70000u;
    R(3) = R(3) + 1660;
    LFS(1, F_0);
    R(4) = 0;
    hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base); return;
}

/* 0x80B1FD64: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fd64(GM_CTX) {
    return;
}

/* 0x80B1FD70: not read further (by use): calls fn_80166280 */
static void ebci_1fd70(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 1660;
    hle_fn_80166280(ctx, base); return;
}

/* 0x80B1FD80: not read further (by use): no calls */
static void ebci_1fd80(GM_CTX) {
    R(3) = 0;
}

/* 0x80B1FD90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fd90(GM_CTX) {
    return;
}

/* 0x80B1FDA0: not read further (by use): no calls; fields + 1940 */
static void ebci_1fda0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1940);
    R(3) = R(0) & 0x2u;
}

/* 0x80B1FDB0: not read further (by use): no calls; fields + 1940 */
static void ebci_1fdb0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1940);
    R(3) = R(0) & 0x2u;
}

/* 0x80B1FDC0: not read further (by use): no calls; fields + 1940 */
static void ebci_1fdc0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1940);
    R(3) = R(0) & 0x2u;
}

/* 0x80B1FDD0: not read further (by use): no calls */
static void ebci_1fdd0(GM_CTX) {
    R(5) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(1, F_0);
    LFS(0, F_18);
    STFS(R(3) + 0, 1);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B1FDF0: daEnBossCastleIggy_c::getLookatPos (vtable 0x80B75ED0 + 0x70) */
static void ebci_getLookatPos(GM_CTX) {
    LFS(1, R(4) + 1928);
    LFS(0, R(4) + 1924);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 1);
}

/* 0x80B1FE10: not read further (by use): no calls */
static void ebci_1fe10(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15);
}

/* 0x80B1FE20: not read further (by use): no calls */
static void ebci_1fe20(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_20);
}

/* 0x80B1FE30: not read further (by use): no calls */
static void ebci_1fe30(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1);
}

/* 0x80B1FE40: not read further (by use): no calls */
static void ebci_1fe40(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1);
}

/* 0x80B1FE50: not read further (by use): no calls */
static void ebci_1fe50(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M1);
}

/* 0x80B1FE60: not read further (by use): no calls */
static void ebci_1fe60(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10);
}

/* 0x80B1FE70: not read further (by use): no calls */
static void ebci_1fe70(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64);
}

/* 0x80B1FE80: not read further (by use): no calls */
static void ebci_1fe80(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1189;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B1FEA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebci_noop_1fea0(GM_CTX) {
    return;
}

/* 0x80B1FEB0: daEnBossCastleIggy_c::dtor (vtable 0x80B75ED0 + 0x48) */
static void ebci_dtor(GM_CTX) {
    I2_FN(0x80B1FEB0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xF78u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B1FEF8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B1FF0Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 3932;
    R(4) = -1;
    BL(0x80B1FF18u, hle_fn_800E8160);
    R(3) = R(29) + 3788;
    R(4) = FN_EBCI_STATEIF64F0_DTOR;
    R(5) = 24;
    R(6) = 6;
    BL(0x80B1FF30u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0xEB0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x80B1FF48u, hle_fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80B1FF54u, hle_fn_802BE7C0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x80B1FF68u, hle_fn_800A8B10);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B1FF78u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B1FFA0: not read further (by use): no calls */
static void ebci_1ffa0(GM_CTX) {
    R(3) = 6;
}

/* 0x80B1FFB0: not read further (by use): no calls */
static void ebci_1ffb0(GM_CTX) {
    R(3) = 6;
}

/* 0x80B1FFC0: not read further (by use): no calls */
static void ebci_1ffc0(GM_CTX) {
    R(3) = 6;
}

/* 0x80B1FFD0: a member's virtual (its vtable 0x80B76508 + 0x2C) (by use) */
static void ebci_mvt6508_2C(GM_CTX) {
    R(3) = 6;
}

/* 0x80B1FFE0: a member's virtual (its vtable 0x80B76508 + 0x28) (by use) */
static void ebci_mvt6508_28(GM_CTX) {
    R(3) = 6;
}

/* 0x80B1FFF0: a member's virtual (its vtable 0x80B76508 + 0x24) (by use) */
static void ebci_mvt6508_24(GM_CTX) {
    R(3) = 6;
}

/* 0x80B20000: a member's virtual (its vtable 0x80B76508 + 0x20) (by use) */
static void ebci_mvt6508_20(GM_CTX) {
    R(3) = 6;
}

/* 0x80B20010: a member's virtual (its vtable 0x80B76508 + 0x1C) (by use) */
static void ebci_mvt6508_1C(GM_CTX) {
    R(3) = 1;
}

/* 0x80B20020: not read further (by use): no calls; fields + 4 */
static void ebci_20020(GM_CTX) {
    R(5) = 0x2AAB0000u;
    R(6) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(5) - 21845;
    R(5) = (((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32);
    R(0) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(0);
    R(0) = ((int32_t)R(5) * 6);
    R(0) = R(6) - R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    if (CMPS(R(4), 6) < 0) return;
    R(0) = R(5) + 1;
    R(0) = ((int32_t)R(0) * 6);
    gm_set_u32(R(3) + FB_PARAM, R(0));
}

/* 0x80B20060: a member's virtual (its vtable 0x80B76508 + 0x18) (by use) */
static void ebci_mvt6508_18(GM_CTX) {
    R(4) = 0x2AAB0000u;
    R(5) = gm_u32(R(3) + 4);
    R(0) = R(4) - 21845;
    R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(5)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    R(0) = ((int32_t)R(0) * 6);
    R(0) = R(5) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80B20090: a member's virtual (its vtable 0x80B76508 + 0x14) (by use) */
static void ebci_mvt6508_14(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(5) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = 1;
    R(4) = (((int64_t)(int32_t)R(5) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(3), (R(0) & 31)) & 0x1u;
}

/* 0x80B200C0: a member's virtual (its vtable 0x80B76508 + 0x10) (by use) */
static void ebci_mvt6508_10(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(5) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = 0;
    R(4) = (((int64_t)(int32_t)R(5) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    if (CMPS(R(0), 1) != 0) return;
    R(3) = 1;
}

/* 0x80B200F0: a member's virtual (its vtable 0x80B76508 + 0xC) (by use) */
static void ebci_mvt6508_C(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(3) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = (((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(4) = R(3) + R(0);
    R(0) = R(4) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
    R(0) = R(0) & R(4);
    R(0) = R(3) - R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80B20130: a member (vtable 0x80B76508)'s destructor (this, flags; vtable 0x80B76508) (by use) */
static void ebci_mvt6508_dtor(GM_CTX) {
    I2_FN(0x80B20130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B20158u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B20170: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B7657C) (by use) */
static void ebci_stateIf657C_dtor(GM_CTX) {
    return;
}

/* 0x80B20180: a member's virtual (its vtable 0x80B76588 + 0x14) (by use) */
static void ebci_mvt6588_14(GM_CTX) {
    return;
}

/* 0x80B20190: a member's virtual (its vtable 0x80B76588 + 0x10) (by use) */
static void ebci_mvt6588_10(GM_CTX) {
    return;
}

/* 0x80B201A0: a member's virtual (its vtable 0x80B76588 + 0xC) (by use) */
static void ebci_mvt6588_C(GM_CTX) {
    return;
}

/* 0x80B201B0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B75EC0) (by use) */
static void ebci_stateIf5EC0_dtor(GM_CTX) {
    I2_FN(0x80B201B0u);
    R(4) = R(3);
    R(12) = R(4) + 8;
    R(3) = gm_u32(R(3) + 4);
    BL(0x80B201CCu, __ptmf_scall_802DCBFC);
}

/* 0x80B201E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebci_sinit(GM_CTX) {
    I2_FN(0x80B201E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 704;
    NV_R(27, EBCI_PROFILE);
    R(3) = R(27) + 2256;
    NV_R(23, gm_u32(R(27) + 2256));
    R(6) = R(27) + 2268;
    R(5) = R(27) + 2280;
    R(12) = gm_u32(R(3) + 4);
    NV_R(26, EBCI_BSS_9AD8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(27) + 2904;
    R(10) = gm_u32(R(27) + 2268);
    R(3) = R(26) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2280);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(23));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x80B20264u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(23, gm_u32(sp + 644));
    NV_R(28, EBCI_DATA_6B60);
    R(12) = gm_u32(sp + 648);
    NV_R(29, 0x80B20000u);
    R(11) = gm_u32(sp + 652);
    R(4) = R(29) + 4144;
    R(10) = gm_u32(sp + 632);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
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
    BL(0x80B202CCu, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2292;
    R(6) = R(27) + 2304;
    R(5) = R(27) + 2316;
    NV_R(23, gm_u32(R(27) + 2292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2948;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 2304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2316);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(23));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x80B2032Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(23, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(29) + 4144;
    R(11) = gm_u32(sp + 616);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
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
    BL(0x80B20388u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2328;
    R(6) = R(27) + 2340;
    R(5) = R(27) + 2352;
    NV_R(23, gm_u32(R(27) + 2328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2988;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 2340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2352);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(23));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x80B203E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(23, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(29) + 4144;
    R(11) = gm_u32(sp + 580);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(26) + 144, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B20444u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2364;
    R(6) = R(27) + 2376;
    R(5) = R(27) + 2388;
    NV_R(23, gm_u32(R(27) + 2364));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 2376);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2388);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(23));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x80B204A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(23, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(29) + 4144;
    R(11) = gm_u32(sp + 544);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x80B20500u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2400;
    R(6) = R(27) + 2412;
    R(5) = R(27) + 2424;
    NV_R(23, gm_u32(R(27) + 2400));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3072;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 2412);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2424);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(23));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x80B20560u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(23, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(29) + 4144;
    R(11) = gm_u32(sp + 508);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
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
    BL(0x80B205BCu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2436;
    R(4) = R(27) + 2448;
    R(3) = R(27) + 2460;
    R(11) = gm_u32(R(27) + 2436);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 3116);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2448);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2460);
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
    BL(0x80B20618u, hle_fn_4_4750);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 332;
    BL(0x80B20628u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 332;
    NV_R(23, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(11) = gm_u32(sp + 472);
    NV_R(30, EBCI_DATA_6B2C);
    R(10) = gm_u32(sp + 452);
    NV_R(31, 0x80B20000u);
    R(9) = gm_u32(sp + 456);
    R(4) = R(31) + 4240;
    R(8) = gm_u32(sp + 460);
    R(5) = R(26) + 320;
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x80B20694u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2472;
    R(4) = R(27) + 2484;
    R(3) = R(27) + 2496;
    R(11) = gm_u32(R(27) + 2472);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2484);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2496);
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
    BL(0x80B206F0u, hle_fn_4_4740);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 396;
    BL(0x80B20700u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(23, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 436);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x80B20760u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2508;
    R(4) = R(27) + 2520;
    R(3) = R(27) + 2532;
    R(11) = gm_u32(R(27) + 2508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3204);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2532);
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
    BL(0x80B207BCu, hle_fn_4_4730);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 460;
    BL(0x80B207CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 460;
    NV_R(23, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 400);
    R(5) = R(26) + 448;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 460, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2082Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2544;
    R(4) = R(27) + 2556;
    R(3) = R(27) + 2568;
    R(11) = gm_u32(R(27) + 2544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3248);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2568);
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
    BL(0x80B20888u, hle_fn_4_4720);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 524;
    BL(0x80B20898u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 524;
    NV_R(23, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 364);
    R(5) = R(26) + 512;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x80B208F8u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2580;
    R(4) = R(27) + 2592;
    R(3) = R(27) + 2604;
    R(11) = gm_u32(R(27) + 2580);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3288);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2592);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2604);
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
    BL(0x80B20954u, hle_fn_4_4710);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 588;
    BL(0x80B20964u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 588;
    NV_R(23, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 328);
    R(5) = R(26) + 576;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x80B209C4u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2616;
    R(4) = R(27) + 2628;
    R(3) = R(27) + 2640;
    R(11) = gm_u32(R(27) + 2616);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3328);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2628);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2640);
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
    BL(0x80B20A20u, hle_fn_4_4700);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 652;
    BL(0x80B20A30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 652;
    NV_R(23, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 292);
    R(5) = R(26) + 640;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80B20A90u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2652;
    R(4) = R(27) + 2664;
    R(3) = R(27) + 2676;
    R(11) = gm_u32(R(27) + 2652);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3368);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2676);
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
    BL(0x80B20AECu, hle_fn_4_46F0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 716;
    BL(0x80B20AFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 716;
    NV_R(23, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 256);
    R(5) = R(26) + 704;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 716, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B20B5Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2688;
    R(4) = R(27) + 2700;
    R(3) = R(27) + 2712;
    R(11) = gm_u32(R(27) + 2688);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3408);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2700);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2712);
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
    BL(0x80B20BB8u, hle_fn_4_46E0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 780;
    BL(0x80B20BC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 780;
    NV_R(23, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 220);
    R(5) = R(26) + 768;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(3) + 12, R(23));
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
    BL(0x80B20C28u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2724;
    R(4) = R(27) + 2736;
    R(3) = R(27) + 2748;
    R(11) = gm_u32(R(27) + 2724);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3448);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2736);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2748);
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
    BL(0x80B20C84u, hle_fn_4_46D0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 844;
    BL(0x80B20C94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 844;
    NV_R(23, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 184);
    R(5) = R(26) + 832;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 844, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B20CF4u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2760;
    R(4) = R(27) + 2772;
    R(3) = R(27) + 2784;
    R(11) = gm_u32(R(27) + 2760);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3488);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2772);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2784);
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
    BL(0x80B20D50u, hle_fn_4_46C0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 908;
    BL(0x80B20D60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 908;
    NV_R(23, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 896;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 908, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B20DC0u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2796;
    R(4) = R(27) + 2808;
    R(3) = R(27) + 2820;
    R(11) = gm_u32(R(27) + 2796);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3528);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2808);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2820);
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
    BL(0x80B20E1Cu, hle_fn_4_46B0);
    NV_R(23, R(3));
    R(4) = R(25);
    R(3) = R(26) + 972;
    BL(0x80B20E2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 972;
    NV_R(24, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 112);
    R(5) = R(26) + 960;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 972, R(30));
    gm_set_u32(R(3) + 48, R(23));
    BL(0x80B20E8Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2832;
    R(4) = R(27) + 2844;
    R(3) = R(27) + 2856;
    R(11) = gm_u32(R(27) + 2832);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3568);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2844);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2856);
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
    BL(0x80B20EE8u, hle_fn_4_46A0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 1036;
    BL(0x80B20EF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 1036;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 4240;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 1024;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B20F58u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2868;
    R(6) = R(27) + 2880;
    R(5) = R(27) + 2892;
    NV_R(25, gm_u32(R(27) + 2868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3608;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 1104;
    R(10) = gm_u32(R(27) + 2880);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2892);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(25));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80B20FB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 1104;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(29) + 4144;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 1088;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(26) + 1104, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B21014u, __register_global_object_80B1CAC0);
    R(11) = sp + 704;
}

/* 0x80B210F0: not read further (by use): no calls */
static void ebci_210f0(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B21100: not read further (by use): no calls */
static void ebci_21100(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B21110: not read further (by use): no calls */
static void ebci_21110(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B21120: not read further (by use): no calls */
static void ebci_21120(GM_CTX) {
    R(3) = D_803583C4;
}

/* 0x80B21130: not read further (by use): no calls */
static void ebci_21130(GM_CTX) {
    R(3) = D_80358484;
}

/* 0x80B21140: not read further (by use): no calls */
static void ebci_21140(GM_CTX) {
    R(3) = D_80358444;
}

/* 0x80B21150: not read further (by use): no calls */
static void ebci_21150(GM_CTX) {
    R(3) = D_80358404;
}

/* 0x80B21160: not read further (by use): no calls */
static void ebci_21160(GM_CTX) {
    R(3) = D_80358384;
}

/* 0x80B21170: not read further (by use): no calls */
static void ebci_21170(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B21180: not read further (by use): no calls */
static void ebci_21180(GM_CTX) {
    R(3) = D_80358304;
}

/* 0x80B21190: not read further (by use): no calls */
static void ebci_21190(GM_CTX) {
    R(3) = D_803582C4;
}

/* 0x80B211A0: not read further (by use): no calls */
static void ebci_211a0(GM_CTX) {
    R(3) = D_80358284;
}

/* 0x80B21490: the profile's build (EN_BOSS_CASTLE_LARRY): new daEnBossCastleLarry_c, its constructor inlined (the vtable 0x80B76BE0) */
static void ebcl_build(GM_CTX) {
    I2_FN(0x80B21490u);
    R(3) = 4360;
    BL(0x80B214A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B214B8u, hle_fn_800A88A0);
        R(4) = EBCL_DATA_24C8;
        gm_set_u32(R(31) + 3700, R(4));
        gm_set_u32(R(31) + 3704, R(31));
        R(3) = EBCL_VTABLE;
        R(4) = FN_EBCL_215E0;
        R(5) = FN_EBCL_STATEIF7298_DTOR;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 3776;
        R(6) = 276;
        R(7) = 2;
        BL(0x80B214F4u, __construct_array_802DC9A0);
        R(3) = R(31) + 4328;
        R(6) = 12;
        R(4) = FN_EBCL_NOOP_215D0;
        R(5) = D_80B1CB60;
        R(7) = 2;
        BL(0x80B21514u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80B21530: not read further (by use): calls __dl__FPv */
static void ebcl_21530(GM_CTX) {
    I2_FN(0x80B21530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B21558u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B21570: not read further (by use): calls fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebcl_21570(GM_CTX) {
    I2_FN(0x80B21570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B2159Cu, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B215ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B215D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_215d0(GM_CTX) {
    return;
}

/* 0x80B215E0: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void ebcl_215e0(GM_CTX) {
    I2_FN(0x80B215E0u);
    NV_R(31, R(3));
    BL(0x80B215F8u, hle___ct__Q23EGG6EffectFv);
    R(3) = R(31);
    R(4) = EBCL_DATA_7298;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x80B21620: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B77298) (by use) */
static void ebcl_stateIf7298_dtor(GM_CTX) {
    I2_FN(0x80B21620u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B21650u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B21660u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B21680: not read further (by use): calls fn_4_34CA0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, Actor_GetVec3WithValuesAdded; fields + 172, + 176, + 3760, + 3764, + 3768 */
static void ebcl_21680(GM_CTX) {
    I2_FN(0x80B21680u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(2, R(3) + AC_POS_Y);
    NV_R(30, EBCL_RO_3C38);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(30) + 0);
    NV_R(27, R(3));
    STFS(R(3) + 3760, 1);
    STFS(R(3) + 3764, 2);
    STFS(R(3) + 3768, 0);
    BL(0x80B216D4u, hle_fn_4_34CA0);
    LFS(1, R(30) + 8);
    R(5) = 0x809A0000u;
    LFS(0, R(30) + 4);
    R(4) = R(5) - 10264;
    STFS(R(27) + 2112, 0);
    R(3) = 0x809A0000u;
    LFS(0, R(27) + 3760);
    R(0) = 0;
    STFS(R(27) + 2116, 1);
    NV_R(29, R(27));
    NV_R(31, 0);
    STFS(D_8099D7E8, 0);
    LFS(0, R(27) + 3764);
    STFS(R(4) + 4, 0);
    LFS(0, R(27) + 3768);
    STFS(R(4) + 8, 0);
    gm_set_u32(D_8099D7F4, R(0));
    for (;;) {
        R(4) = R(31) & 0xFu;
        R(3) = 272;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B21730u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(31, R(31) + 1);
        gm_set_u32(R(29) + 3736, R(3));
        cr_cmp_u(ctx, 0, R(31), 0x5u);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(2, R(27) + 3764);
    R(3) = EBCL_DATA_6BA4;
    LFS(4, R(27) + 3768);
    LFS(1, R(3) + 32);
    R(0) = 0;
    LFS(3, R(3) + 36);
    NV_R(29, R(27));
    FS(2, F(2) + F(1));
    LFS(0, R(3) + 28);
    LFS(1, R(27) + 3760);
    FS(3, F(4) + F(3));
    STFS(sp + 24, 2);
    NV_R(28, 0);
    FS(0, F(1) + F(0));
    STFS(sp + 28, 3);
    { uint32_t ea_ = (R(30) + 24); FU(29) = ld64(base, ea_); }
    NV_R(31, 0x43300000u);
    STFS(sp + 20, 0);
    LFS(30, R(30) + 12);
    STFS(R(27) + AC_POS_X, 0);
    LFS(31, R(30) + 16);
    STFS(R(27) + AC_POS_Y, 2);
    STFS(R(27) + AC_POS_Z, 3);
    gm_set_u32(R(27) + 3756, R(0));
    for (;;) {
        R(4) = gm_u32(R(29) + 3736);
        R(3) = sp + 8;
        BL(0x80B217B4u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = gm_u32(R(29) + 3736);
        gm_set_u32(sp + 32, R(31));
        R(3) = gm_u32(R(3) + 1744);
        LFS(1, R(27) + AC_POS_X);
        R(0) = gm_u32(R(3) + 0);
        LFS(2, sp + 8);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(29));
        FS(0, F(30) * F(0));
        FS(3, F(31) * F(0));
        FS(0, F(1) - F(3));
        if (wm_fge(GM_PASS, 2, 0)) {
            FS(0, F(3) + F(1));
            if (wm_fle(GM_PASS, 2, 0)) {
                gm_set_u32(R(27) + 3756, R(28));
                break;
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 5) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x80B21850: daEnBossCastleLarry_c::execute (vtable 0x80B76BE0 + 0x20) */
static void ebcl_execute(GM_CTX) {
    I2_FN(0x80B21850u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(12) = gm_u32(R(3) + 916);
    NV_R(26, R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B21884u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    NV_R(30, R(26));
    LFS(31, F_1500);
    NV_R(29, R(26) + 4328);
    NV_R(28, R(26) + 3776);
    NV_R(27, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        LFS(0, R(30) + 4332);
        R(3) = sp + 12;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        R(5) = gm_u32(R(31) - 25088);
        R(6) = 1;
        LFS(0, R(30) + 4328);
        R(7) = -1;
        LFS(1, R(5) + 60);
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        STFS(sp + 20, 31);
        R(5) = gm_u8(R(26) + 911);
        BL(0x80B218D8u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
        LFS(0, sp + 8);
        R(3) = R(28);
        STFS(R(30) + 4332, 0);
        R(4) = R(29);
        R(5) = 0;
        R(6) = 0;
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 176);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B21900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 2);
        NV_R(28, R(28) + 276);
        NV_R(30, R(30) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(26) + 3772);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(26) + 3772, R(0));
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x80B21950: daEnBossCastleLarry_c::doDelete (vtable 0x80B76BE0 + 0x14) */
static void ebcl_doDelete(GM_CTX) {
    I2_FN(0x80B21950u);
    BL(0x80B21960u, hle_fn_4_35050);
    R(3) = 1;
}

/* 0x80B21980: daEnBossCastleLarry_c::draw (vtable 0x80B76BE0 + 0x2C) */
static void ebcl_draw(GM_CTX) {
    I2_FN(0x80B21980u);
    BL(0x80B21990u, hle_fn_800A8E10);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80B219B0: daEnBossCastleLarry_c::postDraw (vtable 0x80B76BE0 + 0x34) */
static void ebcl_postDraw(GM_CTX) {
    hle_afterDraw__13dStageActor_cFi(ctx, base); return;
}

/* 0x80B219C0: not read further (by use): calls ActivePhysics_AddToList; fields + 96 */
static void ebcl_219c0(GM_CTX) {
    I2_FN(0x80B219C0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80B219DCu, hle_ActivePhysics_AddToList);
    R(0) = 0;
    gm_set_u32(R(31) + 896, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B219F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_ACCEL_Y, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = D_803581C4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B21A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B21A30: not read further (by use): calls fn_2_1130A0; fields + 176, + 236, + 248, + 276 */
static void ebcl_21a30(GM_CTX) {
    I2_FN(0x80B21A30u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(31, F_0_3C38);
    NV_R(31, R(3) + R(0));
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(30, R(3) + AC_POS_Y);
    LFS(29, R(3) + AC_SPEED_Y);
    for (;;) {
        cr_fcmp(ctx, 0, F(29), F(31));
        if (!CR_BIT(ctx, 1)) {
            R(3) = gm_u32(R(31) + 3736);
            R(4) = R(30);
            BL(0x80B21AC0u, hle_fn_2_1130A0);
            if (!wm_fge(GM_PASS, 30, 1)) break;
        }
        GM_LOOP();
        LFS(0, R(29) + AC_ACCEL_Y);
        LFS(1, R(29) + AC_SPEED_MAX_Y);
        FS(0, F(29) + F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            FU(1) = FU(0);
        }
        FU(29) = FU(1);
        NV_R(30, R(30) + 1);
        FS(30, F(30) + F(1));
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x80B21B10: not read further (by use): calls fn_800AA2A0, getPlayer__9daPyMng_cFi */
static void ebcl_21b10(GM_CTX) {
    I2_FN(0x80B21B10u);
    NV_R(31, R(3));
    R(3) = R(4);
    BL(0x80B21B2Cu, hle_fn_800AA2A0);
    BL(0x80B21B30u, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(31) + 0, 2);
    STFS(R(31) + FB_PARAM, 1);
    STFS(R(31) + FB_PROF_NAME, 0);
}

/* 0x80B21B60: not read further (by use): calls Actor_GetVec3WithValuesAdded, ebcl_21b10; fields + 3756 */
static void ebcl_21b60(GM_CTX) {
    I2_FN(0x80B21B60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80B70000u;
    { uint32_t ea_ = R(5) + 15456; R(4) = ld32(base, ea_); R(5) = ea_; }
    NV_R(30, gm_u32(R(3) + 3756));
    R(6) = 0x80B70000u;
    R(0) = gm_u32(R(5) + 4);
    NV_R(26, R(3));
    gm_set_u32(sp + 8, R(4));
    NV_R(31, sp + 8);
    LFS(31, F_3_40282e38);
    NV_R(29, 5);
    gm_set_u32(sp + 12, R(0));
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 0);
        NV_R(27, R(30) + R(0));
        if (CMPU(R(27), 0x4u) <= 0) {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(3) = sp + 28;
            R(4) = R(26) + R(0);
            R(4) = gm_u32(R(4) + 3736);
            BL(0x80B21BD0u, hle_Actor_GetVec3WithValuesAdded);
            R(4) = R(26);
            R(3) = sp + 16;
            BL(0x80B21BDCu, hle_fn_4_50C0);
            LFS(1, sp + 28);
            LFS(0, sp + 16);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(0), F(31));
            if (CR_BIT(ctx, 0)) {
                FU(31) = FU(0);
                NV_R(29, R(27));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(28), 0x2u) >= 0) break;
        GM_LOOP();
    }
    if (CMPU(R(29), 0x4u) <= 0) {
        NV_R(30, R(29));
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x80B21C40: not read further (by use): no calls; fields + 172, + 176, + 180, + 2800 */
static void ebcl_21c40(GM_CTX) {
    R(4) = gm_u32(R(3) + 2800);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    LFS(2, R(3) + AC_POS_X);
    R(6) = R(3) + 4328;
    LFS(1, R(3) + AC_POS_Y);
    R(5) = 0;
    LFS(0, R(3) + AC_POS_Z);
    R(7) = 0;
    STFS(R(3) + 4328, 2);
    R(8) = 0;
    STFS(R(3) + 4332, 1);
    STFS(R(3) + 4336, 0);
    { uint32_t ea_ = R(3) + 3776; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B21C8C: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_21c8c(GM_CTX) {
    return;
}

/* 0x80B21C90: not read further (by use): no calls; fields + 172, + 176, + 180, + 2800 */
static void ebcl_21c90(GM_CTX) {
    R(4) = gm_u32(R(3) + 2800);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    LFS(2, R(3) + AC_POS_X);
    R(6) = R(3) + 4340;
    LFS(1, R(3) + AC_POS_Y);
    R(5) = 0;
    LFS(0, R(3) + AC_POS_Z);
    R(7) = 0;
    STFS(R(3) + 4340, 2);
    R(8) = 0;
    STFS(R(3) + 4344, 1);
    STFS(R(3) + 4348, 0);
    { uint32_t ea_ = R(3) + 4052; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B21CDC: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_21cdc(GM_CTX) {
    return;
}

/* 0x80B21CE0: not read further (by use): calls fn_800AE420, removeFromList__13ActivePhysicsFv */
static void ebcl_21ce0(GM_CTX) {
    I2_FN(0x80B21CE0u);
    NV_R(31, R(3));
    BL(0x80B21CF8u, hle_fn_800AE420);
    R(3) = R(31) + 328;
    BL(0x80B21D00u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80B21D20: not read further (by use): calls fn_800AE510, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_113090, fn_2_113080; fields + 3736 */
static void ebcl_21d20(GM_CTX) {
    I2_FN(0x80B21D20u);
    NV_R(30, R(3));
    BL(0x80B21D44u, hle_fn_800AE510);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B21D50u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B21D5Cu, hle_fn_2_ABB10);
        FU(31) = FU(1);
    } else {
        R(3) = 0x80B70000u;
        LFS(31, F_0_3C38);
    }
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 3736);
        BL(0x80B21D78u, hle_fn_2_113090);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (!CR_BIT(ctx, 0)) {
            FU(1) = FU(31);
        }
        R(3) = gm_u32(R(30) + 3736);
        BL(0x80B21D90u, hle_fn_2_113080);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(31), 5) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80B21DC0: a tail call to fn_800AE500 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21dc0(GM_CTX) {
    hle_fn_800AE500(ctx, base); return;
}

/* 0x80B21DD0: not read further (by use): no calls; fields + 288 */
static void ebcl_21dd0(GM_CTX) {
    R(4) = 0x809A0000u;
    R(0) = 1;
    gm_set_u32(D_8099D7F4, R(0));
    R(4) = 3;
    R(0) = 0;
    R(5) = gm_u32(R(3) + AC_PROPERTIES);
    gm_set_u32(R(3) + 896, R(4));
    R(4) = R(5) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(4));
    gm_set_u32(R(3) + 3772, R(0));
}

/* 0x80B21E00: not read further (by use): no calls; fields + 96 */
static void ebcl_21e00(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCL_SID_DEMOAWAKE_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B21E20: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_21e20(GM_CTX) {
    return;
}

/* 0x80B21E30: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_21e30(GM_CTX) {
    return;
}

/* 0x80B21E40: a tail call to fn_800AE510 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21e40(GM_CTX) {
    hle_fn_800AE510(ctx, base); return;
}

/* 0x80B21E50: a tail call to fn_800AE500 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21e50(GM_CTX) {
    hle_fn_800AE500(ctx, base); return;
}

/* 0x80B21E60: not read further (by use): calls fn_800AB9F0, ebcl_21b60, Actor_GetVec3WithValuesAdded, ebcl_21a30; fields + 172, + 3756 */
static void ebcl_21e60(GM_CTX) {
    I2_FN(0x80B21E60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B21E80u, hle_fn_800AB9F0);
    R(3) = R(31);
    BL(0x80B21E88u, hle_fn_4_5110);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 3756, R(3));
    R(4) = R(31) + R(0);
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) + 3736);
    BL(0x80B21EA0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31);
    LFS(0, R(31) + AC_POS_X);
    R(4) = gm_u32(R(31) + 3756);
    FS(31, F(1) - F(0));
    BL(0x80B21EB8u, hle_fn_4_4FE0);
    R(0) = R(3) ^ 0x80000000u;
    R(3) = 0x43300000u;
    gm_set_u32(sp + 28, R(0));
    R(4) = 0x80B70000u;
    { uint32_t ea_ = (R(4) + 15440); FU(1) = ld64(base, ea_); }
    R(0) = -1;
    gm_set_u32(sp + 24, R(3));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(R(31) + 3772, R(0));
    FS(0, F(0) - F(1));
    FS(0, F(31) / F(0));
    STFS(R(31) + AC_SPEED_X, 0);
}

/* 0x80B21F10: a tail call to fn_800ABB90 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21f10(GM_CTX) {
    hle_fn_800ABB90(ctx, base); return;
}

/* 0x80B21F20: a tail call to fn_800ABB80 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21f20(GM_CTX) {
    hle_fn_800ABB80(ctx, base); return;
}

/* 0x80B21F30: not read further (by use): calls fn_800ABDB0, ebcl_21b60, Actor_GetVec3WithValuesAdded, ebcl_21a30; fields + 172, + 3756 */
static void ebcl_21f30(GM_CTX) {
    I2_FN(0x80B21F30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B21F50u, hle_fn_800ABDB0);
    R(3) = R(31);
    BL(0x80B21F58u, hle_fn_4_5110);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 3756, R(3));
    R(4) = R(31) + R(0);
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) + 3736);
    BL(0x80B21F70u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31);
    LFS(0, R(31) + AC_POS_X);
    R(4) = gm_u32(R(31) + 3756);
    FS(31, F(1) - F(0));
    BL(0x80B21F88u, hle_fn_4_4FE0);
    R(0) = R(3) ^ 0x80000000u;
    R(3) = 0x43300000u;
    gm_set_u32(sp + 28, R(0));
    R(4) = 0x80B70000u;
    { uint32_t ea_ = (R(4) + 15440); FU(1) = ld64(base, ea_); }
    R(0) = -1;
    gm_set_u32(sp + 24, R(3));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(R(31) + 3772, R(0));
    FS(0, F(0) - F(1));
    FS(0, F(31) / F(0));
    STFS(R(31) + AC_SPEED_X, 0);
}

/* 0x80B21FE0: a tail call to fn_800ABF30 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21fe0(GM_CTX) {
    hle_fn_800ABF30(ctx, base); return;
}

/* 0x80B21FF0: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_21ff0(GM_CTX) {
    hle_fn_800ABF20(ctx, base); return;
}

/* 0x80B22000: not read further (by use): calls ebcl_21b10; fields + 172, + 260, + 288, + 1280 */
static void ebcl_22000(GM_CTX) {
    I2_FN(0x80B22000u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80B22020u, hle_fn_4_50C0);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, sp + 8);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(7) = 1;
    } else {
        R(7) = 0;
    }
    R(3) = 0x43300000u;
    R(4) = D_8042C1A0;
    R(5) = 0x80B70000u;
    R(0) = gm_u8(R(4) + R(7));
    R(6) = 0x80B70000u;
    LFS(2, F_0_3);
    R(5) = 0x80B70000u;
    R(4) = (int8_t)R(0);
    gm_set_u32(sp + 24, R(3));
    R(4) = R(4) ^ 0x80000000u;
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    gm_set_u32(sp + 28, R(4));
    R(4) = 0;
    { uint32_t ea_ = (R(6) + 15440); FU(1) = ld64(base, ea_); }
    R(0) = R(0) & 0xFFFFFDFFu;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(3) = R(5) + 27556;
    gm_set_u8(R(31) + 840, (uint8_t)R(7));
    FS(1, F(0) - F(1));
    STFS(R(31) + AC_ACCEL_F, 2);
    LFS(0, R(5) + 27556);
    FS(0, F(1) * F(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(4));
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    R(0) = gm_u32(R(3) + 4);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B220D0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, fn_800AAF80 ..; fields + 96, + 172, + 232, + 258, + 840, + 1280, + 1348, + 2752 */
static void ebcl_220d0(GM_CTX) {
    I2_FN(0x80B220D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(31, R(3));
    BL(0x80B220FCu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B22104u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2210Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B22114u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3C38);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B22134u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B22144u, hle_fn_800AAF80);
        R(3) = gm_u8(R(31) + 840);
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = 0x43300000u;
        R(5) = cntlzw(R(3));
        R(3) = 0x80B70000u;
        R(7) = rotl32(R(5), 27) & 0xFFu;
        R(4) = D_8042C1A0;
        R(4) = gm_u8(R(4) + R(7));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 24, R(0));
        R(6) = 0x80B70000u;
        R(0) = (int8_t)R(4);
        { uint32_t ea_ = (R(3) + 15440); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(3) = R(31) + 1348;
        R(4) = 1297;
        R(5) = 0;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        gm_set_u8(R(31) + 840, (uint8_t)R(7));
        FS(1, F(0) - F(1));
        STFS(R(31) + AC_SPEED_X, 2);
        LFS(0, R(6) + 27556);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B221BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = (int16_t)ld16(base, (R(31) + 2752));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B221E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B221F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B22208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(4) = EBCL_DATA_6BA4;
        R(3) = gm_u8(R(4) + 56);
        LFS(4, R(4) + 8);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        NV_R(27, rotl32(R(0), 1) & 0x1u);
        CR0(ctx, R(27));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80B70000u;
            LFS(4, F_0_3C38);
        }
        R(3) = gm_u8(R(31) + 840);
        NV_R(28, D_8042C1A0);
        R(0) = 0x43300000u;
        R(4) = gm_u8(R(28) + R(3));
        R(3) = 0x80B70000u;
        LFS(0, R(31) + AC_SPEED_X);
        NV_R(26, R(31));
        R(4) = (int8_t)R(4);
        gm_set_u32(sp + 24, R(0));
        R(0) = R(4) ^ 0x80000000u;
        FU(3) = FU(0) & ~0x8000000000000000ull;
        gm_set_u32(sp + 28, R(0));
        NV_R(25, 0);
        { uint32_t ea_ = (R(3) + 15440); FU(2) = ld64(base, ea_); }
        NV_R(29, 0x80360000u);
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        LFS(0, R(31) + AC_POS_X);
        F(3) = frsp(F(3));
        FS(1, F(1) - F(2));
        NV_R(30, 0x80B90000u);
        FS(1, F(1) * F(4));
        FS(0, F(0) + F(1));
        FS(31, F(0) - F(3));
        FS(30, F(0) + F(3));
        for (;;) {
            R(4) = gm_u32(R(26) + 3736);
            R(3) = sp + 8;
            BL(0x80B222ACu, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            if (wm_fge(GM_PASS, 0, 31)) {
                if (wm_fle(GM_PASS, 0, 30)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    gm_set_u32(R(31) + 3756, R(25));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1312);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B222E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(31) + 840);
                        R(4) = R(29) - 31292;
                        R(0) = gm_u8(R(28) + R(0));
                        R(0) = (int8_t)R(0);
                        R(0) = ((int32_t)R(0) * (int32_t)R(3));
                        R(3) = R(31);
                        st16(base, (R(31) + AC_ANGLE_Y), R(0));
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B22314u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(4) = R(30) - 24348;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B22330u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(26, R(26) + 4);
            if (CMPS(R(25), 5) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 64;
}

/* 0x80B22370: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebcl_22370(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1295;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B22390: not read further (by use): no calls; fields + 288 */
static void ebcl_22390(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B223A0: not read further (by use): no calls; fields + 260 */
static void ebcl_223a0(GM_CTX) {
    R(4) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_3C38);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + AC_ACCEL_F, 0);
}

/* 0x80B223C0: not read further (by use): calls HandleYSpeed, Actor_GetVec3WithValuesAdded, ebcl_22610, checkFootEnm__5dBc_cFv, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 172, + 176, + 236, + 258, + 840, + 2752, + 3756 */
static void ebcl_223c0(GM_CTX) {
    I2_FN(0x80B223C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B223D8u, hle_HandleYSpeed);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = sp + 12;
    LFS(0, R(31) + AC_SPEED_Y);
    R(0) = gm_u32(R(31) + 3756);
    FS(0, F(1) + F(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + AC_POS_Y, 0);
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 3736);
    BL(0x80B22400u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, sp + 12);
    R(3) = EBCL_DATA_6BA4;
    STFS(sp + 8, 0);
    LFS(1, R(3) + 12);
    R(3) = R(31) + AC_POS_X;
    R(4) = sp + 8;
    BL(0x80B22420u, hle_fn_4_5BC0);
    STFS(R(31) + AC_POS_X, 1);
    R(3) = R(31) + 492;
    BL(0x80B2242Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3C38);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = 0x43300000u;
    R(5) = 0x80B70000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    R(4) = EBCL_DATA_6BA4;
    { uint32_t ea_ = (R(5) + 15440); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(0));
    LFS(0, R(4) + 16);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    st16(base, (R(31) + 2752), R(0));
    R(3) = (int16_t)R(0);
    LFS(0, R(4) + 20);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 44);
    R(0) = (int16_t)R(4);
    if (CMPS(R(3), R(0)) < 0) {
        st16(base, (R(31) + 2752), R(4));
    }
    R(4) = (int16_t)ld16(base, (R(31) + 2752));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B224CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B224E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B224F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 8);
    LFS(1, R(31) + AC_POS_X);
    R(3) = EBCL_DATA_6BA4;
    LFS(0, R(3) + 24);
    FS(1, F(2) - F(1));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_3C38);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B22538u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B22550u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
                    R(4) = D_803585C4;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B225B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
            { ctx->lr = 0x80B225FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B22610: not read further (by use): no calls; fields + 0 */
static void ebcl_22610(GM_CTX) {
    R(5) = 0x80B70000u;
    LFS(0, F_0_3C38);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(3) + 0);
        return;
    }
    R(5) = 0x80B70000u;
    LFS(0, F_1_3C70);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(4) + 0);
        return;
    }
    LFS(0, R(4) + 0);
    LFS(2, R(3) + 0);
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FS(1, F(2) + F(0));
}

/* 0x80B22660: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_22660(GM_CTX) {
    return;
}

/* 0x80B22670: not read further (by use): calls fn_4_35BA0 */
static void ebcl_22670(GM_CTX) {
    I2_FN(0x80B22670u);
    NV_R(31, R(3));
    BL(0x80B22688u, hle_fn_4_35BA0);
    R(3) = 0x80B70000u;
    LFS(0, F_4500_3C74);
    R(6) = EBCL_DATA_6BA4;
    STFS(R(31) + AC_POS_Z, 0);
    R(4) = 0x809A0000u;
    R(3) = 0x80430000u;
    R(5) = 3;
    LFS(0, R(6) + 44);
    R(0) = 1;
    STFS(R(31) + AC_SPEED_MAX_Y, 0);
    gm_set_u32(D_8099D7F4, R(5));
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    gm_set_u32(R(3) + 980, R(0));
    gm_set_u32(R(3) + 1116, R(0));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B226E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 864, + 1348, + 1540, + 1708 */
static void ebcl_226e0(GM_CTX) {
    I2_FN(0x80B226E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B22708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2271Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B22724u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2272Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B22740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80B227F8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            return;
        }
        return;
    }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_3C38);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = R(31) + 492;
    BL(0x80B22774u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(0, R(31) + AC_SPEED_Y);
    R(5) = EBCL_DATA_6BA4;
    R(4) = 0x80B70000u;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(2, R(5) + 48);
    R(0) = 0;
    R(3) = R(31);
    LFS(1, F_1_3C70);
    FS(0, F(2) * F(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    LFS(0, R(5) + 52);
    STFS(R(31) + AC_ACCEL_Y, 0);
    gm_set_u32(R(31) + 628, R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B227C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1315;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B227E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B22810: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_22810(GM_CTX) {
    return;
}

/* 0x80B22820: not read further (by use): no calls */
static void ebcl_22820(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1313;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B22840: not read further (by use): calls querySomething__Q23m3d6fanm_cFv */
static void ebcl_22840(GM_CTX) {
    R(4) = 0x80B70000u;
    R(3) = R(3) + 1604;
    LFS(1, F_12);
    hle_querySomething__Q23m3d6fanm_cFv(ctx, base); return;
}

/* 0x80B22850: not read further (by use): no calls */
static void ebcl_22850(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_17);
}

/* 0x80B22860: not read further (by use): no calls */
static void ebcl_22860(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_3C70);
}

/* 0x80B22870: not read further (by use): no calls */
static void ebcl_22870(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_3C70);
}

/* 0x80B22880: not read further (by use): no calls */
static void ebcl_22880(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M1_3C88);
}

/* 0x80B22890: not read further (by use): no calls */
static void ebcl_22890(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_3C78);
}

/* 0x80B228A0: not read further (by use): no calls; fields + 96 */
static void ebcl_228a0(GM_CTX) {
    I2_FN(0x80B228A0u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B228BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B228E0: not read further (by use): no calls */
static void ebcl_228e0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B228F0: not read further (by use): no calls */
static void ebcl_228f0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64_3C8C);
}

/* 0x80B22900: not read further (by use): no calls */
static void ebcl_22900(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15_3C90);
}

/* 0x80B22910: not read further (by use): no calls */
static void ebcl_22910(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1103;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B22930: daEnBossCastleLarry_c::dtor (vtable 0x80B76BE0 + 0x48) */
static void ebcl_dtor(GM_CTX) {
    I2_FN(0x80B22930u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 12;
        R(4) = D_80B1CB60;
        R(6) = 2;
        R(3) = R(3) + 4328;
        BL(0x80B2296Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 3776;
        R(4) = FN_EBCL_STATEIF7298_DTOR;
        R(5) = 276;
        R(6) = 2;
        BL(0x80B22984u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B22998u, hle_fn_800A8B10);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B229A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B229D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebcl_sinit(GM_CTX) {
    I2_FN(0x80B229D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 352;
    NV_R(28, EBCL_PROFILE);
    R(5) = R(28) + 2000;
    R(11) = gm_u32(R(28) + 2000);
    R(4) = R(28) + 2012;
    R(3) = R(28) + 2024;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBCL_BSS_9F58);
    R(9) = gm_u32(R(5) + 8);
    NV_R(29, EBCL_RO_3C38);
    R(8) = gm_u32(R(28) + 2012);
    NV_R(24, R(28) + 2288);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2024);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 272, R(11));
    gm_set_u32(sp + 276, R(10));
    gm_set_u32(sp + 280, R(9));
    gm_set_u32(sp + 284, R(8));
    gm_set_u32(sp + 288, R(7));
    gm_set_u32(sp + 292, R(6));
    gm_set_u32(sp + 296, R(5));
    gm_set_u32(sp + 300, R(4));
    gm_set_u32(sp + 304, R(0));
    BL(0x80B22A58u, hle_fn_4_67A0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B22A68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 296));
    R(12) = gm_u32(sp + 300);
    R(11) = gm_u32(sp + 304);
    NV_R(30, EBCL_DATA_75D4);
    R(10) = gm_u32(sp + 284);
    NV_R(31, 0x80B20000u);
    R(9) = gm_u32(sp + 288);
    R(4) = R(31) + 12576;
    R(8) = gm_u32(sp + 292);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 272);
    R(6) = gm_u32(sp + 276);
    R(0) = gm_u32(sp + 280);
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
    BL(0x80B22AD4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2036;
    R(4) = R(28) + 2048;
    R(3) = R(28) + 2060;
    R(11) = gm_u32(R(28) + 2036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2328);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2060);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 236, R(11));
    gm_set_u32(sp + 240, R(10));
    gm_set_u32(sp + 244, R(9));
    gm_set_u32(sp + 248, R(8));
    gm_set_u32(sp + 252, R(7));
    gm_set_u32(sp + 256, R(6));
    gm_set_u32(sp + 260, R(5));
    gm_set_u32(sp + 264, R(4));
    gm_set_u32(sp + 268, R(0));
    BL(0x80B22B30u, hle_fn_4_6790);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B22B40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 260));
    R(12) = gm_u32(sp + 264);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 268);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 248);
    R(9) = gm_u32(sp + 252);
    R(8) = gm_u32(sp + 256);
    R(7) = gm_u32(sp + 236);
    R(6) = gm_u32(sp + 240);
    R(0) = gm_u32(sp + 244);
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
    BL(0x80B22BA0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2072;
    R(4) = R(28) + 2084;
    R(3) = R(28) + 2096;
    R(11) = gm_u32(R(28) + 2072);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2372);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2084);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2096);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 200, R(11));
    gm_set_u32(sp + 204, R(10));
    gm_set_u32(sp + 208, R(9));
    gm_set_u32(sp + 212, R(8));
    gm_set_u32(sp + 216, R(7));
    gm_set_u32(sp + 220, R(6));
    gm_set_u32(sp + 224, R(5));
    gm_set_u32(sp + 228, R(4));
    gm_set_u32(sp + 232, R(0));
    BL(0x80B22BFCu, hle_fn_4_6780);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B22C0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(24, gm_u32(sp + 224));
    R(12) = gm_u32(sp + 228);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 232);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 212);
    R(9) = gm_u32(sp + 216);
    R(8) = gm_u32(sp + 220);
    R(7) = gm_u32(sp + 200);
    R(6) = gm_u32(sp + 204);
    R(0) = gm_u32(sp + 208);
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
    BL(0x80B22C6Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2108;
    R(4) = R(28) + 2120;
    R(3) = R(28) + 2132;
    R(11) = gm_u32(R(28) + 2108);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2420);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2132);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 164, R(11));
    gm_set_u32(sp + 168, R(10));
    gm_set_u32(sp + 172, R(9));
    gm_set_u32(sp + 176, R(8));
    gm_set_u32(sp + 180, R(7));
    gm_set_u32(sp + 184, R(6));
    gm_set_u32(sp + 188, R(5));
    gm_set_u32(sp + 192, R(4));
    gm_set_u32(sp + 196, R(0));
    BL(0x80B22CC8u, hle_fn_4_6770);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x80B22CD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(24, gm_u32(sp + 188));
    R(12) = gm_u32(sp + 192);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 196);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 176);
    R(9) = gm_u32(sp + 180);
    R(8) = gm_u32(sp + 184);
    R(7) = gm_u32(sp + 164);
    R(6) = gm_u32(sp + 168);
    R(0) = gm_u32(sp + 172);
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
    BL(0x80B22D38u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2144;
    R(4) = R(28) + 2156;
    R(3) = R(28) + 2168;
    R(11) = gm_u32(R(28) + 2144);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2456);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2156);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2168);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 128, R(11));
    gm_set_u32(sp + 132, R(10));
    gm_set_u32(sp + 136, R(9));
    gm_set_u32(sp + 140, R(8));
    gm_set_u32(sp + 144, R(7));
    gm_set_u32(sp + 148, R(6));
    gm_set_u32(sp + 152, R(5));
    gm_set_u32(sp + 156, R(4));
    gm_set_u32(sp + 160, R(0));
    BL(0x80B22D94u, hle_fn_4_6760);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 268;
    BL(0x80B22DA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(24, gm_u32(sp + 152));
    R(12) = gm_u32(sp + 156);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 160);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 140);
    R(9) = gm_u32(sp + 144);
    R(8) = gm_u32(sp + 148);
    R(7) = gm_u32(sp + 128);
    R(6) = gm_u32(sp + 132);
    R(0) = gm_u32(sp + 136);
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
    BL(0x80B22E04u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2180;
    R(4) = R(28) + 2192;
    R(3) = R(28) + 2204;
    R(11) = gm_u32(R(28) + 2180);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2496);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2192);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2204);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 92, R(11));
    gm_set_u32(sp + 96, R(10));
    gm_set_u32(sp + 100, R(9));
    gm_set_u32(sp + 104, R(8));
    gm_set_u32(sp + 108, R(7));
    gm_set_u32(sp + 112, R(6));
    gm_set_u32(sp + 116, R(5));
    gm_set_u32(sp + 120, R(4));
    gm_set_u32(sp + 124, R(0));
    BL(0x80B22E60u, hle_fn_4_6750);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 332;
    BL(0x80B22E70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 332;
    NV_R(24, gm_u32(sp + 116));
    R(12) = gm_u32(sp + 120);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 124);
    R(5) = R(27) + 320;
    R(10) = gm_u32(sp + 104);
    R(9) = gm_u32(sp + 108);
    R(8) = gm_u32(sp + 112);
    R(7) = gm_u32(sp + 92);
    R(6) = gm_u32(sp + 96);
    R(0) = gm_u32(sp + 100);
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
    BL(0x80B22ED0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2216;
    R(4) = R(28) + 2228;
    R(3) = R(28) + 2240;
    R(11) = gm_u32(R(28) + 2216);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2536);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2228);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2240);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 56, R(11));
    gm_set_u32(sp + 60, R(10));
    gm_set_u32(sp + 64, R(9));
    gm_set_u32(sp + 68, R(8));
    gm_set_u32(sp + 72, R(7));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(5));
    gm_set_u32(sp + 84, R(4));
    gm_set_u32(sp + 88, R(0));
    BL(0x80B22F2Cu, hle_fn_4_6740);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 396;
    BL(0x80B22F3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 396;
    NV_R(25, gm_u32(sp + 80));
    R(12) = gm_u32(sp + 84);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 88);
    R(5) = R(27) + 384;
    R(10) = gm_u32(sp + 68);
    R(9) = gm_u32(sp + 72);
    R(8) = gm_u32(sp + 76);
    R(7) = gm_u32(sp + 56);
    R(6) = gm_u32(sp + 60);
    R(0) = gm_u32(sp + 64);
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
    BL(0x80B22F9Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2252;
    R(4) = R(28) + 2264;
    R(3) = R(28) + 2276;
    R(11) = gm_u32(R(28) + 2252);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2580);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2264);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2276);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 20, R(11));
    gm_set_u32(sp + 24, R(10));
    gm_set_u32(sp + 28, R(9));
    gm_set_u32(sp + 32, R(8));
    gm_set_u32(sp + 36, R(7));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(5));
    gm_set_u32(sp + 48, R(4));
    gm_set_u32(sp + 52, R(0));
    BL(0x80B22FF8u, hle_fn_4_6730);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 460;
    BL(0x80B23008u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 460;
    NV_R(26, gm_u32(sp + 44));
    R(12) = gm_u32(sp + 48);
    R(4) = R(31) + 12576;
    R(11) = gm_u32(sp + 52);
    R(5) = R(27) + 448;
    R(10) = gm_u32(sp + 32);
    R(9) = gm_u32(sp + 36);
    R(8) = gm_u32(sp + 40);
    R(7) = gm_u32(sp + 20);
    R(6) = gm_u32(sp + 24);
    R(0) = gm_u32(sp + 28);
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
    BL(0x80B23068u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 512);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(29) + 92);
        R(3) = R(28) + 12;
        LFS(1, R(29) + 96);
        R(0) = 1;
        LFS(0, R(29) + 32);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(3) + 28, 2);
        STFS(R(3) + 32, 1);
        STFS(R(3) + 36, 0);
        gm_set_u8(R(27) + 512, (uint8_t)R(0));
    }
    R(11) = sp + 352;
}

/* 0x80B23180: not read further (by use): no calls */
static void ebcl_23180(GM_CTX) {
    R(3) = EBCL_BSS_C9BC;
}

/* 0x80B23190: not read further (by use): no calls */
static void ebcl_23190(GM_CTX) {
    R(3) = EBCL_BSS_CB7C;
}

/* 0x80B231A0: not read further (by use): no calls */
static void ebcl_231a0(GM_CTX) {
    R(3) = EBCL_BSS_CB3C;
}

/* 0x80B231B0: not read further (by use): no calls */
static void ebcl_231b0(GM_CTX) {
    R(3) = D_80358204;
}

/* 0x80B231C0: not read further (by use): no calls */
static void ebcl_231c0(GM_CTX) {
    R(3) = D_80358184;
}

/* 0x80B231D0: not read further (by use): no calls */
static void ebcl_231d0(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B231E0: not read further (by use): no calls */
static void ebcl_231e0(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B231F0: not read further (by use): no calls */
static void ebcl_231f0(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B234E0: the profile's build (EN_BOSS_CASTLE_LEMMY): new daEnBossCastleLemmy_c, its constructor inlined (the vtable 0x80B776F8) */
static void en_build(GM_CTX) {
    I2_FN(0x80B234E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 4408;
    BL(0x80B234FCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B2350Cu, hle_fn_800A88A0);
        R(3) = EN_DATA_2D40;
        gm_set_u32(R(29) + 96, R(3));
        NV_R(30, 0);
        NV_R(27, R(29) + 3780);
        gm_set_u32(R(29) + 3700, R(30));
        R(4) = EN_DATA_33B0;
        R(3) = R(27);
        gm_set_u32(R(29) + 3772, R(4));
        gm_set_u32(R(29) + 3776, R(29));
        BL(0x80B2353Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(28, R(29) + 4104);
        gm_set_u32(R(27) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(4) = EN_VTABLE;
        R(3) = R(28);
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80B23578u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80B235B0: not read further (by use): calls __dl__FPv */
static void en_235b0(GM_CTX) {
    I2_FN(0x80B235B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B235D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B235F0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void en_235f0(GM_CTX) {
    I2_FN(0x80B235F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xEC4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B23638u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B2364Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x80B23658u, hle_fn_800A8B10);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B23668u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B23690: not read further (by use): calls fn_4_37D00; fields + 96, + 172, + 176, + 180, + 288, + 3704, + 3708, + 3728 */
static void en_23690(GM_CTX) {
    I2_FN(0x80B23690u);
    NV_R(31, EN_RO_3CE8);
    NV_R(29, R(3));
    BL(0x80B236B8u, hle_fn_4_37D00);
    R(3) = 0x80B70000u;
    LFS(2, R(31) + 8);
    LFS(7, F_16);
    R(3) = R(29);
    LFS(0, R(31) + 4);
    LFS(5, R(31) + 0);
    FS(4, F(0) * F(7));
    LFS(1, R(31) + 12);
    LFS(3, R(29) + 3708);
    FS(6, F(5) * F(7));
    LFS(0, R(31) + 16);
    FS(1, F(1) * F(7));
    FS(3, F(3) - F(4));
    LFS(5, R(29) + 3704);
    FS(0, F(0) * F(7));
    STFS(R(29) + 3724, 2);
    FS(2, F(5) + F(6));
    FS(1, F(5) + F(1));
    FS(0, F(3) - F(0));
    STFS(R(29) + 3720, 3);
    STFS(R(29) + 3716, 2);
    STFS(R(29) + AC_POS_X, 1);
    STFS(R(29) + 3728, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B23740u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(29) + 3728);
        R(3) = R(30);
        LFS(0, R(29) + AC_POS_X);
        FS(1, F(2) + F(1));
        STFS(R(29) + AC_POS_Y, 1);
        STFS(R(30) + 172, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(30) + 176, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(30) + 180, 0);
        R(12) = gm_u32(R(30) + 96);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B23778u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(29) + AC_POS_Y);
        LFS(2, R(29) + 3728);
        FS(0, F(0) + F(1));
        STFS(R(29) + AC_POS_Y, 0);
        STFS(R(30) + 1732, 2);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B237A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    R(5) = EN_DATA_7650;
    LFS(0, R(31) + 8);
    LFS(2, R(5) + 68);
    R(4) = R(0) & 0xFFFFFFF7u;
    LFS(1, R(5) + 64);
    R(0) = 0;
    STFS(R(29) + 356, 1);
    R(3) = 1;
    STFS(R(29) + 360, 2);
    LFS(2, R(5) + 76);
    LFS(1, R(5) + 72);
    STFS(R(29) + 364, 1);
    STFS(R(29) + 368, 2);
    gm_set_u32(R(29) + AC_PROPERTIES, R(4));
    gm_set_u8(R(29) + 4088, (uint8_t)R(0));
    gm_set_u32(R(29) + 4092, R(0));
    st16(base, (R(29) + 4100), R(0));
    gm_set_u8(R(29) + 4400, (uint8_t)R(0));
    STFS(R(29) + 4096, 0);
}

/* 0x80B23810: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 3716, + 3720, + 3724 */
static void en_23810(GM_CTX) {
    I2_FN(0x80B23810u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 24;
    R(7) = 0;
    NV_R(31, 0x80B70000u);
    LFS(2, F_16);
    NV_R(30, EN_RO_3CE8);
    LFS(0, R(30) + 4);
    NV_R(29, sp + 36);
    FS(1, F(0) * F(2));
    LFS(3, R(30) + 20);
    LFS(0, R(30) + 24);
    FS(5, F(3) * F(2));
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    FS(3, F(0) * F(2));
    LFS(4, R(30) + 8);
    STFS(sp + 32, 4);
    NV_R(28, R(3));
    F(2) = frsp(F(1));
    STFS(sp + 24, 5);
    STFS(sp + 28, 1);
    STFS(sp + 36, 3);
    STFS(sp + 40, 1);
    STFS(sp + 44, 4);
    LFS(0, R(3) + 3716);
    FS(1, F(5) + F(0));
    FS(0, F(3) + F(0));
    STFS(sp + 24, 1);
    LFS(1, R(3) + 3720);
    FS(2, F(2) + F(1));
    STFS(sp + 28, 2);
    LFS(1, R(3) + 3724);
    R(3) = 31;
    FS(1, F(4) + F(1));
    STFS(sp + 36, 0);
    STFS(sp + 32, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    BL(0x80B238CCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(28) + 4080, R(3));
    R(5) = R(29);
    R(3) = 31;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B238E8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    LFS(1, R(30) + 4);
    R(5) = sp + 8;
    LFS(0, R(31) + 20208);
    R(4) = 0;
    gm_set_u32(R(28) + 4084, R(3));
    R(3) = 32;
    FS(0, F(1) * F(0));
    LFS(2, R(30) + 8);
    STFS(sp + 8, 2);
    R(6) = 0;
    R(7) = 0;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 16, 2);
    STFS(sp + 12, 0);
    F(1) = frsp(F(0));
    LFS(0, R(28) + 3716);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 0);
    LFS(0, R(28) + 3720);
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    LFS(0, R(28) + 3724);
    FS(0, F(2) + F(0));
    STFS(sp + 16, 0);
    BL(0x80B2394Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80B23970: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void en_23970(GM_CTX) {
    I2_FN(0x80B23970u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B2398Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B2399Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B239A8u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EN_DATA_7650;
    LFS(1, sp + 8);
    LFS(2, R(3) + 68);
    LFS(0, R(3) + 64);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 76);
    LFS(0, R(3) + 72);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B23A10: not read further (by use): calls fn_4_388C0 */
static void en_23a10(GM_CTX) {
    I2_FN(0x80B23A10u);
    NV_R(31, R(3));
    BL(0x80B23A28u, hle_fn_4_388C0);
    R(3) = EN_DATA_7650;
    LFS(1, R(3) + 68);
    LFS(0, R(3) + 64);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
    LFS(1, R(3) + 76);
    LFS(0, R(3) + 72);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B23A70: not read further (by use): calls fn_4_38910 */
static void en_23a70(GM_CTX) {
    I2_FN(0x80B23A70u);
    NV_R(31, R(3));
    BL(0x80B23A88u, hle_fn_4_38910);
    R(3) = EN_DATA_7650;
    LFS(1, R(3) + 84);
    LFS(0, R(3) + 80);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
    LFS(1, R(3) + 92);
    LFS(0, R(3) + 88);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B23AD0: daEnBossCastleLemmy_c::execute (vtable 0x80B776F8 + 0x20) */
static void en_execute(GM_CTX) {
    hle_fn_4_38140(ctx, base); return;
}

/* 0x80B23AE0: daEnBossCastleLemmy_c::deleteReady (vtable 0x80B776F8 + 0x38) */
static void en_deleteReady(GM_CTX) {
    hle_fn_4_38170(ctx, base); return;
}

/* 0x80B23AF0: daEnBossCastleLemmy_c::doDelete (vtable 0x80B776F8 + 0x14) */
static void en_doDelete(GM_CTX) {
    hle_fn_4_38180(ctx, base); return;
}

/* 0x80B23B00: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 1892, + 1908, + 1912, + 1916 */
static void en_23b00(GM_CTX) {
    I2_FN(0x80B23B00u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(5) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + 1916);
    LFS(1, R(3) + 1912);
    LFS(2, R(3) + 1908);
    R(3) = 267;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B23B40u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B23B70: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 180, + 3728 */
static void en_23b70(GM_CTX) {
    I2_FN(0x80B23B70u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(0) = R(4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EN_RO_3D08;
    R(4) = R(3);
    R(5) = gm_u32(R(5) + R(0));
    R(6) = sp + 8;
    LFS(0, R(3) + AC_POS_X);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, R(3) + 3728);
    STFS(sp + 12, 0);
    LFS(0, R(3) + AC_POS_Z);
    R(3) = 252;
    STFS(sp + 16, 0);
    BL(0x80B23BC4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B23BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 12);
        LFS(0, sp + 8);
        FS(1, F(2) + F(1));
        STFS(sp + 12, 1);
        STFS(R(31) + 172, 0);
        LFS(0, sp + 12);
        STFS(R(31) + 176, 0);
        LFS(0, sp + 16);
        STFS(R(31) + 180, 0);
        R(3) = gm_u32(R(31) + 0);
    }
}

/* 0x80B23C30: not read further (by use): no calls; fields + 3700 */
static void en_23c30(GM_CTX) {
    R(3) = gm_u32(R(3) + 3700);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x80B23C48: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_23c48(GM_CTX) {
    return;
}

/* 0x80B23C50: not read further (by use): no calls; fields + 1528 */
static void en_23c50(GM_CTX) {
    I2_FN(0x80B23C50u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_7650;
        R(3) = (int16_t)ld16(base, (R(3) + 2));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_7650;
        R(3) = (int16_t)ld16(base, (R(3) + 4));
        return;
    }
    R(3) = EN_DATA_7650;
    R(3) = (int16_t)ld16(base, (R(3) + 6));
}

/* 0x80B23CE0: not read further (by use): no calls; fields + 1528 */
static void en_23ce0(GM_CTX) {
    I2_FN(0x80B23CE0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_7650;
        R(0) = (int16_t)ld16(base, (R(3) + 8));
        gm_set_u32(R(31) + 1944, R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_7650;
        R(0) = (int16_t)ld16(base, (R(3) + 10));
        gm_set_u32(R(31) + 1944, R(0));
        return;
    }
    R(3) = EN_DATA_7650;
    R(0) = (int16_t)ld16(base, (R(3) + 12));
    gm_set_u32(R(31) + 1944, R(0));
}

/* 0x80B23D80: not read further (by use): no calls */
static void en_23d80(GM_CTX) {
    R(3) = EN_DATA_7650;
    LFS(1, R(3) + 24);
}

/* 0x80B23D90: not read further (by use): no calls */
static void en_23d90(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_7650;
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 28));
    R(3) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(3) + 15632); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x80B23DD0: not read further (by use): calls fn_800A9F70, search__7fBase_cF6ActorsP7fBase_c */
static void en_23dd0(GM_CTX) {
    I2_FN(0x80B23DD0u);
    BL(0x80B23DECu, hle_fn_800A9F70);
    R(3) = 267;
    R(4) = 0;
    BL(0x80B23DF8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(29, R(3));
    NV_R(30, 0x809A0000u);
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B23E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) - 23516;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B23E30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(31) - 23580;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B23E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = R(29);
        R(3) = 267;
        BL(0x80B23E5Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(29, R(3));
    }
}

/* 0x80B23E90: not read further (by use): no calls; fields + 490, + 916, + 1524, + 1940 */
static void en_23e90(GM_CTX) {
    I2_FN(0x80B23E90u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(3) + 4400);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_DEMOWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 490);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_SHELLOUT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80B23F90: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_2_711A0; fields + 96, + 176 */
static void en_23f90(GM_CTX) {
    I2_FN(0x80B23F90u);
    NV_R(31, R(3));
    BL(0x80B23FA8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B23FB0u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B23FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B23FD0u, hle_fn_2_711A0);
        LFS(0, R(31) + AC_POS_Y);
        R(3) = EN_DATA_7650;
        LFS(2, R(3) + 36);
        FS(1, F(1) - F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            STFS(R(31) + AC_POS_Y, 1);
            gm_set_u8(R(31) + 4400, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(31) + 4400, (uint8_t)R(0));
        }
    }
}

/* 0x80B24020: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96 (by use) */
static void en_setAnim_4020(GM_CTX) {
    I2_FN(0x80B24020u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_76B0;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B24044u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2405Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x80B24070u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_3D1C);
    BL(0x80B24080u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(31) + 4088, (uint8_t)R(0));
    R(4) = EN_DATA_7650;
    R(3) = R(31);
    LFS(0, R(4) + 40);
    STFS(R(31) + AC_SPEED_Y, 0);
    LFS(0, R(4) + 44);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1660);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B240B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1372);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B240CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B240E0: not read further (by use): no calls */
static void en_240e0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1137;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B24100: not read further (by use): no calls */
static void en_24100(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1344;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B24120: not read further (by use): no calls */
static void en_24120(GM_CTX) {
    GM_FN(0x80B24120u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(6) = 0x80B70000u;
    R(3) = 0x80B70000u;
    R(7) = (int16_t)ld16(base, (R(4) + 0));
    gm_set_u32(sp + 8, R(0));
    R(5) = R(5) - R(7);
    { uint32_t ea_ = (R(6) + 15632); FU(3) = ld64(base, ea_); }
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(5));
    LFS(0, R(3) + 15600);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    FS(2, F(2) - F(3));
    gm_set_u32(sp + 20, R(5));
    FS(2, F(2) * F(1));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(3));
    FU(2) = fctiw_bits(F(2), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = gm_u32(sp + 28);
    R(0) = R(7) + R(0);
    st16(base, (R(4) + 0), R(0));
    if (CR_BIT(ctx, 1)) {
        gm_set_u32(sp + 12, R(5));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(3));
    } else {
        gm_set_u32(sp + 20, R(5));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FU(1) = FU(0) ^ 0x8000000000000000ull;
    }
    R(3) = 0x80B70000u;
    LFS(0, F_1_3D1C);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80B241D0: not read further (by use): no calls; fields + 96, + 172, + 176, + 4104 */
static void en_241d0(GM_CTX) {
    I2_FN(0x80B241D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_3CE8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24200u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(3) = R(30) + 4104;
    LFS(0, R(31) + 56);
    R(4) = EN_DATA_76B8;
    STFS(sp + 8, 2);
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    R(8) = 0;
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(30) + 4104);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(sp + 20, 1);
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24280u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 52);
    R(3) = R(30) + 4104;
    STFS(sp + 24, 1);
    R(4) = sp + 20;
    R(5) = 0;
    R(6) = 3;
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(30) + 4104);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B242BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 4104);
    R(3) = R(30) + 4104;
    LFS(1, R(31) + 60);
    R(4) = 3;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B242D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B242F0: daEnBossCastleLemmy_c::initializeState_FillAir (its StateID's, sinit) */
static void en_initializeState_FillAir(GM_CTX) {
    I2_FN(0x80B242F0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_76CC;
    NV_R(30, EN_RO_3CE8);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B24324u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(29) + 1604;
    BL(0x80B24330u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B24348u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 16);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B24358u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 52);
    R(3) = R(29) + 1604;
    BL(0x80B24364u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80997AD8;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B24398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(0, R(30) + 8);
    R(0) = 30;
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    st16(base, (R(29) + 1280), R(0));
}

/* 0x80B243D0: daEnBossCastleLemmy_c::finalizeState_FillAir (its StateID's, sinit) */
static void en_finalizeState_FillAir(GM_CTX) {
    return;
}

/* 0x80B243E0: daEnBossCastleLemmy_c::executeState_FillAir (its StateID's, sinit) */
static void en_executeState_FillAir(GM_CTX) {
    I2_FN(0x80B243E0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2440Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B24414u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B2441Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B24424u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3CF0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2444Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(30) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80B70000u;
            LFS(0, F_1_3D1C);
            STFS(R(3) + 2212, 0);
        }
        R(4) = 0x80B70000u;
        LFS(1, R(3) + 2208);
        LFS(0, F_1_3D1C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x80B2448Cu, hle_fn_4_7780);
        } else {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B244A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 2205);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x80B244BCu, hle_fn_2_B4DB0);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EN_BSS_CCC4;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B244D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80B244F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 172, + 3716 (by use) */
static void en_setAnim_44f0(GM_CTX) {
    I2_FN(0x80B244F0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_76E0;
    NV_R(31, EN_RO_3CE8);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B24520u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B24538u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 48);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B24548u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 52);
    R(3) = R(30) + 1604;
    BL(0x80B24554u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + 3716);
    R(3) = 1;
    LFS(0, R(30) + AC_POS_X);
    R(0) = 0;
    LFS(2, R(31) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u8(R(30) + 4088, (uint8_t)R(3));
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    gm_set_u32(R(30) + 4092, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(0);
    }
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B245A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 64);
        STFS(R(30) + AC_SPEED_Y, 0);
        R(4) = D_80997B58;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B245CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B245F0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_245f0(GM_CTX) {
    return;
}

/* 0x80B24600: not read further (by use): calls checkWall__5dBc_cFPf, isAnimationDone__Q23m3d6fanm_cFv, fn_2_70E80; fields + 96, + 1540, + 4088 */
static void en_24600(GM_CTX) {
    I2_FN(0x80B24600u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2462Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B2464Cu, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3CF0);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B24668u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 4088);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1656);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24690u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B246A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x80B246B4u, hle_fn_2_70E80);
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80997B98;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B246D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B246E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 2228);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80B246F4u, hle_fn_2_70E80);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_CHASE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B24710u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B24730: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_2_71120; fields + 96, + 172, + 840, + 3716, + 4092 (by use) */
static void en_setAnim_4730(GM_CTX) {
    I2_FN(0x80B24730u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_76E0;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B24768u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B24780u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(28) + 1540;
    LFS(1, F_3);
    R(4) = R(28) + 1604;
    BL(0x80B24794u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(28) + 1604;
    LFS(1, F_1_3D1C);
    BL(0x80B247A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B247B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80997B58;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B247DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(28) + 4092);
        R(0) = R(3) + 1;
        gm_set_u32(R(28) + 4092, R(0));
    }
    R(0) = 1;
    R(3) = 0x80B70000u;
    gm_set_u8(R(28) + 4088, (uint8_t)R(0));
    R(4) = EN_DATA_7650;
    LFS(1, F_16);
    LFS(0, R(4) + 16);
    NV_R(31, 0x43300000u);
    R(0) = (int16_t)ld16(base, (R(4) + 20));
    NV_R(30, 0x80B70000u);
    FS(2, F(1) * F(0));
    LFS(0, R(28) + 3716);
    R(0) = R(0) ^ 0x80000000u;
    R(4) = gm_u8(R(28) + 840);
    gm_set_u32(sp + 28, R(0));
    R(3) = sp + 16;
    FS(1, F(0) + F(2));
    gm_set_u32(sp + 24, R(31));
    FS(0, F(0) - F(2));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    STFS(sp + 16, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    STFS(sp + 20, 0);
    LFS(2, R(28) + AC_POS_X);
    LFS(3, R(3) + R(0));
    { uint32_t ea_ = (R(30) + 15632); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(2, F(3) - F(2));
    FS(0, F(0) - F(1));
    FS(31, F(2) / F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80B2486Cu, hle_fn_2_71120);
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = (R(30) + 15632); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(31));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(31) / F(0));
        STFS(R(28) + 4096, 0);
    }
}

/* 0x80B248C0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_248c0(GM_CTX) {
    return;
}

/* 0x80B248D0: probably an animation bound (bind / bindAnim); calls fn_4_39320, fn_4_39290, isAnimationDone__Q23m3d6fanm_cFv, en_24120, fn_2_70E80, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 96, + 1540, + 4088, + 4092, + 4096, + 4100 (by use) */
static void en_setAnim_48d0(GM_CTX) {
    I2_FN(0x80B248D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_3CE8);
    NV_R(29, R(3));
    BL(0x80B248F8u, hle_fn_4_39320);
    R(3) = R(29);
    BL(0x80B24900u, hle_fn_4_39290);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24914u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 4088);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 8);
        STFS(R(29) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(29) + 4096);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1604;
    BL(0x80B24950u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 4088);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1656);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24978u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            st16(base, (R(29) + 4100), R(0));
            R(3) = R(29);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24994u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = D_80997B98;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B249B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                st16(base, (R(30) + 2216), R(0));
            }
        }
    }
    R(5) = (int16_t)ld16(base, (R(29) + 4100));
    R(4) = EN_DATA_7650;
    R(3) = R(29);
    LFS(1, R(4) + 48);
    R(4) = R(29) + AC_ANGLE_Y;
    BL(0x80B249DCu, hle_fn_4_76D0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B249F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 2228);
        if (CMPS(R(0), 0) != 0) {
            BL(0x80B24A08u, hle_fn_2_70E80);
            R(3) = R(29) + 1536;
            R(4) = EN_DATA_76E0;
            BL(0x80B24A18u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 8;
            R(6) = 1;
            BL(0x80B24A30u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 48);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B24A40u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 52);
            R(3) = R(29) + 1604;
            BL(0x80B24A4Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(0) = 1;
            gm_set_u8(R(29) + 4088, (uint8_t)R(0));
            R(3) = R(29);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80997B58;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(29) + 4092);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 4092, R(0));
        }
        R(4) = gm_u32(R(29) + 4092);
        R(3) = EN_DATA_7650;
        R(0) = (int16_t)ld16(base, (R(3) + 20));
        if (CMPU(R(4), R(0)) >= 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_CHASE_LST;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B24AE0: daEnBossCastleLemmy_c::initializeState_Chase_Lst (its StateID's, sinit) */
static void en_initializeState_Chase_Lst(GM_CTX) {
    R(4) = gm_u8(R(3) + 840);
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
    R(0) = R(4) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x80B24B00: daEnBossCastleLemmy_c::finalizeState_Chase_Lst (its StateID's, sinit) */
static void en_finalizeState_Chase_Lst(GM_CTX) {
    return;
}

/* 0x80B24B10: daEnBossCastleLemmy_c::executeState_Chase_Lst (its StateID's, sinit) */
static void en_executeState_Chase_Lst(GM_CTX) {
    I2_FN(0x80B24B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_3CE8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B24B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 4088);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 8);
        STFS(R(29) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(29) + 4096);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80B24B84u, hle_fn_4_38810);
    R(3) = R(29) + 1604;
    BL(0x80B24B8Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 4088);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1656);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1312);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(29) + 840);
            R(4) = D_8042C1A0;
            R(0) = gm_u8(R(4) + R(0));
            R(0) = (int8_t)R(0);
            R(0) = ((int32_t)R(0) * (int32_t)R(3));
            R(3) = R(29);
            st16(base, (R(29) + 4100), R(0));
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = D_80997B98;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B24C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                st16(base, (R(30) + 2216), R(0));
            }
        }
    }
    R(5) = (int16_t)ld16(base, (R(29) + 4100));
    R(4) = EN_DATA_7650;
    R(3) = R(29);
    LFS(1, R(4) + 48);
    R(4) = R(29) + AC_ANGLE_Y;
    BL(0x80B24C40u, hle_fn_4_76D0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24C54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 2228);
        if (CMPS(R(0), 0) != 0) {
            BL(0x80B24C6Cu, hle_fn_2_70E80);
            R(3) = R(29) + 1536;
            R(4) = EN_DATA_76E0;
            BL(0x80B24C7Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 8;
            R(6) = 1;
            BL(0x80B24C94u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 48);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B24CA4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 52);
            R(3) = R(29) + 1604;
            BL(0x80B24CB0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(0) = 1;
            gm_set_u8(R(29) + 4088, (uint8_t)R(0));
            R(3) = R(29);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = EN_SID_CHASE_ED;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24CD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B24CF0: not read further (by use): calls fn_800AA2A0; fields + 232, + 1280 */
static void en_24cf0(GM_CTX) {
    I2_FN(0x80B24CF0u);
    gptr sp = gm_frame_sp;
    R(5) = 80;
    R(4) = EN_DATA_2C10;
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(4) + 22));
    if (CMPS(R(0), 0) > 0) {
        R(5) = R(0);
    }
    LFS(0, R(3) + 232);
    R(4) = R(5) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    R(4) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    NV_R(31, 0x80B70000u);
    { uint32_t ea_ = (R(4) + 15632); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    F(3) = frsp(F(0));
    LFS(0, R(31) + 15600);
    FS(1, F(1) - F(2));
    STFS(R(3) + 244, 0);
    FS(0, F(3) / F(1));
    STFS(R(3) + 284, 0);
    R(3) = R(30);
    BL(0x80B24D6Cu, hle_fn_800AA2A0);
    LFS(0, R(31) + 15600);
    R(4) = 0x80B70000u;
    gm_set_u32(R(30) + 1892, R(3));
    R(0) = 1;
    STFS(R(30) + AC_ACCEL_F, 0);
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = ld16(base, (EN_DATA_7650));
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B24DB0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_24db0(GM_CTX) {
    return;
}

/* 0x80B24DC0: probably an animation bound (bind / bindAnim); calls checkWall__5dBc_cFPf, en_24120, isAnimationDone__Q23m3d6fanm_cFv, fn_4_38810, fn_2_70E80, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 96, + 864, + 1540, + 4088, + 4096, + 4100 (by use) */
static void en_setAnim_4dc0(GM_CTX) {
    I2_FN(0x80B24DC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_3CE8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B24DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 4088);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 8);
        STFS(R(29) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(29) + 4096);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80B24E38u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 8);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(5) = (int16_t)ld16(base, (R(29) + 4100));
    R(4) = EN_DATA_7650;
    R(3) = R(29);
    LFS(1, R(4) + 48);
    R(4) = R(29) + AC_ANGLE_Y;
    BL(0x80B24E64u, hle_fn_4_76D0);
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(29) + 1604;
            BL(0x80B24F7Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 1200);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B24F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EN_BSS_CC84;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B24FB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u8(R(29) + 4400, (uint8_t)R(0));
            }
            return;
        }
        return;
    }
    R(3) = R(29) + 1604;
    BL(0x80B24E84u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 4088);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1656);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B24EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(29);
    BL(0x80B24EB4u, hle_fn_4_38810);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(R(3) + 2228);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1664);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B24EFCu, hle_fn_2_70E80);
    R(3) = R(29) + 1536;
    R(4) = EN_DATA_76E8;
    BL(0x80B24F0Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B24F24u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 48);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B24F34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 52);
    R(3) = R(29) + 1604;
    BL(0x80B24F40u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80997BD8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B24F5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 864);
    LFS(0, R(31) + 8);
    R(0) = R(3) + 1;
    STFS(R(29) + AC_SPEED_X, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B24FE0: not read further (by use): no calls */
static void en_24fe0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1138;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B25000: a tail call to fn_4_3A9B0 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_25000(GM_CTX) {
    hle_fn_4_3A9B0(ctx, base); return;
}

/* 0x80B25010: a tail call to fn_4_3AA00 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_25010(GM_CTX) {
    hle_fn_4_3AA00(ctx, base); return;
}

/* 0x80B25020: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, HandleYSpeed, doSpriteMovement, fn_800AA4F0, checkFootEnm__5dBc_cFv, setUpdateRate__Q23m3d6banm_cFf ..; fields + 96, + 236, + 864, + 1528, + 1540, + 1752, + 1940 */
static void en_25020(GM_CTX) {
    I2_FN(0x80B25020u);
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    NV_R(30, EN_RO_3CE8);
    LFS(1, R(30) + 68);
    BL(0x80B2504Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1640);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B25068u; ppc_call_indirect(ctx, base, ctx->ctr); }
        STFS(R(31) + AC_SPEED_Y, 1);
    }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1752);
    R(3) = R(31) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25094u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2509Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B250A4u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_3 = 0;
    int skip_4 = 0;
    int skip_5 = 0;
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            if (CMPS(R(0), 3) == 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                if (CMPS(R(0), 4) == 0) {
                    skip_5 = 1;
                }
                if (!skip_5) {
                    skip_6 = 1;
                }
            }
        }
    }
    if (!skip_6) {
        if (!skip_5) {
            if (!skip_4) {
                if (!skip_3) {
                    R(0) = gm_u32(R(31) + 1940);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1284);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B250ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(31) + 1604;
                        BL(0x80B250F4u, hle_querySomething__Q23m3d6fanm_cFv);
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
                        { ctx->lr = 0x80B25128u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(31) + 1604;
                        BL(0x80B25130u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(31) + 1940);
                            R(0) = R(0) & 0xFFFFFFFDu;
                            gm_set_u32(R(31) + 1940, R(0));
                        }
                    }
                    R(0) = gm_u32(R(31) + 1940);
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = R(31);
                        BL(0x80B25158u, hle_fn_800AA4F0);
                        R(0) = 2;
                        gm_set_u32(R(31) + 864, R(0));
                    }
                    R(3) = R(31) + 492;
                    BL(0x80B25168u, hle_checkFootEnm__5dBc_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        LFS(1, R(31) + AC_SPEED_Y);
                        LFS(0, R(30) + 8);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            skip_6 = 1;
                        }
                        if (!skip_6) {
                            STFS(R(31) + AC_SPEED_Y, 0);
                            skip_6 = 1;
                        }
                    }
                }
                if (!skip_6) {
                    LFS(1, R(30) + 72);
                    R(3) = R(31) + 1604;
                    BL(0x80B25194u, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(30) + 8);
                        R(3) = R(31) + 1604;
                        BL(0x80B251A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1624);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B251BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(30) + 8);
                        R(3) = R(3) + 1412;
                        BL(0x80B251C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = gm_u32(R(31) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(31) + 864, R(0));
                    }
                    R(3) = R(31) + 492;
                    BL(0x80B251DCu, hle_checkFootEnm__5dBc_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        LFS(1, R(31) + AC_SPEED_Y);
                        LFS(0, R(30) + 8);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            skip_6 = 1;
                        }
                        if (!skip_6) {
                            STFS(R(31) + AC_SPEED_Y, 0);
                            skip_6 = 1;
                        }
                    }
                }
            }
            if (!skip_6) {
                R(3) = R(31) + 492;
                BL(0x80B25204u, hle_checkFootEnm__5dBc_cFv);
                if (CMPS(R(3), 0) == 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    LFS(1, R(31) + AC_SPEED_Y);
                    LFS(0, R(30) + 8);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        STFS(R(31) + AC_SPEED_Y, 0);
                        R(3) = R(31) + 1604;
                        LFS(1, R(30) + 52);
                        BL(0x80B2522Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1624);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B25240u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(30) + 52);
                        R(3) = R(3) + 1412;
                        BL(0x80B2524Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = gm_u32(R(31) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(31) + 864, R(0));
                        skip_6 = 1;
                    }
                }
            }
        }
        if (!skip_6) {
            R(3) = R(31) + 492;
            BL(0x80B25264u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + AC_SPEED_Y);
                LFS(0, R(30) + 8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(31) + AC_SPEED_Y, 0);
                }
            }
            R(3) = R(31) + 1604;
            BL(0x80B25288u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 1200);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B252A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(31) + 1528);
                NV_R(30, 1);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B252BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 1528);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B252D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(30, 0);
                    }
                }
                if (CMPS(R(30), 0) != 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EN_BSS_CCC4;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B25308u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EN_SID_FILLAIR;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B25328u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1292);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2533Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1396);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B25358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1424);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2536Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B25390: not read further (by use): no calls */
static void en_25390(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_3CF0);
}

/* 0x80B253A0: not read further (by use): no calls */
static void en_253a0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_3CF0);
}

/* 0x80B253B0: not read further (by use): calls fn_4_3AD10, removeFromList__13ActivePhysicsFv */
static void en_253b0(GM_CTX) {
    I2_FN(0x80B253B0u);
    NV_R(31, R(3));
    BL(0x80B253C8u, hle_fn_4_3AD10);
    R(3) = R(31) + 328;
    BL(0x80B253D0u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B253F0: not read further (by use): calls fn_4_3AE60, ActivePhysics_AddToList */
static void en_253f0(GM_CTX) {
    I2_FN(0x80B253F0u);
    NV_R(31, R(3));
    BL(0x80B25408u, hle_fn_4_3AE60);
    R(3) = R(31) + 328;
    BL(0x80B25410u, hle_ActivePhysics_AddToList);
}

/* 0x80B25430: not read further (by use): calls fn_4_3AE70, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_ABAF0, en_241d0; fields + 96, + 864, + 1280 */
static void en_25430(GM_CTX) {
    I2_FN(0x80B25430u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80B25450u, hle_fn_4_3AE70);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B2545Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(29) + 864);
    NV_R(30, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(3), 0) != 0) {
                BL(0x80B254DCu, hle_fn_2_ABB10);
                R(0) = 0x43300000u;
                NV_R(31, EN_DATA_7650);
                R(4) = 0x80B70000u;
                R(5) = (int16_t)ld16(base, (R(31) + 60));
                R(3) = R(30);
                gm_set_u32(sp + 8, R(0));
                R(0) = R(5) ^ 0x80000000u;
                { uint32_t ea_ = (R(4) + 15632); FU(2) = ld64(base, ea_); }
                gm_set_u32(sp + 12, R(0));
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(0) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                NV_R(30, gm_u32(sp + 20));
                BL(0x80B25520u, hle_fn_2_ABAF0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = (int16_t)ld16(base, (R(31) + 60));
                    NV_R(30, R(0) & 0xFFu);
                }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 1624);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B25544u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u8(R(3) + 2205, (uint8_t)R(30));
            }
            R(0) = ld16(base, (R(29) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(29);
                BL(0x80B2555Cu, hle_fn_4_7780);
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
    { ctx->lr = 0x80B25490u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80999CAC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B254A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(29) + 864);
    R(0) = 110;
    st16(base, (R(29) + 1280), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B25580: not read further (by use): no calls; fields + 96, + 288, + 4080, + 4084 */
static void en_25580(GM_CTX) {
    I2_FN(0x80B25580u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B255A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x80B70000u;
    LFS(0, F_1_3D1C);
    R(4) = D_80997A98;
    STFS(R(3) + 2212, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B255CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 4080);
    NV_R(31, 0x809A0000u);
    R(4) = R(31) - 20692;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B255E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 4084);
    R(4) = R(31) - 20692;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25600u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
}

/* 0x80B25630: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_25630(GM_CTX) {
    return;
}

/* 0x80B25640: not read further (by use): calls HandleYSpeed, doSpriteMovement, en_241d0, checkFootEnm__5dBc_cFv; fields + 96, + 1540 */
static void en_25640(GM_CTX) {
    I2_FN(0x80B25640u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B25668u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B25670u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B25678u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B25680u, hle_fn_4_7780);
    R(3) = R(31) + 492;
    BL(0x80B25688u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3CF0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EN_SID_DEMOAWAKEEND;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B256B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B256D0: daEnBossCastleLemmy_c::initializeState_DemoAwakeEnd (its StateID's, sinit) */
static void en_initializeState_DemoAwakeEnd(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80B256E0: daEnBossCastleLemmy_c::finalizeState_DemoAwakeEnd (its StateID's, sinit) */
static void en_finalizeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B256E0u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B256FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(3) + 2205, (uint8_t)R(0));
}

/* 0x80B25720: daEnBossCastleLemmy_c::executeState_DemoAwakeEnd (its StateID's, sinit) */
static void en_executeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B25720u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_3CE8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B25754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B2575Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B25764u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B2576Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 8);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1624);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B257ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 2205);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 12, R(4));
            { uint32_t ea_ = (R(31) + 80); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 8, R(0));
            LFS(0, R(31) + 76);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            gm_set_u8(R(3) + 2205, (uint8_t)R(0));
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80B2579Cu, hle_fn_4_7780);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B257B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(1, R(3) + 2208);
    LFS(0, R(31) + 52);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B25840: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 3768 (by use) */
static void en_setAnim_5840(GM_CTX) {
    I2_FN(0x80B25840u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_76F0;
    NV_R(30, EN_RO_3CE8);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B25874u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B2588Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 8);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B2589Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 52);
    R(3) = R(29) + 1604;
    BL(0x80B258A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(31, 0);
    gm_set_u8(R(29) + 1074, (uint8_t)R(31));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B258C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 8);
    R(3) = R(29);
    LFS(0, R(30) + 4);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80B258E4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    LFS(0, R(30) + 88);
    R(4) = D_8042C1A4;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    R(3) = R(29);
    STFS(R(29) + AC_POS_Z, 0);
    st16(base, (R(29) + 3768), R(31));
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    gm_set_u32(R(29) + 1940, R(0));
    gm_set_u32(R(29) + 864, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25928u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B25950: not read further (by use): no calls */
static void en_25950(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1144;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B25970: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_25970(GM_CTX) {
    return;
}

/* 0x80B25980: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, search__7fBase_cF6ActorsP7fBase_c, checkZoneBoundaries__13dStageActor_cFUi; fields + 96, + 236, + 864, + 1348, + 1540, + 4080, + 4084 */
static void en_25980(GM_CTX) {
    I2_FN(0x80B25980u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B259ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B259B4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B259BCu, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B259D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x80B25A74u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B70000u;
            R(3) = R(30);
            LFS(1, F_1_3D1C);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B25A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1349;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B25AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            R(4) = EN_DATA_7650;
            LFS(0, R(4) + 52);
            R(0) = R(3) + 1;
            STFS(R(30) + AC_SPEED_Y, 0);
            LFS(0, R(4) + 56);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            gm_set_u32(R(30) + 864, R(0));
            STFS(R(30) + AC_ACCEL_Y, 0);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 628, R(0));
            R(3) = 267;
            R(4) = 0;
            BL(0x80B25AF4u, hle_search__7fBase_cF6ActorsP7fBase_c);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80B25B08u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            }
            return;
        }
        return;
    }
    R(3) = 0x80B70000u;
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, F_0_3CF0);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    R(3) = gm_u32(R(30) + 4080);
    NV_R(31, 0x809A0000u);
    R(4) = R(31) - 20628;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 4084);
    R(4) = R(31) - 20628;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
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

/* 0x80B25B20: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_25b20(GM_CTX) {
    return;
}

/* 0x80B25B30: not read further (by use): no calls; fields + 96 */
static void en_25b30(GM_CTX) {
    I2_FN(0x80B25B30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1200);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25B54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_803582C4;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B25B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B25B90: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_25b90(GM_CTX) {
    return;
}

/* 0x80B25BA0: not read further (by use): no calls */
static void en_25ba0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64_3D48);
}

/* 0x80B25BB0: not read further (by use): no calls */
static void en_25bb0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M0_1875_3D50);
}

/* 0x80B25BC0: not read further (by use): no calls */
static void en_25bc0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B25BD0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_25bd0(GM_CTX) {
    return;
}

/* 0x80B25BE0: not read further (by use): no calls */
static void en_25be0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1140;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B25C00: not read further (by use): no calls */
static void en_25c00(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15_3D54);
}

/* 0x80B25C10: not read further (by use): no calls */
static void en_25c10(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_22);
}

/* 0x80B25C20: not read further (by use): no calls */
static void en_25c20(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_3D1C);
}

/* 0x80B25C30: not read further (by use): no calls */
static void en_25c30(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_5);
}

/* 0x80B25C40: not read further (by use): no calls */
static void en_25c40(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_11);
}

/* 0x80B25C50: not read further (by use): no calls */
static void en_25c50(GM_CTX) {
    R(3) = 4096;
}

/* 0x80B25C60: not read further (by use): no calls */
static void en_25c60(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_3D44);
}

/* 0x80B25C70: not read further (by use): no calls */
static void en_25c70(GM_CTX) {
    R(3) = 0;
}

/* 0x80B25C80: not read further (by use): no calls; fields + 96 */
static void en_25c80(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EN_SID_CHASE_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B25CA0: daEnBossCastleLemmy_c::dtor (vtable 0x80B776F8 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x80B25CA0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x1008u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B25CE8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B25CFCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(31) = a_ + 0xEC4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80B25D24u, hle_cleanup__Q23mEf13levelEffect_cFv);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80B25D38u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x80B25D44u, hle_fn_800A8B10);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B25D54u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B25D80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x80B25D80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 448;
    NV_R(26, EN_BSS_A160);
    R(0) = gm_u8(R(26) + 640);
    NV_R(27, EN_PROFILE);
    R(4) = EN_RO_3CE8;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(5, R(4) + 8);
        R(3) = R(27) + 16;
        LFS(2, R(4) + 120);
        R(0) = 1;
        LFS(4, R(4) + 64);
        LFS(3, R(4) + 116);
        LFS(1, R(4) + 92);
        LFS(0, R(4) + 124);
        STFS(sp + 32, 5);
        STFS(sp + 36, 4);
        STFS(R(3) + 64, 5);
        STFS(R(3) + 68, 4);
        STFS(sp + 24, 3);
        STFS(sp + 28, 2);
        STFS(R(3) + 72, 3);
        STFS(R(3) + 76, 2);
        STFS(sp + 16, 5);
        STFS(sp + 20, 1);
        STFS(R(3) + 80, 5);
        STFS(R(3) + 84, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 2);
        STFS(R(3) + 88, 0);
        STFS(R(3) + 92, 2);
        gm_set_u8(R(26) + 640, (uint8_t)R(0));
    }
    R(3) = R(27) + 2008;
    R(6) = R(27) + 2020;
    R(5) = R(27) + 2032;
    NV_R(23, gm_u32(R(27) + 2008));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 16;
    R(10) = gm_u32(R(27) + 2020);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2032);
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
    BL(0x80B25E7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(23, gm_u32(sp + 388));
    NV_R(28, EN_DATA_8154);
    R(12) = gm_u32(sp + 392);
    NV_R(29, 0x80B20000u);
    R(11) = gm_u32(sp + 396);
    R(4) = R(29) + 26144;
    R(10) = gm_u32(sp + 376);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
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
    BL(0x80B25EE4u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2044;
    R(6) = R(27) + 2056;
    R(5) = R(27) + 2068;
    NV_R(23, gm_u32(R(27) + 2044));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 2056);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2068);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 328, R(23));
    gm_set_u32(sp + 332, R(12));
    gm_set_u32(sp + 336, R(11));
    gm_set_u32(sp + 340, R(10));
    gm_set_u32(sp + 344, R(9));
    gm_set_u32(sp + 348, R(8));
    gm_set_u32(sp + 352, R(7));
    gm_set_u32(sp + 356, R(6));
    gm_set_u32(sp + 360, R(0));
    BL(0x80B25F44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(23, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(29) + 26144;
    R(11) = gm_u32(sp + 360);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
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
    BL(0x80B25FA0u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2080;
    R(4) = R(27) + 2092;
    R(3) = R(27) + 2104;
    R(11) = gm_u32(R(27) + 2080);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 2456);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2092);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2104);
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
    BL(0x80B25FFCu, hle_fn_4_9CF0);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 140;
    BL(0x80B2600Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 140;
    NV_R(23, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(11) = gm_u32(sp + 324);
    NV_R(30, EN_DATA_8120);
    R(10) = gm_u32(sp + 304);
    NV_R(31, 0x80B20000u);
    R(9) = gm_u32(sp + 308);
    R(4) = R(31) + 26240;
    R(8) = gm_u32(sp + 312);
    R(5) = R(26) + 128;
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
    gm_set_u32(R(26) + 140, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B26078u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2116;
    R(4) = R(27) + 2128;
    R(3) = R(27) + 2140;
    R(11) = gm_u32(R(27) + 2116);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2496);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2128);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2140);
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
    BL(0x80B260D4u, hle_fn_4_9CE0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 204;
    BL(0x80B260E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 204;
    NV_R(23, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 288);
    R(5) = R(26) + 192;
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
    gm_set_u32(R(26) + 204, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B26144u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2152;
    R(4) = R(27) + 2164;
    R(3) = R(27) + 2176;
    R(11) = gm_u32(R(27) + 2152);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2536);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2164);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2176);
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
    BL(0x80B261A0u, hle_fn_4_9CD0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 268;
    BL(0x80B261B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 268;
    NV_R(23, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 252);
    R(5) = R(26) + 256;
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
    gm_set_u32(R(26) + 268, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B26210u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2188;
    R(4) = R(27) + 2200;
    R(3) = R(27) + 2212;
    R(11) = gm_u32(R(27) + 2188);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2576);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2200);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2212);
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
    BL(0x80B2626Cu, hle_fn_4_9CC0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 332;
    BL(0x80B2627Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 332;
    NV_R(23, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 216);
    R(5) = R(26) + 320;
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
    gm_set_u32(R(26) + 332, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B262DCu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2224;
    R(4) = R(27) + 2236;
    R(3) = R(27) + 2248;
    R(11) = gm_u32(R(27) + 2224);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2616);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2236);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2248);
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
    BL(0x80B26338u, hle_fn_4_9CB0);
    NV_R(23, R(3));
    R(4) = R(25);
    R(3) = R(26) + 396;
    BL(0x80B26348u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(24, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 180);
    R(5) = R(26) + 384;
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
    gm_set_u32(R(26) + 396, R(30));
    gm_set_u32(R(3) + 48, R(23));
    BL(0x80B263A8u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2260;
    R(4) = R(27) + 2272;
    R(3) = R(27) + 2284;
    R(11) = gm_u32(R(27) + 2260);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2656);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2272);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2284);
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
    BL(0x80B26404u, hle_fn_4_9CA0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 460;
    BL(0x80B26414u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 460;
    NV_R(25, gm_u32(sp + 136));
    R(12) = gm_u32(sp + 140);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 144);
    R(5) = R(26) + 448;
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
    gm_set_u32(R(26) + 460, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B26474u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2296;
    R(6) = R(27) + 2308;
    R(5) = R(27) + 2320;
    NV_R(25, gm_u32(R(27) + 2296));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 528;
    R(10) = gm_u32(R(27) + 2308);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2320);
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
    BL(0x80B264D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 528;
    NV_R(25, gm_u32(sp + 100));
    R(12) = gm_u32(sp + 104);
    R(4) = R(29) + 26144;
    R(11) = gm_u32(sp + 108);
    R(5) = R(26) + 512;
    R(10) = gm_u32(sp + 88);
    R(9) = gm_u32(sp + 92);
    R(8) = gm_u32(sp + 96);
    R(7) = gm_u32(sp + 76);
    R(6) = gm_u32(sp + 80);
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(26) + 528, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B26530u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2332;
    R(4) = R(27) + 2344;
    R(3) = R(27) + 2356;
    R(11) = gm_u32(R(27) + 2332);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2744);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2344);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2356);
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
    BL(0x80B2658Cu, hle_fn_4_9C90);
    NV_R(27, R(3));
    R(4) = R(25);
    R(3) = R(26) + 588;
    BL(0x80B2659Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 588;
    NV_R(25, gm_u32(sp + 64));
    R(12) = gm_u32(sp + 68);
    R(4) = R(31) + 26240;
    R(11) = gm_u32(sp + 72);
    R(5) = R(26) + 576;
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
    gm_set_u32(R(26) + 588, R(30));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x80B265FCu, __register_global_object_80B1CAC0);
    R(11) = sp + 448;
}

/* 0x80B266E0: not read further (by use): no calls */
static void en_266e0(GM_CTX) {
    R(3) = EN_BSS_CE84;
}

/* 0x80B266F0: not read further (by use): no calls */
static void en_266f0(GM_CTX) {
    R(3) = EN_BSS_CF04;
}

/* 0x80B26700: not read further (by use): no calls */
static void en_26700(GM_CTX) {
    R(3) = EN_BSS_CEC4;
}

/* 0x80B26710: not read further (by use): no calls */
static void en_26710(GM_CTX) {
    R(3) = EN_BSS_CE44;
}

/* 0x80B26720: not read further (by use): no calls */
static void en_26720(GM_CTX) {
    R(3) = EN_BSS_CC44;
}

/* 0x80B26730: not read further (by use): no calls */
static void en_26730(GM_CTX) {
    R(3) = EN_BSS_CC04;
}

/* 0x80B26740: not read further (by use): no calls */
static void en_26740(GM_CTX) {
    R(3) = EN_BSS_CBC4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void z1_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=boss01) */
GM_HLE_INT (fn_4_150, A(0), EBCI_SIZE) { ebci_build(GM_PASS); }
GM_HLE_INT (fn_4_250, A(0), EBCI_SIZE) { ebci_mvt6588_dtor(GM_PASS); }
GM_HLE_INT (fn_4_290, A(0), EBCI_SIZE) { ebci_1cce0(GM_PASS); }
GM_HLE_INT (fn_4_2D0, A(0), EBCI_SIZE) { ebci_1cd20(GM_PASS); }
GM_HLE_INT (fn_4_330, A(0), EBCI_SIZE) { ebci_stateIf65A0_dtor(GM_PASS); }
GM_HLE_INT (fn_4_3A0, A(0), EBCI_SIZE) { ebci_stateIf64FC_dtor(GM_PASS); }
GM_HLE_INT (fn_4_410, A(0), EBCI_SIZE) { ebci_1ce60(GM_PASS); }
GM_HLE_INT (fn_4_460, A(0), EBCI_SIZE) { ebci_stateIf64F0_dtor(GM_PASS); }
GM_HLE_INT (fn_4_4C0, A(0), EBCI_SIZE) { ebci_1cf10(GM_PASS); }
GM_HLE_INT (fn_4_540, A(0), EBCI_SIZE) { ebci_1cf90(GM_PASS); }
GM_HLE_VOID(fn_4_5C0, A(0), EBCI_SIZE) { ebci_1d010(GM_PASS); }
GM_HLE_VOID(fn_4_7F0, A(0), EBCI_SIZE) { ebci_1d240(GM_PASS); }
GM_HLE_VOID(fn_4_810, A(0), EBCI_SIZE) { ebci_1d260(GM_PASS); }
GM_HLE_VOID(fn_4_890, A(0), EBCI_SIZE) { ebci_1d2e0(GM_PASS); }
GM_HLE_VOID(fn_4_8F0, A(0), EBCI_SIZE) { ebci_1d340(GM_PASS); }
GM_HLE_VOID(fn_4_900, A(0), EBCI_SIZE) { ebci_1d350(GM_PASS); }
GM_HLE_VOID(fn_4_960, A(0), EBCI_SIZE) { ebci_1d3b0(GM_PASS); }
GM_HLE_VOID(fn_4_9B0, A(0), EBCI_SIZE) { ebci_1d400(GM_PASS); }
GM_HLE_VOID(fn_4_A40, A(0), EBCI_SIZE) { ebci_1d490(GM_PASS); }
GM_HLE_VOID(fn_4_C60, A(0), EBCI_SIZE) { ebci_1d6b0(GM_PASS); }
GM_HLE_VOID(fn_4_CD0, A(0), EBCI_SIZE) { ebci_1d720(GM_PASS); }
GM_HLE_INT (fn_4_CE0, A(0), EBCI_SIZE) { ebci_1d730(GM_PASS); }
GM_HLE_INT (fn_4_D10, A(0), EBCI_SIZE) { ebci_1d760(GM_PASS); }
GM_HLE_INT (fn_4_D40, A(0), EBCI_SIZE) { ebci_1d790(GM_PASS); }
GM_HLE_VOID(fn_4_DB0, A(0), EBCI_SIZE) { ebci_1d800(GM_PASS); }
GM_HLE_INT (fn_4_E10, A(0), EBCI_SIZE) { ebci_1d860(GM_PASS); }
GM_HLE_VOID(fn_4_F00, A(0), EBCI_SIZE) { ebci_calcModel_d950(GM_PASS); }
GM_HLE_INT (fn_4_F80, A(0), EBCI_SIZE) { ebci_execute(GM_PASS); }
GM_HLE_VOID(fn_4_FE0, A(0), EBCI_SIZE) { ebci_postExecute(GM_PASS); }
GM_HLE_VOID(fn_4_1030, A(0), EBCI_SIZE) { ebci_calcModel_da80(GM_PASS); }
GM_HLE_INT (fn_4_1170, A(0), EBCI_SIZE) { ebci_draw(GM_PASS); }
GM_HLE_VOID(fn_4_11A0, A(0), EBCI_SIZE) { ebci_deleteReady(GM_PASS); }
GM_HLE_VOID(fn_4_11B0, A(0), EBCI_SIZE) { ebci_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_11F0, A(0), EBCI_SIZE) { ebci_1dc40(GM_PASS); }
GM_HLE_VOID(fn_4_12D0, A(0), EBCI_SIZE) { ebci_initializeState_Driving_St(GM_PASS); }
GM_HLE_VOID(fn_4_12E0, A(0), EBCI_SIZE) { ebci_finalizeState_Driving_St(GM_PASS); }
GM_HLE_VOID(fn_4_12F0, A(0), EBCI_SIZE) { ebci_executeState_Driving_St(GM_PASS); }
GM_HLE_VOID(fn_4_1350, A(0), EBCI_SIZE) { ebci_initializeState_Driving(GM_PASS); }
GM_HLE_VOID(fn_4_1400, A(0), EBCI_SIZE) { ebci_finalizeState_Driving(GM_PASS); }
GM_HLE_VOID(fn_4_1410, A(0), EBCI_SIZE) { ebci_executeState_Driving(GM_PASS); }
GM_HLE_VOID(fn_4_1560, A(0), EBCI_SIZE) { ebci_initializeState_FunnyAction(GM_PASS); }
GM_HLE_VOID(fn_4_15F0, A(0), EBCI_SIZE) { ebci_finalizeState_FunnyAction(GM_PASS); }
GM_HLE_VOID(fn_4_1660, A(0), EBCI_SIZE) { ebci_executeState_FunnyAction(GM_PASS); }
GM_HLE_VOID(fn_4_1720, A(0), EBCI_SIZE) { ebci_initializeState_Topple(GM_PASS); }
GM_HLE_VOID(fn_4_17D0, A(0), EBCI_SIZE) { ebci_finalizeState_Topple(GM_PASS); }
GM_HLE_VOID(fn_4_17E0, A(0), EBCI_SIZE) { ebci_executeState_Topple(GM_PASS); }
GM_HLE_VOID(fn_4_18C0, A(0), EBCI_SIZE) { ebci_thunk_1e310(GM_PASS); }
GM_HLE_VOID(fn_4_18D0, A(0), EBCI_SIZE) { ebci_noop_1e320(GM_PASS); }
GM_HLE_VOID(fn_4_18E0, A(0), EBCI_SIZE) { ebci_1e330(GM_PASS); }
GM_HLE_VOID(fn_4_19D0, A(0), EBCI_SIZE) { ebci_thunk_1e420(GM_PASS); }
GM_HLE_VOID(fn_4_19E0, A(0), EBCI_SIZE) { ebci_noop_1e430(GM_PASS); }
GM_HLE_VOID(fn_4_19F0, A(0), EBCI_SIZE) { ebci_1e440(GM_PASS); }
GM_HLE_VOID(fn_4_1AC0, A(0), EBCI_SIZE) { ebci_thunk_1e510(GM_PASS); }
GM_HLE_VOID(fn_4_1AD0, A(0), EBCI_SIZE) { ebci_noop_1e520(GM_PASS); }
GM_HLE_VOID(fn_4_1AE0, A(0), EBCI_SIZE) { ebci_1e530(GM_PASS); }
GM_HLE_VOID(fn_4_1CF0, A(0), EBCI_SIZE) { ebci_thunk_1e740(GM_PASS); }
GM_HLE_VOID(fn_4_1D00, A(0), EBCI_SIZE) { ebci_noop_1e750(GM_PASS); }
GM_HLE_VOID(fn_4_1D10, A(0), EBCI_SIZE) { ebci_1e760(GM_PASS); }
GM_HLE_VOID(fn_4_1EE0, A(0), EBCI_SIZE) { ebci_thunk_1e930(GM_PASS); }
GM_HLE_VOID(fn_4_1EF0, A(0), EBCI_SIZE) { ebci_1e940(GM_PASS); }
GM_HLE_VOID(fn_4_1F60, A(0), EBCI_SIZE) { ebci_1e9b0(GM_PASS); }
GM_HLE_INT (fn_4_2060, A(0), EBCI_SIZE) { ebci_1eab0(GM_PASS); }
GM_HLE_INT (fn_4_2070, A(0), EBCI_SIZE) { ebci_1eac0(GM_PASS); }
GM_HLE_VOID(fn_4_2080, A(0), EBCI_SIZE) { ebci_thunk_1ead0(GM_PASS); }
GM_HLE_VOID(fn_4_2090, A(0), EBCI_SIZE) { ebci_thunk_1eae0(GM_PASS); }
GM_HLE_VOID(fn_4_20A0, A(0), EBCI_SIZE) { ebci_1eaf0(GM_PASS); }
GM_HLE_VOID(fn_4_2250, A(0), EBCI_SIZE) { ebci_thunk_1eca0(GM_PASS); }
GM_HLE_VOID(fn_4_2260, A(0), EBCI_SIZE) { ebci_thunk_1ecb0(GM_PASS); }
GM_HLE_VOID(fn_4_2270, A(0), EBCI_SIZE) { ebci_1ecc0(GM_PASS); }
GM_HLE_VOID(fn_4_2320, A(0), EBCI_SIZE) { ebci_thunk_1ed70(GM_PASS); }
GM_HLE_VOID(fn_4_2330, A(0), EBCI_SIZE) { ebci_thunk_1ed80(GM_PASS); }
GM_HLE_VOID(fn_4_2340, A(0), EBCI_SIZE) { ebci_1ed90(GM_PASS); }
GM_HLE_VOID(fn_4_23F0, A(0), EBCI_SIZE) { ebci_thunk_1ee40(GM_PASS); }
GM_HLE_VOID(fn_4_2400, A(0), EBCI_SIZE) { ebci_thunk_1ee50(GM_PASS); }
GM_HLE_VOID(fn_4_2410, A(0), EBCI_SIZE) { ebci_1ee60(GM_PASS); }
GM_HLE_VOID(fn_4_24C0, A(0), EBCI_SIZE) { ebci_1ef10(GM_PASS); }
GM_HLE_VOID(fn_4_2520, A(0), EBCI_SIZE) { ebci_thunk_1ef70(GM_PASS); }
GM_HLE_VOID(fn_4_2530, A(0), EBCI_SIZE) { ebci_1ef80(GM_PASS); }
GM_HLE_VOID(fn_4_2680, A(0), EBCI_SIZE) { ebci_initializeState_UpsideDown(GM_PASS); }
GM_HLE_VOID(fn_4_2750, A(0), EBCI_SIZE) { ebci_finalizeState_UpsideDown(GM_PASS); }
GM_HLE_VOID(fn_4_2760, A(0), EBCI_SIZE) { ebci_executeState_UpsideDown(GM_PASS); }
GM_HLE_VOID(fn_4_2950, A(0), EBCI_SIZE) { ebci_setAnim_f3a0(GM_PASS); }
GM_HLE_VOID(fn_4_2A30, A(0), EBCI_SIZE) { ebci_1f480(GM_PASS); }
GM_HLE_VOID(fn_4_2A70, A(0), EBCI_SIZE) { ebci_1f4c0(GM_PASS); }
GM_HLE_VOID(fn_4_2BD0, A(0), EBCI_SIZE) { ebci_1f620(GM_PASS); }
GM_HLE_VOID(fn_4_2C00, A(0), EBCI_SIZE) { ebci_thunk_1f650(GM_PASS); }
GM_HLE_VOID(fn_4_2C10, A(0), EBCI_SIZE) { ebci_1f660(GM_PASS); }
GM_HLE_VOID(fn_4_2CA0, A(0), EBCI_SIZE) { ebci_initializeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_2CB0, A(0), EBCI_SIZE) { ebci_finalizeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_2CD0, A(0), EBCI_SIZE) { ebci_executeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_INT (fn_4_2DD0, A(0), EBCI_SIZE) { ebci_GetActorType(GM_PASS); }
GM_HLE_VOID(fn_4_2DE0, A(0), EBCI_SIZE) { ebci_funsuiMoveX(GM_PASS); }
GM_HLE_VOID(fn_4_2DF0, A(0), EBCI_SIZE) { ebci_setCarryFall(GM_PASS); }
GM_HLE_INT (fn_4_2E00, A(0), EBCI_SIZE) { ebci_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (fn_4_2E10, A(0), EBCI_SIZE) { ebci_getPlrNo(GM_PASS); }
GM_HLE_INT (fn_4_2E20, A(0), EBCI_SIZE) { ebci_vf68(GM_PASS); }
GM_HLE_INT (fn_4_2E30, A(0), EBCI_SIZE) { ebci_1f880(GM_PASS); }
GM_HLE_VOID(fn_4_2E40, A(0), EBCI_SIZE) { ebci_noop_1f890(GM_PASS); }
GM_HLE_VOID(fn_4_2E50, A(0), EBCI_SIZE) { ebci_noop_1f8a0(GM_PASS); }
GM_HLE_VOID(fn_4_2E60, A(0), EBCI_SIZE) { ebci_1f8b0(GM_PASS); }
GM_HLE_VOID(fn_4_2E70, A(0), EBCI_SIZE) { ebci_noop_1f8c0(GM_PASS); }
GM_HLE_VOID(fn_4_2E80, A(0), EBCI_SIZE) { ebci_1f8d0(GM_PASS); }
GM_HLE_VOID(fn_4_2EA0, A(0), EBCI_SIZE) { ebci_1f8f0(GM_PASS); }
GM_HLE_VOID(BowserDamageStepTwo, A(0), EBCI_SIZE) { ebci_1f910(GM_PASS); }
GM_HLE_VOID(BowserDamageNormal, A(0), EBCI_SIZE) { ebci_1f930(GM_PASS); }
GM_HLE_INT (fn_4_2F70, A(0), EBCI_SIZE) { ebci_stateIf6558_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_2F80, A(0), EBCI_SIZE) { ebci_1f9d0(GM_PASS); }
GM_HLE_VOID(fn_4_2FA0, A(0), EBCI_SIZE) { ebci_1f9f0(GM_PASS); }
GM_HLE_VOID(fn_4_2FC0, A(0), EBCI_SIZE) { ebci_1fa10(GM_PASS); }
GM_HLE_VOID(fn_4_2FE0, A(0), EBCI_SIZE) { ebci_1fa30(GM_PASS); }
GM_HLE_VOID(fn_4_3000, A(0), EBCI_SIZE) { ebci_1fa50(GM_PASS); }
GM_HLE_VOID(fn_4_3020, A(0), EBCI_SIZE) { ebci_1fa70(GM_PASS); }
GM_HLE_VOID(fn_4_3040, A(0), EBCI_SIZE) { ebci_noop_1fa90(GM_PASS); }
GM_HLE_VOID(fn_4_3050, A(0), EBCI_SIZE) { ebci_noop_1faa0(GM_PASS); }
GM_HLE_INT (fn_4_3060, A(0), EBCI_SIZE) { ebci_1fab0(GM_PASS); }
GM_HLE_INT (fn_4_3070, A(0), EBCI_SIZE) { ebci_1fac0(GM_PASS); }
GM_HLE_INT (fn_4_3080, A(0), EBCI_SIZE) { ebci_1fad0(GM_PASS); }
GM_HLE_VOID(fn_4_3090, A(0), EBCI_SIZE) { ebci_noop_1fae0(GM_PASS); }
GM_HLE_VOID(fn_4_30A0, A(0), EBCI_SIZE) { ebci_noop_1faf0(GM_PASS); }
GM_HLE_VOID(fn_4_30B0, A(0), EBCI_SIZE) { ebci_1fb00(GM_PASS); }
GM_HLE_VOID(fn_4_30C0, A(0), EBCI_SIZE) { ebci_noop_1fb10(GM_PASS); }
GM_HLE_VOID(fn_4_30D0, A(0), EBCI_SIZE) { ebci_1fb20(GM_PASS); }
GM_HLE_VOID(fn_4_30E0, A(0), EBCI_SIZE) { ebci_noop_1fb30(GM_PASS); }
GM_HLE_INT (fn_4_30F0, A(0), EBCI_SIZE) { ebci_1fb40(GM_PASS); }
GM_HLE_VOID(fn_4_3100, A(0), EBCI_SIZE) { ebci_1fb50(GM_PASS); }
GM_HLE_INT (fn_4_3160, A(0), EBCI_SIZE) { ebci_stateIf6548_dtor(GM_PASS); }
GM_HLE_INT (fn_4_31A0, A(0), EBCI_SIZE) { ebci_1fbf0(GM_PASS); }
GM_HLE_INT (fn_4_31B0, A(0), EBCI_SIZE) { ebci_1fc00(GM_PASS); }
GM_HLE_INT (fn_4_31C0, A(0), EBCI_SIZE) { ebci_1fc10(GM_PASS); }
GM_HLE_VOID(fn_4_31F0, A(0), EBCI_SIZE) { ebci_noop_1fc40(GM_PASS); }
GM_HLE_VOID(fn_4_3200, A(0), EBCI_SIZE) { ebci_noop_1fc50(GM_PASS); }
GM_HLE_VOID(fn_4_3210, A(0), EBCI_SIZE) { ebci_noop_1fc60(GM_PASS); }
GM_HLE_VOID(fn_4_3220, A(0), EBCI_SIZE) { ebci_1fc70(GM_PASS); }
GM_HLE_VOID(fn_4_3240, A(0), EBCI_SIZE) { ebci_1fc90(GM_PASS); }
GM_HLE_VOID(fn_4_3260, A(0), EBCI_SIZE) { ebci_1fcb0(GM_PASS); }
GM_HLE_VOID(fn_4_3280, A(0), EBCI_SIZE) { ebci_1fcd0(GM_PASS); }
GM_HLE_VOID(fn_4_32A0, A(0), EBCI_SIZE) { ebci_1fcf0(GM_PASS); }
GM_HLE_VOID(fn_4_32C0, A(0), EBCI_SIZE) { ebci_noop_1fd10(GM_PASS); }
GM_HLE_VOID(fn_4_32D0, A(0), EBCI_SIZE) { ebci_noop_1fd20(GM_PASS); }
GM_HLE_VOID(fn_4_32E0, A(0), EBCI_SIZE) { ebci_1fd30(GM_PASS); }
GM_HLE_VOID(fn_4_32F0, A(0), EBCI_SIZE) { ebci_1fd40(GM_PASS); }
GM_HLE_VOID(fn_4_3314, A(0), EBCI_SIZE) { ebci_noop_1fd64(GM_PASS); }
GM_HLE_VOID(fn_4_3320, A(0), EBCI_SIZE) { ebci_1fd70(GM_PASS); }
GM_HLE_INT (fn_4_3330, A(0), EBCI_SIZE) { ebci_1fd80(GM_PASS); }
GM_HLE_VOID(fn_4_3340, A(0), EBCI_SIZE) { ebci_noop_1fd90(GM_PASS); }
GM_HLE_INT (fn_4_3350, A(0), EBCI_SIZE) { ebci_1fda0(GM_PASS); }
GM_HLE_INT (fn_4_3360, A(0), EBCI_SIZE) { ebci_1fdb0(GM_PASS); }
GM_HLE_INT (fn_4_3370, A(0), EBCI_SIZE) { ebci_1fdc0(GM_PASS); }
GM_HLE_VOID(fn_4_3380, A(0), EBCI_SIZE) { ebci_1fdd0(GM_PASS); }
GM_HLE_VOID(fn_4_33A0, A(0), EBCI_SIZE) { ebci_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_4_33C0, A(0), EBCI_SIZE) { ebci_1fe10(GM_PASS); }
GM_HLE_VOID(fn_4_33D0, A(0), EBCI_SIZE) { ebci_1fe20(GM_PASS); }
GM_HLE_VOID(fn_4_33E0, A(0), EBCI_SIZE) { ebci_1fe30(GM_PASS); }
GM_HLE_VOID(fn_4_33F0, A(0), EBCI_SIZE) { ebci_1fe40(GM_PASS); }
GM_HLE_VOID(fn_4_3400, A(0), EBCI_SIZE) { ebci_1fe50(GM_PASS); }
GM_HLE_VOID(fn_4_3410, A(0), EBCI_SIZE) { ebci_1fe60(GM_PASS); }
GM_HLE_VOID(fn_4_3420, A(0), EBCI_SIZE) { ebci_1fe70(GM_PASS); }
GM_HLE_VOID(fn_4_3430, A(0), EBCI_SIZE) { ebci_1fe80(GM_PASS); }
GM_HLE_VOID(fn_4_3450, A(0), EBCI_SIZE) { ebci_noop_1fea0(GM_PASS); }
GM_HLE_INT (fn_4_3460, A(0), EBCI_SIZE) { ebci_dtor(GM_PASS); }
GM_HLE_INT (fn_4_3550, A(0), EBCI_SIZE) { ebci_1ffa0(GM_PASS); }
GM_HLE_INT (fn_4_3560, A(0), EBCI_SIZE) { ebci_1ffb0(GM_PASS); }
GM_HLE_INT (fn_4_3570, A(0), EBCI_SIZE) { ebci_1ffc0(GM_PASS); }
GM_HLE_INT (fn_4_3580, A(0), EBCI_SIZE) { ebci_mvt6508_2C(GM_PASS); }
GM_HLE_INT (fn_4_3590, A(0), EBCI_SIZE) { ebci_mvt6508_28(GM_PASS); }
GM_HLE_INT (fn_4_35A0, A(0), EBCI_SIZE) { ebci_mvt6508_24(GM_PASS); }
GM_HLE_INT (fn_4_35B0, A(0), EBCI_SIZE) { ebci_mvt6508_20(GM_PASS); }
GM_HLE_INT (fn_4_35C0, A(0), EBCI_SIZE) { ebci_mvt6508_1C(GM_PASS); }
GM_HLE_VOID(fn_4_35D0, A(0), EBCI_SIZE) { ebci_20020(GM_PASS); }
GM_HLE_INT (fn_4_3610, A(0), EBCI_SIZE) { ebci_mvt6508_18(GM_PASS); }
GM_HLE_INT (fn_4_3640, A(0), EBCI_SIZE) { ebci_mvt6508_14(GM_PASS); }
GM_HLE_INT (fn_4_3670, A(0), EBCI_SIZE) { ebci_mvt6508_10(GM_PASS); }
GM_HLE_INT (fn_4_36A0, A(0), EBCI_SIZE) { ebci_mvt6508_C(GM_PASS); }
GM_HLE_INT (fn_4_36E0, A(0), EBCI_SIZE) { ebci_mvt6508_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_3720, A(0), EBCI_SIZE) { ebci_stateIf657C_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_3730, A(0), EBCI_SIZE) { ebci_mvt6588_14(GM_PASS); }
GM_HLE_VOID(fn_4_3740, A(0), EBCI_SIZE) { ebci_mvt6588_10(GM_PASS); }
GM_HLE_VOID(fn_4_3750, A(0), EBCI_SIZE) { ebci_mvt6588_C(GM_PASS); }
GM_HLE_VOID(fn_4_3760, A(0), EBCI_SIZE) { ebci_stateIf5EC0_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_3790, A(0), EBCI_SIZE) { ebci_sinit(GM_PASS); }
GM_HLE_INT (fn_4_46A0, A(0), EBCI_SIZE) { ebci_210f0(GM_PASS); }
GM_HLE_INT (fn_4_46B0, A(0), EBCI_SIZE) { ebci_21100(GM_PASS); }
GM_HLE_INT (fn_4_46C0, A(0), EBCI_SIZE) { ebci_21110(GM_PASS); }
GM_HLE_INT (fn_4_46D0, A(0), EBCI_SIZE) { ebci_21120(GM_PASS); }
GM_HLE_INT (fn_4_46E0, A(0), EBCI_SIZE) { ebci_21130(GM_PASS); }
GM_HLE_INT (fn_4_46F0, A(0), EBCI_SIZE) { ebci_21140(GM_PASS); }
GM_HLE_INT (fn_4_4700, A(0), EBCI_SIZE) { ebci_21150(GM_PASS); }
GM_HLE_INT (fn_4_4710, A(0), EBCI_SIZE) { ebci_21160(GM_PASS); }
GM_HLE_INT (fn_4_4720, A(0), EBCI_SIZE) { ebci_21170(GM_PASS); }
GM_HLE_INT (fn_4_4730, A(0), EBCI_SIZE) { ebci_21180(GM_PASS); }
GM_HLE_INT (fn_4_4740, A(0), EBCI_SIZE) { ebci_21190(GM_PASS); }
GM_HLE_INT (fn_4_4750, A(0), EBCI_SIZE) { ebci_211a0(GM_PASS); }
GM_HLE_INT (fn_4_4A40, A(0), EBCL_SIZE) { ebcl_build(GM_PASS); }
GM_HLE_INT (fn_4_4AE0, A(0), EBCL_SIZE) { ebcl_21530(GM_PASS); }
GM_HLE_INT (fn_4_4B20, A(0), EBCL_SIZE) { ebcl_21570(GM_PASS); }
GM_HLE_VOID(fn_4_4B80, A(0), EBCL_SIZE) { ebcl_noop_215d0(GM_PASS); }
GM_HLE_VOID(fn_4_4B90, A(0), EBCL_SIZE) { ebcl_215e0(GM_PASS); }
GM_HLE_INT (fn_4_4BD0, A(0), EBCL_SIZE) { ebcl_stateIf7298_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_4C30, A(0), EBCL_SIZE) { ebcl_21680(GM_PASS); }
GM_HLE_VOID(fn_4_4E00, A(0), EBCL_SIZE) { ebcl_execute(GM_PASS); }
GM_HLE_INT (fn_4_4F00, A(0), EBCL_SIZE) { ebcl_doDelete(GM_PASS); }
GM_HLE_INT (fn_4_4F30, A(0), EBCL_SIZE) { ebcl_draw(GM_PASS); }
GM_HLE_VOID(fn_4_4F60, A(0), EBCL_SIZE) { ebcl_postDraw(GM_PASS); }
GM_HLE_VOID(fn_4_4F70, A(0), EBCL_SIZE) { ebcl_219c0(GM_PASS); }
GM_HLE_INT (fn_4_4FE0, A(0), EBCL_SIZE) { ebcl_21a30(GM_PASS); }
GM_HLE_VOID(fn_4_50C0, A(0), EBCL_SIZE) { ebcl_21b10(GM_PASS); }
GM_HLE_VOID(fn_4_5110, A(0), EBCL_SIZE) { ebcl_21b60(GM_PASS); }
GM_HLE_VOID(fn_4_51F0, A(0), EBCL_SIZE) { ebcl_21c40(GM_PASS); }
GM_HLE_VOID(fn_4_523C, A(0), EBCL_SIZE) { ebcl_noop_21c8c(GM_PASS); }
GM_HLE_VOID(fn_4_5240, A(0), EBCL_SIZE) { ebcl_21c90(GM_PASS); }
GM_HLE_VOID(fn_4_528C, A(0), EBCL_SIZE) { ebcl_noop_21cdc(GM_PASS); }
GM_HLE_VOID(fn_4_5290, A(0), EBCL_SIZE) { ebcl_21ce0(GM_PASS); }
GM_HLE_VOID(fn_4_52D0, A(0), EBCL_SIZE) { ebcl_21d20(GM_PASS); }
GM_HLE_VOID(fn_4_5370, A(0), EBCL_SIZE) { ebcl_thunk_21dc0(GM_PASS); }
GM_HLE_VOID(fn_4_5380, A(0), EBCL_SIZE) { ebcl_21dd0(GM_PASS); }
GM_HLE_VOID(fn_4_53B0, A(0), EBCL_SIZE) { ebcl_21e00(GM_PASS); }
GM_HLE_VOID(fn_4_53D0, A(0), EBCL_SIZE) { ebcl_noop_21e20(GM_PASS); }
GM_HLE_VOID(fn_4_53E0, A(0), EBCL_SIZE) { ebcl_noop_21e30(GM_PASS); }
GM_HLE_VOID(fn_4_53F0, A(0), EBCL_SIZE) { ebcl_thunk_21e40(GM_PASS); }
GM_HLE_VOID(fn_4_5400, A(0), EBCL_SIZE) { ebcl_thunk_21e50(GM_PASS); }
GM_HLE_VOID(fn_4_5410, A(0), EBCL_SIZE) { ebcl_21e60(GM_PASS); }
GM_HLE_VOID(fn_4_54C0, A(0), EBCL_SIZE) { ebcl_thunk_21f10(GM_PASS); }
GM_HLE_VOID(fn_4_54D0, A(0), EBCL_SIZE) { ebcl_thunk_21f20(GM_PASS); }
GM_HLE_VOID(fn_4_54E0, A(0), EBCL_SIZE) { ebcl_21f30(GM_PASS); }
GM_HLE_VOID(fn_4_5590, A(0), EBCL_SIZE) { ebcl_thunk_21fe0(GM_PASS); }
GM_HLE_VOID(fn_4_55A0, A(0), EBCL_SIZE) { ebcl_thunk_21ff0(GM_PASS); }
GM_HLE_VOID(fn_4_55B0, A(0), EBCL_SIZE) { ebcl_22000(GM_PASS); }
GM_HLE_VOID(fn_4_5680, A(0), EBCL_SIZE) { ebcl_220d0(GM_PASS); }
GM_HLE_VOID(fn_4_5920, A(0), EBCL_SIZE) { ebcl_22370(GM_PASS); }
GM_HLE_VOID(fn_4_5940, A(0), EBCL_SIZE) { ebcl_22390(GM_PASS); }
GM_HLE_VOID(fn_4_5950, A(0), EBCL_SIZE) { ebcl_223a0(GM_PASS); }
GM_HLE_VOID(fn_4_5970, A(0), EBCL_SIZE) { ebcl_223c0(GM_PASS); }
GM_HLE_VOID(fn_4_5BC0, A(0), EBCL_SIZE) { ebcl_22610(GM_PASS); }
GM_HLE_VOID(fn_4_5C10, A(0), EBCL_SIZE) { ebcl_noop_22660(GM_PASS); }
GM_HLE_VOID(fn_4_5C20, A(0), EBCL_SIZE) { ebcl_22670(GM_PASS); }
GM_HLE_VOID(fn_4_5C90, A(0), EBCL_SIZE) { ebcl_226e0(GM_PASS); }
GM_HLE_VOID(fn_4_5DC0, A(0), EBCL_SIZE) { ebcl_noop_22810(GM_PASS); }
GM_HLE_VOID(fn_4_5DD0, A(0), EBCL_SIZE) { ebcl_22820(GM_PASS); }
GM_HLE_VOID(fn_4_5DF0, A(0), EBCL_SIZE) { ebcl_22840(GM_PASS); }
GM_HLE_VOID(fn_4_5E00, A(0), EBCL_SIZE) { ebcl_22850(GM_PASS); }
GM_HLE_VOID(fn_4_5E10, A(0), EBCL_SIZE) { ebcl_22860(GM_PASS); }
GM_HLE_VOID(fn_4_5E20, A(0), EBCL_SIZE) { ebcl_22870(GM_PASS); }
GM_HLE_VOID(fn_4_5E30, A(0), EBCL_SIZE) { ebcl_22880(GM_PASS); }
GM_HLE_VOID(fn_4_5E40, A(0), EBCL_SIZE) { ebcl_22890(GM_PASS); }
GM_HLE_INT (fn_4_5E50, A(0), EBCL_SIZE) { ebcl_228a0(GM_PASS); }
GM_HLE_INT (fn_4_5E90, A(0), EBCL_SIZE) { ebcl_228e0(GM_PASS); }
GM_HLE_VOID(fn_4_5EA0, A(0), EBCL_SIZE) { ebcl_228f0(GM_PASS); }
GM_HLE_VOID(fn_4_5EB0, A(0), EBCL_SIZE) { ebcl_22900(GM_PASS); }
GM_HLE_VOID(fn_4_5EC0, A(0), EBCL_SIZE) { ebcl_22910(GM_PASS); }
GM_HLE_INT (fn_4_5EE0, A(0), EBCL_SIZE) { ebcl_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_5F80, A(0), EBCL_SIZE) { ebcl_sinit(GM_PASS); }
GM_HLE_INT (fn_4_6730, A(0), EBCL_SIZE) { ebcl_23180(GM_PASS); }
GM_HLE_INT (fn_4_6740, A(0), EBCL_SIZE) { ebcl_23190(GM_PASS); }
GM_HLE_INT (fn_4_6750, A(0), EBCL_SIZE) { ebcl_231a0(GM_PASS); }
GM_HLE_INT (fn_4_6760, A(0), EBCL_SIZE) { ebcl_231b0(GM_PASS); }
GM_HLE_INT (fn_4_6770, A(0), EBCL_SIZE) { ebcl_231c0(GM_PASS); }
GM_HLE_INT (fn_4_6780, A(0), EBCL_SIZE) { ebcl_231d0(GM_PASS); }
GM_HLE_INT (fn_4_6790, A(0), EBCL_SIZE) { ebcl_231e0(GM_PASS); }
GM_HLE_INT (fn_4_67A0, A(0), EBCL_SIZE) { ebcl_231f0(GM_PASS); }
GM_HLE_INT (fn_4_6A90, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_4_6B60, A(0), EN_SIZE) { en_235b0(GM_PASS); }
GM_HLE_INT (fn_4_6BA0, A(0), EN_SIZE) { en_235f0(GM_PASS); }
GM_HLE_VOID(fn_4_6C40, A(0), EN_SIZE) { en_23690(GM_PASS); }
GM_HLE_VOID(fn_4_6DC0, A(0), EN_SIZE) { en_23810(GM_PASS); }
GM_HLE_VOID(fn_4_6F20, A(0), EN_SIZE) { en_23970(GM_PASS); }
GM_HLE_VOID(fn_4_6FC0, A(0), EN_SIZE) { en_23a10(GM_PASS); }
GM_HLE_VOID(fn_4_7020, A(0), EN_SIZE) { en_23a70(GM_PASS); }
GM_HLE_VOID(fn_4_7080, A(0), EN_SIZE) { z1_selftest(GM_PASS); en_execute(GM_PASS); }
GM_HLE_VOID(fn_4_7090, A(0), EN_SIZE) { en_deleteReady(GM_PASS); }
GM_HLE_VOID(fn_4_70A0, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_INT (fn_4_70B0, A(0), EN_SIZE) { en_23b00(GM_PASS); }
GM_HLE_INT (fn_4_7120, A(0), EN_SIZE) { en_23b70(GM_PASS); }
GM_HLE_INT (fn_4_71E0, A(0), EN_SIZE) { en_23c30(GM_PASS); }
GM_HLE_VOID(fn_4_71F8, A(0), EN_SIZE) { en_noop_23c48(GM_PASS); }
GM_HLE_INT (fn_4_7200, A(0), EN_SIZE) { en_23c50(GM_PASS); }
GM_HLE_VOID(fn_4_7290, A(0), EN_SIZE) { en_23ce0(GM_PASS); }
GM_HLE_VOID(fn_4_7330, A(0), EN_SIZE) { en_23d80(GM_PASS); }
GM_HLE_VOID(fn_4_7340, A(0), EN_SIZE) { en_23d90(GM_PASS); }
GM_HLE_VOID(fn_4_7380, A(0), EN_SIZE) { en_23dd0(GM_PASS); }
GM_HLE_INT (fn_4_7440, A(0), EN_SIZE) { en_23e90(GM_PASS); }
GM_HLE_VOID(fn_4_7540, A(0), EN_SIZE) { en_23f90(GM_PASS); }
GM_HLE_VOID(fn_4_75D0, A(0), EN_SIZE) { en_setAnim_4020(GM_PASS); }
GM_HLE_VOID(fn_4_7690, A(0), EN_SIZE) { en_240e0(GM_PASS); }
GM_HLE_VOID(fn_4_76B0, A(0), EN_SIZE) { en_24100(GM_PASS); }
GM_HLE_INT (fn_4_76D0, A(0), EN_SIZE) { en_24120(GM_PASS); }
GM_HLE_VOID(fn_4_7780, A(0), EN_SIZE) { en_241d0(GM_PASS); }
GM_HLE_VOID(fn_4_78A0, A(0), EN_SIZE) { en_initializeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_4_7980, A(0), EN_SIZE) { en_finalizeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_4_7990, A(0), EN_SIZE) { en_executeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_4_7AA0, A(0), EN_SIZE) { en_setAnim_44f0(GM_PASS); }
GM_HLE_VOID(fn_4_7BA0, A(0), EN_SIZE) { en_noop_245f0(GM_PASS); }
GM_HLE_VOID(fn_4_7BB0, A(0), EN_SIZE) { en_24600(GM_PASS); }
GM_HLE_VOID(fn_4_7CE0, A(0), EN_SIZE) { en_setAnim_4730(GM_PASS); }
GM_HLE_VOID(fn_4_7E70, A(0), EN_SIZE) { en_noop_248c0(GM_PASS); }
GM_HLE_VOID(fn_4_7E80, A(0), EN_SIZE) { en_setAnim_48d0(GM_PASS); }
GM_HLE_VOID(fn_4_8090, A(0), EN_SIZE) { en_initializeState_Chase_Lst(GM_PASS); }
GM_HLE_VOID(fn_4_80B0, A(0), EN_SIZE) { en_finalizeState_Chase_Lst(GM_PASS); }
GM_HLE_VOID(fn_4_80C0, A(0), EN_SIZE) { en_executeState_Chase_Lst(GM_PASS); }
GM_HLE_VOID(fn_4_82A0, A(0), EN_SIZE) { en_24cf0(GM_PASS); }
GM_HLE_VOID(fn_4_8360, A(0), EN_SIZE) { en_noop_24db0(GM_PASS); }
GM_HLE_VOID(fn_4_8370, A(0), EN_SIZE) { en_setAnim_4dc0(GM_PASS); }
GM_HLE_VOID(fn_4_8590, A(0), EN_SIZE) { en_24fe0(GM_PASS); }
GM_HLE_VOID(fn_4_85B0, A(0), EN_SIZE) { en_thunk_25000(GM_PASS); }
GM_HLE_VOID(fn_4_85C0, A(0), EN_SIZE) { en_thunk_25010(GM_PASS); }
GM_HLE_VOID(fn_4_85D0, A(0), EN_SIZE) { en_25020(GM_PASS); }
GM_HLE_VOID(fn_4_8940, A(0), EN_SIZE) { en_25390(GM_PASS); }
GM_HLE_VOID(fn_4_8950, A(0), EN_SIZE) { en_253a0(GM_PASS); }
GM_HLE_VOID(fn_4_8960, A(0), EN_SIZE) { en_253b0(GM_PASS); }
GM_HLE_VOID(fn_4_89A0, A(0), EN_SIZE) { en_253f0(GM_PASS); }
GM_HLE_VOID(fn_4_89E0, A(0), EN_SIZE) { en_25430(GM_PASS); }
GM_HLE_VOID(fn_4_8B30, A(0), EN_SIZE) { en_25580(GM_PASS); }
GM_HLE_VOID(fn_4_8BE0, A(0), EN_SIZE) { en_noop_25630(GM_PASS); }
GM_HLE_VOID(fn_4_8BF0, A(0), EN_SIZE) { en_25640(GM_PASS); }
GM_HLE_VOID(fn_4_8C80, A(0), EN_SIZE) { en_initializeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_8C90, A(0), EN_SIZE) { en_finalizeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_8CD0, A(0), EN_SIZE) { en_executeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_8DF0, A(0), EN_SIZE) { en_setAnim_5840(GM_PASS); }
GM_HLE_VOID(fn_4_8F00, A(0), EN_SIZE) { en_25950(GM_PASS); }
GM_HLE_VOID(fn_4_8F20, A(0), EN_SIZE) { en_noop_25970(GM_PASS); }
GM_HLE_VOID(fn_4_8F30, A(0), EN_SIZE) { en_25980(GM_PASS); }
GM_HLE_VOID(fn_4_90D0, A(0), EN_SIZE) { en_noop_25b20(GM_PASS); }
GM_HLE_VOID(fn_4_90E0, A(0), EN_SIZE) { en_25b30(GM_PASS); }
GM_HLE_VOID(fn_4_9140, A(0), EN_SIZE) { en_noop_25b90(GM_PASS); }
GM_HLE_VOID(fn_4_9150, A(0), EN_SIZE) { en_25ba0(GM_PASS); }
GM_HLE_VOID(fn_4_9160, A(0), EN_SIZE) { en_25bb0(GM_PASS); }
GM_HLE_INT (fn_4_9170, A(0), EN_SIZE) { en_25bc0(GM_PASS); }
GM_HLE_VOID(fn_4_9180, A(0), EN_SIZE) { en_noop_25bd0(GM_PASS); }
GM_HLE_VOID(fn_4_9190, A(0), EN_SIZE) { en_25be0(GM_PASS); }
GM_HLE_VOID(fn_4_91B0, A(0), EN_SIZE) { en_25c00(GM_PASS); }
GM_HLE_VOID(fn_4_91C0, A(0), EN_SIZE) { en_25c10(GM_PASS); }
GM_HLE_VOID(fn_4_91D0, A(0), EN_SIZE) { en_25c20(GM_PASS); }
GM_HLE_VOID(fn_4_91E0, A(0), EN_SIZE) { en_25c30(GM_PASS); }
GM_HLE_VOID(fn_4_91F0, A(0), EN_SIZE) { en_25c40(GM_PASS); }
GM_HLE_INT (fn_4_9200, A(0), EN_SIZE) { en_25c50(GM_PASS); }
GM_HLE_VOID(fn_4_9210, A(0), EN_SIZE) { en_25c60(GM_PASS); }
GM_HLE_INT (fn_4_9220, A(0), EN_SIZE) { en_25c70(GM_PASS); }
GM_HLE_VOID(fn_4_9230, A(0), EN_SIZE) { en_25c80(GM_PASS); }
GM_HLE_INT (fn_4_9250, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_9330, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_4_9C90, A(0), EN_SIZE) { en_266e0(GM_PASS); }
GM_HLE_INT (fn_4_9CA0, A(0), EN_SIZE) { en_266f0(GM_PASS); }
GM_HLE_INT (fn_4_9CB0, A(0), EN_SIZE) { en_26700(GM_PASS); }
GM_HLE_INT (fn_4_9CC0, A(0), EN_SIZE) { en_26710(GM_PASS); }
GM_HLE_INT (fn_4_9CD0, A(0), EN_SIZE) { en_26720(GM_PASS); }
GM_HLE_INT (fn_4_9CE0, A(0), EN_SIZE) { en_26730(GM_PASS); }
GM_HLE_INT (fn_4_9CF0, A(0), EN_SIZE) { en_26740(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=boss01)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_boss-01.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define Z1_SCRATCH          0x80380000u
#define Z1_SCRATCH_LEN      0x2000
#define Z1_S_PTR            (Z1_SCRATCH + 0x1FF0)
#define Z1_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define Z1_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define Z1_LOWMEM_LEN       0x20000
static const gm_test_t z1_tests[] = {
    GM_TEST(fn_4_CD0, 0, ""), GM_TEST(fn_4_11A0, 0, ""), GM_TEST(fn_4_12D0, 0, ""), GM_TEST(fn_4_12E0, 0, ""),
    GM_TEST(fn_4_1400, 0, ""), GM_TEST(fn_4_17D0, 0, ""), GM_TEST(fn_4_18D0, 0, ""), GM_TEST(fn_4_19E0, 0, ""),
    GM_TEST(fn_4_1AD0, 0, ""), GM_TEST(fn_4_1D00, 0, ""), GM_TEST(fn_4_2060, 0, ""), GM_TEST(fn_4_2070, 0, ""),
    GM_TEST(fn_4_2750, 0, ""), GM_TEST(fn_4_2CA0, 0, ""), GM_TEST(fn_4_2DD0, 0, ""), GM_TEST(fn_4_2DE0, 0, ""),
    GM_TEST(fn_4_2DF0, 0, ""), GM_TEST(fn_4_2E00, 0, ""), GM_TEST(fn_4_2E10, 0, ""), GM_TEST(fn_4_2E20, 0, ""),
    GM_TEST(fn_4_2E30, 0, ""), GM_TEST(fn_4_2E40, 0, ""), GM_TEST(fn_4_2E50, 0, ""), GM_TEST(fn_4_2E70, 0, ""),
    GM_TEST(fn_4_2F70, 0, ""), GM_TEST(fn_4_3040, 0, ""), GM_TEST(fn_4_3050, 0, ""), GM_TEST(fn_4_3060, 0, ""),
    GM_TEST(fn_4_3070, 0, ""), GM_TEST(fn_4_3080, 0, ""), GM_TEST(fn_4_3090, 0, ""), GM_TEST(fn_4_30A0, 0, ""),
    GM_TEST(fn_4_30C0, 0, ""), GM_TEST(fn_4_30E0, 0, ""), GM_TEST(fn_4_30F0, 0, ""), GM_TEST(fn_4_31A0, 0, ""),
    GM_TEST(fn_4_31B0, 0, ""), GM_TEST(fn_4_31F0, 0, ""), GM_TEST(fn_4_3200, 0, ""), GM_TEST(fn_4_3210, 0, ""),
    GM_TEST(fn_4_32C0, 0, ""), GM_TEST(fn_4_32D0, 0, ""), GM_TEST(fn_4_32E0, 0, ""), GM_TEST(fn_4_3314, 0, ""),
    GM_TEST(fn_4_3330, 0, ""), GM_TEST(fn_4_3340, 0, ""), GM_TEST(fn_4_3350, 0, ""), GM_TEST(fn_4_3360, 0, ""),
    GM_TEST(fn_4_3370, 0, ""), GM_TEST(fn_4_3380, 0, "ii"), GM_TEST(fn_4_33A0, 0, "P"), GM_TEST(fn_4_33C0, 0, ""),
    GM_TEST(fn_4_33D0, 0, ""), GM_TEST(fn_4_33E0, 0, ""), GM_TEST(fn_4_33F0, 0, ""), GM_TEST(fn_4_3400, 0, ""),
    GM_TEST(fn_4_3410, 0, ""), GM_TEST(fn_4_3420, 0, ""), GM_TEST(fn_4_3450, 0, ""), GM_TEST(fn_4_3550, 0, ""),
    GM_TEST(fn_4_3560, 0, ""), GM_TEST(fn_4_3570, 0, ""), GM_TEST(fn_4_3580, 0, ""), GM_TEST(fn_4_3590, 0, ""),
    GM_TEST(fn_4_35A0, 0, ""), GM_TEST(fn_4_35B0, 0, ""), GM_TEST(fn_4_35C0, 0, ""), GM_TEST(fn_4_35D0, 0, "ii"),
    GM_TEST(fn_4_3610, 0, "ii"), GM_TEST(fn_4_3640, 0, "ii"), GM_TEST(fn_4_3670, 0, "ii"), GM_TEST(fn_4_36A0, 0, "i"),
    GM_TEST(fn_4_3720, 0, ""), GM_TEST(fn_4_3730, 0, ""), GM_TEST(fn_4_3740, 0, ""), GM_TEST(fn_4_3750, 0, ""),
    GM_TEST(fn_4_46A0, 0, ""), GM_TEST(fn_4_46B0, 0, ""), GM_TEST(fn_4_46C0, 0, ""), GM_TEST(fn_4_46D0, 0, ""),
    GM_TEST(fn_4_46E0, 0, ""), GM_TEST(fn_4_46F0, 0, ""), GM_TEST(fn_4_4700, 0, ""), GM_TEST(fn_4_4710, 0, ""),
    GM_TEST(fn_4_4720, 0, ""), GM_TEST(fn_4_4730, 0, ""), GM_TEST(fn_4_4740, 0, ""), GM_TEST(fn_4_4750, 0, ""),
    GM_TEST(fn_4_4B80, 0, ""), GM_TEST(fn_4_523C, 0, ""), GM_TEST(fn_4_528C, 0, ""), GM_TEST(fn_4_53D0, 0, ""),
    GM_TEST(fn_4_53E0, 0, ""), GM_TEST(fn_4_5940, 0, ""), GM_TEST(fn_4_5BC0, 0, "Pi"), GM_TEST(fn_4_5C10, 0, ""),
    GM_TEST(fn_4_5DC0, 0, ""), GM_TEST(fn_4_5E00, 0, ""), GM_TEST(fn_4_5E10, 0, ""), GM_TEST(fn_4_5E20, 0, ""),
    GM_TEST(fn_4_5E30, 0, ""), GM_TEST(fn_4_5E40, 0, ""), GM_TEST(fn_4_5E90, 0, ""), GM_TEST(fn_4_5EA0, 0, ""),
    GM_TEST(fn_4_5EB0, 0, ""), GM_TEST(fn_4_6730, 0, ""), GM_TEST(fn_4_6740, 0, ""), GM_TEST(fn_4_6750, 0, ""),
    GM_TEST(fn_4_6760, 0, ""), GM_TEST(fn_4_6770, 0, ""), GM_TEST(fn_4_6780, 0, ""), GM_TEST(fn_4_6790, 0, ""),
    GM_TEST(fn_4_67A0, 0, ""), GM_TEST(fn_4_71F8, 0, ""), GM_TEST(fn_4_7330, 0, ""), GM_TEST(fn_4_7980, 0, ""),
    GM_TEST(fn_4_7BA0, 0, ""), GM_TEST(fn_4_7E70, 0, ""), GM_TEST(fn_4_8090, 0, "i"), GM_TEST(fn_4_80B0, 0, ""),
    GM_TEST(fn_4_8360, 0, ""), GM_TEST(fn_4_8940, 0, ""), GM_TEST(fn_4_8950, 0, ""), GM_TEST(fn_4_8BE0, 0, ""),
    GM_TEST(fn_4_8C80, 0, ""), GM_TEST(fn_4_8F20, 0, ""), GM_TEST(fn_4_90D0, 0, ""), GM_TEST(fn_4_9140, 0, ""),
    GM_TEST(fn_4_9150, 0, ""), GM_TEST(fn_4_9160, 0, ""), GM_TEST(fn_4_9170, 0, ""), GM_TEST(fn_4_9180, 0, ""),
    GM_TEST(fn_4_91B0, 0, ""), GM_TEST(fn_4_91C0, 0, ""), GM_TEST(fn_4_91D0, 0, ""), GM_TEST(fn_4_91E0, 0, ""),
    GM_TEST(fn_4_91F0, 0, ""), GM_TEST(fn_4_9200, 0, ""), GM_TEST(fn_4_9210, 0, ""), GM_TEST(fn_4_9220, 0, ""),
    GM_TEST(fn_4_9C90, 0, ""), GM_TEST(fn_4_9CA0, 0, ""), GM_TEST(fn_4_9CB0, 0, ""), GM_TEST(fn_4_9CC0, 0, ""),
    GM_TEST(fn_4_9CD0, 0, ""), GM_TEST(fn_4_9CE0, 0, ""), GM_TEST(fn_4_9CF0, 0, ""),
};
static void z1_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < Z1_SCRATCH_LEN; a += 4)
        gm_set_u32(Z1_SCRATCH + a, gm_rand() % 2 ? Z1_SCRATCH + (gm_rand() % Z1_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t z1_arg(char k) {
    if (k == 'P') return Z1_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void z1_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("boss01")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { Z1_SCRATCH, Z1_SCRATCH_LEN, Z1_LOWMEM, Z1_LOWMEM_LEN };
    const gm_selftest_t t = { "boss01", z1_tests, (int)(sizeof z1_tests / sizeof *z1_tests), 300, r, 2, z1_randomize, z1_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
