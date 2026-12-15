/* gm_d_enemy_core.c - the enemies' base in the main program: dEn_c (the rest of d_enemy, the death,
 * the states), dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, dEnBoyoMng_c - E2 0x80094E80-0x8009ACA0,
 * 0x8009E670-0x800A2870, 0x800A70B0-0x800A8710, the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_dol-enemy-core.md). The 270 functions there that were recompiled only;
 * the earlier dEn_c natives (gm_d_enemy.c, gm_d_enemy_death.c, gm_d_enemy_carry.c: instance 1's) stay
 * where they are, and their written-but-off entries for these functions are gone (pure deletions).
 *
 * Units (NSMBW-Decomp's slices): d_enemy.cpp 0x80094E80-0x80098350, d_enemy_boss.cpp
 * 0x80098350-0x8009ACA0, dEnBoyoMng_c 0x8009E670-0x8009EAF0 (by use), d_enemy_carry.cpp
 * 0x8009EAF0-0x8009F5F0, dEnCombo_c 0x8009F5F0-0x8009F7C0, d_enemy_death.cpp 0x8009F7C0-0x800A2870,
 * dEnemyMng_c 0x800A70B0-0x800A7DA0 (by use), d_enemy_state.cpp 0x800A7DA0-0x800A8710. The
 * sFStateVirtualID_c<...> template copies in these ranges stay in gm_state_ids.c.
 *
 * Names: the symbol map's (config/symbols.txt), NSMBW-Decomp's where its sources have them (names
 * only, nothing copied); the rest are by address, with what they call ("not read further" lists a
 * function's calls, not a reading of every branch). Field offsets the headers do not name stay
 * numbers.
 *
 * Converted from the recompiled bodies by a script, the branches structured by a second one (no
 * PowerPC-branch gotos: if / else / for, skip flags where the flow does not nest), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */
#define A(i)        GM_ARG(i)

#define EN_SIZE              0x524    /* sizeof(dEn_c) (NSMBW-Decomp: dEnemyCarry_c's fields start at 0x524) */
#define EN_CARRY_SIZE        0x528    /* sizeof(dEnemyCarry_c): dEn_c + mWasDropped, mThrowSpeed (gm_d_enemy_carry.c) */
#define EN_BOSS_SIZE         0x600    /* dEnBoss_c: dEn_c and the boss fields its methods reach (by use: to 0x5F0) */
#define EN_MNG_SIZE          0x160    /* dEnemyMng_c: the fields its methods reach (by use) */
#define BOYO_SIZE            0x40     /* dEnBoyoMng_c (by use) */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define DACTORMNG_C_M_INSTANCE       0x80429D40u /* m_instance__11dActorMng_c */
#define DAPYDEMOMNG_C_MSPINSTANCE    0x80429C94u /* mspInstance__13daPyDemoMng_c */
#define DAPYMNG_C_MACTPLAYERINFO     0x80429CA8u /* mActPlayerInfo__9daPyMng_c */
#define DAUDIO_G_PSNDOBJEMY          0x80429D5Cu /* g_pSndObjEmy__6dAudio */
#define DAUDIO_G_PSNDOBJMAP          0x80429D60u /* g_pSndObjMap__6dAudio */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* ms_Instance_p__14dBgParameter_c */
#define DBG_C_M_BG_P                 0x80429DD0u /* m_bg_p__5dBg_c */
#define DENEMYMNG_C_M_INSTANCE       0x80429F10u /* m_instance__11dEnemyMng_c */
#define DICEINFO_DT                  0x80024C20u /* __dt__8dIceInfoFv */
#define DQUAKE_C_M_INSTANCE          0x8042A008u /* m_instance__8dQuake_c */
#define DSCOREMNG_C_M_INSTANCE       0x8042A050u /* m_instance__11dScoreMng_c */
#define DSCOREMNG_C_SMC_SCORE_X      0x8042CC88u /* smc_SCORE_X__11dScoreMng_c */
#define DSCOREMNG_C_SMC_SCORE_Y      0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c */
#define DSTATEBASE_C_MNOSTATE        0x80377A04u /* mNoState__12dStateBase_c */
#define D_4_5036e15                  0x8042C2C8u /* 4503601774854144 (double) */
#define D_4_5036e15_C2F0             0x8042C2F0u /* 4503601774854144 (double) */
#define D_4_5036e15_C3E8             0x8042C3E8u /* 4503601774854144 (double) */
#define D_802F04A0                   0x802F04A0u /* (rodata, by use) */
#define D_802F04E8                   0x802F04E8u /* (rodata, by use) */
#define D_802F0514                   0x802F0514u /* (rodata, by use) */
#define D_802F0538                   0x802F0538u /* (rodata, by use) */
#define D_802F0560                   0x802F0560u /* (rodata, by use) */
#define D_802F0580                   0x802F0580u /* (rodata, by use) */
#define D_802F05A0                   0x802F05A0u /* (rodata, by use) */
#define D_802F05C0                   0x802F05C0u /* (rodata, by use) */
#define D_802F05E0                   0x802F05E0u /* (rodata, by use) */
#define D_802F0600                   0x802F0600u /* (rodata, by use) */
#define D_802F0620                   0x802F0620u /* (rodata, by use) */
#define D_802F0640                   0x802F0640u /* (rodata, by use) */
#define D_802F0660                   0x802F0660u /* (rodata, by use) */
#define D_802F0680                   0x802F0680u /* (rodata, by use) */
#define D_802F06A0                   0x802F06A0u /* (rodata, by use) */
#define D_802F06C0                   0x802F06C0u /* (rodata, by use) */
#define D_802F0720                   0x802F0720u /* (rodata, by use) */
#define D_802F0740                   0x802F0740u /* (rodata, by use) */
#define D_802F0760                   0x802F0760u /* (rodata, by use) */
#define D_802F0888                   0x802F0888u /* (rodata, by use) */
#define D_802F0898                   0x802F0898u /* (rodata, by use) */
#define D_802F08A8                   0x802F08A8u /* (rodata, by use) */
#define D_80308A40                   0x80308A40u /* (data, by use) */
#define D_80311BB0                   0x80311BB0u /* (data, by use) */
#define D_80311BBC                   0x80311BBCu /* (data, by use) */
#define D_80311BCC                   0x80311BCCu /* (data, by use) */
#define D_80311E60                   0x80311E60u /* (data, by use) */
#define D_80311F88                   0x80311F88u /* (data, by use) */
#define D_80312318                   0x80312318u /* (data, by use) */
#define D_80312398                   0x80312398u /* (data, by use) */
#define D_803125D8                   0x803125D8u /* (data, by use) */
#define D_803130F0                   0x803130F0u /* (data, by use) */
#define D_8031341C                   0x8031341Cu /* (data, by use) */
#define D_80313488                   0x80313488u /* (data, by use) */
#define D_80313498                   0x80313498u /* (data, by use) */
#define D_80313698                   0x80313698u /* (data, by use) */
#define D_80313ED0                   0x80313ED0u /* (data, by use) */
#define D_8035765C                   0x8035765Cu /* (bss, by use) */
#define D_80357680                   0x80357680u /* (bss, by use) */
#define D_803576A8                   0x803576A8u /* (bss, by use) */
#define D_803576B4                   0x803576B4u /* (bss, by use) */
#define D_803576F4                   0x803576F4u /* (bss, by use) */
#define D_80357B28                   0x80357B28u /* (bss, by use) */
#define D_80357B74                   0x80357B74u /* (bss, by use) */
#define D_80357BA8                   0x80357BA8u /* (bss, by use) */
#define D_80357DA8                   0x80357DA8u /* (bss, by use) */
#define D_80357FD0                   0x80357FD0u /* (bss, by use) */
#define D_80357FF8                   0x80357FF8u /* (bss, by use) */
#define D_80358004                   0x80358004u /* (bss, by use) */
#define D_803580C4                   0x803580C4u /* (bss, by use) */
#define D_80358104                   0x80358104u /* (bss, by use) */
#define D_80429F01                   0x80429F01u /* (sbss, by use) */
#define D_80429F02                   0x80429F02u /* (sbss, by use) */
#define D_80429F08                   0x80429F08u /* (sbss, by use) */
#define D_80429F14                   0x80429F14u /* (sbss, by use) */
#define D_80429FB0                   0x80429FB0u /* (sbss, by use) */
#define D_8042BB18                   0x8042BB18u /* (sdata2, by use) */
#define D_8042C1A0                   0x8042C1A0u /* (sdata2, by use) */
#define D_8042C1A4                   0x8042C1A4u /* (sdata2, by use) */
#define D_8042C1B0                   0x8042C1B0u /* (sdata2, by use) */
#define D_8042C218                   0x8042C218u /* (sdata2, by use) */
#define D_8042C2A8                   0x8042C2A8u /* (sdata2, by use) */
#define D_8042C2B0                   0x8042C2B0u /* (sdata2, by use) */
#define D_8042C300                   0x8042C300u /* (sdata2, by use) */
#define D_8042C320                   0x8042C320u /* (sdata2, by use) */
#define D_8042C3D0                   0x8042C3D0u /* (sdata2, by use) */
#define D_8042FBE8                   0x8042FBE8u /* (sbss2, by use) */
#define ENEMYBOUNCEVALUE             0x8042A310u /* EnemyBounceValue */
#define FN_80046470                  0x80046470u /* fn_80046470 (by use) */
#define FN_80046490                  0x80046490u /* fn_80046490 (by use) */
#define FN_8009A960                  0x8009A960u /* fn_8009A960 (by use) */
#define FN_8009F2B0                  0x8009F2B0u /* fn_8009F2B0 (by use) */
#define FN_800A2530                  0x800A2530u /* fn_800A2530 (by use) */
#define F_0                          0x8042C1C8u /* 0f */
#define F_0_2                        0x8042C200u /* 0.200000003f */
#define F_0_2815                     0x8042C1F8u /* 0.281500012f */
#define F_0_5                        0x8042C2BCu /* 0.5f */
#define F_0_5_C1C4                   0x8042C1C4u /* 0.5f */
#define F_0_75                       0x8042C2E4u /* 0.75f */
#define F_0_8125                     0x8042C1FCu /* 0.8125f */
#define F_0_C22C                     0x8042C22Cu /* 0f */
#define F_0_C2B8                     0x8042C2B8u /* 0f */
#define F_0_C2F8                     0x8042C2F8u /* 0f */
#define F_0_C3C0                     0x8042C3C0u /* 0f */
#define F_0_C404                     0x8042C404u /* 0f */
#define F_1                          0x8042C1CCu /* 1f */
#define F_1000                       0x8042C3DCu /* 1000f */
#define F_1200                       0x8042C3F0u /* 1200f */
#define F_1500                       0x8042C3C4u /* 1500f */
#define F_16                         0x8042C3F4u /* 16f */
#define F_1_C228                     0x8042C228u /* 1f */
#define F_1_C2A0                     0x8042C2A0u /* 1f */
#define F_1_C31C                     0x8042C31Cu /* 1f */
#define F_1_C400                     0x8042C400u /* 1f */
#define F_2                          0x8042C1DCu /* 2f */
#define F_24                         0x8042C310u /* 24f */
#define F_2_C2C4                     0x8042C2C4u /* 2f */
#define F_2_C308                     0x8042C308u /* 2f */
#define F_3                          0x8042C220u /* 3f */
#define F_3_5                        0x8042C30Cu /* 3.5f */
#define F_4500                       0x8042C318u /* 4500f */
#define F_480                        0x8042C3D8u /* 480f */
#define F_5500                       0x8042C1D8u /* 5500f */
#define F_5500_C2E0                  0x8042C2E0u /* 5500f */
#define F_6                          0x8042C2C0u /* 6f */
#define F_6000                       0x8042C208u /* 6000f */
#define F_64                         0x8042C3E0u /* 64f */
#define F_6_C2E8                     0x8042C2E8u /* 6f */
#define F_80                         0x8042C3F8u /* 80f */
#define F_8000                       0x8042C3C8u /* 8000f */
#define F_M384                       0x8042C314u /* -384f */
#define F_M6                         0x8042C2ECu /* -6f */
#define MHEAP_GAMEHEAPS              0x80377C48u /* gameHeaps__5mHeap */
#define SNDAUDIOMGR_SINSTANCE        0x8042A488u /* sInstance__11SndAudioMgr */
#define SNDSCENEMGR_SINSTANCE        0x8042A4A8u /* sInstance__11SndSceneMgr */

/* ================================================================== dEn_c (d_enemy.cpp): the enemies' base - collision dispatch, stomps, sounds, eating, kill */

/* 0x800950B0: dEnFumiProc_c::~dEnFumiProc_c - not read further: calls __dl__FPv; virtual calls */
static void en_FumiProc_dt(GM_CTX) {
    I2_FN(0x800950B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(0) = gm_u32(R(3) + 8);
    R(4) = D_80311E60;
    gm_set_u32(R(3) + 0, R(4));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 1;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095104u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80095114, __dl__FPv_802B9280);
    R(3) = R(30);
}

/* 0x80095240: dEn_c::preExecute (the symbols' dEn_c::beforeExecute) - not read further: calls dStageActor_c::beforeExecute, fn_80097E30; uses DQUAKE_C_M_INSTANCE; virtual calls */
static void en_preExecute(GM_CTX) {
    I2_FN(0x80095240u);
    int skip_80095370 = 0;
    R(31) = R(3);
    BL(0x80095258, hle_beforeExecute__13dStageActor_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u8(R(31) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80095288u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x800952A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 336);
                ctx->ctr = R(12);
                { ctx->lr = 0x800952C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
                    R(3) = gm_u32(R(3) + 48);
                    R(0) = R(3) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 536);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800952F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) != 0) {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(4) = 0;
                            R(12) = gm_u32(R(12) + 324);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80095310u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            skip_80095370 = 1;
                        }
                    } else {
                        R(0) = R(3) & 0x4u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 536);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80095330u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(31) + 96);
                                R(3) = R(31);
                                R(4) = 1;
                                R(12) = gm_u32(R(12) + 324);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80095350u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            } else {
                                skip_80095370 = 1;
                            }
                        } else {
                            R(0) = R(3) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(31) + 96);
                                R(3) = R(31);
                                R(12) = gm_u32(R(12) + 532);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80095370u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    }
                }
            }
        }
        R(0) = gm_u8(R(31) + 1074);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + 912);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(31) + 912, R(0));
                R(3) = R(31);
                BL(0x80095398, hle_fn_80097E30);
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(4) = gm_u32(R(31) + 1060);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x800953B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = 0;
            gm_set_u8(R(31) + 1074, R(0));
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 552);
            ctx->ctr = R(12);
            { ctx->lr = 0x8009545Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(31) + 11);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            return;
        }
        R(3) = gm_u8(R(31) + 1292);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(31) + 1292, R(0));
        }
        R(3) = gm_u16(R(31) + 1280);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1280, R(0));
        }
        R(3) = gm_u16(R(31) + 1282);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1282, R(0));
        }
        R(3) = gm_u16(R(31) + 1284);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1284, R(0));
        }
        R(3) = gm_u16(R(31) + 1286);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1286, R(0));
        }
        R(3) = gm_u16(R(31) + 1288);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1288, R(0));
        }
        R(3) = gm_u16(R(31) + 1290);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 552);
            ctx->ctr = R(12);
            { ctx->lr = 0x8009545Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(31) + 11);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            return;
        }
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 1290, R(0));
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 552);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009545Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 11);
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80095520: dEn_c::fumidamageEffect (the symbols' dEn_c::spawnHitEffectAtPosition) - not read further: calls fn_800954D0 */
static void en_fumidamageEffect(GM_CTX) {
    hle_fn_800954D0(ctx, base); return;
}

/* 0x80095530: dEn_c::hipatkEffect (the symbols' dEn_c::doSomethingWithHardHitAndSoftHitEffects) - not read further: calls dEf::createEffect_change */
static void en_hipatkEffect(GM_CTX) {
    R(0) = gm_u32(R(3) + 1276);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(4);
        R(3) = D_80311BCC;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base); return;
        return;
    }
    R(5) = R(4);
    R(3) = D_80311BBC;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base); return;
    R(5) = R(4);
    R(3) = D_80311BCC;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base); return;
}

/* 0x80095580: dEn_c::fumidamageSE (the symbols' dEn_c::playEnemyDownSound2) - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void en_fumidamageSE(GM_CTX) {
    I2_FN(0x80095580u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 8;
    R(4) = R(4) + 172;
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    BL(0x800955A4, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x800955B8, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x800955D0: dEn_c::quakeAction (the symbols' dEn_c::add2ToYSpeed) - not read further: a leaf (its arguments' fields only) */
static void en_quakeAction(GM_CTX) {
    LFS(1, R(3) + 236);
    LFS(0, F_2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 236, 0);
}

/* 0x80095890: dEn_c::checkDispIn (the symbols' dEn_c::_vf218) - not read further: calls Actor_GetVec3WithValuesAdded; uses DBGPARAMETER_C_MS_INSTANCE_P */
static void en_checkDispIn(GM_CTX) {
    I2_FN(0x80095890u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x800958B8, hle_Actor_GetVec3WithValuesAdded);
    LFS(31, sp + 20);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800958C8, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(4, sp + 12);
    LFS(0, R(3) + 56);
    LFS(1, R(3) + 64);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    LFS(2, R(3) + 60);
    LFS(3, R(3) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[3].d);
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
        if (CR_BIT(ctx, 1)) {
            R(3) = 0;
        } else {
            cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[2].d);
            if (!CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[1].d);
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
                return;
            }
            R(3) = 0;
        }
    }
}

/* 0x80095950: dEn_c::normal_collcheck (the symbols' dEn_c::collisionCallback) - not read further: calls fn_80096300; virtual calls */
static void en_normal_collcheck(GM_CTX) {
    I2_FN(0x80095950u);
    R(30) = R(4);
    R(29) = R(3);
    R(31) = gm_u32(R(3) + 4);
    R(28) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(31) + 1074);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, R(0));
        return;
    }
    R(0) = gm_u8(R(28) + 908);
    if (CMPU(R(0), 0x3u) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 228);
        ctx->ctr = R(12);
        { ctx->lr = 0x800959C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, R(0));
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 244);
        ctx->ctr = R(12);
        { ctx->lr = 0x800959F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(31) + 1276);
        R(0) = R(0) & 0x1000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + 176);
            BL(0x80095A14, hle_fn_80096300);
            if (CMPS(R(3), 0) != 0) {
                return;
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 232);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 24);
            gm_set_u32(R(31) + 1076, R(0));
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, R(0));
            return;
        }
        R(0) = gm_u8(R(30) + 44);
        if (CMPU(R(0), 0x1u) == 0) {
            return;
        }
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0x3u) > 0) {
            return;
        }
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        R(0) = gm_u16(R(3) + 1284);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = 5;
        gm_set_u16(R(3) + 1284, R(0));
        R(3) = R(31);
        R(4) = R(29);
        R(12) = gm_u32(R(31) + 96);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 248);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(28) = R(3);
        if (CMPU(R(0), 0x3u) > 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 45);
        if (CMPU(R(0), 0xFu) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(29);
            R(5) = R(30);
            R(12) = gm_u32(R(12) + 340);
            ctx->ctr = R(12);
            { ctx->lr = 0x80095B18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        LFS(1, R(31) + 176);
        R(3) = R(29);
        BL(0x80095B28, hle_fn_80096300);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 236);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 24);
            gm_set_u32(R(31) + 1076, R(0));
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, R(0));
            return;
        }
        R(0) = gm_u8(R(28) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        R(0) = gm_u16(R(3) + 1284);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = 5;
        gm_set_u16(R(3) + 1284, R(0));
        R(3) = R(31);
        R(4) = R(29);
        R(12) = gm_u32(R(31) + 96);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 252);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095BACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(29);
    R(5) = R(30);
    R(12) = gm_u32(R(12) + 240);
    ctx->ctr = R(12);
    { ctx->lr = 0x80095BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(29) + 24);
    gm_set_u32(R(31) + 1076, R(0));
    R(0) = gm_u8(R(29) + 161);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(29) + 161, R(0));
}

/* 0x80095C10: dEn_c::Normal_VsEnHitCheck (the symbols' dEn_c::spriteCollision) - not read further: a leaf (its arguments' fields only) */
static void en_Normal_VsEnHitCheck(GM_CTX) {

}

/* 0x80095C80: dEn_c::Normal_VsYoshiHitCheck (the symbols' dEn_c::yoshiCollision) - not read further: calls fn_800971F0; virtual calls */
static void en_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80095C80u);
    R(30) = R(3);
    R(31) = gm_u32(R(5) + 4);
    R(4) = R(31);
    BL(0x80095CA4, hle_fn_800971F0);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 544);
        ctx->ctr = R(12);
        { ctx->lr = 0x80095CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80096230: dEn_c::hitYoshiEat (the symbols' dEn_c::eatenByYoshiProbably) - not read further: a leaf (its arguments' fields only) */
static void en_hitYoshiEat(GM_CTX) {

}

/* 0x800962A0: dEn_c::getPl_UDflag - not read further: calls fn_80064790 */
static void en_getPl_UDflag(GM_CTX) {
    I2_FN(0x800962A0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 4);
    R(3) = sp + 16;
    LFS(0, R(4) + 0);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x800962C8, hle_fn_80064790);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, sp + 20);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
        return;
    }
    R(3) = 0;
}

/* 0x80096460: (a small deleting destructor) - not read further: calls __dl__FPv */
static void en_96460_dt(GM_CTX) {
    I2_FN(0x80096460u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80096488, __dl__FPv_802B9280);
    R(3) = R(31);
}

/* 0x80096720: dEn_c::MameFumiJumpSet (the symbols' dEn_c::_vf254) - not read further: calls dEn_c::bouncePlayer; uses ENEMYBOUNCEVALUE */
static void en_MameFumiJumpSet(GM_CTX) {
    LFS(1, F_0_2815);
    LFS(0, ENEMYBOUNCEVALUE);
    LFS(3, F_0_8125);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(3) + 236);
    LFS(0, F_0);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    if (!CR_BIT(ctx, 1)) {
        hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
        return;
    }
    LFS(0, F_0_2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x80096760: dEn_c::YoshiFumiJumpSet (the symbols' dEn_c::_vf258) - not read further: calls dEn_c::bouncePlayer; uses ENEMYBOUNCEVALUE */
static void en_YoshiFumiJumpSet(GM_CTX) {
    LFS(1, F_0_2815);
    LFS(0, ENEMYBOUNCEVALUE);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x80096770: dEn_c::YoshiFumiScoreSet (the symbols' dEn_c::_vf25C) - not read further: virtual calls */
static void en_YoshiFumiScoreSet(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 592);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80096780: dEn_c::SpinFumiJumpSet - not read further: virtual calls */
static void en_SpinFumiJumpSet(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 588);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80096790: dEn_c::SpinFumiScoreSet - not read further: virtual calls */
static void en_SpinFumiScoreSet(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 592);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80096A20: dEn_c::spinfumiSE (the symbols' dEn_c::_vf268) - not read further: calls OneofManySoundPlayers, Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void en_spinfumiSE(GM_CTX) {
    I2_FN(0x80096A20u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u8(D_80429F01);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = GM_HA(D_8035765C);
        R(12) = 388;
        R(9) = D_8035765C;
        R(3) = 394;
        R(10) = 389;
        R(8) = 390;
        R(7) = 391;
        R(6) = 392;
        R(5) = 393;
        R(0) = 1;
        gm_set_u32(D_8035765C, R(12));
        gm_set_u32(R(9) + 4, R(10));
        gm_set_u32(R(9) + 8, R(8));
        gm_set_u32(R(9) + 12, R(7));
        gm_set_u32(R(9) + 16, R(6));
        gm_set_u32(R(9) + 20, R(5));
        gm_set_u32(R(9) + 24, R(3));
        gm_set_u32(R(9) + 28, R(3));
        gm_set_u32(R(9) + 32, R(3));
        gm_set_u8(D_80429F01, R(0));
    }
    R(30) = gm_u8(R(4) + 4224);
    R(30) = (uint32_t)(int8_t)R(30);
    if (CMPU(R(30), 0x9u) >= 0) {
        R(30) = 8;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 584);
    ctx->ctr = R(12);
    { ctx->lr = 0x80096AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_80429FB0);
        BL(0x80096AD0, OneofManySoundPlayers_800CE8C0);
    }
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x80096ADC, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80096AEC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = D_8035765C;
    R(3) = R(31);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80096B0C, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80096B30: dEn_c::yoshifumiSE (the symbols' dEn_c::_vf278) - not read further: calls OneofManySoundPlayers, Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void en_yoshifumiSE(GM_CTX) {
    I2_FN(0x80096B30u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u8(D_80429F02);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = GM_HA(D_80357680);
        R(12) = 397;
        R(9) = D_80357680;
        R(3) = 403;
        R(10) = 398;
        R(8) = 399;
        R(7) = 400;
        R(6) = 401;
        R(5) = 402;
        R(0) = 1;
        gm_set_u32(D_80357680, R(12));
        gm_set_u32(R(9) + 4, R(10));
        gm_set_u32(R(9) + 8, R(8));
        gm_set_u32(R(9) + 12, R(7));
        gm_set_u32(R(9) + 16, R(6));
        gm_set_u32(R(9) + 20, R(5));
        gm_set_u32(R(9) + 24, R(3));
        gm_set_u32(R(9) + 28, R(3));
        gm_set_u32(R(9) + 32, R(3));
        gm_set_u8(D_80429F02, R(0));
    }
    R(30) = gm_u8(R(4) + 4224);
    R(30) = (uint32_t)(int8_t)R(30);
    if (CMPU(R(30), 0x9u) >= 0) {
        R(30) = 8;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 584);
    ctx->ctr = R(12);
    { ctx->lr = 0x80096BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_80429FB0);
        BL(0x80096BE0, OneofManySoundPlayers_800CE8C0);
    }
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x80096BEC, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80096BFC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = D_80357680;
    R(3) = R(31);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80096C1C, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80096C40: dEn_c::mamefumiSE (the symbols' dEn_c::playMameStepSound) - not read further: calls Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void en_mamefumiSE(GM_CTX) {
    I2_FN(0x80096C40u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x80096C5C, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80096C6C, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 352;
    R(6) = 0;
    BL(0x80096C80, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80096CA0: dEn_c::fumistepSE - not read further: calls Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void en_fumistepSE(GM_CTX) {
    I2_FN(0x80096CA0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x80096CBC, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80096CCC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 351;
    R(6) = 0;
    BL(0x80096CE0, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80096D00: dEn_c::yoshifumistepSE - not read further: calls Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void en_yoshifumistepSE(GM_CTX) {
    I2_FN(0x80096D00u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x80096D1C, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80096D2C, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 353;
    R(6) = 0;
    BL(0x80096D40, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80096DF0: dEn_c::spinfumiEffect (the symbols' dEn_c::spawnHitEffectAtPositionAgain) - not read further: calls mEf::createEffect */
static void en_spinfumiEffect(GM_CTX) {
    I2_FN(0x80096DF0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(3) = D_80311BB0;
    R(5) = sp + 8;
    R(7) = 0;
    LFS(0, R(4) + 172);
    STFS(sp + 8, 0);
    LFS(0, F_5500);
    LFS(1, R(4) + 176);
    R(4) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80096E30, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80096E40: dEn_c::yoshifumiEffect (the symbols' dEn_c::_vf27C) - not read further: a leaf (its arguments' fields only) */
static void en_yoshifumiEffect(GM_CTX) {

}

/* 0x80096E50: dEn_c::mamefumiEffect (the symbols' dEn_c::_vf274) - not read further: a leaf (its arguments' fields only) */
static void en_mamefumiEffect(GM_CTX) {

}

/* 0x800975F0: dEn_c::EnLavaCheck - not read further: calls dBc_c::checkWater; virtual calls */
static void en_EnLavaCheck(GM_CTX) {
    I2_FN(0x800975F0u);
    gptr sp = gm_frame_sp;
    LFS(0, F_0);
    LFS(1, R(4) + 0);
    R(31) = R(4);
    LFS(2, R(4) + 4);
    R(4) = sp + 8;
    R(30) = R(3);
    STFS(sp + 8, 0);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80097628, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 3) != 0) {
        R(3) = 0;
        return;
    }
    LFS(2, sp + 8);
    LFS(0, F_0);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(30) + 188);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(30) + 176);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 0);
                R(3) = R(30);
                LFS(0, F_6000);
                R(4) = sp + 12;
                STFS(sp + 12, 1);
                LFS(1, F_1);
                STFS(sp + 16, 2);
                STFS(sp + 20, 0);
                R(12) = gm_u32(R(30) + 96);
                R(12) = gm_u32(R(12) + 204);
                ctx->ctr = R(12);
                { ctx->lr = 0x8009768Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = 1;
}

/* 0x80097800: dEn_c::Area_X_check - not read further: calls daPyMng_c::getPlayer; uses DAPYMNG_C_MACTPLAYERINFO */
static void en_Area_X_check(GM_CTX) {
    I2_FN(0x80097800u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    R(31) = 1;
    R(30) = 0;
    R(29) = R(3);
    for (;;) {
        R(3) = R(30);
        BL(0x80097838, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(30) & 0xFFu;
            R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(2, R(3) + 172);
                LFS(0, R(29) + 172);
                LFS(1, R(3) + 180);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[0].d);
                STFS(sp + 8, 2);
                LFS(0, R(3) + 176);
                STFS(sp + 12, 0);
                ctx->f[2].u = ctx->f[3].u & ~0x8000000000000000ull;
                STFS(sp + 16, 1);
                ctx->f[0].d = frsp(ctx->f[2].d);
                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(30) = R(30) + 1;
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x800978C0: dEn_c::Area_XY_check (the symbols' dEn_c::CheckIfPlayerBelow) - not read further: calls daPyMng_c::getPlayer; uses DAPYMNG_C_MACTPLAYERINFO */
static void en_Area_XY_check(GM_CTX) {
    I2_FN(0x800978C0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    R(31) = 1;
    R(30) = 0;
    R(29) = R(3);
    for (;;) {
        R(3) = R(30);
        BL(0x80097904, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(30) & 0xFFu;
            R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(3, R(3) + 172);
                LFS(0, R(29) + 172);
                LFS(1, R(3) + 180);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                LFS(2, R(3) + 176);
                STFS(sp + 8, 3);
                ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                STFS(sp + 12, 2);
                STFS(sp + 16, 1);
                ctx->f[0].d = frsp(ctx->f[0].d);
                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(29) + 176);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                    ctx->f[0].d = frsp(ctx->f[0].d);
                    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        R(30) = R(30) + 1;
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80097B90: dEn_c::slipBound - not read further: virtual calls */
static void en_slipBound(GM_CTX) {
    I2_FN(0x80097B90u);
    R(31) = R(4);
    R(30) = R(3);
    LFS(1, R(4) + 172);
    LFS(0, R(3) + 172);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(31) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(6) = D_8042C218;
    R(0) = cntlzw(R(0));
    R(12) = gm_u32(R(12) + 1020);
    R(0) = rotl32(R(0), 29) & 0x3FCu;
    R(3) = R(31);
    LFS(2, R(6) + R(0));
    R(4) = 1;
    LFS(1, F_3);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80097BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 3;
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(30) + R(0);
    gm_set_u16(R(3) + 1284, R(4));
}

/* 0x80097CB0: dEn_c::setEatTongueOff (the symbols' dEn_c::disableEatIn) - not read further: virtual calls */
static void en_setEatTongueOff(GM_CTX) {
    I2_FN(0x80097CB0u);
    R(31) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097CD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80097D30: dEn_c::setEatSpitOut (the symbols' dEn_c::_vf8C) - not read further: virtual calls */
static void en_setEatSpitOut(GM_CTX) {
    I2_FN(0x80097D30u);
    R(31) = R(4);
    R(30) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(5) = 16;
    R(3) = R(30);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(30) + R(0);
    gm_set_u16(R(4) + 1284, R(5));
    R(0) = gm_u8(R(31) + 840);
    gm_set_u8(R(30) + 840, R(0));
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80358104;
    ctx->ctr = R(12);
    { ctx->lr = 0x80097DD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80097DF0: dEn_c::calcEatInScale - not read further: calls dStageActor_c::_vfAC */
static void en_calcEatInScale(GM_CTX) {
    I2_FN(0x80097DF0u);
    R(31) = R(3);
    BL(0x80097E08, _vfAC__13dStageActor_cFPv_80065A40);
    R(0) = 0;
    gm_set_u32(R(31) + 1144, R(0));
}

/* 0x80097E50: dEn_c::fireballInvalid - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; uses DAUDIO_G_PSNDOBJMAP */
static void en_fireballInvalid(GM_CTX) {
    I2_FN(0x80097E50u);
    gptr sp = gm_frame_sp;
    R(3) = sp + 8;
    R(4) = gm_u32(R(5) + 4);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJMAP);
    R(4) = R(4) + 172;
    BL(0x80097E74, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 614;
    R(6) = 0;
    BL(0x80097E88, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80097F20: dEn_c::setDamage (the symbols' dEn_c::_vf220) - not read further: virtual calls */
static void en_setDamage(GM_CTX) {
    R(12) = gm_u32(R(4) + 96);
    R(0) = R(3);
    R(3) = R(4);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    R(4) = R(0);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80097F70: dEn_c::block_hit_init (the symbols' dEn_c::kill) - not read further: calls fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void en_block_hit_init(GM_CTX) {
    I2_FN(0x80097F70u);
    gptr sp = gm_frame_sp;
    R(28) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(30) = gm_u8(R(3) + 1112);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80097FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(29) = gm_u8(R(3) + 0);
    R(3) = R(28);
    LFS(2, R(28) + 176);
    R(4) = sp + 24;
    LFS(1, R(28) + 172);
    LFS(0, F_5500);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    BL(0x80097FD4, hle_fn_800954D0);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = R(28) + 172;
    BL(0x80097FE4, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80097FF8, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 1;
    R(11) = D_802F04A0;
    R(4) = rotl32(R(30), 2) & 0x3FCu;
    R(10) = gm_u32(R(11) + 4);
    R(3) = D_8042C1B0;
    gm_set_u32(sp + 44, R(10));
    R(5) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 48, R(5));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 20);
    R(6) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 52, R(9));
    R(5) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 68, R(5));
    LFS(2, R(3) + R(4));
    LFS(3, sp + 44);
    LFS(1, sp + 48);
    LFS(0, sp + 52);
    R(10) = gm_u32(R(11) + 0);
    gm_set_u32(sp + 40, R(10));
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 2);
    STFS(R(28) + 1048, 3);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(8));
    gm_set_u32(R(28) + 1064, R(7));
    gm_set_u32(R(28) + 1068, R(6));
    gm_set_u8(R(28) + 1072, R(30));
    gm_set_u8(R(28) + 1073, R(29));
    gm_set_u8(sp + 68, R(30));
    gm_set_u8(sp + 69, R(29));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    STFS(sp + 40, 2);
}

/* 0x800980B0: fn_800980B0 - not read further: virtual calls */
static void en_980b0(GM_CTX) {
    I2_FN(0x800980B0u);
    R(31) = R(3);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x800980D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098108u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x800980F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80098120: fn_80098120 - not read further: a leaf (its arguments' fields only) */
static void en_98120(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80098140: fn_80098140 - not read further: virtual calls */
static void en_98140(GM_CTX) {
    I2_FN(0x80098140u);
    R(31) = R(3);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098180u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + 4;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x800981A0: fn_800981A0 - not read further: virtual calls */
static void en_981a0(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800981C0: fn_800981C0 - not read further: virtual calls */
static void en_981c0(GM_CTX) {
    I2_FN(0x800981C0u);
    R(31) = R(4);
    R(30) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x800981F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    gm_set_u32(R(30) + 12, R(31));
    R(3) = R(30) + 4;
}

/* 0x80098220: fn_80098220 - not read further: a leaf (its arguments' fields only) */
static void en_98220(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80098230: fn_80098230 - not read further: virtual calls */
static void en_98230(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098250: fn_80098250 - not read further: virtual calls */
static void en_98250(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098270: fn_80098270 - not read further: virtual calls */
static void en_98270(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098290: fn_80098290 - not read further: virtual calls */
static void en_98290(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800982B0: fn_800982B0 - not read further: virtual calls */
static void en_982b0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800982D0: fn_800982D0 - not read further: virtual calls */
static void en_982d0(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800982E0: fn_800982E0 - not read further: virtual calls */
static void en_982e0(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800982F0: fn_800982F0 - not read further: virtual calls */
static void en_982f0(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098300: fn_80098300 - not read further: virtual calls */
static void en_98300(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098310: fn_80098310 - not read further: virtual calls */
static void en_98310(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098320: fn_80098320 - not read further: virtual calls */
static void en_98320(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098330: fn_80098330 - not read further: virtual calls */
static void en_98330(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098340: fn_80098340 - not read further: virtual calls */
static void en_98340(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* ================================================================== dEnBoss_c (d_enemy_boss.cpp): the bosses' base - damage, the hit callbacks, the boss death states */

/* 0x80098350: fn_80098350 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_98350(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80098360: fn_80098360 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_98360(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80098370: fn_80098370 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_98370(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80098380: fn_80098380 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_98380(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80098390: fn_80098390 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_98390(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800983A0: fn_800983A0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_983a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800983B0: fn_800983B0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void boss_983b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800983C0: fn_800983C0 - not read further: calls dEn_c::__ct, dHeapAllocator_c::__ct, NMSndObjectBase::__ct, __construct_array, nw4r::snd::SoundActor::SetPlayableSoundCount; uses SNDAUDIOMGR_SINSTANCE, FN_80046470, FN_80046490 */
static void boss_983c0(GM_CTX) {
    I2_FN(0x800983C0u);
    R(29) = R(3);
    BL(0x800983E0, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = D_80311F88;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x800983F4, __ct__16dHeapAllocator_cFv_80069020);
    R(31) = 0;
    gm_set_u32(R(29) + 1344, R(31));
    R(30) = R(29) + 1348;
    R(4) = 0;
    R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    R(3) = R(30);
    R(5) = gm_u32(R(5) + 1468);
    BL(0x80098414, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
    LFS(1, F_1_C228);
    LFS(0, F_0_C22C);
    R(3) = D_80308A40;
    R(5) = GM_HA(FN_80046470);
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30) + 116;
    R(4) = FN_80046470;
    R(5) = FN_80046490;
    STFS(R(30) + 100, 1);
    R(6) = 8;
    R(7) = 6;
    gm_set_u32(R(30) + 104, R(31));
    STFS(R(30) + 108, 1);
    STFS(R(30) + 112, 0);
    BL(0x80098458, __construct_array_802DC9A0);
    R(3) = R(30);
    R(4) = 0;
    R(5) = 4;
    BL(0x80098468, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(3) = 6;
    R(4) = D_80312318;
    R(0) = 1;
    gm_set_u32(R(30) + 84, R(3));
    R(3) = R(29);
    gm_set_u32(R(30) + 88, R(0));
    gm_set_u32(R(30) + 0, R(4));
    gm_set_u16(R(29) + 1520, R(31));
    gm_set_u32(R(29) + 1524, R(31));
    gm_set_u32(R(29) + 1528, R(31));
}

/* 0x800984B0: fn_800984B0 - not read further: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv; uses FN_80046490 */
static void boss_984b0(GM_CTX) {
    I2_FN(0x800984B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(5) = 8;
        R(4) = FN_80046490;
        R(6) = 6;
        R(3) = R(3) + 116;
        BL(0x800984F0, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800984FC, __dt__15NMSndObjectBaseFv_80197380);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x8009850C, __dl__FPv_802B9280);
    R(3) = R(30);
}

/* 0x80098530: fn_80098530 - not read further: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv; uses FN_80046490 */
static void boss_98530(GM_CTX) {
    I2_FN(0x80098530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = 8;
            R(4) = FN_80046490;
            R(6) = 6;
            R(3) = R(3) + 116;
            BL(0x80098574, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80098580, __dt__15NMSndObjectBaseFv_80197380);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80098590, __dl__FPv_802B9280);
    R(3) = R(30);
}

/* 0x800985B0: fn_800985B0 - not read further: calls __destroy_arr, NMSndObjectBase::__dt, dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; uses FN_80046490 */
static void boss_985b0(GM_CTX) {
    I2_FN(0x800985B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4);
    R(29) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 116;
                R(4) = FN_80046490;
                R(5) = 8;
                R(6) = 6;
                BL(0x80098600, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = 0;
                BL(0x8009860C, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
    }
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80098618, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80098624, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) <= 0) {
        R(3) = R(29);
        return;
    }
    R(3) = R(29);
    BL(0x80098634, hle__Z17FreeFromGameHeap1Pv);
    R(3) = R(29);
}

/* 0x80098660: fn_80098660 - not read further: calls fn_80098700; virtual calls */
static void boss_98660(GM_CTX) {
    I2_FN(0x80098660u);
    R(31) = R(3);
    BL(0x80098678, hle_fn_80098700);
    R(0) = 16;
    gm_set_u32(R(31) + 1276, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098694u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 288);
    R(3) = R(31);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(31) + 288, R(0));
    R(4) = D_803576B4;
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x800986BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x800986D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x800986F0: fn_800986F0 - not read further: a leaf (its arguments' fields only) */
static void boss_986f0(GM_CTX) {
    R(3) = 1;
}

/* 0x80098700: fn_80098700 - not read further: calls fn_8016A960, fn_8016A9B0; uses MHEAP_GAMEHEAPS; virtual calls */
static void boss_98700(GM_CTX) {
    I2_FN(0x80098700u);
    R(4) = GM_HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    R(31) = R(3);
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80098734, hle_fn_8016A960);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009875Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1316;
    BL(0x80098764, hle_fn_8016A9B0);
}

/* 0x80098780: fn_80098780 - not read further: a leaf (its arguments' fields only) */
static void boss_98780(GM_CTX) {

}

/* 0x80098790: fn_80098790 - not read further: calls __nw__FUl */
static void boss_98790(GM_CTX) {
    I2_FN(0x80098790u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 1528);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 8;
        BL(0x800987B8, __nw__FUl_802B9210);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(31) + 1528, R(3));
            return;
        }
        R(0) = 18;
        gm_set_u32(R(3) + 4, R(0));
        R(4) = D_80312398;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(31) + 1528, R(3));
    }
}

/* 0x800987F0: fn_800987F0 - not read further: calls __dl__FPv */
static void boss_987f0(GM_CTX) {
    I2_FN(0x800987F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80098818, __dl__FPv_802B9280);
    R(3) = R(31);
}

/* 0x80098830: fn_80098830 - not read further: calls dEn_c::beforeExecute; uses DQUAKE_C_M_INSTANCE; virtual calls */
static void boss_98830(GM_CTX) {
    I2_FN(0x80098830u);
    R(31) = R(3);
    BL(0x80098848, hle_beforeExecute__5dEn_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(31) + 1344);
        if (CMPS(R(3), 0) > 0) {
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 1344, R(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 732);
                ctx->ctr = R(12);
                { ctx->lr = 0x80098884u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 736);
                ctx->ctr = R(12);
                { ctx->lr = 0x8009889Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(0) = gm_u32(R(31) + 1524);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            return;
        }
        R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 48);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 1524, R(0));
        R(3) = 1;
    }
}

/* 0x800988E0: fn_800988E0 - not read further: a leaf (its arguments' fields only) */
static void boss_988e0(GM_CTX) {

}

/* 0x800988F0: fn_800988F0 - not read further: a leaf (its arguments' fields only) */
static void boss_988f0(GM_CTX) {

}

/* 0x80098900: fn_80098900 - not read further: calls dEn_c::afterExecute, dAudio::cvtSndObjctPos, nw4r::snd::SoundActor::GetPlayingSoundCount, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag, nw4r::snd::detail::BasicSound::SetVolume, nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::detail::BasicSound::SetPlayerPriority, nw4r::snd::detail::BasicSound::SetPan; uses SNDAUDIOMGR_SINSTANCE, SNDSCENEMGR_SINSTANCE */
static void boss_98900(GM_CTX) {
    I2_FN(0x80098900u);
    gptr sp = gm_frame_sp;
    int skip_80098A00 = 0;
    int skip_80098A6C = 0;
    R(11) = sp + 80;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(30) = R(3);
    R(31) = R(4);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80098AB8, hle_afterExecute__5dEn_cFi);
        R(11) = sp + 80;
        return;
    }
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    BL(0x80098930, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    LFS(0, sp + 8);
    R(29) = 0;
    STFS(R(30) + 1512, 0);
    LFS(0, sp + 12);
    STFS(R(30) + 1516, 0);
    for (;;) {
        R(4) = R(29);
        R(3) = R(30) + 1348;
        BL(0x80098950, GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi_80275560);
        if (CMPS(R(3), 0) > 0) {
            R(3) = gm_u32(R(30) + 1440);
            R(4) = R(30) + 1448;
            R(5) = R(30) + 1512;
            R(6) = 0;
            BL(0x8009896C, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
            R(28) = R(30);
            R(29) = 0;
            for (;;) {
                R(0) = gm_u32(R(30) + 1432);
                if (CMPU(R(29), R(0)) >= 0) {
                    break;
                }
                GM_LOOP();
                R(4) = gm_u32(R(28) + 1464);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(4) + 156);
                    } else {
                        R(4) = -1;
                    }
                    BL(0x8009899C, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
                    R(27) = ~(R(3) | R(3));
                    R(0) = R(27) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 1464);
                        LFS(1, R(30) + 1448);
                        if (CMPS(R(3), 0) != 0) {
                            R(4) = 0;
                            BL(0x800989C0, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                        } else {
                            skip_80098A00 = 1;
                        }
                    } else {
                        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                        R(0) = gm_u32(R(3) + 20);
                        if (CMPS(R(0), 3) != 0) {
                            if (CMPS(R(0), 2) == 0) {
                                R(0) = gm_u32(R(3) + 16);
                                if (CMPS(R(0), 3) != 0) {
                                    skip_80098A00 = 1;
                                }
                            } else {
                                skip_80098A00 = 1;
                            }
                        }
                        if (!(skip_80098A00)) {
                            R(3) = gm_u32(R(28) + 1464);
                            LFS(1, R(30) + 1448);
                            if (CMPS(R(3), 0) != 0) {
                                R(4) = 0;
                                BL(0x80098A00, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                            }
                        }
                    }
                    skip_80098A00 = 0;
                    R(0) = R(27) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(28) + 1464);
                        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        R(3) = gm_u32(R(3) + 256);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(4) + 156);
                        } else {
                            R(4) = -1;
                        }
                        R(5) = sp + 16;
                        BL(0x80098A30, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                        R(4) = gm_u32(R(30) + 1452);
                        if (CMPS(R(4), 0) < 0) {
                            R(3) = gm_u32(R(28) + 1464);
                            R(0) = gm_u32(sp + 28);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(4) = R(0) + R(4);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x80098A54, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            } else {
                                skip_80098A6C = 1;
                            }
                        } else {
                            R(3) = gm_u32(R(28) + 1464);
                            R(4) = gm_u32(sp + 28);
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x80098A6C, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            }
                        }
                    }
                    skip_80098A6C = 0;
                    R(0) = R(27) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 1464);
                        LFS(1, R(30) + 1460);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x80098A88, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
                        }
                    }
                }
                R(28) = R(28) + 8;
                R(29) = R(29) + 1;
                continue;
            }
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80098AB8, hle_afterExecute__5dEn_cFi);
            R(11) = sp + 80;
            return;
        }
        R(29) = R(29) + 1;
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80098AB8, hle_afterExecute__5dEn_cFi);
    R(11) = sp + 80;
}

/* 0x80098AD0: fn_80098AD0 - not read further: calls dBc_c::isFoot; virtual calls */
static void boss_98ad0(GM_CTX) {
    I2_FN(0x80098AD0u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + 916; R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803576B4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31) + 492;
            BL(0x80098B40, isFoot__5dBc_cFv_80070CB0);
            return;
        }
        R(3) = 0;
    }
}

/* 0x80098B60: fn_80098B60 - not read further: calls dEn_c::playerCollision, usedForDeterminingStatePress_or_playerCollision, fn_80098D90, daPlBase_c::testFlag; virtual calls */
static void boss_98b60(GM_CTX) {
    I2_FN(0x80098B60u);
    int skip_80098C14 = 0;
    R(30) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 820);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80098BB0, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    R(31) = gm_u32(R(30) + 4);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = 2;
    BL(0x80098BCC, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) != 0) {
        if (CMPS(R(3), 3) != 0) {
            if (CMPS(R(3), 0) != 0) {
                return;
            } else {
                skip_80098C14 = 1;
            }
        }
    }
    if (!(skip_80098C14)) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 824);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(4) = gm_u32(R(30) + 4);
        R(3) = R(28);
        BL(0x80098C10, hle_fn_80098D90);
        return;
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80098C24, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    R(3) = R(31);
    R(4) = 63;
    BL(0x80098C30, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPU(R(0), 0x3u) > 0) {
        return;
    }
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = 16;
    R(3) = R(28) + R(0);
    gm_set_u16(R(3) + 1284, R(4));
}

/* 0x80098C90: fn_80098C90 - not read further: a leaf (its arguments' fields only) */
static void boss_98c90(GM_CTX) {
    R(3) = 0;
}

/* 0x80098CA0: fn_80098CA0 - not read further: a leaf (its arguments' fields only) */
static void boss_98ca0(GM_CTX) {
    R(3) = 0;
}

/* 0x80098CB0: fn_80098CB0 - not read further: calls dEn_c::yoshiCollision, usedForDeterminingStatePress_or_playerCollision, dEn_c::playerCollision, fn_80098D90; virtual calls */
static void boss_98cb0(GM_CTX) {
    I2_FN(0x80098CB0u);
    R(31) = R(5);
    R(30) = R(4);
    R(29) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 820);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098CE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80098CFC, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = 0;
        BL(0x80098D14, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80098D64, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                return;
            }
        } else {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 824);
            ctx->ctr = R(12);
            { ctx->lr = 0x80098D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(4) = gm_u32(R(31) + 4);
                R(3) = R(29);
                BL(0x80098D50, hle_fn_80098D90);
            }
        }
    }
}

/* 0x80098D80: BowserDamageKill - not read further: calls dActorMng_c::allEnemyDeath; uses DACTORMNG_C_M_INSTANCE */
static void boss_BowserDamageKill(GM_CTX) {
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(4) = 0;
    allEnemyDeath__11dActorMng_cFi_80066A40(ctx, base); return;
}

/* 0x80098D90: fn_80098D90 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_98d90(GM_CTX) {
    I2_FN(0x80098D90u);
    R(0) = gm_u8(D_8042FBE8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(30) = R(4);
    R(29) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1528);
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(0));
    } else {
        R(31) = gm_u32(R(3) + 1528);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 4);
        R(4) = R(3);
        R(0) = R(0) - R(3);
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80098E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    { ctx->lr = 0x80098E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 844);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098E5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 864);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098E70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 900);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1528);
        R(0) = 0;
        R(3) = R(29);
        gm_set_u32(R(4) + 4, R(0));
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 752);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098EA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(31) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(31);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x80098ECC, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 760);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098EE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 816);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 848);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 860);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098F24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 756);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80098F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80098F70: fn_80098F70 - not read further: a leaf (its arguments' fields only) */
static void boss_98f70(GM_CTX) {

}

/* 0x80098F80: fn_80098F80 - not read further: a leaf (its arguments' fields only) */
static void boss_98f80(GM_CTX) {

}

/* 0x80098F90: fn_80098F90 - not read further: a leaf (its arguments' fields only) */
static void boss_98f90(GM_CTX) {
    R(3) = 40;
}

/* 0x80098FA0: fn_80098FA0 - not read further: a leaf (its arguments' fields only) */
static void boss_98fa0(GM_CTX) {

}

/* 0x80098FB0: fn_80098FB0 - not read further: virtual calls */
static void boss_98fb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1300;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80098FD0: fn_80098FD0 - not read further: calls SndObjctEmy::startSound */
static void boss_98fd0(GM_CTX) {
    R(5) = (uint32_t)(int16_t)R(5);
    startSound__11SndObjctEmyFUlsUl_801978F0(ctx, base); return;
}

/* 0x80098FE0: fn_80098FE0 - not read further: a leaf (its arguments' fields only) */
static void boss_98fe0(GM_CTX) {

}

/* 0x80098FF0: fn_80098FF0 - not read further: a leaf (its arguments' fields only) */
static void boss_98ff0(GM_CTX) {

}

/* 0x80099000: fn_80099000 - not read further: a leaf (its arguments' fields only) */
static void boss_99000(GM_CTX) {

}

/* 0x80099010: fn_80099010 - not read further: a leaf (its arguments' fields only) */
static void boss_99010(GM_CTX) {

}

/* 0x80099020: fn_80099020 - not read further: virtual calls */
static void boss_99020(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1299;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099040: fn_80099040 - not read further: a leaf (its arguments' fields only) */
static void boss_99040(GM_CTX) {

}

/* 0x80099050: fn_80099050 - not read further: a leaf (its arguments' fields only) */
static void boss_99050(GM_CTX) {

}

/* 0x80099060: fn_80099060 - not read further: calls fn_80097E50, daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_99060(GM_CTX) {
    I2_FN(0x80099060u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(12) = gm_u32(R(3) + 96);
    R(31) = R(3);
    R(26) = R(4);
    R(27) = R(5);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = R(26);
        R(5) = R(27);
        BL(0x800990A8, hle_fn_80097E50);
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(30) = gm_u32(R(31) + 1528);
    R(4) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(29) = gm_u32(R(27) + 4);
    R(12) = gm_u32(R(12) + 28);
    R(28) = gm_u32(R(4) + 4);
    ctx->ctr = R(12);
    { ctx->lr = 0x800990D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 4);
    R(4) = R(3);
    R(0) = R(0) - R(3);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 4, R(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x800990FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(D_8042FBE8);
    R(4) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(0));
    }
    if (CMPS(R(4), R(28)) >= 0) {
        R(3) = R(31);
        R(4) = R(26);
        R(5) = R(27);
        BL(0x80099130, hle_fn_80097E50);
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) <= 0) {
        R(4) = gm_u32(R(31) + 1528);
        R(0) = 0;
        R(3) = R(31);
        gm_set_u32(R(4) + 4, R(0));
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 740);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099164u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(31) + 1344, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009917Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 852);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099190u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x800991A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 752);
        ctx->ctr = R(12);
        { ctx->lr = 0x800991B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(28) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x800991D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(28);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x800991E0, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(12) = gm_u32(R(12) + 768);
        ctx->ctr = R(12);
        { ctx->lr = 0x800991F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 816);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009920Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099224u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(31) + 1344, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009923Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099250u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(29);
    R(12) = gm_u32(R(12) + 764);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009927Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 812);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x800992B0: fn_800992B0 - not read further: a leaf (its arguments' fields only) */
static void boss_992b0(GM_CTX) {
    R(3) = 0;
}

/* 0x800992C0: fn_800992C0 - not read further: a leaf (its arguments' fields only) */
static void boss_992c0(GM_CTX) {
    R(3) = 40;
}

/* 0x800992D0: fn_800992D0 - not read further: a leaf (its arguments' fields only) */
static void boss_992d0(GM_CTX) {

}

/* 0x800992E0: fn_800992E0 - not read further: virtual calls */
static void boss_992e0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1304;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099300: fn_80099300 - not read further: a leaf (its arguments' fields only) */
static void boss_99300(GM_CTX) {

}

/* 0x80099310: fn_80099310 - not read further: virtual calls */
static void boss_99310(GM_CTX) {
    I2_FN(0x80099310u);
    R(31) = R(3);
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 1520);
        R(4) = 1302;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80099384u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 1520);
    R(4) = 1303;
    R(12) = gm_u32(R(12) + 48);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80099360u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800993A0: fn_800993A0 - not read further: a leaf (its arguments' fields only) */
static void boss_993a0(GM_CTX) {
    R(3) = 0;
}

/* 0x800993B0: fn_800993B0 - not read further: a leaf (its arguments' fields only) */
static void boss_993b0(GM_CTX) {

}

/* 0x800993C0: fn_800993C0 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_993c0(GM_CTX) {
    I2_FN(0x800993C0u);
    R(31) = R(3);
    R(28) = R(5);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x800993F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        R(30) = gm_u32(R(31) + 1528);
        R(4) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(29) = gm_u32(R(28) + 4);
        R(12) = gm_u32(R(12) + 52);
        R(28) = gm_u32(R(4) + 4);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099428u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(30) + 4);
        R(4) = R(3);
        R(0) = R(0) - R(3);
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099450u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(D_8042FBE8);
        R(4) = gm_u32(R(30) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(31) + 1528);
            R(0) = 0;
            gm_set_u32(R(3) + 4, R(0));
        }
        if (CMPS(R(4), R(28)) >= 0) {
            R(3) = 1;
            return;
        }
        R(3) = gm_u32(R(31) + 1528);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) <= 0) {
            R(4) = gm_u32(R(31) + 1528);
            R(0) = 0;
            R(3) = R(31);
            gm_set_u32(R(4) + 4, R(0));
            R(12) = gm_u32(R(31) + 96);
            R(12) = gm_u32(R(12) + 744);
            ctx->ctr = R(12);
            { ctx->lr = 0x800994A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(31) + 1344, R(3));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + 96);
            R(12) = gm_u32(R(12) + 728);
            ctx->ctr = R(12);
            { ctx->lr = 0x800994BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 856);
            ctx->ctr = R(12);
            { ctx->lr = 0x800994D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 880);
            ctx->ctr = R(12);
            { ctx->lr = 0x800994E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 752);
            ctx->ctr = R(12);
            { ctx->lr = 0x800994F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(30) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099510u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(30);
            R(4) = (uint32_t)(int8_t)R(0);
            BL(0x80099520, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(29);
            R(12) = gm_u32(R(12) + 808);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099538u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 816);
            ctx->ctr = R(12);
            { ctx->lr = 0x8009954Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 744);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099564u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(31) + 1344, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009957Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 856);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099590u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 876);
        ctx->ctr = R(12);
        { ctx->lr = 0x800995A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(29);
        R(12) = gm_u32(R(12) + 804);
        ctx->ctr = R(12);
        { ctx->lr = 0x800995BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x800995D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80099600: fn_80099600 - not read further: a leaf (its arguments' fields only) */
static void boss_99600(GM_CTX) {
    R(3) = 0;
}

/* 0x80099610: fn_80099610 - not read further: a leaf (its arguments' fields only) */
static void boss_99610(GM_CTX) {
    R(3) = 40;
}

/* 0x80099620: fn_80099620 - not read further: a leaf (its arguments' fields only) */
static void boss_99620(GM_CTX) {

}

/* 0x80099630: fn_80099630 - not read further: virtual calls */
static void boss_99630(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1308;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099650: fn_80099650 - not read further: a leaf (its arguments' fields only) */
static void boss_99650(GM_CTX) {

}

/* 0x80099660: fn_80099660 - not read further: virtual calls */
static void boss_99660(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1307;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099680: fn_80099680 - not read further: a leaf (its arguments' fields only) */
static void boss_99680(GM_CTX) {

}

/* 0x80099690: fn_80099690 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_99690(GM_CTX) {
    I2_FN(0x80099690u);
    R(30) = R(5);
    R(29) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 820);
    ctx->ctr = R(12);
    { ctx->lr = 0x800996C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(30) = gm_u32(R(30) + 4);
        R(12) = gm_u32(R(12) + 588);
        R(4) = R(30);
        ctx->ctr = R(12);
        { ctx->lr = 0x800996ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 748);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099700u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(29) + 1344, R(3));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099718u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(31) = gm_u32(R(29) + 1528);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099730u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 4);
        R(4) = R(3);
        R(0) = R(0) - R(3);
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099758u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(D_8042FBE8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(29) + 1528);
            R(0) = 0;
            gm_set_u32(R(3) + 4, R(0));
        }
        R(3) = gm_u32(R(29) + 1528);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) <= 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 844);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099794u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 864);
            ctx->ctr = R(12);
            { ctx->lr = 0x800997A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 900);
            ctx->ctr = R(12);
            { ctx->lr = 0x800997BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(R(29) + 1528);
            R(0) = 0;
            R(3) = R(29);
            gm_set_u32(R(4) + 4, R(0));
            R(12) = gm_u32(R(29) + 96);
            R(12) = gm_u32(R(12) + 752);
            ctx->ctr = R(12);
            { ctx->lr = 0x800997DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(31) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x800997F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(4) = (uint32_t)(int8_t)R(0);
            BL(0x80099804, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(12) = gm_u32(R(12) + 776);
            ctx->ctr = R(12);
            { ctx->lr = 0x8009981Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 816);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099830u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 848);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099848u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 860);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009985Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 772);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099874u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099888u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x800998B0: fn_800998B0 - not read further: virtual calls */
static void boss_998b0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800998C0: fn_800998C0 - not read further: virtual calls */
static void boss_998c0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 756);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800998D0: fn_800998D0 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_998d0(GM_CTX) {
    I2_FN(0x800998D0u);
    R(30) = R(5);
    R(29) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 820);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(30) = gm_u32(R(30) + 4);
        R(12) = gm_u32(R(12) + 588);
        R(4) = R(30);
        ctx->ctr = R(12);
        { ctx->lr = 0x8009992Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 748);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099940u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(29) + 1344, R(3));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099958u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(31) = gm_u32(R(29) + 1528);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099970u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 4);
        R(4) = R(3);
        R(0) = R(0) - R(3);
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099998u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(D_8042FBE8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(29) + 1528);
            R(0) = 0;
            gm_set_u32(R(3) + 4, R(0));
        }
        R(3) = gm_u32(R(29) + 1528);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) <= 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 844);
            ctx->ctr = R(12);
            { ctx->lr = 0x800999D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 864);
            ctx->ctr = R(12);
            { ctx->lr = 0x800999E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 900);
            ctx->ctr = R(12);
            { ctx->lr = 0x800999FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(R(29) + 1528);
            R(0) = 0;
            R(3) = R(29);
            gm_set_u32(R(4) + 4, R(0));
            R(12) = gm_u32(R(29) + 96);
            R(12) = gm_u32(R(12) + 752);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(31) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(4) = (uint32_t)(int8_t)R(0);
            BL(0x80099A44, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(12) = gm_u32(R(12) + 776);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 816);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 848);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 860);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099A9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 772);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80099AF0: fn_80099AF0 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_99af0(GM_CTX) {
    I2_FN(0x80099AF0u);
    R(29) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(30) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(12) + 840);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(29);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1016);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 748);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(29) + 1344, R(3));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(31) = gm_u32(R(29) + 1528);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 4);
        R(4) = R(3);
        R(0) = R(0) - R(3);
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(D_8042FBE8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(29) + 1528);
            R(0) = 0;
            gm_set_u32(R(3) + 4, R(0));
        }
        R(3) = gm_u32(R(29) + 1528);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) <= 0) {
            R(4) = gm_u32(R(29) + 1528);
            R(0) = 0;
            R(3) = R(29);
            gm_set_u32(R(4) + 4, R(0));
            R(12) = gm_u32(R(29) + 96);
            R(12) = gm_u32(R(12) + 752);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(31) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099C18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(4) = (uint32_t)(int8_t)R(0);
            BL(0x80099C28, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 872);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(12) = gm_u32(R(12) + 792);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099C54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 816);
            ctx->ctr = R(12);
            { ctx->lr = 0x80099C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 868);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80099CD0: fn_80099CD0 - not read further: a leaf (its arguments' fields only) */
static void boss_99cd0(GM_CTX) {
    R(3) = 0;
}

/* 0x80099CE0: fn_80099CE0 - not read further: virtual calls */
static void boss_99ce0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099D00: fn_80099D00 - not read further: a leaf (its arguments' fields only) */
static void boss_99d00(GM_CTX) {

}

/* 0x80099D10: fn_80099D10 - not read further: virtual calls */
static void boss_99d10(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099D30: fn_80099D30 - not read further: a leaf (its arguments' fields only) */
static void boss_99d30(GM_CTX) {

}

/* 0x80099D40: fn_80099D40 - not read further: calls daPyDemoMng_c::setBossDownPlayerNo; uses DAPYDEMOMNG_C_MSPINSTANCE; virtual calls */
static void boss_99d40(GM_CTX) {
    I2_FN(0x80099D40u);
    R(0) = 1;
    R(30) = R(3);
    gm_set_u32(R(3) + 1524, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(31) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80099DA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 4);
    R(4) = R(3);
    R(0) = R(0) - R(3);
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 4, R(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(D_8042FBE8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(0));
    }
    R(3) = gm_u32(R(30) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) <= 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(0) = 0;
        R(4) = -1;
        gm_set_u32(R(3) + 4, R(0));
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x80099E08, hle_setBossDownPlayerNo__13daPyDemoMng_cFi);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 752);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 800);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 816);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 892);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 796);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80099E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80099EB0: fn_80099EB0 - not read further: virtual calls */
static void boss_99eb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099ED0: fn_80099ED0 - not read further: a leaf (its arguments' fields only) */
static void boss_99ed0(GM_CTX) {

}

/* 0x80099EE0: fn_80099EE0 - not read further: virtual calls */
static void boss_99ee0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 1520);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099F00: fn_80099F00 - not read further: a leaf (its arguments' fields only) */
static void boss_99f00(GM_CTX) {

}

/* 0x80099F10: fn_80099F10 - not read further: a leaf (its arguments' fields only) */
static void boss_99f10(GM_CTX) {
    R(3) = 0;
}

/* 0x80099F20: fn_80099F20 - not read further: a leaf (its arguments' fields only) */
static void boss_99f20(GM_CTX) {

}

/* 0x80099F30: fn_80099F30 - not read further: a leaf (its arguments' fields only) */
static void boss_99f30(GM_CTX) {

}

/* 0x80099F40: fn_80099F40 - not read further: a leaf (its arguments' fields only) */
static void boss_99f40(GM_CTX) {

}

/* 0x80099F50: fn_80099F50 - not read further: a leaf (its arguments' fields only) */
static void boss_99f50(GM_CTX) {

}

/* 0x80099F60: fn_80099F60 - not read further: a leaf (its arguments' fields only) */
static void boss_99f60(GM_CTX) {

}

/* 0x80099F70: fn_80099F70 - not read further: a leaf (its arguments' fields only) */
static void boss_99f70(GM_CTX) {

}

/* 0x80099F80: fn_80099F80 - not read further: virtual calls */
static void boss_99f80(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099F90: fn_80099F90 - not read further: virtual calls */
static void boss_99f90(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FA0: fn_80099FA0 - not read further: virtual calls */
static void boss_99fa0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FB0: fn_80099FB0 - not read further: virtual calls */
static void boss_99fb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FC0: fn_80099FC0 - not read further: virtual calls */
static void boss_99fc0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FD0: fn_80099FD0 - not read further: virtual calls */
static void boss_99fd0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FE0: fn_80099FE0 - not read further: virtual calls */
static void boss_99fe0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80099FF0: fn_80099FF0 - not read further: virtual calls */
static void boss_99ff0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A000: fn_8009A000 - not read further: virtual calls */
static void boss_9a000(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A010: fn_8009A010 - not read further: virtual calls */
static void boss_9a010(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A020: fn_8009A020 - not read further: virtual calls */
static void boss_9a020(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A030: fn_8009A030 - not read further: virtual calls */
static void boss_9a030(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A040: fn_8009A040 - not read further: virtual calls */
static void boss_9a040(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A050: fn_8009A050 - not read further: virtual calls */
static void boss_9a050(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A060: fn_8009A060 - not read further: virtual calls */
static void boss_9a060(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009A070: fn_8009A070 - not read further: a leaf (its arguments' fields only) */
static void boss_9a070(GM_CTX) {

}

/* 0x8009A080: fn_8009A080 - not read further: a leaf (its arguments' fields only) */
static void boss_9a080(GM_CTX) {

}

/* 0x8009A090: fn_8009A090 - not read further: a leaf (its arguments' fields only) */
static void boss_9a090(GM_CTX) {
    R(3) = 1;
}

/* 0x8009A0A0: fn_8009A0A0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a0a0(GM_CTX) {

}

/* 0x8009A0B0: fn_8009A0B0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a0b0(GM_CTX) {

}

/* 0x8009A0C0: fn_8009A0C0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a0c0(GM_CTX) {
    R(3) = 0;
}

/* 0x8009A0D0: fn_8009A0D0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a0d0(GM_CTX) {
    R(3) = 0;
}

/* 0x8009A0E0: fn_8009A0E0 - not read further: calls fn_80097EA0 */
static void boss_9a0e0(GM_CTX) {
    I2_FN(0x8009A0E0u);
    BL(0x8009A0F0, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x8009A110: fn_8009A110 - not read further: a leaf (its arguments' fields only) */
static void boss_9a110(GM_CTX) {

}

/* 0x8009A120: fn_8009A120 - not read further: calls SndObjctEmy::holdSound */
static void boss_9a120(GM_CTX) {
    holdSound__11SndObjctEmyFUlUl_801977A0(ctx, base); return;
}

/* 0x8009A130: fn_8009A130 - not read further: calls SndObjctEmy::holdSound */
static void boss_9a130(GM_CTX) {
    R(5) = (uint32_t)(int16_t)R(5);
    holdSound__11SndObjctEmyFUlsUl_80197A70(ctx, base); return;
}

/* 0x8009A140: dAudio::SndObjctEmy_c::startSound - not read further: calls SndObjctEmy::startSound */
static void boss_startSound(GM_CTX) {
    startSound__11SndObjctEmyFUlUl_80197650(ctx, base); return;
}

/* 0x8009A150: fn_8009A150 - not read further: a leaf (its arguments' fields only) */
static void boss_9a150(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A160: fn_8009A160 - not read further: a leaf (its arguments' fields only) */
static void boss_9a160(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A170: fn_8009A170 - not read further: a leaf (its arguments' fields only) */
static void boss_9a170(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A180: fn_8009A180 - not read further: a leaf (its arguments' fields only) */
static void boss_9a180(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A190: fn_8009A190 - not read further: a leaf (its arguments' fields only) */
static void boss_9a190(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A1A0: fn_8009A1A0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a1a0(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A1B0: fn_8009A1B0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a1b0(GM_CTX) {
    R(3) = 6;
}

/* 0x8009A1C0: fn_8009A1C0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a1c0(GM_CTX) {
    R(3) = 1;
}

/* 0x8009A1D0: fn_8009A1D0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a1d0(GM_CTX) {
    R(5) = 0x2AAB0000u;
    R(6) = gm_u32(R(3) + 4);
    R(0) = R(5) - 21845;
    R(5) = (uint32_t)(((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32);
    R(0) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(0);
    R(0) = (uint32_t)((int32_t)R(5) * 6);
    R(0) = R(6) - R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 6);
    if ((CR_BIT(ctx, 0))) return;
    R(0) = R(5) + 1;
    R(0) = (uint32_t)((int32_t)R(0) * 6);
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x8009A210: fn_8009A210 - not read further: a leaf (its arguments' fields only) */
static void boss_9a210(GM_CTX) {
    R(4) = 0x2AAB0000u;
    R(5) = gm_u32(R(3) + 4);
    R(0) = R(4) - 21845;
    R(3) = (uint32_t)(((int64_t)(int32_t)R(0) * (int32_t)R(5)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    R(0) = (uint32_t)((int32_t)R(0) * 6);
    R(0) = R(5) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8009A240: fn_8009A240 - not read further: a leaf (its arguments' fields only) */
static void boss_9a240(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(5) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = 1;
    R(4) = (uint32_t)(((int64_t)(int32_t)R(5) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(3), (R(0) & 31)) & 0x1u;
}

/* 0x8009A270: fn_8009A270 - not read further: a leaf (its arguments' fields only) */
static void boss_9a270(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(5) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = 0;
    R(4) = (uint32_t)(((int64_t)(int32_t)R(5) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) return;
    R(3) = 1;
}

/* 0x8009A2A0: fn_8009A2A0 - not read further: a leaf (its arguments' fields only) */
static void boss_9a2a0(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(3) = 0x2AAB0000u;
    R(3) = R(3) - 21845;
    R(0) = R(4) - 1;
    R(3) = (uint32_t)(((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(4) = R(3) + R(0);
    R(0) = R(4) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
    R(0) = R(0) &R(4);
    R(0) = R(3) - R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8009A2E0: fn_8009A2E0 - not read further: calls __dl__FPv */
static void boss_9a2e0(GM_CTX) {
    I2_FN(0x8009A2E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8009A308, __dl__FPv_802B9280);
    R(3) = R(31);
}

/* 0x8009A320: fn_8009A320 - not read further: calls fn_80098350, dStateBase_c::__ct, __register_global_object, fn_80098360, fn_80098370, fn_80098380, fn_80098390, fn_800983A0, fn_800983B0; uses FN_8009A960 */
static void boss_9a320(GM_CTX) {
    I2_FN(0x8009A320u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    R(29) = D_80311F88;
    R(5) = R(29) + 1168;
    R(11) = gm_u32(R(29) + 1168);
    R(4) = R(29) + 1180;
    R(3) = R(29) + 1192;
    R(10) = gm_u32(R(5) + 4);
    R(28) = D_803576A8;
    R(9) = gm_u32(R(5) + 8);
    R(25) = R(29) + 1420;
    R(8) = gm_u32(R(29) + 1180);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1192);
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
    BL(0x8009A3A0, hle_fn_80098350);
    R(26) = R(3);
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x8009A3B0, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    R(25) = gm_u32(sp + 248);
    R(12) = gm_u32(sp + 252);
    R(11) = gm_u32(sp + 256);
    R(30) = D_803125D8;
    R(10) = gm_u32(sp + 236);
    R(31) = GM_HA(FN_8009A960);
    R(9) = gm_u32(sp + 240);
    R(4) = FN_8009A960;
    R(8) = gm_u32(sp + 244);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8009A41C, __register_global_object_802DC780);
    R(5) = R(29) + 1204;
    R(4) = R(29) + 1216;
    R(3) = R(29) + 1228;
    R(11) = gm_u32(R(29) + 1204);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1448;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1216);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1228);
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
    BL(0x8009A478, hle_fn_80098360);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8009A488, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    R(25) = gm_u32(sp + 212);
    R(12) = gm_u32(sp + 216);
    R(4) = FN_8009A960;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8009A4E8, __register_global_object_802DC780);
    R(5) = R(29) + 1240;
    R(4) = R(29) + 1252;
    R(3) = R(29) + 1264;
    R(11) = gm_u32(R(29) + 1240);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1476;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1252);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1264);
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
    BL(0x8009A544, hle_fn_80098370);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x8009A554, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    R(25) = gm_u32(sp + 176);
    R(12) = gm_u32(sp + 180);
    R(4) = FN_8009A960;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8009A5B4, __register_global_object_802DC780);
    R(5) = R(29) + 1276;
    R(4) = R(29) + 1288;
    R(3) = R(29) + 1300;
    R(11) = gm_u32(R(29) + 1276);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1504;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1288);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1300);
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
    BL(0x8009A610, hle_fn_80098380);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x8009A620, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    R(25) = gm_u32(sp + 140);
    R(12) = gm_u32(sp + 144);
    R(4) = FN_8009A960;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8009A680, __register_global_object_802DC780);
    R(5) = R(29) + 1312;
    R(4) = R(29) + 1324;
    R(3) = R(29) + 1336;
    R(11) = gm_u32(R(29) + 1312);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1532;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1324);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1336);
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
    BL(0x8009A6DC, hle_fn_80098390);
    R(25) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x8009A6EC, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    R(26) = gm_u32(sp + 104);
    R(12) = gm_u32(sp + 108);
    R(4) = FN_8009A960;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8009A74C, __register_global_object_802DC780);
    R(5) = R(29) + 1348;
    R(4) = R(29) + 1360;
    R(3) = R(29) + 1372;
    R(11) = gm_u32(R(29) + 1348);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1560;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1360);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1372);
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
    BL(0x8009A7A8, hle_fn_800983A0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x8009A7B8, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    R(27) = gm_u32(sp + 68);
    R(12) = gm_u32(sp + 72);
    R(4) = FN_8009A960;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8009A818, __register_global_object_802DC780);
    R(5) = R(29) + 1384;
    R(4) = R(29) + 1396;
    R(3) = R(29) + 1408;
    R(11) = gm_u32(R(29) + 1384);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 1588;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1396);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1408);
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
    BL(0x8009A874, hle_fn_800983B0);
    R(29) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x8009A884, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    R(27) = gm_u32(sp + 32);
    R(12) = gm_u32(sp + 36);
    R(4) = FN_8009A960;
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
    BL(0x8009A8E4, __register_global_object_802DC780);
    R(11) = sp + 304;
}

/* ================================================================== dEnBoyoMng_c: the squash-and-stretch ("boyon") scale of a bounced-on enemy */

/* 0x8009E730: fn_8009E730 - not read further: a leaf (its arguments' fields only) */
static void boyo_9e730(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x8009E740: fn_8009E740 - not read further: a leaf (its arguments' fields only) */
static void boyo_9e740(GM_CTX) {
    R(3) = D_803576B4;
}

/* 0x8009EA30: dEnBoyoMng_c::begin (the symbols' dEnBoyoMng_c::begin) - not read further: a leaf (its arguments' fields only) */
static void boyo_begin(GM_CTX) {
    LFS(0, F_1_C2A0);
    gm_set_u32(R(3) + 20, R(4));
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 1);
}

/* 0x8009EA50: HandlesOverallScale - not read further: a leaf (its arguments' fields only) */
static void boyo_HandlesOverallScale(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    R(5) = gm_u32(R(3) + 24);
    if (CMPS(R(4), 0) == 0) {
        LFS(0, F_1_C2A0);
        STFS(R(3) + 12, 0);
        LFS(0, R(5) + 220);
        STFS(R(3) + 0, 0);
        LFS(0, R(5) + 224);
        STFS(R(3) + 4, 0);
        LFS(0, R(5) + 228);
        STFS(R(3) + 8, 0);
        return;
    }
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 20, R(0));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 12);
        LFS(0, R(3) + 16);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(3) + 12, 0);
    } else {
        LFS(1, R(3) + 12);
        LFS(0, R(3) + 16);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(R(3) + 12, 0);
    }
    LFS(1, R(3) + 12);
    LFS(0, R(5) + 220);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    STFS(R(3) + 0, 0);
    LFS(0, R(5) + 224);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    STFS(R(3) + 4, 0);
    LFS(0, R(5) + 228);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    STFS(R(3) + 8, 0);
}

/* ================================================================== dEnemyCarry_c (d_enemy_carry.cpp): an enemy the player carries and throws */

/* 0x8009EAF0: fn_8009EAF0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void carry_9eaf0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009EB00: fn_8009EB00 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void carry_9eb00(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009EB10: dEnemyCarry_c::dEnemyCarry_c - not read further: calls dEn_c::__ct */
static void carry_ct(GM_CTX) {
    I2_FN(0x8009EB10u);
    R(31) = R(3);
    BL(0x8009EB28, hle___ct__5dEn_cFv);
    R(3) = R(31);
    R(4) = D_803130F0;
    gm_set_u32(R(31) + 96, R(4));
}

/* 0x8009EB50: dEnemyCarry_c::setThrowSpeed - not read further: a leaf (its arguments' fields only) */
static void carry_setThrowSpeed(GM_CTX) {
    R(0) = gm_u8(R(3) + 1317);
    if (CMPS(R(0), 0) == 0) {
        R(6) = gm_u8(R(3) + 840);
        R(5) = D_8042C2A8;
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        LFS(2, R(5) + R(0));
    } else {
        R(6) = gm_u8(R(3) + 840);
        R(5) = D_8042C2B0;
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        LFS(2, R(5) + R(0));
    }
    LFS(1, R(4) + 232);
    LFS(0, F_0_C2B8);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(6), R(0)) == 0) {
        LFS(0, F_0_5);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    }
    LFS(0, R(3) + 244);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if (CR_BIT(ctx, 0)) {
        if (!CR_BIT(ctx, 1)) {
            ctx->f[0].u = ctx->f[2].u;
        }
        ctx->f[2].u = ctx->f[0].u;
        LFS(0, F_0_C2B8);
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        return;
    }
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_0_C2B8);
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        return;
    }
    if (!CR_BIT(ctx, 0)) {
        ctx->f[0].u = ctx->f[2].u;
        ctx->f[2].u = ctx->f[0].u;
        LFS(0, F_0_C2B8);
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        return;
    }
    ctx->f[2].u = ctx->f[0].u;
    LFS(0, F_0_C2B8);
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
    return;
}

/* 0x8009EBF0: dEnemyCarry_c::setThrowChangeState - not read further: virtual calls */
static void carry_setThrowChangeState(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1316, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80357B74;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009EC10: dEnemyCarry_c::setPutOnChangeState - not read further: virtual calls */
static void carry_setPutOnChangeState(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1316, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80357B74;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009EC30: dEnemyCarry_c::setDeathInfo_CarryBgIn - not read further: virtual calls */
static void carry_setDeathInfo_CarryBgIn(GM_CTX) {
    I2_FN(0x8009EC30u);
    gptr sp = gm_frame_sp;
    R(11) = D_802F04E8;
    R(10) = gm_u32(R(11) + 0);
    R(31) = R(3);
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
    gm_set_u8(sp + 36, R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x8009ECA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    gm_set_u8(R(31) + 1074, R(6));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(5));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(3));
    gm_set_u8(R(31) + 1072, R(0));
    gm_set_u8(R(31) + 1073, R(7));
    gm_set_u8(sp + 37, R(7));
}

/* 0x8009ED10: dEnemyCarry_c::initializeState_Carry - not read further: calls daPyMng_c::getPlayer, dRc_c::setRide */
static void carry_initializeState_Carry(GM_CTX) {
    I2_FN(0x8009ED10u);
    R(31) = R(3);
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8009ED30, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(3) + 4149);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 913, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 913, R(0));
    }
    R(0) = gm_u8(R(31) + 913);
    R(4) = D_8042BB18;
    R(3) = gm_u32(R(31) + 376);
    R(6) = gm_u8(R(4) + R(0));
    R(0) = 9;
    R(5) = R(3) | 0x80u;
    gm_set_u8(R(31) + 487, R(6));
    R(3) = R(31) + 732;
    R(4) = 0;
    gm_set_u8(R(31) + 721, R(6));
    gm_set_u32(R(31) + 376, R(5));
    gm_set_u8(R(31) + 373, R(0));
    BL(0x8009ED88, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = 0;
    gm_set_u8(R(31) + 1316, R(0));
}

/* 0x8009EDB0: dEnemyCarry_c::finalizeState_Carry - not read further: calls daPyMng_c::getPlayer, fn_8012E510, dRc_c::setRide */
static void carry_finalizeState_Carry(GM_CTX) {
    I2_FN(0x8009EDB0u);
    R(30) = R(3);
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8009EDD4, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(30);
    BL(0x8009EDDC, hle_fn_8012E510);
    R(0) = gm_u32(R(30) + 376);
    R(31) = 0;
    gm_set_u8(R(30) + 373, R(31));
    R(3) = R(30) + 732;
    R(0) = R(0) & 0xFFFFFF7Fu;
    R(4) = 0;
    gm_set_u32(R(30) + 376, R(0));
    BL(0x8009EDFC, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = gm_u32(R(30) + 300);
    gm_set_u32(R(30) + 628, R(31));
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(30) + 300, R(0));
}

/* 0x8009EE30: dEnemyCarry_c::executeState_Carry - not read further: calls daPyMng_c::getPlayer, fn_800963B0, fn_8009EC30; virtual calls */
static void carry_executeState_Carry(GM_CTX) {
    I2_FN(0x8009EE30u);
    gptr sp = gm_frame_sp;
    R(30) = R(3);
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8009EE54, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u32(R(30) + 300);
    R(31) = R(3);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 304);
        gm_set_u8(R(30) + 840, R(0));
        R(4) = D_8042C1A4;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(30);
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        gm_set_u16(R(30) + 258, R(0));
        BL(0x8009EE88, hle_fn_800963B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x8009EE9C, hle_fn_8009EC30);
        } else {
            R(4) = gm_u8(R(30) + 840);
            R(0) = 21;
            R(3) = gm_u32(R(30) + 628);
            { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0x43300000u;
                R(3) = D_8042C1A0;
                gm_set_u32(sp + 8, R(0));
                R(0) = gm_u8(R(3) + R(4));
                ctx->f[3].u = ld64(base, D_4_5036e15);
                R(0) = (uint32_t)(int8_t)R(0);
                LFS(1, F_6);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFS(0, R(30) + 172);
                ctx->f[2].u = ld64(base, sp + 8);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(R(30) + 172, 0);
            }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8009EF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(30) + 300);
            R(3) = gm_u8(R(3) + 0);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            gm_set_u8(R(30) + 909, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(4) = R(31);
                R(12) = gm_u32(R(12) + 640);
                ctx->ctr = R(12);
                { ctx->lr = 0x8009EF38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 644);
                ctx->ctr = R(12);
                { ctx->lr = 0x8009EF4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                LFS(1, R(30) + 176);
                R(3) = R(30);
                LFS(0, F_2_C2C4);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                STFS(R(30) + 176, 0);
                R(12) = gm_u32(R(30) + 96);
                R(12) = gm_u32(R(12) + 648);
                ctx->ctr = R(12);
                { ctx->lr = 0x8009EF74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8009EF90: dEnemyCarry_c::initializeState_Throw - not read further: a leaf (its arguments' fields only) */
static void carry_initializeState_Throw(GM_CTX) {
    R(0) = gm_u8(R(3) + 909);
    R(5) = 12;
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(3) + R(0);
    gm_set_u16(R(4) + 1284, R(5));
    R(0) = gm_u8(R(3) + 1316);
    R(4) = gm_u32(R(3) + 376);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) | 0xA0u;
    gm_set_u32(R(3) + 376, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = 9;
    gm_set_u8(R(3) + 373, R(0));
}

/* 0x8009EFD0: dEnemyCarry_c::finalizeState_Throw - not read further: a leaf (its arguments' fields only) */
static void carry_finalizeState_Throw(GM_CTX) {
    R(5) = gm_u32(R(3) + 376);
    R(4) = -161;
    LFS(0, F_0_C2B8);
    R(0) = 0;
    R(4) = R(5) &R(4);
    gm_set_u32(R(3) + 376, R(4));
    gm_set_u8(R(3) + 373, R(0));
    STFS(R(3) + 284, 0);
    STFS(R(3) + 244, 0);
}

/* 0x8009F000: dEnemyCarry_c::executeState_Throw - not read further: a leaf (its arguments' fields only) */
static void carry_executeState_Throw(GM_CTX) {

}

/* 0x8009F010: dEnemyCarry_c::~dEnemyCarry_c - not read further: calls dEn_c::__dt, _Z17FreeFromGameHeap1Pv */
static void carry_dt(GM_CTX) {
    I2_FN(0x8009F010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = 0;
    BL(0x8009F03C, hle___dt__5dEn_cFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x8009F04C, hle__Z17FreeFromGameHeap1Pv);
    R(3) = R(30);
}

/* 0x8009F070: (d_enemy_carry.cpp's static init: the states) - not read further: calls fn_8009EAF0, dStateBase_c::__ct, __register_global_object, fn_8009EB00; uses FN_8009F2B0 */
static void carry_sinit(GM_CTX) {
    I2_FN(0x8009F070u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(29) = D_803130F0;
    R(5) = R(29) + 676;
    R(11) = gm_u32(R(29) + 676);
    R(4) = R(29) + 688;
    R(3) = R(29) + 700;
    R(10) = gm_u32(R(5) + 4);
    R(28) = D_80357B28;
    R(9) = gm_u32(R(5) + 8);
    R(27) = R(29) + 748;
    R(8) = gm_u32(R(29) + 688);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 700);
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
    BL(0x8009F0F0, hle_fn_8009EAF0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8009F100, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    R(27) = gm_u32(sp + 68);
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    R(30) = D_8031341C;
    R(10) = gm_u32(sp + 56);
    R(31) = GM_HA(FN_8009F2B0);
    R(9) = gm_u32(sp + 60);
    R(4) = FN_8009F2B0;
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
    BL(0x8009F16C, __register_global_object_802DC780);
    R(5) = R(29) + 712;
    R(4) = R(29) + 724;
    R(3) = R(29) + 736;
    R(11) = gm_u32(R(29) + 712);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 780;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 724);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 736);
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
    BL(0x8009F1C8, hle_fn_8009EB00);
    R(29) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8009F1D8, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    R(27) = gm_u32(sp + 32);
    R(12) = gm_u32(sp + 36);
    R(4) = FN_8009F2B0;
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
    BL(0x8009F238, __register_global_object_802DC780);
    R(11) = sp + 112;
}

/* ================================================================== dEnCombo_c: the stomp / star / slide combo counters and scores */

/* 0x8009F5F0: dEnCombo_c::calcPlFumiCnt (the symbols' dEnCombo_c::calcPlFumiCnt) - not read further: calls fn_800581B0 */
static void combo_calcPlFumiCnt(GM_CTX) {
    I2_FN(0x8009F5F0u);
    R(4) = 8;
    R(31) = R(3);
    BL(0x8009F60C, hle_fn_800581B0);
    R(3) = gm_u8(R(31) + 4224);
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8009F630: dEnCombo_c::calcPlStarCnt (the symbols' dEnCombo_c::calcPlStarCnt) - not read further: virtual calls */
static void combo_calcPlStarCnt(GM_CTX) {
    I2_FN(0x8009F630u);
    R(4) = 8;
    R(31) = R(3);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1004);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009F658u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009F66Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8009F690: dEnCombo_c::calcPlComboCnt (the symbols' dEnCombo_c::calcPlComboCnt) - not read further: calls fn_80058260 */
static void combo_calcPlComboCnt(GM_CTX) {
    I2_FN(0x8009F690u);
    R(4) = 8;
    R(31) = R(3);
    BL(0x8009F6AC, hle_fn_80058260);
    R(3) = gm_u8(R(31) + 4226);
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8009F6F0: dEnCombo_c::getQuakeScore (the symbols' dEnCombo_c::getQuakeScore) - not read further: a leaf (its arguments' fields only) */
static void combo_getQuakeScore(GM_CTX) {
    if (CMPS(R(4), 8) <= 0) {
        R(3) = R(4);
        return;
    }
    R(4) = 8;
    R(3) = R(4);
}

/* 0x8009F710: dEnCombo_c::getComboScore (the symbols' dEnCombo_c::getComboScore) - not read further: a leaf (its arguments' fields only) */
static void combo_getComboScore(GM_CTX) {
    if (CMPS(R(4), 0) < 0) {
        R(3) = -1;
        return;
    }
    if (CMPU(R(4), 0x9u) >= 0) {
        R(4) = 8;
    }
    R(0) = gm_u32(R(3) + 0);
    R(3) = -1;
    if (CMPS(R(0), 1) == 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = D_802F0514;
        R(3) = gm_u32(R(3) + R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = D_802F0538;
        R(3) = gm_u32(R(3) + R(0));
        return;
    }
    return;
}

/* 0x8009F770: dEnCombo_c::setComboScore? (combo, actor, score, player) - not read further: calls dScoreMng_c::ScoreSet, fn_800E22F0; uses DSCOREMNG_C_M_INSTANCE, DSCOREMNG_C_SMC_SCORE_X, DSCOREMNG_C_SMC_SCORE_Y */
static void combo_setComboScore(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if ((CR_BIT(ctx, 0))) return;
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0(ctx, base); return;
        R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        fn_800E22F0(ctx, base); return;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        fn_800E22F0(ctx, base); return;
        return;
    }
    return;
}

/* ================================================================== dEn_c (d_enemy_death.cpp): the hit callbacks and the death states */

/* 0x8009F7C0: fn_8009F7C0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f7c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F7D0: fn_8009F7D0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f7d0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F7E0: fn_8009F7E0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f7e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F7F0: fn_8009F7F0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f7f0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F800: fn_8009F800 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f800(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F810: fn_8009F810 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f810(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F820: fn_8009F820 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f820(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F830: fn_8009F830 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void death_9f830(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009F840: dEn_c::hitCallback_Star (the symbols' dEn_c::collisionCat3_StarPower) - not read further: calls fn_80064A30, fn_800954D0, fn_80065B80, dEnCombo_c::calcPlStarCnt, dEnCombo_c::getComboScore; virtual calls */
static void death_hitCallback_Star(GM_CTX) {
    I2_FN(0x8009F840u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(28) = gm_u32(R(5) + 4);
    R(30) = R(3);
    LFS(1, R(3) + 172);
    R(27) = R(4);
    LFS(0, R(3) + 208);
    LFS(3, R(28) + 172);
    LFS(2, R(28) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x8009F87C, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009F894u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(29) = gm_u8(R(3) + 0);
    R(3) = R(30);
    LFS(1, R(27) + 148);
    R(4) = sp + 16;
    LFS(2, R(27) + 144);
    LFS(0, F_5500_C2E0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8009F8C4, hle_fn_800954D0);
    R(0) = gm_u32(R(30) + 1296);
    R(27) = 0;
    if (CMPS(R(0), 2) == 0) {
        R(27) = 1;
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009F8ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(27);
    R(4) = (uint32_t)(int8_t)R(3);
    R(0) = R(0) |R(27);
    R(3) = R(28);
    R(5) = rotl32(R(0), 1) & 0x1u;
    BL(0x8009F904, hle_fn_80065B80);
    R(3) = R(28);
    BL(0x8009F90C, hle_calcPlStarCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(30) + 1296;
    BL(0x8009F918, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F0560;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(31), 2) & 0x3FCu;
    gm_set_u32(sp + 36, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 40, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 44, R(9));
    R(10) = gm_u32(R(11) + 0);
    R(6) = gm_u32(R(11) + 28);
    R(11) = sp + 96;
    gm_set_u32(sp + 60, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 36);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 1074, R(0));
    STFS(R(30) + 1044, 2);
    STFS(R(30) + 1048, 3);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(8));
    gm_set_u32(R(30) + 1068, R(7));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(29));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    STFS(sp + 32, 2);
    gm_set_u8(sp + 60, R(31));
    gm_set_u8(sp + 61, R(29));
}

/* 0x8009F9D0: dEn_c::hitCallback_Cannon (the symbols' dEn_c::collisionCat11_PipeCannon) - not read further: calls fn_80064A30, fn_800954D0, fn_80065B80, dEnCombo_c::calcPlComboCnt, dEnCombo_c::getComboScore; virtual calls */
static void death_hitCallback_Cannon(GM_CTX) {
    I2_FN(0x8009F9D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(28) = gm_u32(R(5) + 4);
    R(30) = R(3);
    LFS(1, R(3) + 172);
    R(27) = R(4);
    LFS(0, R(3) + 208);
    LFS(3, R(28) + 172);
    LFS(2, R(28) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x8009FA0C, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009FA24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(29) = gm_u8(R(3) + 0);
    R(3) = R(30);
    LFS(1, R(27) + 148);
    R(4) = sp + 16;
    LFS(2, R(27) + 144);
    LFS(0, F_5500_C2E0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8009FA54, hle_fn_800954D0);
    R(0) = gm_u32(R(30) + 1296);
    R(3) = 0;
    if (CMPS(R(0), 2) == 0) {
        R(3) = 1;
    }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(4) = gm_u8(R(28) + 4226);
    R(0) = R(0) |R(3);
    R(3) = R(28);
    R(4) = (uint32_t)(int8_t)R(4);
    R(5) = rotl32(R(0), 1) & 0x1u;
    BL(0x8009FA84, hle_fn_80065B80);
    R(3) = R(28);
    BL(0x8009FA8C, hle_calcPlComboCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(30) + 1296;
    BL(0x8009FA98, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F0580;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(31), 2) & 0x3FCu;
    gm_set_u32(sp + 36, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 40, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 44, R(9));
    R(10) = gm_u32(R(11) + 0);
    R(6) = gm_u32(R(11) + 28);
    R(11) = sp + 96;
    gm_set_u32(sp + 60, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 36);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 1074, R(0));
    STFS(R(30) + 1044, 2);
    STFS(R(30) + 1048, 3);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(8));
    gm_set_u32(R(30) + 1068, R(7));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(29));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    STFS(sp + 32, 2);
    gm_set_u8(sp + 60, R(31));
    gm_set_u8(sp + 61, R(29));
}

/* 0x8009FB50: dEn_c::hitCallback_Slip (the symbols' dEn_c::collisionCat5_Mario) - not read further: calls fn_80064A30, fn_800954D0, dEnCombo_c::calcPlComboCnt, dEnCombo_c::getComboScore; virtual calls */
static void death_hitCallback_Slip(GM_CTX) {
    I2_FN(0x8009FB50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(30) = gm_u32(R(5) + 4);
    R(27) = R(3);
    LFS(1, R(3) + 172);
    R(28) = R(4);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x8009FB8C, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(29) = R(3) & 0xFFu;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009FBA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(31) = gm_u8(R(3) + 0);
    R(3) = R(27);
    LFS(1, R(28) + 148);
    R(4) = sp + 16;
    LFS(2, R(28) + 144);
    LFS(0, F_5500_C2E0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8009FBD4, hle_fn_800954D0);
    R(12) = gm_u32(R(27) + 96);
    R(3) = R(27);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 352);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009FBECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8009FBF4, hle_calcPlComboCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(27) + 1296;
    BL(0x8009FC00, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F05A0;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(29), 2) & 0x3FCu;
    gm_set_u32(sp + 36, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 40, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 44, R(9));
    R(10) = gm_u32(R(11) + 0);
    R(6) = gm_u32(R(11) + 28);
    R(11) = sp + 96;
    gm_set_u32(sp + 60, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 36);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(R(27) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(27) + 1074, R(0));
    STFS(R(27) + 1044, 2);
    STFS(R(27) + 1048, 3);
    STFS(R(27) + 1052, 1);
    STFS(R(27) + 1056, 0);
    gm_set_u32(R(27) + 1060, R(8));
    gm_set_u32(R(27) + 1068, R(7));
    gm_set_u8(R(27) + 1072, R(29));
    gm_set_u8(R(27) + 1073, R(31));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    STFS(sp + 32, 2);
    gm_set_u8(sp + 60, R(29));
    gm_set_u8(sp + 61, R(31));
}

/* 0x8009FCC0: dEn_c::hitCallback_PenguinSlide (the symbols' dEn_c::collisionCatA_PenguinMario) - not read further: virtual calls */
static void death_hitCallback_PenguinSlide(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 260);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8009FCE0: dEn_c::hitCallback_WireNet (the symbols' dEn_c::collisionCat8_FencePunch) - not read further: calls fn_80064A30, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound, dEnCombo_c::getDamageScore; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void death_hitCallback_WireNet(GM_CTX) {
    I2_FN(0x8009FCE0u);
    gptr sp = gm_frame_sp;
    R(30) = R(3);
    R(28) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(28) + 172);
    LFS(2, R(28) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x8009FD20, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009FD38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(29) = gm_u8(R(3) + 0);
    R(3) = sp + 8;
    R(28) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(4) = R(30) + 172;
    BL(0x8009FD4C, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x8009FD60, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(3) = D_8042C1B0;
    LFS(1, F_0_75);
    LFS(0, R(3) + R(0));
    R(10) = GM_HA(D_802F05C0);
    R(10) = D_802F05C0; R(0) = gm_u32(R(10));
    R(3) = R(30) + 1296;
    gm_set_u32(sp + 16, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    R(9) = gm_u32(R(10) + 4);
    R(8) = gm_u32(R(10) + 8);
    R(7) = gm_u32(R(10) + 12);
    R(6) = gm_u32(R(10) + 16);
    R(5) = gm_u32(R(10) + 20);
    R(4) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 20, R(9));
    gm_set_u32(sp + 24, R(8));
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(5));
    gm_set_u32(sp + 40, R(4));
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 16, 0);
    BL(0x8009FDC8, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 20);
    R(5) = 1;
    LFS(3, sp + 16);
    LFS(1, sp + 24);
    LFS(0, sp + 28);
    R(4) = gm_u32(sp + 32);
    R(0) = gm_u32(sp + 40);
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(sp + 36, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 1074, R(5));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(4));
    gm_set_u32(R(30) + 1068, R(0));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(29));
    gm_set_u8(sp + 44, R(31));
    gm_set_u8(sp + 45, R(29));
}

/* 0x8009FE40: dEn_c::hitCallback_Large (the symbols' dEn_c::_vf108) - not read further: calls fn_80064A30, dEnCombo_c::getDamageScore; virtual calls */
static void death_hitCallback_Large(GM_CTX) {
    I2_FN(0x8009FE40u);
    gptr sp = gm_frame_sp;
    R(30) = R(3);
    R(29) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(29) + 172);
    LFS(2, R(29) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x8009FE7C, hle_fn_80064A30);
    R(12) = gm_u32(R(29) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8009FE94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0x43300000u;
    R(4) = D_8042C1A0;
    gm_set_u32(sp + 40, R(0));
    R(0) = gm_u8(R(4) + R(31));
    LFS(1, R(29) + 232);
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(0, R(30) + 232);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[3].u = ld64(base, D_4_5036e15_C2F0);
    ctx->f[2].u = ld64(base, sp + 40);
    LFS(0, F_6_C2E8);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    R(29) = gm_u8(R(3) + 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if (CR_BIT(ctx, 1)) {
        ctx->f[2].u = ctx->f[0].u;
    } else {
        LFS(0, F_M6);
        cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
        if (CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    R(10) = GM_HA(D_802F05E0);
    R(10) = D_802F05E0; R(0) = gm_u32(R(10));
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30) + 1296;
    R(9) = gm_u32(R(10) + 4);
    R(8) = gm_u32(R(10) + 8);
    R(7) = gm_u32(R(10) + 12);
    R(6) = gm_u32(R(10) + 16);
    R(5) = gm_u32(R(10) + 20);
    R(4) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 12, R(9));
    gm_set_u32(sp + 16, R(8));
    gm_set_u32(sp + 20, R(7));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u32(sp + 36, R(0));
    STFS(sp + 8, 2);
    BL(0x8009FF48, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 12);
    R(5) = 1;
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(4) = gm_u32(sp + 24);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(sp + 28, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 1074, R(5));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(4));
    gm_set_u32(R(30) + 1068, R(0));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(29));
    gm_set_u8(sp + 36, R(31));
    gm_set_u8(sp + 37, R(29));
}

/* 0x8009FFD0: dEn_c::hitCallback_Spin (the symbols' dEn_c::collisionCatD_Drill) - not read further: calls fn_80064A30, dEnCombo_c::calcPlFumiCnt, dEnCombo_c::getComboScore; virtual calls */
static void death_hitCallback_Spin(GM_CTX) {
    I2_FN(0x8009FFD0u);
    gptr sp = gm_frame_sp;
    R(28) = R(3);
    R(30) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x800A0010, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(29) = R(3) & 0xFFu;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 96);
    R(31) = gm_u8(R(3) + 0);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 356);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0040u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 172);
    R(3) = R(28);
    LFS(1, R(30) + 176);
    R(4) = sp + 16;
    LFS(0, F_5500_C2E0);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(28) + 96);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 524);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x800A0080, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(28) + 1296;
    BL(0x800A008C, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F0600;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(29), 2) & 0x3FCu;
    gm_set_u32(sp + 36, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 40, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 44, R(9));
    R(6) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 60, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 36);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    R(10) = gm_u32(R(11) + 0);
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(R(28) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 2);
    STFS(R(28) + 1048, 3);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(8));
    gm_set_u32(R(28) + 1068, R(7));
    gm_set_u8(R(28) + 1072, R(29));
    gm_set_u8(R(28) + 1073, R(31));
    gm_set_u8(sp + 61, R(31));
    gm_set_u8(sp + 60, R(29));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    STFS(sp + 32, 2);
}

/* 0x800A0150: dEn_c::hitCallback_HipAttk (the symbols' dEn_c::collisionCat7_GroundPound) - not read further: calls fn_80064A30, dEnCombo_c::calcPlFumiCnt, dEnCombo_c::getComboScore; virtual calls */
static void death_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x800A0150u);
    gptr sp = gm_frame_sp;
    R(28) = R(3);
    R(30) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x800A0190, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(29) = R(3) & 0xFFu;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A01A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 96);
    R(31) = gm_u8(R(3) + 0);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 344);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A01C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 172);
    R(3) = R(28);
    LFS(1, R(30) + 176);
    R(4) = sp + 16;
    LFS(0, F_5500_C2E0);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(28) + 96);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 524);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A01F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x800A0200, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(28) + 1296;
    BL(0x800A020C, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F0620;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(29), 2) & 0x3FCu;
    gm_set_u32(sp + 36, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 40, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 44, R(9));
    R(6) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 60, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 36);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    R(10) = gm_u32(R(11) + 0);
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(R(28) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 2);
    STFS(R(28) + 1048, 3);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(8));
    gm_set_u32(R(28) + 1068, R(7));
    gm_set_u8(R(28) + 1072, R(29));
    gm_set_u8(R(28) + 1073, R(31));
    gm_set_u8(sp + 61, R(31));
    gm_set_u8(sp + 60, R(29));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    STFS(sp + 32, 2);
}

/* 0x800A02D0: dEn_c::hitCallback_YoshiHipAttk (the symbols' dEn_c::collisionCat7_GroundPoundYoshi) - not read further: calls fn_80064A30, dEnCombo_c::calcPlFumiCnt, dEnCombo_c::getComboScore, dScoreMng_c::ScoreSet, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound, fn_800A0FB0; uses DSCOREMNG_C_M_INSTANCE, DSCOREMNG_C_SMC_SCORE_X, DSCOREMNG_C_SMC_SCORE_Y, DAUDIO_G_PSNDOBJEMY; virtual calls */
static void death_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x800A02D0u);
    gptr sp = gm_frame_sp;
    R(29) = R(3);
    R(30) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x800A030C, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0320u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(31) = gm_u8(R(3) + 0);
    R(3) = R(30);
    BL(0x800A032C, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(29) + 1296;
    BL(0x800A0338, hle_getComboScore__10dEnCombo_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(31), 0x4u) < 0) {
            R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
            R(4) = R(29);
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(6) = R(31);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x800A0364, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x800A0374, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 404;
    R(6) = 0;
    BL(0x800A0388, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(29);
    R(4) = R(30);
    BL(0x800A0394, hle_fn_800A0FB0);
    R(3) = 1;
}

/* 0x800A03C0: dEn_c::hitCallback_YoshiBullet (the symbols' dEn_c::collisionCat13_Hammer) - not read further: calls fn_80064A30, fn_800954D0, Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin, dEnCombo_c::getDamageScore; uses DACTORMNG_C_M_INSTANCE; virtual calls */
static void death_hitCallback_YoshiBullet(GM_CTX) {
    I2_FN(0x800A03C0u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(28) = R(4);
    R(30) = gm_u32(R(5) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x800A0404, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(29) = R(3) & 0xFFu;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A041Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(30) = gm_u8(R(3) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0434u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + 148);
    R(3) = R(31);
    LFS(2, R(28) + 144);
    R(4) = sp + 20;
    LFS(0, F_5500_C2E0);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x800A0458, hle_fn_800954D0);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800A0464, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(5) = R(29);
    R(4) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x800A047C, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(5) = GM_HA(D_802F0640);
    R(5) = D_802F0640; R(3) = gm_u32(R(5));
    gm_set_u32(sp + 32, R(3));
    R(11) = gm_u32(R(5) + 4);
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(9) = gm_u32(R(5) + 12);
    R(3) = R(31) + 1296;
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    LFS(0, R(4) + R(0));
    gm_set_u32(sp + 36, R(11));
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(sp + 44, R(9));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(5));
    STFS(sp + 32, 0);
    BL(0x800A04DC, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 36);
    R(5) = 1;
    LFS(3, sp + 32);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    R(4) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 56);
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(31) + 1074, R(5));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(4));
    gm_set_u32(R(31) + 1068, R(0));
    gm_set_u8(R(31) + 1072, R(29));
    gm_set_u8(R(31) + 1073, R(30));
    gm_set_u8(sp + 60, R(29));
    gm_set_u8(sp + 61, R(30));
}

/* 0x800A0550: dEn_c::hitCallback_YoshiFire (the symbols' dEn_c::collisionCat14_YoshiFire) - not read further: calls Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin, fn_800954D0, fn_80065B80, dEnCombo_c::getComboScore; uses DACTORMNG_C_M_INSTANCE; virtual calls */
static void death_hitCallback_YoshiFire(GM_CTX) {
    I2_FN(0x800A0550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(28) = gm_u32(R(5) + 4);
    R(29) = R(3);
    LFS(0, F_0_C2F8);
    R(27) = R(4);
    LFS(1, R(28) + 232);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = R(29);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = sp + 28;
    R(0) = cntlzw(R(0));
    R(31) = rotl32(R(0), 27) & 0xFFu;
    BL(0x800A059C, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(5) = R(31);
    R(4) = sp + 28;
    R(6) = 1;
    R(7) = 0;
    BL(0x800A05B4, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A05C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(30) = gm_u8(R(3) + 0);
    R(3) = R(29);
    LFS(1, R(27) + 148);
    R(4) = sp + 16;
    LFS(2, R(27) + 144);
    LFS(0, F_5500_C2E0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x800A05F8, hle_fn_800954D0);
    R(0) = gm_u32(R(29) + 1296);
    R(3) = 0;
    if (CMPS(R(0), 2) == 0) {
        R(3) = 1;
    }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(4) = gm_u32(R(28) + 308);
    R(0) = R(0) |R(3);
    R(3) = R(28);
    R(5) = rotl32(R(0), 1) & 0x1u;
    BL(0x800A0624, hle_fn_80065B80);
    R(3) = gm_u32(R(28) + 308);
    R(0) = R(3) + 1;
    gm_set_u32(R(28) + 308, R(0));
    if (CMPS(R(0), 8) >= 0) {
        R(0) = 8;
        gm_set_u32(R(28) + 308, R(0));
    }
    R(4) = gm_u32(R(28) + 308);
    R(3) = R(29) + 1296;
    BL(0x800A064C, hle_getComboScore__10dEnCombo_cFi);
    R(11) = D_802F0660;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(31), 2) & 0x3FCu;
    gm_set_u32(sp + 44, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    gm_set_u32(sp + 48, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 52, R(9));
    R(10) = gm_u32(R(11) + 0);
    R(6) = gm_u32(R(11) + 28);
    R(11) = sp + 96;
    gm_set_u32(sp + 68, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 44);
    LFS(1, sp + 48);
    LFS(0, sp + 52);
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(sp + 60, R(3));
    R(3) = 1;
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 2);
    STFS(R(29) + 1048, 3);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(8));
    gm_set_u32(R(29) + 1068, R(7));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(30));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 64, R(7));
    STFS(sp + 40, 2);
    gm_set_u8(sp + 68, R(31));
    gm_set_u8(sp + 69, R(30));
}

/* 0x800A0700: dEn_c::hitCallback_Shell (the symbols' dEn_c::collisionCat9_RollingObject) - not read further: calls fn_80064A30, fn_800954D0, fn_80065B80, dEnCombo_c::getComboScore, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void death_hitCallback_Shell(GM_CTX) {
    I2_FN(0x800A0700u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(28) = gm_u32(R(5) + 4);
    R(29) = R(3);
    LFS(1, R(3) + 172);
    R(27) = R(4);
    LFS(0, R(3) + 208);
    LFS(3, R(28) + 172);
    LFS(2, R(28) + 208);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    BL(0x800A073C, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(30) = gm_u8(R(3) + 0);
    R(3) = R(29);
    LFS(1, R(27) + 148);
    R(4) = sp + 24;
    LFS(2, R(27) + 144);
    LFS(0, F_5500_C2E0);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x800A0784, hle_fn_800954D0);
    cr_cmp_u(ctx, 0, R(30), 0x3u);
    R(27) = -1;
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(29) + 1296);
        R(3) = 0;
        if (CMPS(R(0), 2) == 0) {
            R(3) = 1;
        }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = gm_u32(R(28) + 308);
        R(0) = R(0) |R(3);
        R(3) = R(28);
        R(5) = rotl32(R(0), 1) & 0x1u;
        BL(0x800A07BC, hle_fn_80065B80);
        R(3) = gm_u32(R(28) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(28) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(28) + 308, R(0));
        }
        R(4) = gm_u32(R(28) + 308);
        R(3) = R(29) + 1296;
        BL(0x800A07E4, hle_getComboScore__10dEnCombo_cFi);
        R(27) = R(3);
    } else {
        R(28) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x800A07FC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x800A0810, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(11) = D_802F0680;
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(5) = rotl32(R(31), 2) & 0x3FCu;
    gm_set_u32(sp + 44, R(10));
    R(4) = D_8042C1B0;
    R(6) = gm_u32(R(11) + 8);
    R(3) = 1;
    gm_set_u32(sp + 48, R(6));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 52, R(9));
    R(10) = gm_u32(R(11) + 0);
    R(6) = gm_u32(R(11) + 28);
    R(11) = sp + 96;
    gm_set_u32(sp + 68, R(6));
    LFS(2, R(4) + R(5));
    LFS(3, sp + 44);
    LFS(1, sp + 48);
    LFS(0, sp + 52);
    gm_set_u32(sp + 40, R(10));
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 2);
    STFS(R(29) + 1048, 3);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(8));
    gm_set_u32(R(29) + 1064, R(27));
    gm_set_u32(R(29) + 1068, R(7));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(30));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 64, R(7));
    STFS(sp + 40, 2);
    gm_set_u32(sp + 60, R(27));
    gm_set_u8(sp + 68, R(31));
    gm_set_u8(sp + 69, R(30));
}

/* 0x800A08D0: dEn_c::hitCallback_Fire (the symbols' dEn_c::collisionCat1_Fireball_E_Explosion) - not read further: calls Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin, dEnCombo_c::getDamageScore; uses DACTORMNG_C_M_INSTANCE; virtual calls */
static void death_hitCallback_Fire(GM_CTX) {
    I2_FN(0x800A08D0u);
    gptr sp = gm_frame_sp;
    LFS(0, F_0_C2F8);
    R(31) = R(3);
    R(4) = gm_u32(R(5) + 4);
    LFS(1, R(4) + 232);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(4) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 108);
    R(0) = cntlzw(R(0));
    R(30) = rotl32(R(0), 27) & 0xFFu;
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0924u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(29) = gm_u8(R(3) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A093Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800A0948, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(5) = R(30);
    R(4) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x800A0960, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(5) = GM_HA(D_802F06A0);
    R(5) = D_802F06A0; R(3) = gm_u32(R(5));
    gm_set_u32(sp + 24, R(3));
    R(11) = gm_u32(R(5) + 4);
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(9) = gm_u32(R(5) + 12);
    R(3) = R(31) + 1296;
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    LFS(0, R(4) + R(0));
    gm_set_u32(sp + 28, R(11));
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(sp + 36, R(9));
    gm_set_u32(sp + 40, R(8));
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(5));
    STFS(sp + 24, 0);
    BL(0x800A09C0, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, sp + 28);
    R(5) = 1;
    LFS(3, sp + 24);
    LFS(1, sp + 32);
    LFS(0, sp + 36);
    R(4) = gm_u32(sp + 40);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(sp + 44, R(3));
    R(3) = 1;
    gm_set_u8(R(31) + 1074, R(5));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(4));
    gm_set_u32(R(31) + 1068, R(0));
    gm_set_u8(R(31) + 1072, R(30));
    gm_set_u8(R(31) + 1073, R(29));
    gm_set_u8(sp + 52, R(30));
    gm_set_u8(sp + 53, R(29));
}

/* 0x800A0B30: dEn_c::setDeadMode - not read further: calls fn_800A0DC0, dEn_c::killByDieFall, Actor_GetVec3WithValuesAdded, fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void death_setDeadMode(GM_CTX) {
    I2_FN(0x800A0B30u);
    gptr sp = gm_frame_sp;
    int skip_800A0B74 = 0;
    R(31) = R(5);
    R(30) = R(4);
    R(4) = 0;
    R(29) = R(3);
    R(0) = gm_u8(R(3) + 1074);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            skip_800A0B74 = 1;
        }
    }
    if (!(skip_800A0B74)) {
        R(4) = 1;
    }
    if (CMPS(R(4), 0) != 0) {
        return;
    }
    R(3) = R(3) + 916; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0B8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0BA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1180);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A0BD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(31), 1) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x800A0BE8, hle_fn_800A0DC0);
        return;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = 0;
    BL(0x800A0BFC, hle_killByDieFall__5dEn_cFP13dStageActor_c);
    R(4) = R(29);
    R(3) = sp + 16;
    BL(0x800A0C08, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u8(R(29) + 1072);
    R(5) = D_8042C300;
    LFS(1, sp + 16);
    R(3) = R(29);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = sp + 16;
    LFS(0, R(5) + R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 16, 0);
    BL(0x800A0C30, hle_fn_800954D0);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x800A0C40, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x800A0C54, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x800A0C70: dEn_c::setDeathInfo_Quake (the symbols' OriginalPowBlockActivated) - not read further: calls EffectManager_c::SetVsHitEffect, dEnemyMng_c::breakdownSE, dEnemyMng_c::incQuakeComboCount, dEnCombo_c::getQuakeScore; uses DENEMYMNG_C_M_INSTANCE */
static void death_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x800A0C70u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(31, F_2_C308);
    R(31) = R(3);
    LFS(3, R(3) + 176);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 208);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(0, F_5500_C2E0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    STFS(sp + 12, 3);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 8;
        BL(0x800A0CC8, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
        LFS(31, F_2_C308);
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(3) = sp + 8;
            BL(0x800A0CE0, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
            LFS(31, F_3_5);
        }
    }
    R(3) = gm_u32(DENEMYMNG_C_M_INSTANCE);
    R(5) = R(31) + 172;
    R(4) = gm_u32(R(3) + 340);
    BL(0x800A0CF4, hle_breakdownSE__11dEnemyMng_cFiRC7mVec3_c);
    R(3) = gm_u32(DENEMYMNG_C_M_INSTANCE);
    R(4) = 0;
    BL(0x800A0D00, hle_incQuakeComboCount__11dEnemyMng_cFi);
    R(4) = gm_u32(DENEMYMNG_C_M_INSTANCE);
    R(3) = R(31) + 1296;
    R(4) = gm_u32(R(4) + 340);
    BL(0x800A0D10, hle_getQuakeScore__10dEnCombo_cCFi);
    R(10) = GM_HA(D_802F06C0);
    R(10) = D_802F06C0; R(11) = gm_u32(R(10));
    gm_set_u32(sp + 24, R(11));
    ctx->f[2].d = frsp(ctx->f[31].d);
    R(9) = gm_u32(R(10) + 8);
    R(4) = 1;
    R(8) = gm_u32(R(10) + 12);
    R(0) = gm_u32(R(10) + 28);
    R(7) = gm_u32(R(10) + 16);
    R(6) = gm_u32(R(10) + 24);
    gm_set_u32(sp + 52, R(0));
    R(5) = gm_u8(R(31) + 840);
    gm_set_u32(sp + 32, R(9));
    R(10) = gm_u32(R(10) + 4);
    gm_set_u32(sp + 36, R(8));
    R(0) = gm_u8(sp + 53);
    LFS(3, sp + 24);
    LFS(1, sp + 32);
    LFS(0, sp + 36);
    gm_set_u32(sp + 28, R(10));
    gm_set_u8(R(31) + 1074, R(4));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(7));
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(R(31) + 1068, R(6));
    gm_set_u8(R(31) + 1072, R(5));
    gm_set_u8(R(31) + 1073, R(0));
    STFS(sp + 28, 31);
    gm_set_u32(sp + 40, R(7));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 44, R(3));
    gm_set_u8(sp + 52, R(5));
}

/* 0x800A0FB0: dEn_c::setDeathInfo_YoshiFumi - not read further: calls fn_80064A30; virtual calls */
static void death_setDeathInfo_YoshiFumi(GM_CTX) {
    I2_FN(0x800A0FB0u);
    gptr sp = gm_frame_sp;
    R(30) = R(4);
    R(29) = R(3);
    LFS(3, R(4) + 172);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    BL(0x800A0FEC, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(31) = R(3);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A1004u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = gm_u8(R(3) + 0);
    R(10) = GM_HA(D_802F0720);
    R(10) = D_802F0720; R(3) = gm_u32(R(10));
    R(0) = 1;
    gm_set_u32(sp + 8, R(3));
    R(9) = gm_u32(R(10) + 4);
    R(8) = gm_u32(R(10) + 8);
    R(6) = gm_u32(R(10) + 16);
    R(5) = gm_u32(R(10) + 20);
    R(4) = gm_u32(R(10) + 24);
    R(7) = gm_u32(R(10) + 12);
    gm_set_u32(sp + 12, R(9));
    R(3) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 36, R(3));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(8));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(7));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(6));
    gm_set_u32(R(29) + 1064, R(5));
    gm_set_u32(R(29) + 1068, R(4));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(11));
    gm_set_u8(sp + 36, R(31));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(sp + 37, R(11));
}

/* 0x800A10B0: dEn_c::setDeathInfo_Other (the symbols' dEn_c::_vf140) - not read further: virtual calls */
static void death_setDeathInfo_Other(GM_CTX) {
    I2_FN(0x800A10B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(11) = -1;
    R(31) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x800A10E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = gm_u8(R(3) + 0);
    }
    R(10) = GM_HA(D_802F0740);
    R(10) = D_802F0740; R(9) = gm_u32(R(10));
    R(0) = 1;
    gm_set_u8(R(31) + 1074, R(0));
    R(8) = gm_u32(R(10) + 4);
    R(7) = gm_u32(R(10) + 8);
    R(6) = gm_u32(R(10) + 12);
    R(5) = gm_u32(R(10) + 16);
    R(4) = gm_u32(R(10) + 20);
    R(3) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 8, R(9));
    R(0) = gm_u8(sp + 36);
    gm_set_u32(sp + 12, R(8));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(7));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(6));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(5));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(3));
    gm_set_u8(R(31) + 1072, R(0));
    gm_set_u8(R(31) + 1073, R(11));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 28, R(4));
    gm_set_u32(sp + 32, R(3));
    gm_set_u8(sp + 37, R(11));
}

/* 0x800A1190: dEn_c::setDeathInfo_SpinFumi (the symbols' dEn_c::killByDieFall) - not read further: calls fn_80064A30; virtual calls */
static void death_setDeathInfo_SpinFumi(GM_CTX) {
    I2_FN(0x800A1190u);
    gptr sp = gm_frame_sp;
    R(30) = R(4);
    R(29) = R(3);
    LFS(3, R(4) + 172);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    BL(0x800A11CC, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(31) = R(3) & 0xFFu;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A11E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u8(R(3) + 0);
    R(11) = D_802F0760;
    R(10) = gm_u32(R(11) + 4);
    R(0) = 1;
    gm_set_u32(sp + 12, R(10));
    R(4) = rotl32(R(31), 2) & 0x3FCu;
    R(5) = gm_u32(R(11) + 8);
    R(3) = D_8042C1B0;
    gm_set_u32(sp + 16, R(5));
    R(8) = gm_u32(R(11) + 16);
    R(7) = gm_u32(R(11) + 20);
    R(6) = gm_u32(R(11) + 24);
    R(9) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 20, R(9));
    R(5) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 36, R(5));
    LFS(2, R(3) + R(4));
    LFS(3, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(10) = gm_u32(R(11) + 0);
    gm_set_u32(sp + 8, R(10));
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 2);
    STFS(R(29) + 1048, 3);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(8));
    gm_set_u32(R(29) + 1064, R(7));
    gm_set_u32(R(29) + 1068, R(6));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(12));
    gm_set_u8(sp + 36, R(31));
    gm_set_u32(sp + 24, R(8));
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 32, R(6));
    STFS(sp + 8, 2);
    gm_set_u8(sp + 37, R(12));
}

/* 0x800A1470: dEn_c::initializeState_DieFumi (the symbols' dEn_c::dieFumi_Begin) - not read further: calls daPyMng_c::getPlayer, fBase_c::search, fn_8012E510, dScoreMng_c::ScoreSet, dScoreMng_c::UnKnownScoreSet; uses DSCOREMNG_C_M_INSTANCE, DSCOREMNG_C_SMC_SCORE_X, DSCOREMNG_C_SMC_SCORE_Y; virtual calls */
static void death_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x800A1470u);
    R(31) = 0;
    R(29) = R(3);
    for (;;) {
        R(3) = R(31);
        BL(0x800A1498, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(30) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x800A14AC, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(29)) == 0) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x800A14C0, hle_fn_8012E510);
                break;
            }
        }
        R(31) = R(31) + 1;
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A14E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 258);
    R(3) = 0;
    LFS(0, F_0_C2F8);
    LFS(1, R(29) + 1048);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(29) + 1044);
    LFS(3, R(29) + 1052);
    R(0) = gm_u8(R(29) + 1072);
    LFS(4, R(29) + 1056);
    gm_set_u32(R(29) + 628, R(3));
    STFS(R(29) + 232, 2);
    STFS(R(29) + 236, 1);
    STFS(R(29) + 240, 0);
    STFS(R(29) + 244, 0);
    STFS(R(29) + 248, 3);
    STFS(R(29) + 252, 0);
    gm_set_u8(R(29) + 1116, R(3));
    gm_set_u8(R(29) + 1113, R(0));
    STFS(R(29) + 284, 0);
    STFS(R(29) + 276, 4);
    if (!CR_BIT(ctx, 0)) {
        gm_set_u8(R(29) + 840, R(3));
    } else {
        R(0) = 1;
        gm_set_u8(R(29) + 840, R(0));
    }
    R(0) = gm_u8(R(29) + 840);
    R(5) = gm_u32(R(29) + 1064);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = gm_u8(R(29) + 1073);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u16(R(29) + 258, R(0));
    R(6) = (uint32_t)(int8_t)R(6);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
            R(4) = R(29);
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x800A1590, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPS(R(6), 50) == 0) {
                R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
                R(4) = R(29);
                LFS(1, F_0_C2F8);
                LFS(2, F_24);
                BL(0x800A15B0, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(0) = gm_u8(R(29) + 913);
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(0, F_4500);
        STFS(R(29) + 180, 0);
        return;
    }
    LFS(0, F_M384);
    STFS(R(29) + 180, 0);
}

/* 0x800A1600: dEn_c::executeState_DieFumi (the symbols' dEn_c::dieFumi_Execute) - not read further: calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead */
static void death_executeState_DieFumi(GM_CTX) {
    I2_FN(0x800A1600u);
    gptr sp = gm_frame_sp;
    R(4) = 768;
    R(31) = R(3);
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 768;
        R(0) = 0x43300000u;
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(4));
        ctx->f[2].u = ld64(base, D_4_5036e15_C2F0);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_0_5_C1C4);
        ctx->f[1].u = ld64(base, sp + 8);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        st64(base, sp + 16, ctx->f[0].u);
        R(4) = gm_u32(sp + 20);
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(0) = R(0) + R(4);
    gm_set_u16(R(3) + 256, R(0));
    R(3) = R(31);
    BL(0x800A166C, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x800A1674, hle_doSpriteMovement);
    LFS(1, F_1_C31C);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x800A1684, hle_DoStuffAndMarkDead);
}

/* 0x800A1830: dEn_c::executeState_DieFall (the symbols' dEn_c::dieFall_Execute) - not read further: calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead */
static void death_executeState_DieFall(GM_CTX) {
    I2_FN(0x800A1830u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(4) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(4)) == 0) {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(4) = D_8042C320;
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        R(5) = 3072;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (uint32_t)(int16_t)R(0);
    } else {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(4) = D_8042C320;
        R(6) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        R(5) = -3072;
    }
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        ctx->f[2].u = ld64(base, D_4_5036e15_C2F0);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_0_5_C1C4);
        ctx->f[1].u = ld64(base, sp + 8);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        st64(base, sp + 16, ctx->f[0].u);
        R(5) = gm_u32(sp + 20);
    }
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(4) = R(4) + R(5);
    gm_set_u16(R(3) + 256, R(4));
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + 258, R(0));
    R(3) = R(31);
    BL(0x800A18DC, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x800A18E4, hle_doSpriteMovement);
    LFS(1, F_1_C31C);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x800A18F4, hle_DoStuffAndMarkDead);
}

/* 0x800A1910: dEn_c::initializeState_DieBigFall (the symbols' dEn_c::dieBigFall_Begin) - not read further: virtual calls */
static void death_initializeState_DieBigFall(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 376);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800A1920: dEn_c::finalizeState_DieBigFall (the symbols' dEn_c::dieBigFall_End) - not read further: virtual calls */
static void death_finalizeState_DieBigFall(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 384);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800A1930: dEn_c::executeState_DieBigFall (the symbols' dEn_c::dieBigFall_Execute) - not read further: calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead */
static void death_executeState_DieBigFall(GM_CTX) {
    I2_FN(0x800A1930u);
    R(31) = R(3);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(0) = R(4) + 3072;
    gm_set_u16(R(3) + 256, R(0));
    BL(0x800A1954, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x800A195C, hle_doSpriteMovement);
    LFS(1, F_1_C31C);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x800A196C, hle_DoStuffAndMarkDead);
}

/* 0x800A1AC0: dEn_c::initializeState_DieYoshiFumi (the symbols' dEn_c::dieYoshiFumi_Begin) - not read further: calls Actor_GetVec3WithValuesAdded, mEf::createEffect; virtual calls */
static void death_initializeState_DieYoshiFumi(GM_CTX) {
    I2_FN(0x800A1AC0u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x800A1AE0, hle_Actor_GetVec3WithValuesAdded);
    R(5) = sp + 8;
    R(3) = D_80313498;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x800A1AFC, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A1B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800A1B40: dEn_c::executeState_DieYoshiFumi (the symbols' dEn_c::dieYoshiFumi_Execute) - not read further: calls dStageActor_c::Delete */
static void death_executeState_DieYoshiFumi(GM_CTX) {
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x800A1B80: dEn_c::initializeState_DieOther (the symbols' dEn_c::dieOther_Begin) - not read further: calls dStageActor_c::Delete */
static void death_initializeState_DieOther(GM_CTX) {
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x800A1BB0: dEn_c::setDeathSound_Fire (the symbols' dEn_c::playEnemyDownSound1) - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void death_setDeathSound_Fire(GM_CTX) {
    I2_FN(0x800A1BB0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 8;
    R(4) = R(4) + 172;
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    BL(0x800A1BD4, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x800A1BE8, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x800A1C00: dEn_c::setDeathSound_HipAttk (the symbols' dEn_c::playHpdpSound1) - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void death_setDeathSound_HipAttk(GM_CTX) {
    I2_FN(0x800A1C00u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(0) = gm_u32(R(3) + 1276);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(3) = sp + 16;
        R(4) = R(4) + 172;
        BL(0x800A1C30, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 396;
        R(6) = 0;
        BL(0x800A1C44, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(3) = sp + 8;
        R(4) = R(4) + 172;
        BL(0x800A1C58, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 395;
        R(6) = 0;
        BL(0x800A1C6C, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x800A1C80: dEn_c::setDeathSound_Slip (the symbols' dEn_c::playEnemyDownComboSound) - not read further: calls OneofManySoundPlayers, Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY; virtual calls */
static void death_setDeathSound_Slip(GM_CTX) {
    I2_FN(0x800A1C80u);
    gptr sp = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u8(D_80429F08);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = GM_HA(D_80357DA8);
        R(12) = 380;
        R(9) = D_80357DA8;
        R(3) = 386;
        R(10) = 381;
        R(8) = 382;
        R(7) = 383;
        R(6) = 384;
        R(5) = 385;
        R(0) = 1;
        gm_set_u32(D_80357DA8, R(12));
        gm_set_u32(R(9) + 4, R(10));
        gm_set_u32(R(9) + 8, R(8));
        gm_set_u32(R(9) + 12, R(7));
        gm_set_u32(R(9) + 16, R(6));
        gm_set_u32(R(9) + 20, R(5));
        gm_set_u32(R(9) + 24, R(3));
        gm_set_u32(R(9) + 28, R(3));
        gm_set_u32(R(9) + 32, R(3));
        gm_set_u8(D_80429F08, R(0));
    }
    R(30) = gm_u8(R(4) + 4226);
    R(30) = (uint32_t)(int8_t)R(30);
    if (CMPU(R(30), 0x9u) >= 0) {
        R(30) = 8;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 584);
    ctx->ctr = R(12);
    { ctx->lr = 0x800A1D20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_80429FB0);
        BL(0x800A1D30, OneofManySoundPlayers_800CE8C0);
    }
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x800A1D3C, hle_Actor_GetVec3WithValuesAdded);
    R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x800A1D4C, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = D_80357DA8;
    R(3) = R(31);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x800A1D6C, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x800A1D90: dEn_c::setDeathSound_Spin (the symbols' dEn_c::playHpdpSound2) - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void death_setDeathSound_Spin(GM_CTX) {
    I2_FN(0x800A1D90u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(0) = gm_u32(R(3) + 1276);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(3) = sp + 16;
        R(4) = R(4) + 172;
        BL(0x800A1DC0, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 396;
        R(6) = 0;
        BL(0x800A1DD4, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(3) = sp + 8;
        R(4) = R(4) + 172;
        BL(0x800A1DE8, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 395;
        R(6) = 0;
        BL(0x800A1DFC, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x800A1E20: (d_enemy_death.cpp's static init: the death states) - not read further: calls fn_8009F7C0, dStateBase_c::__ct, __register_global_object, fn_8009F7D0, fn_8009F7E0, fn_8009F7F0, fn_8009F800, fn_8009F810, fn_8009F820, fn_8009F830; uses FN_800A2530 */
static void death_sinit(GM_CTX) {
    I2_FN(0x800A1E20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    R(29) = D_80313488;
    R(5) = R(29) + 32;
    R(11) = gm_u32(R(29) + 32);
    R(4) = R(29) + 44;
    R(3) = R(29) + 56;
    R(10) = gm_u32(R(5) + 4);
    R(28) = D_80357BA8;
    R(9) = gm_u32(R(5) + 8);
    R(25) = R(29) + 320;
    R(8) = gm_u32(R(29) + 44);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 56);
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
    BL(0x800A1EA0, hle_fn_8009F7C0);
    R(26) = R(3);
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x800A1EB0, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    R(25) = gm_u32(sp + 284);
    R(12) = gm_u32(sp + 288);
    R(11) = gm_u32(sp + 292);
    R(30) = D_80313698;
    R(10) = gm_u32(sp + 272);
    R(31) = GM_HA(FN_800A2530);
    R(9) = gm_u32(sp + 276);
    R(4) = FN_800A2530;
    R(8) = gm_u32(sp + 280);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x800A1F1C, __register_global_object_802DC780);
    R(5) = R(29) + 68;
    R(4) = R(29) + 80;
    R(3) = R(29) + 92;
    R(11) = gm_u32(R(29) + 68);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 344;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 80);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 92);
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
    BL(0x800A1F78, hle_fn_8009F7D0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x800A1F88, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    R(25) = gm_u32(sp + 248);
    R(12) = gm_u32(sp + 252);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x800A1FE8, __register_global_object_802DC780);
    R(5) = R(29) + 104;
    R(4) = R(29) + 116;
    R(3) = R(29) + 128;
    R(11) = gm_u32(R(29) + 104);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 368;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 116);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 128);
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
    BL(0x800A2044, hle_fn_8009F7E0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x800A2054, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    R(25) = gm_u32(sp + 212);
    R(12) = gm_u32(sp + 216);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A20B4, __register_global_object_802DC780);
    R(5) = R(29) + 140;
    R(4) = R(29) + 152;
    R(3) = R(29) + 164;
    R(11) = gm_u32(R(29) + 140);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 400;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 152);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 164);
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
    BL(0x800A2110, hle_fn_8009F7F0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x800A2120, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    R(25) = gm_u32(sp + 176);
    R(12) = gm_u32(sp + 180);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A2180, __register_global_object_802DC780);
    R(5) = R(29) + 176;
    R(4) = R(29) + 188;
    R(3) = R(29) + 200;
    R(11) = gm_u32(R(29) + 176);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 424;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 188);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 200);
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
    BL(0x800A21DC, hle_fn_8009F800);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x800A21EC, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    R(25) = gm_u32(sp + 140);
    R(12) = gm_u32(sp + 144);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A224C, __register_global_object_802DC780);
    R(5) = R(29) + 212;
    R(4) = R(29) + 224;
    R(3) = R(29) + 236;
    R(11) = gm_u32(R(29) + 212);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 452;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 224);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 236);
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
    BL(0x800A22A8, hle_fn_8009F810);
    R(25) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x800A22B8, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    R(26) = gm_u32(sp + 104);
    R(12) = gm_u32(sp + 108);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x800A2318, __register_global_object_802DC780);
    R(5) = R(29) + 248;
    R(4) = R(29) + 260;
    R(3) = R(29) + 272;
    R(11) = gm_u32(R(29) + 248);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 480;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 260);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 272);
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
    BL(0x800A2374, hle_fn_8009F820);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x800A2384, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    R(27) = gm_u32(sp + 68);
    R(12) = gm_u32(sp + 72);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 384;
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
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A23E4, __register_global_object_802DC780);
    R(5) = R(29) + 284;
    R(4) = R(29) + 296;
    R(3) = R(29) + 308;
    R(11) = gm_u32(R(29) + 284);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 504;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 296);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 308);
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
    BL(0x800A2440, hle_fn_8009F830);
    R(29) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x800A2450, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    R(27) = gm_u32(sp + 32);
    R(12) = gm_u32(sp + 36);
    R(4) = FN_800A2530;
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
    BL(0x800A24B0, __register_global_object_802DC780);
    R(11) = sp + 336;
}

/* ================================================================== dEnemyMng_c: the enemy manager (revival balloons, the ivy demo, the quake combo, the breakdown sound) */

/* 0x800A7450: fn_800A7450 - not read further: a leaf (its arguments' fields only) */
static void mng_a7450(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    gm_set_u32(R(3) + 312, R(4));
    gm_set_u32(R(3) + 272, R(4));
    gm_set_u16(R(3) + 316, R(4));
    gm_set_u16(R(3) + 328, R(4));
    gm_set_u32(R(3) + 332, R(4));
    gm_set_u32(R(3) + 336, R(4));
    gm_set_u32(R(3) + 340, R(4));
    gm_set_u32(R(3) + 344, R(4));
    gm_set_u32(R(3) + 360, R(4));
    gm_set_u8(R(3) + 368, R(4));
    gm_set_u32(R(3) + 308, R(4));
    gm_set_u32(R(3) + 356, R(4));
    gm_set_u32(R(3) + 372, R(0));
    gm_set_u32(R(3) + 352, R(4));
    gm_set_u32(R(3) + 276, R(4));
    gm_set_u32(R(3) + 280, R(4));
    gm_set_u32(R(3) + 284, R(4));
    gm_set_u32(R(3) + 288, R(4));
    gm_set_u32(R(3) + 292, R(4));
    gm_set_u32(R(3) + 296, R(4));
    gm_set_u32(R(3) + 300, R(4));
    gm_set_u32(R(3) + 304, R(4));
}

/* 0x800A74C0: dEnemyMng_c::createRevivalBallon (the symbols' dEnemyMng_c::createRevivalBallon) - not read further: calls dStageActor_c::create */
static void mng_createRevivalBallon(GM_CTX) {
    I2_FN(0x800A74C0u);
    gptr sp = gm_frame_sp;
    if (CMPS(R(5), 0) == 0) {
        LFS(1, F_0_C3C0);
        LFS(0, F_1500);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    } else {
        LFS(0, R(4) + 0);
        STFS(sp + 8, 0);
        LFS(0, R(4) + 4);
        STFS(sp + 12, 0);
        LFS(0, R(4) + 8);
        STFS(sp + 16, 0);
    }
    LFS(0, F_8000);
    R(4) = rotl32(R(5), 4) & 0xF0u;
    STFS(sp + 16, 0);
    R(4) = (rotl32(R(6), 0) & 0xFu) | (R(4) & ~0xFu);
    R(5) = sp + 8;
    R(3) = 221;
    R(6) = 0;
    R(7) = 0;
    BL(0x800A7528, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x800A7540: fn_800A7540 - not read further: calls fn_800A7560 */
static void mng_a7540(GM_CTX) {
    R(7) = (uint32_t)(int8_t)R(7);
    R(8) = 0;
    hle_fn_800A7560(ctx, base); return;
}

/* 0x800A7550: fn_800A7550 - not read further: calls fn_800A7560 */
static void mng_a7550(GM_CTX) {
    R(7) = (uint32_t)(int8_t)R(7);
    hle_fn_800A7560(ctx, base); return;
}

/* 0x800A7560: fn_800A7560 - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound, dStageActor_c::create; uses DAUDIO_G_PSNDOBJMAP */
static void mng_a7560(GM_CTX) {
    I2_FN(0x800A7560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = (uint32_t)(int8_t)R(7);
    R(30) = R(7);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    R(27) = R(5);
    R(28) = R(6);
    R(29) = R(8);
    if (CR_BIT(ctx, 2)) {
        R(30) = 15;
    }
    R(0) = rotl32(R(6), 2) & 0x4u;
    R(5) = D_8042C3D0;
    LFS(3, R(4) + 0);
    R(3) = sp + 8;
    LFS(0, R(5) + R(0));
    LFS(1, R(4) + 8);
    LFS(2, R(4) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(sp + 20, 2);
    R(4) = sp + 16;
    R(31) = gm_u32(DAUDIO_G_PSNDOBJMAP);
    STFS(sp + 24, 1);
    STFS(sp + 16, 0);
    BL(0x800A75CC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 605;
    R(6) = 0;
    BL(0x800A75E0, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(5) = (uint32_t)(int8_t)R(30);
    R(4) = rotl32(R(27), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(28), 4) & 0xFFFFFFF0u;
    R(3) = D_802F0888;
    R(6) = rotl32(R(5), 20) & 0xFFF00000u;
    R(4) = gm_u32(R(3) + R(4));
    R(7) = rotl32(R(29), 16) & 0xFFFF0000u;
    R(0) = R(0) | 0x1000u;
    R(5) = sp + 16;
    R(7) = R(7) |R(6);
    R(3) = 330;
    R(0) = R(4) |R(0);
    R(6) = 0;
    R(4) = R(7) |R(0);
    R(7) = 0;
    BL(0x800A7624, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(11) = sp + 64;
}

/* 0x800A7640: fn_800A7640 - not read further: calls dStageActor_c::Delete */
static void mng_a7640(GM_CTX) {
    I2_FN(0x800A7640u);
    R(31) = R(4);
    R(30) = R(3);
    R(0) = gm_u32(R(3) + 360);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(R(30) + 360, R(31));
        return;
    }
    R(3) = R(0);
    R(4) = 1;
    BL(0x800A7674, hle_Delete__13dStageActor_cFUc);
    gm_set_u32(R(30) + 360, R(31));
}

/* 0x800A7690: dEnemyMng_c::demo_ivy_create (the symbols' dEnemyMng_c::demo_ivy_create) - not read further: calls dStageActor_c::create */
static void mng_demo_ivy_create(GM_CTX) {
    I2_FN(0x800A7690u);
    gptr sp = gm_frame_sp;
    LFS(0, F_480);
    R(3) = 567;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    R(4) = 1;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x800A76CC, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x800A76E0: fn_800A76E0 - not read further: a leaf (its arguments' fields only) */
static void mng_a76e0(GM_CTX) {
    GM_FRAME(16); gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    ctx->f[2].u = ld64(base, D_4_5036e15_C3E8);
    R(5) = gm_u32(R(3) + 320);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(5) ^ 0x80000000u;
    R(0) = R(5) + 1;
    gm_set_u32(sp + 12, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    LFS(1, F_64);
    ctx->f[0].u = ld64(base, sp + 8);
    gm_set_u32(R(3) + 320, R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    LFS(0, F_1000);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(3) + 320, R(0));
    }
}

/* 0x800A7740: fn_800A7740 - not read further: a leaf (its arguments' fields only) */
static void mng_a7740(GM_CTX) {
    GM_FRAME(16); gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    ctx->f[2].u = ld64(base, D_4_5036e15_C3E8);
    R(5) = gm_u32(R(3) + 324);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(5) ^ 0x80000000u;
    R(0) = R(5) + 1;
    gm_set_u32(sp + 12, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    LFS(1, F_64);
    ctx->f[0].u = ld64(base, sp + 8);
    gm_set_u32(R(3) + 324, R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    LFS(0, F_1200);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(3) + 324, R(0));
    }
}

/* 0x800A77A0: fn_800A77A0 - not read further: calls dStageActor_c::create */
static void mng_a77a0(GM_CTX) {
    I2_FN(0x800A77A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = (uint32_t)(int8_t)R(9);
    R(30) = GM_HA(D_802F08A8);
    R(22) = R(4);
    R(27) = R(5);
    R(23) = R(6);
    R(24) = R(7);
    R(25) = R(10);
    R(31) = D_802F08A8;
    R(30) = D_802F0898;
    R(29) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(28) = rotl32(R(8), 31) & 0x80000000u;
    R(26) = 0;
    for (;;) {
        if (CMPS(R(26), R(24)) >= 0) {
            R(11) = sp + 48;
            return;
        }
        GM_LOOP();
        R(4) = gm_u32(R(27) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 1);
        R(0) = gm_u32(R(31) + 0);
        R(4) = R(4) |R(0);
        R(4) = R(4) |R(29);
        R(4) = R(4) |R(23);
        R(4) = R(4) | 0x800u;
        if (CR_BIT(ctx, 2)) {
            R(4) = R(4) |R(28);
        } else {
            R(0) = gm_u32(R(30) + 0);
            R(4) = R(4) |R(0);
        }
        R(5) = R(22);
        R(7) = R(25);
        R(3) = 60;
        R(6) = 0;
        BL(0x800A7830, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(27) = R(27) + 4;
        R(31) = R(31) + 4;
        R(30) = R(30) + 4;
        R(26) = R(26) + 1;
        continue;
    }
}

/* 0x800A7860: fn_800A7860 - not read further: calls daPyMng_c::getPlayer, fn_801474B0 */
static void mng_a7860(GM_CTX) {
    I2_FN(0x800A7860u);
    R(3) = R(4);
    BL(0x800A7874, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800A7880, hle_fn_801474B0);
    }
}

/* 0x800A7890: fn_800A7890 - not read further: calls daPyMng_c::getPlayer */
static void mng_a7890(GM_CTX) {
    I2_FN(0x800A7890u);
    R(3) = R(4);
    BL(0x800A78A4, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(3) + 10236);
}

/* 0x800A78D0: fn_800A78D0 - not read further: a leaf (its arguments' fields only) */
static void mng_a78d0(GM_CTX) {
    R(0) = 8;
    R(5) = R(5) + 1;
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(6) = gm_u32(R(3) + 0);
        if (CMPS(R(6), 0) != 0) {
            R(0) = gm_u32(R(3) + 128);
            if (CMPS(R(4), R(0)) == 0) {
                if (CMPS(R(5), R(6)) != 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        R(6) = gm_u32(R(3) + 4);
        if (CMPS(R(6), 0) != 0) {
            R(0) = gm_u32(R(3) + 132);
            if (CMPS(R(4), R(0)) == 0) {
                if (CMPS(R(5), R(6)) != 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        R(6) = gm_u32(R(3) + 8);
        if (CMPS(R(6), 0) != 0) {
            R(0) = gm_u32(R(3) + 136);
            if (CMPS(R(4), R(0)) == 0) {
                if (CMPS(R(5), R(6)) != 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        R(6) = gm_u32(R(3) + 12);
        if (CMPS(R(6), 0) != 0) {
            R(0) = gm_u32(R(3) + 140);
            if (CMPS(R(4), R(0)) == 0) {
                if (CMPS(R(5), R(6)) != 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        R(3) = R(3) + 16;
        R(7) = R(7) + 3;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x800A79A0: fn_800A79A0 - not read further: calls fn_800A78D0; uses DBG_C_M_BG_P */
static void mng_a79a0(GM_CTX) {
    I2_FN(0x800A79A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    LFS(0, F_0_C3C0);
    R(29) = R(3);
    STFS(R(4) + 0, 0);
    R(30) = R(4);
    LFS(2, F_16);
    R(0) = 4;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(31) = R(5);
    LFS(0, F_80);
    R(4) = R(29);
    R(3) = (uint32_t)(R(3) + 0x90000u);
    R(26) = -1;
    LFS(3, R(3) - 400);
    R(3) = 0;
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    st64(base, sp + 8, ctx->f[0].u);
    R(28) = gm_u32(sp + 12);
    R(27) = R(28);
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(R(4) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 4);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 8);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 12);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 16);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 20);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 24);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(0) = gm_u32(R(4) + 28);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(26) = R(3);
            break;
        }
        R(4) = R(4) + 32;
        R(3) = R(3) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    if (CMPS(R(26), -1) == 0) {
        R(3) = -1;
        R(11) = sp + 48;
        return;
    }
    R(24) = R(28);
    R(25) = -1;
    for (;;) {
        if (CMPS(R(24), 0) < 0) {
            break;
        }
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(24);
        R(5) = R(31);
        BL(0x800A7B0C, hle_fn_800A78D0);
        if (CMPS(R(3), 0) != 0) {
            R(25) = R(24);
            R(28) = R(24);
            break;
        }
        R(24) = R(24) - 1;
        continue;
    }
    if (CMPS(R(25), -1) == 0) {
        R(28) = R(27) + 1;
        R(24) = R(28);
        for (;;) {
            if (CMPS(R(24), 32) >= 0) {
                break;
            }
            GM_LOOP();
            R(3) = R(29);
            R(4) = R(24);
            R(5) = R(31);
            BL(0x800A7B50, hle_fn_800A78D0);
            if (CMPS(R(3), 0) != 0) {
                R(25) = R(24);
                R(28) = R(24);
                break;
            }
            R(24) = R(24) + 1;
            continue;
        }
        if (CMPS(R(25), -1) == 0) {
            R(3) = -1;
            R(11) = sp + 48;
            return;
        }
    }
    R(3) = R(28) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(5) = rotl32(R(26), 2) & 0xFFFFFFFCu;
    ctx->f[2].u = ld64(base, D_4_5036e15_C3E8);
    R(4) = R(29) + R(5);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(31) + 1;
    LFS(0, F_80);
    R(3) = R(26);
    ctx->f[1].u = ld64(base, sp + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[0].d);
    STFS(R(30) + 0, 0);
    gm_set_u32(R(4) + 128, R(28));
    gm_set_u32(R(29) + R(5), R(0));
    R(11) = sp + 48;
}

/* 0x800A7BF0: fn_800A7BF0 - not read further: a leaf (its arguments' fields only) */
static void mng_a7bf0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 340, R(0));
}

/* 0x800A7C00: dEnemyMng_c::incQuakeComboCount (the symbols' dEnemyMng_c::incQuakeComboCount) - not read further: calls OneofManySoundPlayers */
static void mng_incQuakeComboCount(GM_CTX) {
    I2_FN(0x800A7C00u);
    R(31) = R(3);
    R(4) = gm_u32(R(3) + 340);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 340, R(0));
    if (CMPS(R(0), 8) == 0) {
        R(3) = gm_u32(D_80429FB0);
        BL(0x800A7C30, OneofManySoundPlayers_800CE8C0);
    }
    R(0) = gm_u32(R(31) + 340);
    if (CMPS(R(0), 8) > 0) {
        R(0) = 8;
        gm_set_u32(R(31) + 340, R(0));
    }
}

/* 0x800A7C60: dEnemyMng_c::breakdownSE (the symbols' dEnemyMng_c::breakdownSE) - not read further: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; uses DAUDIO_G_PSNDOBJEMY */
static void mng_breakdownSE(GM_CTX) {
    I2_FN(0x800A7C60u);
    gptr sp = gm_frame_sp;
    R(30) = R(4);
    R(0) = gm_u8(D_80429F14);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = GM_HA(D_80357FD0);
        R(31) = 413;
        R(10) = D_80357FD0;
        R(3) = 419;
        R(11) = 414;
        R(9) = 415;
        R(8) = 416;
        R(7) = 417;
        R(6) = 418;
        R(0) = 1;
        gm_set_u32(D_80357FD0, R(31));
        gm_set_u32(R(10) + 4, R(11));
        gm_set_u32(R(10) + 8, R(9));
        gm_set_u32(R(10) + 12, R(8));
        gm_set_u32(R(10) + 16, R(7));
        gm_set_u32(R(10) + 20, R(6));
        gm_set_u32(R(10) + 24, R(3));
        gm_set_u32(R(10) + 28, R(3));
        gm_set_u32(R(10) + 32, R(3));
        gm_set_u8(D_80429F14, R(0));
    }
    if (CMPS(R(4), 7) < 0) {
        R(31) = gm_u32(DAUDIO_G_PSNDOBJEMY);
        R(4) = R(5);
        R(3) = sp + 8;
        BL(0x800A7CEC, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = D_80357FD0;
        R(3) = R(31);
        R(4) = gm_u32(R(4) + R(0));
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x800A7D0C, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x800A7D30: fn_800A7D30 - not read further: calls OneofManySoundPlayers */
static void mng_a7d30(GM_CTX) {
    I2_FN(0x800A7D30u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 344);
    if (CMPS(R(0), 8) < 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 344, R(0));
        return;
    }
    R(3) = gm_u32(D_80429FB0);
    BL(0x800A7D58, OneofManySoundPlayers_800CE8C0);
    R(0) = 0;
    gm_set_u32(R(31) + 344, R(0));
}

/* 0x800A7D80: fn_800A7D80 - not read further: a leaf (its arguments' fields only) */
static void mng_a7d80(GM_CTX) {
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = 0;
    R(4) = R(3) + R(5);
    gm_set_u32(R(4) + 128, R(0));
    gm_set_u32(R(3) + R(5), R(0));
}

/* ================================================================== dEn_c (d_enemy_state.cpp): the ice and eat states, the states' static init */

/* 0x800A7DA0: fn_800A7DA0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void state_a7da0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A7DB0: fn_800A7DB0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void state_a7db0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A7DC0: fn_800A7DC0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void state_a7dc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A7DD0: fn_800A7DD0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void state_a7dd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A7DE0: fn_800A7DE0 - not read further: uses DSTATEBASE_C_MNOSTATE */
static void state_a7de0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8060: dEn_c::createIceActor (the symbols' dEn_c::CreateIceActors) - not read further: calls dIceMng_c::createIce, __destroy_arr; uses DICEINFO_DT */
static void state_createIceActor(GM_CTX) {
    I2_FN(0x800A8060u);
    gptr sp = gm_frame_sp;
    LFS(1, F_1_C400);
    R(5) = 1;
    R(0) = 0;
    LFS(0, F_0_C404);
    R(4) = sp + 20;
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 28, R(0));
    gm_set_u32(sp + 32, R(0));
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 20, R(0));
    LFS(2, R(3) + 180);
    LFS(3, R(3) + 176);
    LFS(4, R(3) + 172);
    R(3) = R(3) + 1156;
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 36, 1);
    STFS(sp + 40, 1);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    STFS(sp + 52, 0);
    STFS(sp + 56, 0);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    BL(0x800A8118, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(31) = R(3);
    R(3) = sp + 20;
    R(5) = 60;
    R(4) = DICEINFO_DT;
    R(6) = 1;
    BL(0x800A8134, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x800A8180: dEn_c::returnState_Ice (the symbols' dEn_c::_vf238) - not read further: virtual calls */
static void state_returnState_Ice(GM_CTX) {
    R(3) = R(3) + 916; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800A81E0: dEn_c::executeState_EatIn (the symbols' dEn_c::eatIn_Execute) - not read further: calls fBase_c::search; virtual calls */
static void state_executeState_EatIn(GM_CTX) {
    I2_FN(0x800A81E0u);
    R(31) = R(3);
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x800A8218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(3) + 872);
        BL(0x800A8224, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 172);
            ctx->ctr = R(12);
            { ctx->lr = 0x800A8244u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x800A82C0: (d_enemy_state.cpp's static init: the ice and eat states) - not read further: calls fn_800A7DA0, dStateBase_c::__ct, __register_global_object, fn_800A7DB0, fn_800A7DC0, fn_800A7DD0, fn_800A7DE0; uses FN_800A2530 */
static void state_sinit(GM_CTX) {
    I2_FN(0x800A82C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    R(29) = D_80313ED0;
    R(5) = R(29) + 0;
    R(11) = gm_u32(R(29) + 0);
    R(4) = R(29) + 12;
    R(3) = R(29) + 24;
    R(10) = gm_u32(R(5) + 4);
    R(28) = D_80357FF8;
    R(9) = gm_u32(R(5) + 8);
    R(25) = R(29) + 180;
    R(8) = gm_u32(R(29) + 12);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 24);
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
    BL(0x800A8340, hle_fn_800A7DA0);
    R(26) = R(3);
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x800A8350, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    R(25) = gm_u32(sp + 176);
    R(12) = gm_u32(sp + 180);
    R(11) = gm_u32(sp + 184);
    R(30) = D_80313698;
    R(10) = gm_u32(sp + 164);
    R(31) = GM_HA(FN_800A2530);
    R(9) = gm_u32(sp + 168);
    R(4) = FN_800A2530;
    R(8) = gm_u32(sp + 172);
    R(5) = R(28) + 0;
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
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A83BC, __register_global_object_802DC780);
    R(5) = R(29) + 36;
    R(4) = R(29) + 48;
    R(3) = R(29) + 60;
    R(11) = gm_u32(R(29) + 36);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 200;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 48);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 60);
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
    BL(0x800A8418, hle_fn_800A7DB0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x800A8428, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    R(25) = gm_u32(sp + 140);
    R(12) = gm_u32(sp + 144);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A8488, __register_global_object_802DC780);
    R(5) = R(29) + 72;
    R(4) = R(29) + 84;
    R(3) = R(29) + 96;
    R(11) = gm_u32(R(29) + 72);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 224;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 84);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 96);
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
    BL(0x800A84E4, hle_fn_800A7DC0);
    R(25) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x800A84F4, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    R(26) = gm_u32(sp + 104);
    R(12) = gm_u32(sp + 108);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x800A8554, __register_global_object_802DC780);
    R(5) = R(29) + 108;
    R(4) = R(29) + 120;
    R(3) = R(29) + 132;
    R(11) = gm_u32(R(29) + 108);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 248;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 132);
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
    BL(0x800A85B0, hle_fn_800A7DD0);
    R(26) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x800A85C0, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    R(27) = gm_u32(sp + 68);
    R(12) = gm_u32(sp + 72);
    R(4) = FN_800A2530;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800A8620, __register_global_object_802DC780);
    R(5) = R(29) + 144;
    R(4) = R(29) + 156;
    R(3) = R(29) + 168;
    R(11) = gm_u32(R(29) + 144);
    R(10) = gm_u32(R(5) + 4);
    R(27) = R(29) + 272;
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 156);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 168);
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
    BL(0x800A867C, hle_fn_800A7DE0);
    R(29) = R(3);
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x800A868C, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    R(27) = gm_u32(sp + 32);
    R(12) = gm_u32(sp + 36);
    R(4) = FN_800A2530;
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
    BL(0x800A86EC, __register_global_object_802DC780);
    R(11) = sp + 224;
}

/* ================================================================== hle entry points */
static void en_test_encore(GM_CTX);   /* (RT_TEST_ENCORE / RT_GM_SELFTEST=encore: from dEn_c::preExecute, at the end) */
GM_HLE_INT(fn_800950B0, A(0), EN_SIZE) { en_FumiProc_dt(GM_PASS); }
GM_HLE_INT(beforeExecute__5dEn_cFv, A(0), EN_SIZE) { en_test_encore(GM_PASS); en_preExecute(GM_PASS); }
GM_HLE_INT(spawnHitEffectAtPosition__5dEn_cF7Point2d, A(0), EN_SIZE) { en_fumidamageEffect(GM_PASS); }
GM_HLE_INT(doSomethingWithHardHitAndSoftHitEffects__5dEn_cF7Point3d, A(0), EN_SIZE) { en_hipatkEffect(GM_PASS); }
GM_HLE_INT(playEnemyDownSound2__5dEn_cFv, A(0), EN_SIZE) { en_fumidamageSE(GM_PASS); }
GM_HLE_INT(add2ToYSpeed__5dEn_cFv, A(0), EN_SIZE) { en_quakeAction(GM_PASS); }
GM_HLE_INT(_vf218__5dEn_cFv, A(0), EN_SIZE) { en_checkDispIn(GM_PASS); }
GM_HLE_INT(collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_normal_collcheck(GM_PASS); }
GM_HLE_INT(spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_INT(yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT(eatenByYoshiProbably__5dEn_cFv, A(0), EN_SIZE) { en_hitYoshiEat(GM_PASS); }
GM_HLE_INT(fn_800962A0, A(0), EN_SIZE) { en_getPl_UDflag(GM_PASS); }
GM_HLE_INT(fn_80096460, A(0), EN_SIZE) { en_96460_dt(GM_PASS); }
GM_HLE_INT(_vf254__5dEn_cFPv, A(0), EN_SIZE) { en_MameFumiJumpSet(GM_PASS); }
GM_HLE_INT(_vf258__5dEn_cFPv, A(0), EN_SIZE) { en_YoshiFumiJumpSet(GM_PASS); }
GM_HLE_INT(_vf25C__5dEn_cFPv, A(0), EN_SIZE) { en_YoshiFumiScoreSet(GM_PASS); }
GM_HLE_INT(fn_80096780, A(0), EN_SIZE) { en_SpinFumiJumpSet(GM_PASS); }
GM_HLE_INT(fn_80096790, A(0), EN_SIZE) { en_SpinFumiScoreSet(GM_PASS); }
GM_HLE_INT(_vf268__5dEn_cFPv, A(0), EN_SIZE) { en_spinfumiSE(GM_PASS); }
GM_HLE_INT(_vf278__5dEn_cFPv, A(0), EN_SIZE) { en_yoshifumiSE(GM_PASS); }
GM_HLE_INT(playMameStepSound__5dEn_cFv, A(0), EN_SIZE) { en_mamefumiSE(GM_PASS); }
GM_HLE_INT(fn_80096CA0, A(0), EN_SIZE) { en_fumistepSE(GM_PASS); }
GM_HLE_INT(fn_80096D00, A(0), EN_SIZE) { en_yoshifumistepSE(GM_PASS); }
GM_HLE_INT(spawnHitEffectAtPositionAgain__5dEn_cF7Point2d, A(0), EN_SIZE) { en_spinfumiEffect(GM_PASS); }
GM_HLE_INT(_vf27C__5dEn_cFv, A(0), EN_SIZE) { en_yoshifumiEffect(GM_PASS); }
GM_HLE_INT(_vf274__5dEn_cFv, A(0), EN_SIZE) { en_mamefumiEffect(GM_PASS); }
GM_HLE_INT(fn_800975F0, A(0), EN_SIZE) { en_EnLavaCheck(GM_PASS); }
GM_HLE_INT(fn_80097800, A(0), EN_SIZE) { en_Area_X_check(GM_PASS); }
GM_HLE_INT(CheckIfPlayerBelow__5dEn_cFff, A(0), EN_SIZE) { en_Area_XY_check(GM_PASS); }
GM_HLE_INT(fn_80097B90, A(0), EN_SIZE) { en_slipBound(GM_PASS); }
GM_HLE_INT(disableEatIn__5dEn_cFv, A(0), EN_SIZE) { en_setEatTongueOff(GM_PASS); }
GM_HLE_INT(_vf8C__5dEn_cFPv, A(0), EN_SIZE) { en_setEatSpitOut(GM_PASS); }
GM_HLE_INT(fn_80097DF0, A(0), EN_SIZE) { en_calcEatInScale(GM_PASS); }
GM_HLE_INT(fn_80097E50, A(0), EN_SIZE) { en_fireballInvalid(GM_PASS); }
GM_HLE_INT(_vf220__5dEn_cFPv, A(0), EN_SIZE) { en_setDamage(GM_PASS); }
GM_HLE_INT(kill__5dEn_cFv, A(0), EN_SIZE) { en_block_hit_init(GM_PASS); }
GM_HLE_INT(fn_800980B0, A(0), EN_SIZE) { en_980b0(GM_PASS); }
GM_HLE_INT(fn_80098120, A(0), EN_SIZE) { en_98120(GM_PASS); }
GM_HLE_INT(fn_80098140, A(0), EN_SIZE) { en_98140(GM_PASS); }
GM_HLE_INT(fn_800981A0, A(0), EN_SIZE) { en_981a0(GM_PASS); }
GM_HLE_INT(fn_800981C0, A(0), EN_SIZE) { en_981c0(GM_PASS); }
GM_HLE_INT(fn_80098220, A(0), EN_SIZE) { en_98220(GM_PASS); }
GM_HLE_INT(fn_80098230, A(0), EN_SIZE) { en_98230(GM_PASS); }
GM_HLE_INT(fn_80098250, A(0), EN_SIZE) { en_98250(GM_PASS); }
GM_HLE_INT(fn_80098270, A(0), EN_SIZE) { en_98270(GM_PASS); }
GM_HLE_INT(fn_80098290, A(0), EN_SIZE) { en_98290(GM_PASS); }
GM_HLE_INT(fn_800982B0, A(0), EN_SIZE) { en_982b0(GM_PASS); }
GM_HLE_INT(fn_800982D0, A(0), EN_SIZE) { en_982d0(GM_PASS); }
GM_HLE_INT(fn_800982E0, A(0), EN_SIZE) { en_982e0(GM_PASS); }
GM_HLE_INT(fn_800982F0, A(0), EN_SIZE) { en_982f0(GM_PASS); }
GM_HLE_INT(fn_80098300, A(0), EN_SIZE) { en_98300(GM_PASS); }
GM_HLE_INT(fn_80098310, A(0), EN_SIZE) { en_98310(GM_PASS); }
GM_HLE_INT(fn_80098320, A(0), EN_SIZE) { en_98320(GM_PASS); }
GM_HLE_INT(fn_80098330, A(0), EN_SIZE) { en_98330(GM_PASS); }
GM_HLE_INT(fn_80098340, A(0), EN_SIZE) { en_98340(GM_PASS); }
GM_HLE_INT(fn_80098350, A(0), EN_BOSS_SIZE) { boss_98350(GM_PASS); }
GM_HLE_INT(fn_80098360, A(0), EN_BOSS_SIZE) { boss_98360(GM_PASS); }
GM_HLE_INT(fn_80098370, A(0), EN_BOSS_SIZE) { boss_98370(GM_PASS); }
GM_HLE_INT(fn_80098380, A(0), EN_BOSS_SIZE) { boss_98380(GM_PASS); }
GM_HLE_INT(fn_80098390, A(0), EN_BOSS_SIZE) { boss_98390(GM_PASS); }
GM_HLE_INT(fn_800983A0, A(0), EN_BOSS_SIZE) { boss_983a0(GM_PASS); }
GM_HLE_INT(fn_800983B0, A(0), EN_BOSS_SIZE) { boss_983b0(GM_PASS); }
GM_HLE_INT(fn_800983C0, A(0), EN_BOSS_SIZE) { boss_983c0(GM_PASS); }
GM_HLE_INT(fn_800984B0, A(0), EN_BOSS_SIZE) { boss_984b0(GM_PASS); }
GM_HLE_INT(fn_80098530, A(0), EN_BOSS_SIZE) { boss_98530(GM_PASS); }
GM_HLE_INT(fn_800985B0, A(0), EN_BOSS_SIZE) { boss_985b0(GM_PASS); }
GM_HLE_INT(fn_80098660, A(0), EN_BOSS_SIZE) { boss_98660(GM_PASS); }
GM_HLE_INT(fn_800986F0, A(0), EN_BOSS_SIZE) { boss_986f0(GM_PASS); }
GM_HLE_INT(fn_80098700, A(0), EN_BOSS_SIZE) { boss_98700(GM_PASS); }
GM_HLE_INT(fn_80098780, A(0), EN_BOSS_SIZE) { boss_98780(GM_PASS); }
GM_HLE_INT(fn_80098790, A(0), EN_BOSS_SIZE) { boss_98790(GM_PASS); }
GM_HLE_INT(fn_800987F0, A(0), EN_BOSS_SIZE) { boss_987f0(GM_PASS); }
GM_HLE_INT(fn_80098830, A(0), EN_BOSS_SIZE) { boss_98830(GM_PASS); }
GM_HLE_INT(fn_800988E0, A(0), EN_BOSS_SIZE) { boss_988e0(GM_PASS); }
GM_HLE_INT(fn_800988F0, A(0), EN_BOSS_SIZE) { boss_988f0(GM_PASS); }
GM_HLE_INT(fn_80098900, A(0), EN_BOSS_SIZE) { boss_98900(GM_PASS); }
GM_HLE_INT(fn_80098AD0, A(0), EN_BOSS_SIZE) { boss_98ad0(GM_PASS); }
GM_HLE_INT(fn_80098B60, A(0), EN_BOSS_SIZE) { boss_98b60(GM_PASS); }
GM_HLE_INT(fn_80098C90, A(0), EN_BOSS_SIZE) { boss_98c90(GM_PASS); }
GM_HLE_INT(fn_80098CA0, A(0), EN_BOSS_SIZE) { boss_98ca0(GM_PASS); }
GM_HLE_INT(fn_80098CB0, A(0), EN_BOSS_SIZE) { boss_98cb0(GM_PASS); }
GM_HLE_INT(BowserDamageKill, A(0), EN_BOSS_SIZE) { boss_BowserDamageKill(GM_PASS); }
GM_HLE_INT(fn_80098D90, A(0), EN_BOSS_SIZE) { boss_98d90(GM_PASS); }
GM_HLE_INT(fn_80098F70, A(0), EN_BOSS_SIZE) { boss_98f70(GM_PASS); }
GM_HLE_INT(fn_80098F80, A(0), EN_BOSS_SIZE) { boss_98f80(GM_PASS); }
GM_HLE_INT(fn_80098F90, A(0), EN_BOSS_SIZE) { boss_98f90(GM_PASS); }
GM_HLE_INT(fn_80098FA0, A(0), EN_BOSS_SIZE) { boss_98fa0(GM_PASS); }
GM_HLE_INT(fn_80098FB0, A(0), EN_BOSS_SIZE) { boss_98fb0(GM_PASS); }
GM_HLE_INT(fn_80098FD0, A(0), EN_BOSS_SIZE) { boss_98fd0(GM_PASS); }
GM_HLE_INT(fn_80098FE0, A(0), EN_BOSS_SIZE) { boss_98fe0(GM_PASS); }
GM_HLE_INT(fn_80098FF0, A(0), EN_BOSS_SIZE) { boss_98ff0(GM_PASS); }
GM_HLE_INT(fn_80099000, A(0), EN_BOSS_SIZE) { boss_99000(GM_PASS); }
GM_HLE_INT(fn_80099010, A(0), EN_BOSS_SIZE) { boss_99010(GM_PASS); }
GM_HLE_INT(fn_80099020, A(0), EN_BOSS_SIZE) { boss_99020(GM_PASS); }
GM_HLE_INT(fn_80099040, A(0), EN_BOSS_SIZE) { boss_99040(GM_PASS); }
GM_HLE_INT(fn_80099050, A(0), EN_BOSS_SIZE) { boss_99050(GM_PASS); }
GM_HLE_INT(fn_80099060, A(0), EN_BOSS_SIZE) { boss_99060(GM_PASS); }
GM_HLE_INT(fn_800992B0, A(0), EN_BOSS_SIZE) { boss_992b0(GM_PASS); }
GM_HLE_INT(fn_800992C0, A(0), EN_BOSS_SIZE) { boss_992c0(GM_PASS); }
GM_HLE_INT(fn_800992D0, A(0), EN_BOSS_SIZE) { boss_992d0(GM_PASS); }
GM_HLE_INT(fn_800992E0, A(0), EN_BOSS_SIZE) { boss_992e0(GM_PASS); }
GM_HLE_INT(fn_80099300, A(0), EN_BOSS_SIZE) { boss_99300(GM_PASS); }
GM_HLE_INT(fn_80099310, A(0), EN_BOSS_SIZE) { boss_99310(GM_PASS); }
GM_HLE_INT(fn_800993A0, A(0), EN_BOSS_SIZE) { boss_993a0(GM_PASS); }
GM_HLE_INT(fn_800993B0, A(0), EN_BOSS_SIZE) { boss_993b0(GM_PASS); }
GM_HLE_INT(fn_800993C0, A(0), EN_BOSS_SIZE) { boss_993c0(GM_PASS); }
GM_HLE_INT(fn_80099600, A(0), EN_BOSS_SIZE) { boss_99600(GM_PASS); }
GM_HLE_INT(fn_80099610, A(0), EN_BOSS_SIZE) { boss_99610(GM_PASS); }
GM_HLE_INT(fn_80099620, A(0), EN_BOSS_SIZE) { boss_99620(GM_PASS); }
GM_HLE_INT(fn_80099630, A(0), EN_BOSS_SIZE) { boss_99630(GM_PASS); }
GM_HLE_INT(fn_80099650, A(0), EN_BOSS_SIZE) { boss_99650(GM_PASS); }
GM_HLE_INT(fn_80099660, A(0), EN_BOSS_SIZE) { boss_99660(GM_PASS); }
GM_HLE_INT(fn_80099680, A(0), EN_BOSS_SIZE) { boss_99680(GM_PASS); }
GM_HLE_INT(fn_80099690, A(0), EN_BOSS_SIZE) { boss_99690(GM_PASS); }
GM_HLE_INT(fn_800998B0, A(0), EN_BOSS_SIZE) { boss_998b0(GM_PASS); }
GM_HLE_INT(fn_800998C0, A(0), EN_BOSS_SIZE) { boss_998c0(GM_PASS); }
GM_HLE_INT(fn_800998D0, A(0), EN_BOSS_SIZE) { boss_998d0(GM_PASS); }
GM_HLE_INT(fn_80099AF0, A(0), EN_BOSS_SIZE) { boss_99af0(GM_PASS); }
GM_HLE_INT(fn_80099CD0, A(0), EN_BOSS_SIZE) { boss_99cd0(GM_PASS); }
GM_HLE_INT(fn_80099CE0, A(0), EN_BOSS_SIZE) { boss_99ce0(GM_PASS); }
GM_HLE_INT(fn_80099D00, A(0), EN_BOSS_SIZE) { boss_99d00(GM_PASS); }
GM_HLE_INT(fn_80099D10, A(0), EN_BOSS_SIZE) { boss_99d10(GM_PASS); }
GM_HLE_INT(fn_80099D30, A(0), EN_BOSS_SIZE) { boss_99d30(GM_PASS); }
GM_HLE_INT(fn_80099D40, A(0), EN_BOSS_SIZE) { boss_99d40(GM_PASS); }
GM_HLE_INT(fn_80099EB0, A(0), EN_BOSS_SIZE) { boss_99eb0(GM_PASS); }
GM_HLE_INT(fn_80099ED0, A(0), EN_BOSS_SIZE) { boss_99ed0(GM_PASS); }
GM_HLE_INT(fn_80099EE0, A(0), EN_BOSS_SIZE) { boss_99ee0(GM_PASS); }
GM_HLE_INT(fn_80099F00, A(0), EN_BOSS_SIZE) { boss_99f00(GM_PASS); }
GM_HLE_INT(fn_80099F10, A(0), EN_BOSS_SIZE) { boss_99f10(GM_PASS); }
GM_HLE_INT(fn_80099F20, A(0), EN_BOSS_SIZE) { boss_99f20(GM_PASS); }
GM_HLE_INT(fn_80099F30, A(0), EN_BOSS_SIZE) { boss_99f30(GM_PASS); }
GM_HLE_INT(fn_80099F40, A(0), EN_BOSS_SIZE) { boss_99f40(GM_PASS); }
GM_HLE_INT(fn_80099F50, A(0), EN_BOSS_SIZE) { boss_99f50(GM_PASS); }
GM_HLE_INT(fn_80099F60, A(0), EN_BOSS_SIZE) { boss_99f60(GM_PASS); }
GM_HLE_INT(fn_80099F70, A(0), EN_BOSS_SIZE) { boss_99f70(GM_PASS); }
GM_HLE_INT(fn_80099F80, A(0), EN_BOSS_SIZE) { boss_99f80(GM_PASS); }
GM_HLE_INT(fn_80099F90, A(0), EN_BOSS_SIZE) { boss_99f90(GM_PASS); }
GM_HLE_INT(fn_80099FA0, A(0), EN_BOSS_SIZE) { boss_99fa0(GM_PASS); }
GM_HLE_INT(fn_80099FB0, A(0), EN_BOSS_SIZE) { boss_99fb0(GM_PASS); }
GM_HLE_INT(fn_80099FC0, A(0), EN_BOSS_SIZE) { boss_99fc0(GM_PASS); }
GM_HLE_INT(fn_80099FD0, A(0), EN_BOSS_SIZE) { boss_99fd0(GM_PASS); }
GM_HLE_INT(fn_80099FE0, A(0), EN_BOSS_SIZE) { boss_99fe0(GM_PASS); }
GM_HLE_INT(fn_80099FF0, A(0), EN_BOSS_SIZE) { boss_99ff0(GM_PASS); }
GM_HLE_INT(fn_8009A000, A(0), EN_BOSS_SIZE) { boss_9a000(GM_PASS); }
GM_HLE_INT(fn_8009A010, A(0), EN_BOSS_SIZE) { boss_9a010(GM_PASS); }
GM_HLE_INT(fn_8009A020, A(0), EN_BOSS_SIZE) { boss_9a020(GM_PASS); }
GM_HLE_INT(fn_8009A030, A(0), EN_BOSS_SIZE) { boss_9a030(GM_PASS); }
GM_HLE_INT(fn_8009A040, A(0), EN_BOSS_SIZE) { boss_9a040(GM_PASS); }
GM_HLE_INT(fn_8009A050, A(0), EN_BOSS_SIZE) { boss_9a050(GM_PASS); }
GM_HLE_INT(fn_8009A060, A(0), EN_BOSS_SIZE) { boss_9a060(GM_PASS); }
GM_HLE_INT(fn_8009A070, A(0), EN_BOSS_SIZE) { boss_9a070(GM_PASS); }
GM_HLE_INT(fn_8009A080, A(0), EN_BOSS_SIZE) { boss_9a080(GM_PASS); }
GM_HLE_INT(fn_8009A090, A(0), EN_BOSS_SIZE) { boss_9a090(GM_PASS); }
GM_HLE_INT(fn_8009A0A0, A(0), EN_BOSS_SIZE) { boss_9a0a0(GM_PASS); }
GM_HLE_INT(fn_8009A0B0, A(0), EN_BOSS_SIZE) { boss_9a0b0(GM_PASS); }
GM_HLE_INT(fn_8009A0C0, A(0), EN_BOSS_SIZE) { boss_9a0c0(GM_PASS); }
GM_HLE_INT(fn_8009A0D0, A(0), EN_BOSS_SIZE) { boss_9a0d0(GM_PASS); }
GM_HLE_INT(fn_8009A0E0, A(0), EN_BOSS_SIZE) { boss_9a0e0(GM_PASS); }
GM_HLE_INT(fn_8009A110, A(0), EN_BOSS_SIZE) { boss_9a110(GM_PASS); }
GM_HLE_INT(fn_8009A120, A(0), EN_BOSS_SIZE) { boss_9a120(GM_PASS); }
GM_HLE_INT(fn_8009A130, A(0), EN_BOSS_SIZE) { boss_9a130(GM_PASS); }
GM_HLE_INT(startSound__Q26dAudio13SndObjctEmy_cFUlUl, A(0), EN_BOSS_SIZE) { boss_startSound(GM_PASS); }
GM_HLE_INT(fn_8009A150, A(0), EN_BOSS_SIZE) { boss_9a150(GM_PASS); }
GM_HLE_INT(fn_8009A160, A(0), EN_BOSS_SIZE) { boss_9a160(GM_PASS); }
GM_HLE_INT(fn_8009A170, A(0), EN_BOSS_SIZE) { boss_9a170(GM_PASS); }
GM_HLE_INT(fn_8009A180, A(0), EN_BOSS_SIZE) { boss_9a180(GM_PASS); }
GM_HLE_INT(fn_8009A190, A(0), EN_BOSS_SIZE) { boss_9a190(GM_PASS); }
GM_HLE_INT(fn_8009A1A0, A(0), EN_BOSS_SIZE) { boss_9a1a0(GM_PASS); }
GM_HLE_INT(fn_8009A1B0, A(0), EN_BOSS_SIZE) { boss_9a1b0(GM_PASS); }
GM_HLE_INT(fn_8009A1C0, A(0), EN_BOSS_SIZE) { boss_9a1c0(GM_PASS); }
GM_HLE_INT(fn_8009A1D0, A(0), EN_BOSS_SIZE) { boss_9a1d0(GM_PASS); }
GM_HLE_INT(fn_8009A210, A(0), EN_BOSS_SIZE) { boss_9a210(GM_PASS); }
GM_HLE_INT(fn_8009A240, A(0), EN_BOSS_SIZE) { boss_9a240(GM_PASS); }
GM_HLE_INT(fn_8009A270, A(0), EN_BOSS_SIZE) { boss_9a270(GM_PASS); }
GM_HLE_INT(fn_8009A2A0, A(0), EN_BOSS_SIZE) { boss_9a2a0(GM_PASS); }
GM_HLE_INT(fn_8009A2E0, A(0), EN_BOSS_SIZE) { boss_9a2e0(GM_PASS); }
GM_HLE_INT(fn_8009A320, A(0), EN_BOSS_SIZE) { boss_9a320(GM_PASS); }
GM_HLE_INT(fn_8009E730, A(0), BOYO_SIZE) { boyo_9e730(GM_PASS); }
GM_HLE_INT(fn_8009E740, A(0), BOYO_SIZE) { boyo_9e740(GM_PASS); }
GM_HLE_INT(begin__12dEnBoyoMng_cFif, A(0), BOYO_SIZE) { boyo_begin(GM_PASS); }
GM_HLE_INT(HandlesOverallScale, A(0), BOYO_SIZE) { boyo_HandlesOverallScale(GM_PASS); }
GM_HLE_INT(fn_8009EAF0, A(0), EN_CARRY_SIZE) { carry_9eaf0(GM_PASS); }
GM_HLE_INT(fn_8009EB00, A(0), EN_CARRY_SIZE) { carry_9eb00(GM_PASS); }
GM_HLE_INT(fn_8009EB10, A(0), EN_CARRY_SIZE) { carry_ct(GM_PASS); }
GM_HLE_INT(fn_8009EB50, A(0), EN_CARRY_SIZE) { carry_setThrowSpeed(GM_PASS); }
GM_HLE_INT(fn_8009EBF0, A(0), EN_CARRY_SIZE) { carry_setThrowChangeState(GM_PASS); }
GM_HLE_INT(fn_8009EC10, A(0), EN_CARRY_SIZE) { carry_setPutOnChangeState(GM_PASS); }
GM_HLE_INT(fn_8009EC30, A(0), EN_CARRY_SIZE) { carry_setDeathInfo_CarryBgIn(GM_PASS); }
GM_HLE_INT(fn_8009ED10, A(0), EN_CARRY_SIZE) { carry_initializeState_Carry(GM_PASS); }
GM_HLE_INT(fn_8009EDB0, A(0), EN_CARRY_SIZE) { carry_finalizeState_Carry(GM_PASS); }
GM_HLE_INT(fn_8009EE30, A(0), EN_CARRY_SIZE) { carry_executeState_Carry(GM_PASS); }
GM_HLE_INT(fn_8009EF90, A(0), EN_CARRY_SIZE) { carry_initializeState_Throw(GM_PASS); }
GM_HLE_INT(fn_8009EFD0, A(0), EN_CARRY_SIZE) { carry_finalizeState_Throw(GM_PASS); }
GM_HLE_INT(fn_8009F000, A(0), EN_CARRY_SIZE) { carry_executeState_Throw(GM_PASS); }
GM_HLE_INT(fn_8009F010, A(0), EN_CARRY_SIZE) { carry_dt(GM_PASS); }
GM_HLE_INT(fn_8009F070, A(0), EN_CARRY_SIZE) { carry_sinit(GM_PASS); }
GM_HLE_INT(calcPlFumiCnt__10dEnCombo_cFP8dActor_c, A(0), 4) { combo_calcPlFumiCnt(GM_PASS); }
GM_HLE_INT(calcPlStarCnt__10dEnCombo_cFP8dActor_c, A(0), 4) { combo_calcPlStarCnt(GM_PASS); }
GM_HLE_INT(calcPlComboCnt__10dEnCombo_cFP8dActor_c, A(0), 4) { combo_calcPlComboCnt(GM_PASS); }
GM_HLE_INT(getQuakeScore__10dEnCombo_cCFi, A(0), 4) { combo_getQuakeScore(GM_PASS); }
GM_HLE_INT(getComboScore__10dEnCombo_cFi, A(0), 4) { combo_getComboScore(GM_PASS); }
GM_HLE_INT(fn_8009F770, A(0), 4) { combo_setComboScore(GM_PASS); }
GM_HLE_INT(fn_8009F7C0, A(0), EN_SIZE) { death_9f7c0(GM_PASS); }
GM_HLE_INT(fn_8009F7D0, A(0), EN_SIZE) { death_9f7d0(GM_PASS); }
GM_HLE_INT(fn_8009F7E0, A(0), EN_SIZE) { death_9f7e0(GM_PASS); }
GM_HLE_INT(fn_8009F7F0, A(0), EN_SIZE) { death_9f7f0(GM_PASS); }
GM_HLE_INT(fn_8009F800, A(0), EN_SIZE) { death_9f800(GM_PASS); }
GM_HLE_INT(fn_8009F810, A(0), EN_SIZE) { death_9f810(GM_PASS); }
GM_HLE_INT(fn_8009F820, A(0), EN_SIZE) { death_9f820(GM_PASS); }
GM_HLE_INT(fn_8009F830, A(0), EN_SIZE) { death_9f830(GM_PASS); }
GM_HLE_INT(collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Star(GM_PASS); }
GM_HLE_INT(collisionCat11_PipeCannon__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Cannon(GM_PASS); }
GM_HLE_INT(collisionCat5_Mario__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Slip(GM_PASS); }
GM_HLE_INT(collisionCatA_PenguinMario__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT(collisionCat8_FencePunch__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT(_vf108__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Large(GM_PASS); }
GM_HLE_INT(collisionCatD_Drill__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Spin(GM_PASS); }
GM_HLE_INT(collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT(collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT(collisionCat13_Hammer__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_YoshiBullet(GM_PASS); }
GM_HLE_INT(collisionCat14_YoshiFire__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_YoshiFire(GM_PASS); }
GM_HLE_INT(collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Shell(GM_PASS); }
GM_HLE_INT(collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { death_hitCallback_Fire(GM_PASS); }
GM_HLE_INT(fn_800A0B30, A(0), EN_SIZE) { death_setDeadMode(GM_PASS); }
GM_HLE_INT(OriginalPowBlockActivated, A(0), EN_SIZE) { death_setDeathInfo_Quake(GM_PASS); }
GM_HLE_INT(fn_800A0FB0, A(0), EN_SIZE) { death_setDeathInfo_YoshiFumi(GM_PASS); }
GM_HLE_INT(_vf140__5dEn_cFP13dStageActor_c, A(0), EN_SIZE) { death_setDeathInfo_Other(GM_PASS); }
GM_HLE_INT(killByDieFall__5dEn_cFP13dStageActor_c, A(0), EN_SIZE) { death_setDeathInfo_SpinFumi(GM_PASS); }
GM_HLE_INT(dieFumi_Begin__5dEn_cFv, A(0), EN_SIZE) { death_initializeState_DieFumi(GM_PASS); }
GM_HLE_INT(dieFumi_Execute__5dEn_cFv, A(0), EN_SIZE) { death_executeState_DieFumi(GM_PASS); }
GM_HLE_INT(dieFall_Execute__5dEn_cFv, A(0), EN_SIZE) { death_executeState_DieFall(GM_PASS); }
GM_HLE_INT(dieBigFall_Begin__5dEn_cFv, A(0), EN_SIZE) { death_initializeState_DieBigFall(GM_PASS); }
GM_HLE_INT(dieBigFall_End__5dEn_cFv, A(0), EN_SIZE) { death_finalizeState_DieBigFall(GM_PASS); }
GM_HLE_INT(dieBigFall_Execute__5dEn_cFv, A(0), EN_SIZE) { death_executeState_DieBigFall(GM_PASS); }
GM_HLE_INT(dieYoshiFumi_Begin__5dEn_cFv, A(0), EN_SIZE) { death_initializeState_DieYoshiFumi(GM_PASS); }
GM_HLE_INT(dieYoshiFumi_Execute__5dEn_cFv, A(0), EN_SIZE) { death_executeState_DieYoshiFumi(GM_PASS); }
GM_HLE_INT(dieOther_Begin__5dEn_cFv, A(0), EN_SIZE) { death_initializeState_DieOther(GM_PASS); }
GM_HLE_INT(playEnemyDownSound1__5dEn_cFv, A(0), EN_SIZE) { death_setDeathSound_Fire(GM_PASS); }
GM_HLE_INT(playHpdpSound1__5dEn_cFv, A(0), EN_SIZE) { death_setDeathSound_HipAttk(GM_PASS); }
GM_HLE_INT(playEnemyDownComboSound__5dEn_cFPv, A(0), EN_SIZE) { death_setDeathSound_Slip(GM_PASS); }
GM_HLE_INT(playHpdpSound2__5dEn_cFv, A(0), EN_SIZE) { death_setDeathSound_Spin(GM_PASS); }
GM_HLE_INT(fn_800A1E20, A(0), EN_SIZE) { death_sinit(GM_PASS); }
GM_HLE_INT(fn_800A7450, A(0), EN_MNG_SIZE) { mng_a7450(GM_PASS); }
GM_HLE_INT(createRevivalBallon__11dEnemyMng_cFR7mVec3_cii, A(0), EN_MNG_SIZE) { mng_createRevivalBallon(GM_PASS); }
GM_HLE_INT(fn_800A7540, A(0), EN_MNG_SIZE) { mng_a7540(GM_PASS); }
GM_HLE_INT(fn_800A7550, A(0), EN_MNG_SIZE) { mng_a7550(GM_PASS); }
GM_HLE_INT(fn_800A7560, A(0), EN_MNG_SIZE) { mng_a7560(GM_PASS); }
GM_HLE_INT(fn_800A7640, A(0), EN_MNG_SIZE) { mng_a7640(GM_PASS); }
GM_HLE_INT(demo_ivy_create__11dEnemyMng_cFP7mVec3_c, A(0), EN_MNG_SIZE) { mng_demo_ivy_create(GM_PASS); }
GM_HLE_INT(fn_800A76E0, A(0), EN_MNG_SIZE) { mng_a76e0(GM_PASS); }
GM_HLE_INT(fn_800A7740, A(0), EN_MNG_SIZE) { mng_a7740(GM_PASS); }
GM_HLE_INT(fn_800A77A0, A(0), EN_MNG_SIZE) { mng_a77a0(GM_PASS); }
GM_HLE_INT(fn_800A7860, A(0), EN_MNG_SIZE) { mng_a7860(GM_PASS); }
GM_HLE_INT(fn_800A7890, A(0), EN_MNG_SIZE) { mng_a7890(GM_PASS); }
GM_HLE_INT(fn_800A78D0, A(0), EN_MNG_SIZE) { mng_a78d0(GM_PASS); }
GM_HLE_INT(fn_800A79A0, A(0), EN_MNG_SIZE) { mng_a79a0(GM_PASS); }
GM_HLE_INT(fn_800A7BF0, A(0), EN_MNG_SIZE) { mng_a7bf0(GM_PASS); }
GM_HLE_INT(incQuakeComboCount__11dEnemyMng_cFi, A(0), EN_MNG_SIZE) { mng_incQuakeComboCount(GM_PASS); }
GM_HLE_INT(breakdownSE__11dEnemyMng_cFiRC7mVec3_c, A(0), EN_MNG_SIZE) { mng_breakdownSE(GM_PASS); }
GM_HLE_INT(fn_800A7D30, A(0), EN_MNG_SIZE) { mng_a7d30(GM_PASS); }
GM_HLE_INT(fn_800A7D80, A(0), EN_MNG_SIZE) { mng_a7d80(GM_PASS); }
GM_HLE_INT(fn_800A7DA0, A(0), EN_SIZE) { state_a7da0(GM_PASS); }
GM_HLE_INT(fn_800A7DB0, A(0), EN_SIZE) { state_a7db0(GM_PASS); }
GM_HLE_INT(fn_800A7DC0, A(0), EN_SIZE) { state_a7dc0(GM_PASS); }
GM_HLE_INT(fn_800A7DD0, A(0), EN_SIZE) { state_a7dd0(GM_PASS); }
GM_HLE_INT(fn_800A7DE0, A(0), EN_SIZE) { state_a7de0(GM_PASS); }
GM_HLE_INT(CreateIceActors__5dEn_cFv, A(0), EN_SIZE) { state_createIceActor(GM_PASS); }
GM_HLE_INT(_vf238__5dEn_cFv, A(0), EN_SIZE) { state_returnState_Ice(GM_PASS); }
GM_HLE_INT(eatIn_Execute__5dEn_cFv, A(0), EN_SIZE) { state_executeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_800A82C0, A(0), EN_SIZE) { state_sinit(GM_PASS); }

/* ================================================================== the directed test (RT_TEST_ENCORE=<frame>:<period>, inert without it)
   The dEn_c functions no input reaches - the base class's hit callbacks (most enemies take a hit through
   their own), the death setters and so the death states, the stomp / spin / Yoshi scores, jumps, sounds
   and effects, the combo and the enemy manager's counters: from game frame <frame> on, every <period>
   frames the first live enemy (its death flag clear) whose dEn_c::preExecute runs is handed the next case
   of the list below through its entry point - this enemy for r3 (or its combo, or the enemy manager),
   then for a dCc_c the enemy's own (mCc) and player 1's, player 1 for an actor, the enemy's position for
   a vector, 0 / 1 / 2 in turn for a number, f1 / f2 player 1's x and y. The call changes the game (the
   enemy dies, scores, sounds) the same way in both runs; r3 / f1 are logged ("encore"). The hook is in
   dEn_c::preExecute's entry point: leave beforeExecute__5dEn_cFv out of an orig: list. */
#define ET_GET_PLAYER       0x8005F900u /* daPyMng_c::getPlayer(i) */
#define ET_EN_DEAD          1074        /* u8: dEn_c's mDeathInfo is set (the enemy is dying) - by use */
#define ET_EN_COMBO         1296        /* dEnCombo_c mCombo - by use (hitCallback_Star) */
#define ET_CC               328         /* dCc_c mCc (dActor_c) */
#define ET_POS              172         /* mVec3_c mPos (x; y at +4) */
#define ET_DEAD_MAX         64          /* the enemies a case killed, left alone ... */
#define ET_DEAD_FRAMES      600         /* ... this many frames (deleted by then; the address may be reused) */
#define ET_FIRST_KILL       40          /* et_cases from here on kill the enemy */
typedef struct { const char *name; void (*fn)(ppc_context *, uint8_t *); const char *args; } et_case_t;
static const et_case_t et_cases[] = {
    /* the first letter: r3 - s the enemy, m its combo, M the enemy manager, - none (the rest from r3) */
    { "fumidamageEffect", hle_spawnHitEffectAtPosition__5dEn_cF7Point2d, "sv" },
    { "hipatkEffect", hle_doSomethingWithHardHitAndSoftHitEffects__5dEn_cF7Point3d, "sv" },
    { "fumidamageSE", hle_playEnemyDownSound2__5dEn_cFv, "svi" },
    { "quakeAction", hle_add2ToYSpeed__5dEn_cFv, "s" },
    { "checkDispIn", hle__vf218__5dEn_cFv, "s" },
    { "Normal_VsEnHitCheck", hle_spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitYoshiEat", hle_eatenByYoshiProbably__5dEn_cFv, "scC" },
    { "getPl_UDflag", hle_fn_800962A0, "sv" },
    { "MameFumiJumpSet", hle__vf254__5dEn_cFPv, "sp" },
    { "YoshiFumiJumpSet", hle__vf258__5dEn_cFPv, "sp" },
    { "YoshiFumiScoreSet", hle__vf25C__5dEn_cFPv, "sp" },
    { "SpinFumiJumpSet", hle_fn_80096780, "sp" },
    { "SpinFumiScoreSet", hle_fn_80096790, "sp" },
    { "spinfumiSE", hle__vf268__5dEn_cFPv, "sp" },
    { "yoshifumiSE", hle__vf278__5dEn_cFPv, "sp" },
    { "mamefumiSE", hle_playMameStepSound__5dEn_cFv, "sp" },
    { "fumistepSE", hle_fn_80096CA0, "sp" },
    { "yoshifumistepSE", hle_fn_80096D00, "sp" },
    { "spinfumiEffect", hle_spawnHitEffectAtPositionAgain__5dEn_cF7Point2d, "sp" },
    { "yoshifumiEffect", hle__vf27C__5dEn_cFv, "sp" },
    { "mamefumiEffect", hle__vf274__5dEn_cFv, "sp" },
    { "EnLavaCheck", hle_fn_800975F0, "sv" },
    { "Area_X_check", hle_fn_80097800, "s" },
    { "Area_XY_check", hle_CheckIfPlayerBelow__5dEn_cFff, "s" },
    { "fireballInvalid", hle_fn_80097E50, "scC" },
    { "setDeathSound_Fire", hle_playEnemyDownSound1__5dEn_cFv, "s" },
    { "setDeathSound_HipAttk", hle_playHpdpSound1__5dEn_cFv, "s" },
    { "setDeathSound_Slip", hle_playEnemyDownComboSound__5dEn_cFPv, "sp" },
    { "setDeathSound_Spin", hle_playHpdpSound2__5dEn_cFv, "s" },
    { "getQuakeScore", hle_getQuakeScore__10dEnCombo_cCFi, "mi" },
    { "getComboScore", hle_getComboScore__10dEnCombo_cFi, "mi" },
    { "calcPlStarCnt", hle_calcPlStarCnt__10dEnCombo_cFP8dActor_c, "-p" },
    { "calcPlComboCnt", hle_calcPlComboCnt__10dEnCombo_cFP8dActor_c, "-p" },
    { "incQuakeComboCount", hle_incQuakeComboCount__11dEnemyMng_cFi, "Mi" },
    { "breakdownSE", hle_breakdownSE__11dEnemyMng_cFiRC7mVec3_c, "Miv" },
    { "slipBound", hle_fn_80097B90, "sp" },
    { "setEatTongueOff", hle_disableEatIn__5dEn_cFv, "sp" },
    { "calcEatInScale", hle_fn_80097DF0, "sp" },
    { "createRevivalBallon", hle_createRevivalBallon__11dEnemyMng_cFR7mVec3_cii, "Mvii" },
    { "demo_ivy_create", hle_demo_ivy_create__11dEnemyMng_cFP7mVec3_c, "Mv" },
    /* these kill the enemy (its death state runs from the next frame) */
    { "hitCallback_Star", hle_collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Cannon", hle_collisionCat11_PipeCannon__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Slip", hle_collisionCat5_Mario__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_PenguinSlide", hle_collisionCatA_PenguinMario__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_WireNet", hle_collisionCat8_FencePunch__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Large", hle__vf108__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Spin", hle_collisionCatD_Drill__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_HipAttk", hle_collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_YoshiHipAttk", hle_collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_YoshiBullet", hle_collisionCat13_Hammer__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_YoshiFire", hle_collisionCat14_YoshiFire__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Shell", hle_collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "hitCallback_Fire", hle_collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "setDeadMode", hle_fn_800A0B30, "spi" },
    { "setDeathInfo_Quake", hle_OriginalPowBlockActivated, "si" },
    { "setDeathInfo_YoshiFumi", hle_fn_800A0FB0, "sp" },
    { "setDeathInfo_Other", hle__vf140__5dEn_cFP13dStageActor_c, "sp" },
    { "setDeathInfo_SpinFumi", hle_killByDieFall__5dEn_cFP13dStageActor_c, "spi" },
    { "Normal_VsYoshiHitCheck", hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics, "scC" },
    { "setDamage", hle__vf220__5dEn_cFPv, "sp" },
    { "setEatSpitOut", hle__vf8C__5dEn_cFPv, "sp" },
    { "block_hit_init", hle_kill__5dEn_cFv, "s" },
    { "createIceActor", hle_CreateIceActors__5dEn_cFv, "s" },
};
#define ET_NCASES ((uint32_t)(sizeof et_cases / sizeof *et_cases))

/* ================================================================== the self-test (RT_GM_SELFTEST=encore)
   The leaves (the object's fields and their arguments only) on random object contents (0x600 bytes of the
   first enemy whose preExecute runs: dEnBoss_c's extent) and random arguments, against the PowerPC
   versions; the object is put back afterwards. Letter 'o': a pointer into the object. */
static gptr et_self;
static float et_rfloat(void) {
    static const float v[] = { 0.0f, 1.0f, -1.0f, 0.5f, 2.0f, 100.0f, -64.0f, 3.5f };
    uint32_t r = gm_rand();
    return r & 8 ? v[r % 8] : (float)(int32_t)(gm_rand() % 4000) / 16.0f - 125.0f;
}
static void et_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < EN_BOSS_SIZE; a += 4) {
        uint32_t k = gm_rand() % 4;
        if (k == 0) gm_set_f32(et_self + a, et_rfloat());
        else if (k == 1) gm_set_u32(et_self + a, gm_rand() % 10);
        else gm_set_u32(et_self + a, gm_rand() & gm_rand());
    }
    for (int i = 1; i <= 4; i++) ctx->f[i].d = ctx->ps1[i] = et_rfloat();
}
static uint32_t et_arg(char k) {
    return k == 'o' ? et_self + (gm_rand() % 0x100 & ~3u) : 0xDEADBEEFu;
}
static const gm_test_t et_tests[] = {
    GM_TEST(add2ToYSpeed__5dEn_cFv, GMV_RET, ""), GM_TEST(spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics, GMV_RET, ""), GM_TEST(eatenByYoshiProbably__5dEn_cFv, GMV_RET, ""),
    GM_TEST(_vf27C__5dEn_cFv, GMV_RET, ""), GM_TEST(_vf274__5dEn_cFv, GMV_RET, ""), GM_TEST(fn_80098120, GMV_RET, ""),
    GM_TEST(fn_80098220, GMV_RET, "o"), GM_TEST(fn_800986F0, GMV_RET, ""), GM_TEST(fn_80098780, GMV_RET, ""),
    GM_TEST(fn_800988E0, GMV_RET, ""), GM_TEST(fn_800988F0, GMV_RET, ""), GM_TEST(fn_80098C90, GMV_RET, ""),
    GM_TEST(fn_80098CA0, GMV_RET, ""), GM_TEST(fn_80098F70, GMV_RET, ""), GM_TEST(fn_80098F80, GMV_RET, ""),
    GM_TEST(fn_80098F90, GMV_RET, ""), GM_TEST(fn_80098FA0, GMV_RET, ""), GM_TEST(fn_80098FE0, GMV_RET, ""),
    GM_TEST(fn_80098FF0, GMV_RET, ""), GM_TEST(fn_80099000, GMV_RET, ""), GM_TEST(fn_80099010, GMV_RET, ""),
    GM_TEST(fn_80099040, GMV_RET, ""), GM_TEST(fn_80099050, GMV_RET, ""), GM_TEST(fn_800992B0, GMV_RET, ""),
    GM_TEST(fn_800992C0, GMV_RET, ""), GM_TEST(fn_800992D0, GMV_RET, ""), GM_TEST(fn_80099300, GMV_RET, ""),
    GM_TEST(fn_800993A0, GMV_RET, ""), GM_TEST(fn_800993B0, GMV_RET, ""), GM_TEST(fn_80099600, GMV_RET, ""),
    GM_TEST(fn_80099610, GMV_RET, ""), GM_TEST(fn_80099620, GMV_RET, ""), GM_TEST(fn_80099650, GMV_RET, ""),
    GM_TEST(fn_80099680, GMV_RET, ""), GM_TEST(fn_80099CD0, GMV_RET, ""), GM_TEST(fn_80099D00, GMV_RET, ""),
    GM_TEST(fn_80099D30, GMV_RET, ""), GM_TEST(fn_80099ED0, GMV_RET, ""), GM_TEST(fn_80099F00, GMV_RET, ""),
    GM_TEST(fn_80099F10, GMV_RET, ""), GM_TEST(fn_80099F20, GMV_RET, ""), GM_TEST(fn_80099F30, GMV_RET, ""),
    GM_TEST(fn_80099F40, GMV_RET, ""), GM_TEST(fn_80099F50, GMV_RET, ""), GM_TEST(fn_80099F60, GMV_RET, ""),
    GM_TEST(fn_80099F70, GMV_RET, ""), GM_TEST(fn_8009A070, GMV_RET, ""), GM_TEST(fn_8009A080, GMV_RET, ""),
    GM_TEST(fn_8009A090, GMV_RET, ""), GM_TEST(fn_8009A0A0, GMV_RET, ""), GM_TEST(fn_8009A0B0, GMV_RET, ""),
    GM_TEST(fn_8009A0C0, GMV_RET, ""), GM_TEST(fn_8009A0D0, GMV_RET, ""), GM_TEST(fn_8009A110, GMV_RET, ""),
    GM_TEST(fn_8009A150, GMV_RET, ""), GM_TEST(fn_8009A160, GMV_RET, ""), GM_TEST(fn_8009A170, GMV_RET, ""),
    GM_TEST(fn_8009A180, GMV_RET, ""), GM_TEST(fn_8009A190, GMV_RET, ""), GM_TEST(fn_8009A1A0, GMV_RET, ""),
    GM_TEST(fn_8009A1B0, GMV_RET, ""), GM_TEST(fn_8009A1C0, GMV_RET, ""), GM_TEST(fn_8009A1D0, GMV_RET, "k"),
    GM_TEST(fn_8009A210, GMV_RET, ""), GM_TEST(fn_8009A240, GMV_RET, ""), GM_TEST(fn_8009A270, GMV_RET, ""),
    GM_TEST(fn_8009A2A0, GMV_RET, ""), GM_TEST(fn_8009E730, GMV_RET, ""), GM_TEST(fn_8009E740, GMV_RET, ""),
    GM_TEST(begin__12dEnBoyoMng_cFif, GMV_RET, "v"), GM_TEST(HandlesOverallScale, GMV_RET, ""), GM_TEST(fn_8009EB50, GMV_RET, "o"),
    GM_TEST(fn_8009EF90, GMV_RET, ""), GM_TEST(fn_8009EFD0, GMV_RET, ""), GM_TEST(fn_8009F000, GMV_RET, ""),
    GM_TEST(getQuakeScore__10dEnCombo_cCFi, GMV_RET, "n"), GM_TEST(getComboScore__10dEnCombo_cFi, GMV_RET, "n"), GM_TEST(fn_800A7450, GMV_RET, ""),
    GM_TEST(fn_800A76E0, GMV_RET, ""), GM_TEST(fn_800A7740, GMV_RET, ""), GM_TEST(fn_800A78D0, GMV_RET, "vk"),
    GM_TEST(fn_800A7BF0, GMV_RET, ""), GM_TEST(fn_800A7D80, GMV_RET, "k"),
};
static void et_selftest(GM_CTX, gptr self) {
    if (!gm_selftest_wanted("encore")) return;
    et_self = self;
    ppc_context keep = *ctx;
    const gptr ranges[] = { self, EN_BOSS_SIZE };
    const gm_selftest_t t = { "encore", et_tests, (int)(sizeof et_tests / sizeof *et_tests), 300, ranges, 1, et_randomize, et_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

static void en_test_encore(GM_CTX) {
    const gptr self = R(3);
    static int on = -1;
    static unsigned long long first, period, last = ~0ull;
    static uint32_t n;
    if (on < 0) {
        const char *e = getenv("RT_TEST_ENCORE");
        on = e && *e && sscanf(e, "%llu:%llu", &first, &period) == 2 && period > 0;
    }
    et_selftest(GM_PASS, self);
    if (!on || g_frames_presented < first || g_frames_presented == last || (g_frames_presented - first) % period) return;
    if (gm_u8(self + ET_EN_DEAD)) return;
    static gptr dead[ET_DEAD_MAX]; static unsigned long long dead_until[ET_DEAD_MAX];
    for (int i = 0; i < ET_DEAD_MAX; i++)
        if (dead[i] == self && g_frames_presented < dead_until[i]) return;   /* (killed by an earlier case: dying) */
    ppc_context keep = *ctx;
    const gptr pl = rt_gcall(ctx, base, ET_GET_PLAYER, 1, 0);
    *ctx = keep;
    if (!pl) return;
    last = g_frames_presented;
    const et_case_t *c = &et_cases[n % ET_NCASES];
    const uint32_t k = (n / ET_NCASES) % 3;
    n++;
    if (c - et_cases >= ET_FIRST_KILL) {
        static int d;
        dead[d] = self; dead_until[d] = g_frames_presented + ET_DEAD_FRAMES; d = (d + 1) % ET_DEAD_MAX;
    }
    int r = 3;
    const char *a = c->args;
    if (*a == 's') ctx->r[r++] = self;
    else if (*a == 'm') ctx->r[r++] = self + ET_EN_COMBO;
    else if (*a == 'M') ctx->r[r++] = gm_u32(DENEMYMNG_C_M_INSTANCE);
    for (a++; *a && r <= 10; a++)
        ctx->r[r++] = *a == 'c' ? self + ET_CC : *a == 'C' ? pl + ET_CC : *a == 'p' ? pl : *a == 'v' ? self + ET_POS : k;
    ctx->f[1].d = ctx->ps1[1] = gm_f32(pl + ET_POS);
    ctx->f[2].d = ctx->ps1[2] = gm_f32(pl + ET_POS + 4);
    const uint32_t sp = ctx->r[1], lr = ctx->lr;
    c->fn(ctx, base);
    double f1 = ctx->f[1].d; uint64_t fb; memcpy(&fb, &f1, 8);
    rt_log("encore", "frame %llu: %s on %08X (k %u) r3 %08X f1 %016llX sp %s", g_frames_presented, c->name, self, k,
           ctx->r[3], (unsigned long long)fb, ctx->r[1] == sp && ctx->lr == lr ? "ok" : "MOVED");
    *ctx = keep;
}
