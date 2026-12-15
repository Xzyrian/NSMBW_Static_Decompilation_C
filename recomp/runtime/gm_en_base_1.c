/* gm_en_base_1.c - the enemy base classes in the main program (1/3): daBossDemo_c, daBullet_c,
 * the giant skewer base (by use), daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c and the balloon-coin
 * base (by use), E2 0x8001CBB0-0x800281C0 - the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_dol-en-base-1.md). 366 functions, all recompiled only
 * before.
 * Not here: the StateID template copies in the range (gm_state_ids.c, 40), and the three
 * sStateStateMgr_c<dActorMultiState_c ...> methods (getStateID, executeState, getOldStateID: 20 bytes
 * each, their mangled names are no C identifier for hle_funcs.txt - left recompiled), and seven
 * weak copies whose names the RELs' symbol maps also have (dEn_c::isFunsui / beginFunsui /
 * endFunsui / calcBoyonScale / isQuakeDamage, dIceInfo::~dIceInfo, m3d::anmChr_c::~anmChr_c:
 * hle_funcs.txt lists by name, so listing one would replace the REL copies too - left recompiled).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them; the classes' virtuals and states
 * from their vtables and StateIDs, read against NSMBW-Decomp's headers (reference only, nothing
 * copied); the rest by address, with a comment of what each calls and uses ("by use": a reading of
 * its calls and fields, not of every branch). The classes' own field offsets stay numbers (the
 * common actor fields are named); the addresses are #defines, named from the symbol map where it
 * has them, the float constants by value.
 *
 * Converted from the recompiled bodies by a script, the branches structured by a second one (no
 * PowerPC-branch gotos: if / else, for (;;) with break / continue; a short-circuit condition may
 * load the value it tests in a comma expression, as the PowerPC code loads it between the two
 * branches), checked by a third that runs each native against its conversion on random registers
 * and memory with the calls stubbed (HANDOFF). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as
 * the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define LFD(n, a)   (ctx->f[n].u = ld64(base, (a)))             /* lfd: ps0 only */
#define STFD(a, n)  st64(base, (a), ctx->f[n].u)
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* a single-precision result: both halves */
/* lis rN, HA16(address): the high half the following addi / load adds the low half to */
#define HA16(a)     ((((uint32_t)(a)) + 0x8000u) & 0xFFFF0000u)
/* bctrl: the call through CTR (a virtual call: CTR = the vtable's slot) */
#define BCTRL(ra)   (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))
#define EB_VERIFY_LEN 0x1000                    /* (the memory after r3 a verify puts back: the object) */

/* ---- the addresses the bodies use (the main program's data; floats by value) */
#define DACTORMNG_C_M_INSTANCE      0x80429D40u /* m_instance__11dActorMng_c */
#define DAPYDEMOMNG_C_MSPINSTANCE   0x80429C94u /* mspInstance__13daPyDemoMng_c */
#define DAPYMNG_C_MNUM              0x80429CA0u /* mNum__9daPyMng_c */
#define DAPYMNG_C_MPLAYERTYPE       0x80354E60u /* mPlayerType__9daPyMng_c */
#define DAPYMNG_C_MREST             0x80354E90u /* mRest__9daPyMng_c */
#define DAUDIO_G_PSNDOBJEMY         0x80429D5Cu /* g_pSndObjEmy__6dAudio */
#define DAUDIO_G_PSNDOBJMAP         0x80429D60u /* g_pSndObjMap__6dAudio */
#define DBG_C_M_BG_P                0x80429DD0u /* m_bg_p__5dBg_c */
#define DEFFACTORMNG_C_M_INSTANCE   0x80429EE8u /* m_instance__14dEffActorMng_c */
#define DENEMYMNG_C_M_INSTANCE      0x80429F10u /* m_instance__11dEnemyMng_c */
#define DEN_C_STATEID_DIEFALL       0x80357BF4u /* StateID_DieFall__5dEn_c */
#define DEN_C_STATEID_DIEFUMI       0x80357BB4u /* StateID_DieFumi__5dEn_c */
#define DINFO_C_M_STARTGAMEINFO     0x80315B90u /* m_startGameInfo__7dInfo_c */
#define DQUAKE_C_M_INSTANCE         0x8042A008u /* m_instance__8dQuake_c */
#define DSCSTAGE_C_M_EXEFRAME       0x8042A200u /* m_exeFrame__10dScStage_c */
#define DSCSTAGE_C_M_INSTANCE       0x8042A1C8u /* m_instance__10dScStage_c */
#define DSCSTAGE_C_M_OTEHONCLEAR_P  0x8042A1F0u /* m_OtehonClear_p__10dScStage_c */
#define DSTAGEACTORMGR_C_INSTANCE   0x80429D48u /* instance__16dStageActorMgr_c */
#define DSTATEBASE_C_MNOSTATE       0x80377A04u /* mNoState__12dStateBase_c */
#define DVDCLASS                    0x8042A038u /* DVDClass */
#define D_80020001                  0x80020001u /* (?, by use) */
#define D_802EE0E8                  0x802EE0E8u /* (rodata, by use) */
#define D_802EE148                  0x802EE148u /* (rodata, by use) */
#define D_802EE180                  0x802EE180u /* (rodata, by use) */
#define D_802EE2C0                  0x802EE2C0u /* (rodata, by use) */
#define D_802EE2D0                  0x802EE2D0u /* (rodata, by use) */
#define D_802EE2E0                  0x802EE2E0u /* (rodata, by use) */
#define D_802EE2F0                  0x802EE2F0u /* (rodata, by use) */
#define D_802EE308                  0x802EE308u /* (rodata, by use) */
#define D_802EE320                  0x802EE320u /* (rodata, by use) */
#define D_802EE368                  0x802EE368u /* (rodata, by use) */
#define D_802EE3B0                  0x802EE3B0u /* (rodata, by use) */
#define D_802EE3F0                  0x802EE3F0u /* (rodata, by use) */
#define D_802EE410                  0x802EE410u /* (rodata, by use) */
#define D_802EE430                  0x802EE430u /* (rodata, by use) */
#define D_802EE450                  0x802EE450u /* (rodata, by use) */
#define D_802EE474                  0x802EE474u /* (rodata, by use) */
#define D_802EE4B0                  0x802EE4B0u /* (rodata, by use) */
#define D_802EE4D4                  0x802EE4D4u /* (rodata, by use) */
#define D_802EE4E0                  0x802EE4E0u /* (rodata, by use) */
#define D_803014E0                  0x803014E0u /* (data, by use) */
#define D_80301754                  0x80301754u /* (data, by use) */
#define D_803017C0                  0x803017C0u /* (data, by use) */
#define D_80301B5C                  0x80301B5Cu /* (data, by use) */
#define D_80301BC8                  0x80301BC8u /* (data, by use) */
#define D_80301BDC                  0x80301BDCu /* (data, by use) */
#define D_80301BE8                  0x80301BE8u /* (data, by use) */
#define D_80301E98                  0x80301E98u /* (data, by use) */
#define D_80302358                  0x80302358u /* (data, by use) */
#define D_803023C0                  0x803023C0u /* (data, by use) */
#define D_803023D0                  0x803023D0u /* (data, by use) */
#define D_803023E0                  0x803023E0u /* (data, by use) */
#define D_803023F4                  0x803023F4u /* (data, by use) */
#define D_80302408                  0x80302408u /* (data, by use) */
#define D_80302978                  0x80302978u /* (data, by use) */
#define D_803029E0                  0x803029E0u /* (data, by use) */
#define D_80302CAC                  0x80302CACu /* (data, by use) */
#define D_80302D18                  0x80302D18u /* (data, by use) */
#define D_80302D68                  0x80302D68u /* (data, by use) */
#define D_80352658                  0x80352658u /* (bss, by use) */
#define D_80352670                  0x80352670u /* (bss, by use) */
#define D_803526B0                  0x803526B0u /* (bss, by use) */
#define D_80352730                  0x80352730u /* (bss, by use) */
#define D_80352768                  0x80352768u /* (bss, by use) */
#define D_80352774                  0x80352774u /* (bss, by use) */
#define D_803527B4                  0x803527B4u /* (bss, by use) */
#define D_803527F4                  0x803527F4u /* (bss, by use) */
#define D_80352968                  0x80352968u /* (bss, by use) */
#define D_80352974                  0x80352974u /* (bss, by use) */
#define D_80352A28                  0x80352A28u /* (bss, by use) */
#define D_80352BA8                  0x80352BA8u /* (bss, by use) */
#define D_80352BB4                  0x80352BB4u /* (bss, by use) */
#define D_80352BF4                  0x80352BF4u /* (bss, by use) */
#define D_80352C74                  0x80352C74u /* (bss, by use) */
#define D_80352CB4                  0x80352CB4u /* (bss, by use) */
#define D_80352CF4                  0x80352CF4u /* (bss, by use) */
#define D_80352DA8                  0x80352DA8u /* (bss, by use) */
#define D_80352DB4                  0x80352DB4u /* (bss, by use) */
#define D_80352DE8                  0x80352DE8u /* (bss, by use) */
#define D_80352E04                  0x80352E04u /* (bss, by use) */
#define D_80353A64                  0x80353A64u /* (bss, by use) */
#define D_80358004                  0x80358004u /* (bss, by use) */
#define D_80427810                  0x80427810u /* (sdata, by use) */
#define D_80427818                  0x80427818u /* (sdata, by use) */
#define D_80427820                  0x80427820u /* (sdata, by use) */
#define D_80427828                  0x80427828u /* (sdata, by use) */
#define D_80427830                  0x80427830u /* (sdata, by use) */
#define D_80427838                  0x80427838u /* (sdata, by use) */
#define D_80427840                  0x80427840u /* (sdata, by use) */
#define D_80427848                  0x80427848u /* (sdata, by use) */
#define D_80427850                  0x80427850u /* (sdata, by use) */
#define D_80429C50                  0x80429C50u /* (sbss, by use) */
#define D_80429E18                  0x80429E18u /* (sbss, by use) */
#define D_80429FB0                  0x80429FB0u /* (sbss, by use) */
#define D_8042B220                  0x8042B220u /* (sdata2, by use) */
#define D_8042B2B0                  0x8042B2B0u /* (sdata2, by use) */
#define D_8042B2B8                  0x8042B2B8u /* (sdata2, by use) */
#define D_8042B2D0                  0x8042B2D0u /* (sdata2, by use) */
#define D_8042B2D8                  0x8042B2D8u /* (sdata2, by use) */
#define D_8042B338                  0x8042B338u /* (sdata2, by use) */
#define D_8042C1A4                  0x8042C1A4u /* (sdata2, by use) */
#define D_8042C1B0                  0x8042C1B0u /* (sdata2, by use) */
#define D_8042CF6C                  0x8042CF6Cu /* (sdata2, by use) */
#define D_8042CF84                  0x8042CF84u /* (sdata2, by use) */
#define D_8042FBE0                  0x8042FBE0u /* (sbss2, by use) */
#define D_I2F_S                     0x8042B260u /* the int-to-float constant 2^52 + 2^31 (sdata2) */
#define D_I2F_S_B318                0x8042B318u /* the int-to-float constant 2^52 + 2^31 (sdata2) */
#define D_I2F_U                     0x8042B288u /* the int-to-float constant 2^52 (sdata2) */
#define ENEMYBOUNCEVALUE            0x8042A310u /* EnemyBounceValue */
#define FN_80014200                 0x80014200u /* fn_80014200 */
#define FN_8001D690                 0x8001D690u /* fn_8001D690 */
#define FN_8001D710                 0x8001D710u /* fn_8001D710 */
#define FN_8001DF60                 0x8001DF60u /* fn_8001DF60 */
#define FN_8001F380                 0x8001F380u /* fn_8001F380 */
#define FN_80020800                 0x80020800u /* fn_80020800 */
#define FN_80020850                 0x80020850u /* fn_80020850 */
#define FN_80020890                 0x80020890u /* fn_80020890 */
#define FN_80023920                 0x80023920u /* fn_80023920 */
#define FN_80026850                 0x80026850u /* fn_80026850 */
#define FN_80026FB0                 0x80026FB0u /* fn_80026FB0 */
#define FN_DICEINFO_DT              0x80024C20u /* __dt__8dIceInfoFv */
#define F_0                         0x8042B22Cu /* 0f (sdata2) */
#define F_0_0546875                 0x8042B2A4u /* 0.0546875f (sdata2) */
#define F_0_0625                    0x8042B27Cu /* 0.0625f (sdata2) */
#define F_0_281                     0x8042B2F8u /* 0.281f (sdata2) */
#define F_0_2815                    0x8042B29Cu /* 0.2815f (sdata2) */
#define F_0_3                       0x8042B378u /* 0.3f (sdata2) */
#define F_0_35                      0x8042B238u /* 0.35f (sdata2) */
#define F_0_5                       0x8042B320u /* 0.5f (sdata2) */
#define F_0_5_B370                  0x8042B370u /* 0.5f (sdata2) */
#define F_0_B268                    0x8042B268u /* 0f (sdata2) */
#define F_0_B294                    0x8042B294u /* 0f (sdata2) */
#define F_0_B300                    0x8042B300u /* 0f (sdata2) */
#define F_0_B360                    0x8042B360u /* 0f (sdata2) */
#define F_1                         0x8042B254u /* 1f (sdata2) */
#define F_10                        0x8042B284u /* 10f (sdata2) */
#define F_128                       0x8042B358u /* 128f (sdata2) */
#define F_14                        0x8042B280u /* 14f (sdata2) */
#define F_14_B30C                   0x8042B30Cu /* 14f (sdata2) */
#define F_1500                      0x8042B2C0u /* 1500f (sdata2) */
#define F_16                        0x8042B2E4u /* 16f (sdata2) */
#define F_16_B304                   0x8042B304u /* 16f (sdata2) */
#define F_16_B398                   0x8042B398u /* 16f (sdata2) */
#define F_1_1                       0x8042B330u /* 1.1f (sdata2) */
#define F_1_13                      0x8042B334u /* 1.13f (sdata2) */
#define F_1_28125                   0x8042B2A8u /* 1.28125f (sdata2) */
#define F_1_3                       0x8042B32Cu /* 1.3f (sdata2) */
#define F_1_75                      0x8042B234u /* 1.75f (sdata2) */
#define F_1_B258                    0x8042B258u /* 1f (sdata2) */
#define F_1_B2A0                    0x8042B2A0u /* 1f (sdata2) */
#define F_1_B308                    0x8042B308u /* 1f (sdata2) */
#define F_1_B374                    0x8042B374u /* 1f (sdata2) */
#define F_2                         0x8042B298u /* 2f (sdata2) */
#define F_2160                      0x8042B208u /* 2160f (sdata2) */
#define F_24                        0x8042B2E0u /* 24f (sdata2) */
#define F_256                       0x8042B270u /* 256f (sdata2) */
#define F_256_BB0C                  0x8042BB0Cu /* 256f (sdata2) */
#define F_2_75                      0x8042B244u /* 2.75f (sdata2) */
#define F_2_B324                    0x8042B324u /* 2f (sdata2) */
#define F_32                        0x8042B2E8u /* 32f (sdata2) */
#define F_3_75                      0x8042B23Cu /* 3.75f (sdata2) */
#define F_3_9                       0x8042C2D4u /* 3.9f (sdata2) */
#define F_4                         0x8042B24Cu /* 4f (sdata2) */
#define F_40                        0x8042B310u /* 40f (sdata2) */
#define F_40_B390                   0x8042B390u /* 40f (sdata2) */
#define F_4_B340                    0x8042B340u /* 4f (sdata2) */
#define F_4_B384                    0x8042B384u /* 4f (sdata2) */
#define F_512                       0x8042B274u /* 512f (sdata2) */
#define F_5500                      0x8042B240u /* 5500f (sdata2) */
#define F_5500_B26C                 0x8042B26Cu /* 5500f (sdata2) */
#define F_5500_B2C8                 0x8042B2C8u /* 5500f (sdata2) */
#define F_5500_B328                 0x8042B328u /* 5500f (sdata2) */
#define F_5500_B348                 0x8042B348u /* 5500f (sdata2) */
#define F_5500_B380                 0x8042B380u /* 5500f (sdata2) */
#define F_5750                      0x8042B248u /* 5750f (sdata2) */
#define F_6                         0x8042B33Cu /* 6f (sdata2) */
#define F_64                        0x8042B35Cu /* 64f (sdata2) */
#define F_6500                      0x8042B250u /* 6500f (sdata2) */
#define F_7                         0x8042B278u /* 7f (sdata2) */
#define F_7_B344                    0x8042B344u /* 7f (sdata2) */
#define F_8                         0x8042B2F0u /* 8f (sdata2) */
#define F_80                        0x8042BB08u /* 80f (sdata2) */
#define F_8_B364                    0x8042B364u /* 8f (sdata2) */
#define F_M0_015625                 0x8042B368u /* -0.015625f (sdata2) */
#define F_M0_15625                  0x8042B38Cu /* -0.15625f (sdata2) */
#define F_M0_1875                   0x8042B230u /* -0.1875f (sdata2) */
#define F_M0_24374999               0x8042C2D0u /* -0.24374999f (sdata2) */
#define F_M0_5                      0x8042B36Cu /* -0.5f (sdata2) */
#define F_M2                        0x8042B2FCu /* -2f (sdata2) */
#define F_M2500                     0x8042B25Cu /* -2500f (sdata2) */
#define F_M2500_B2C4                0x8042B2C4u /* -2500f (sdata2) */
#define F_M2_B37C                   0x8042B37Cu /* -2f (sdata2) */
#define F_M30                       0x8042B20Cu /* -30f (sdata2) */
#define F_M32                       0x8042B2ECu /* -32f (sdata2) */
#define F_M3580                     0x8042B2F4u /* -3580f (sdata2) */
#define F_M4                        0x8042C2D8u /* -4f (sdata2) */
#define F_M478                      0x8042B210u /* -478f (sdata2) */
#define F_M4_5                      0x8042B228u /* -4.5f (sdata2) */
#define F_M7                        0x8042B394u /* -7f (sdata2) */
#define F_M8                        0x8042B388u /* -8f (sdata2) */
#define MEF_LEVELEFFECT_C_VT        0x80329958u /* __vt__Q23mEf13levelEffect_c */
#define MHEAP_GAMEHEAPS             0x80377C48u /* gameHeaps__5mHeap */

/* ==============================================================================================
 * E2 0x8001CBB0-0x8001DA50: daBossDemo_c, the base of the boss battles' cutscene managers
 * (NSMBW-Decomp d_a_boss_demo.hpp): its states Ready / BattleStDemo / BattleIn / BattleEdDemo,
 * the battle result, the Super Guide retry, the unit's static init
 */
/* 0x8001CBB0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bd_1cbb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001CBC0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bd_1cbc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001CBD0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bd_1cbd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001CBE0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bd_1cbe0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001CBF0: create (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fBase_c::Delete; 3 virtual calls; uses DACTORMNG_C_M_INSTANCE, D_80352670 */
static void bd_create(GM_CTX) {
    I2_FN(0x8001CBF0u);
    NV_R(31, R(3));
    R(4) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(0) = gm_u32(R(4) + 24);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(R(4) + 24, R(3));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 312);
        ctx->ctr = R(12);
        BCTRL(0x8001CC34u);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80352670;
        ctx->ctr = R(12);
        BCTRL(0x8001CC50u);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        BCTRL(0x8001CC64u);
        R(3) = 1;
    } else {
        BL(0x8001CC18u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    }
}

/* 0x8001CC80: initialize (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_initialize(GM_CTX) {
}

/* 0x8001CC90 (by use) */
static void bd_1cc90(GM_CTX) {
    R(3) = R(3) + 24;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001CCA0 (by use) */
static void bd_1cca0(GM_CTX) {
    R(3) = R(3) + 24;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001CCB0: daBossDemo_c::onExecute (the symbol map's): 1 virtual call */
static void bd_onExecute(GM_CTX) {
    I2_FN(0x8001CCB0u);
    R(0) = ctx->lr;
    R(3) = R(3) + 916;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8001CCCCu);
    R(3) = 1;
}

/* 0x8001CCE0 (by use) */
static void bd_1cce0(GM_CTX) {
    R(3) = R(3) + 24;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001CCF0: daBossDemo_c::onDraw (the symbol map's) */
static void bd_onDraw(GM_CTX) {
    R(3) = 1;
}

/* 0x8001CD00: daBossDemo_c::willBeDeleted (the symbol map's) */
static void bd_willBeDeleted(GM_CTX) {
}

/* 0x8001CD10: daBossDemo_c::onDelete (the symbol map's) */
static void bd_onDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8001CD20 (by use): calls fn; uses D_80429FB0, DAPYMNG_C_MPLAYERTYPE, DAPYMNG_C_MREST */
static void bd_1cd20(GM_CTX) {
    I2_FN(0x8001CD20u);
    R(0) = ctx->lr;
    NV_R(29, gm_u32(D_80429FB0));
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        BL(0x8001CD50u, fn_800CEB80);
        NV_R(30, DAPYMNG_C_MPLAYERTYPE);
        NV_R(28, 0);
        NV_R(31, DAPYMNG_C_MREST);
        for (;;) {
            R(0) = gm_u32(R(30));
            R(3) = R(29);
            R(5) = R(28);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(31) + R(0));
            BL(0x8001CD7Cu, fn_800CE940);
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(28), 4) >= 0) {
                return;
            }
            GM_LOOP();
        }
    }
}

/* 0x8001CDB0: GameMgrBossEndFunc (the symbol map's): calls daPyMng_c::getEntryNum,
 * dGameCom::setMultiCourseClear; uses DAPYMNG_C_MNUM */
static void bd_GameMgrBossEndFunc(GM_CTX) {
    I2_FN(0x8001CDB0u);
    R(0) = ctx->lr;
    NV_R(31, gm_u32(DAPYMNG_C_MNUM));
    BL(0x8001CDC8u, hle_getEntryNum__9daPyMng_cFv);
    if (CMPS(R(31), R(3)) != 0) {
        R(3) = 1;
        BL(0x8001CDE4u, setMultiCourseClear__8dGameComFi_800B4FB0);
    } else {
        R(3) = 3;
        BL(0x8001CDD8u, setMultiCourseClear__8dGameComFi_800B4FB0);
    }
}

/* 0x8001CE00: daBossDemo_c::beatLevel (the symbol map's): calls dScStage_c::setNextScene */
static void bd_beatLevel(GM_CTX) {
    I2_FN(0x8001CE00u);
    R(0) = ctx->lr;
    R(3) = 3;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8001CE20u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    R(3) = 0;
}

/* 0x8001CE40: daBossDemo_c::exitLevel (the symbol map's): calls dScStage_c::setNextScene */
static void bd_exitLevel(GM_CTX) {
    R(3) = 3;
    R(4) = 0;
    R(5) = 2;
    R(6) = 1;
    hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e(GM_PASS);
}

/* 0x8001CE60 (by use): calls fn; uses D_8042FBE0, DSCSTAGE_C_M_OTEHONCLEAR_P */
static void bd_1ce60(GM_CTX) {
    I2_FN(0x8001CE60u);
    R(0) = gm_u8(D_8042FBE0);
    NV_R(31, R(4));
    if (CMPS(R(0), 0) == 0) {
        BL(0x8001CEA0u, hle_fn_8001CEE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(4) = gm_u32(DSCSTAGE_C_M_OTEHONCLEAR_P);
            R(0) = 1;
            R(3) = 1;
            gm_set_u8(R(4) + 185, R(31));
            gm_set_u8(R(4) + 184, R(0));
            gm_set_u8(R(4) + 181, R(0));
        }
    } else {
        R(5) = gm_u32(DSCSTAGE_C_M_OTEHONCLEAR_P);
        R(0) = 1;
        R(3) = 1;
        gm_set_u8(R(5) + 185, R(4));
        gm_set_u8(R(5) + 184, R(0));
        gm_set_u8(R(5) + 181, R(0));
    }
}

/* 0x8001CEE0 (by use): calls dWmLib::IsCourseClear; uses D_8042FBE0, DSCSTAGE_C_M_INSTANCE,
 * DINFO_C_M_STARTGAMEINFO */
static void bd_1cee0(GM_CTX) {
    I2_FN(0x8001CEE0u);
    R(0) = gm_u8(D_8042FBE0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
        R(3) = DINFO_C_M_STARTGAMEINFO;
        NV_R(31, 0);
        R(0) = gm_u32(R(3) + 8);
        R(3) = gm_u8(R(4) + 4620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        R(4) = gm_u8(R(4) + 4621);
        if (CR_BIT(ctx, 2)) {
            BL(0x8001CF2Cu, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) == 0) {
                NV_R(31, 1);
            }
        }
        R(3) = R(31);
    } else {
        R(3) = 1;
    }
}

/* 0x8001CF50: daBossDemo_c::beginState_Ready (the symbol map's) */
static void bd_beginState_Ready(GM_CTX) {
}

/* 0x8001CF60: daBossDemo_c::endState_Ready (the symbol map's) */
static void bd_endState_Ready(GM_CTX) {
}

/* 0x8001CF70: daBossDemo_c::executeState_Ready (the symbol map's): 4 virtual calls; uses
 * D_803526B0 */
static void bd_executeState_Ready(GM_CTX) {
    I2_FN(0x8001CF70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 984);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 308);
        ctx->ctr = R(12);
        BCTRL(0x8001CFA0u);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3));
            gm_set_u32(R(31) + 984, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 984);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 296);
        ctx->ctr = R(12);
        BCTRL(0x8001CFD0u);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 304);
            ctx->ctr = R(12);
            BCTRL(0x8001CFECu);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = D_803526B0;
                ctx->ctr = R(12);
                BCTRL(0x8001D010u);
            }
        }
    }
}

/* 0x8001D030: bossSearch (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_bossSearch(GM_CTX) {
    R(3) = 0;
}

/* 0x8001D040: checkBattleStDemo (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_checkBattleStDemo(GM_CTX) {
    R(3) = 0;
}

/* 0x8001D050: demoScroll (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_demoScroll(GM_CTX) {
    R(3) = 1;
}

/* 0x8001D060: daBossDemo_c::beginState_BattleStDemo (the symbol map's) */
static void bd_beginState_BattleStDemo(GM_CTX) {
}

/* 0x8001D070: daBossDemo_c::endState_BattleStDemo (the symbol map's) */
static void bd_endState_BattleStDemo(GM_CTX) {
}

/* 0x8001D080: daBossDemo_c::executeState_BattleStDemo (the symbol map's) */
static void bd_executeState_BattleStDemo(GM_CTX) {
}

/* 0x8001D090: daBossDemo_c::beginState_BattleIn (the symbol map's): calls
 * daPyDemoMng_c::releaseDemoMode, fBase_c::search; 1 virtual call; uses DAPYDEMOMNG_C_MSPINSTANCE */
static void bd_beginState_BattleIn(GM_CTX) {
    I2_FN(0x8001D090u);
    R(0) = ctx->lr;
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x8001D0B0u, hle_releaseDemoMode__13daPyDemoMng_cFi);
    R(3) = gm_u32(R(31) + 984);
    BL(0x8001D0B8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 712);
        ctx->ctr = R(12);
        BCTRL(0x8001D0D0u);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 980, R(0));
}

/* 0x8001D0F0 (by use) */
static void bd_1d0f0(GM_CTX) {
}

/* 0x8001D100: daBossDemo_c::endState_BattleIn (the symbol map's) */
static void bd_endState_BattleIn(GM_CTX) {
}

/* 0x8001D110: daBossDemo_c::executeState_BattleIn (the symbol map's): 2 virtual calls; uses
 * D_80352730 */
static void bd_executeState_BattleIn(GM_CTX) {
    I2_FN(0x8001D110u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 300);
    ctx->ctr = R(12);
    BCTRL(0x8001D134u);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80352730;
        ctx->ctr = R(12);
        BCTRL(0x8001D158u);
    }
}

/* 0x8001D170: checkBattleEdDemo (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_checkBattleEdDemo(GM_CTX) {
    R(3) = gm_u32(R(3) + 980);
}

/* 0x8001D180: daBossDemo_c::beginState_BattleEdDemo (the symbol map's) */
static void bd_beginState_BattleEdDemo(GM_CTX) {
}

/* 0x8001D190: daBossDemo_c::endState_BattleEdDemo (the symbol map's) */
static void bd_endState_BattleEdDemo(GM_CTX) {
}

/* 0x8001D1A0: daBossDemo_c::executeState_BattleEdDemo (the symbol map's) */
static void bd_executeState_BattleEdDemo(GM_CTX) {
}

/* 0x8001D1B0: finalUpdate (virtual of dBaseActor_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_finalUpdate(GM_CTX) {
}

/* 0x8001D1C0: GetActorType (virtual of dBaseActor_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_GetActorType(GM_CTX) {
    R(3) = 8;
}

/* 0x8001D1D0: funsuiMoveX (virtual of dActor_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_funsuiMoveX(GM_CTX) {
}

/* 0x8001D1E0: setCarryFall (virtual of dActor_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_setCarryFall(GM_CTX) {
}

/* 0x8001D1F0: isSpinLiftUpEnable (virtual of dActor_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bd_isSpinLiftUpEnable(GM_CTX) {
    R(3) = 1;
}

/* 0x8001D200: getPlrNo (virtual of dActor_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_getPlrNo(GM_CTX) {
    R(3) = R(3) + 909;
}

/* 0x8001D210: vf68 (virtual of dActor_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_vf68(GM_CTX) {
    R(3) = 1;
}

/* 0x8001D220: GXInitTexObjUserData (the symbol map's) */
static void bd_GXInitTexObjUserData(GM_CTX) {
    gm_set_u32(R(3) + 984, R(4));
}

/* 0x8001D230: getBossID (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_getBossID(GM_CTX) {
    R(3) = gm_u32(R(3) + 984);
}

/* 0x8001D240: stopBGM (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_stopBGM(GM_CTX) {
}

/* 0x8001D250: startBGM (virtual of daBossDemo_c, vtable slot order from NSMBW-Decomp, reference) */
static void bd_startBGM(GM_CTX) {
}

/* 0x8001D260: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls dActorState_c::__dt, _Z17FreeFromGameHeap1Pv */
static void bd_dtor(GM_CTX) {
    I2_FN(0x8001D260u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8001D28Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8001D29Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8001D2C0: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls __register_global_object, fn, dStateBase_c::__ct; uses
 * D_803014E0, D_8042CF6C, D_80352658, FN_8001D690, D_8042CF84, D_80429C50 ... */
static void bd_sinit(GM_CTX) {
    I2_FN(0x8001D2C0u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    LFS(2, F_2160);
    NV_R(29, D_803014E0);
    LFS(1, F_M30);
    R(6) = R(29);
    LFS(0, F_M478);
    R(0) = gm_u32(D_8042CF6C);
    NV_R(28, D_80352658);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_8001D690;
    R(5) = R(28);
    R(3) = 0;
    STFS(sp + 152, 2);
    STFS(sp + 156, 1);
    STFS(sp + 160, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8001D328u, __register_global_object_802DC780);
    R(5) = R(29) + 352;
    R(4) = R(29) + 364;
    R(3) = R(29) + 376;
    R(12) = gm_u32(D_8042CF84);
    R(11) = gm_u32(R(29) + 352);
    NV_R(25, R(29) + 496);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 364);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 376);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(D_80429C50, R(12));
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x8001D38Cu, hle_fn_8001CBB0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 24;
    BL(0x8001D39Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, D_80301754);
    R(10) = gm_u32(sp + 128);
    NV_R(31, HA16(FN_8001D710));
    R(9) = gm_u32(sp + 132);
    R(4) = FN_8001D710;
    R(8) = gm_u32(sp + 136);
    R(5) = R(28) + 12;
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
    gm_set_u32(R(28) + 24, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001D408u, __register_global_object_802DC780);
    R(5) = R(29) + 388;
    R(4) = R(29) + 400;
    R(3) = R(29) + 412;
    R(11) = gm_u32(R(29) + 388);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 524);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 400);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 412);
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
    BL(0x8001D464u, hle_fn_8001CBC0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 88;
    BL(0x8001D474u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 10480;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 76;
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
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8001D4D4u, __register_global_object_802DC780);
    R(5) = R(29) + 424;
    R(4) = R(29) + 436;
    R(3) = R(29) + 448;
    R(11) = gm_u32(R(29) + 424);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 560);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 436);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 448);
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
    BL(0x8001D530u, hle_fn_8001CBD0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 152;
    BL(0x8001D540u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 10480;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 140;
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
    gm_set_u32(R(28) + 152, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001D5A0u, __register_global_object_802DC780);
    R(5) = R(29) + 460;
    R(4) = R(29) + 472;
    R(3) = R(29) + 484;
    R(11) = gm_u32(R(29) + 460);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 592);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 472);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 484);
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
    BL(0x8001D5FCu, hle_fn_8001CBE0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 216;
    BL(0x8001D60Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 10480;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 204;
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
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x8001D66Cu, __register_global_object_802DC780);
    R(11) = sp + 208;
}

/* 0x8001D690 (by use): calls __destroy_arr; uses D_803014E0, FN_80014200 */
static void bd_1d690(GM_CTX) {
    R(3) = D_803014E0;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(GM_PASS);
}

/* ==============================================================================================
 * E2 0x8001DA50-0x8001F6C0: daBullet_c, the base of the bullets and projectiles a player can eat,
 * reflect or hit (NSMBW-Decomp d_a_bullet.hpp): its states EatIn .. HitYoshiBullet, the collision
 * callbacks, the splash
 */
/* 0x8001DA50 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1da50(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DA60 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1da60(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DA70 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1da70(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DA80 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1da80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DA90 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1da90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DAA0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1daa0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DAB0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1dab0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DAC0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blt_1dac0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8001DAD0: create (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn; 1 virtual call */
static void blt_create(GM_CTX) {
    I2_FN(0x8001DAD0u);
    NV_R(31, R(3));
    BL(0x8001DAE8u, hle_fn_8001DB30);
    R(0) = gm_u32(R(31) + 288);
    R(3) = R(31);
    R(0) = R(0) | 0xA0u;
    gm_set_u32(R(31) + 288, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    BCTRL(0x8001DB08u);
    R(3) = 1;
}

/* 0x8001DB20: initialize (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_initialize(GM_CTX) {
}

/* 0x8001DB30 (by use): calls dHeapAllocator_c::createFrmHeap, dHeapAllocator_c::adjustFrmHeap; 1
 * virtual call; uses MHEAP_GAMEHEAPS */
static void blt_1db30(GM_CTX) {
    I2_FN(0x8001DB30u);
    R(0) = ctx->lr;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8001DB60u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    BCTRL(0x8001DB74u);
    R(3) = R(31) + 976;
    BL(0x8001DB7Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8001DB90: createMdl (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_createMdl(GM_CTX) {
}

/* 0x8001DBA0: preExecute (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls dStageActor_c::beforeExecute; 5 virtual calls; uses D_80352768 */
static void blt_preExecute(GM_CTX) {
    I2_FN(0x8001DBA0u);
    R(0) = ctx->lr;
    NV_R(31, D_80352768);
    NV_R(30, R(3));
    BL(0x8001DBC4u, hle_beforeExecute__13dStageActor_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1012);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 152);
            ctx->ctr = R(12);
            BCTRL(0x8001DBF4u);
            R(0) = gm_u32(R(30) + 1012);
            if (CMPS(R(0), 1) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(4) = R(31) + 268;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BCTRL(0x8001DC34u);
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(4) = R(31) + 332;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    BCTRL(0x8001DC50u);
                } else {
                    if (CMPS(R(0), 3) == 0) {
                        R(12) = gm_u32(R(30) + 916);
                        R(3) = R(30) + 916;
                        R(4) = R(31) + 396;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        BCTRL(0x8001DC6Cu);
                    } else {
                        if (CMPS(R(0), 4) == 0) {
                            R(12) = gm_u32(R(30) + 916);
                            R(3) = R(30) + 916;
                            R(4) = R(31) + 460;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            BCTRL(0x8001DC88u);
                        }
                    }
                }
            }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8001DCB0: execute (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn; 2 virtual calls */
static void blt_execute(GM_CTX) {
    I2_FN(0x8001DCB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    BCTRL(0x8001DCD8u);
    R(0) = gm_u32(R(31) + 1004);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8001DCECu, hle_fn_8001E6F0);
        gm_set_u32(R(31) + 1004, R(3));
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    BCTRL(0x8001DD04u);
    R(3) = 1;
}

/* 0x8001DD20: cullingProc (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls dStageActor_c::checkZoneBoundaries */
static void blt_cullingProc(GM_CTX) {
    R(4) = 0;
    hle_checkZoneBoundaries__13dStageActor_cFUi(GM_PASS);
}

/* 0x8001DD30: draw (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8001DD40: deleteReady (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_deleteReady(GM_CTX) {
}

/* 0x8001DD50: doDelete (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls fn; 1 virtual call */
static void blt_doDelete(GM_CTX) {
    I2_FN(0x8001DD50u);
    NV_R(31, R(3));
    BL(0x8001DD68u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 996);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 324);
        ctx->ctr = R(12);
        BCTRL(0x8001DD88u);
    }
    R(3) = 1;
}

/* 0x8001DDA0: removeMdl (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_removeMdl(GM_CTX) {
}

/* 0x8001DDB0 (by use): calls fn; 6 virtual calls */
static void blt_1ddb0(GM_CTX) {
    I2_FN(0x8001DDB0u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + 4));
    R(0) = gm_u8(R(31) + 908);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) != 0) {
            R(0) = gm_u8(R(4) + 45);
            if (CMPU(R(0), 9) != 0) {
                R(0) = gm_u8(R(29) + 45);
                if (CMPU(R(0), 19) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(4) = R(29);
                    R(12) = gm_u32(R(12) + 352);
                    ctx->ctr = R(12);
                    BCTRL(0x8001DF20u);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u8(R(28) + 161);
                        R(0) = R(0) | 0x2u;
                        gm_set_u8(R(28) + 161, R(0));
                    }
                }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 348);
                ctx->ctr = R(12);
                BCTRL(0x8001DEE4u);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u8(R(29) + 45);
                    if (CMPU(R(0), 19) == 0) {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(4) = R(29);
                        R(12) = gm_u32(R(12) + 352);
                        ctx->ctr = R(12);
                        BCTRL(0x8001DF20u);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u8(R(28) + 161);
                            R(0) = R(0) | 0x2u;
                            gm_set_u8(R(28) + 161, R(0));
                        }
                    }
                } else {
                    R(0) = gm_u8(R(28) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(28) + 161, R(0));
                }
            }
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            BCTRL(0x8001DE58u);
            R(0) = gm_u8(R(3));
            if (CMPU(R(0), 4) < 0 && (R(0) = gm_u8(R(29) + 45), CMPU(R(0), 15) != 0)) {
                R(3) = R(30);
                R(4) = R(28);
                R(5) = R(29);
                BL(0x8001DE80u, hle_fn_8001E100);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 1008);
                    ctx->ctr = R(12);
                    BCTRL(0x8001DEACu);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30);
                        R(4) = R(31);
                        BL(0x8001DEC0u, hle_fn_8001E850);
                    }
                } else {
                    R(0) = gm_u8(R(28) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(28) + 161, R(0));
                }
            }
        }
    } else {
        R(3) = R(30);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x8001DDF8u, hle_fn_8001E0B0);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            BCTRL(0x8001DE24u);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x8001DE38u, hle_fn_8001E850);
            }
        } else {
            R(0) = gm_u8(R(28) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(28) + 161, R(0));
        }
    }
}

/* 0x8001DF60 (by use): 6 virtual calls */
static void blt_1df60(GM_CTX) {
    I2_FN(0x8001DF60u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(4) + 52);
    NV_R(30, R(3));
    NV_R(31, R(4));
    R(0) = R(0) & 0x80000u;
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 4);
        NV_R(27, 1);
        NV_R(28, gm_u32(R(3) + 4));
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 1) != 0) {
            if (CMPU(R(0), 2) != 0) {
                R(0) = gm_u32(R(4) + 288);
                R(0) = R(0) & 0x80u;
                if (CMPS(R(0), 0) != 0) {
                    NV_R(27, 0);
                }
            } else {
                R(12) = gm_u32(R(4) + 96);
                R(3) = R(4);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                BCTRL(0x8001E004u);
                R(12) = gm_u32(R(28) + 96);
                R(0) = gm_u8(R(3));
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 108);
                NV_R(29, (int8_t)R(0));
                ctx->ctr = R(12);
                BCTRL(0x8001E020u);
                R(0) = gm_u8(R(3));
                R(0) = (int8_t)R(0);
                if (CMPS(R(0), R(29)) == 0) {
                    NV_R(27, 0);
                }
            }
        } else {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            BCTRL(0x8001DFB4u);
            R(12) = gm_u32(R(28) + 96);
            R(0) = gm_u8(R(3));
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 108);
            NV_R(29, (int8_t)R(0));
            ctx->ctr = R(12);
            BCTRL(0x8001DFD0u);
            R(0) = gm_u8(R(3));
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), R(29)) == 0) {
                NV_R(27, 0);
            }
        }
        if (CMPS(R(27), 0) != 0) {
            R(0) = gm_u8(R(30) + 161);
            R(3) = R(28);
            R(4) = R(31);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(30) + 161, R(0));
            R(12) = gm_u32(R(28) + 96);
            R(12) = gm_u32(R(12) + 356);
            ctx->ctr = R(12);
            BCTRL(0x8001E074u);
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 360);
            ctx->ctr = R(12);
            BCTRL(0x8001E088u);
        }
    }
    R(11) = sp + 32;
}

/* 0x8001E0A0: revengeHitSE (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_revengeHitSE(GM_CTX) {
}

/* 0x8001E0B0 (by use): 1 virtual call */
static void blt_1e0b0(GM_CTX) {
    I2_FN(0x8001E0B0u);
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 3) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(4) = R(5);
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        BCTRL(0x8001E0DCu);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}

/* 0x8001E100 (by use): 1 virtual call */
static void blt_1e100(GM_CTX) {
    I2_FN(0x8001E100u);
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 3) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(4) = R(5);
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        BCTRL(0x8001E12Cu);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}

/* 0x8001E150: setDeadMove (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_setDeadMove(GM_CTX) {
    R(6) = gm_u8(R(3) + 840);
    R(0) = gm_u32(R(3) + 1008);
    LFS(5, R(4) + 0);
    LFS(4, R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
    LFS(3, R(4) + 8);
    LFS(2, F_M4_5);
    LFS(1, F_0);
    LFS(0, F_M0_1875);
    STFS(R(3) + 232, 5);
    STFS(R(3) + 236, 4);
    STFS(R(3) + 240, 3);
    STFS(R(3) + 244, 5);
    STFS(R(3) + 248, 2);
    STFS(R(3) + 252, 1);
    STFS(R(3) + 276, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(3) + 1016, R(5));
        gm_set_u16(R(3) + 1018, R(0));
        gm_set_u16(R(3) + 1020, R(0));
        return;
    }
    R(0) = 0;
    R(4) = -(int32_t)R(5);
    gm_set_u16(R(3) + 1016, R(4));
    gm_set_u16(R(3) + 1018, R(0));
    gm_set_u16(R(3) + 1020, R(0));
}

/* 0x8001E1C0: hitProc_Star (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls mEf::createEffect, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; 1
 * virtual call; uses D_8042B220, D_803017C0, DAUDIO_G_PSNDOBJEMY */
static void blt_hitProc_Star(GM_CTX) {
    I2_FN(0x8001E1C0u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) + 4);
    LFS(1, R(3) + 172);
    LFS(0, R(4) + 172);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1008, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1008, R(0));
    }
    LFS(0, R(4) + 232);
    R(5) = D_8042B220;
    R(0) = gm_u32(R(3) + 1008);
    R(3) = R(30);
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(1, F_3_75);
    LFS(0, F_0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, F_0_35);
    R(4) = sp + 28;
    F(5) = frsp(F(2));
    STFS(sp + 32, 1);
    LFS(2, R(5) + R(0));
    R(5) = 4096;
    LFS(3, F_1_75);
    FS(1, F(4) * F(5));
    STFS(sp + 36, 0);
    FS(0, F(3) + F(1));
    FS(0, F(0) * F(2));
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 336);
    ctx->ctr = R(12);
    BCTRL(0x8001E264u);
    LFS(1, R(30) + 476);
    LFS(2, R(30) + 472);
    R(3) = D_803017C0;
    LFS(0, F_5500);
    R(5) = sp + 16;
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8001E298u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    BL(0x8001E2A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 420;
    R(6) = 0;
    BL(0x8001E2BCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 2;
    gm_set_u32(R(30) + 1012, R(0));
    R(3) = 1;
}

/* 0x8001E2E0: hitProc_Shell (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls mEf::createEffect, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; 1
 * virtual call; uses D_8042B220, D_803017C0, DAUDIO_G_PSNDOBJEMY */
static void blt_hitProc_Shell(GM_CTX) {
    I2_FN(0x8001E2E0u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(0, F_0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) + 4);
    LFS(1, R(4) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1008, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1008, R(0));
    }
    LFS(0, R(4) + 232);
    R(5) = D_8042B220;
    R(0) = gm_u32(R(3) + 1008);
    R(3) = R(30);
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(1, F_2_75);
    LFS(0, F_0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, F_0_35);
    R(4) = sp + 28;
    F(5) = frsp(F(2));
    STFS(sp + 32, 1);
    LFS(2, R(5) + R(0));
    R(5) = 4096;
    LFS(3, F_1_75);
    FS(1, F(4) * F(5));
    STFS(sp + 36, 0);
    FS(0, F(3) + F(1));
    FS(0, F(0) * F(2));
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 336);
    ctx->ctr = R(12);
    BCTRL(0x8001E384u);
    LFS(1, R(30) + 476);
    LFS(2, R(30) + 472);
    R(3) = D_803017C0;
    LFS(0, F_5500);
    R(5) = sp + 16;
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8001E3B8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    BL(0x8001E3C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 420;
    R(6) = 0;
    BL(0x8001E3DCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 3;
    gm_set_u32(R(30) + 1012, R(0));
    R(3) = 1;
}

/* 0x8001E400: hitProc_YoshiBullet (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls mEf::createEffect, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; 1
 * virtual call; uses D_8042B220, D_803017C0, DAUDIO_G_PSNDOBJEMY */
static void blt_hitProc_YoshiBullet(GM_CTX) {
    I2_FN(0x8001E400u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(0, F_0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) + 4);
    LFS(1, R(4) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1008, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1008, R(0));
    }
    LFS(0, R(4) + 232);
    R(5) = D_8042B220;
    R(0) = gm_u32(R(3) + 1008);
    R(3) = R(30);
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(1, F_2_75);
    LFS(0, F_0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, F_0_35);
    R(4) = sp + 28;
    F(5) = frsp(F(2));
    STFS(sp + 32, 1);
    LFS(2, R(5) + R(0));
    R(5) = 3072;
    LFS(3, F_1_75);
    FS(1, F(4) * F(5));
    STFS(sp + 36, 0);
    FS(0, F(3) + F(1));
    FS(0, F(0) * F(2));
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 336);
    ctx->ctr = R(12);
    BCTRL(0x8001E4A4u);
    LFS(1, R(30) + 476);
    LFS(2, R(30) + 472);
    R(3) = D_803017C0;
    LFS(0, F_5500);
    R(5) = sp + 16;
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8001E4D8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    BL(0x8001E4E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 420;
    R(6) = 0;
    BL(0x8001E4FCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 4;
    gm_set_u32(R(30) + 1012, R(0));
    R(3) = 1;
}

/* 0x8001E520: hitProc_Reflect (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): 1 virtual call; uses D_8042B220 */
static void blt_hitProc_Reflect(GM_CTX) {
    I2_FN(0x8001E520u);
    const gptr sp = gm_frame_sp;
    R(4) = D_8042B220;
    LFS(3, F_1_75);
    R(5) = 1536;
    LFS(1, F_2_75);
    NV_R(31, R(3));
    LFS(0, F_0);
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    gm_set_u32(R(3) + 1008, R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(4) + R(0));
    R(4) = sp + 8;
    STFS(sp + 12, 1);
    FS(2, F(3) * F(2));
    STFS(sp + 16, 0);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 336);
    ctx->ctr = R(12);
    BCTRL(0x8001E580u);
    R(0) = 1;
    gm_set_u32(R(31) + 1012, R(0));
    R(3) = 1;
}

/* 0x8001E5A0: setEatTongue (virtual of dActor_c, vtable slot order from NSMBW-Decomp, reference):
 * 2 virtual calls; uses D_80352774 */
static void blt_setEatTongue(GM_CTX) {
    I2_FN(0x8001E5A0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    BCTRL(0x8001E5C4u);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80352774;
    ctx->ctr = R(12);
    BCTRL(0x8001E5E0u);
}

/* 0x8001E600: setEatSpitOut (virtual of dActor_c, vtable slot order from NSMBW-Decomp,
 * reference): 4 virtual calls; uses FN_8001DF60, D_803527F4 */
static void blt_setEatSpitOut(GM_CTX) {
    I2_FN(0x8001E600u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 840);
    gm_set_u8(R(3) + 840, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    BCTRL(0x8001E638u);
    R(0) = gm_u8(R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 909, R(0));
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 332);
    ctx->ctr = R(12);
    BCTRL(0x8001E658u);
    R(3) = 6;
    R(4) = FN_8001DF60;
    R(6) = 19;
    R(5) = 15;
    R(0) = 0;
    gm_set_u8(R(30) + 372, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 373, R(6));
    gm_set_u32(R(30) + 376, R(5));
    gm_set_u32(R(30) + 380, R(0));
    gm_set_u32(R(30) + 388, R(4));
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    BCTRL(0x8001E698u);
    LFS(0, F_5750);
    STFS(R(30) + 180, 0);
    R(3) = R(30) + 916;
    R(4) = D_803527F4;
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x8001E6BCu);
    R(3) = 1;
}

/* 0x8001E6E0: setSpitOutMove (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_setSpitOutMove(GM_CTX) {
}

/* 0x8001E6F0 (by use): calls dBc_c::checkWater; 1 virtual call */
static void blt_1e6f0(GM_CTX) {
    I2_FN(0x8001E6F0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0);
    R(4) = sp + 8;
    LFS(2, F_4);
    NV_R(31, 0);
    NV_R(30, R(3));
    STFS(sp + 8, 0);
    LFS(0, R(3) + 176);
    LFS(1, R(3) + 172);
    FS(2, F(2) + F(0));
    R(3) = gm_u8(R(3) + 911);
    BL(0x8001E730u, checkWater__5dBc_cFffUcPf_80075270);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 1) <= 0) {
        LFS(1, R(30) + 172);
        R(3) = R(30);
        LFS(2, sp + 8);
        R(4) = sp + 12;
        LFS(0, F_6500);
        STFS(sp + 12, 1);
        LFS(1, F_1);
        STFS(sp + 16, 2);
        STFS(sp + 20, 0);
        R(12) = gm_u32(R(30) + 96);
        R(12) = gm_u32(R(12) + 200);
        ctx->ctr = R(12);
        BCTRL(0x8001E770u);
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x8001E790: waterSplashEffect (virtual of dActor_c, vtable slot order from NSMBW-Decomp,
 * reference): calls dEffActorMng_c::createWaterSplashEff, dAudio::cvtSndObjctPos,
 * SndObjctCmnMap::startSound, dBg_c::setWaterInWave; uses DEFFACTORMNG_C_M_INSTANCE,
 * DAUDIO_G_PSNDOBJMAP, DBG_C_M_BG_P */
static void blt_waterSplashEffect(GM_CTX) {
    I2_FN(0x8001E790u);
    const gptr sp = gm_frame_sp;
    F(4) = frsp(F(1));
    R(6) = -1;
    R(7) = sp + 16;
    NV_R(30, R(4));
    R(0) = gm_u8(R(3) + 911);
    LFS(0, R(4) + 8);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    LFS(2, R(4) + 4);
    LFS(3, R(4) + 0);
    R(5) = R(0) | 0x1u;
    STFS(sp + 40, 3);
    R(4) = sp + 40;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 1);
    STFS(sp + 36, 1);
    STFS(sp + 16, 4);
    STFS(sp + 20, 4);
    STFS(sp + 24, 4);
    BL(0x8001E7FCu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x8001E80Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 642;
    R(6) = 0;
    BL(0x8001E820u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 6;
    LFS(1, R(30) + 0);
    LFS(2, R(30) + 4);
    BL(0x8001E834u, hle_setWaterInWave__5dBg_cFffUc);
}

/* 0x8001E850 (by use) */
static void blt_1e850(GM_CTX) {
    R(12) = gm_u32(R(4) + 96);
    R(0) = R(3);
    R(3) = R(4);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    R(4) = R(0);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001E870: initializeState_EatIn (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_initializeState_EatIn(GM_CTX) {
}

/* 0x8001E880: finalizeState_EatIn (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_finalizeState_EatIn(GM_CTX) {
}

/* 0x8001E890: executeState_EatIn (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): uses D_803527B4 */
static void blt_executeState_EatIn(GM_CTX) {
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 2) != 0) return;
    R(3) = R(3) + 916;
    R(12) = gm_u32(R(3));
    R(4) = D_803527B4;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001E8C0: initializeState_EatNow (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_initializeState_EatNow(GM_CTX) {
}

/* 0x8001E8D0: finalizeState_EatNow (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_finalizeState_EatNow(GM_CTX) {
}

/* 0x8001E8E0: executeState_EatNow (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_executeState_EatNow(GM_CTX) {
}

/* 0x8001E8F0: initializeState_SpiteMove (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_SpiteMove(GM_CTX) {
}

/* 0x8001E900: finalizeState_SpiteMove (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_finalizeState_SpiteMove(GM_CTX) {
}

/* 0x8001E910: executeState_SpiteMove (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleXSpeed, HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real; 2 virtual
 * calls */
static void blt_executeState_SpiteMove(GM_CTX) {
    I2_FN(0x8001E910u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001E928u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8001E930u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001E938u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 364);
    ctx->ctr = R(12);
    BCTRL(0x8001E94Cu);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 368);
    ctx->ctr = R(12);
    BCTRL(0x8001E960u);
}

/* 0x8001E980: spitRoll (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_spitRoll(GM_CTX) {
}

/* 0x8001E990: moveSE (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_moveSE(GM_CTX) {
}

/* 0x8001E9A0: initializeState_Reflect (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_Reflect(GM_CTX) {
}

/* 0x8001E9B0: finalizeState_Reflect (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_finalizeState_Reflect(GM_CTX) {
}

/* 0x8001E9C0: executeState_Reflect (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real */
static void blt_executeState_Reflect(GM_CTX) {
    I2_FN(0x8001E9C0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001E9D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001E9E0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x8001EA00: initializeState_HitReflect (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_HitReflect(GM_CTX) {
}

/* 0x8001EA10: finalizeState_HitReflect (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_finalizeState_HitReflect(GM_CTX) {
}

/* 0x8001EA20: executeState_HitReflect (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real; 1 virtual
 * call */
static void blt_executeState_HitReflect(GM_CTX) {
    I2_FN(0x8001EA20u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001EA38u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001EA40u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    BCTRL(0x8001EA54u);
}

/* 0x8001EA70: deadRoll (virtual of daBullet_c, vtable slot order from NSMBW-Decomp, reference) */
static void blt_deadRoll(GM_CTX) {
    R(5) = gm_u16(R(3) + 1016);
    R(0) = gm_u16(R(3) + 1020);
    R(4) = gm_u16(R(3) + 1018);
    R(7) = (int16_t)R(5);
    R(8) = (int16_t)gm_u16(R(3) + 256);
    R(0) = (int16_t)R(0);
    R(5) = (int16_t)R(4);
    R(6) = (int16_t)gm_u16(R(3) + 258);
    R(4) = (int16_t)gm_u16(R(3) + 260);
    R(7) = R(8) + R(7);
    R(5) = R(6) + R(5);
    gm_set_u16(R(3) + 256, R(7));
    R(0) = R(4) + R(0);
    gm_set_u16(R(3) + 258, R(5));
    gm_set_u16(R(3) + 260, R(0));
}

/* 0x8001EAB0: initializeState_HitStar (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_HitStar(GM_CTX) {
}

/* 0x8001EAC0: finalizeState_HitStar (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_finalizeState_HitStar(GM_CTX) {
}

/* 0x8001EAD0: executeState_HitStar (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real; 1 virtual call */
static void blt_executeState_HitStar(GM_CTX) {
    I2_FN(0x8001EAD0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001EAE8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001EAF0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    BCTRL(0x8001EB04u);
}

/* 0x8001EB20: initializeState_HitShell (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_HitShell(GM_CTX) {
}

/* 0x8001EB30: finalizeState_HitShell (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void blt_finalizeState_HitShell(GM_CTX) {
}

/* 0x8001EB40: executeState_HitShell (virtual of daBullet_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real; 1 virtual call */
static void blt_executeState_HitShell(GM_CTX) {
    I2_FN(0x8001EB40u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001EB58u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001EB60u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    BCTRL(0x8001EB74u);
}

/* 0x8001EB90: initializeState_HitYoshiBullet (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_initializeState_HitYoshiBullet(GM_CTX) {
}

/* 0x8001EBA0: finalizeState_HitYoshiBullet (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference) */
static void blt_finalizeState_HitYoshiBullet(GM_CTX) {
}

/* 0x8001EBB0: executeState_HitYoshiBullet (virtual of daBullet_c, vtable slot order from
 * NSMBW-Decomp, reference): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real; 1 virtual
 * call */
static void blt_executeState_HitYoshiBullet(GM_CTX) {
    I2_FN(0x8001EBB0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001EBC8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8001EBD0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 372);
    ctx->ctr = R(12);
    BCTRL(0x8001EBE4u);
}

/* 0x8001EC00: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls dHeapAllocator_c::__dt, dActorState_c::__dt, _Z17FreeFromGameHeap1Pv */
static void blt_dtor(GM_CTX) {
    I2_FN(0x8001EC00u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 976;
        BL(0x8001EC30u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8001EC3Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8001EC4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8001EC70: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls fn, dStateBase_c::__ct, __register_global_object; uses
 * D_803017C0, D_80352768, D_80301B5C, FN_8001F380 */
static void blt_sinit(GM_CTX) {
    I2_FN(0x8001EC70u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    NV_R(28, D_803017C0);
    R(5) = R(28) + 392;
    R(11) = gm_u32(R(28) + 392);
    R(4) = R(28) + 404;
    R(3) = R(28) + 416;
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, D_80352768);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(28) + 680);
    R(8) = gm_u32(R(28) + 404);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 416);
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
    BL(0x8001ECF0u, hle_fn_8001DA50);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(29) + 12;
    BL(0x8001ED00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 12;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(11) = gm_u32(sp + 292);
    NV_R(30, D_80301B5C);
    R(10) = gm_u32(sp + 272);
    NV_R(31, HA16(FN_8001F380));
    R(9) = gm_u32(sp + 276);
    R(4) = FN_8001F380;
    R(8) = gm_u32(sp + 280);
    R(5) = R(29);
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
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001ED6Cu, __register_global_object_802DC780);
    R(5) = R(28) + 428;
    R(4) = R(28) + 440;
    R(3) = R(28) + 452;
    R(11) = gm_u32(R(28) + 428);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 708);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 440);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 452);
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
    BL(0x8001EDC8u, hle_fn_8001DA60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 76;
    BL(0x8001EDD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 76;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 64;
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
    gm_set_u32(R(29) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001EE38u, __register_global_object_802DC780);
    R(5) = R(28) + 464;
    R(4) = R(28) + 476;
    R(3) = R(28) + 488;
    R(11) = gm_u32(R(28) + 464);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 476);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 488);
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
    BL(0x8001EE94u, hle_fn_8001DA70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 140;
    BL(0x8001EEA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 140;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 128;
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
    gm_set_u32(R(29) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001EF04u, __register_global_object_802DC780);
    R(5) = R(28) + 500;
    R(4) = R(28) + 512;
    R(3) = R(28) + 524;
    R(11) = gm_u32(R(28) + 500);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 768);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 512);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 524);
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
    BL(0x8001EF60u, hle_fn_8001DA80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 204;
    BL(0x8001EF70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 204;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 192;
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
    gm_set_u32(R(29) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001EFD0u, __register_global_object_802DC780);
    R(5) = R(28) + 536;
    R(4) = R(28) + 548;
    R(3) = R(28) + 560;
    R(11) = gm_u32(R(28) + 536);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 796);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 548);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 560);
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
    BL(0x8001F02Cu, hle_fn_8001DA90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 268;
    BL(0x8001F03Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 268;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 256;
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
    gm_set_u32(R(29) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001F09Cu, __register_global_object_802DC780);
    R(5) = R(28) + 572;
    R(4) = R(28) + 584;
    R(3) = R(28) + 596;
    R(11) = gm_u32(R(28) + 572);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 828);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 584);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 596);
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
    BL(0x8001F0F8u, hle_fn_8001DAA0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(29) + 332;
    BL(0x8001F108u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 332;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 320;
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
    gm_set_u32(R(29) + 332, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8001F168u, __register_global_object_802DC780);
    R(5) = R(28) + 608;
    R(4) = R(28) + 620;
    R(3) = R(28) + 632;
    R(11) = gm_u32(R(28) + 608);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 856);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 620);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 632);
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
    BL(0x8001F1C4u, hle_fn_8001DAB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 396;
    BL(0x8001F1D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 396;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 384;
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
    gm_set_u32(R(29) + 396, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8001F234u, __register_global_object_802DC780);
    R(5) = R(28) + 644;
    R(4) = R(28) + 656;
    R(3) = R(28) + 668;
    R(11) = gm_u32(R(28) + 644);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 888);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 656);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 668);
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
    BL(0x8001F290u, hle_fn_8001DAC0);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 460;
    BL(0x8001F2A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 460;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 3200;
    R(11) = gm_u32(sp + 40);
    R(5) = R(29) + 448;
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
    gm_set_u32(R(29) + 460, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8001F300u, __register_global_object_802DC780);
    R(11) = sp + 336;
}

/* ==============================================================================================
 * E2 0x8001F6C0-0x80020800: the unit after daBullet_c (the giant skewer base, by use): a list of
 * 12 actors (+ 4 count, + 12 ..), the area checks of the giant skewers, and dEn_c's inline
 * helpers (isFunsui, calcBoyonScale, isQuakeDamage)
 */
/* 0x8001F6C0 (by use): uses DSCSTAGE_C_M_EXEFRAME */
static void ens_1f6c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 12) > 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
        gm_set_u32(R(3) + 8, R(0));
    }
    R(0) = 12;
    R(5) = R(3);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 12);
        if (CMPS(R(0), 0) == 0) break;
        R(5) = R(5) + 4;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    gm_set_u32(R(5) + 12, R(4));
    R(4) = gm_u32(R(3) + 4);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 4, R(0));
    R(3) = 1;
}

/* 0x8001F740 (by use) */
static void ens_1f740(GM_CTX) {
    R(0) = 3;
    R(7) = R(3);
    R(8) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(7) + 12);
        if (CMPU(R(0), R(4)) == 0) {
            gm_set_u32(R(7) + 12, R(5));
            R(6) = gm_u32(R(3) + 4);
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 4, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u8(R(3) + 0, R(5));
            }
        }
        R(0) = gm_u32(R(7) + 16);
        if (CMPU(R(0), R(4)) == 0) {
            gm_set_u32(R(7) + 16, R(5));
            R(6) = gm_u32(R(3) + 4);
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 4, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u8(R(3) + 0, R(5));
            }
        }
        R(0) = gm_u32(R(7) + 20);
        if (CMPU(R(0), R(4)) == 0) {
            gm_set_u32(R(7) + 20, R(5));
            R(6) = gm_u32(R(3) + 4);
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 4, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u8(R(3) + 0, R(5));
            }
        }
        R(0) = gm_u32(R(7) + 24);
        if (CMPU(R(0), R(4)) == 0) {
            gm_set_u32(R(7) + 24, R(5));
            R(6) = gm_u32(R(3) + 4);
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 4, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u8(R(3) + 0, R(5));
            }
        }
        R(7) = R(7) + 16;
        R(8) = R(8) + 3;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
}

/* 0x8001F800 (by use): 1 virtual call; uses DSCSTAGE_C_M_EXEFRAME */
static void ens_1f800(GM_CTX) {
    I2_FN(0x8001F800u);
    R(0) = ctx->lr;
    NV_R(31, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        R(3) = gm_u32(R(30) + 12);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 640);
            ctx->ctr = R(12);
            BCTRL(0x8001F848u);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
                gm_set_u32(R(28) + 8, R(0));
                gm_set_u8(R(28) + 0, R(31));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 12) >= 0) {
            return;
        }
        GM_LOOP();
    }
}

/* 0x8001F890 (by use) */
static void ens_1f890(GM_CTX) {
    R(3) = 0;
}

/* 0x8001F8A0 (by use): calls fn */
static void ens_1f8a0(GM_CTX) {
    I2_FN(0x8001F8A0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 12);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8001F8CCu, hle_fn_80020100);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 12) >= 0) {
            return;
        }
        GM_LOOP();
    }
}

/* 0x8001F900: create (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn, fBase_c::Delete; 3 virtual calls; uses D_80352974 */
static void ens_create(GM_CTX) {
    I2_FN(0x8001F900u);
    const gptr sp = gm_frame_sp;
    R(5) = D_80352974;
    NV_R(31, R(3));
    R(4) = R(31);
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 4) & 0x3u;
    gm_set_u32(R(3) + 1508, R(0));
    R(0) = ((int32_t)R(0) * 60);
    R(3) = R(5) + R(0);
    BL(0x8001F938u, hle_fn_8001F6C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8001F958u, hle_fn_8001FA70);
        LFS(1, F_1_B258);
        LFS(0, F_M2500);
        STFS(R(31) + 220, 1);
        STFS(R(31) + 224, 1);
        STFS(R(31) + 228, 1);
        STFS(R(31) + 180, 0);
        BL(0x8001F974u, hle_fn_80020000);
        R(0) = R(3) ^ 0x80000000u;
        R(3) = 0x43300000u;
        gm_set_u32(sp + 12, R(0));
        R(4) = R(31) + 328;
        LFD(2, D_I2F_S);
        R(0) = R(31) + 1544;
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31);
        R(5) = gm_u32(R(31) + 4);
        LFD(1, sp + 8);
        LFS(0, R(31) + 180);
        R(6) = R(5) & 0xFFu;
        FS(1, F(1) - F(2));
        LFS(3, R(31) + 176);
        LFS(2, R(31) + 172);
        R(5) = rotl32(R(5), 24) & 0xFFu;
        STFS(R(31) + 1512, 2);
        FS(0, F(0) + F(1));
        STFS(R(31) + 1516, 3);
        STFS(R(31) + 180, 0);
        gm_set_u32(R(31) + 1520, R(6));
        gm_set_u32(R(31) + 1524, R(5));
        gm_set_u32(R(31) + 1732, R(4));
        gm_set_u32(R(31) + 1736, R(0));
        BL(0x8001F9D8u, hle_fn_8001FF90);
        R(3) = R(31);
        BL(0x8001F9E0u, hle_fn_80020020);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        BCTRL(0x8001F9F4u);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        BCTRL(0x8001FA08u);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 652);
        ctx->ctr = R(12);
        BCTRL(0x8001FA1Cu);
        R(0) = 3;
        gm_set_u8(R(31) + 487, R(0));
        R(3) = 1;
        gm_set_u8(R(31) + 1703, R(0));
    } else {
        R(3) = R(31);
        BL(0x8001F948u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    }
}

/* 0x8001FA40 (by use) */
static void ens_1fa40(GM_CTX) {
}

/* 0x8001FA50 (by use) */
static void ens_1fa50(GM_CTX) {
}

/* 0x8001FA60 (by use) */
static void ens_1fa60(GM_CTX) {
}

/* 0x8001FA70 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi,
 * sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc,
 * setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii,
 * bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf ...; uses MHEAP_GAMEHEAPS, DVDCLASS, D_80301BDC,
 * D_80301BC8 */
static void ens_1fa70(GM_CTX) {
    I2_FN(0x8001FA70u);
    const gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8001FAA8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = gm_u32(DVDCLASS);
    NV_R(30, HA16(D_80301BDC));
    R(5) = D_80301BC8;
    R(3) = R(3) + 4;
    R(4) = D_80301BDC;
    BL(0x8001FAC4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 7132;
    BL(0x8001FAD4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x8001FAF8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x8001FB00u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 7132;
    BL(0x8001FB0Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x8001FB34u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    LFS(1, F_1_B258);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1416;
    BL(0x8001FB44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1412);
    R(3) = R(29) + 1416;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 1;
    BL(0x8001FB64u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = gm_u32(R(29) + 4);
    R(0) = rotl32(R(0), 15) & 0x1u;
    if (CMPU(R(0), 1) != 0) {
        LFS(1, F_0_B268);
        R(3) = R(29) + 1416;
        R(4) = 0;
        BL(0x8001FB98u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        LFS(1, F_1_B258);
        R(3) = R(29) + 1416;
        R(4) = 0;
        BL(0x8001FB84u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29) + 1344;
    R(4) = D_80301BDC;
    BL(0x8001FBA8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1460, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1464;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8001FBD0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1464;
    R(4) = 0;
    R(5) = 0;
    BL(0x8001FBE0u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, F_1_B258);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1464;
    BL(0x8001FBF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1460);
    R(3) = R(29) + 1464;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x8001FC10u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, F_0_B268);
    R(3) = R(29) + 1464;
    R(4) = 0;
    BL(0x8001FC20u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x8001FC28u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8001FC50: execute (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn, dStageActor_c::checkZoneBoundaries */
static void ens_execute(GM_CTX) {
    I2_FN(0x8001FC50u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x8001FC68u, hle_fn_80020070);
    R(3) = R(31);
    BL(0x8001FC70u, hle_fn_8001FD40);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8001FC7Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x8001FCA0: draw (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): 1
 * virtual call */
static void ens_draw(GM_CTX) {
    I2_FN(0x8001FCA0u);
    R(0) = ctx->lr;
    R(3) = R(3) + 1348;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x8001FCBCu);
    R(3) = 1;
}

/* 0x8001FCD0: deleteReady (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference) */
static void ens_deleteReady(GM_CTX) {
}

/* 0x8001FCE0: doDelete (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls ActivePhysics::removeFromList, fn; uses D_80352974 */
static void ens_doDelete(GM_CTX) {
    I2_FN(0x8001FCE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8001FCFCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1544;
    BL(0x8001FD04u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u32(R(31) + 1508);
    R(3) = D_80352974;
    R(4) = R(31);
    R(0) = ((int32_t)R(0) * 60);
    R(3) = R(3) + R(0);
    BL(0x8001FD20u, hle_fn_8001F740);
    R(3) = 1;
}

/* 0x8001FD40 (by use): calls fn, PSMTXTrans, mMtx::applyRotationZ, mMtx::applyRotationY,
 * mMtx::applyRotationX, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d,
 * calcWorld__Q23m3d5mdl_cFb; 1 virtual call */
static void ens_1fd40(GM_CTX) {
    I2_FN(0x8001FD40u);
    const gptr sp = gm_frame_sp;
    R(4) = sp + 28;
    R(5) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (int16_t)gm_u16(R(3) + 260);
    gm_set_u16(sp + 24, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    BCTRL(0x8001FD9Cu);
    R(3) = sp + 28;
    R(4) = sp + 20;
    R(5) = 1;
    BL(0x8001FDACu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8001FDC0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8001FDD4u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8001FDE8u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8001FDFCu, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8001FE08u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x8001FE14u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8001FE20u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8001FE40 (by use) */
static void ens_1fe40(GM_CTX) {
}

/* 0x8001FE50: PlDamageCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void ens_PlDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x8001FE60: Normal_VsPlHitCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void ens_Normal_VsPlHitCheck(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(4) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(12) + 544);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8001FE80: EtcDamageCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference):
 * 3 virtual calls */
static void ens_EtcDamageCheck(GM_CTX) {
    I2_FN(0x8001FE80u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 1) != 0) {
        R(0) = gm_u8(R(31) + 45);
        if (CMPU(R(0), 2) != 0) {
            R(3) = 0;
        } else {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(5) = R(31);
            R(12) = gm_u32(R(12) + 308);
            ctx->ctr = R(12);
            BCTRL(0x8001FEF8u);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
            } else {
                R(3) = 1;
            }
        }
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 304);
        ctx->ctr = R(12);
        BCTRL(0x8001FEC0u);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(31) + 45);
            if (CMPU(R(0), 2) != 0) {
                R(3) = 0;
            } else {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                R(12) = gm_u32(R(12) + 308);
                ctx->ctr = R(12);
                BCTRL(0x8001FEF8u);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                } else {
                    R(3) = 1;
                }
            }
        } else {
            R(3) = 1;
        }
    }
}

/* 0x8001FF30: hitCallback_Fire (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn */
static void ens_hitCallback_Fire(GM_CTX) {
    I2_FN(0x8001FF30u);
    R(0) = ctx->lr;
    BL(0x8001FF40u, fn_80097E50);
    R(3) = 0;
}

/* 0x8001FF60: hitCallback_Ice (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference):
 * calls fn */
static void ens_hitCallback_Ice(GM_CTX) {
    I2_FN(0x8001FF60u);
    R(0) = ctx->lr;
    BL(0x8001FF70u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x8001FF90 (by use): uses D_802EE0E8 */
static void ens_1ff90(GM_CTX) {
    R(0) = gm_u32(R(3) + 1508);
    R(9) = D_802EE0E8;
    R(5) = ((int32_t)R(0) * 12);
    R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(9) + 400;
    R(0) = R(9) + 436;
    R(7) = R(9) + 376;
    R(6) = R(0) + R(5);
    R(4) = R(4) + R(5);
    R(5) = R(9) + 388;
    R(11) = gm_u32(R(7) + R(8));
    R(10) = gm_u32(R(5) + R(8));
    R(9) = gm_u32(R(4));
    R(8) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(6));
    R(4) = gm_u32(R(6) + 4);
    R(0) = gm_u32(R(6) + 8);
    gm_set_u32(R(3) + 1528, R(11));
    gm_set_u32(R(3) + 1532, R(10));
    gm_set_u32(R(3) + 1708, R(9));
    gm_set_u32(R(3) + 1712, R(8));
    gm_set_u32(R(3) + 1716, R(7));
    gm_set_u32(R(3) + 1720, R(5));
    gm_set_u32(R(3) + 1724, R(4));
    gm_set_u32(R(3) + 1728, R(0));
}

/* 0x80020000 (by use): uses D_80352974 */
static void ens_20000(GM_CTX) {
    R(5) = D_80352974;
    R(4) = gm_u32(R(5) + 4);
    R(3) = gm_u32(R(5) + 64);
    R(0) = gm_u32(R(5) + 124);
    R(3) = R(4) + R(3);
    R(3) = R(3) + R(0);
}

/* 0x80020020 (by use) */
static void ens_20020(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 8) & 0x3u;
    if (CMPU(R(0), 2) == 0) {
        R(4) = gm_u32(R(3) + 1524);
        R(0) = gm_u32(R(3) + 1528);
        R(0) = R(4) + R(0);
        gm_set_u32(R(3) + 1536, R(0));
        return;
    }
    R(0) = rotl32(R(4), 5) & 0x1u;
    if (CMPU(R(0), 1) != 0) {
        R(0) = gm_u32(R(3) + 1524);
        gm_set_u32(R(3) + 1536, R(0));
        gm_set_u32(R(3) + 1540, R(0));
        return;
    }
    R(0) = 0;
    gm_set_u32(R(3) + 1536, R(0));
    gm_set_u32(R(3) + 1540, R(0));
}

/* 0x80020070 (by use): calls fn; uses D_80427810, DSCSTAGE_C_M_EXEFRAME, D_80352974 */
static void ens_20070(GM_CTX) {
    I2_FN(0x80020070u);
    R(0) = gm_u32(D_80427810);
    NV_R(31, gm_u32(DSCSTAGE_C_M_EXEFRAME));
    if (CMPU(R(31), R(0)) != 0) {
        NV_R(29, 0);
        NV_R(30, D_80352974);
        for (;;) {
            R(0) = gm_u32(R(30) + 4);
            if (CMPS(R(0), 0) > 0) {
                R(0) = gm_u8(R(30));
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(30);
                    BL(0x800200D0u, hle_fn_8001F8A0);
                } else {
                    R(3) = R(30);
                    BL(0x800200C4u, hle_fn_8001F800);
                }
            }
            NV_R(29, R(29) + 1);
            NV_R(30, R(30) + 60);
            if (CMPS(R(29), 3) >= 0) break;
            GM_LOOP();
        }
        gm_set_u32(D_80427810, R(31));
    }
}

/* 0x80020100 (by use): calls fn, mEf::createEffect, dAudio::cvtSndObjctPos,
 * SndObjctCmnMap::startSound, __ptmf_scall; 3 virtual calls; uses D_80352974,
 * DSCSTAGE_C_M_EXEFRAME, D_80301BE8, DAUDIO_G_PSNDOBJMAP */
static void ens_20100(GM_CTX) {
    I2_FN(0x80020100u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 8) & 0x3u;
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 1532);
        R(0) = gm_u32(R(3) + 1528);
        R(6) = gm_u32(R(3) + 1520);
        R(5) = R(5) + R(0);
        R(0) = gm_u32(R(3) + 1524);
        R(4) = gm_u32(R(3) + 1536);
        R(0) = R(6) + R(0);
        R(4) = R(4) + 1;
        R(5) = R(5) + R(0);
        R(0) = divwu(R(4), R(5));
        R(0) = ((int32_t)R(0) * (int32_t)R(5));
        NV_R(31, R(4) - R(0));
        gm_set_u32(R(3) + 1536, R(31));
    } else {
        R(0) = gm_u32(R(3) + 1508);
        R(6) = gm_u32(R(3) + 1540);
        R(7) = D_80352974;
        R(8) = ((int32_t)R(0) * 60);
        R(5) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
        R(4) = gm_u32(R(3) + 1532);
        R(0) = gm_u32(R(3) + 1528);
        R(6) = R(6) + R(5);
        R(5) = R(7) + R(8);
        R(7) = gm_u32(R(5) + 8);
        R(4) = R(4) + R(0);
        R(5) = gm_u32(R(3) + 1520);
        R(0) = gm_u32(R(3) + 1524);
        NV_R(31, R(6) - R(7));
        R(0) = R(5) + R(0);
        R(4) = R(4) + R(0);
        R(0) = divwu(R(31), R(4));
        R(0) = ((int32_t)R(0) * (int32_t)R(4));
        NV_R(31, R(31) - R(0));
    }
    R(4) = gm_u32(R(3) + 1524);
    R(0) = gm_u32(R(3) + 1528);
    R(0) = R(4) + R(0);
    if (CMPU(R(31), R(0)) == 0) {
        R(3) = R(30);
        BL(0x800201CCu, hle_fn_800204D0);
        R(0) = gm_u32(R(30) + 4);
        R(0) = rotl32(R(0), 16) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(30) + 176);
            LFS(1, R(30) + 172);
            R(3) = D_80301BE8;
            LFS(0, F_5500_B26C);
            R(5) = sp + 24;
            STFS(sp + 24, 1);
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 28, 2);
            STFS(sp + 32, 0);
            BL(0x8002020Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(0) = gm_u32(R(30) + 4);
        R(0) = rotl32(R(0), 14) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(30) + 172;
            BL(0x80020228u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 16;
            R(4) = 733;
            R(6) = 0;
            BL(0x8002023Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30);
    R(5) = R(31);
    R(4) = sp + 8;
    BL(0x80020254u, hle_fn_80020440);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_B268);
        STFS(sp + 12, 0);
    } else {
        if (CMPS(R(3), 1) == 0) {
            R(4) = gm_u32(sp + 8);
            R(3) = R(30);
            R(12) = R(30) + 1708;
            BL(0x80020298u, __ptmf_scall_802DCBFC);
            STFS(sp + 12, 1);
        } else {
            if (CMPS(R(3), 2) == 0) {
                LFS(0, F_256);
                STFS(sp + 12, 0);
            } else {
                if (CMPS(R(3), 3) == 0) {
                    R(4) = gm_u32(sp + 8);
                    R(3) = R(30);
                    R(12) = R(30) + 1720;
                    BL(0x800202C0u, __ptmf_scall_802DCBFC);
                    STFS(sp + 12, 1);
                }
            }
        }
    }
    R(3) = R(30);
    R(4) = sp + 12;
    BL(0x800202D4u, hle_fn_800203C0);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    LFS(1, sp + 12);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    BCTRL(0x800202ECu);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    BCTRL(0x80020300u);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, F_512);
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    STFD(sp + 40, 0);
    R(3) = gm_u32(sp + 44);
    R(0) = (int16_t)R(3);
    if (CMPS(R(0), 2048) > 0) {
        R(3) = 2048;
    }
    if (CMPS(R(31), 1) != 0) {
        if (CMPS(R(31), 3) == 0) {
            R(0) = (int16_t)gm_u16(R(30) + 258);
            R(0) = R(0) - R(3);
            gm_set_u16(R(30) + 258, R(0));
        }
    } else {
        R(0) = (int16_t)gm_u16(R(30) + 258);
        R(0) = R(0) + R(3);
        gm_set_u16(R(30) + 258, R(0));
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    BCTRL(0x8002036Cu);
    R(3) = 1;
}

/* 0x80020390 (by use) */
static void ens_20390(GM_CTX) {
}

/* 0x800203A0 (by use) */
static void ens_203a0(GM_CTX) {
    LFS(1, F_0_B268);
}

/* 0x800203B0 (by use) */
static void ens_203b0(GM_CTX) {
}

/* 0x800203C0 (by use) */
static void ens_203c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 12) & 0xFu;
    if (CMPU(R(0), 1) == 0) {
        LFS(2, R(4) + 0);
        LFS(1, F_7);
        LFS(0, F_0_0625);
        FS(1, F(2) * F(1));
        FS(0, F(1) * F(0));
        STFS(R(4) + 0, 0);
        return;
    }
    if (CMPU(R(0), 2) == 0) {
        LFS(2, R(4) + 0);
        LFS(1, F_14);
        LFS(0, F_0_0625);
        FS(1, F(2) * F(1));
        FS(0, F(1) * F(0));
        STFS(R(4) + 0, 0);
        return;
    }
    if (CMPU(R(0), 3) != 0) return;
    LFS(2, R(4) + 0);
    LFS(1, F_10);
    LFS(0, F_0_0625);
    FS(1, F(2) * F(1));
    FS(0, F(1) * F(0));
    STFS(R(4) + 0, 0);
}

/* 0x80020440 (by use) */
static void ens_20440(GM_CTX) {
    GM_FRAME(32);
    const gptr sp = gm_frame_sp;
    R(10) = 0;
    R(0) = 4;
    R(9) = gm_u32(R(3) + 1524);
    R(11) = sp + 8;
    R(7) = gm_u32(R(3) + 1528);
    R(6) = gm_u32(R(3) + 1520);
    R(8) = R(9) + R(7);
    R(3) = gm_u32(R(3) + 1532);
    R(7) = R(8) + R(6);
    gm_set_u32(sp + 8, R(10));
    R(6) = R(7) + R(3);
    R(3) = 0;
    gm_set_u32(sp + 12, R(9));
    gm_set_u32(sp + 16, R(8));
    gm_set_u32(sp + 20, R(7));
    gm_set_u32(sp + 24, R(6));
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(11));
        if (CMPU(R(5), R(0)) >= 0 && (R(0) = gm_u32(R(11) + 4), CMPU(R(5), R(0)) < 0)) {
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(6) = sp + 8;
            R(0) = gm_u32(R(6) + R(0));
            R(0) = R(5) - R(0);
            gm_set_u32(R(4) + 0, R(0));
            break;
        }
        R(11) = R(11) + 4;
        R(3) = R(3) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = -1;
            break;
        }
        GM_LOOP();
    }
}

/* 0x800204D0 (by use): calls dQuake_c::startShockAll; uses DQUAKE_C_M_INSTANCE */
static void ens_204d0(GM_CTX) {
    R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
    R(4) = 0;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60(GM_PASS);
}

/* 0x800204F0 (by use): uses D_802EE0E8 */
static void ens_204f0(GM_CTX) {
    GM_FRAME(16);
    const gptr sp = gm_frame_sp;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = 0x43300000u;
    R(3) = D_802EE0E8;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int16_t)gm_u16(R(3) + R(4));
    LFD(1, D_I2F_S);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFD(0, sp + 8);
    FS(1, F(0) - F(1));
}

/* 0x80020530 (by use): uses D_802EE148 */
static void ens_20530(GM_CTX) {
    GM_FRAME(16);
    const gptr sp = gm_frame_sp;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = 0x43300000u;
    R(3) = D_802EE148;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int16_t)gm_u16(R(3) + R(4));
    LFD(1, D_I2F_S);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFD(0, sp + 8);
    FS(1, F(0) - F(1));
}

/* 0x80020570 (by use): uses D_802EE180 */
static void ens_20570(GM_CTX) {
    GM_FRAME(16);
    const gptr sp = gm_frame_sp;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = 0x43300000u;
    R(3) = D_802EE180;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int16_t)gm_u16(R(3) + R(4));
    LFD(1, D_I2F_S);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFD(0, sp + 8);
    FS(1, F(0) - F(1));
}

/* 0x800205B0 (by use) */
static void ens_205b0(GM_CTX) {
    GM_FRAME(32);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    LFD(2, D_I2F_U);
    R(3) = gm_u32(R(3) + 1532);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_256);
    gm_set_u32(sp + 8, R(0));
    LFD(0, sp + 8);
    gm_set_u32(sp + 20, R(4));
    FS(0, F(0) - F(2));
    gm_set_u32(sp + 16, R(0));
    FS(3, F(1) / F(0));
    LFD(0, sp + 16);
    FS(0, F(0) - F(2));
    FS(0, F(3) * F(0));
    FS(1, F(1) - F(0));
}

/* 0x80020600 (by use): uses D_802EE148 */
static void ens_20600(GM_CTX) {
    GM_FRAME(16);
    const gptr sp = gm_frame_sp;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = 0x43300000u;
    R(3) = D_802EE148;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int16_t)gm_u16(R(3) + R(4));
    LFD(2, D_I2F_S);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, F_256);
    LFD(1, sp + 8);
    FS(1, F(1) - F(2));
    FS(1, F(0) - F(1));
}

/* 0x80020640 (by use) */
static void ens_20640(GM_CTX) {
    GM_FRAME(32);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    LFD(2, D_I2F_U);
    R(3) = gm_u32(R(3) + 1532);
    gm_set_u32(sp + 12, R(3));
    LFS(1, F_256);
    gm_set_u32(sp + 8, R(0));
    LFD(0, sp + 8);
    gm_set_u32(sp + 20, R(4));
    FS(0, F(0) - F(2));
    gm_set_u32(sp + 16, R(0));
    FS(3, F(1) / F(0));
    LFD(0, sp + 16);
    FS(0, F(0) - F(2));
    FS(0, F(3) * F(0));
    FS(1, F(1) - F(0));
}

/* 0x800206E0: YoshiDamageCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void ens_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x800206F0: EnDamageCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void ens_EnDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x80020700: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls ActivePhysics::__dt, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d11anmTexPat_cFv,
 * __dt__Q23m3d5mdl_cFv, dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv */
static void ens_dtor(GM_CTX) {
    I2_FN(0x80020700u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1544;
        BL(0x80020730u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1464;
        R(4) = -1;
        BL(0x8002073Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x80020748u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80020754u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80020760u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8002076Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002077Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x800207A0: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls __construct_array, __register_global_object; uses
 * D_80352974, FN_80020800, FN_80020850, FN_80020890, D_80352968 */
static void ens_sinit(GM_CTX) {
    I2_FN(0x800207A0u);
    R(0) = ctx->lr;
    R(6) = 60;
    R(3) = D_80352974;
    R(4) = FN_80020800;
    R(5) = FN_80020850;
    R(7) = 3;
    BL(0x800207D0u, __construct_array_802DC9A0);
    R(4) = FN_80020890;
    R(3) = 0;
    R(5) = D_80352968;
    BL(0x800207E8u, __register_global_object_802DC780);
}

/* ==============================================================================================
 * E2 0x80020800-0x800238C0: daEnBlockMain_c, the base of the hit blocks (? / brick blocks the
 * players hit from below or above): the collision callbacks, the result of a hit (blockResult),
 * the up / down moves, the item it gives out
 */
/* 0x80020800 (by use) */
static void blk_20800(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 36, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(3) + 48, R(0));
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 56, R(0));
}

/* 0x80020850 (by use): calls __dl__FPv */
static void blk_20850(GM_CTX) {
    I2_FN(0x80020850u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80020878u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x80020890 (by use): calls __destroy_arr; uses D_80352974, FN_80020850 */
static void blk_20890(GM_CTX) {
    R(3) = D_80352974;
    R(5) = 60;
    R(4) = FN_80020850;
    R(6) = 3;
    __destroy_arr_802DCA98(GM_PASS);
}

/* 0x800208B0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_208b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800208C0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_208c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800208D0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_208d0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800208E0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_208e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800208F0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_208f0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80020900 (by use): uses DSTATEBASE_C_MNOSTATE */
static void blk_20900(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80020910 (by use): calls fn; 3 virtual calls */
static void blk_20910(GM_CTX) {
    I2_FN(0x80020910u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 3) != 0) {
        R(0) = gm_u16(R(4) + 8);
        if ((CMPU(R(0), 411) == 0 && (R(0) = gm_u8(R(3) + 1673), CMPS(R(0), 0) == 0)) && (R(0) = gm_u8(R(3) + 1663), CMPS(R(0), 0) != 0)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            BCTRL(0x80020A70u);
            R(3) = gm_u8(R(3));
            R(0) = 1;
            gm_set_u8(R(31) + 909, R(3));
            gm_set_u8(R(31) + 870, R(0));
        }
    } else {
        R(3) = R(31);
        BL(0x80020944u, hle_fn_800979B0);
        if ((CMPS(R(3), 0) == 0 && (R(0) = gm_u8(R(30) + 1673), CMPS(R(0), 0) == 0)) && (R(0) = gm_u8(R(30) + 1663), CMPS(R(0), 0) != 0)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            BCTRL(0x80020978u);
            R(4) = gm_u32(R(31) + 288);
            R(3) = gm_u8(R(3));
            R(0) = R(4) & 0x4u;
            CR0(ctx, R(0));
            gm_set_u8(R(31) + 909, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 308);
                R(0) = R(4) | 0x4u;
                gm_set_u32(R(31) + 288, R(0));
                R(0) = R(3) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                gm_set_u32(R(31) + 308, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 8;
                    gm_set_u32(R(31) + 308, R(0));
                }
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                NV_R(29, gm_u32(R(31) + 308));
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                BCTRL(0x800209C8u);
                R(0) = gm_u8(R(3));
                R(4) = R(31);
                R(5) = R(29);
                R(3) = R(31) + 1296;
                R(6) = (int8_t)R(0);
                BL(0x800209E0u, fn_8009F770);
            }
            R(0) = 1;
            gm_set_u8(R(31) + 870, R(0));
            LFS(1, R(31) + 172);
            LFS(0, R(31) + 208);
            LFS(3, R(30) + 172);
            LFS(2, R(30) + 208);
            FS(1, F(1) + F(0));
            FS(2, F(3) + F(2));
            BL(0x80020A04u, hle_fn_80064A30);
            R(0) = gm_u16(R(31) + 8);
            gm_set_u8(R(31) + 1112, R(3));
            if (CMPU(R(0), 60) == 0 && ((R(0) = gm_u16(R(31) + 3530), (CMPU(R(0), 14) == 0 || CMPU(R(0), 11) == 0) || CMPU(R(0), 1) == 0))) {
                R(0) = 1;
                gm_set_u8(R(30) + 1639, R(0));
            }
        }
    }
}

/* 0x80020AA0 (by use): calls daPyMng_c::getPlayer, fn; 3 virtual calls */
static void blk_20aa0(GM_CTX) {
    I2_FN(0x80020AA0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if ((CMPU(R(0), 1) == 0 || CMPU(R(0), 2) == 0) && ((R(0) = gm_u32(R(3) + 1548), R(4) = R(0) & 0x8u, CMPS(R(4), 0) != 0 || (R(0) = R(0) & 0x20u, CMPS(R(0), 0) != 0)))) {
        if (CMPS(R(4), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 1612, R(0));
        }
        R(0) = gm_u16(R(3) + 1632);
        if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 1673), CMPU(R(0), 1) == 0)) {
            R(0) = gm_u8(R(3) + 1674);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 1674, R(0));
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        BCTRL(0x80020B30u);
        NV_R(31, gm_u8(R(3)));
        R(0) = (int8_t)R(31);
        if (CMPS(R(0), -1) != 0) {
            if (CMPS(R(30), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 224);
                ctx->ctr = R(12);
                BCTRL(0x80020B5Cu);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = (int8_t)R(31);
                    BL(0x80020B6Cu, hle_getPlayer__9daPyMng_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        BL(0x80020B78u, hle_fn_8013AAA0);
                        if (CMPS(R(3), 0) != 0) {
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            BCTRL(0x80020B90u);
                            NV_R(31, gm_u8(R(3)));
                        }
                    }
                }
            }
            R(3) = (int8_t)R(31);
            R(0) = 1;
            R(3) = R(29) + R(3);
            gm_set_u8(R(3) + 1644, R(31));
            gm_set_u8(R(29) + 1664, R(0));
            gm_set_u8(R(29) + 909, R(31));
        }
        R(3) = R(29);
    } else {
        R(3) = 0;
    }
}

/* 0x80020BE0: daPlBase_c::isItemKinopio (the symbol map's) */
static void blk_isItemKinopio(GM_CTX) {
    R(3) = 0;
}

/* 0x80020BF0: daEnBlockMain_c::OPhysicsCallback1 (the symbol map's): calls daPlBase_c::testFlag,
 * fn; 1 virtual call */
static void blk_OPhysicsCallback1(GM_CTX) {
    I2_FN(0x80020BF0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if ((CMPU(R(0), 1) == 0 || CMPU(R(0), 2) == 0) && CMPS(R(4), 0) != 0) {
        R(0) = gm_u8(R(3) + 1673);
        if (CMPS(R(0), 0) == 0 && (R(0) = gm_u16(R(3) + 1632), CMPS(R(0), 0) != 0)) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x80020C50u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(29) + 1674);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(29) + 1674, R(0));
            } else {
                R(3) = R(30);
                R(4) = 31;
                BL(0x80020C64u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(29) + 1674);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(29) + 1674, R(0));
                }
            }
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        BCTRL(0x80020C8Cu);
        R(4) = gm_u8(R(3));
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            R(3) = R(29) + R(0);
            R(0) = 1;
            gm_set_u8(R(3) + 1640, R(4));
            gm_set_u8(R(3) + 1669, R(0));
        }
        R(0) = gm_u32(R(30) + 4240);
        NV_R(31, 0);
        if (CMPS(R(0), 0) == 0 || CMPS(R(0), 3) == 0) {
            NV_R(31, 1);
        }
        R(3) = R(30);
        R(4) = 31;
        BL(0x80020CD4u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 2;
            gm_set_u8(R(29) + 1664, R(0));
        }
        R(0) = gm_u8(R(29) + 1675);
        if (CMPU(R(0), 1) != 0 || CMPS(R(31), 0) != 0) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x80020D24u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u8(R(29) + 1664, R(0));
            }
        } else {
            R(3) = R(30);
            R(4) = 30;
            BL(0x80020D04u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u8(R(29) + 1664, R(0));
            }
        }
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80020D40u, hle_fn_80020910);
}

/* 0x80020D60 (by use): calls daPlBase_c::testFlag, fn; 1 virtual call */
static void blk_20d60(GM_CTX) {
    I2_FN(0x80020D60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if ((CMPU(R(0), 1) == 0 || CMPU(R(0), 2) == 0) && CMPS(R(4), 0) != 0) {
        R(0) = gm_u8(R(3) + 1673);
        if (CMPS(R(0), 0) == 0 && (R(0) = gm_u16(R(3) + 1632), CMPS(R(0), 0) != 0)) {
            R(3) = R(31);
            R(4) = 28;
            BL(0x80020DBCu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(30) + 1674);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(30) + 1674, R(0));
            } else {
                R(3) = R(31);
                R(4) = 31;
                BL(0x80020DD0u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(30) + 1674);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(30) + 1674, R(0));
                }
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        BCTRL(0x80020DF8u);
        R(4) = gm_u8(R(3));
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            R(3) = R(30) + R(0);
            R(0) = 1;
            gm_set_u8(R(3) + 1640, R(4));
            gm_set_u8(R(3) + 1669, R(0));
        }
        R(3) = R(31);
        R(4) = 28;
        BL(0x80020E24u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 2;
            gm_set_u8(R(30) + 1664, R(0));
        } else {
            R(3) = R(31);
            R(4) = 31;
            BL(0x80020E38u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u8(R(30) + 1664, R(0));
            }
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80020E54u, hle_fn_80020910);
}

/* 0x80020E70: daEnBlockMain_c::OPhysicsCallback2 (the symbol map's): calls fn */
static void blk_OPhysicsCallback2(GM_CTX) {
    I2_FN(0x80020E70u);
    R(0) = ctx->lr;
    BL(0x80020E80u, hle_fn_80020AA0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1663, R(0));
    }
}

/* 0x80020EA0 (by use): calls fn */
static void blk_20ea0(GM_CTX) {
    I2_FN(0x80020EA0u);
    R(0) = ctx->lr;
    BL(0x80020EB0u, hle_fn_80020AA0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1663, R(0));
    }
}

/* 0x80020ED0 (by use): 1 virtual call */
static void blk_20ed0(GM_CTX) {
    I2_FN(0x80020ED0u);
    R(0) = 3;
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1664, R(0));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    BCTRL(0x80020F08u);
    R(4) = gm_u8(R(3));
    R(0) = (int8_t)R(4);
    if (CMPS(R(0), -1) != 0) {
        R(3) = R(30) + R(0);
        gm_set_u8(R(3) + 1648, R(4));
        gm_set_u8(R(30) + 1652, R(4));
    }
    gm_set_u8(R(30) + 1677, R(31));
}

/* 0x80020F40 (by use): calls fn; 2 virtual calls; uses D_80353A64 */
static void blk_20f40(GM_CTX) {
    I2_FN(0x80020F40u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 3) != 0 || (R(0) = gm_u32(R(4) + 1276), R(0) = R(0) & 0x1u, CMPS(R(0), 0) == 0)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(4) + 916);
        R(3) = R(4) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BCTRL(0x80020F90u);
        R(12) = gm_u32(R(3));
        R(4) = D_80353A64;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80020FA8u);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(29);
            R(4) = R(30);
            R(5) = R(31);
            BL(0x80020FC8u, hle_fn_80020ED0);
            R(3) = 1;
        }
    }
}

/* 0x80021010: daEnBlockMain_c::OPhysicsCallback3 (the symbol map's): calls fn; 1 virtual call */
static void blk_OPhysicsCallback3(GM_CTX) {
    I2_FN(0x80021010u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = gm_u32(R(3) + 1548);
    R(0) = R(6) & 0x28u;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 1) == 0 || CMPU(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            BCTRL(0x8002108Cu);
            R(4) = gm_u8(R(3));
            R(0) = (int8_t)R(4);
            if (CMPS(R(0), -1) != 0) {
                R(3) = R(29) + R(0);
                R(0) = R(31) + 1;
                gm_set_u8(R(3) + 1665, R(0));
                gm_set_u8(R(3) + 1648, R(4));
            }
        } else {
            BL(0x800210B4u, hle_fn_80020F40);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x800210CCu, hle_fn_80021100);
            }
        }
    } else {
        R(0) = R(6) & 0x8u;
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 1612, R(0));
        }
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80021060u, hle_fn_80020ED0);
    }
}

/* 0x800210F0 (by use): calls daEnBlockMain_c::OPhysicsCallback3 */
static void blk_210f0(GM_CTX) {
    hle_OPhysicsCallback3__15daEnBlockMain_c(GM_PASS);
}

/* 0x80021100 (by use) */
static void blk_21100(GM_CTX) {
    if (CMPS(R(3), 0) == 0) return;
    R(4) = gm_u32(R(3) + 1548);
    R(0) = R(4) & 0x2u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1661, R(0));
        gm_set_u8(R(3) + 1662, R(5));
        return;
    }
    R(0) = R(4) & 0x28u;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 1;
    gm_set_u8(R(3) + 1663, R(0));
}

/* 0x80021140 (by use) */
static void blk_21140(GM_CTX) {
}

/* 0x80021150 (by use) */
static void blk_21150(GM_CTX) {
}

/* 0x80021160 (by use): calls daEnBlockMain_c::OPhysicsCallback3 */
static void blk_21160(GM_CTX) {
    hle_OPhysicsCallback3__15daEnBlockMain_c(GM_PASS);
}

/* 0x80021170: daEnBlockMain_c::PhysicsCallback2 (the symbol map's) */
static void blk_PhysicsCallback2(GM_CTX) {
    R(3) = 0;
}

/* 0x80021180: daEnBlockMain_c::PhysicsCallback1 (the symbol map's) */
static void blk_PhysicsCallback1(GM_CTX) {
    LFS(1, R(3) + 236);
    LFS(0, F_0_B294);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x800211A0: daEnBlockMain_c::PhysicsCallback3 (the symbol map's) */
static void blk_PhysicsCallback3(GM_CTX) {
    R(3) = 0;
}

/* 0x800211B0 (by use): 1 virtual call */
static void blk_211b0(GM_CTX) {
    I2_FN(0x800211B0u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, gm_u32(R(4) + 4));
    if (CMPS(R(31), 0) != 0) {
        LFS(2, R(31) + 236);
        LFS(0, F_0_B294);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1) && (R(30) = gm_u32(R(3) + 4), R(0) = gm_u8(R(30) + 1676), CMPS(R(0), 0) == 0)) {
                R(0) = 1;
                gm_set_u16(R(30) + 1634, R(0));
                R(3) = R(31);
                R(12) = gm_u32(R(31) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                BCTRL(0x80021220u);
                R(0) = gm_u8(R(3));
                gm_set_u8(R(30) + 1684, R(0));
                LFS(0, F_2);
                LFS(3, R(31) + 176);
                FS(1, F(0) * F(31));
                LFS(2, R(31) + 180);
                LFS(4, R(31) + 172);
                LFS(0, F_0_B294);
                FS(1, F(3) - F(1));
                STFS(sp + 8, 4);
                STFS(R(31) + 176, 1);
                STFS(sp + 16, 2);
                STFS(sp + 12, 1);
                STFS(R(31) + 236, 0);
            }
        }
    }
}

/* 0x80021280 (by use): calls fn */
static void blk_21280(GM_CTX) {
    R(5) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 1) == 0) {
        LFS(1, R(3) + 112);
        R(5) = 0;
        hle_fn_800211B0(GM_PASS);
        return;
    }
    if (CMPU(R(0), 2) != 0) return;
    LFS(1, R(3) + 120);
    R(5) = 1;
    hle_fn_800211B0(GM_PASS);
}

/* 0x800212C0: daEnBlockMain_c::blockResult (the symbol map's) */
static void blk_blockResult(GM_CTX) {
    R(0) = gm_u8(R(3) + 1663);
    R(5) = 0;
    if (CMPS(R(0), 0) != 0 || (R(0) = gm_u32(R(3) + 1612), CMPS(R(0), 0) != 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 1684, R(0));
        R(4) = gm_u8(R(3) + 1644);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
            gm_set_u8(R(3) + 644, R(4));
        }
        R(4) = gm_u8(R(3) + 1645);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
            gm_set_u8(R(3) + 644, R(4));
        }
        R(4) = gm_u8(R(3) + 1646);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
            gm_set_u8(R(3) + 644, R(4));
        }
        R(4) = gm_u8(R(3) + 1647);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
            gm_set_u8(R(3) + 644, R(4));
        }
        R(0) = gm_u32(R(3) + 1612);
        R(4) = 2;
        gm_set_u8(R(3) + 1677, R(4));
        R(5) = 1;
        if (CMPS(R(0), 0) != 0) {
            R(5) = 3;
        }
    }
    R(0) = gm_u8(R(3) + 1664);
    if (CMPU(R(0), 2) != 0) {
        if (CMPU(R(0), 3) == 0) {
            R(0) = gm_u32(R(3) + 1612);
            R(4) = 0;
            gm_set_u8(R(3) + 1684, R(4));
            R(5) = 1;
            if (CMPS(R(0), 0) != 0) {
                R(5) = 3;
            }
            R(0) = 2;
            gm_set_u8(R(3) + 1677, R(0));
            R(4) = gm_u8(R(3) + 1648);
            R(0) = (int8_t)R(4);
            if (CMPS(R(0), -1) != 0) {
                gm_set_u8(R(3) + 1684, R(4));
                gm_set_u8(R(3) + 644, R(4));
            }
            R(4) = gm_u8(R(3) + 1649);
            R(0) = (int8_t)R(4);
            if (CMPS(R(0), -1) != 0) {
                gm_set_u8(R(3) + 1684, R(4));
                gm_set_u8(R(3) + 644, R(4));
            }
            R(4) = gm_u8(R(3) + 1650);
            R(0) = (int8_t)R(4);
            if (CMPS(R(0), -1) != 0) {
                gm_set_u8(R(3) + 1684, R(4));
                gm_set_u8(R(3) + 644, R(4));
            }
            R(4) = gm_u8(R(3) + 1651);
            R(0) = (int8_t)R(4);
            if (CMPS(R(0), -1) != 0) {
                gm_set_u8(R(3) + 1684, R(4));
                gm_set_u8(R(3) + 644, R(4));
            }
        }
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 1684, R(0));
        R(4) = gm_u8(R(3) + 1640);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
        }
        R(4) = gm_u8(R(3) + 1641);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
        }
        R(4) = gm_u8(R(3) + 1642);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
        }
        R(4) = gm_u8(R(3) + 1643);
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), -1) != 0) {
            gm_set_u8(R(3) + 1684, R(4));
        }
        R(0) = 3;
        gm_set_u8(R(3) + 1677, R(0));
        R(5) = 2;
    }
    R(3) = R(5);
}

/* 0x80021470 (by use): calls daPyMng_c::getCtrlPlayer; 1 virtual call; uses ENEMYBOUNCEVALUE */
static void blk_21470(GM_CTX) {
    I2_FN(0x80021470u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = (int8_t)R(4);
    BL(0x80021494u, hle_getCtrlPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = 1;
        LFS(1, F_0_2815);
        R(5) = 0;
        LFS(0, ENEMYBOUNCEVALUE);
        R(6) = 0;
        R(12) = gm_u32(R(12) + 1020);
        FS(1, F(1) + F(0));
        LFS(2, R(3) + 268);
        ctx->ctr = R(12);
        BCTRL(0x800214C8u);
        R(0) = (int8_t)R(31);
        R(4) = 1;
        R(3) = R(30) + R(0);
        gm_set_u8(R(3) + 1653, R(4));
    }
}

/* 0x800214F0 (by use): calls fn */
static void blk_214f0(GM_CTX) {
    I2_FN(0x800214F0u);
    R(0) = ctx->lr;
    LFS(0, F_0_B294);
    NV_R(30, R(3));
    LFS(1, R(3) + 236);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2) && (R(0) = gm_u8(R(3) + 1673), CMPU(R(0), 1) != 0)) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30) + R(31);
            R(0) = gm_u8(R(3) + 1653);
            if (CMPS(R(0), 0) == 0 && (R(0) = gm_u8(R(3) + 1640), R(4) = (int8_t)R(0), CMPS(R(4), -1) != 0)) {
                R(3) = R(30);
                BL(0x80021554u, hle_fn_80021470);
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) {
                return;
            }
            GM_LOOP();
        }
    }
}

/* 0x80021580 (by use): calls daPyMng_c::getCtrlPlayer; 1 virtual call; uses ENEMYBOUNCEVALUE */
static void blk_21580(GM_CTX) {
    I2_FN(0x80021580u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = (int8_t)R(4);
    BL(0x800215A4u, hle_getCtrlPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = 1;
        LFS(1, F_0_2815);
        R(5) = 0;
        LFS(0, ENEMYBOUNCEVALUE);
        R(6) = 0;
        R(12) = gm_u32(R(12) + 1020);
        FS(1, F(1) + F(0));
        LFS(2, R(3) + 268);
        ctx->ctr = R(12);
        BCTRL(0x800215D8u);
        R(0) = (int8_t)R(31);
        R(4) = 1;
        R(3) = R(30) + R(0);
        gm_set_u8(R(3) + 1653, R(4));
    }
}

/* 0x80021600 (by use): calls fn */
static void blk_21600(GM_CTX) {
    I2_FN(0x80021600u);
    R(0) = ctx->lr;
    LFS(0, F_0_B294);
    NV_R(30, R(3));
    LFS(1, R(3) + 236);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2) && (R(0) = gm_u8(R(3) + 1673), CMPU(R(0), 1) != 0)) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30) + R(31);
            R(0) = gm_u8(R(3) + 1653);
            if (CMPS(R(0), 0) == 0 && (R(0) = gm_u8(R(3) + 1640), R(4) = (int8_t)R(0), CMPS(R(4), -1) != 0)) {
                R(3) = R(30);
                BL(0x80021664u, hle_fn_80021580);
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) {
                return;
            }
            GM_LOOP();
        }
    }
}

/* 0x80021690: daEnBlockMain_c::blockInit (the symbol map's) */
static void blk_blockInit(GM_CTX) {
    LFS(3, F_1_B2A0);
    R(6) = 0;
    R(5) = -1;
    LFS(2, F_0_0546875);
    LFS(0, F_1_28125);
    R(4) = 8;
    R(0) = 2;
    STFS(R(3) + 1584, 1);
    STFS(R(3) + 1592, 3);
    STFS(R(3) + 1596, 2);
    STFS(R(3) + 1600, 0);
    gm_set_u8(R(3) + 1653, R(6));
    gm_set_u8(R(3) + 1640, R(5));
    gm_set_u8(R(3) + 1644, R(5));
    gm_set_u8(R(3) + 1648, R(5));
    gm_set_u8(R(3) + 1657, R(6));
    gm_set_u8(R(3) + 1654, R(6));
    gm_set_u8(R(3) + 1641, R(5));
    gm_set_u8(R(3) + 1645, R(5));
    gm_set_u8(R(3) + 1649, R(5));
    gm_set_u8(R(3) + 1658, R(6));
    gm_set_u8(R(3) + 1655, R(6));
    gm_set_u8(R(3) + 1642, R(5));
    gm_set_u8(R(3) + 1646, R(5));
    gm_set_u8(R(3) + 1650, R(5));
    gm_set_u8(R(3) + 1659, R(6));
    gm_set_u8(R(3) + 1656, R(6));
    gm_set_u8(R(3) + 1643, R(5));
    gm_set_u8(R(3) + 1647, R(5));
    gm_set_u8(R(3) + 1651, R(5));
    gm_set_u8(R(3) + 1660, R(6));
    gm_set_u8(R(3) + 1675, R(6));
    gm_set_u8(R(3) + 1652, R(5));
    gm_set_u8(R(3) + 1663, R(6));
    gm_set_u32(R(3) + 1612, R(6));
    gm_set_u8(R(3) + 1639, R(6));
    gm_set_u8(R(3) + 1661, R(6));
    gm_set_u8(R(3) + 1664, R(6));
    gm_set_u32(R(3) + 1608, R(6));
    gm_set_u16(R(3) + 1632, R(4));
    gm_set_u8(R(3) + 1673, R(6));
    gm_set_u8(R(3) + 1674, R(0));
}

/* 0x80021740 (by use): calls dBc_c::set; uses D_80020001 */
static void blk_21740(GM_CTX) {
    R(7) = -28672;
    R(5) = D_80020001;
    R(8) = 28672;
    R(0) = 0x10000u;
    gm_set_u32(R(3) + 1316, R(5));
    R(4) = R(3);
    R(6) = R(3) + 1316;
    gm_set_u32(R(3) + 1320, R(7));
    R(5) = 0;
    R(7) = 0;
    gm_set_u32(R(3) + 1324, R(8));
    gm_set_u32(R(3) + 1328, R(0));
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(GM_PASS);
}

/* 0x80021780 (by use): calls dBc_c::checkHead */
static void blk_21780(GM_CTX) {
    R(0) = gm_u32(R(3) + 504);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0;
    R(3) = R(3) + 492;
    checkHead__5dBc_cFUl_8006EF40(GM_PASS);
}

/* 0x800217B0: daEnBlockMain_c::blockUpdate (the symbol map's) */
static void blk_blockUpdate(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u8(R(3) + 1640, R(4));
    gm_set_u8(R(3) + 1644, R(4));
    gm_set_u8(R(3) + 1641, R(4));
    gm_set_u8(R(3) + 1645, R(4));
    gm_set_u8(R(3) + 1642, R(4));
    gm_set_u8(R(3) + 1646, R(4));
    gm_set_u8(R(3) + 1643, R(4));
    gm_set_u8(R(3) + 1647, R(4));
    gm_set_u8(R(3) + 1652, R(4));
    gm_set_u8(R(3) + 1663, R(0));
    gm_set_u32(R(3) + 1612, R(0));
    gm_set_u8(R(3) + 1664, R(0));
    gm_set_u8(R(3) + 1661, R(0));
}

/* 0x800217F0 (by use): calls mEf::createEffect, dAudio::cvtSndObjctPos,
 * SndObjctCmnMap::startSound, dStageActor_c::create; uses D_8042B2B0, D_80301E98, D_8042B2B8,
 * DAUDIO_G_PSNDOBJMAP */
static void blk_217f0(GM_CTX) {
    I2_FN(0x800217F0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_1500);
    NV_R(30, R(3));
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = gm_u32(R(3) + 1680);
    if (CMPS(R(0), 2) == 0 || (R(0) = gm_u8(R(3) + 911), CMPS(R(0), 0) != 0)) {
        LFS(0, F_M2500_B2C4);
        STFS(sp + 36, 0);
    }
    R(4) = gm_u8(R(3) + 1677);
    R(0) = R(4) - 2;
    R(4) = R(0) & 0xFFu;
    R(0) = (int8_t)R(4);
    if (CMPS(R(0), 0) < 0) {
        R(4) = 1;
    }
    NV_R(31, rotl32(R(4), 2) & 0x3FCu);
    R(5) = D_8042B2B0;
    LFS(0, R(5) + R(31));
    LFS(1, R(3) + 176);
    R(5) = sp + 16;
    LFS(2, R(3) + 172);
    R(3) = D_80301E98;
    FS(1, F(1) + F(0));
    LFS(0, F_5500_B2C8);
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8002189Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = D_8042B2B8;
    LFS(1, sp + 32);
    LFS(0, R(3) + R(31));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    FS(0, F(1) + F(0));
    STFS(sp + 32, 0);
    BL(0x800218C0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 662;
    R(6) = 0;
    BL(0x800218D4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(7) = gm_u8(R(30) + 911);
    R(5) = sp + 28;
    R(3) = 497;
    R(4) = 0x10000000u;
    R(6) = 0;
    BL(0x800218ECu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80021910 (by use): calls mEf::createEffect, dStageActor_c::create; uses D_8042B2D0,
 * D_80301E98, D_8042B2D8 */
static void blk_21910(GM_CTX) {
    I2_FN(0x80021910u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_1500);
    NV_R(30, R(3));
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = gm_u32(R(3) + 1680);
    if (CMPS(R(0), 2) == 0 || (R(0) = gm_u8(R(3) + 911), CMPS(R(0), 0) != 0)) {
        LFS(0, F_M2500_B2C4);
        STFS(sp + 28, 0);
    }
    R(5) = gm_u8(R(3) + 1677);
    R(0) = R(5) - 2;
    R(5) = R(0) & 0xFFu;
    R(0) = (int8_t)R(5);
    if (CMPS(R(0), 0) < 0) {
        R(5) = 1;
    }
    if (CMPU(R(4), 3) == 0) {
        LFS(1, sp + 24);
        LFS(0, F_24);
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
    } else {
        NV_R(31, rotl32(R(5), 2) & 0x3FCu);
        R(5) = D_8042B2D0;
        LFS(0, R(5) + R(31));
        LFS(1, R(3) + 176);
        R(5) = sp + 8;
        LFS(2, R(3) + 172);
        R(3) = D_80301E98;
        FS(1, F(1) + F(0));
        LFS(0, F_5500_B2C8);
        STFS(sp + 8, 2);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x800219C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = D_8042B2D8;
        LFS(1, sp + 24);
        LFS(0, R(3) + R(31));
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
    }
    R(7) = gm_u8(R(30) + 911);
    R(5) = sp + 20;
    R(3) = 329;
    R(4) = 0;
    R(6) = 0;
    BL(0x80021A04u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80021A20 (by use): calls dStageActor_c::create */
static void blk_21a20(GM_CTX) {
    I2_FN(0x80021A20u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    cr_cmp_u(ctx, 0, R(5), 0x2u);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_16);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    if (CMPS(R(4), 0) == 0) {
        LFS(0, F_M32);
        STFS(sp + 16, 0);
    } else {
        LFS(1, sp + 16);
        LFS(0, F_32);
        FS(0, F(1) - F(0));
        STFS(sp + 16, 0);
    }
    R(0) = rotl32(R(5), 4) & 0xFF0u;
    R(4) = rotl32(R(4), 8) & 0xFF00u;
    R(7) = gm_u8(R(3) + 911);
    R(4) = R(4) | R(0);
    R(5) = sp + 8;
    R(3) = 567;
    R(6) = 0;
    BL(0x80021A9Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80021AB0 (by use): calls fn; uses D_802EE2C0 */
static void blk_21ab0(GM_CTX) {
    I2_FN(0x80021AB0u);
    R(0) = rotl32(R(4), 2) & 0x3FFFCu;
    R(3) = D_802EE2C0;
    NV_R(31, gm_u32(R(3) + R(0)));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x80021AE0u, hle_fn_8005FB70);
        if (CMPS(R(3), 0) != 0) {
            BL(0x80021AECu, hle_fn_80056E30);
            R(0) = gm_u32(R(3) + 588);
            if (CMPS(R(31), R(0)) == 0) {
                R(3) = 1;
                break;
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) {
                R(3) = 0;
                break;
            }
            GM_LOOP();
            continue;
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
}

/* 0x80021B30 (by use): calls fn; uses DSTAGEACTORMGR_C_INSTANCE */
static void blk_21b30(GM_CTX) {
    I2_FN(0x80021B30u);
    R(0) = ctx->lr;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(4) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    NV_R(31, gm_u16(R(4) + 3016));
    for (;;) {
        R(3) = R(29);
        R(4) = R(31) & 0xFFFFu;
        BL(0x80021B64u, hle_fn_80021AB0);
        if (CMPS(R(3), 0) == 0) {
            R(4) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
            R(3) = R(31);
            gm_set_u16(R(4) + 3016, R(31));
            R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
            R(4) = gm_u16(R(5) + 3016);
            R(0) = R(4) + 1;
            R(0) = R(0) & 0x3u;
            gm_set_u16(R(5) + 3016, R(0));
            break;
        }
        NV_R(30, R(30) + 1);
        R(0) = R(31) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(31, R(0) & 0x3u);
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x10000u;
            R(3) = R(3) - 1;
            break;
        }
        GM_LOOP();
    }
}

/* 0x80021BD0 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dStageActor_c::create; uses DAUDIO_G_PSNDOBJMAP */
static void blk_21bd0(GM_CTX) {
    I2_FN(0x80021BD0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x80021BF0u, hle_fn_80021B30);
    LFS(0, R(31) + 180);
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    LFS(1, R(31) + 176);
    R(3) = R(3) & 0xFFFFu;
    LFS(2, R(31) + 172);
    R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
    STFS(sp + 16, 2);
    NV_R(30, R(3) | R(0));
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_16);
        FS(0, F(1) + F(0));
        STFS(sp + 20, 0);
    }
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80021C38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 604;
    R(6) = 0;
    BL(0x80021C4Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(4) = R(30);
    R(5) = sp + 16;
    R(3) = 330;
    R(6) = 0;
    R(7) = 0;
    BL(0x80021C64u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80021C80 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dStageActor_c::create; uses D_802EE2E0, D_802EE2D0, DAUDIO_G_PSNDOBJMAP */
static void blk_21c80(GM_CTX) {
    I2_FN(0x80021C80u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(23, R(3));
    NV_R(24, R(4));
    BL(0x80021CA8u, hle_fn_80022390);
    NV_R(21, R(3) + 1);
    BL(0x80021CB0u, hle_fn_8005FB00);
    R(0) = R(21) - R(3);
    if (CMPS(R(0), 0) > 0) {
        BL(0x80021CBCu, hle_fn_8005FB00);
        NV_R(27, R(21) - R(3));
        LFS(31, F_16);
        NV_R(31, R(3));
        NV_R(29, D_802EE2E0);
        NV_R(30, D_802EE2D0);
        NV_R(28, rotl32(R(24), 4) & 0xFFFFFFF0u);
        NV_R(21, 0);
        NV_R(25, 0);
        for (;;) {
            if (CMPS(R(25), R(27)) >= 0) break;
            GM_LOOP();
            R(3) = R(23);
            BL(0x80021CF0u, hle_fn_80021B30);
            R(0) = R(3) & 0xFFFFu;
            NV_R(26, R(3));
            if (CMPU(R(0), 65535) == 0) {
                R(11) = sp + 96;
                return;
            }
            R(3) = gm_u32(R(29));
            R(0) = R(0) | R(28);
            R(4) = gm_u32(R(30));
            cr_cmp_u(ctx, 0, R(24), 0x2u);
            LFS(0, R(23) + 180);
            R(3) = rotl32(R(3), 28) & 0xF0000000u;
            R(0) = R(0) | 0x1000000u;
            LFS(1, R(23) + 176);
            LFS(2, R(23) + 172);
            R(4) = rotl32(R(4), 31) & 0x80000000u;
            R(0) = R(3) | R(0);
            STFS(sp + 36, 2);
            NV_R(21, R(4) | R(0));
            STFS(sp + 40, 1);
            STFS(sp + 44, 0);
            if (CR_BIT(ctx, 2)) {
                FS(0, F(1) + F(31));
                STFS(sp + 40, 0);
            }
            NV_R(22, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = sp + 36;
            BL(0x80021D58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(22);
            R(5) = sp + 16;
            R(4) = 604;
            R(6) = 0;
            BL(0x80021D6Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(4) = R(21);
            R(5) = sp + 36;
            R(3) = 330;
            R(6) = 0;
            R(7) = 0;
            BL(0x80021D84u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            NV_R(21, R(25));
            NV_R(29, R(29) + 4);
            NV_R(30, R(30) + 4);
            NV_R(25, R(25) + 1);
        }
        BL(0x80021DA0u, hle_fn_8005FB00);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            NV_R(25, 0);
            NV_R(21, R(21) + 1);
            if (CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(21), 2) & 0xFFFFFFFCu;
                LFS(31, F_16);
                R(4) = D_802EE2E0;
                R(3) = D_802EE2D0;
                NV_R(30, R(4) + R(0));
                NV_R(29, R(3) + R(0));
                for (;;) {
                    if (CMPS(R(25), R(31)) >= 0) {
                        R(11) = sp + 96;
                        return;
                    }
                    GM_LOOP();
                    R(0) = R(26) + 1;
                    R(3) = gm_u32(R(30));
                    NV_R(26, R(0) & 0x3u);
                    R(4) = gm_u32(R(29));
                    R(0) = R(26) | R(28);
                    LFS(0, R(23) + 180);
                    R(0) = R(0) | 0x1000000u;
                    LFS(1, R(23) + 176);
                    LFS(2, R(23) + 172);
                    cr_cmp_u(ctx, 0, R(24), 0x2u);
                    R(3) = rotl32(R(3), 28) & 0xF0000000u;
                    R(0) = R(0) | 0x2000u;
                    STFS(sp + 24, 2);
                    R(4) = rotl32(R(4), 31) & 0x80000000u;
                    R(0) = R(3) | R(0);
                    STFS(sp + 28, 1);
                    NV_R(21, R(4) | R(0));
                    STFS(sp + 32, 0);
                    if (CR_BIT(ctx, 2)) {
                        FS(0, F(1) + F(31));
                        STFS(sp + 28, 0);
                    }
                    NV_R(22, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = sp + 24;
                    BL(0x80021E40u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(22);
                    R(5) = sp + 8;
                    R(4) = 604;
                    R(6) = 0;
                    BL(0x80021E54u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(4) = R(21);
                    R(5) = sp + 24;
                    R(3) = 330;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x80021E6Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                    NV_R(30, R(30) + 4);
                    NV_R(29, R(29) + 4);
                    NV_R(25, R(25) + 1);
                }
            }
        }
    }
    R(11) = sp + 96;
}

/* 0x80021EA0 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dStageActor_c::create; uses DAUDIO_G_PSNDOBJMAP */
static void blk_21ea0(GM_CTX) {
    I2_FN(0x80021EA0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x80021EC0u, hle_fn_80021B30);
    LFS(0, R(31) + 180);
    R(0) = R(3) & 0xFFFFu;
    LFS(1, R(31) + 176);
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    LFS(2, R(31) + 172);
    R(3) = rotl32(R(30), 4) & 0xFFFFFFF0u;
    R(0) = R(0) | 0x2000u;
    STFS(sp + 16, 2);
    NV_R(30, R(3) | R(0));
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_16);
        FS(0, F(1) + F(0));
        STFS(sp + 20, 0);
    }
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80021F0Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 604;
    R(6) = 0;
    BL(0x80021F20u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(4) = R(30);
    R(5) = sp + 16;
    R(3) = 330;
    R(6) = 0;
    R(7) = 0;
    BL(0x80021F38u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80021F50 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dStageActor_c::create; uses D_802EE2E0, D_802EE2D0, DAUDIO_G_PSNDOBJMAP */
static void blk_21f50(GM_CTX) {
    I2_FN(0x80021F50u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = sp + 80;
    NV_R(29, R(3));
    NV_R(30, R(4));
    BL(0x80021F78u, hle_fn_80022390);
    NV_R(23, R(3) + 1);
    R(3) = R(29);
    BL(0x80021F84u, hle_fn_80021B30);
    cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
    NV_R(22, R(3));
    NV_R(31, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(31, F_16);
        NV_R(26, D_802EE2E0);
        NV_R(25, D_802EE2D0);
        NV_R(24, rotl32(R(30), 4) & 0xFFFFFFF0u);
        for (;;) {
            if (CMPS(R(31), R(23)) >= 0) {
                R(11) = sp + 80;
                return;
            }
            GM_LOOP();
            R(0) = R(22) + 1;
            R(3) = gm_u32(R(26));
            NV_R(22, R(0) & 0x3u);
            R(4) = gm_u32(R(25));
            R(0) = R(22) | R(24);
            LFS(0, R(29) + 180);
            R(0) = R(0) | 0x1000000u;
            LFS(1, R(29) + 176);
            LFS(2, R(29) + 172);
            cr_cmp_u(ctx, 0, R(30), 0x2u);
            R(3) = rotl32(R(3), 28) & 0xF0000000u;
            R(0) = R(0) | 0x2000u;
            STFS(sp + 16, 2);
            R(4) = rotl32(R(4), 31) & 0x80000000u;
            R(0) = R(3) | R(0);
            STFS(sp + 20, 1);
            NV_R(27, R(4) | R(0));
            STFS(sp + 24, 0);
            if (CR_BIT(ctx, 2)) {
                FS(0, F(1) + F(31));
                STFS(sp + 20, 0);
            }
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = sp + 16;
            BL(0x80022014u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 8;
            R(4) = 604;
            R(6) = 0;
            BL(0x80022028u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(4) = R(27);
            R(5) = sp + 16;
            R(3) = 330;
            R(6) = 0;
            R(7) = 0;
            BL(0x80022040u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            NV_R(26, R(26) + 4);
            NV_R(25, R(25) + 4);
            NV_R(31, R(31) + 1);
        }
    }
    R(11) = sp + 80;
}

/* 0x80022080 (by use): calls fn; uses D_802EE2F0 */
static void blk_22080(GM_CTX) {
    I2_FN(0x80022080u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(5) = 0;
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_16);
        R(5) = 1;
        FS(0, F(1) - F(0));
        STFS(sp + 12, 0);
    } else {
        LFS(0, F_16);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = D_802EE2F0;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = sp + 8;
    BL(0x800220E8u, hle_fn_8005F4D0);
}

/* 0x80022100 (by use): calls daPyMng_c::getPlayer; 1 virtual call */
static void blk_22100(GM_CTX) {
    I2_FN(0x80022100u);
    NV_R(31, R(4));
    R(0) = gm_u32(R(4));
    if (CMPS(R(0), 8) == 0) {
        R(3) = (int8_t)R(5);
        BL(0x80022128u, hle_getPlayer__9daPyMng_cFi);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 980);
        ctx->ctr = R(12);
        BCTRL(0x80022138u);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            R(0) = 7;
            gm_set_u32(R(31) + 0, R(0));
        }
    }
}

/* 0x80022170: daPlBase_c::isStar (the symbol map's) */
static void blk_isStar(GM_CTX) {
    R(3) = gm_u32(R(3) + 4208);
}

/* 0x80022180 (by use): calls daPyMng_c::getPlayer */
static void blk_22180(GM_CTX) {
    I2_FN(0x80022180u);
    R(0) = ctx->lr;
    R(3) = (int8_t)R(4);
    BL(0x80022194u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 4240);
        R(3) = (int8_t)R(0);
        R(0) = R(3) - 4;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 2) <= 0 || (R(0) = (R(3) - 1), R(0) = R(0) & 0xFFu, CMPU(R(0), 1) <= 0)) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800221E0 (by use): calls fn */
static void blk_221e0(GM_CTX) {
    I2_FN(0x800221E0u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(0) = 8;
    if ((CR_BIT(ctx, 2) || CMPU(R(4), 27) == 0) || CMPU(R(4), 7) == 0) {
        R(0) = R(28);
    }
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    gm_set_u32(R(3) + 1616, R(0));
    gm_set_u32(R(3) + 1620, R(0));
    gm_set_u32(R(3) + 1624, R(0));
    gm_set_u32(R(3) + 1628, R(0));
    if ((!CR_BIT(ctx, 2) && CMPU(R(4), 27) != 0) && CMPU(R(4), 7) != 0) {
        R(3) = R(27);
        NV_R(31, 0);
        BL(0x80022254u, hle_fn_80022390);
        NV_R(30, R(3) + 1);
        if (CMPS(R(30), 1) != 0) {
            NV_R(29, 0);
            for (;;) {
                if (CMPS(R(29), R(30)) >= 0) break;
                GM_LOOP();
                R(3) = R(27);
                R(4) = (int8_t)R(29);
                BL(0x8002227Cu, hle_fn_80022180);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(31, R(31) + 1);
                }
                NV_R(29, R(29) + 1);
            }
            if (CMPS(R(28), 0) == 0) {
                NV_R(28, 9);
            }
            cr_cmp_s(ctx, 1, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 6)) {
                R(6) = 0;
                if (CR_BIT(ctx, 5)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 8);
                    R(4) = R(31) - 8;
                    if (CR_BIT(ctx, 1)) {
                        R(5) = 0;
                        if (!CR_BIT(ctx, 4) && (R(3) = 0x80000000u, R(0) = (R(3) - 2), CMPS(R(31), R(0)) <= 0)) {
                            R(5) = 1;
                        }
                        if (CMPS(R(5), 0) != 0) {
                            R(0) = R(4) + 7;
                            R(3) = R(27);
                            R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                            ctx->ctr = R(0);
                            if (CMPS(R(4), 0) > 0) {
                                for (;;) {
                                    gm_set_u32(R(3) + 1616, R(28));
                                    R(6) = R(6) + 8;
                                    gm_set_u32(R(3) + 1620, R(28));
                                    gm_set_u32(R(3) + 1624, R(28));
                                    gm_set_u32(R(3) + 1628, R(28));
                                    gm_set_u32(R(3) + 1632, R(28));
                                    gm_set_u32(R(3) + 1636, R(28));
                                    gm_set_u32(R(3) + 1640, R(28));
                                    gm_set_u32(R(3) + 1644, R(28));
                                    R(3) = R(3) + 32;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) break;
                                    GM_LOOP();
                                }
                            }
                        }
                    }
                    R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                    R(0) = R(31) - R(6);
                    R(3) = R(27) + R(3);
                    ctx->ctr = R(0);
                    if (CMPS(R(6), R(31)) < 0) {
                        for (;;) {
                            gm_set_u32(R(3) + 1616, R(28));
                            R(3) = R(3) + 4;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(11) = sp + 32;
                                return;
                            }
                            GM_LOOP();
                        }
                    }
                }
            } else {
                gm_set_u32(R(27) + 1616, R(28));
            }
        } else {
            gm_set_u32(R(27) + 1616, R(28));
        }
    }
    R(11) = sp + 32;
}

/* 0x80022370 (by use): calls fn */
static void blk_22370(GM_CTX) {
    if (CMPS(R(4), 4) != 0) {
        R(3) = 0;
        return;
    }
    R(4) = (int8_t)R(5);
    hle_fn_80022180(GM_PASS);
}

/* 0x80022390 (by use): calls daPyMng_c::getNumInGame */
static void blk_22390(GM_CTX) {
    I2_FN(0x80022390u);
    R(0) = ctx->lr;
    BL(0x800223A0u, hle_getNumInGame__9daPyMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    }
    R(3) = R(3) - 1;
}

/* 0x800223C0 (by use): calls daPyMng_c::getNumInGame, fn; uses D_80429E18 */
static void blk_223c0(GM_CTX) {
    I2_FN(0x800223C0u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(D_80429E18));
        BL(0x80022404u, hle_getNumInGame__9daPyMng_cFv);
        NV_R(31, R(3));
        R(3) = R(30);
        BL(0x80022410u, fn_80088270);
        if (CMPS(R(3), R(31)) >= 0) {
            NV_R(29, 1);
        }
    } else {
        BL(0x800223ECu, hle_fn_80060AB0);
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(27);
            R(4) = 2;
            BL(0x80022474u, hle_fn_80021C80);
        } else {
            R(3) = R(27);
            R(4) = 2;
            BL(0x80022464u, hle_fn_80021BD0);
        }
        R(3) = 1;
    } else {
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(27);
            R(4) = 2;
            BL(0x80022448u, hle_fn_80021F50);
        } else {
            R(3) = R(27);
            R(4) = 2;
            BL(0x80022438u, hle_fn_80021EA0);
        }
        R(3) = 0;
    }
    R(11) = sp + 32;
}

/* 0x80022490 (by use): calls dAudio::getRemotePlayer, dAudio::cvtSndObjctPos,
 * SndObjctCmnMap::startSound, fn; uses DAUDIO_G_PSNDOBJMAP, DACTORMNG_C_M_INSTANCE */
static void blk_22490(GM_CTX) {
    I2_FN(0x80022490u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = sp + 80;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, R(6));
    NV_R(30, R(7));
    if (CR_BIT(ctx, 2) || CMPS(R(5), 4) == 0) {
        R(3) = (int8_t)R(6);
        if (CMPS(R(3), -1) != 0) {
            BL(0x800224D8u, getRemotePlayer__6dAudioFi_80069530);
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            NV_R(31, R(3));
            R(4) = R(28);
            R(3) = sp + 40;
            BL(0x800224ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(31);
            R(5) = sp + 40;
            R(4) = 567;
            BL(0x80022500u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    } else {
        if (CMPS(R(8), 0) == 0 || (R(3) = gm_u32(DACTORMNG_C_M_INSTANCE), BL(0x80022514u, fn_80066570), CMPS(R(3), 0) == 0)) {
            if (CMPS(R(29), 21) != 0) {
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(28);
                R(3) = sp + 8;
                BL(0x800225C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 599;
                R(6) = 0;
                BL(0x800225DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            } else {
                if (CMPS(R(30), 0) == 0) {
                    R(3) = R(27);
                    R(4) = (int8_t)R(31);
                    BL(0x80022588u, hle_fn_80022180);
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(28);
                        R(3) = sp + 8;
                        BL(0x800225C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(5) = sp + 8;
                        R(4) = 599;
                        R(6) = 0;
                        BL(0x800225DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    } else {
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(28);
                        R(3) = sp + 16;
                        BL(0x800225A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(5) = sp + 16;
                        R(4) = 602;
                        R(6) = 0;
                        BL(0x800225B4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    }
                } else {
                    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(28);
                    R(3) = sp + 24;
                    BL(0x80022564u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(30);
                    R(5) = sp + 24;
                    R(4) = 602;
                    R(6) = 0;
                    BL(0x80022578u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                }
            }
        } else {
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(28);
            R(3) = sp + 32;
            BL(0x8002252Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 32;
            R(4) = 600;
            R(6) = 0;
            BL(0x80022540u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(11) = sp + 80;
}

/* 0x80022600 (by use): calls fn; uses D_802EE308 */
static void blk_22600(GM_CTX) {
    I2_FN(0x80022600u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(R(4) + 16);
    if (CMPS(R(6), 4) != 0) {
        if (CMPS(R(6), 14) != 0) {
            R(5) = D_802EE308;
            R(0) = gm_u8(R(5) + R(6));
            if (CMPS(R(0), 0) != 0) {
                R(5) = 0;
                BL(0x800226ACu, hle_fn_80022810);
            }
        } else {
            R(5) = 0;
            BL(0x8002268Cu, hle_fn_80022810);
        }
    } else {
        R(0) = gm_u8(R(31) + 12);
        R(4) = R(6);
        R(5) = (int8_t)R(0);
        BL(0x80022638u, hle_fn_80022370);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x80022648u, hle_fn_80022390);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(31);
                R(6) = 0;
                BL(0x80022678u, hle_fn_80022B10);
            } else {
                R(3) = R(30);
                R(4) = R(31);
                R(5) = 0;
                BL(0x80022664u, hle_fn_80022810);
            }
        }
    }
}

/* 0x800226D0 (by use): calls fn; uses D_802EE308 */
static void blk_226d0(GM_CTX) {
    I2_FN(0x800226D0u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 16);
    if (CMPS(R(5), 4) != 0) {
        if (CMPS(R(5), 14) == 0) {
            R(5) = 1;
            BL(0x80022724u, hle_fn_80022810);
        }
        R(0) = gm_u32(R(31) + 16);
        R(3) = D_802EE308;
        R(0) = gm_u8(R(3) + R(0));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            R(4) = R(31);
            R(5) = 1;
            BL(0x8002274Cu, hle_fn_80022810);
        }
    } else {
        R(0) = gm_u8(R(31) + 12);
        R(4) = R(5);
        R(5) = (int8_t)R(0);
        BL(0x80022708u, hle_fn_80022370);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 16);
            R(3) = D_802EE308;
            R(0) = gm_u8(R(3) + R(0));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                R(4) = R(31);
                R(5) = 1;
                BL(0x8002274Cu, hle_fn_80022810);
            }
        }
    }
}

/* 0x80022770 (by use): uses D_802EE308 */
static void blk_22770(GM_CTX) {
    R(3) = D_802EE308;
    R(3) = gm_u8(R(3) + R(4));
}

/* 0x80022780 (by use): calls fn */
static void blk_22780(GM_CTX) {
    I2_FN(0x80022780u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = sp + 32;
    R(7) = gm_u32(R(4) + 16);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(7), 4);
    NV_R(30, R(6));
    NV_R(31, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 1);
    } else {
        R(0) = gm_u8(R(28) + 12);
        R(4) = R(7);
        R(5) = (int8_t)R(0);
        BL(0x800227C4u, hle_fn_80022370);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x800227F4u, hle_fn_80022B10);
    }
    R(11) = sp + 32;
}

/* 0x80022810 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dStageActor_c::create; uses D_802EE368, D_802EE320, DACTORMNG_C_M_INSTANCE, DAUDIO_G_PSNDOBJMAP */
static void blk_22810(GM_CTX) {
    I2_FN(0x80022810u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 1608);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    R(0) = gm_u8(R(4) + 20);
    NV_R(30, 0);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(4) + 16);
        R(3) = D_802EE368;
        NV_R(30, 4096);
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        NV_R(31, gm_u32(R(3) + R(0)));
    } else {
        R(5) = gm_u32(R(4) + 16);
        R(3) = D_802EE320;
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        NV_R(31, gm_u32(R(3) + R(0)));
    }
    if (CMPU(R(31), 15) == 0 || CMPU(R(31), 6) == 0) {
        R(11) = sp + 64;
        return;
    }
    if (CMPS(R(5), 14) == 0) {
        R(0) = gm_u8(R(4) + 12);
        R(0) = (int8_t)R(0);
        if (CMPS(R(0), -1) == 0) {
            R(11) = sp + 64;
            return;
        }
        R(3) = R(27);
        BL(0x800228B0u, hle_fn_80022390);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(29), 0) == 0) {
                R(11) = sp + 64;
                return;
            }
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = gm_u8(R(28) + 12);
                R(3) = R(27);
                R(4) = (int8_t)R(0);
                BL(0x800228D0u, hle_fn_80022180);
                if (CMPS(R(3), 0) == 0) {
                    R(11) = sp + 64;
                    return;
                }
                NV_R(31, 2);
            }
        }
    }
    cr_cmp_u(ctx, 0, R(31), 0xCu);
    R(4) = gm_u8(R(28) + 21);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = 0;
        BL(0x80022904u, hle_fn_800223C0);
        R(0) = 1;
        gm_set_u32(R(27) + 1608, R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(31), 13) == 0) {
        R(3) = R(27);
        BL(0x80022920u, hle_fn_800217F0);
        R(0) = 1;
        gm_set_u32(R(27) + 1608, R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(31), 5) == 0) {
        LFS(0, R(27) + 180);
        LFS(1, R(27) + 176);
        LFS(2, R(27) + 172);
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(0) = gm_u8(R(27) + 1677);
        if (CMPU(R(0), 2) != 0) {
            LFS(0, F_8);
            R(4) = sp + 28;
            R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
            R(5) = 5;
            FS(0, F(1) - F(0));
            R(6) = 0;
            STFS(sp + 32, 0);
            BL(0x800229C0u, fn_800667B0);
        } else {
            LFS(0, F_16);
            R(4) = sp + 28;
            R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
            R(5) = 5;
            FS(0, F(1) + F(0));
            R(6) = 0;
            STFS(sp + 32, 0);
            BL(0x80022978u, fn_80066740);
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(28);
            R(3) = sp + 8;
            BL(0x80022988u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 8;
            R(4) = 568;
            R(6) = 0;
            BL(0x8002299Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(0) = 1;
        gm_set_u32(R(27) + 1608, R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(31), 10) == 0) {
        R(5) = gm_u8(R(27) + 1677);
        R(3) = R(27);
        R(4) = 1;
        BL(0x800229E4u, hle_fn_80021A20);
        R(0) = 1;
        gm_set_u32(R(27) + 1608, R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(31), 2) == 0 || CMPU(R(31), 4) == 0) {
        R(4) = 0;
    }
    LFS(1, R(28) + 4);
    LFS(2, R(28) + 0);
    LFS(0, F_0_B294);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = gm_u32(R(27) + 1680);
    if (CMPS(R(0), 2) == 0 || (R(0) = gm_u8(R(27) + 911), CMPS(R(0), 0) != 0)) {
        LFS(0, F_M3580);
        STFS(sp + 24, 0);
    }
    NV_R(29, gm_u8(R(28) + 12));
    R(3) = (int8_t)R(29);
    if (CMPS(R(3), -1) == 0) {
        R(11) = sp + 64;
        return;
    }
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(31) | R(30);
        R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
        R(0) = R(0) | 0xA000000u;
        R(3) = R(3) | R(0);
    } else {
        R(5) = gm_u8(R(28) + 22);
        R(0) = R(31) | R(30);
        R(4) = gm_u8(R(27) + 1677);
        R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
        R(0) = R(0) | 0x80000u;
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        R(4) = rotl32(R(4), 18) & 0xFFFC0000u;
        R(0) = R(3) | R(0);
        R(3) = R(4) | R(0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(5), 20) & 0xFF00000u;
            R(3) = R(3) | R(0);
        }
    }
    R(7) = gm_u8(R(27) + 911);
    R(4) = R(3) | 0x800u;
    R(5) = sp + 16;
    R(3) = 60;
    R(6) = 0;
    BL(0x80022AB0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u8(R(28) + 22), CMPS(R(0), 0) != 0)) {
        R(0) = gm_u32(R(27));
        gm_set_u32(R(3) + 3024, R(0));
    }
    R(3) = R(27);
    R(5) = R(31);
    R(4) = sp + 16;
    R(6) = (int8_t)R(29);
    R(7) = 0;
    R(8) = 0;
    BL(0x80022AE8u, hle_fn_80022490);
    if (CMPU(R(31), 4) == 0) {
        R(11) = sp + 64;
        return;
    }
    R(0) = 1;
    gm_set_u32(R(27) + 1608, R(0));
    R(11) = sp + 64;
}

/* 0x80022B10 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; uses
 * D_802EE368, D_802EE320, DENEMYMNG_C_M_INSTANCE, DACTORMNG_C_M_INSTANCE, DAUDIO_G_PSNDOBJMAP */
static void blk_22b10(GM_CTX) {
    I2_FN(0x80022B10u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 1608);
    NV_R(29, R(3));
    NV_R(26, R(4));
    NV_R(30, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, R(6));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 20);
        NV_R(28, 0);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(4) + 16);
            R(5) = D_802EE368;
            NV_R(28, 4096);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = gm_u32(R(5) + R(0));
        } else {
            R(0) = gm_u32(R(4) + 16);
            R(5) = D_802EE320;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = gm_u32(R(5) + R(0));
        }
        if (CMPU(R(5), 15) != 0 && CMPU(R(5), 6) != 0) {
            if (CMPU(R(5), 12) != 0) {
                if (CMPU(R(5), 13) != 0) {
                    if (CMPU(R(5), 5) != 0) {
                        LFS(1, R(4) + 4);
                        LFS(2, R(4) + 0);
                        LFS(0, F_0_B294);
                        STFS(sp + 16, 2);
                        STFS(sp + 20, 1);
                        STFS(sp + 24, 0);
                        R(0) = gm_u32(R(3) + 1680);
                        if (CMPS(R(0), 2) == 0 || (R(0) = gm_u8(R(3) + 911), CMPS(R(0), 0) != 0)) {
                            LFS(0, F_M3580);
                            STFS(sp + 24, 0);
                        }
                        NV_R(27, gm_u8(R(4) + 12));
                        R(0) = (int8_t)R(27);
                        if (CMPS(R(0), -1) != 0) {
                            R(3) = R(29);
                            R(4) = R(5);
                            BL(0x80022CC4u, hle_fn_800221E0);
                            R(0) = gm_u8(R(29) + 1677);
                            if (CMPU(R(0), 2) != 0) {
                                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                                R(0) = 0xE000000u;
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = 0xC000000u;
                                }
                                LFS(1, sp + 20);
                                LFS(0, F_8);
                                FS(0, F(1) - F(0));
                                STFS(sp + 20, 0);
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                                R(0) = 0xD000000u;
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = 0xB000000u;
                                }
                                LFS(1, sp + 20);
                                LFS(0, F_16);
                                FS(0, F(1) + F(0));
                                STFS(sp + 20, 0);
                            }
                            NV_R(26, R(30) + 1);
                            R(3) = gm_u32(DENEMYMNG_C_M_INSTANCE);
                            R(10) = gm_u8(R(29) + 911);
                            R(7) = R(26);
                            R(8) = R(31);
                            R(4) = sp + 16;
                            R(5) = R(29) + 1616;
                            R(6) = R(0) | R(28);
                            R(9) = (int8_t)R(27);
                            BL(0x80022D3Cu, fn_800A77A0);
                            { uint32_t a_ = R(26); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                            if (CMPS(R(0), 0) == 0) {
                                R(5) = gm_u32(R(29) + 1616);
                                R(3) = R(29);
                                R(4) = sp + 16;
                                R(6) = (int8_t)R(27);
                                R(7) = 0;
                                R(8) = 1;
                                BL(0x80022D9Cu, hle_fn_80022490);
                            } else {
                                NV_R(30, R(29));
                                NV_R(28, 0);
                                for (;;) {
                                    if (CMPS(R(28), R(26)) >= 0) break;
                                    GM_LOOP();
                                    R(5) = gm_u32(R(30) + 1616);
                                    R(3) = R(29);
                                    R(4) = sp + 16;
                                    R(6) = (int8_t)R(27);
                                    R(7) = 1;
                                    R(8) = 1;
                                    BL(0x80022D6Cu, hle_fn_80022490);
                                    NV_R(30, R(30) + 4);
                                    NV_R(28, R(28) + 1);
                                }
                            }
                            R(0) = 1;
                            gm_set_u32(R(29) + 1608, R(0));
                        }
                    } else {
                        LFS(0, R(3) + 180);
                        LFS(1, R(3) + 176);
                        LFS(2, R(3) + 172);
                        STFS(sp + 28, 2);
                        STFS(sp + 32, 1);
                        STFS(sp + 36, 0);
                        R(0) = gm_u8(R(3) + 1677);
                        if (CMPU(R(0), 2) != 0) {
                            LFS(0, F_8);
                            R(4) = sp + 28;
                            R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
                            R(5) = 5;
                            FS(0, F(1) - F(0));
                            R(6) = 0;
                            STFS(sp + 32, 0);
                            BL(0x80022C64u, fn_800667B0);
                        } else {
                            LFS(0, F_16);
                            R(4) = sp + 28;
                            R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
                            R(5) = 5;
                            FS(0, F(1) + F(0));
                            R(6) = 0;
                            STFS(sp + 32, 0);
                            BL(0x80022C1Cu, fn_80066740);
                            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                            R(4) = R(26);
                            R(3) = sp + 8;
                            BL(0x80022C2Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                            R(3) = R(30);
                            R(5) = sp + 8;
                            R(4) = 568;
                            R(6) = 0;
                            BL(0x80022C40u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        }
                        R(0) = 1;
                        gm_set_u32(R(29) + 1608, R(0));
                    }
                } else {
                    R(3) = R(29);
                    BL(0x80022BC4u, hle_fn_800217F0);
                    R(0) = 1;
                    gm_set_u32(R(29) + 1608, R(0));
                }
            } else {
                R(3) = R(29);
                R(4) = 1;
                BL(0x80022BA8u, hle_fn_800223C0);
                R(0) = 1;
                gm_set_u32(R(29) + 1608, R(0));
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x80022DC0: daEnBlockMain_c::updateScale (the symbol map's) */
static void blk_updateScale(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 236);
        LFS(0, F_0_B294);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
        }
    } else {
        LFS(1, R(3) + 236);
        LFS(0, F_0_B294);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(3) + 220);
        R(0) = 0;
        LFS(1, R(3) + 1596);
        LFS(0, R(3) + 1592);
        FS(1, F(2) - F(1));
        gm_set_u8(R(3) + 1663, R(0));
        STFS(R(3) + 220, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(3) + 220, 0);
        }
    } else {
        LFS(2, R(3) + 220);
        LFS(1, R(3) + 1596);
        LFS(0, R(3) + 1600);
        FS(1, F(2) + F(1));
        STFS(R(3) + 220, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(3) + 220, 0);
        }
    }
    LFS(0, R(3) + 220);
    STFS(R(3) + 224, 0);
}

/* 0x80022E60: daEnBlockMain_c::upMove_Begin (the symbol map's) */
static void blk_upMove_Begin(GM_CTX) {
    LFS(1, F_2);
    LFS(0, F_0_281);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 1588, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80022E80: daEnBlockMain_c::calledWhenUpMoveBegins (the symbol map's) */
static void blk_calledWhenUpMoveBegins(GM_CTX) {
}

/* 0x80022E90: daEnBlockMain_c::upMove_End (the symbol map's) */
static void blk_upMove_End(GM_CTX) {
}

/* 0x80022EA0: daEnBlockMain_c::upMove_Execute (the symbol map's): calls
 * UpdateObjectPosBasedOnSpeedValues_real, fn; 2 virtual calls */
static void blk_upMove_Execute(GM_CTX) {
    I2_FN(0x80022EA0u);
    R(0) = ctx->lr;
    LFS(0, F_M2);
    NV_R(31, R(3));
    LFS(2, R(3) + 236);
    LFS(1, R(3) + 1588);
    FS(1, F(2) - F(1));
    STFS(R(3) + 236, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_2);
        STFS(R(3) + 236, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    BCTRL(0x80022EF4u);
    R(3) = R(31);
    BL(0x80022EFCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80022F04u, hle_fn_80021780);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    BCTRL(0x80022F18u);
}

/* 0x80022F30: daEnBlockMain_c::calledWhenUpMoveExecutes (the symbol map's) */
static void blk_calledWhenUpMoveExecutes(GM_CTX) {
}

/* 0x80022F40: daEnBlockMain_c::downMove_Begin (the symbol map's) */
static void blk_downMove_Begin(GM_CTX) {
    LFS(1, F_M2);
    LFS(0, F_0_281);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 1588, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80022F60: daEnBlockMain_c::calledWhenDownMoveBegins (the symbol map's) */
static void blk_calledWhenDownMoveBegins(GM_CTX) {
}

/* 0x80022F70: daEnBlockMain_c::downMove_End (the symbol map's) */
static void blk_downMove_End(GM_CTX) {
}

/* 0x80022F80: daEnBlockMain_c::downMove_Execute (the symbol map's): calls
 * UpdateObjectPosBasedOnSpeedValues_real, fn; 2 virtual calls */
static void blk_downMove_Execute(GM_CTX) {
    I2_FN(0x80022F80u);
    R(0) = ctx->lr;
    LFS(0, F_2);
    NV_R(31, R(3));
    LFS(2, R(3) + 236);
    LFS(1, R(3) + 1588);
    FS(1, F(2) + F(1));
    STFS(R(3) + 236, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 236, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = 1;
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    BCTRL(0x80022FD0u);
    R(3) = R(31);
    BL(0x80022FD8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80022FE0u, hle_fn_80021780);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    BCTRL(0x80022FF4u);
}

/* 0x80023010: daEnBlockMain_c::calledWhenDownMoveExecutes (the symbol map's) */
static void blk_calledWhenDownMoveExecutes(GM_CTX) {
}

/* 0x80023020: daEnBlockMain_c::downMoveEnd_Begin (the symbol map's) */
static void blk_downMoveEnd_Begin(GM_CTX) {
    R(0) = 6;
    gm_set_u32(R(3) + 1604, R(0));
}

/* 0x80023030: daEnBlockMain_c::downMoveEnd_End (the symbol map's) */
static void blk_downMoveEnd_End(GM_CTX) {
}

/* 0x80023040: daEnBlockMain_c::downMoveEnd_Execute (the symbol map's) */
static void blk_downMoveEnd_Execute(GM_CTX) {
    R(4) = gm_u32(R(3) + 1604);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1604, R(0));
    }
    R(0) = gm_u32(R(3) + 1604);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80023080: daEnBlockMain_c::calledWhenDownMoveEndExecutes (the symbol map's) */
static void blk_calledWhenDownMoveEndExecutes(GM_CTX) {
}

/* 0x80023090: daEnBlockMain_c::upMove_Diff_Begin (the symbol map's) */
static void blk_upMove_Diff_Begin(GM_CTX) {
    LFS(1, F_0_B294);
    LFS(0, F_2);
    STFS(R(3) + 1560, 1);
    STFS(R(3) + 1564, 1);
    STFS(R(3) + 1568, 1);
    STFS(R(3) + 236, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800230C0: daEnBlockMain_c::upMove_Diff_End (the symbol map's) */
static void blk_upMove_Diff_End(GM_CTX) {
}

/* 0x800230D0: daEnBlockMain_c::upMove_Diff_Execute (the symbol map's): calls fn; 2 virtual calls */
static void blk_upMove_Diff_Execute(GM_CTX) {
    I2_FN(0x800230D0u);
    R(0) = ctx->lr;
    LFS(1, F_0_281);
    LFS(0, F_M2);
    NV_R(31, R(3));
    LFS(2, R(3) + 236);
    FS(1, F(2) - F(1));
    STFS(R(3) + 236, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_2);
        STFS(R(3) + 236, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    BCTRL(0x80023124u);
    LFS(1, R(31) + 1560);
    R(3) = R(31);
    LFS(0, R(31) + 232);
    LFS(3, R(31) + 1564);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 236);
    LFS(1, R(31) + 1568);
    LFS(0, R(31) + 240);
    FS(2, F(3) + F(2));
    STFS(R(31) + 1560, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + 1564, 2);
    STFS(R(31) + 1568, 0);
    BL(0x8002315Cu, hle_fn_80021780);
    LFS(1, R(31) + 1564);
    LFS(0, F_0_B294);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 1564, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 652);
        ctx->ctr = R(12);
        BCTRL(0x80023188u);
    }
}

/* 0x800231A0: daEnBlockMain_c::calledWhenUpMoveDiffExecutes (the symbol map's) */
static void blk_calledWhenUpMoveDiffExecutes(GM_CTX) {
}

/* 0x800231B0: daEnBlockMain_c::downMove_Diff_Begin (the symbol map's) */
static void blk_downMove_Diff_Begin(GM_CTX) {
    LFS(1, F_0_B294);
    LFS(0, F_M2);
    STFS(R(3) + 1560, 1);
    STFS(R(3) + 1564, 1);
    STFS(R(3) + 1568, 1);
    STFS(R(3) + 236, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800231E0: daEnBlockMain_c::downMove_Diff_End (the symbol map's) */
static void blk_downMove_Diff_End(GM_CTX) {
}

/* 0x800231F0: daEnBlockMain_c::downMove_Diff_Execute (the symbol map's): calls fn; 2 virtual
 * calls */
static void blk_downMove_Diff_Execute(GM_CTX) {
    I2_FN(0x800231F0u);
    R(0) = ctx->lr;
    LFS(1, F_0_281);
    LFS(0, F_2);
    NV_R(31, R(3));
    LFS(2, R(3) + 236);
    FS(1, F(2) + F(1));
    STFS(R(3) + 236, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 236, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = 1;
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    BCTRL(0x80023240u);
    LFS(1, R(31) + 1560);
    R(3) = R(31);
    LFS(0, R(31) + 232);
    LFS(3, R(31) + 1564);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 236);
    LFS(1, R(31) + 1568);
    LFS(0, R(31) + 240);
    FS(2, F(3) + F(2));
    STFS(R(31) + 1560, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + 1564, 2);
    STFS(R(31) + 1568, 0);
    BL(0x80023278u, hle_fn_80021780);
    LFS(1, R(31) + 1564);
    LFS(0, F_0_B294);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 1564, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 664);
        ctx->ctr = R(12);
        BCTRL(0x800232A4u);
    }
}

/* 0x800232C0: daEnBlockMain_c::calledWhenDownMoveDiffExecutes (the symbol map's) */
static void blk_calledWhenDownMoveDiffExecutes(GM_CTX) {
}

/* 0x800232D0: daEnBlockMain_c::downMove_DiffEnd_Begin (the symbol map's) */
static void blk_downMove_DiffEnd_Begin(GM_CTX) {
    R(0) = 6;
    gm_set_u32(R(3) + 1604, R(0));
}

/* 0x800232E0: daEnBlockMain_c::downMove_DiffEnd_End (the symbol map's) */
static void blk_downMove_DiffEnd_End(GM_CTX) {
}

/* 0x800232F0: daEnBlockMain_c::downMove_DiffEnd_Execute (the symbol map's) */
static void blk_downMove_DiffEnd_Execute(GM_CTX) {
    R(4) = gm_u32(R(3) + 1604);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1604, R(0));
    }
    R(0) = gm_u32(R(3) + 1604);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80023330: daEnBlockMain_c::calledWhenDownMoveDiffEndExecutes (the symbol map's) */
static void blk_calledWhenDownMoveDiffEndExecutes(GM_CTX) {
}

/* 0x80023340: daEnBlockMain_c::__dt (the symbol map's): calls dBg_ctr_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv */
static void blk_dtor(GM_CTX) {
    I2_FN(0x80023340u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1332;
        BL(0x80023370u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8002337Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002338Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x800233B0: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls fn, dStateBase_c::__ct, __register_global_object; uses
 * D_80301E98, D_80352A28, D_80302358, FN_80023920 */
static void blk_sinit(GM_CTX) {
    I2_FN(0x800233B0u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, D_80301E98);
    R(5) = R(29) + 764;
    R(11) = gm_u32(R(29) + 764);
    R(4) = R(29) + 776;
    R(3) = R(29) + 788;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80352A28);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 984);
    R(8) = gm_u32(R(29) + 776);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 788);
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
    BL(0x80023430u, hle_fn_800208B0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80023440u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(11) = gm_u32(sp + 220);
    NV_R(30, D_80302358);
    R(10) = gm_u32(sp + 200);
    NV_R(31, HA16(FN_80023920));
    R(9) = gm_u32(sp + 204);
    R(4) = FN_80023920;
    R(8) = gm_u32(sp + 208);
    R(5) = R(28);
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
    BL(0x800234ACu, __register_global_object_802DC780);
    R(5) = R(29) + 800;
    R(4) = R(29) + 812;
    R(3) = R(29) + 824;
    R(11) = gm_u32(R(29) + 800);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1016);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 824);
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
    BL(0x80023508u, hle_fn_800208C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80023518u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 14624;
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
    BL(0x80023578u, __register_global_object_802DC780);
    R(5) = R(29) + 836;
    R(4) = R(29) + 848;
    R(3) = R(29) + 860;
    R(11) = gm_u32(R(29) + 836);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1052);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 848);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 860);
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
    BL(0x800235D4u, hle_fn_800208D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x800235E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 14624;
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
    BL(0x80023644u, __register_global_object_802DC780);
    R(5) = R(29) + 872;
    R(4) = R(29) + 884;
    R(3) = R(29) + 896;
    R(11) = gm_u32(R(29) + 872);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1092);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 884);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 896);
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
    BL(0x800236A0u, hle_fn_800208E0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x800236B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 14624;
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
    BL(0x80023710u, __register_global_object_802DC780);
    R(5) = R(29) + 908;
    R(4) = R(29) + 920;
    R(3) = R(29) + 932;
    R(11) = gm_u32(R(29) + 908);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1132);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 920);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 932);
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
    BL(0x8002376Cu, hle_fn_800208F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x8002377Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 14624;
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
    BL(0x800237DCu, __register_global_object_802DC780);
    R(5) = R(29) + 944;
    R(4) = R(29) + 956;
    R(3) = R(29) + 968;
    R(11) = gm_u32(R(29) + 944);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1172);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 956);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 968);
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
    BL(0x80023838u, hle_fn_80020900);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80023848u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 14624;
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
    BL(0x800238A8u, __register_global_object_802DC780);
    R(11) = sp + 256;
}

/* ==============================================================================================
 * E2 0x800238C0-0x800267F0: daEnBrosBase_c, the base of the Hammer / Fire / Boomerang / Ice Bros
 * (by use: the states and the throw), with the ice info (dIceInfo) and the m3d / mEf destructors
 * CodeWarrior emitted into the unit
 */
/* 0x80023C60 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23c60(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023C70 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23c70(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023C80 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23c80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023C90 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23c90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023CA0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23ca0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023CB0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void bros_23cb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80023CC0: create (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, dBc_c::set,
 * ActivePhysics_InitWithStruct, ActivePhysics_AddToList, setEntryByte34__Q23m3d11anmTexPat_cFUci,
 * bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setFrameForEntry__Q23m3d11anmTexPat_cFfi ...; 8 virtual
 * calls; uses D_802EE3B0, D_8042C1A4, D_80352BF4 */
static void bros_create(GM_CTX) {
    I2_FN(0x80023CC0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, D_802EE3B0);
    NV_R(29, R(3));
    BL(0x80023CE8u, hle_fn_80023F80);
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80023CF4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    NV_R(31, 2);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    gm_set_u8(R(29) + 840, R(3));
    R(5) = D_8042C1A4;
    R(4) = R(29) + 1820;
    R(0) = (int16_t)gm_u16(R(5) + R(0));
    gm_set_u8(R(29) + 1812, R(3));
    R(3) = R(29) + 1348;
    gm_set_u16(R(29) + 258, R(0));
    gm_set_u32(R(29) + 1276, R(31));
    BL(0x80023D24u, hle_fn_8016A000);
    LFS(0, F_1_B308);
    R(0) = 0;
    LFS(2, F_0_B300);
    R(4) = R(29);
    LFS(1, F_16_B304);
    R(3) = R(29) + 492;
    gm_set_u8(R(29) + 877, R(0));
    R(5) = R(30);
    R(7) = R(30) + 12;
    R(6) = 0;
    STFS(R(29) + 208, 2);
    STFS(R(29) + 212, 1);
    STFS(R(29) + 216, 2);
    STFS(R(29) + 220, 0);
    STFS(R(29) + 224, 0);
    STFS(R(29) + 228, 0);
    BL(0x80023D68u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(30) + 24;
    BL(0x80023D78u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x80023D80u, hle_ActivePhysics_AddToList);
    LFS(5, F_0_B300);
    R(3) = R(29) + 1472;
    LFS(4, F_14_B30C);
    R(4) = 1;
    LFS(3, F_16_B304);
    R(5) = 0;
    LFS(2, F_40);
    LFS(1, F_80);
    LFS(0, F_256_BB0C);
    STFS(R(29) + 800, 5);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 2);
    STFS(R(29) + 808, 1);
    STFS(R(29) + 812, 0);
    BL(0x80023DC0u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, F_0_B300);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    BL(0x80023DD0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    BCTRL(0x80023DE4u);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1472;
    LFD(1, D_I2F_S_B318);
    R(4) = 0;
    gm_set_u32(sp + 8, R(0));
    LFD(0, sp + 8);
    FS(1, F(0) - F(1));
    BL(0x80023E0Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_B300);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80023E1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    gm_set_u32(R(29) + 1296, R(31));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 792);
    ctx->ctr = R(12);
    BCTRL(0x80023E34u);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    BCTRL(0x80023E48u);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 784);
    ctx->ctr = R(12);
    BCTRL(0x80023E5Cu);
    LFS(0, F_16_B304);
    R(3) = R(29);
    STFS(R(29) + 1788, 0);
    STFS(R(29) + 1792, 0);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    BCTRL(0x80023E7Cu);
    LFS(2, R(29) + 172);
    R(3) = R(29);
    LFS(1, R(29) + 176);
    LFS(0, R(29) + 180);
    STFS(R(29) + 1800, 2);
    STFS(R(29) + 1804, 1);
    STFS(R(29) + 1808, 0);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 756);
    ctx->ctr = R(12);
    BCTRL(0x80023EA8u);
    R(0) = gm_u32(R(29) + 1760);
    R(3) = R(29);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    gm_set_u32(R(29) + 1760, R(0));
    R(4) = D_80352BF4;
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    BCTRL(0x80023ED0u);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 796);
    ctx->ctr = R(12);
    BCTRL(0x80023EE4u);
    R(3) = 1;
}

/* 0x80023F10 (by use) */
static void bros_23f10(GM_CTX) {
    R(3) = -1;
}

/* 0x80023F20 (by use) */
static void bros_23f20(GM_CTX) {
}

/* 0x80023F30 (by use) */
static void bros_23f30(GM_CTX) {
}

/* 0x80023F40 (by use) */
static void bros_23f40(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1764, R(0));
}

/* 0x80023F50 (by use) */
static void bros_23f50(GM_CTX) {
}

/* 0x80023F60 (by use) */
static void bros_23f60(GM_CTX) {
}

/* 0x80023F70 (by use) */
static void bros_23f70(GM_CTX) {
}

/* 0x80023F80 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub,
 * GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc,
 * setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi,
 * GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ...; uses MHEAP_GAMEHEAPS, DVDCLASS, D_803023C0,
 * D_80427818, D_80427820 */
static void bros_23f80(GM_CTX) {
    I2_FN(0x80023F80u);
    const gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80023FB4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = gm_u32(DVDCLASS);
    R(5) = D_803023C0;
    R(4) = D_80427818;
    R(3) = R(3) + 4;
    BL(0x80023FCCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = D_80427818;
    BL(0x80023FDCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 24;
    R(5) = R(30) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80024000u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80024008u, hle_sub_80064BD0);
    R(3) = R(30) + 1344;
    R(4) = D_80427820;
    BL(0x80024014u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1412;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x80024034u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1344;
    R(4) = D_80427818;
    BL(0x80024040u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(30) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80024068u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(30) + 1316;
    BL(0x80024070u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1472;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(30) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80024090u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
}

/* 0x800240B0: execute (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): calls
 * dStageActor_c::checkZoneBoundaries; 1 virtual call */
static void bros_execute(GM_CTX) {
    I2_FN(0x800240B0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    BCTRL(0x800240D8u);
    R(3) = R(31);
    R(4) = 0;
    BL(0x800240E4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80024120: draw (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): 1
 * virtual call */
static void bros_draw(GM_CTX) {
    I2_FN(0x80024120u);
    R(0) = ctx->lr;
    R(3) = R(3) + 1348;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x8002413Cu);
    R(3) = 1;
}

/* 0x80024150: doDelete (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference): 1
 * virtual call */
static void bros_doDelete(GM_CTX) {
    I2_FN(0x80024150u);
    R(0) = ctx->lr;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 800);
    ctx->ctr = R(12);
    BCTRL(0x8002416Cu);
    R(3) = 1;
}

/* 0x80024180 (by use) */
static void bros_24180(GM_CTX) {
}

/* 0x80024190 (by use): calls fn, PSMTXTrans, mMtx::applyRotationY, PSMTXConcat,
 * mMtx::applyRotationX, mMtx::applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf,
 * setScale__Q23m3d5mdl_cFP7Point3d ... */
static void bros_24190(GM_CTX) {
    I2_FN(0x80024190u);
    const gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x800241E4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x800241F8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8002420Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B300);
    R(3) = sp + 88;
    LFS(2, R(31) + 212);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80024220u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80024230u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80024244u, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(31) + 212);
    R(3) = sp + 40;
    LFS(1, F_0_B300);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002425Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8002426Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80024280u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8002428Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80024298u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x800242A4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x800242C0 (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void bros_242c0(GM_CTX) {
    I2_FN(0x800242C0u);
    R(0) = ctx->lr;
    R(5) = R(3) + 1516;
    R(4) = 6;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x800242E4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1564;
    R(4) = 4;
    BL(0x800242F4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1612;
    R(4) = 0;
    BL(0x80024304u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1660;
    R(4) = 14;
    BL(0x80024314u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1348;
    R(5) = R(31) + 1708;
    R(4) = 11;
    BL(0x80024324u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80024340: Normal_VsPlHitCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, usedForDeterminingStatePress_or_playerCollision, dEn_c::killByDieFall,
 * dEn_c::killWithSpecifiedState, dEn_c::playerCollision; uses D_8042C1B0, DEN_C_STATEID_DIEFUMI */
static void bros_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80024340u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = sp + 48;
    NV_R(31, gm_u32(R(5) + 4));
    NV_R(27, R(3));
    LFS(1, R(3) + 172);
    NV_R(28, R(4));
    LFS(0, R(3) + 208);
    NV_R(29, R(5));
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80024380u, hle_fn_80064A30);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80024398u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 3) == 0) {
                R(3) = R(27);
                R(4) = R(31);
                R(5) = 1;
                BL(0x8002441Cu, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
            }
        } else {
            R(0) = R(30) ^ 0x1u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, F_2_B324);
            R(3) = D_8042C1B0;
            LFS(2, F_0_5);
            LFS(1, R(3) + R(0));
            STFS(sp + 12, 0);
            R(3) = R(27);
            FS(0, F(2) * F(1));
            R(5) = sp + 8;
            R(6) = DEN_C_STATEID_DIEFUMI;
            R(7) = 1;
            STFS(sp + 8, 0);
            R(4) = gm_u32(R(29) + 4);
            BL(0x80024400u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        }
    } else {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x800243B0u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
    R(11) = sp + 48;
}

/* 0x80024440: Normal_VsYoshiHitCheck (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls usedForDeterminingStatePress_or_playerCollision, fn, dEn_c::yoshiCollision */
static void bros_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80024440u);
    R(0) = ctx->lr;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80024474u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = R(28);
            R(4) = R(31);
            BL(0x800244A4u, fn_800A0FB0);
        }
    } else {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x8002448Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x800244D0: hitCallback_Ice (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference):
 * 2 virtual calls; uses D_80358004 */
static void bros_hitCallback_Ice(GM_CTX) {
    I2_FN(0x800244D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(5) + 4);
        LFS(0, F_0_B300);
        LFS(1, R(4) + 232);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, R(0));
        }
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        BCTRL(0x80024530u);
        R(0) = gm_u8(R(3));
        R(3) = R(31);
        R(0) = (int8_t)R(0);
        gm_set_u32(R(31) + 1204, R(0));
        R(4) = D_80358004;
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        BCTRL(0x80024558u);
    }
    R(3) = 1;
}

/* 0x80024570: setIceAnm (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn; uses D_80427820 */
static void bros_setIceAnm(GM_CTX) {
    LFS(1, F_0_B300);
    R(4) = D_80427820;
    R(5) = 0;
    hle_fn_80024E80(GM_PASS);
}

/* 0x80024580: returnState_Ice (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference):
 * uses D_80352BB4 */
static void bros_returnState_Ice(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80352BB4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800245A0: hitCallback_Spin (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, dEnCombo_c::calcPlFumiCnt, dEnCombo_c::getComboScore; 3 virtual calls;
 * uses D_802EE3F0, D_8042C1B0 */
static void bros_hitCallback_Spin(GM_CTX) {
    I2_FN(0x800245A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x800245DCu, hle_fn_80064A30);
    R(12) = gm_u32(R(31) + 96);
    NV_R(29, R(3) & 0xFFu);
    R(3) = R(31);
    R(4) = R(30) + 172;
    R(12) = gm_u32(R(12) + 524);
    ctx->ctr = R(12);
    BCTRL(0x800245F8u);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 344);
    ctx->ctr = R(12);
    BCTRL(0x8002460Cu);
    R(5) = D_802EE3F0;
    R(12) = gm_u32(R(5));
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(11) = gm_u32(R(5) + 4);
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(3) = R(30);
    R(9) = gm_u32(R(5) + 12);
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    gm_set_u32(sp + 8, R(12));
    LFS(3, R(4) + R(0));
    gm_set_u32(sp + 12, R(11));
    LFS(2, F_3_9);
    gm_set_u32(sp + 16, R(10));
    LFS(1, F_M4);
    gm_set_u32(sp + 20, R(9));
    LFS(0, F_M0_24374999);
    gm_set_u32(sp + 24, R(8));
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(5));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80024684u, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
    R(4) = R(3);
    R(3) = R(31) + 1296;
    BL(0x80024690u, getComboScore__10dEnCombo_cFi_8009F710);
    R(12) = gm_u32(R(30) + 96);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u8(sp + 36, R(29));
    ctx->ctr = R(12);
    BCTRL(0x800246ACu);
    R(8) = gm_u8(R(3));
    R(7) = 1;
    LFS(2, sp + 12);
    R(0) = R(29) & 0xFFu;
    LFS(3, sp + 8);
    R(3) = 1;
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(6) = gm_u32(sp + 24);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    gm_set_u8(R(31) + 1074, R(7));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(6));
    gm_set_u32(R(31) + 1064, R(5));
    gm_set_u32(R(31) + 1068, R(4));
    gm_set_u8(R(31) + 1072, R(0));
    gm_set_u8(R(31) + 1073, R(8));
    gm_set_u8(sp + 37, R(8));
}

/* 0x80024720: hitCallback_HipAttk (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, dEf::createEffect_change, dEnCombo_c::calcPlFumiCnt,
 * dEnCombo_c::getComboScore; 2 virtual calls; uses D_803023D0, D_802EE410, D_8042C1B0 */
static void bros_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80024720u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x8002475Cu, hle_fn_80064A30);
    LFS(1, R(30) + 176);
    LFS(2, R(30) + 172);
    NV_R(29, R(3) & 0xFFu);
    LFS(0, F_5500_B328);
    R(3) = D_803023D0;
    STFS(sp + 8, 2);
    R(5) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 12, 1);
    R(7) = 0;
    STFS(sp + 16, 0);
    BL(0x80024794u, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 344);
    ctx->ctr = R(12);
    BCTRL(0x800247A8u);
    R(5) = D_802EE410;
    R(12) = gm_u32(R(5));
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(11) = gm_u32(R(5) + 4);
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(3) = R(30);
    R(9) = gm_u32(R(5) + 12);
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    gm_set_u32(sp + 24, R(12));
    LFS(3, R(4) + R(0));
    gm_set_u32(sp + 28, R(11));
    LFS(2, F_3_9);
    gm_set_u32(sp + 32, R(10));
    LFS(1, F_M4);
    gm_set_u32(sp + 36, R(9));
    LFS(0, F_M0_24374999);
    gm_set_u32(sp + 40, R(8));
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(5));
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x80024820u, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
    R(4) = R(3);
    R(3) = R(31) + 1296;
    BL(0x8002482Cu, getComboScore__10dEnCombo_cFi_8009F710);
    R(12) = gm_u32(R(30) + 96);
    gm_set_u32(sp + 44, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u8(sp + 52, R(29));
    ctx->ctr = R(12);
    BCTRL(0x80024848u);
    R(8) = gm_u8(R(3));
    R(7) = 1;
    LFS(2, sp + 28);
    R(0) = R(29) & 0xFFu;
    LFS(3, sp + 24);
    R(3) = 1;
    LFS(1, sp + 32);
    LFS(0, sp + 36);
    R(6) = gm_u32(sp + 40);
    R(5) = gm_u32(sp + 44);
    R(4) = gm_u32(sp + 48);
    gm_set_u8(R(31) + 1074, R(7));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(6));
    gm_set_u32(R(31) + 1064, R(5));
    gm_set_u32(R(31) + 1068, R(4));
    gm_set_u8(R(31) + 1072, R(0));
    gm_set_u8(R(31) + 1073, R(8));
    gm_set_u8(sp + 53, R(8));
}

/* 0x800248C0: hitCallback_YoshiBullet (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, Actor_GetVec3WithValuesAdded, dEnCombo_c::getDamageScore; 2 virtual
 * calls; uses DACTORMNG_C_M_INSTANCE, D_802EE430, D_8042C1B0 */
static void bros_hitCallback_YoshiBullet(GM_CTX) {
    I2_FN(0x800248C0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(28, R(4));
    NV_R(30, gm_u32(R(5) + 4));
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80024904u, hle_fn_80064A30);
    NV_R(29, R(3) & 0xFFu);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80024914u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    R(4) = sp + 8;
    R(6) = gm_u8(R(31) + 911);
    R(5) = 5;
    BL(0x80024928u, fn_80066740);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    BCTRL(0x8002493Cu);
    R(12) = gm_u32(R(31) + 96);
    NV_R(30, gm_u8(R(3)));
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    BCTRL(0x80024954u);
    LFS(1, R(28) + 148);
    R(3) = R(31);
    LFS(2, R(28) + 144);
    R(4) = sp + 20;
    LFS(0, F_5500_B328);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x80024978u, hle_fn_800954D0);
    R(5) = D_802EE430;
    R(12) = gm_u32(R(5));
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(11) = gm_u32(R(5) + 4);
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(3) = R(31) + 1296;
    R(9) = gm_u32(R(5) + 12);
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    gm_set_u32(sp + 32, R(12));
    LFS(3, R(4) + R(0));
    gm_set_u32(sp + 36, R(11));
    LFS(2, F_3_9);
    gm_set_u32(sp + 40, R(10));
    LFS(1, F_M4);
    gm_set_u32(sp + 44, R(9));
    LFS(0, F_M0_24374999);
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(5));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    BL(0x800249F0u, hle_getDamageScore__10dEnCombo_cCFv);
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

/* 0x80024A70: setDamage (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference): calls
 * fn; 1 virtual call; uses D_8042C1A4 */
static void bros_setDamage(GM_CTX) {
    I2_FN(0x80024A70u);
    R(0) = ctx->lr;
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    BCTRL(0x80024AA8u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(3, R(30) + 172);
        LFS(2, R(30) + 208);
        LFS(1, R(31) + 172);
        LFS(0, R(31) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80024ACCu, hle_fn_80064A30);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(4) = D_8042C1A4;
        gm_set_u8(R(30) + 840, R(3));
        R(0) = (int16_t)gm_u16(R(4) + R(0));
        R(3) = 1;
        gm_set_u16(R(30) + 258, R(0));
    }
}

/* 0x80024B10: createIceActor (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference):
 * calls dIceMng_c::createIce, __destroy_arr; uses FN_DICEINFO_DT */
static void bros_createIceActor(GM_CTX) {
    I2_FN(0x80024B10u);
    const gptr sp = gm_frame_sp;
    LFS(3, F_1_3);
    R(6) = 0;
    R(0) = 1;
    LFS(2, F_2_B324);
    R(4) = sp + 32;
    R(5) = 1;
    LFS(4, R(3) + 172);
    LFS(1, R(3) + 180);
    LFS(0, R(3) + 176);
    R(3) = R(3) + 1156;
    FS(6, F(2) + F(1));
    LFS(1, F_1_13);
    FS(5, F(0) - F(2));
    gm_set_u32(sp + 36, R(6));
    LFS(2, F_1_1);
    gm_set_u32(sp + 40, R(6));
    LFS(0, F_0_B300);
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
    BL(0x80024BECu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = FN_DICEINFO_DT;
    R(6) = 1;
    BL(0x80024C08u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80024C60 (by use): calls abs; uses D_8042B338, D_8042C1A4 */
static void bros_24c60(GM_CTX) {
    I2_FN(0x80024C60u);
    R(5) = D_8042B338;
    R(4) = D_8042C1A4;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(7) = (int16_t)gm_u16(R(3) + 258);
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)gm_u16(R(5) + R(6));
    NV_R(30, (int16_t)gm_u16(R(4) + R(6)));
    R(0) = R(7) + R(0);
    gm_set_u16(R(3) + 258, R(0));
    R(3) = R(30);
    BL(0x80024CACu, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)gm_u16(R(29) + 258);
    BL(0x80024CB8u, abs_802DE514);
    if (CMPS(R(3), R(31)) < 0) {
        R(3) = 0;
    } else {
        gm_set_u16(R(29) + 258, R(30));
        R(3) = 1;
    }
}

/* 0x80024CF0 (by use) */
static void bros_24cf0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(3) + 232);
        LFS(0, F_0_B300);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 1800);
            LFS(0, R(3) + 1788);
            LFS(2, R(3) + 172);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(4) = 1;
            }
        } else {
            LFS(1, R(3) + 1800);
            LFS(0, R(3) + 1792);
            LFS(2, R(3) + 172);
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(4) = 1;
            }
        }
    } else {
        LFS(1, R(3) + 232);
        LFS(0, F_0_B300);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 1800);
            LFS(0, R(3) + 1792);
            LFS(2, R(3) + 172);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(4) = 1;
            }
        } else {
            LFS(1, R(3) + 1800);
            LFS(0, R(3) + 1788);
            LFS(2, R(3) + 172);
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(4) = 1;
            }
        }
    }
    if (CMPS(R(4), 0) == 0) return;
    R(0) = gm_u8(R(3) + 1812);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 1812, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80024DE0 (by use): calls dBc_c::getFootAttr, mEf::createEffect; uses D_803023F4, D_803023E0 */
static void bros_24de0(GM_CTX) {
    I2_FN(0x80024DE0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_1_3);
    LFS(1, F_5500_B328);
    LFS(3, R(3) + 176);
    LFS(2, R(3) + 172);
    R(3) = R(3) + 492;
    STFS(sp + 20, 2);
    STFS(sp + 24, 3);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80024E1Cu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 12) != 0) {
        R(5) = sp + 20;
        R(3) = D_803023F4;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80024E64u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(5) = sp + 20;
        R(3) = D_803023E0;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80024E44u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80024E80 (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc,
 * bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb,
 * bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void bros_24e80(GM_CTX) {
    I2_FN(0x80024E80u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80024EB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80024EC8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80024ED8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B308);
    R(3) = R(30) + 1412;
    BL(0x80024EE4u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80024F10 (by use): calls fn; uses D_80427820, D_80302408 */
static void bros_24f10(GM_CTX) {
    R(0) = gm_u32(R(3) + 1768);
    if (CMPS(R(0), 0) == 0) {
        R(4) = D_80427820;
        R(5) = 0;
        hle_fn_80024E80(GM_PASS);
        return;
    }
    R(5) = 0;
    R(4) = D_80302408;
    hle_fn_80024E80(GM_PASS);
}

/* 0x80024F40 (by use): calls fn */
static void bros_24f40(GM_CTX) {
    LFS(1, F_6);
    hle_fn_80024F10(GM_PASS);
}

/* 0x80024F50 (by use): calls fn; uses D_80427828 */
static void bros_24f50(GM_CTX) {
    LFS(1, F_4_B340);
    R(4) = D_80427828;
    R(5) = 1;
    hle_fn_80024E80(GM_PASS);
}

/* 0x80024F60 (by use): calls fn; 2 virtual calls */
static void bros_24f60(GM_CTX) {
    I2_FN(0x80024F60u);
    R(4) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u8(R(3) + 1812));
    R(0) = gm_u8(R(3) + 840);
    gm_set_u32(R(3) + 1780, R(4));
    if (CMPU(R(31), R(0)) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1768, R(0));
    } else {
        gm_set_u32(R(3) + 1768, R(4));
    }
    R(0) = 0;
    gm_set_u32(R(3) + 1772, R(0));
    LFS(1, F_0_B300);
    R(3) = R(30);
    BL(0x80024FB4u, hle_fn_80024F10);
    R(0) = gm_u32(R(30) + 1768);
    if (CMPS(R(31), R(0)) != 0) {
        R(3) = R(30);
        BL(0x80024FC8u, hle_fn_80024F40);
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    BCTRL(0x80024FDCu);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    BCTRL(0x80024FF0u);
}

/* 0x80025010 (by use) */
static void bros_25010(GM_CTX) {
}

/* 0x80025020 (by use) */
static void bros_25020(GM_CTX) {
}

/* 0x80025030 (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn,
 * HandleYSpeed, doSpriteMovement, dBc_c::checkFootEnm, dBc_c::checkWall; 6 virtual calls */
static void bros_25030(GM_CTX) {
    I2_FN(0x80025030u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x8002505Cu);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80025068u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, R(3));
    R(3) = R(30);
    BL(0x80025074u, hle_fn_80024C60);
    R(12) = gm_u32(R(30) + 96);
    NV_R(31, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    BCTRL(0x8002508Cu);
    R(3) = gm_u8(R(30) + 1812);
    R(0) = gm_u8(R(30) + 840);
    R(4) = gm_u32(R(30) + 1768);
    if (CMPU(R(3), R(0)) != 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 1768, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(30) + 1768, R(0));
    }
    R(0) = gm_u32(R(30) + 1768);
    if (CMPS(R(4), R(0)) != 0) {
        LFS(1, F_0_B300);
        LFS(0, R(30) + 232);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x800250D8u, hle_fn_80024F40);
        }
    }
    R(3) = R(30);
    BL(0x800250E0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x800250E8u, hle_doSpriteMovement);
    R(3) = gm_u32(R(30) + 1772);
    if (CMPS(R(3), 0) > 0) {
        LFS(0, R(30) + 184);
        R(0) = R(3) - 1;
        STFS(R(30) + 172, 0);
        gm_set_u32(R(30) + 1772, R(0));
    }
    R(3) = R(30) + 492;
    BL(0x8002510Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 1760);
        LFS(0, R(30) + 184);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
        STFS(R(30) + 172, 0);
        if (CR_BIT(ctx, 0)) {
            R(0) = 16;
            gm_set_u32(R(30) + 1760, R(0));
        }
    } else {
        LFS(0, F_0_B300);
        STFS(R(30) + 236, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80025148u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_0_B300);
        STFS(R(30) + 232, 0);
    }
    R(3) = gm_u32(R(30) + 1760);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1760, R(0));
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 772);
            ctx->ctr = R(12);
            BCTRL(0x800251B0u);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 1756);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(30) + 1756, R(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, F_0_B300);
                    R(3) = R(30);
                    STFS(R(30) + 232, 0);
                    R(12) = gm_u32(R(30) + 96);
                    R(12) = gm_u32(R(12) + 776);
                    ctx->ctr = R(12);
                    BCTRL(0x800251E4u);
                }
            }
        }
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 756);
        ctx->ctr = R(12);
        BCTRL(0x8002517Cu);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 764);
        ctx->ctr = R(12);
        BCTRL(0x80025190u);
    }
}

/* 0x80025200 (by use): 2 virtual calls; uses D_80352CF4 */
static void bros_25200(GM_CTX) {
    I2_FN(0x80025200u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    BCTRL(0x80025224u);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80352CF4;
    ctx->ctr = R(12);
    BCTRL(0x80025240u);
}

/* 0x80025260 (by use) */
static void bros_25260(GM_CTX) {
}

/* 0x80025270 (by use) */
static void bros_25270(GM_CTX) {
    R(3) = 1;
}

/* 0x80025280 (by use): uses D_80352BF4 */
static void bros_25280(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1776, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80352BF4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800252A0 (by use): 1 virtual call */
static void bros_252a0(GM_CTX) {
    I2_FN(0x800252A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 780);
    ctx->ctr = R(12);
    BCTRL(0x800252C4u);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x800252E0 (by use) */
static void bros_252e0(GM_CTX) {
}

/* 0x800252F0 (by use): calls HandleYSpeed, doSpriteMovement, dBc_c::checkFootEnm,
 * dBc_c::checkWall, getCurrentFrame__Q23m3d6banm_cFv, querySomething__Q23m3d6fanm_cFv,
 * isAnimationDone__Q23m3d6fanm_cFv, fn; 9 virtual calls; uses D_80352BB4 */
static void bros_252f0(GM_CTX) {
    I2_FN(0x800252F0u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x80025324u);
    R(3) = R(30);
    BL(0x8002532Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80025334u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    NV_R(31, 0);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    BCTRL(0x8002534Cu);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30) + 492;
        BL(0x8002535Cu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            NV_R(31, 1);
            STFS(R(30) + 232, 0);
            STFS(R(30) + 236, 0);
            STFS(R(30) + 240, 0);
        }
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x80025384u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            STFS(R(30) + 232, 0);
        }
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 712);
        ctx->ctr = R(12);
        BCTRL(0x800253C0u);
        ctx->f[31].u = ctx->f[1].u;
        R(3) = R(30) + 1412;
        BL(0x800253CCu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        cr_fcmp(ctx, 0, F(1), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 748);
            ctx->ctr = R(12);
            BCTRL(0x800253ECu);
            R(0) = 2;
            gm_set_u32(R(30) + 864, R(0));
        }
    } else {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 716);
            ctx->ctr = R(12);
            BCTRL(0x8002540Cu);
            ctx->f[31].u = ctx->f[1].u;
            R(3) = R(30) + 1412;
            BL(0x80025418u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30) + 1412;
                BL(0x80025440u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                cr_fcmp(ctx, 0, F(1), F(31));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(30) + 1412;
                    BL(0x80025470u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(30) + 1776);
                        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                        CR0(ctx, R(0));
                        gm_set_u32(R(30) + 1776, R(0));
                        if (!CR_BIT(ctx, 1)) {
                            if (CMPS(R(31), 0) != 0) {
                                R(12) = gm_u32(R(30) + 96);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 212);
                                R(4) = D_80352BB4;
                                ctx->ctr = R(12);
                                BCTRL(0x800254C4u);
                            }
                        } else {
                            R(12) = gm_u32(R(30) + 96);
                            R(3) = R(30);
                            R(12) = gm_u32(R(12) + 652);
                            ctx->ctr = R(12);
                            BCTRL(0x8002549Cu);
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x80025450u, hle_fn_80024190);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 744);
                    ctx->ctr = R(12);
                    BCTRL(0x80025464u);
                }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 752);
                ctx->ctr = R(12);
                BCTRL(0x80025434u);
            }
        }
    }
}

/* 0x800254F0 (by use) */
static void bros_254f0(GM_CTX) {
    R(3) = 0;
}

/* 0x80025500 (by use) */
static void bros_25500(GM_CTX) {
    LFS(1, F_0_B300);
}

/* 0x80025510 (by use) */
static void bros_25510(GM_CTX) {
}

/* 0x80025520 (by use) */
static void bros_25520(GM_CTX) {
    LFS(1, F_0_B300);
}

/* 0x80025530 (by use) */
static void bros_25530(GM_CTX) {
}

/* 0x80025540 (by use) */
static void bros_25540(GM_CTX) {
}

/* 0x80025550 (by use): calls fn; uses D_80427830 */
static void bros_25550(GM_CTX) {
    I2_FN(0x80025550u);
    R(0) = ctx->lr;
    LFS(1, F_4_B340);
    R(4) = D_80427830;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80025574u, hle_fn_80024E80);
    LFS(0, F_0_B300);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
}

/* 0x800255A0 (by use) */
static void bros_255a0(GM_CTX) {
}

/* 0x800255B0 (by use): calls HandleYSpeed, doSpriteMovement, dBc_c::checkFootEnm,
 * dBc_c::checkWall, isAnimationDone__Q23m3d6fanm_cFv, getCurrentFrame__Q23m3d6banm_cFv; 4 virtual
 * calls; uses D_80352C74 */
static void bros_255b0(GM_CTX) {
    I2_FN(0x800255B0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x800255D8u);
    R(3) = R(31);
    BL(0x800255E0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x800255E8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    BCTRL(0x800255FCu);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 492;
        BL(0x8002560Cu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            STFS(R(31) + 236, 0);
        }
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80025628u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(31) + 184);
            LFS(1, R(31) + 188);
            LFS(0, R(31) + 192);
            STFS(R(31) + 172, 2);
            STFS(R(31) + 176, 1);
            STFS(R(31) + 180, 0);
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80025650u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 1412;
        BL(0x80025680u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        LFS(0, F_7_B344);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 760);
            ctx->ctr = R(12);
            BCTRL(0x800256A0u);
        }
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80352C74;
        ctx->ctr = R(12);
        BCTRL(0x80025674u);
    }
}

/* 0x800256C0 (by use): calls fn; uses D_80427838 */
static void bros_256c0(GM_CTX) {
    LFS(1, F_0_B300);
    R(4) = D_80427838;
    R(5) = 1;
    hle_fn_80024E80(GM_PASS);
}

/* 0x800256D0 (by use) */
static void bros_256d0(GM_CTX) {
}

/* 0x800256E0 (by use): calls HandleYSpeed, doSpriteMovement, dBc_c::checkWall,
 * dBc_c::checkFootEnm, fn; 3 virtual calls; uses D_80352CB4 */
static void bros_256e0(GM_CTX) {
    I2_FN(0x800256E0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x80025708u);
    R(3) = R(31);
    BL(0x80025710u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80025718u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    BCTRL(0x8002572Cu);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80025740u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            STFS(R(31) + 232, 0);
        }
        R(3) = R(31) + 492;
        BL(0x80025758u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80025768u, hle_fn_80024DE0);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80352CB4;
            ctx->ctr = R(12);
            BCTRL(0x80025784u);
        }
    }
}

/* 0x800257A0 (by use): 1 virtual call */
static void bros_257a0(GM_CTX) {
    I2_FN(0x800257A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 780);
    ctx->ctr = R(12);
    BCTRL(0x800257C4u);
    R(3) = 0;
    R(0) = 1;
    gm_set_u16(R(31) + 1796, R(3));
    gm_set_u16(R(31) + 1798, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x800257F0 (by use) */
static void bros_257f0(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 1796, R(0));
    gm_set_u16(R(3) + 1798, R(0));
}

/* 0x80025800 (by use): calls getCurrentFrame__Q23m3d6banm_cFv, HandleYSpeed, doSpriteMovement,
 * dBc_c::checkFootEnm, dBc_c::checkWall, querySomething__Q23m3d6fanm_cFv,
 * isAnimationDone__Q23m3d6fanm_cFv, fn; 9 virtual calls; uses D_80352BB4 */
static void bros_25800(GM_CTX) {
    I2_FN(0x80025800u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80025828u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTRL(0x8002583Cu);
    R(3) = R(30);
    BL(0x80025844u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8002584Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    NV_R(31, 0);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    BCTRL(0x80025864u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30) + 492;
        BL(0x80025874u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            NV_R(31, 1);
            STFS(R(30) + 232, 0);
            STFS(R(30) + 236, 0);
            STFS(R(30) + 240, 0);
        }
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x8002589Cu, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B300);
            STFS(R(30) + 232, 0);
        }
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 712);
        ctx->ctr = R(12);
        BCTRL(0x800258D8u);
        ctx->f[31].u = ctx->f[1].u;
        R(3) = R(30) + 1412;
        BL(0x800258E4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        cr_fcmp(ctx, 0, F(1), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 748);
            ctx->ctr = R(12);
            BCTRL(0x80025904u);
            R(0) = 2;
            gm_set_u32(R(30) + 864, R(0));
        }
    } else {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 716);
            ctx->ctr = R(12);
            BCTRL(0x80025924u);
            ctx->f[31].u = ctx->f[1].u;
            R(3) = R(30) + 1412;
            BL(0x80025930u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30) + 1412;
                BL(0x80025958u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                cr_fcmp(ctx, 0, F(1), F(31));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(30) + 1412;
                    BL(0x80025988u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(30) + 1776);
                        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                        CR0(ctx, R(0));
                        gm_set_u32(R(30) + 1776, R(0));
                        if (!CR_BIT(ctx, 1)) {
                            if (CMPS(R(31), 0) != 0) {
                                R(12) = gm_u32(R(30) + 96);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 212);
                                R(4) = D_80352BB4;
                                ctx->ctr = R(12);
                                BCTRL(0x800259DCu);
                            }
                        } else {
                            R(12) = gm_u32(R(30) + 96);
                            R(3) = R(30);
                            R(12) = gm_u32(R(12) + 652);
                            ctx->ctr = R(12);
                            BCTRL(0x800259B4u);
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x80025968u, hle_fn_80024190);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 744);
                    ctx->ctr = R(12);
                    BCTRL(0x8002597Cu);
                }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 752);
                ctx->ctr = R(12);
                BCTRL(0x8002594Cu);
            }
        }
    }
}

/* 0x80025A00 (by use): calls fn; 2 virtual calls; uses D_80352C74, D_80427840 */
static void bros_25a00(GM_CTX) {
    I2_FN(0x80025A00u);
    R(0) = ctx->lr;
    LFS(31, F_0_B300);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    BCTRL(0x80025A34u);
    R(12) = gm_u32(R(3));
    R(4) = D_80352C74;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x80025A4Cu);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, F_2_B324);
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31);
    R(4) = D_80427840;
    R(5) = 1;
    BL(0x80025A6Cu, hle_fn_80024E80);
    LFS(0, F_0_B300);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
}

/* 0x80025AC0 (by use) */
static void bros_25ac0(GM_CTX) {
}

/* 0x80025AD0 (by use): calls HandleYSpeed, doSpriteMovement, dBc_c::checkFootEnm,
 * isAnimationDone__Q23m3d6fanm_cFv; 3 virtual calls; uses D_80352BB4 */
static void bros_25ad0(GM_CTX) {
    I2_FN(0x80025AD0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x80025AF8u);
    R(3) = R(31);
    BL(0x80025B00u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80025B08u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80025B10u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_0_B300);
        STFS(R(31) + 236, 0);
    }
    R(3) = R(31) + 1412;
    BL(0x80025B28u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 756);
        ctx->ctr = R(12);
        BCTRL(0x80025B44u);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80352BB4;
        ctx->ctr = R(12);
        BCTRL(0x80025B60u);
    }
}

/* 0x80025B80: initializeState_DieFumi (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, dEn_c::dieFall_Begin; uses D_80427848 */
static void bros_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80025B80u);
    R(0) = ctx->lr;
    LFS(1, F_0_B300);
    R(4) = D_80427848;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80025BA4u, hle_fn_80024E80);
    R(3) = R(31);
    BL(0x80025BACu, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80025BC0: finalizeState_DieFumi (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bros_finalizeState_DieFumi(GM_CTX) {
}

/* 0x80025BD0: executeState_DieFumi (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; 1 virtual call */
static void bros_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80025BD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x80025BF8u);
    R(4) = (int16_t)gm_u16(R(31) + 256);
    R(3) = R(31);
    R(0) = R(4) + 2048;
    gm_set_u16(R(31) + 256, R(0));
    BL(0x80025C0Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80025C14u, hle_doSpriteMovement);
    LFS(1, F_1_B308);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80025C24u, hle_DoStuffAndMarkDead);
}

/* 0x80025C40: initializeState_DieFall (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn, dEn_c::dieFall_Begin; uses D_80427848 */
static void bros_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80025C40u);
    R(0) = ctx->lr;
    LFS(1, F_0_B300);
    R(4) = D_80427848;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80025C64u, hle_fn_80024E80);
    R(3) = R(31);
    BL(0x80025C6Cu, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80025C80: finalizeState_DieFall (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void bros_finalizeState_DieFall(GM_CTX) {
}

/* 0x80025C90: executeState_DieFall (virtual of dEn_c, vtable slot order from NSMBW-Decomp,
 * reference): calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; 1 virtual call */
static void bros_executeState_DieFall(GM_CTX) {
    I2_FN(0x80025C90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    BCTRL(0x80025CB8u);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) != 0) {
        R(3) = (int16_t)gm_u16(R(31) + 256);
        R(0) = R(3) - 2048;
        gm_set_u16(R(31) + 256, R(0));
    } else {
        R(3) = (int16_t)gm_u16(R(31) + 256);
        R(0) = R(3) + 2048;
        gm_set_u16(R(31) + 256, R(0));
    }
    R(3) = R(31);
    BL(0x80025CECu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80025CF4u, hle_doSpriteMovement);
    LFS(1, F_1_B308);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80025D04u, hle_DoStuffAndMarkDead);
}

/* 0x80025D20 (by use): calls fn */
static void bros_25d20(GM_CTX) {
    I2_FN(0x80025D20u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    cr_cmp_u(ctx, 0, R(4), 0xBu);
    NV_R(31, R(5));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 32, R(0));
        R(3) = R(31);
        R(0) = (int16_t)gm_u16(R(4) + 1796);
        R(4) = sp + 20;
        LFD(1, D_I2F_S_B318);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFD(0, sp + 32);
        FS(31, F(0) - F(1));
        BL(0x80025D8Cu, hle_fn_80241710);
        LFS(0, sp + 28);
        R(3) = R(31);
        R(4) = sp + 20;
        FS(0, F(0) + F(31));
        STFS(sp + 28, 0);
        BL(0x80025DA4u, hle_fn_80241AA0);
    } else {
        if (CMPU(R(4), 14) == 0) {
            R(4) = gm_u32(R(3) + 4);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 32, R(0));
            R(3) = R(31);
            R(0) = (int16_t)gm_u16(R(4) + 1798);
            R(4) = sp + 8;
            LFD(1, D_I2F_S_B318);
            R(0) = ((int32_t)R(0) * 90);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
            { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = t_; ctx->xer_ca = (t_ >> 32); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            LFD(0, sp + 32);
            FS(31, F(0) - F(1));
            BL(0x80025DE4u, hle_fn_80241710);
            LFS(0, sp + 16);
            R(3) = R(31);
            R(4) = sp + 8;
            FS(0, F(0) + F(31));
            STFS(sp + 16, 0);
            BL(0x80025DFCu, hle_fn_80241AA0);
        }
    }
}

/* 0x80025E20 (by use) */
static void bros_25e20(GM_CTX) {
    LFS(0, F_0_B300);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
}

/* 0x80025E40 (by use) */
static void bros_25e40(GM_CTX) {
    R(3) = 1;
}

/* 0x80025E50: finalUpdate (virtual of dBaseActor_c, vtable slot order from NSMBW-Decomp,
 * reference): calls fn */
static void bros_finalUpdate(GM_CTX) {
    I2_FN(0x80025E50u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x80025E68u, hle_fn_80024190);
    R(3) = R(31);
    BL(0x80025E70u, hle_fn_800242C0);
}

/* 0x80025E90: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d11anmTexPat_cFv,
 * __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, dHeapAllocator_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv; uses MEF_LEVELEFFECT_C_VT */
static void bros_dtor(GM_CTX) {
    I2_FN(0x80025E90u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x724u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = MEF_LEVELEFFECT_C_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80025ED4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80025EE8u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80025EF4u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80025F04u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80025F10u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80025F1Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80025F28u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80025F38u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80025F60: __dt__Q23mEf3es2Fv (the symbol map's): calls cleanup__Q23mEf13levelEffect_cFv,
 * __dt__Q23EGG6EffectFv, __dl__FPv; uses MEF_LEVELEFFECT_C_VT */
static void bros_dtor_25f60(GM_CTX) {
    I2_FN(0x80025F60u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = MEF_LEVELEFFECT_C_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x80025F94u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80025FA8u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80025FB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80025FE0 (by use): calls __dt__Q23EGG6EffectFv, __dl__FPv */
static void bros_25fe0(GM_CTX) {
    I2_FN(0x80025FE0u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8002600Cu, hle___dt__Q23EGG6EffectFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002601Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80026040 (by use): calls __dl__FPv */
static void bros_26040(GM_CTX) {
    I2_FN(0x80026040u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80026068u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x80026080 (by use): calls __dl__FPv */
static void bros_26080(GM_CTX) {
    I2_FN(0x80026080u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800260A8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x80026120 (by use) */
static void bros_26120(GM_CTX) {
}

/* 0x80026130 (by use) */
static void bros_26130(GM_CTX) {
}

/* 0x80026140: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls fn, dStateBase_c::__ct, __register_global_object; uses
 * D_803023C0, D_80352BA8, D_80302978, FN_80026850 */
static void bros_sinit(GM_CTX) {
    I2_FN(0x80026140u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    NV_R(29, D_803023C0);
    R(5) = R(29) + 912;
    R(11) = gm_u32(R(29) + 912);
    R(4) = R(29) + 924;
    R(3) = R(29) + 936;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80352BA8);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 1200);
    R(8) = gm_u32(R(29) + 924);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 936);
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
    BL(0x800261C0u, hle_fn_80023C60);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x800261D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(11) = gm_u32(sp + 292);
    NV_R(30, D_80302978);
    R(10) = gm_u32(sp + 272);
    NV_R(31, HA16(FN_80026850));
    R(9) = gm_u32(sp + 276);
    R(4) = FN_80026850;
    R(8) = gm_u32(sp + 280);
    R(5) = R(28);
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
    BL(0x8002623Cu, __register_global_object_802DC780);
    R(5) = R(29) + 948;
    R(4) = R(29) + 960;
    R(3) = R(29) + 972;
    R(11) = gm_u32(R(29) + 948);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1232);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 960);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 972);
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
    BL(0x80026298u, hle_fn_80023C70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x800262A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 26704;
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
    BL(0x80026308u, __register_global_object_802DC780);
    R(5) = R(29) + 984;
    R(4) = R(29) + 996;
    R(3) = R(29) + 1008;
    R(11) = gm_u32(R(29) + 984);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1264);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 996);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1008);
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
    BL(0x80026364u, hle_fn_80023C80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80026374u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 26704;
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
    BL(0x800263D4u, __register_global_object_802DC780);
    R(5) = R(29) + 1020;
    R(4) = R(29) + 1032;
    R(3) = R(29) + 1044;
    R(11) = gm_u32(R(29) + 1020);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1296);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1044);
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
    BL(0x80026430u, hle_fn_80023C90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80026440u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 26704;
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
    BL(0x800264A0u, __register_global_object_802DC780);
    R(5) = R(29) + 1056;
    R(4) = R(29) + 1068;
    R(3) = R(29) + 1080;
    R(11) = gm_u32(R(29) + 1056);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1328);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1068);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1080);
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
    BL(0x800264FCu, hle_fn_80023CA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x8002650Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 26704;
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
    BL(0x8002656Cu, __register_global_object_802DC780);
    R(5) = R(29) + 1092;
    R(4) = R(29) + 1104;
    R(3) = R(29) + 1116;
    R(11) = gm_u32(R(29) + 1092);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1360);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1104);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1116);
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
    BL(0x800265C8u, hle_fn_80023CB0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x800265D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 26704;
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
    BL(0x80026638u, __register_global_object_802DC780);
    R(5) = R(29) + 1128;
    R(4) = R(29) + 1140;
    R(3) = R(29) + 1152;
    R(11) = gm_u32(R(29) + 1128);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1400);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1140);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1152);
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
    BL(0x80026694u, hle_fn_800268C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x800266A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26704;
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
    BL(0x80026704u, __register_global_object_802DC780);
    R(5) = R(29) + 1164;
    R(4) = R(29) + 1176;
    R(3) = R(29) + 1188;
    R(11) = gm_u32(R(29) + 1164);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1432);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1176);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1188);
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
    BL(0x80026760u, hle_fn_800268B0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80026770u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 26704;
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
    BL(0x800267D0u, __register_global_object_802DC780);
    R(11) = sp + 336;
}

/* ==============================================================================================
 * E2 0x800267F0-0x80026BB0: the StateID template copies' unit (by use): two small functions left
 * in it
 */
/* 0x800268B0 (by use): uses DEN_C_STATEID_DIEFALL */
static void u267_268b0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x800268C0 (by use): uses DEN_C_STATEID_DIEFUMI */
static void u267_268c0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* ==============================================================================================
 * E2 0x80026BB0-0x800272F0: daEnCarry_c, the base of the enemies a player can pick up and carry
 * (NSMBW-Decomp d_a_en_carry.hpp)
 */
/* 0x80026BB0 (by use): uses DSTATEBASE_C_MNOSTATE */
static void carry_26bb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80026BC0 (by use) */
static void carry_26bc0(GM_CTX) {
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 3) == 0 && (R(0) = gm_u32(R(3) + 1276), R(0) = R(0) & 0x1u, CMPS(R(0), 0) != 0)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u16(R(3) + 8);
    R(3) = 1;
    if (CMPU(R(0), 135) == 0) return;
    if (CMPU(R(0), 133) == 0) return;
    R(3) = 0;
}

/* 0x80026C00 (by use): 3 virtual calls; uses D_80352DB4 */
static void carry_26c00(GM_CTX) {
    I2_FN(0x80026C00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    BCTRL(0x80026C30u);
    R(12) = gm_u32(R(3));
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x80026C48u);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        BCTRL(0x80026C78u);
        R(3) = gm_u8(R(3));
        R(3) = (int8_t)R(3);
    } else {
        R(3) = gm_u8(R(30) + 909);
        R(3) = (int8_t)R(3);
    }
}

/* 0x80026CA0 (by use): calls fn; 2 virtual calls; uses D_80352DB4 */
static void carry_26ca0(GM_CTX) {
    I2_FN(0x80026CA0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, 1);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 1316);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 916;
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BCTRL(0x80026CE8u);
        R(12) = gm_u32(R(3));
        R(4) = D_80352DB4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80026D00u);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(30);
        BL(0x80026D54u, hle_fn_80026BC0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 1316, R(0));
        }
    } else {
        LFS(1, R(29) + 148);
        R(3) = R(28);
        LFS(2, R(29) + 144);
        R(4) = sp + 16;
        LFS(0, F_5500_B348);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x80026D48u, hle_fn_800954D0);
    }
}

/* 0x80026D90: initializeState_Carry (virtual of daEnCarry_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void carry_initializeState_Carry(GM_CTX) {
}

/* 0x80026DA0: finalizeState_Carry (virtual of daEnCarry_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void carry_finalizeState_Carry(GM_CTX) {
}

/* 0x80026DB0: executeState_Carry (virtual of daEnCarry_c, vtable slot order from NSMBW-Decomp,
 * reference) */
static void carry_executeState_Carry(GM_CTX) {
}

/* 0x80026DC0: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls dEn_c::__dt, _Z17FreeFromGameHeap1Pv */
static void carry_dtor(GM_CTX) {
    I2_FN(0x80026DC0u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80026DECu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80026DFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80026E20: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: calls fn, dStateBase_c::__ct, __register_global_object; uses
 * D_803029E0, D_80352DB4, D_80302CAC, FN_80026FB0, D_80352DA8 */
static void carry_sinit(GM_CTX) {
    I2_FN(0x80026E20u);
    const gptr sp = gm_frame_sp;
    R(12) = D_803029E0;
    R(5) = R(12) + 652;
    R(4) = R(12) + 664;
    R(3) = R(12) + 676;
    NV_R(30, R(12) + 688);
    R(11) = gm_u32(R(12) + 652);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 676);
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
    BL(0x80026EA0u, hle_fn_80026BB0);
    NV_R(29, HA16(D_80352DB4));
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = D_80352DB4;
    BL(0x80026EB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 11700;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = D_80302CAC;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = FN_80026FB0;
    R(8) = gm_u32(sp + 8);
    R(5) = D_80352DA8;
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
    gm_set_u32(R(29) + 11700, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80026F24u, __register_global_object_802DC780);
}

/* ==============================================================================================
 * E2 0x800272F0-0x800281C0: the balloon-coin base (by use: its archives balloon_coin,
 * balloon_coin_back): the balloon's model, its float and pop
 */
/* 0x800272F0 (by use) */
static void bc_272f0(GM_CTX) {
    R(5) = 660;
    R(4) = 4;
    R(0) = 0;
    gm_set_u16(R(3) + 1860, R(5));
    gm_set_u16(R(3) + 1862, R(4));
    gm_set_u16(R(3) + 1864, R(0));
}

/* 0x80027310 (by use): calls Physics::setup; uses D_80352DE8 */
static void bc_27310(GM_CTX) {
    I2_FN(0x80027310u);
    R(6) = 1;
    R(5) = D_80352DE8;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    R(3) = R(3) + 1332;
    BL(0x8002734Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u8(R(30) + 911);
    R(3) = 5;
    gm_set_u32(R(30) + 1536, R(3));
    gm_set_u8(R(30) + 1553, R(31));
    gm_set_u8(R(30) + 1554, R(0));
}

/* 0x80027380 (by use): calls Physics::setup; uses D_80352E04 */
static void bc_27380(GM_CTX) {
    I2_FN(0x80027380u);
    R(6) = 1;
    R(5) = D_80352E04;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    R(3) = R(3) + 1332;
    BL(0x800273BCu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u8(R(30) + 911);
    R(3) = 5;
    gm_set_u32(R(30) + 1536, R(3));
    gm_set_u8(R(30) + 1553, R(31));
    gm_set_u8(R(30) + 1554, R(0));
}

/* 0x800273F0 (by use) */
static void bc_273f0(GM_CTX) {
    LFS(3, F_128);
    LFS(2, F_64);
    LFS(1, F_0_B360);
    LFS(0, F_8_B364);
    STFS(R(3) + 792, 3);
    STFS(R(3) + 796, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 0);
}

/* 0x80027420 (by use): calls fn, ActivePhysics_AddToList; uses D_802EE474 */
static void bc_27420(GM_CTX) {
    I2_FN(0x80027420u);
    R(0) = R(4);
    R(6) = R(0) & 0xFFu;
    R(5) = D_802EE474;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x80027450u, hle_fn_8008C440);
    R(3) = R(31) + 328;
    BL(0x80027458u, hle_ActivePhysics_AddToList);
}

/* 0x80027470 (by use): calls dBc_c::set; uses D_802EE450 */
static void bc_27470(GM_CTX) {
    I2_FN(0x80027470u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(7) = D_802EE450;
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) != 0) {
            R(5) = R(7) + 72;
            R(4) = R(31);
            R(7) = R(7) + 96;
            R(6) = 0;
            R(3) = R(3) + 492;
            BL(0x800274ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        } else {
            R(4) = R(31);
            R(5) = R(7) + 108;
            R(6) = R(7) + 120;
            R(7) = R(7) + 132;
            R(3) = R(3) + 492;
            BL(0x800274D0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        }
    } else {
        R(4) = R(31);
        R(5) = R(7) + 72;
        R(6) = R(7) + 84;
        R(7) = R(7) + 96;
        R(3) = R(3) + 492;
        BL(0x800274ACu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1856, R(0));
}

/* 0x80027510 (by use): calls dBc_c::set; uses D_802EE4B0, D_802EE4D4 */
static void bc_27510(GM_CTX) {
    I2_FN(0x80027510u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = 0x80000000u;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1832, R(5));
    gm_set_u32(R(3) + 1836, R(0));
    gm_set_u32(R(3) + 1844, R(5));
    gm_set_u32(R(3) + 1848, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) != 0) {
            R(0) = 4096;
            gm_set_u32(R(3) + 1840, R(0));
            R(5) = R(3) + 1832;
            R(4) = R(31);
            R(7) = D_802EE4B0;
            R(6) = 0;
            R(3) = R(3) + 492;
            BL(0x800275D4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        } else {
            R(4) = 0x10000u;
            R(5) = -32768;
            R(0) = R(4) - 32768;
            gm_set_u32(R(3) + 1840, R(5));
            R(4) = R(31);
            R(5) = R(3) + 1832;
            R(6) = R(3) + 1844;
            gm_set_u32(R(3) + 1852, R(0));
            R(7) = D_802EE4D4;
            R(3) = R(3) + 492;
            BL(0x800275ACu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        }
    } else {
        R(4) = 4096;
        R(0) = 0x10000u;
        gm_set_u32(R(3) + 1840, R(4));
        R(4) = R(31);
        R(5) = R(3) + 1832;
        gm_set_u32(R(3) + 1852, R(0));
        R(6) = R(3) + 1844;
        R(7) = D_802EE4B0;
        R(3) = R(3) + 492;
        BL(0x80027570u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1856, R(0));
}

/* 0x800275F0 (by use): calls Actor_GetVec3WithValuesAdded, dBc_c::getUnitType,
 * dBc_c::getUnitKind, fn */
static void bc_275f0(GM_CTX) {
    I2_FN(0x800275F0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = R(30);
    BL(0x80027614u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x80027624u, hle_getUnitType__5dBc_cFffUc);
    NV_R(31, R(3));
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x80027638u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = rotl32(R(3), 16) & 0xFFu;
    if (CMPU(R(0), 3) == 0 && (R(0) = R(31) & 0x8000u, CMPS(R(0), 0) != 0)) {
        R(3) = sp + 8;
        BL(0x80027654u, fn_800943F0);
    }
}

/* 0x80027670: beginFunsui (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void bc_beginFunsui(GM_CTX) {
    LFS(2, R(3) + 232);
    LFS(1, R(3) + 236);
    LFS(0, F_0_B360);
    STFS(R(3) + 2248, 2);
    STFS(R(3) + 2252, 1);
    STFS(R(3) + 232, 0);
}

/* 0x80027690: endFunsui (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void bc_endFunsui(GM_CTX) {
    LFS(1, R(3) + 2248);
    LFS(0, R(3) + 2252);
    STFS(R(3) + 232, 1);
    STFS(R(3) + 236, 0);
}

/* 0x800276B0 (by use): calls fn */
static void bc_276b0(GM_CTX) {
    I2_FN(0x800276B0u);
    R(4) = 0;
    R(0) = gm_u32(R(3) + 1856);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(3) + 236);
        LFS(0, F_0_B360);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(3) = 0;
    } else {
        BL(0x800276ECu, fn_80036A70);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}

/* 0x80027710: setWaterSpeed (virtual of dEn_c, vtable slot order from NSMBW-Decomp, reference) */
static void bc_setWaterSpeed(GM_CTX) {
    LFS(1, R(3) + 248);
    LFS(0, F_M0_5);
    LFS(2, F_M0_015625);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + 276, 2);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_0_5_B370);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 248, 0);
        }
    } else {
        STFS(R(3) + 248, 0);
    }
    LFS(1, R(3) + 280);
    LFS(0, F_M0_5);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_0_5_B370);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 280, 0);
        }
    } else {
        STFS(R(3) + 280, 0);
    }
    LFS(1, R(3) + 236);
    LFS(0, F_M0_5);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 236, 0);
        return;
    }
    LFS(0, F_0_5_B370);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) return;
    STFS(R(3) + 236, 0);
}

/* 0x800277A0 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi,
 * sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc,
 * setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi,
 * bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb ...; uses D_80302D18, DVDCLASS,
 * D_80427850 */
static void bc_277a0(GM_CTX) {
    I2_FN(0x800277A0u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(4));
    R(4) = -1;
    NV_R(29, D_80302D18);
    NV_R(28, R(3));
    R(3) = R(3) + 1868;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x800277E8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = gm_u32(DVDCLASS);
    R(5) = R(29);
    R(4) = R(29) + 20;
    R(3) = R(3) + 4;
    BL(0x800277FCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1896, R(3));
    R(3) = R(28) + 1896;
    R(4) = R(29) + 20;
    BL(0x8002780Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    R(3) = R(28) + 1900;
    R(4) = sp + 40;
    R(5) = R(28) + 1868;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8002782Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1900;
    BL(0x80027834u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    if (CMPS(R(30), 1) == 0) {
        R(3) = R(28) + 1896;
        R(4) = R(29) + 32;
        BL(0x80027848u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 1964;
        R(4) = sp + 36;
        R(5) = R(28) + 1868;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x8002786Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(28) + 1964;
        BL(0x80027874u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1896;
        R(4) = D_80427850;
        BL(0x80027880u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        NV_R(30, R(3));
        R(3) = R(28) + 2092;
        R(4) = sp + 32;
        gm_set_u32(sp + 32, R(31));
        R(5) = sp + 28;
        R(6) = R(28) + 1868;
        R(7) = 0;
        BL(0x800278A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 52, R(30));
        R(3) = R(28) + 2092;
        R(4) = R(28) + 1964;
        R(5) = sp + 52;
        R(6) = 0;
        BL(0x800278BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_1_B374);
        R(3) = R(28) + 1964;
        R(4) = R(28) + 2092;
        BL(0x800278CCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(3) = R(28) + 1896;
        R(4) = D_80427850;
        BL(0x800278D8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        NV_R(30, R(3));
        R(3) = R(28) + 2204;
        R(4) = sp + 24;
        gm_set_u32(sp + 24, R(31));
        R(5) = sp + 20;
        R(6) = R(28) + 1868;
        R(7) = 0;
        R(8) = 1;
        BL(0x80027900u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        gm_set_u32(sp + 48, R(30));
        R(3) = R(28) + 2204;
        R(4) = R(28) + 1964;
        R(5) = sp + 48;
        R(6) = 0;
        R(7) = 0;
        BL(0x8002791Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        LFS(1, F_1_B374);
        R(3) = R(28) + 1964;
        R(4) = R(28) + 2204;
        BL(0x8002792Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(3) = R(28) + 1896;
        R(4) = R(29) + 48;
        BL(0x80027938u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(30, R(3));
        R(3) = R(28) + 2028;
        R(4) = sp + 16;
        R(5) = R(28) + 1868;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x8002795Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(28) + 2028;
        BL(0x80027964u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1896;
        R(4) = R(29) + 68;
        BL(0x80027970u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 2148;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(28) + 1868;
        R(7) = 0;
        BL(0x80027994u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 44, R(31));
        R(3) = R(28) + 2148;
        R(4) = R(28) + 2028;
        R(5) = sp + 44;
        R(6) = 0;
        BL(0x800279ACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_1_B374);
        R(3) = R(28) + 2028;
        R(4) = R(28) + 2148;
        BL(0x800279BCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
    R(3) = R(28) + 1868;
    BL(0x800279C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x800279F0 (by use): 3 virtual calls */
static void bc_279f0(GM_CTX) {
    I2_FN(0x800279F0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1964);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1964;
    BCTRL(0x80027A18u);
    R(12) = gm_u32(R(31) + 2028);
    R(3) = R(31) + 2028;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTRL(0x80027A2Cu);
    R(12) = gm_u32(R(31) + 2204);
    R(3) = R(31) + 2204;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x80027A40u);
}

/* 0x80027A60 (by use) */
static void bc_27a60(GM_CTX) {
    R(4) = (int16_t)gm_u16(R(3) + 258);
    R(0) = R(4) + 1024;
    gm_set_u16(R(3) + 258, R(0));
}

/* 0x80027A70 (by use): calls dBc_c::checkFootEnm, dBc_c::checkHead */
static void bc_27a70(GM_CTX) {
    I2_FN(0x80027A70u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1866);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + 492;
        BL(0x80027A9Cu, checkFootEnm__5dBc_cFv_80072BC0);
        NV_R(31, R(3));
        R(3) = R(30) + 492;
        R(4) = R(31);
        BL(0x80027AACu, checkHead__5dBc_cFUl_8006EF40);
        if (CMPS(R(31), 0) != 0 || CMPS(R(3), 0) != 0) {
            R(3) = 1;
        } else {
            R(3) = 0;
            R(0) = 1;
            gm_set_u32(R(30) + 1832, R(3));
            gm_set_u32(R(30) + 1844, R(3));
            gm_set_u8(R(30) + 1866, R(0));
            R(3) = 0;
        }
    }
}

/* 0x80027B00 (by use): calls fn, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * dBc_c::checkHead, dRc_c::check2, DoStuffAndMarkDead; uses DAUDIO_G_PSNDOBJMAP, D_802EE4E0 */
static void bc_27b00(GM_CTX) {
    I2_FN(0x80027B00u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    ctx->f[31].u = ctx->f[1].u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    NV_R(27, R(5));
    NV_R(29, 0);
    R(0) = 1;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 236);
        LFS(0, F_0_B360);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 0;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(28, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80027B60u, hle_fn_80096F60);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 1856);
            NV_R(29, R(29) | 0x1u);
            LFS(0, F_0_B360);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            STFS(R(31) + 236, 0);
            if (!CR_BIT(ctx, 0)) {
                STFS(R(31) + 232, 31);
                NV_R(29, R(29) | 0x8u);
            } else {
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 1856, R(0));
                if (CMPS(R(0), 1) == 0) {
                    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = R(31) + 172;
                    BL(0x80027BA4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(30);
                    R(5) = sp + 8;
                    R(4) = 570;
                    R(6) = 0;
                    BL(0x80027BB8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                }
                R(4) = gm_u32(R(31) + 1856);
                R(0) = gm_u8(R(31) + 1117);
                R(3) = D_802EE4E0;
                R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(4));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                STFS(R(31) + 236, 1);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, F_0_3);
                    FS(0, F(1) * F(0));
                    STFS(R(31) + 236, 0);
                }
                if (CMPS(R(27), 0) != 0) {
                    LFS(1, R(31) + 232);
                    LFS(0, F_0_5_B370);
                    FS(0, F(1) * F(0));
                    STFS(R(31) + 232, 0);
                }
            }
        }
    }
    R(0) = gm_u32(R(31) + 504);
    NV_R(30, 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80027C28u, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_M2_B37C);
            NV_R(29, R(29) | 0x2u);
            STFS(R(31) + 236, 0);
        }
    }
    R(3) = R(31);
    BL(0x80027C48u, hle_fn_80097050);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 232);
        NV_R(29, R(29) | 0x4u);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(31) + 232, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(0) = R(3) | R(28);
    R(7) = R(0) | R(30);
    R(0) = R(4) & 0x8000u;
    if ((CMPS(R(0), 0) != 0 && (R(0) = R(4) & 0x3u, CMPS(R(0), 0) != 0)) && (R(3) = gm_u32(R(31) + 572), CMPS(R(3), 0) != 0)) {
        LFS(1, R(31) + 236);
        R(5) = 0;
        LFS(0, F_0_B360);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(5) = R(5) | 0x1u;
        }
        R(4) = R(7) & 0x1F0000u;
        R(6) = 0;
        R(4) = (rotl32(R(7), 0) & 0x6000u) | (R(4) & ~0x6000u);
        BL(0x80027CB0u, check2__5dRc_cFUlUlUl_800D9A30);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 628);
            R(0) = R(0) & 0xFFFF7FFFu;
            gm_set_u32(R(31) + 628, R(0));
        }
    }
    R(3) = R(31);
    BL(0x80027CCCu, hle_fn_800275F0);
    LFS(1, F_1_B374);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80027CDCu, hle_DoStuffAndMarkDead);
    R(3) = R(29);
    R(11) = sp + 48;
}

/* 0x80027D00 (by use): calls mEf::createEffect, fBase_c::Delete; uses D_80302D68 */
static void bc_27d00(GM_CTX) {
    I2_FN(0x80027D00u);
    const gptr sp = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(0, F_8_B364);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(3) = D_80302D68;
    FS(1, F(1) + F(0));
    LFS(0, F_5500_B380);
    STFS(sp + 8, 2);
    R(4) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80027D50u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31);
    BL(0x80027D58u, hle_Delete__7fBase_cFv);
}

/* 0x80027D70 (by use): calls fBase_c::Delete */
static void bc_27d70(GM_CTX) {
    R(4) = gm_u16(R(3) + 1860);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1860, R(0));
    }
    R(0) = gm_u16(R(3) + 1860);
    if (CMPU(R(0), 180) >= 0) return;
    if (CMPS(R(0), 0) == 0) {
        hle_Delete__7fBase_cFv(GM_PASS);
        return;
    }
    R(4) = gm_u16(R(3) + 1862);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1862, R(0));
        return;
    }
    R(0) = gm_u16(R(3) + 1864);
    R(4) = 4;
    gm_set_u16(R(3) + 1862, R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u16(R(3) + 1864, R(0));
}

/* 0x80027DD0 (by use) */
static void bc_27dd0(GM_CTX) {
    LFS(3, F_4_B384);
    LFS(2, F_M8);
    LFS(1, F_0_B360);
    LFS(0, F_M0_15625);
    STFS(R(3) + 244, 3);
    STFS(R(3) + 248, 2);
    STFS(R(3) + 252, 1);
    STFS(R(3) + 276, 0);
}

/* 0x80027E00 (by use): calls fn, PSMTXTrans, mMtx::applyRotationY, mMtx::applyRotationX,
 * mMtx::applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d,
 * calcWorld__Q23m3d5mdl_cFb; 3 virtual calls */
static void bc_27e00(GM_CTX) {
    I2_FN(0x80027E00u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 1864);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 176);
        R(4) = sp + 44;
        LFS(2, R(3) + 180);
        R(5) = 1;
        LFS(3, R(3) + 172);
        FS(0, F(0) + F(1));
        STFS(sp + 64, 3);
        STFS(sp + 72, 2);
        STFS(sp + 68, 0);
        R(0) = (int16_t)gm_u16(R(3) + 256);
        gm_set_u16(sp + 44, R(0));
        R(0) = (int16_t)gm_u16(R(3) + 258);
        gm_set_u16(sp + 46, R(0));
        R(0) = (int16_t)gm_u16(R(3) + 260);
        R(3) = sp + 64;
        gm_set_u16(sp + 48, R(0));
        BL(0x80027E74u, hle_fn_80064AF0);
        LFS(3, sp + 72);
        R(3) = R(30) + 124;
        LFS(2, sp + 68);
        LFS(1, sp + 64);
        BL(0x80027E88u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 46);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 40, R(0));
        R(4) = sp + 40;
        BL(0x80027E9Cu, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 44);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 36, R(0));
        R(4) = sp + 36;
        BL(0x80027EB0u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 48);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 32, R(0));
        R(4) = sp + 32;
        BL(0x80027EC4u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 1900;
        R(4) = R(30) + 124;
        BL(0x80027ED0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1900;
        R(4) = R(30) + 220;
        BL(0x80027EDCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1900;
        R(4) = 0;
        BL(0x80027EE8u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(30) + 1900);
        R(3) = R(30) + 1900;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80027EFCu);
        if (CMPS(R(31), 1) == 0) {
            LFS(31, sp + 72);
            R(0) = 0;
            LFS(0, F_40_B390);
            R(3) = R(30) + 124;
            LFS(4, F_1_B374);
            FS(3, F(31) + F(0));
            LFS(2, sp + 68);
            LFS(1, sp + 64);
            STFS(sp + 52, 4);
            STFS(sp + 56, 4);
            STFS(sp + 60, 4);
            gm_set_u16(sp + 44, R(0));
            gm_set_u16(sp + 46, R(0));
            gm_set_u16(sp + 48, R(0));
            STFS(sp + 72, 3);
            BL(0x80027F44u, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(sp + 46);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 28, R(0));
            R(4) = sp + 28;
            BL(0x80027F58u, hle_applyRotationY__4mMtxFPs);
            R(0) = gm_u16(sp + 44);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 24, R(0));
            R(4) = sp + 24;
            BL(0x80027F6Cu, hle_applyRotationX__4mMtxFPs);
            R(0) = gm_u16(sp + 48);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 20, R(0));
            R(4) = sp + 20;
            BL(0x80027F80u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(30) + 1964;
            R(4) = R(30) + 124;
            BL(0x80027F8Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 1964;
            R(4) = sp + 52;
            BL(0x80027F98u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 1964;
            R(4) = 0;
            BL(0x80027FA4u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(30) + 1964);
            R(3) = R(30) + 1964;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            BCTRL(0x80027FB8u);
            LFS(0, F_40_B390);
            R(3) = R(30) + 124;
            LFS(2, sp + 68);
            FS(3, F(31) - F(0));
            LFS(1, sp + 64);
            STFS(sp + 72, 3);
            BL(0x80027FD4u, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(sp + 46);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x80027FE8u, hle_applyRotationY__4mMtxFPs);
            R(0) = gm_u16(sp + 44);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80027FFCu, hle_applyRotationX__4mMtxFPs);
            R(0) = gm_u16(sp + 48);
            R(3) = R(30) + 124;
            gm_set_u16(sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x80028010u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(30) + 2028;
            R(4) = R(30) + 124;
            BL(0x8002801Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 2028;
            R(4) = sp + 52;
            BL(0x80028028u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 2028;
            R(4) = 0;
            BL(0x80028034u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(30) + 2028);
            R(3) = R(30) + 2028;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            BCTRL(0x80028048u);
        }
    }
}

/* 0x80028070: ~fBase_c (virtual of fBase_c, vtable slot order from NSMBW-Decomp, reference):
 * calls __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv,
 * dHeapAllocator_c::__dt, TileRenderer::__dt, dBg_ctr_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv */
static void bc_dtor(GM_CTX) {
    I2_FN(0x80028070u);
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2204;
        BL(0x800280A0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800280B0u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800280C0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x800280CCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1964;
        R(4) = -1;
        BL(0x800280D8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1900;
        R(4) = -1;
        BL(0x800280E4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1868;
        R(4) = -1;
        BL(0x800280F0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1688;
            R(4) = -1;
            BL(0x80028104u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1332;
                R(4) = -1;
                BL(0x80028118u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(30);
                R(4) = 0;
                BL(0x80028124u, hle___dt__5dEn_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80028134u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80028150: the static initialiser (its entry is in the .ctors table at 0x802ED9E0): the
 * StateIDs and globals of this part: uses D_80352DE8, D_80352E04 */
static void bc_sinit(GM_CTX) {
    GM_FRAME(48);
    const gptr sp = gm_frame_sp;
    R(6) = HA16(D_80352DE8);
    R(4) = HA16(D_80352E04);
    R(5) = D_80352DE8;
    LFS(3, F_8_B364);
    R(3) = D_80352E04;
    LFS(4, F_M8);
    LFS(2, F_M7);
    LFS(1, F_16_B398);
    LFS(0, F_1_B374);
    STFS(sp + 32, 4);
    STFS(sp + 36, 3);
    STFS(R(6) + 11752, 4);
    STFS(R(5) + 4, 3);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(R(5) + 8, 3);
    STFS(R(5) + 12, 2);
    STFS(sp + 16, 4);
    STFS(sp + 20, 1);
    STFS(R(4) + 11780, 4);
    STFS(R(3) + 4, 1);
    STFS(sp + 8, 3);
    STFS(sp + 12, 0);
    STFS(R(3) + 8, 3);
    STFS(R(3) + 12, 0);
}

static void eb_selftest(GM_CTX);       /* (at the end: RT_GM_SELFTEST=enbase1) */
/* ==============================================================================================
 * the hle entries (hle_funcs.txt, the "dol-en-base-1" section): r3 the object; the memory a verify
 * puts back is EB_VERIFY_LEN bytes from it */
#define A(i) GM_ARG(i)
GM_HLE_INT (fn_8001CBB0, A(0), EB_VERIFY_LEN) { bd_1cbb0(GM_PASS); }
GM_HLE_INT (fn_8001CBC0, A(0), EB_VERIFY_LEN) { bd_1cbc0(GM_PASS); }
GM_HLE_INT (fn_8001CBD0, A(0), EB_VERIFY_LEN) { bd_1cbd0(GM_PASS); }
GM_HLE_INT (fn_8001CBE0, A(0), EB_VERIFY_LEN) { bd_1cbe0(GM_PASS); }
GM_HLE_INT (fn_8001CBF0, A(0), EB_VERIFY_LEN) { bd_create(GM_PASS); }
GM_HLE_VOID(fn_8001CC80, A(0), EB_VERIFY_LEN) { bd_initialize(GM_PASS); }
GM_HLE_VOID(fn_8001CC90, A(0), EB_VERIFY_LEN) { bd_1cc90(GM_PASS); }
GM_HLE_VOID(fn_8001CCA0, A(0), EB_VERIFY_LEN) { bd_1cca0(GM_PASS); }
GM_HLE_INT (onExecute__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_onExecute(GM_PASS); }
GM_HLE_VOID(fn_8001CCE0, A(0), EB_VERIFY_LEN) { bd_1cce0(GM_PASS); }
GM_HLE_INT (onDraw__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_onDraw(GM_PASS); }
GM_HLE_VOID(willBeDeleted__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_willBeDeleted(GM_PASS); }
GM_HLE_INT (onDelete__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_onDelete(GM_PASS); }
GM_HLE_VOID(fn_8001CD20, A(0), EB_VERIFY_LEN) { bd_1cd20(GM_PASS); }
GM_HLE_VOID(GameMgrBossEndFunc, A(0), EB_VERIFY_LEN) { bd_GameMgrBossEndFunc(GM_PASS); }
GM_HLE_INT (beatLevel__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_beatLevel(GM_PASS); }
GM_HLE_VOID(exitLevel__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_exitLevel(GM_PASS); }
GM_HLE_VOID(fn_8001CE60, A(0), EB_VERIFY_LEN) { bd_1ce60(GM_PASS); }
GM_HLE_INT (fn_8001CEE0, A(0), EB_VERIFY_LEN) { bd_1cee0(GM_PASS); }
GM_HLE_VOID(beginState_Ready__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_beginState_Ready(GM_PASS); }
GM_HLE_VOID(endState_Ready__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_endState_Ready(GM_PASS); }
GM_HLE_VOID(executeState_Ready__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_executeState_Ready(GM_PASS); }
GM_HLE_INT (fn_8001D030, A(0), EB_VERIFY_LEN) { bd_bossSearch(GM_PASS); }
GM_HLE_INT (fn_8001D040, A(0), EB_VERIFY_LEN) { bd_checkBattleStDemo(GM_PASS); }
GM_HLE_INT (fn_8001D050, A(0), EB_VERIFY_LEN) { bd_demoScroll(GM_PASS); }
GM_HLE_VOID(beginState_BattleStDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_beginState_BattleStDemo(GM_PASS); }
GM_HLE_VOID(endState_BattleStDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_endState_BattleStDemo(GM_PASS); }
GM_HLE_VOID(executeState_BattleStDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_executeState_BattleStDemo(GM_PASS); }
GM_HLE_VOID(beginState_BattleIn__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_beginState_BattleIn(GM_PASS); }
GM_HLE_VOID(fn_8001D0F0, A(0), EB_VERIFY_LEN) { bd_1d0f0(GM_PASS); }
GM_HLE_VOID(endState_BattleIn__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_endState_BattleIn(GM_PASS); }
GM_HLE_VOID(executeState_BattleIn__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_executeState_BattleIn(GM_PASS); }
GM_HLE_INT (fn_8001D170, A(0), EB_VERIFY_LEN) { bd_checkBattleEdDemo(GM_PASS); }
GM_HLE_VOID(beginState_BattleEdDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_beginState_BattleEdDemo(GM_PASS); }
GM_HLE_VOID(endState_BattleEdDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_endState_BattleEdDemo(GM_PASS); }
GM_HLE_VOID(executeState_BattleEdDemo__12daBossDemo_cFv, A(0), EB_VERIFY_LEN) { bd_executeState_BattleEdDemo(GM_PASS); }
GM_HLE_VOID(_vf5C__8dActor_cFv, A(0), EB_VERIFY_LEN) { eb_selftest(GM_PASS); bd_finalUpdate(GM_PASS); }
GM_HLE_INT (_vf58__8dActor_cFv, A(0), EB_VERIFY_LEN) { bd_GetActorType(GM_PASS); }
GM_HLE_VOID(_vfB8__13dStageActor_cFv, A(0), EB_VERIFY_LEN) { bd_funsuiMoveX(GM_PASS); }
GM_HLE_VOID(_vf7C__13dStageActor_cFv, A(0), EB_VERIFY_LEN) { bd_setCarryFall(GM_PASS); }
GM_HLE_INT (_vf74__13dStageActor_cFv, A(0), EB_VERIFY_LEN) { bd_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (_vf6C__13dStageActor_cFv, A(0), EB_VERIFY_LEN) { bd_getPlrNo(GM_PASS); }
GM_HLE_INT (_vf68__13dStageActor_cFv, A(0), EB_VERIFY_LEN) { bd_vf68(GM_PASS); }
GM_HLE_VOID(GXInitTexObjUserData, A(0), EB_VERIFY_LEN) { bd_GXInitTexObjUserData(GM_PASS); }
GM_HLE_INT (fn_8001D230, A(0), EB_VERIFY_LEN) { bd_getBossID(GM_PASS); }
GM_HLE_VOID(fn_8001D240, A(0), EB_VERIFY_LEN) { bd_stopBGM(GM_PASS); }
GM_HLE_VOID(fn_8001D250, A(0), EB_VERIFY_LEN) { bd_startBGM(GM_PASS); }
GM_HLE_INT (fn_8001D260, A(0), EB_VERIFY_LEN) { bd_dtor(GM_PASS); }
GM_HLE_VOID(fn_8001D2C0, A(0), EB_VERIFY_LEN) { bd_sinit(GM_PASS); }
GM_HLE_VOID(fn_8001D690, A(0), EB_VERIFY_LEN) { bd_1d690(GM_PASS); }
GM_HLE_INT (fn_8001DA50, A(0), EB_VERIFY_LEN) { blt_1da50(GM_PASS); }
GM_HLE_INT (fn_8001DA60, A(0), EB_VERIFY_LEN) { blt_1da60(GM_PASS); }
GM_HLE_INT (fn_8001DA70, A(0), EB_VERIFY_LEN) { blt_1da70(GM_PASS); }
GM_HLE_INT (fn_8001DA80, A(0), EB_VERIFY_LEN) { blt_1da80(GM_PASS); }
GM_HLE_INT (fn_8001DA90, A(0), EB_VERIFY_LEN) { blt_1da90(GM_PASS); }
GM_HLE_INT (fn_8001DAA0, A(0), EB_VERIFY_LEN) { blt_1daa0(GM_PASS); }
GM_HLE_INT (fn_8001DAB0, A(0), EB_VERIFY_LEN) { blt_1dab0(GM_PASS); }
GM_HLE_INT (fn_8001DAC0, A(0), EB_VERIFY_LEN) { blt_1dac0(GM_PASS); }
GM_HLE_INT (fn_8001DAD0, A(0), EB_VERIFY_LEN) { blt_create(GM_PASS); }
GM_HLE_VOID(fn_8001DB20, A(0), EB_VERIFY_LEN) { blt_initialize(GM_PASS); }
GM_HLE_VOID(fn_8001DB30, A(0), EB_VERIFY_LEN) { blt_1db30(GM_PASS); }
GM_HLE_VOID(fn_8001DB90, A(0), EB_VERIFY_LEN) { blt_createMdl(GM_PASS); }
GM_HLE_INT (fn_8001DBA0, A(0), EB_VERIFY_LEN) { blt_preExecute(GM_PASS); }
GM_HLE_INT (fn_8001DCB0, A(0), EB_VERIFY_LEN) { blt_execute(GM_PASS); }
GM_HLE_VOID(fn_8001DD20, A(0), EB_VERIFY_LEN) { blt_cullingProc(GM_PASS); }
GM_HLE_INT (fn_8001DD30, A(0), EB_VERIFY_LEN) { blt_draw(GM_PASS); }
GM_HLE_VOID(fn_8001DD40, A(0), EB_VERIFY_LEN) { blt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_8001DD50, A(0), EB_VERIFY_LEN) { blt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_8001DDA0, A(0), EB_VERIFY_LEN) { blt_removeMdl(GM_PASS); }
GM_HLE_VOID(fn_8001DDB0, A(0), EB_VERIFY_LEN) { blt_1ddb0(GM_PASS); }
GM_HLE_VOID(fn_8001DF60, A(0), EB_VERIFY_LEN) { blt_1df60(GM_PASS); }
GM_HLE_VOID(fn_8001E0A0, A(0), EB_VERIFY_LEN) { blt_revengeHitSE(GM_PASS); }
GM_HLE_INT (fn_8001E0B0, A(0), EB_VERIFY_LEN) { blt_1e0b0(GM_PASS); }
GM_HLE_INT (fn_8001E100, A(0), EB_VERIFY_LEN) { blt_1e100(GM_PASS); }
GM_HLE_VOID(fn_8001E150, A(0), EB_VERIFY_LEN) { blt_setDeadMove(GM_PASS); }
GM_HLE_INT (fn_8001E1C0, A(0), EB_VERIFY_LEN) { blt_hitProc_Star(GM_PASS); }
GM_HLE_INT (fn_8001E2E0, A(0), EB_VERIFY_LEN) { blt_hitProc_Shell(GM_PASS); }
GM_HLE_INT (fn_8001E400, A(0), EB_VERIFY_LEN) { blt_hitProc_YoshiBullet(GM_PASS); }
GM_HLE_INT (fn_8001E520, A(0), EB_VERIFY_LEN) { blt_hitProc_Reflect(GM_PASS); }
GM_HLE_VOID(fn_8001E5A0, A(0), EB_VERIFY_LEN) { blt_setEatTongue(GM_PASS); }
GM_HLE_INT (fn_8001E600, A(0), EB_VERIFY_LEN) { blt_setEatSpitOut(GM_PASS); }
GM_HLE_VOID(fn_8001E6E0, A(0), EB_VERIFY_LEN) { blt_setSpitOutMove(GM_PASS); }
GM_HLE_INT (fn_8001E6F0, A(0), EB_VERIFY_LEN) { blt_1e6f0(GM_PASS); }
GM_HLE_VOID(fn_8001E790, A(0), EB_VERIFY_LEN) { blt_waterSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_8001E850, A(0), EB_VERIFY_LEN) { blt_1e850(GM_PASS); }
GM_HLE_VOID(fn_8001E870, A(0), EB_VERIFY_LEN) { blt_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_8001E880, A(0), EB_VERIFY_LEN) { blt_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_8001E890, A(0), EB_VERIFY_LEN) { blt_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_8001E8C0, A(0), EB_VERIFY_LEN) { blt_initializeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_8001E8D0, A(0), EB_VERIFY_LEN) { blt_finalizeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_8001E8E0, A(0), EB_VERIFY_LEN) { blt_executeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_8001E8F0, A(0), EB_VERIFY_LEN) { blt_initializeState_SpiteMove(GM_PASS); }
GM_HLE_VOID(fn_8001E900, A(0), EB_VERIFY_LEN) { blt_finalizeState_SpiteMove(GM_PASS); }
GM_HLE_VOID(fn_8001E910, A(0), EB_VERIFY_LEN) { blt_executeState_SpiteMove(GM_PASS); }
GM_HLE_VOID(fn_8001E980, A(0), EB_VERIFY_LEN) { blt_spitRoll(GM_PASS); }
GM_HLE_VOID(fn_8001E990, A(0), EB_VERIFY_LEN) { blt_moveSE(GM_PASS); }
GM_HLE_VOID(fn_8001E9A0, A(0), EB_VERIFY_LEN) { blt_initializeState_Reflect(GM_PASS); }
GM_HLE_VOID(fn_8001E9B0, A(0), EB_VERIFY_LEN) { blt_finalizeState_Reflect(GM_PASS); }
GM_HLE_VOID(fn_8001E9C0, A(0), EB_VERIFY_LEN) { blt_executeState_Reflect(GM_PASS); }
GM_HLE_VOID(fn_8001EA00, A(0), EB_VERIFY_LEN) { blt_initializeState_HitReflect(GM_PASS); }
GM_HLE_VOID(fn_8001EA10, A(0), EB_VERIFY_LEN) { blt_finalizeState_HitReflect(GM_PASS); }
GM_HLE_VOID(fn_8001EA20, A(0), EB_VERIFY_LEN) { blt_executeState_HitReflect(GM_PASS); }
GM_HLE_VOID(fn_8001EA70, A(0), EB_VERIFY_LEN) { blt_deadRoll(GM_PASS); }
GM_HLE_VOID(fn_8001EAB0, A(0), EB_VERIFY_LEN) { blt_initializeState_HitStar(GM_PASS); }
GM_HLE_VOID(fn_8001EAC0, A(0), EB_VERIFY_LEN) { blt_finalizeState_HitStar(GM_PASS); }
GM_HLE_VOID(fn_8001EAD0, A(0), EB_VERIFY_LEN) { blt_executeState_HitStar(GM_PASS); }
GM_HLE_VOID(fn_8001EB20, A(0), EB_VERIFY_LEN) { blt_initializeState_HitShell(GM_PASS); }
GM_HLE_VOID(fn_8001EB30, A(0), EB_VERIFY_LEN) { blt_finalizeState_HitShell(GM_PASS); }
GM_HLE_VOID(fn_8001EB40, A(0), EB_VERIFY_LEN) { blt_executeState_HitShell(GM_PASS); }
GM_HLE_VOID(fn_8001EB90, A(0), EB_VERIFY_LEN) { blt_initializeState_HitYoshiBullet(GM_PASS); }
GM_HLE_VOID(fn_8001EBA0, A(0), EB_VERIFY_LEN) { blt_finalizeState_HitYoshiBullet(GM_PASS); }
GM_HLE_VOID(fn_8001EBB0, A(0), EB_VERIFY_LEN) { blt_executeState_HitYoshiBullet(GM_PASS); }
GM_HLE_INT (fn_8001EC00, A(0), EB_VERIFY_LEN) { blt_dtor(GM_PASS); }
GM_HLE_VOID(fn_8001EC70, A(0), EB_VERIFY_LEN) { blt_sinit(GM_PASS); }
GM_HLE_INT (fn_8001F6C0, A(0), EB_VERIFY_LEN) { ens_1f6c0(GM_PASS); }
GM_HLE_VOID(fn_8001F740, A(0), EB_VERIFY_LEN) { ens_1f740(GM_PASS); }
GM_HLE_VOID(fn_8001F800, A(0), EB_VERIFY_LEN) { ens_1f800(GM_PASS); }
GM_HLE_INT (fn_8001F890, A(0), EB_VERIFY_LEN) { ens_1f890(GM_PASS); }
GM_HLE_VOID(fn_8001F8A0, A(0), EB_VERIFY_LEN) { ens_1f8a0(GM_PASS); }
GM_HLE_INT (fn_8001F900, A(0), EB_VERIFY_LEN) { ens_create(GM_PASS); }
GM_HLE_VOID(fn_8001FA40, A(0), EB_VERIFY_LEN) { ens_1fa40(GM_PASS); }
GM_HLE_VOID(fn_8001FA50, A(0), EB_VERIFY_LEN) { ens_1fa50(GM_PASS); }
GM_HLE_VOID(fn_8001FA60, A(0), EB_VERIFY_LEN) { ens_1fa60(GM_PASS); }
GM_HLE_VOID(fn_8001FA70, A(0), EB_VERIFY_LEN) { ens_1fa70(GM_PASS); }
GM_HLE_INT (fn_8001FC50, A(0), EB_VERIFY_LEN) { ens_execute(GM_PASS); }
GM_HLE_INT (fn_8001FCA0, A(0), EB_VERIFY_LEN) { ens_draw(GM_PASS); }
GM_HLE_VOID(fn_8001FCD0, A(0), EB_VERIFY_LEN) { ens_deleteReady(GM_PASS); }
GM_HLE_INT (fn_8001FCE0, A(0), EB_VERIFY_LEN) { ens_doDelete(GM_PASS); }
GM_HLE_VOID(fn_8001FD40, A(0), EB_VERIFY_LEN) { ens_1fd40(GM_PASS); }
GM_HLE_VOID(fn_8001FE40, A(0), EB_VERIFY_LEN) { ens_1fe40(GM_PASS); }
GM_HLE_INT (fn_8001FE50, A(0), EB_VERIFY_LEN) { ens_PlDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_8001FE60, A(0), EB_VERIFY_LEN) { ens_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_8001FE80, A(0), EB_VERIFY_LEN) { ens_EtcDamageCheck(GM_PASS); }
GM_HLE_INT (fn_8001FF30, A(0), EB_VERIFY_LEN) { ens_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_8001FF60, A(0), EB_VERIFY_LEN) { ens_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_8001FF90, A(0), EB_VERIFY_LEN) { ens_1ff90(GM_PASS); }
GM_HLE_INT (fn_80020000, A(0), EB_VERIFY_LEN) { ens_20000(GM_PASS); }
GM_HLE_VOID(fn_80020020, A(0), EB_VERIFY_LEN) { ens_20020(GM_PASS); }
GM_HLE_VOID(fn_80020070, A(0), EB_VERIFY_LEN) { ens_20070(GM_PASS); }
GM_HLE_INT (fn_80020100, A(0), EB_VERIFY_LEN) { ens_20100(GM_PASS); }
GM_HLE_VOID(fn_80020390, A(0), EB_VERIFY_LEN) { ens_20390(GM_PASS); }
GM_HLE_VOID(fn_800203A0, A(0), EB_VERIFY_LEN) { ens_203a0(GM_PASS); }
GM_HLE_VOID(fn_800203B0, A(0), EB_VERIFY_LEN) { ens_203b0(GM_PASS); }
GM_HLE_VOID(fn_800203C0, A(0), EB_VERIFY_LEN) { ens_203c0(GM_PASS); }
GM_HLE_VOID(fn_80020440, A(0), EB_VERIFY_LEN) { ens_20440(GM_PASS); }
GM_HLE_VOID(fn_800204D0, A(0), EB_VERIFY_LEN) { ens_204d0(GM_PASS); }
GM_HLE_VOID(fn_800204F0, A(0), EB_VERIFY_LEN) { ens_204f0(GM_PASS); }
GM_HLE_VOID(fn_80020530, A(0), EB_VERIFY_LEN) { ens_20530(GM_PASS); }
GM_HLE_VOID(fn_80020570, A(0), EB_VERIFY_LEN) { ens_20570(GM_PASS); }
GM_HLE_VOID(fn_800205B0, A(0), EB_VERIFY_LEN) { ens_205b0(GM_PASS); }
GM_HLE_VOID(fn_80020600, A(0), EB_VERIFY_LEN) { ens_20600(GM_PASS); }
GM_HLE_VOID(fn_80020640, A(0), EB_VERIFY_LEN) { ens_20640(GM_PASS); }
GM_HLE_INT (fn_800206E0, A(0), EB_VERIFY_LEN) { ens_YoshiDamageCheck(GM_PASS); }
GM_HLE_INT (fn_800206F0, A(0), EB_VERIFY_LEN) { ens_EnDamageCheck(GM_PASS); }
GM_HLE_INT (fn_80020700, A(0), EB_VERIFY_LEN) { ens_dtor(GM_PASS); }
GM_HLE_VOID(fn_800207A0, A(0), EB_VERIFY_LEN) { ens_sinit(GM_PASS); }
GM_HLE_VOID(fn_80020800, A(0), EB_VERIFY_LEN) { blk_20800(GM_PASS); }
GM_HLE_INT (fn_80020850, A(0), EB_VERIFY_LEN) { blk_20850(GM_PASS); }
GM_HLE_VOID(fn_80020890, A(0), EB_VERIFY_LEN) { blk_20890(GM_PASS); }
GM_HLE_INT (fn_800208B0, A(0), EB_VERIFY_LEN) { blk_208b0(GM_PASS); }
GM_HLE_INT (fn_800208C0, A(0), EB_VERIFY_LEN) { blk_208c0(GM_PASS); }
GM_HLE_INT (fn_800208D0, A(0), EB_VERIFY_LEN) { blk_208d0(GM_PASS); }
GM_HLE_INT (fn_800208E0, A(0), EB_VERIFY_LEN) { blk_208e0(GM_PASS); }
GM_HLE_INT (fn_800208F0, A(0), EB_VERIFY_LEN) { blk_208f0(GM_PASS); }
GM_HLE_INT (fn_80020900, A(0), EB_VERIFY_LEN) { blk_20900(GM_PASS); }
GM_HLE_VOID(fn_80020910, A(0), EB_VERIFY_LEN) { blk_20910(GM_PASS); }
GM_HLE_INT (fn_80020AA0, A(0), EB_VERIFY_LEN) { blk_20aa0(GM_PASS); }
GM_HLE_INT (isItemKinopio__10daPlBase_cFv, A(0), EB_VERIFY_LEN) { blk_isItemKinopio(GM_PASS); }
GM_HLE_VOID(OPhysicsCallback1__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_OPhysicsCallback1(GM_PASS); }
GM_HLE_VOID(fn_80020D60, A(0), EB_VERIFY_LEN) { blk_20d60(GM_PASS); }
GM_HLE_VOID(OPhysicsCallback2__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_OPhysicsCallback2(GM_PASS); }
GM_HLE_VOID(fn_80020EA0, A(0), EB_VERIFY_LEN) { blk_20ea0(GM_PASS); }
GM_HLE_VOID(fn_80020ED0, A(0), EB_VERIFY_LEN) { blk_20ed0(GM_PASS); }
GM_HLE_INT (fn_80020F40, A(0), EB_VERIFY_LEN) { blk_20f40(GM_PASS); }
GM_HLE_VOID(OPhysicsCallback3__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_OPhysicsCallback3(GM_PASS); }
GM_HLE_VOID(fn_800210F0, A(0), EB_VERIFY_LEN) { blk_210f0(GM_PASS); }
GM_HLE_VOID(fn_80021100, A(0), EB_VERIFY_LEN) { blk_21100(GM_PASS); }
GM_HLE_VOID(fn_80021140, A(0), EB_VERIFY_LEN) { blk_21140(GM_PASS); }
GM_HLE_VOID(fn_80021150, A(0), EB_VERIFY_LEN) { blk_21150(GM_PASS); }
GM_HLE_VOID(fn_80021160, A(0), EB_VERIFY_LEN) { blk_21160(GM_PASS); }
GM_HLE_INT (PhysicsCallback2__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_PhysicsCallback2(GM_PASS); }
GM_HLE_INT (PhysicsCallback1__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_PhysicsCallback1(GM_PASS); }
GM_HLE_INT (PhysicsCallback3__15daEnBlockMain_c, A(0), EB_VERIFY_LEN) { blk_PhysicsCallback3(GM_PASS); }
GM_HLE_VOID(fn_800211B0, A(0), EB_VERIFY_LEN) { blk_211b0(GM_PASS); }
GM_HLE_VOID(fn_80021280, A(0), EB_VERIFY_LEN) { blk_21280(GM_PASS); }
GM_HLE_INT (blockResult__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_blockResult(GM_PASS); }
GM_HLE_VOID(fn_80021470, A(0), EB_VERIFY_LEN) { blk_21470(GM_PASS); }
GM_HLE_VOID(fn_800214F0, A(0), EB_VERIFY_LEN) { blk_214f0(GM_PASS); }
GM_HLE_VOID(fn_80021580, A(0), EB_VERIFY_LEN) { blk_21580(GM_PASS); }
GM_HLE_VOID(fn_80021600, A(0), EB_VERIFY_LEN) { blk_21600(GM_PASS); }
GM_HLE_VOID(blockInit__15daEnBlockMain_cFf, A(0), EB_VERIFY_LEN) { blk_blockInit(GM_PASS); }
GM_HLE_VOID(fn_80021740, A(0), EB_VERIFY_LEN) { blk_21740(GM_PASS); }
GM_HLE_INT (fn_80021780, A(0), EB_VERIFY_LEN) { blk_21780(GM_PASS); }
GM_HLE_VOID(blockUpdate__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_blockUpdate(GM_PASS); }
GM_HLE_VOID(fn_800217F0, A(0), EB_VERIFY_LEN) { blk_217f0(GM_PASS); }
GM_HLE_VOID(fn_80021910, A(0), EB_VERIFY_LEN) { blk_21910(GM_PASS); }
GM_HLE_VOID(fn_80021A20, A(0), EB_VERIFY_LEN) { blk_21a20(GM_PASS); }
GM_HLE_VOID(fn_80021AB0, A(0), EB_VERIFY_LEN) { blk_21ab0(GM_PASS); }
GM_HLE_VOID(fn_80021B30, A(0), EB_VERIFY_LEN) { blk_21b30(GM_PASS); }
GM_HLE_VOID(fn_80021BD0, A(0), EB_VERIFY_LEN) { blk_21bd0(GM_PASS); }
GM_HLE_VOID(fn_80021C80, A(0), EB_VERIFY_LEN) { blk_21c80(GM_PASS); }
GM_HLE_VOID(fn_80021EA0, A(0), EB_VERIFY_LEN) { blk_21ea0(GM_PASS); }
GM_HLE_VOID(fn_80021F50, A(0), EB_VERIFY_LEN) { blk_21f50(GM_PASS); }
GM_HLE_VOID(fn_80022080, A(0), EB_VERIFY_LEN) { blk_22080(GM_PASS); }
GM_HLE_VOID(fn_80022100, A(0), EB_VERIFY_LEN) { blk_22100(GM_PASS); }
GM_HLE_INT (isStar__10daPlBase_cCFv, A(0), EB_VERIFY_LEN) { blk_isStar(GM_PASS); }
GM_HLE_INT (fn_80022180, A(0), EB_VERIFY_LEN) { blk_22180(GM_PASS); }
GM_HLE_VOID(fn_800221E0, A(0), EB_VERIFY_LEN) { blk_221e0(GM_PASS); }
GM_HLE_INT (fn_80022370, A(0), EB_VERIFY_LEN) { blk_22370(GM_PASS); }
GM_HLE_INT (fn_80022390, A(0), EB_VERIFY_LEN) { blk_22390(GM_PASS); }
GM_HLE_VOID(fn_800223C0, A(0), EB_VERIFY_LEN) { blk_223c0(GM_PASS); }
GM_HLE_VOID(fn_80022490, A(0), EB_VERIFY_LEN) { blk_22490(GM_PASS); }
GM_HLE_VOID(fn_80022600, A(0), EB_VERIFY_LEN) { blk_22600(GM_PASS); }
GM_HLE_VOID(fn_800226D0, A(0), EB_VERIFY_LEN) { blk_226d0(GM_PASS); }
GM_HLE_INT (fn_80022770, A(0), EB_VERIFY_LEN) { blk_22770(GM_PASS); }
GM_HLE_VOID(fn_80022780, A(0), EB_VERIFY_LEN) { blk_22780(GM_PASS); }
GM_HLE_VOID(fn_80022810, A(0), EB_VERIFY_LEN) { blk_22810(GM_PASS); }
GM_HLE_VOID(fn_80022B10, A(0), EB_VERIFY_LEN) { blk_22b10(GM_PASS); }
GM_HLE_VOID(updateScale__15daEnBlockMain_cFb, A(0), EB_VERIFY_LEN) { blk_updateScale(GM_PASS); }
GM_HLE_VOID(upMove_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_Begin(GM_PASS); }
GM_HLE_VOID(calledWhenUpMoveBegins__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenUpMoveBegins(GM_PASS); }
GM_HLE_VOID(upMove_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_End(GM_PASS); }
GM_HLE_VOID(upMove_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenUpMoveExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenUpMoveExecutes(GM_PASS); }
GM_HLE_VOID(downMove_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_Begin(GM_PASS); }
GM_HLE_VOID(calledWhenDownMoveBegins__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenDownMoveBegins(GM_PASS); }
GM_HLE_VOID(downMove_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_End(GM_PASS); }
GM_HLE_VOID(downMove_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenDownMoveExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenDownMoveExecutes(GM_PASS); }
GM_HLE_VOID(downMoveEnd_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMoveEnd_Begin(GM_PASS); }
GM_HLE_VOID(downMoveEnd_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMoveEnd_End(GM_PASS); }
GM_HLE_VOID(downMoveEnd_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMoveEnd_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenDownMoveEndExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenDownMoveEndExecutes(GM_PASS); }
GM_HLE_VOID(upMove_Diff_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_Diff_Begin(GM_PASS); }
GM_HLE_VOID(upMove_Diff_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_Diff_End(GM_PASS); }
GM_HLE_VOID(upMove_Diff_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_upMove_Diff_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenUpMoveDiffExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenUpMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(downMove_Diff_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_Diff_Begin(GM_PASS); }
GM_HLE_VOID(downMove_Diff_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_Diff_End(GM_PASS); }
GM_HLE_VOID(downMove_Diff_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_Diff_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenDownMoveDiffExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenDownMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(downMove_DiffEnd_Begin__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_DiffEnd_Begin(GM_PASS); }
GM_HLE_VOID(downMove_DiffEnd_End__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_DiffEnd_End(GM_PASS); }
GM_HLE_VOID(downMove_DiffEnd_Execute__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_downMove_DiffEnd_Execute(GM_PASS); }
GM_HLE_VOID(calledWhenDownMoveDiffEndExecutes__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_calledWhenDownMoveDiffEndExecutes(GM_PASS); }
GM_HLE_INT (__dt__15daEnBlockMain_cFv, A(0), EB_VERIFY_LEN) { blk_dtor(GM_PASS); }
GM_HLE_VOID(fn_800233B0, A(0), EB_VERIFY_LEN) { blk_sinit(GM_PASS); }
GM_HLE_INT (fn_80023C60, A(0), EB_VERIFY_LEN) { bros_23c60(GM_PASS); }
GM_HLE_INT (fn_80023C70, A(0), EB_VERIFY_LEN) { bros_23c70(GM_PASS); }
GM_HLE_INT (fn_80023C80, A(0), EB_VERIFY_LEN) { bros_23c80(GM_PASS); }
GM_HLE_INT (fn_80023C90, A(0), EB_VERIFY_LEN) { bros_23c90(GM_PASS); }
GM_HLE_INT (fn_80023CA0, A(0), EB_VERIFY_LEN) { bros_23ca0(GM_PASS); }
GM_HLE_INT (fn_80023CB0, A(0), EB_VERIFY_LEN) { bros_23cb0(GM_PASS); }
GM_HLE_INT (fn_80023CC0, A(0), EB_VERIFY_LEN) { bros_create(GM_PASS); }
GM_HLE_INT (fn_80023F10, A(0), EB_VERIFY_LEN) { bros_23f10(GM_PASS); }
GM_HLE_VOID(fn_80023F20, A(0), EB_VERIFY_LEN) { bros_23f20(GM_PASS); }
GM_HLE_VOID(fn_80023F30, A(0), EB_VERIFY_LEN) { bros_23f30(GM_PASS); }
GM_HLE_VOID(fn_80023F40, A(0), EB_VERIFY_LEN) { bros_23f40(GM_PASS); }
GM_HLE_VOID(fn_80023F50, A(0), EB_VERIFY_LEN) { bros_23f50(GM_PASS); }
GM_HLE_VOID(fn_80023F60, A(0), EB_VERIFY_LEN) { bros_23f60(GM_PASS); }
GM_HLE_VOID(fn_80023F70, A(0), EB_VERIFY_LEN) { bros_23f70(GM_PASS); }
GM_HLE_VOID(fn_80023F80, A(0), EB_VERIFY_LEN) { bros_23f80(GM_PASS); }
GM_HLE_INT (fn_800240B0, A(0), EB_VERIFY_LEN) { bros_execute(GM_PASS); }
GM_HLE_INT (fn_80024120, A(0), EB_VERIFY_LEN) { bros_draw(GM_PASS); }
GM_HLE_INT (fn_80024150, A(0), EB_VERIFY_LEN) { bros_doDelete(GM_PASS); }
GM_HLE_VOID(fn_80024180, A(0), EB_VERIFY_LEN) { bros_24180(GM_PASS); }
GM_HLE_VOID(fn_80024190, A(0), EB_VERIFY_LEN) { bros_24190(GM_PASS); }
GM_HLE_VOID(fn_800242C0, A(0), EB_VERIFY_LEN) { bros_242c0(GM_PASS); }
GM_HLE_VOID(fn_80024340, A(0), EB_VERIFY_LEN) { bros_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_80024440, A(0), EB_VERIFY_LEN) { bros_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_800244D0, A(0), EB_VERIFY_LEN) { bros_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_80024570, A(0), EB_VERIFY_LEN) { bros_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_80024580, A(0), EB_VERIFY_LEN) { bros_returnState_Ice(GM_PASS); }
GM_HLE_VOID(fn_800245A0, A(0), EB_VERIFY_LEN) { bros_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_80024720, A(0), EB_VERIFY_LEN) { bros_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_800248C0, A(0), EB_VERIFY_LEN) { bros_hitCallback_YoshiBullet(GM_PASS); }
GM_HLE_VOID(fn_80024A70, A(0), EB_VERIFY_LEN) { bros_setDamage(GM_PASS); }
GM_HLE_INT (fn_80024B10, A(0), EB_VERIFY_LEN) { bros_createIceActor(GM_PASS); }
GM_HLE_INT (fn_80024C60, A(0), EB_VERIFY_LEN) { bros_24c60(GM_PASS); }
GM_HLE_VOID(fn_80024CF0, A(0), EB_VERIFY_LEN) { bros_24cf0(GM_PASS); }
GM_HLE_VOID(fn_80024DE0, A(0), EB_VERIFY_LEN) { bros_24de0(GM_PASS); }
GM_HLE_VOID(fn_80024E80, A(0), EB_VERIFY_LEN) { bros_24e80(GM_PASS); }
GM_HLE_VOID(fn_80024F10, A(0), EB_VERIFY_LEN) { bros_24f10(GM_PASS); }
GM_HLE_VOID(fn_80024F40, A(0), EB_VERIFY_LEN) { bros_24f40(GM_PASS); }
GM_HLE_VOID(fn_80024F50, A(0), EB_VERIFY_LEN) { bros_24f50(GM_PASS); }
GM_HLE_VOID(fn_80024F60, A(0), EB_VERIFY_LEN) { bros_24f60(GM_PASS); }
GM_HLE_VOID(fn_80025010, A(0), EB_VERIFY_LEN) { bros_25010(GM_PASS); }
GM_HLE_VOID(fn_80025020, A(0), EB_VERIFY_LEN) { bros_25020(GM_PASS); }
GM_HLE_VOID(fn_80025030, A(0), EB_VERIFY_LEN) { bros_25030(GM_PASS); }
GM_HLE_VOID(fn_80025200, A(0), EB_VERIFY_LEN) { bros_25200(GM_PASS); }
GM_HLE_VOID(fn_80025260, A(0), EB_VERIFY_LEN) { bros_25260(GM_PASS); }
GM_HLE_INT (fn_80025270, A(0), EB_VERIFY_LEN) { bros_25270(GM_PASS); }
GM_HLE_VOID(fn_80025280, A(0), EB_VERIFY_LEN) { bros_25280(GM_PASS); }
GM_HLE_VOID(fn_800252A0, A(0), EB_VERIFY_LEN) { bros_252a0(GM_PASS); }
GM_HLE_VOID(fn_800252E0, A(0), EB_VERIFY_LEN) { bros_252e0(GM_PASS); }
GM_HLE_VOID(fn_800252F0, A(0), EB_VERIFY_LEN) { bros_252f0(GM_PASS); }
GM_HLE_INT (fn_800254F0, A(0), EB_VERIFY_LEN) { bros_254f0(GM_PASS); }
GM_HLE_VOID(fn_80025500, A(0), EB_VERIFY_LEN) { bros_25500(GM_PASS); }
GM_HLE_VOID(fn_80025510, A(0), EB_VERIFY_LEN) { bros_25510(GM_PASS); }
GM_HLE_VOID(fn_80025520, A(0), EB_VERIFY_LEN) { bros_25520(GM_PASS); }
GM_HLE_VOID(fn_80025530, A(0), EB_VERIFY_LEN) { bros_25530(GM_PASS); }
GM_HLE_VOID(fn_80025540, A(0), EB_VERIFY_LEN) { bros_25540(GM_PASS); }
GM_HLE_VOID(fn_80025550, A(0), EB_VERIFY_LEN) { bros_25550(GM_PASS); }
GM_HLE_VOID(fn_800255A0, A(0), EB_VERIFY_LEN) { bros_255a0(GM_PASS); }
GM_HLE_VOID(fn_800255B0, A(0), EB_VERIFY_LEN) { bros_255b0(GM_PASS); }
GM_HLE_VOID(fn_800256C0, A(0), EB_VERIFY_LEN) { bros_256c0(GM_PASS); }
GM_HLE_VOID(fn_800256D0, A(0), EB_VERIFY_LEN) { bros_256d0(GM_PASS); }
GM_HLE_VOID(fn_800256E0, A(0), EB_VERIFY_LEN) { bros_256e0(GM_PASS); }
GM_HLE_VOID(fn_800257A0, A(0), EB_VERIFY_LEN) { bros_257a0(GM_PASS); }
GM_HLE_VOID(fn_800257F0, A(0), EB_VERIFY_LEN) { bros_257f0(GM_PASS); }
GM_HLE_VOID(fn_80025800, A(0), EB_VERIFY_LEN) { bros_25800(GM_PASS); }
GM_HLE_VOID(fn_80025A00, A(0), EB_VERIFY_LEN) { bros_25a00(GM_PASS); }
GM_HLE_VOID(fn_80025AC0, A(0), EB_VERIFY_LEN) { bros_25ac0(GM_PASS); }
GM_HLE_VOID(fn_80025AD0, A(0), EB_VERIFY_LEN) { bros_25ad0(GM_PASS); }
GM_HLE_VOID(fn_80025B80, A(0), EB_VERIFY_LEN) { bros_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_80025BC0, A(0), EB_VERIFY_LEN) { bros_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_80025BD0, A(0), EB_VERIFY_LEN) { bros_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_80025C40, A(0), EB_VERIFY_LEN) { bros_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_80025C80, A(0), EB_VERIFY_LEN) { bros_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_80025C90, A(0), EB_VERIFY_LEN) { bros_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_80025D20, A(0), EB_VERIFY_LEN) { bros_25d20(GM_PASS); }
GM_HLE_VOID(fn_80025E20, A(0), EB_VERIFY_LEN) { bros_25e20(GM_PASS); }
GM_HLE_INT (fn_80025E40, A(0), EB_VERIFY_LEN) { bros_25e40(GM_PASS); }
GM_HLE_VOID(fn_80025E50, A(0), EB_VERIFY_LEN) { bros_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_80025E90, A(0), EB_VERIFY_LEN) { bros_dtor(GM_PASS); }
GM_HLE_INT (__dt__Q23mEf3es2Fv, A(0), EB_VERIFY_LEN) { bros_dtor_25f60(GM_PASS); }
GM_HLE_INT (fn_80025FE0, A(0), EB_VERIFY_LEN) { bros_25fe0(GM_PASS); }
GM_HLE_INT (fn_80026040, A(0), EB_VERIFY_LEN) { bros_26040(GM_PASS); }
GM_HLE_INT (fn_80026080, A(0), EB_VERIFY_LEN) { bros_26080(GM_PASS); }
GM_HLE_VOID(fn_80026120, A(0), EB_VERIFY_LEN) { bros_26120(GM_PASS); }
GM_HLE_VOID(fn_80026130, A(0), EB_VERIFY_LEN) { bros_26130(GM_PASS); }
GM_HLE_VOID(fn_80026140, A(0), EB_VERIFY_LEN) { bros_sinit(GM_PASS); }
GM_HLE_INT (fn_800268B0, A(0), EB_VERIFY_LEN) { u267_268b0(GM_PASS); }
GM_HLE_INT (fn_800268C0, A(0), EB_VERIFY_LEN) { u267_268c0(GM_PASS); }
GM_HLE_INT (fn_80026BB0, A(0), EB_VERIFY_LEN) { carry_26bb0(GM_PASS); }
GM_HLE_INT (fn_80026BC0, A(0), EB_VERIFY_LEN) { carry_26bc0(GM_PASS); }
GM_HLE_INT (fn_80026C00, A(0), EB_VERIFY_LEN) { carry_26c00(GM_PASS); }
GM_HLE_VOID(fn_80026CA0, A(0), EB_VERIFY_LEN) { carry_26ca0(GM_PASS); }
GM_HLE_VOID(fn_80026D90, A(0), EB_VERIFY_LEN) { carry_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_80026DA0, A(0), EB_VERIFY_LEN) { carry_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_80026DB0, A(0), EB_VERIFY_LEN) { carry_executeState_Carry(GM_PASS); }
GM_HLE_INT (fn_80026DC0, A(0), EB_VERIFY_LEN) { carry_dtor(GM_PASS); }
GM_HLE_VOID(fn_80026E20, A(0), EB_VERIFY_LEN) { carry_sinit(GM_PASS); }
GM_HLE_VOID(fn_800272F0, A(0), EB_VERIFY_LEN) { bc_272f0(GM_PASS); }
GM_HLE_VOID(fn_80027310, A(0), EB_VERIFY_LEN) { bc_27310(GM_PASS); }
GM_HLE_VOID(fn_80027380, A(0), EB_VERIFY_LEN) { bc_27380(GM_PASS); }
GM_HLE_VOID(fn_800273F0, A(0), EB_VERIFY_LEN) { bc_273f0(GM_PASS); }
GM_HLE_VOID(fn_80027420, A(0), EB_VERIFY_LEN) { bc_27420(GM_PASS); }
GM_HLE_VOID(fn_80027470, A(0), EB_VERIFY_LEN) { bc_27470(GM_PASS); }
GM_HLE_VOID(fn_80027510, A(0), EB_VERIFY_LEN) { bc_27510(GM_PASS); }
GM_HLE_VOID(fn_800275F0, A(0), EB_VERIFY_LEN) { bc_275f0(GM_PASS); }
GM_HLE_VOID(fn_80027670, A(0), EB_VERIFY_LEN) { bc_beginFunsui(GM_PASS); }
GM_HLE_VOID(fn_80027690, A(0), EB_VERIFY_LEN) { bc_endFunsui(GM_PASS); }
GM_HLE_INT (fn_800276B0, A(0), EB_VERIFY_LEN) { bc_276b0(GM_PASS); }
GM_HLE_VOID(fn_80027710, A(0), EB_VERIFY_LEN) { bc_setWaterSpeed(GM_PASS); }
GM_HLE_VOID(fn_800277A0, A(0), EB_VERIFY_LEN) { bc_277a0(GM_PASS); }
GM_HLE_VOID(fn_800279F0, A(0), EB_VERIFY_LEN) { bc_279f0(GM_PASS); }
GM_HLE_VOID(fn_80027A60, A(0), EB_VERIFY_LEN) { bc_27a60(GM_PASS); }
GM_HLE_INT (fn_80027A70, A(0), EB_VERIFY_LEN) { bc_27a70(GM_PASS); }
GM_HLE_VOID(fn_80027B00, A(0), EB_VERIFY_LEN) { bc_27b00(GM_PASS); }
GM_HLE_VOID(fn_80027D00, A(0), EB_VERIFY_LEN) { bc_27d00(GM_PASS); }
GM_HLE_VOID(fn_80027D70, A(0), EB_VERIFY_LEN) { bc_27d70(GM_PASS); }
GM_HLE_VOID(fn_80027DD0, A(0), EB_VERIFY_LEN) { bc_27dd0(GM_PASS); }
GM_HLE_VOID(fn_80027E00, A(0), EB_VERIFY_LEN) { bc_27e00(GM_PASS); }
GM_HLE_INT (fn_80028070, A(0), EB_VERIFY_LEN) { bc_dtor(GM_PASS); }
GM_HLE_VOID(fn_80028150, A(0), EB_VERIFY_LEN) { bc_sinit(GM_PASS); }
#undef A

/* ---- the self-test (RT_GM_SELFTEST=enbase1): the 140 functions above that call nothing and touch no
 * globals, each against its PowerPC version, on a scratch object whose words are small numbers or
 * pointers back into it (the memory and the low addresses a small number reaches are compared and put
 * back). Run once, from the first dActor_c::finalUpdate call (0x8001D1B0). */
#define EB_SCRATCH          0x80380000u
#define EB_SCRATCH_LEN      0x2000
#define EB_S_PTR            (EB_SCRATCH + 0x1FF0)
#define EB_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define EB_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here) */
#define EB_LOWMEM_LEN       0x20000
static const gm_test_t eb_tests[] = {
    GM_TEST(fn_8001CC80, 0, ""), GM_TEST(onDraw__12daBossDemo_cFv, 0, ""), GM_TEST(willBeDeleted__12daBossDemo_cFv, 0, ""), GM_TEST(onDelete__12daBossDemo_cFv, 0, ""),
    GM_TEST(beginState_Ready__12daBossDemo_cFv, 0, ""), GM_TEST(endState_Ready__12daBossDemo_cFv, 0, ""), GM_TEST(fn_8001D030, 0, ""), GM_TEST(fn_8001D040, 0, ""),
    GM_TEST(fn_8001D050, 0, ""), GM_TEST(beginState_BattleStDemo__12daBossDemo_cFv, 0, ""), GM_TEST(endState_BattleStDemo__12daBossDemo_cFv, 0, ""), GM_TEST(executeState_BattleStDemo__12daBossDemo_cFv, 0, ""),
    GM_TEST(fn_8001D0F0, 0, ""), GM_TEST(endState_BattleIn__12daBossDemo_cFv, 0, ""), GM_TEST(fn_8001D170, 0, ""), GM_TEST(beginState_BattleEdDemo__12daBossDemo_cFv, 0, ""),
    GM_TEST(endState_BattleEdDemo__12daBossDemo_cFv, 0, ""), GM_TEST(executeState_BattleEdDemo__12daBossDemo_cFv, 0, ""), GM_TEST(_vf5C__8dActor_cFv, 0, ""), GM_TEST(_vf58__8dActor_cFv, 0, ""),
    GM_TEST(_vfB8__13dStageActor_cFv, 0, ""), GM_TEST(_vf7C__13dStageActor_cFv, 0, ""), GM_TEST(_vf74__13dStageActor_cFv, 0, ""), GM_TEST(_vf6C__13dStageActor_cFv, 0, ""),
    GM_TEST(_vf68__13dStageActor_cFv, 0, ""), GM_TEST(GXInitTexObjUserData, 0, "v"), GM_TEST(fn_8001D230, 0, ""), GM_TEST(fn_8001D240, 0, ""),
    GM_TEST(fn_8001D250, 0, ""), GM_TEST(fn_8001DB20, 0, ""), GM_TEST(fn_8001DB90, 0, ""), GM_TEST(fn_8001DD30, 0, ""),
    GM_TEST(fn_8001DD40, 0, ""), GM_TEST(fn_8001DDA0, 0, ""), GM_TEST(fn_8001E0A0, 0, ""), GM_TEST(fn_8001E150, 0, "Pv"),
    GM_TEST(fn_8001E6E0, 0, ""), GM_TEST(fn_8001E870, 0, ""), GM_TEST(fn_8001E880, 0, ""), GM_TEST(fn_8001E8C0, 0, ""),
    GM_TEST(fn_8001E8D0, 0, ""), GM_TEST(fn_8001E8E0, 0, ""), GM_TEST(fn_8001E8F0, 0, ""), GM_TEST(fn_8001E900, 0, ""),
    GM_TEST(fn_8001E980, 0, ""), GM_TEST(fn_8001E990, 0, ""), GM_TEST(fn_8001E9A0, 0, ""), GM_TEST(fn_8001E9B0, 0, ""),
    GM_TEST(fn_8001EA00, 0, ""), GM_TEST(fn_8001EA10, 0, ""), GM_TEST(fn_8001EA70, 0, ""), GM_TEST(fn_8001EAB0, 0, ""),
    GM_TEST(fn_8001EAC0, 0, ""), GM_TEST(fn_8001EB20, 0, ""), GM_TEST(fn_8001EB30, 0, ""), GM_TEST(fn_8001EB90, 0, ""),
    GM_TEST(fn_8001EBA0, 0, ""), GM_TEST(fn_8001F740, 0, "v"), GM_TEST(fn_8001F890, 0, ""), GM_TEST(fn_8001FA40, 0, ""),
    GM_TEST(fn_8001FA50, 0, ""), GM_TEST(fn_8001FA60, 0, ""), GM_TEST(fn_8001FCD0, 0, ""), GM_TEST(fn_8001FE40, 0, ""),
    GM_TEST(fn_8001FE50, 0, ""), GM_TEST(fn_80020020, 0, ""), GM_TEST(fn_80020390, 0, ""), GM_TEST(fn_800203A0, 0, ""),
    GM_TEST(fn_800203B0, 0, ""), GM_TEST(fn_800203C0, 0, "P"), GM_TEST(fn_800206E0, 0, ""), GM_TEST(fn_800206F0, 0, ""),
    GM_TEST(fn_80020800, 0, ""), GM_TEST(isItemKinopio__10daPlBase_cFv, 0, ""), GM_TEST(fn_80021100, 0, "vv"), GM_TEST(fn_80021140, 0, ""),
    GM_TEST(fn_80021150, 0, ""), GM_TEST(PhysicsCallback2__15daEnBlockMain_c, 0, ""), GM_TEST(PhysicsCallback1__15daEnBlockMain_c, 0, ""), GM_TEST(PhysicsCallback3__15daEnBlockMain_c, 0, ""),
    GM_TEST(blockResult__15daEnBlockMain_cFv, 0, ""), GM_TEST(blockInit__15daEnBlockMain_cFf, 0, ""), GM_TEST(blockUpdate__15daEnBlockMain_cFv, 0, ""), GM_TEST(isStar__10daPlBase_cCFv, 0, ""),
    GM_TEST(calledWhenUpMoveBegins__15daEnBlockMain_cFv, 0, ""), GM_TEST(upMove_End__15daEnBlockMain_cFv, 0, ""), GM_TEST(calledWhenUpMoveExecutes__15daEnBlockMain_cFv, 0, ""), GM_TEST(calledWhenDownMoveBegins__15daEnBlockMain_cFv, 0, ""),
    GM_TEST(downMove_End__15daEnBlockMain_cFv, 0, ""), GM_TEST(calledWhenDownMoveExecutes__15daEnBlockMain_cFv, 0, ""), GM_TEST(downMoveEnd_Begin__15daEnBlockMain_cFv, 0, ""), GM_TEST(downMoveEnd_End__15daEnBlockMain_cFv, 0, ""),
    GM_TEST(calledWhenDownMoveEndExecutes__15daEnBlockMain_cFv, 0, ""), GM_TEST(upMove_Diff_End__15daEnBlockMain_cFv, 0, ""), GM_TEST(calledWhenUpMoveDiffExecutes__15daEnBlockMain_cFv, 0, ""), GM_TEST(downMove_Diff_End__15daEnBlockMain_cFv, 0, ""),
    GM_TEST(calledWhenDownMoveDiffExecutes__15daEnBlockMain_cFv, 0, ""), GM_TEST(downMove_DiffEnd_Begin__15daEnBlockMain_cFv, 0, ""), GM_TEST(downMove_DiffEnd_End__15daEnBlockMain_cFv, 0, ""), GM_TEST(calledWhenDownMoveDiffEndExecutes__15daEnBlockMain_cFv, 0, ""),
    GM_TEST(fn_80023F10, 0, ""), GM_TEST(fn_80023F20, 0, ""), GM_TEST(fn_80023F30, 0, ""), GM_TEST(fn_80023F40, 0, ""),
    GM_TEST(fn_80023F50, 0, ""), GM_TEST(fn_80023F60, 0, ""), GM_TEST(fn_80023F70, 0, ""), GM_TEST(fn_80024180, 0, ""),
    GM_TEST(fn_80025010, 0, ""), GM_TEST(fn_80025020, 0, ""), GM_TEST(fn_80025260, 0, ""), GM_TEST(fn_80025270, 0, ""),
    GM_TEST(fn_800252E0, 0, ""), GM_TEST(fn_800254F0, 0, ""), GM_TEST(fn_80025500, 0, ""), GM_TEST(fn_80025510, 0, ""),
    GM_TEST(fn_80025520, 0, ""), GM_TEST(fn_80025530, 0, ""), GM_TEST(fn_80025540, 0, ""), GM_TEST(fn_800255A0, 0, ""),
    GM_TEST(fn_800256D0, 0, ""), GM_TEST(fn_800257F0, 0, ""), GM_TEST(fn_80025AC0, 0, ""), GM_TEST(fn_80025BC0, 0, ""),
    GM_TEST(fn_80025C80, 0, ""), GM_TEST(fn_80025E20, 0, ""), GM_TEST(fn_80025E40, 0, ""), GM_TEST(fn_80026120, 0, ""),
    GM_TEST(fn_80026130, 0, ""), GM_TEST(fn_80026BC0, 0, ""), GM_TEST(fn_80026D90, 0, ""), GM_TEST(fn_80026DA0, 0, ""),
    GM_TEST(fn_80026DB0, 0, ""), GM_TEST(fn_800272F0, 0, ""), GM_TEST(fn_800273F0, 0, ""), GM_TEST(fn_80027670, 0, ""),
    GM_TEST(fn_80027690, 0, ""), GM_TEST(fn_80027710, 0, ""), GM_TEST(fn_80027A60, 0, ""), GM_TEST(fn_80027DD0, 0, ""),
};
static void eb_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < EB_SCRATCH_LEN; a += 4)
        gm_set_u32(EB_SCRATCH + a, gm_rand() % 2 ? EB_SCRATCH + (gm_rand() % EB_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    for (int i = 0; i < 32; i++) ctx->f[i].d = (double)(int32_t)(gm_rand() % 2001 - 1000) / 8.0;
}
static uint32_t eb_arg(char k) {
    if (k == 'P') return EB_S_PTR;
    return 0xDEADBEEFu;
}
static void eb_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("enbase1")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { EB_SCRATCH, EB_SCRATCH_LEN, EB_LOWMEM, EB_LOWMEM_LEN };
    const gm_selftest_t t = { "enbase1", eb_tests, (int)(sizeof eb_tests / sizeof *eb_tests), 300, r, 2, eb_randomize, eb_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

