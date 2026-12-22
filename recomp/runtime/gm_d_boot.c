/* gm_d_boot.c - the boot scene and the system managers around it, the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-boot.md):
 *   - dScBoot_c (BOOT, the boot scene: the strap screen, the controller information, the save file
 *     checks and their error windows; 24 states) and its unit: E2 0x8015B930-0x8015F130;
 *   - dReset::Manage_c (soft reset / power off), dDvdErr_c (the disc error screen), dRomFontMgr_c
 *     (the ROM font loader thread): 0x80106DD0-0x80108F10;
 *   - dHbm::Manage_c (the HOME Menu's driver: it loads, runs and draws Nintendo's HOME Button Menu
 *     library, which the port replaces at its entry points): 0x80108F10-0x8010AF40;
 *   - m3d::anmChr_c's unit (by use) and the unit after it, dWmActor_c's rest: 0x800F1920-0x800F2AF0;
 *   - dfukidashiManager_c's unit static init (0x801573B0).
 * The functions that were transliterated in gm_pf_family.c (88: dScBoot_c's unit and the
 * fukidashi static init) and the ones that were recompiled only (220) moved here.
 *
 * Names: the symbol map's (config/symbols.txt) and the mangled names where the recompiler has
 * them; dScBoot_c's state functions from its state-ID table (0x803282E0: per state the finalize,
 * execute and initialize member pointers, the state names from the strings at 0x80328658), its
 * fBase_c virtuals from its vtable (0x80328180); the rest by address ("(by use)"), each with what
 * it calls. Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no gotos: the
 * dominator / post-dominator regions as if / else, the loops as while / for (;;) with break /
 * continue; a region reached from two branches is written out in both), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define LFD(n, a)   (ctx->f[n].u = ld64(base, (a)))             /* lfd: ps0 only */
#define STFD(a, n)  st64(base, (a), ctx->f[n].u)
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define BL_CTR(ra)  (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))   /* bctrl: a virtual call / a function pointer */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define D_800000F8                           0x800000F8u /* (by use) */
#define FN_80014200                          0x80014200u /* fn_80014200 */
#define FN_80014340                          0x80014340u /* fn_80014340 */
#define FN_8008F810                          0x8008F810u /* fn_8008F810 */
#define FN_800F2370                          0x800F2370u /* fn_800F2370 */
#define FN_800F26F0                          0x800F26F0u /* fn_800F26F0 */
#define FN_800F2AD0                          0x800F2AD0u /* fn_800F2AD0 */
#define FN_801072E0                          0x801072E0u /* fn_801072E0 */
#define FN_80108C00                          0x80108C00u /* fn_80108C00 */
#define FN_80108C30                          0x80108C30u /* fn_80108C30 */
#define FN_8015B960                          0x8015B960u /* fn_8015B960 */
#define FN_8015BD10                          0x8015BD10u /* fn_8015BD10 */
#define FN_8015F040                          0x8015F040u /* fn_8015F040 */
#define D_802F4A38                           0x802F4A38u /* (by use) */
#define D_802F4A80                           0x802F4A80u /* (by use) */
#define D_802F4AC8                           0x802F4AC8u /* (by use) */
#define D_802F4B00                           0x802F4B00u /* (by use) */
#define D_802F5A30                           0x802F5A30u /* (by use) */
#define D_802FEAF8                           0x802FEAF8u /* (by use) */
#define M3D_ANMCHR_C___VT                    0x80303408u /* __vt__Q23m3d8anmChr_c */
#define DINFO_C_M_STARTGAMEINFO              0x80315B90u /* m_startGameInfo__7dInfo_c */
#define D_8031BA48                           0x8031BA48u /* (by use) */
#define D_8031BBC8                           0x8031BBC8u /* (by use) */
#define D_8031BBF0                           0x8031BBF0u /* (by use) */
#define D_8031BC38                           0x8031BC38u /* (by use) */
#define D_80321BD8                           0x80321BD8u /* (by use) */
#define D_80321C20                           0x80321C20u /* (by use) */
#define D_80322130                           0x80322130u /* (by use) */
#define JUMPTABLE_803221D8                   0x803221D8u /* jumptable_803221D8 */
#define D_80322200                           0x80322200u /* (by use) */
#define D_8032220C                           0x8032220Cu /* (by use) */
#define D_80322218                           0x80322218u /* (by use) */
#define D_80322224                           0x80322224u /* (by use) */
#define D_80322230                           0x80322230u /* (by use) */
#define D_8032224C                           0x8032224Cu /* (by use) */
#define D_80322264                           0x80322264u /* (by use) */
#define D_8032227C                           0x8032227Cu /* (by use) */
#define D_8032229C                           0x8032229Cu /* (by use) */
#define D_80328090                           0x80328090u /* (by use) */
#define D_803280A0                           0x803280A0u /* (by use) */
#define D_803280D4                           0x803280D4u /* (by use) */
#define D_80328160                           0x80328160u /* (by use) */
#define D_80328170                           0x80328170u /* (by use) */
#define D_80328180                           0x80328180u /* (by use) */
#define D_803281D0                           0x803281D0u /* (by use) */
#define D_80328200                           0x80328200u /* (by use) */
#define D_80328230                           0x80328230u /* (by use) */
#define D_80328248                           0x80328248u /* (by use) */
#define D_803289E4                           0x803289E4u /* (by use) */
#define EGG_SCREEN_STVMODEINFO               0x803504E0u /* sTVModeInfo__Q23EGG6Screen */
#define D_80373C90                           0x80373C90u /* (by use) */
#define D_80373CA0                           0x80373CA0u /* (by use) */
#define D_80373CB0                           0x80373CB0u /* (by use) */
#define D_80374920                           0x80374920u /* (by use) */
#define D_80374950                           0x80374950u /* (by use) */
#define D_80374970                           0x80374970u /* (by use) */
#define D_80374980                           0x80374980u /* (by use) */
#define D_80374990                           0x80374990u /* (by use) */
#define D_803749A0                           0x803749A0u /* (by use) */
#define D_80376F78                           0x80376F78u /* (by use) */
#define D_803772F0                           0x803772F0u /* (by use) */
#define D_80377300                           0x80377300u /* (by use) */
#define D_80377358                           0x80377358u /* (by use) */
#define D_803773B0                           0x803773B0u /* (by use) */
#define D_80377408                           0x80377408u /* (by use) */
#define D_80377448                           0x80377448u /* (by use) */
#define D_80377488                           0x80377488u /* (by use) */
#define D_803774C8                           0x803774C8u /* (by use) */
#define D_80377508                           0x80377508u /* (by use) */
#define D_80377548                           0x80377548u /* (by use) */
#define D_80377588                           0x80377588u /* (by use) */
#define D_803775C8                           0x803775C8u /* (by use) */
#define D_80377608                           0x80377608u /* (by use) */
#define D_80377648                           0x80377648u /* (by use) */
#define D_80377688                           0x80377688u /* (by use) */
#define D_803776C8                           0x803776C8u /* (by use) */
#define D_80377708                           0x80377708u /* (by use) */
#define D_80377788                           0x80377788u /* (by use) */
#define D_80377808                           0x80377808u /* (by use) */
#define D_80377848                           0x80377848u /* (by use) */
#define D_80377888                           0x80377888u /* (by use) */
#define D_803778C8                           0x803778C8u /* (by use) */
#define D_80377908                           0x80377908u /* (by use) */
#define D_80377948                           0x80377948u /* (by use) */
#define D_80377988                           0x80377988u /* (by use) */
#define D_803779C8                           0x803779C8u /* (by use) */
#define D_80377C58                           0x80377C58u /* (by use) */
#define MPAD_G_CORE                          0x80377C88u /* g_core__4mPad */
#define D_80424558                           0x80424558u /* (by use) */
#define DREMOCONMNG_C_DCONNECT_C_M_ISBOOT    0x80427F70u /* m_isBoot__Q213dRemoconMng_c10dConnect_c */
#define D_80428732                           0x80428732u /* (by use) */
#define D_8042873C                           0x8042873Cu /* (by use) */
#define D_804288C0                           0x804288C0u /* (by use) */
#define D_804290A8                           0x804290A8u /* (by use) */
#define D_804290B0                           0x804290B0u /* (by use) */
#define D_804290B8                           0x804290B8u /* (by use) */
#define D_804290C0                           0x804290C0u /* (by use) */
#define D_804290C8                           0x804290C8u /* (by use) */
#define D_804290D0                           0x804290D0u /* (by use) */
#define D_804290D8                           0x804290D8u /* (by use) */
#define D_804290E0                           0x804290E0u /* (by use) */
#define D_804290E8                           0x804290E8u /* (by use) */
#define D_804290F0                           0x804290F0u /* (by use) */
#define D_804290F8                           0x804290F8u /* (by use) */
#define D_80429100                           0x80429100u /* (by use) */
#define D_80429108                           0x80429108u /* (by use) */
#define D_80429110                           0x80429110u /* (by use) */
#define D_80429118                           0x80429118u /* (by use) */
#define D_80429120                           0x80429120u /* (by use) */
#define D_80429128                           0x80429128u /* (by use) */
#define D_80429130                           0x80429130u /* (by use) */
#define D_80429138                           0x80429138u /* (by use) */
#define D_80429140                           0x80429140u /* (by use) */
#define D_80429148                           0x80429148u /* (by use) */
#define D_80429150                           0x80429150u /* (by use) */
#define D_80429158                           0x80429158u /* (by use) */
#define D_80429160                           0x80429160u /* (by use) */
#define D_80429168                           0x80429168u /* (by use) */
#define D_80429170                           0x80429170u /* (by use) */
#define D_80429178                           0x80429178u /* (by use) */
#define D_80429180                           0x80429180u /* (by use) */
#define D_80429188                           0x80429188u /* (by use) */
#define D_80429190                           0x80429190u /* (by use) */
#define D_80429194                           0x80429194u /* (by use) */
#define D_80429198                           0x80429198u /* (by use) */
#define D_8042919C                           0x8042919Cu /* (by use) */
#define D_804291A0                           0x804291A0u /* (by use) */
#define D_804291A4                           0x804291A4u /* (by use) */
#define D_804291A8                           0x804291A8u /* (by use) */
#define D_804291AC                           0x804291ACu /* (by use) */
#define D_804291B0                           0x804291B0u /* (by use) */
#define D_804291B4                           0x804291B4u /* (by use) */
#define D_804291B8                           0x804291B8u /* (by use) */
#define D_804291BC                           0x804291BCu /* (by use) */
#define D_804291C0                           0x804291C0u /* (by use) */
#define D_804291C4                           0x804291C4u /* (by use) */
#define D_804291C8                           0x804291C8u /* (by use) */
#define D_804291CC                           0x804291CCu /* (by use) */
#define D_804291D0                           0x804291D0u /* (by use) */
#define D_804291D8                           0x804291D8u /* (by use) */
#define D_804291E0                           0x804291E0u /* (by use) */
#define D_804293F8                           0x804293F8u /* (by use) */
#define D_80429400                           0x80429400u /* (by use) */
#define D_80429C30                           0x80429C30u /* (by use) */
#define D_80429C38                           0x80429C38u /* (by use) */
#define D_80429C40                           0x80429C40u /* (by use) */
#define D_80429C48                           0x80429C48u /* (by use) */
#define DGRAPH_C_MS_INSTANCE                 0x80429F58u /* ms_Instance__8dGraph_c */
#define DINFO_C_MGAMEFLAG                    0x80429F80u /* mGameFlag__7dInfo_c */
#define DNANDTHREAD_C_M_INSTANCE             0x80429FB8u /* m_instance__13dNandThread_c */
#define DREMOCONMNG_C_M_INSTANCE             0x8042A028u /* m_instance__13dRemoconMng_c */
#define DVDCLASS                             0x8042A038u /* DVDClass */
#define DSAVEMNG_C_M_INSTANCE                0x8042A040u /* m_instance__10dSaveMng_c */
#define EGGTSYSTEM_POINTER                   0x8042A08Cu /* EGGTSystem_Pointer */
#define D_8042A118                           0x8042A118u /* (by use) */
#define D_8042A120                           0x8042A120u /* (by use) */
#define D_8042A128                           0x8042A128u /* (by use) */
#define D_8042A225                           0x8042A225u /* (by use) */
#define D_8042A288                           0x8042A288u /* (by use) */
#define D_8042A290                           0x8042A290u /* (by use) */
#define DDVDERR_C_M_PINSTANCE                0x8042A298u /* m_pInstance__9dDvdErr_c */
#define D_8042A29C                           0x8042A29Cu /* (by use) */
#define D_8042A2A0                           0x8042A2A0u /* (by use) */
#define D_8042A2A8                           0x8042A2A8u /* (by use) */
#define D_8042A2AC                           0x8042A2ACu /* (by use) */
#define D_8042A2B0                           0x8042A2B0u /* (by use) */
#define D_8042A2B4                           0x8042A2B4u /* (by use) */
#define D_8042A2B8                           0x8042A2B8u /* (by use) */
#define D_8042A2B9                           0x8042A2B9u /* (by use) */
#define SELECTCURSORPOINTER                  0x8042A2C8u /* SelectCursorPointer */
#define DWARNINGMANAGER_C_M_INSTANCE         0x8042A2D8u /* m_instance__17dWarningManager_c */
#define DWARNINGMANAGER_C_M_WARNINGCHECK     0x8042A2DCu /* m_WarningCheck__17dWarningManager_c */
#define DWARNINGMANAGER_C_M_CREATED          0x8042A2DDu /* m_Created__17dWarningManager_c */
#define DWARNINGMANAGER_C_M_WARNINGFORBID    0x8042A2E0u /* m_WarningForbid__17dWarningManager_c */
#define D_8042A324                           0x8042A324u /* (by use) */
#define D_8042A340                           0x8042A340u /* (by use) */
#define D_8042A348                           0x8042A348u /* (by use) */
#define D_8042A350                           0x8042A350u /* (by use) */
#define D_8042A358                           0x8042A358u /* (by use) */
#define SOMEWIPECLASS                        0x8042A440u /* SomeWipeClass */
#define MPAD_G_CURRENTCORE                   0x8042A468u /* g_currentCore__4mPad */
#define MVIDEO_M_VIDEO                       0x8042A480u /* m_video__6mVideo */
#define SNDAUDIOMGR_SINSTANCE                0x8042A488u /* sInstance__11SndAudioMgr */
#define EGG_BASESYSTEM_MCONFIGDATA           0x8042AE48u /* mConfigData__Q23EGG10BaseSystem */
#define EGG_SCREEN_STVMODE                   0x8042AF08u /* sTVMode__Q23EGG6Screen */
#define D_8042C498                           0x8042C498u /* (by use) */
#define F_0__C49C                            0x8042C49Cu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_NORMAL_OFFSET_Y 0x8042C4A0u /* c_MARIO_NORMAL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4A4                            0x8042C4A4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_SUPER_OFFSET_Y 0x8042C4A8u /* c_MARIO_SUPER_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4AC                            0x8042C4ACu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_FIRE_OFFSET_Y 0x8042C4B0u /* c_MARIO_FIRE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4B4                            0x8042C4B4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_MAME_OFFSET_Y 0x8042C4B8u /* c_MARIO_MAME_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4BC                            0x8042C4BCu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_PROPEL_OFFSET_Y 0x8042C4C0u /* c_MARIO_PROPEL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4C4                            0x8042C4C4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_PENGUIN_OFFSET_Y 0x8042C4C8u /* c_MARIO_PENGUIN_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4CC                            0x8042C4CCu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_MARIO_ICE_OFFSET_Y 0x8042C4D0u /* c_MARIO_ICE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4D4                            0x8042C4D4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_NORMAL_OFFSET_Y 0x8042C4D8u /* c_LUIGI_NORMAL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4DC                            0x8042C4DCu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_SUPER_OFFSET_Y 0x8042C4E0u /* c_LUIGI_SUPER_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4E4                            0x8042C4E4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_FIRE_OFFSET_Y 0x8042C4E8u /* c_LUIGI_FIRE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4EC                            0x8042C4ECu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_MAME_OFFSET_Y 0x8042C4F0u /* c_LUIGI_MAME_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4F4                            0x8042C4F4u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_PROPEL_OFFSET_Y 0x8042C4F8u /* c_LUIGI_PROPEL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C4FC                            0x8042C4FCu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_PENGUIN_OFFSET_Y 0x8042C500u /* c_LUIGI_PENGUIN_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C504                            0x8042C504u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_LUIGI_ICE_OFFSET_Y 0x8042C508u /* c_LUIGI_ICE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C50C                            0x8042C50Cu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_NORMAL_OFFSET_Y 0x8042C510u /* c_KINOPIO_NORMAL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C514                            0x8042C514u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_SUPER_OFFSET_Y 0x8042C518u /* c_KINOPIO_SUPER_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C51C                            0x8042C51Cu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_FIRE_OFFSET_Y 0x8042C520u /* c_KINOPIO_FIRE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C524                            0x8042C524u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_MAME_OFFSET_Y 0x8042C528u /* c_KINOPIO_MAME_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C52C                            0x8042C52Cu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_PROPEL_OFFSET_Y 0x8042C530u /* c_KINOPIO_PROPEL_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C534                            0x8042C534u /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_PENGUIN_OFFSET_Y 0x8042C538u /* c_KINOPIO_PENGUIN_OFFSET_Y__16dfukidashiInfo_c */
#define F_0__C53C                            0x8042C53Cu /* 0.0 (float) */
#define DFUKIDASHIINFO_C_C_KINOPIO_ICE_OFFSET_Y 0x8042C540u /* c_KINOPIO_ICE_OFFSET_Y__16dfukidashiInfo_c */
#define F_0                                  0x8042CF08u /* 0.0 (float) */
#define F_1                                  0x8042CF0Cu /* 1.0 (float) */
#define F_2160                               0x8042CF10u /* 2160.0 (float) */
#define F_M30                                0x8042CF14u /* -30.0 (float) */
#define F_M478                               0x8042CF18u /* -478.0 (float) */
#define F_1__CF20                            0x8042CF20u /* 1.0 (float) */
#define F_2160__CF24                         0x8042CF24u /* 2160.0 (float) */
#define F_M30__CF28                          0x8042CF28u /* -30.0 (float) */
#define F_M478__CF2C                         0x8042CF2Cu /* -478.0 (float) */
#define F_2160__CF38                         0x8042CF38u /* 2160.0 (float) */
#define F_M30__CF3C                          0x8042CF3Cu /* -30.0 (float) */
#define F_M478__CF40                         0x8042CF40u /* -478.0 (float) */
#define D_8042CF6C                           0x8042CF6Cu /* (by use) */
#define D_8042CF84                           0x8042CF84u /* (by use) */
#define F_0__D248                            0x8042D248u /* 0.0 (float) */
#define F_8                                  0x8042D24Cu /* 8.0 (float) */
#define F_16                                 0x8042D250u /* 16.0 (float) */
#define F_M16                                0x8042D254u /* -16.0 (float) */
#define F_M400                               0x8042D258u /* -400.0 (float) */
#define F_400                                0x8042D25Cu /* 400.0 (float) */
#define F_24                                 0x8042D260u /* 24.0 (float) */
#define F_M24                                0x8042D264u /* -24.0 (float) */
#define F_0_5                                0x8042D268u /* 0.5 (float) */
#define F_0__D270                            0x8042D270u /* 0.0 (float) */
#define D_I2F_U                              0x8042D278u /* 2^52: the unsigned int -> double conversion constant */
#define F_0__D280                            0x8042D280u /* 0.0 (float) */
#define F_1__D284                            0x8042D284u /* 1.0 (float) */
#define D_I2F_U__D288                        0x8042D288u /* 2^52: the unsigned int -> double conversion constant */
#define F_M10000                             0x8042D290u /* -10000.0 (float) */
#define F_10000                              0x8042D294u /* 10000.0 (float) */
#define F_255_5                              0x8042D298u /* 255.5 (float) */
#define F_760                                0x8042D29Cu /* 760.0 (float) */
#define F_418                                0x8042D2A0u /* 418.0 (float) */
#define F_552                                0x8042D2A4u /* 552.0 (float) */
#define F_388                                0x8042D2A8u /* 388.0 (float) */
#define F_0_5__D2AC                          0x8042D2ACu /* 0.5 (float) */
#define F_28                                 0x8042D2B0u /* 28.0 (float) */
#define F_250                                0x8042D2B4u /* 250.0 (float) */
#define F_0_004                              0x8042D2B8u /* 0.004000000189989805 (float) */
#define F_1250                               0x8042D2BCu /* 1250.0 (float) */
#define F_1500                               0x8042D2C0u /* 1500.0 (float) */
#define D_8042D2C8                           0x8042D2C8u /* (by use) */
#define F_0__D2CC                            0x8042D2CCu /* 0.0 (float) */
#define F_1__D2D0                            0x8042D2D0u /* 1.0 (float) */
#define F_0_000976562                        0x8042D2D4u /* 0.0009765625 (float) */
#define F_0_0234375                          0x8042D2D8u /* 0.0234375 (float) */
#define D_I2F_U__D2E0                        0x8042D2E0u /* 2^52: the unsigned int -> double conversion constant */
#define F_16__D2E8                           0x8042D2E8u /* 16.0 (float) */
#define F_8__D2EC                            0x8042D2ECu /* 8.0 (float) */
#define F_0_0117188                          0x8042D2F0u /* 0.01171875 (float) */
#define F_0__DBF0                            0x8042DBF0u /* 0.0 (float) */
#define D_8042FBF0                           0x8042FBF0u /* (by use) */
#define D_CC008000                           0xCC008000u /* (by use) */

/* ================================================================== m3d::anmChr_c's unit (by use: the animated-model helpers the world map's actors use) */
/* 0x800F1920 fn_800F1920 (by use); calls hle___destroy_arr */
static void anm_f1920(GM_CTX) {
    R(3) = 0x80320000u;
    R(4) = 0x80010000u;
    R(3) = D_8031BA48;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    hle___destroy_arr(ctx, base); return;
}
/* 0x800F1940 fn_800F1940 (by use); calls hle_strncpy */
static void anm_f1940(GM_CTX) {
    I2_FN(0x800F1940u);
    R(5) = 10;
    R(0) = 0;
    R(31) = R(3);
    gm_set_u32(R(3) + 12, R(0));
    BL(0x800F1964u, hle_strncpy);
    R(3) = R(31);
}
/* 0x800F1980 fn_800F1980 (by use); calls __dt__Q23m3d6fanm_cFv, __dl__FPv_802B9280 */
static void anm_f1980(GM_CTX) {
    I2_FN(0x800F1980u);
    R(30) = R(4);
    R(29) = R(3);
    if (CMPS(R(3), 0) != 0) {
        R(31) = gm_u32(R(3) + 12);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(31); R(3) = a_ + 0x58u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800F19C8u, hle___dt__Q23m3d6fanm_cFv);
                }
                R(3) = R(31);
                BL(0x800F19D0u, hle___dl__FPv);
            }
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x800F19E0u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}
/* 0x800F1A00 fn_800F1A00 (by use); calls __nw__FUl_802B9210, fn_800F1940, fn_800F1AB0 */
static void anm_f1a00(GM_CTX) {
    I2_FN(0x800F1A00u);
    R(30) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    R(3) = 20;
    BL(0x800F1A30u, hle___nw__FUl);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(29) + 0);
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(4) + R(0);
        }
        BL(0x800F1A5Cu, hle_fn_800F1940);
        R(31) = R(3);
    }
    R(3) = R(31);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    BL(0x800F1A74u, hle_fn_800F1AB0);
    R(3) = R(31);
}
/* 0x800F1AA0 fn_800F1AA0 (by use); calls fn_800F1980 */
static void anm_f1aa0(GM_CTX) {
    R(4) = 1;
    hle_fn_800F1980(ctx, base); return;
}
/* 0x800F1AB0 fn_800F1AB0 (by use); calls hle_fn_800DFD20, hle_fn_800DFDD0, strncmp, fn_800F1C60 */
static void anm_f1ab0(GM_CTX) {
    I2_FN(0x800F1AB0u);
    gptr f = gm_frame_sp;
    R(28) = R(5);
    R(26) = R(3);
    R(27) = R(4);
    R(29) = R(6);
    R(3) = R(28);
    BL(0x800F1ADCu, hle_fn_800DFD20);
    R(31) = R(3);
    R(30) = 0;
    while (CMPS(R(30), R(31)) < 0) {
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(30);
        BL(0x800F1AF4u, hle_fn_800DFDD0);
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(4) = gm_u32(D_804288C0);
        R(5) = 4;
        BL(0x800F1B18u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) break;
        R(30) = R(30) + 1;
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x800F1B3Cu, hle_fn_800F1C60);
    gm_set_u32(R(26) + 12, R(3));
    R(11) = f + 32;
}
/* 0x800F1B60 fn_800F1B60 (by use); calls fn_800F1D10 */
static void anm_f1b60(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    hle_fn_800F1D10(ctx, base); return;
}
/* 0x800F1B70 fn_800F1B70 (by use); calls fn_800F1E10 */
static void anm_f1b70(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    hle_fn_800F1E10(ctx, base); return;
}
/* 0x800F1B80 fn_800F1B80 (by use); calls fn_800F1E90 */
static void anm_f1b80(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    hle_fn_800F1E90(ctx, base); return;
}
/* 0x800F1B90 fn_800F1B90 (by use); calls strncmp */
static void anm_f1b90(GM_CTX) {
    I2_FN(0x800F1B90u);
    R(5) = 10;
    R(0) = R(3);
    R(3) = R(4);
    R(4) = R(0);
    BL(0x800F1BB0u, hle_strncmp);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x800F1BD0 fn_800F1BD0 (by use) */
static void anm_f1bd0(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    R(3) = R(3) + 88;
}
/* 0x800F1BE0 fn_800F1BE0 (by use); calls fn_800F22F0 */
static void anm_f1be0(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    hle_fn_800F22F0(ctx, base); return;
}
/* 0x800F1BF0 fn_800F1BF0 (by use); calls __ct__Q23m3d6fanm_cFv, hle_strncpy */
static void anm_f1bf0(GM_CTX) {
    I2_FN(0x800F1BF0u);
    R(31) = R(3) + 88;
    R(30) = R(4);
    R(29) = R(3);
    R(3) = R(31);
    BL(0x800F1C1Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80300000u;
    R(0) = 0;
    R(3) = M3D_ANMCHR_C___VT;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(29);
    R(4) = R(30);
    gm_set_u32(R(29) + 144, R(0));
    R(5) = 16;
    BL(0x800F1C40u, hle_strncpy);
    R(3) = R(29);
}
/* 0x800F1C60 fn_800F1C60 (by use); calls __nw__FUl_802B9210, fn_800F1BF0, fn_800F1F80, fn_800F20B0,
 * fn_800F1E30 */
static void anm_f1c60(GM_CTX) {
    I2_FN(0x800F1C60u);
    R(30) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    R(3) = 148;
    BL(0x800F1C90u, hle___nw__FUl);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(29) + 0);
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(4) + R(0);
        }
        BL(0x800F1CBCu, hle_fn_800F1BF0);
        R(31) = R(3);
    }
    R(3) = R(31);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    BL(0x800F1CD4u, hle_fn_800F1F80);
    R(3) = R(31);
    R(4) = R(29);
    BL(0x800F1CE0u, hle_fn_800F20B0);
    R(3) = R(31);
    R(4) = R(28);
    BL(0x800F1CECu, hle_fn_800F1E30);
    R(3) = R(31);
}
/* 0x800F1D10 fn_800F1D10 (by use); calls setUpdateRate__Q23m3d6banm_cFf,
 * setCurrentFrame__Q23m3d6fanm_cFf, fn_800EF890, fn_800EF940 */
static void anm_f1d10(GM_CTX) {
    I2_FN(0x800F1D10u);
    FMR(30, 2);
    FMR(29, 1);
    R(31) = R(4);
    R(30) = R(3);
    R(0) = gm_u32(R(3) + 144);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            FMR(31, 30);
        } else {
            LFS(1, R(3) + 128);
            LFS(0, F_1);
            FS(31, F(1) - F(0));
        }
        FMR(1, 29);
        R(3) = R(3) + 88;
        BL(0x800F1D84u, hle_setUpdateRate__Q23m3d6banm_cFf);
        FMR(1, 31);
        R(3) = R(30) + 88;
        BL(0x800F1D90u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(4) = gm_u32(R(30) + 80);
    if (CMPS(R(4), 0) >= 0) {
        R(0) = gm_u32(R(30) + 144);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 29);
            R(3) = R(31);
            FMR(2, 30);
            BL(0x800F1DB8u, hle_fn_800EF890);
        }
    }
    R(4) = gm_u32(R(30) + 84);
    if (CMPS(R(4), 0) >= 0) {
        R(0) = gm_u32(R(30) + 144);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 29);
            R(3) = R(31);
            FMR(2, 30);
            BL(0x800F1DE0u, hle_fn_800EF940);
        }
    }
}
/* 0x800F1E10 fn_800F1E10 (by use) */
static void anm_f1e10(GM_CTX) {
    R(0) = gm_u32(R(3) + 144);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    R(3) = R(3) + 88; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x800F1E30 fn_800F1E30 (by use); calls releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0,
 * hle_fn_800DFB70 */
static void anm_f1e30(GM_CTX) {
    I2_FN(0x800F1E30u);
    R(31) = R(4);
    R(30) = R(3);
    R(0) = gm_u32(R(3) + 144);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 88;
        BL(0x800F1E60u, hle_releaseAnim__8dsChrLibFPQ23m3d8anmChr_c);
        R(5) = gm_u8(R(30) + 76);
        R(3) = R(31) + 8;
        R(4) = R(30) + 88;
        R(6) = R(30) + 16;
        R(7) = 0;
        BL(0x800F1E78u, hle_fn_800DFB70);
    }
}
/* 0x800F1E90 fn_800F1E90 (by use); calls isAnimationDone__Q23m3d6fanm_cFv,
 * getUpdateRate__Q23m3d6banm_cFv, getCurrentFrame__Q23m3d6banm_cFv, fn_800EF9F0, fn_800EFAA0 */
static void anm_f1e90(GM_CTX) {
    I2_FN(0x800F1E90u);
    R(31) = 1;
    R(30) = R(4);
    R(29) = R(3);
    R(0) = gm_u32(R(3) + 144);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 88;
        BL(0x800F1ED0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29) + 88;
            BL(0x800F1EE0u, hle_getUpdateRate__Q23m3d6banm_cFv);
            LFS(0, F_0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                R(31) = 0;
            }
        }
        LFS(31, R(29) + 128);
        R(3) = R(29) + 88;
        BL(0x800F1EFCu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        LFS(0, F_1);
        FS(0, F(31) - F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(31) = 1;
        }
    }
    R(0) = gm_u32(R(29) + 144);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(29) + 80);
        R(3) = R(30);
        BL(0x800F1F28u, hle_fn_800EF9F0);
        if (CMPS(R(3), 0) == 0) {
            R(31) = 0;
        }
    }
    R(0) = gm_u32(R(29) + 144);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(29) + 84);
        R(3) = R(30);
        BL(0x800F1F4Cu, hle_fn_800EFAA0);
        if (CMPS(R(3), 0) == 0) {
            R(31) = 0;
        }
    }
    R(3) = R(31);
}
/* 0x800F1F80 fn_800F1F80 (by use); calls fn_80168400, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc,
 * setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi,
 * setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf, fn_800F1550, fn_800F1390 */
static void anm_f1f80(GM_CTX) {
    I2_FN(0x800F1F80u);
    gptr f = gm_frame_sp;
    R(5) = gm_u32(R(5) + 0);
    R(27) = R(3);
    R(28) = R(4);
    R(29) = R(6);
    R(0) = gm_u32(R(5) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(30) = 0;
    } else {
        R(30) = R(5) + R(0);
    }
    R(3) = R(4) + 8;
    BL(0x800F1FC4u, hle_fn_80168400);
    R(0) = gm_u32(R(28) + 4);
    R(31) = R(3);
    gm_set_u32(f + 16, R(0));
    R(4) = R(30);
    R(3) = f + 16;
    BL(0x800F1FDCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(f + 8, R(3));
        R(6) = R(29);
        R(3) = R(27) + 88;
        R(4) = f + 12;
        gm_set_u32(f + 12, R(31));
        R(5) = f + 8;
        R(7) = 0;
        BL(0x800F2004u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = 1;
        gm_set_u8(R(27) + 140, R(0));
        LFS(1, F_0);
        R(3) = R(27) + 88;
        BL(0x800F2018u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, F_0);
        R(3) = R(27) + 88;
        BL(0x800F2024u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(0) = gm_u32(R(27) + 144);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(27) + 144, R(0));
    }
    LFS(1, F_0);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    FMR(2, 1);
    R(6) = 1;
    BL(0x800F204Cu, hle_fn_800F1550);
    gm_set_u32(R(27) + 80, R(3));
    if (CMPS(R(3), 0) >= 0) {
        R(0) = gm_u32(R(27) + 144);
        R(0) = R(0) | 0x2u;
        gm_set_u32(R(27) + 144, R(0));
    }
    LFS(1, F_0);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    FMR(2, 1);
    R(6) = 1;
    BL(0x800F2080u, hle_fn_800F1390);
    gm_set_u32(R(27) + 84, R(3));
    if (CMPS(R(3), 0) >= 0) {
        R(0) = gm_u32(R(27) + 144);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(27) + 144, R(0));
    }
    R(11) = f + 48;
}
/* 0x800F20B0 fn_800F20B0 (by use); calls hle_fn_800DFD20, hle_fn_800DFDD0, strncmp, fn_800F21A0 */
static void anm_f20b0(GM_CTX) {
    I2_FN(0x800F20B0u);
    gptr f = gm_frame_sp;
    R(31) = 0;
    R(29) = R(4);
    R(28) = R(3);
    gm_set_u8(R(3) + 76, R(31));
    R(3) = R(29);
    BL(0x800F20E4u, hle_fn_800DFD20);
    gm_set_u32(f + 8, R(31));
    R(31) = R(3);
    R(30) = 0;
    while (CMPS(R(30), R(31)) < 0) {
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(30);
        BL(0x800F2100u, hle_fn_800DFDD0);
        gm_set_u32(f + 8, R(3));
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(4) = gm_u32(D_804288C0);
        R(5) = 4;
        BL(0x800F2128u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) break;
        R(30) = R(30) + 1;
    }
    R(3) = gm_u32(f + 8);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(4) = gm_u32(D_804288C0);
        R(5) = 4;
        BL(0x800F216Cu, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            R(4) = f + 8;
            BL(0x800F2180u, hle_fn_800F21A0);
        }
    }
}
/* 0x800F21A0 fn_800F21A0 (by use); calls fn_800F22B0, strncmp, hle_fn_800DFD20, hle_fn_800DFDD0,
 * fn_800F21A0 */
static void anm_f21a0(GM_CTX) {
    I2_FN(0x800F21A0u);
    gptr f = gm_frame_sp;
    R(29) = R(4);
    R(28) = R(3);
    R(5) = gm_u32(R(4) + 0);
    if (CMPS(R(5), 0) == 0) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(5) + 12);
    }
    BL(0x800F21E0u, hle_fn_800F22B0);
    R(30) = gm_u8(R(28) + 76);
    if (CMPU(R(30), 0xFu) < 0) {
        if (CMPS(R(3), 0) == 0) {
            R(31) = gm_u32(R(29) + 0);
            R(0) = gm_u32(R(31) + 8);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
            } else {
                R(3) = R(31) + R(0);
            }
            R(4) = gm_u32(D_804288C0);
            R(5) = 4;
            BL(0x800F221Cu, hle_strncmp);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(31), 0) == 0) {
                    R(4) = 0;
                } else {
                    R(4) = gm_u32(R(31) + 12);
                }
                R(0) = rotl32(R(30), 2) & 0x3FCu;
                R(3) = R(28) + R(0);
                gm_set_u32(R(3) + 16, R(4));
                R(3) = gm_u8(R(28) + 76);
                R(0) = R(3) + 1;
                gm_set_u8(R(28) + 76, R(0));
            }
            R(3) = R(29);
            BL(0x800F2258u, hle_fn_800DFD20);
            R(31) = R(3);
            R(30) = 0;
            while (CMPS(R(30), R(31)) < 0) {
                GM_LOOP();
                R(3) = R(29);
                R(4) = R(30);
                BL(0x800F2270u, hle_fn_800DFDD0);
                gm_set_u32(f + 8, R(3));
                R(3) = R(28);
                R(4) = f + 8;
                BL(0x800F2280u, hle_fn_800F21A0);
                R(30) = R(30) + 1;
            }
        }
    }
}
/* 0x800F22B0 fn_800F22B0 (by use) */
static void anm_f22b0(GM_CTX) {
    R(0) = gm_u8(R(3) + 76);
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(3) + 16);
            if (CMPS(R(4), R(0)) != 0) {
                R(3) = R(3) + 4;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
            R(5) = 1;
            break;
        }
    }
    R(3) = R(5);
}
/* 0x800F22F0 fn_800F22F0 (by use) */
static void anm_f22f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 144);
    R(3) = R(0) & 0x1u;
}
/* 0x800F2300 fn_800F2300: the anmChr unit's static init; calls __register_global_object_802DC780 */
static void anm_sinit(GM_CTX) {
    I2_FN(0x800F2300u);
    gptr f = gm_frame_sp;
    R(6) = 0x80320000u;
    LFS(2, F_2160);
    R(6) = D_8031BBC8;
    LFS(1, F_M30);
    R(4) = 0x800F0000u;
    LFS(0, F_M478);
    R(5) = 0x80370000u;
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_800F2370;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = D_80373C90;
    R(3) = 0;
    STFS(f + 8, 2);
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x800F2358u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_8042A118, R(0));
}
/* ================================================================== the unit after it (no names; by use: model / animation helpers the world map calls) */
/* 0x800F2370 fn_800F2370 (by use); calls hle___destroy_arr */
static void wmu_f2370(GM_CTX) {
    R(3) = 0x80320000u;
    R(4) = 0x80010000u;
    R(3) = D_8031BBC8;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    hle___destroy_arr(ctx, base); return;
}
/* 0x800F2390 fn_800F2390 (by use); calls __nw__FUl_802B9210, fn_802C56D0, fn_802C32B0, fn_802C8000 */
static void wmu_f2390(GM_CTX) {
    I2_FN(0x800F2390u);
    R(30) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    R(3) = 56;
    BL(0x800F23C0u, hle___nw__FUl);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800F23D0u, hle_fn_802C56D0);
        R(31) = R(3);
    }
    R(3) = R(31);
    R(4) = R(28);
    BL(0x800F23E0u, hle_fn_802C32B0);
    R(3) = R(31) + 8;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    BL(0x800F23F4u, hle_fn_802C8000);
    R(3) = R(31) + 8;
    R(4) = 1;
    R(5) = 128;
    R(6) = 1;
    BL(0x800F2408u, hle_fn_802C8000);
    R(3) = R(31) + 8;
    R(4) = 2;
    R(5) = 130;
    R(6) = 1;
    BL(0x800F241Cu, hle_fn_802C8000);
    R(0) = gm_u8(R(29) + 0);
    R(3) = R(31);
    gm_set_u8(R(31) + 36, R(0));
    R(0) = gm_u8(R(29) + 1);
    gm_set_u8(R(31) + 37, R(0));
    R(0) = gm_u8(R(29) + 2);
    gm_set_u8(R(31) + 38, R(0));
    R(0) = gm_u8(R(29) + 3);
    gm_set_u8(R(31) + 39, R(0));
    gm_set_u32(R(31) + 40, R(30));
}
/* 0x800F2470 fn_800F2470 (by use); calls fn_80164B10, fn_802C80C0 */
static void wmu_f2470(GM_CTX) {
    I2_FN(0x800F2470u);
    R(31) = R(3);
    BL(0x800F2488u, hle_fn_80164B10);
    R(4) = R(3);
    R(3) = R(31) + 8;
    BL(0x800F2494u, hle_fn_802C80C0);
}
/* 0x800F24B0 fn_800F24B0: a virtual of the vtable 0x8031BC14 (m3d::proc_c / scnLeaf_c-derived; slot
 * 0x20; by use); calls fn_80007510, fn_8016A2A0 */
static void wmu_vf20(GM_CTX) {
    I2_FN(0x800F24B0u);
    R(31) = R(5);
    R(5) = 0;
    R(30) = R(3);
    BL(0x800F24D4u, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 129;
        R(5) = -1;
        BL(0x800F24F4u, hle_fn_8016A2A0);
        R(4) = gm_u32(R(31) + 4);
        R(3) = 1;
        gm_set_u32(R(30) + 8, R(4));
        LFS(0, F_1__CF20);
        STFS(R(4) + 220, 0);
        STFS(R(4) + 224, 0);
        STFS(R(4) + 228, 0);
    } else {
        R(3) = 0;
    }
}
/* 0x800F2530 fn_800F2530: a virtual of the vtable 0x8031BC14 (m3d::proc_c / scnLeaf_c-derived; slot
 * 0x18; by use); calls __ct__Q23EGG7ModelExFPQ34nw4r3g3d6ScnObj, fn_802CDF40, fn_80164B30,
 * GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34, fn_802CE2A0 */
static void wmu_vf18(GM_CTX) {
    I2_FN(0x800F2530u);
    gptr f = gm_frame_sp;
    R(31) = R(3);
    R(3) = f + 16;
    R(4) = gm_u32(R(31) + 8);
    BL(0x800F2550u, hle___ct__Q23EGG7ModelExFPQ34nw4r3g3d6ScnObj);
    R(3) = f + 16;
    R(4) = 1;
    BL(0x800F255Cu, hle_fn_802CDF40);
    R(3) = gm_u32(R(31) + 8);
    R(4) = 2;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BL_CTR(0x800F2578u);
    R(3) = gm_u32(f + 16);
    R(4) = 1;
    R(5) = 0;
    R(6) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BL_CTR(0x800F2598u);
    R(3) = gm_u32(R(31) + 8);
    R(4) = 2;
    R(5) = 1;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BL_CTR(0x800F25B4u);
    BL(0x800F25B8u, hle_fn_80164B30);
    gm_set_u32(f + 8, R(3));
    R(3) = f + 8;
    R(4) = f + 32;
    BL(0x800F25C8u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = gm_u32(f + 16);
    R(6) = f + 32;
    R(4) = 4;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BL_CTR(0x800F25E8u);
    R(3) = f + 16;
    R(4) = 0;
    BL(0x800F25F4u, hle_fn_802CE2A0);
}
/* 0x800F2610 fn_800F2610: a virtual of the vtable 0x8031BC14 (m3d::proc_c / scnLeaf_c-derived; slot
 * 0x1C; by use) */
static void wmu_vf1C(GM_CTX) {
}
/* 0x800F2620 fn_800F2620: a virtual of the vtable 0x8031BC14 (m3d::proc_c / scnLeaf_c-derived; slot
 * 0x8; by use); calls __dt__Q23m3d9scnLeaf_cFv, __dl__FPv_802B9280 */
static void wmu_vf08(GM_CTX) {
    I2_FN(0x800F2620u);
    R(31) = R(4);
    R(30) = R(3);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800F2654u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800F2664u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}
/* 0x800F2680 fn_800F2680: the unit's static init; calls __register_global_object_802DC780 */
static void wmu_sinit(GM_CTX) {
    I2_FN(0x800F2680u);
    gptr f = gm_frame_sp;
    R(6) = 0x80320000u;
    LFS(2, F_2160__CF24);
    R(6) = D_8031BBF0;
    LFS(1, F_M30__CF28);
    R(4) = 0x800F0000u;
    LFS(0, F_M478__CF2C);
    R(5) = 0x80370000u;
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_800F26F0;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = D_80373CA0;
    R(3) = 0;
    STFS(f + 8, 2);
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x800F26D8u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_8042A120, R(0));
}
/* 0x800F26F0 fn_800F26F0 (by use); calls hle___destroy_arr */
static void wmu_f26f0(GM_CTX) {
    R(3) = 0x80320000u;
    R(4) = 0x80010000u;
    R(3) = D_8031BBF0;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    hle___destroy_arr(ctx, base); return;
}
/* ================================================================== dWmActor_c (rest: the world-map actor base's small virtuals and its static init) */
/* 0x800F2A10 fn_800F2A10: dWmActor_c::setSoftLight_Map (gm_d_wm.c named it): dActor_c::setSoftLight
 * with 0 (b 0x800B3F50); calls SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci_800B3F50 */
static void wma_setSoftLight_Map(GM_CTX) {
    R(4) = 0;
    hle_SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci(ctx, base); return;
}
/* 0x800F2A50 fn_800F2A50: dWmActor_c::GetActorType: 0 */
static void wma_GetActorType(GM_CTX) {
    R(3) = 0;
}
/* 0x800F2A60 fn_800F2A60: dWmActor_c's unit static init; calls __register_global_object_802DC780 */
static void wma_sinit(GM_CTX) {
    I2_FN(0x800F2A60u);
    gptr f = gm_frame_sp;
    R(6) = 0x80320000u;
    LFS(2, F_2160__CF38);
    R(6) = D_8031BC38;
    LFS(1, F_M30__CF3C);
    R(4) = 0x800F0000u;
    LFS(0, F_M478__CF40);
    R(5) = 0x80370000u;
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_800F2AD0;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = D_80373CB0;
    R(3) = 0;
    STFS(f + 8, 2);
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x800F2AB8u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_8042A128, R(0));
}
/* ================================================================== dRomFontMgr_c (the ROM font loader thread) */
/* 0x80106DF0 createInstance__13dRomFontMgr_cFPQ23EGG4Heap (the symbol map's name); calls
 * __nw__FUlPQ23EGG4Heapi_802B9240, fn_8022B4C0, fn_80106E60 */
static void rfm_createInstance(GM_CTX) {
    I2_FN(0x80106DF0u);
    R(5) = 4;
    R(30) = R(3);
    R(3) = 36;
    R(4) = R(30);
    BL(0x80106E18u, hle___nw__FUlPQ23EGG4Heapi);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80106E28u, hle_fn_8022B4C0);
        R(0) = 0;
        gm_set_u32(R(31) + 28, R(0));
        gm_set_u8(R(31) + 32, R(0));
    }
    gm_set_u32(D_8042A288, R(31));
    R(3) = R(31);
    R(4) = R(30);
    BL(0x80106E44u, hle_fn_80106E60);
}
/* 0x80106E60 fn_80106E60 (by use); calls fn_8022B680, fn_8022B5A0 */
static void rfm_06e60(GM_CTX) {
    I2_FN(0x80106E60u);
    R(31) = R(4);
    R(30) = R(3);
    BL(0x80106E80u, hle_fn_8022B680);
    R(12) = gm_u32(R(31) + 0);
    R(4) = R(3);
    R(3) = R(31);
    R(5) = 32;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BL_CTR(0x80106E9Cu);
    R(31) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80106EACu, hle_fn_8022B5A0);
    gm_set_u32(R(30) + 28, R(31));
    R(0) = 1;
    gm_set_u32(D_8042A290, R(30));
    gm_set_u8(R(30) + 32, R(0));
}
/* 0x80106EE0 fn_80106EE0 (by use); calls hle_fn_8022DDE0, SetFontSize__Q34nw4r2ut10CharWriterFff */
static void rfm_06ee0(GM_CTX) {
    I2_FN(0x80106EE0u);
    R(4) = 0x80320000u;
    LFS(2, F_0__D248);
    R(0) = -1;
    LFS(1, F_8);
    R(4) = D_80321BD8;
    R(31) = R(3);
    LFS(0, F_16);
    gm_set_u32(R(3) + 0, R(0));
    R(0) = 255;
    STFS(R(3) + 12, 2);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 4, 2);
    gm_set_u8(R(3) + 0, R(0));
    gm_set_u8(R(3) + 1, R(0));
    gm_set_u8(R(3) + 2, R(0));
    gm_set_u8(R(3) + 3, R(0));
    STFS(R(3) + 16, 1);
    STFS(R(3) + 20, 0);
    gm_set_u32(R(3) + 24, R(4));
    R(3) = R(3) + 28;
    BL(0x80106F44u, hle_fn_8022DDE0);
    R(0) = gm_u32(D_8042A290);
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(31) + 100, R(0));
        R(3) = R(31) + 28;
        LFS(1, F_16);
        LFS(2, F_M16);
        BL(0x80106F64u, hle_SetFontSize__Q34nw4r2ut10CharWriterFff);
    }
    R(3) = R(31);
}
/* 0x80106F80 fn_80106F80 (by use); calls SetFontSize__Q34nw4r2ut10CharWriterFff */
static void rfm_06f80(GM_CTX) {
    gm_set_u32(R(3) + 100, R(4));
    R(3) = R(3) + 28;
    LFS(1, F_16);
    LFS(2, F_M16);
    hle_SetFontSize__Q34nw4r2ut10CharWriterFff(ctx, base); return;
}
/* 0x80106FA0 fn_80106FA0: dRomFontMgr_c, virtual slot 0x8 of its vtable 0x80321BD8 (by use); calls
 * SetFontSize__Q34nw4r2ut10CharWriterFff */
static void rfm_vf08(GM_CTX) {
    STFS(R(3) + 16, 1);
    F(1) = frsp(F(1));
    STFS(R(3) + 20, 2);
    F(2) = frsp(F(2));
    R(3) = R(3) + 28;
    hle_SetFontSize__Q34nw4r2ut10CharWriterFff(ctx, base); return;
}
/* 0x80106FC0 fn_80106FC0: dRomFontMgr_c, virtual slot 0xC of its vtable 0x80321BD8 (by use); calls
 * __ct__Q23EGG12ProjectOrthoFv, fn_802BF540, hle_fn_802BF650, fn_802BE5D0, fn_8022C9C0,
 * hle_GXSetCullMode */
static void rfm_vf0C(GM_CTX) {
    I2_FN(0x80106FC0u);
    gptr f = gm_frame_sp;
    R(31) = R(3);
    R(3) = f + 8;
    BL(0x80106FDCu, hle___ct__Q23EGG12ProjectOrthoFv);
    R(3) = f + 8;
    BL(0x80106FE4u, hle_fn_802BF540);
    R(3) = f + 8;
    BL(0x80106FECu, hle_fn_802BF650);
    R(3) = 0x80420000u;
    R(4) = 0;
    R(3) = D_80424558;
    BL(0x80106FFCu, hle_fn_802BE5D0);
    R(3) = R(31) + 28;
    BL(0x80107004u, hle_fn_8022C9C0);
    R(3) = 0;
    BL(0x8010700Cu, hle_GXSetCullMode);
}
/* 0x80107020 fn_80107020: dRomFontMgr_c, virtual slot 0x10 of its vtable 0x80321BD8 (by use); calls
 * hle_fn_802BED10, hle_GXSetZMode */
static void rfm_vf10(GM_CTX) {
    I2_FN(0x80107020u);
    BL(0x80107030u, hle_fn_802BED10);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    BL(0x80107040u, hle_GXSetZMode);
}
/* 0x80107050 fn_80107050: dRomFontMgr_c, virtual slot 0x14 of its vtable 0x80321BD8 (by use); calls
 * vsnprintf_802E15DC, fn_8022D9A0, strlen_802DC69C, hle_fn_8022EED0 */
static void rfm_vf14(GM_CTX) {
    I2_FN(0x80107050u);
    gptr f = gm_frame_sp;
    R(30) = R(4);
    R(29) = R(3);
    if (CR_BIT(ctx, 6)) {
        STFD(f + 40, 1);
        STFD(f + 48, 2);
        STFD(f + 56, 3);
        STFD(f + 64, 4);
        STFD(f + 72, 5);
        STFD(f + 80, 6);
        STFD(f + 88, 7);
        STFD(f + 96, 8);
    }
    gm_set_u32(f + 8, R(3));
    R(11) = f + 1176;
    R(0) = f + 8;
    R(12) = 0x2000000u;
    gm_set_u32(f + 12, R(4));
    R(31) = f + 108;
    R(3) = f + 120;
    R(4) = 1024;
    gm_set_u32(f + 16, R(5));
    R(5) = R(30);
    gm_set_u32(f + 20, R(6));
    R(6) = R(31);
    gm_set_u32(f + 24, R(7));
    gm_set_u32(f + 28, R(8));
    gm_set_u32(f + 32, R(9));
    gm_set_u32(f + 36, R(10));
    gm_set_u32(f + 108, R(12));
    gm_set_u32(f + 112, R(11));
    gm_set_u32(f + 116, R(0));
    BL(0x801070E4u, vsnprintf_802E15DC);
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(29) + 28;
    gm_set_u32(f + 104, R(0));
    R(6) = gm_u8(f + 104);
    R(5) = gm_u8(f + 105);
    R(4) = gm_u8(f + 106);
    R(0) = gm_u8(f + 107);
    gm_set_u8(R(29) + 52, R(6));
    gm_set_u8(R(29) + 53, R(5));
    gm_set_u8(R(29) + 54, R(4));
    gm_set_u8(R(29) + 55, R(0));
    BL(0x80107114u, hle_fn_8022D9A0);
    R(0) = gm_u8(R(29) + 3);
    R(3) = R(29) + 28;
    gm_set_u8(R(29) + 94, R(0));
    BL(0x80107124u, hle_fn_8022D9A0);
    LFS(1, R(29) + 8);
    R(3) = f + 120;
    LFS(0, R(29) + 4);
    STFS(R(29) + 72, 0);
    STFS(R(29) + 76, 1);
    BL(0x8010713Cu, strlen_802DC69C);
    R(5) = R(3);
    R(3) = R(29) + 28;
    R(4) = f + 120;
    BL(0x8010714Cu, hle_fn_8022EED0);
}
/* 0x80107170 fn_80107170: dRomFontMgr_c, virtual slot 0x24 of its vtable 0x80321BD8 (by use); calls
 * vsnprintf_802E15DC, hle_fn_8022DFB0, hle_fn_8022E1C0 */
static void rfm_vf24(GM_CTX) {
    I2_FN(0x80107170u);
    gptr f = gm_frame_sp;
    R(30) = R(4);
    R(29) = R(3);
    if (CR_BIT(ctx, 6)) {
        STFD(f + 40, 1);
        STFD(f + 48, 2);
        STFD(f + 56, 3);
        STFD(f + 64, 4);
        STFD(f + 72, 5);
        STFD(f + 80, 6);
        STFD(f + 88, 7);
        STFD(f + 96, 8);
    }
    gm_set_u32(f + 8, R(3));
    R(11) = f + 1192;
    R(0) = f + 8;
    R(12) = 0x3000000u;
    gm_set_u32(f + 12, R(4));
    R(31) = f + 104;
    R(3) = f + 120;
    R(4) = 1024;
    gm_set_u32(f + 20, R(6));
    R(6) = R(31);
    gm_set_u32(f + 16, R(5));
    gm_set_u32(f + 24, R(7));
    gm_set_u32(f + 28, R(8));
    gm_set_u32(f + 32, R(9));
    gm_set_u32(f + 36, R(10));
    gm_set_u32(f + 104, R(12));
    gm_set_u32(f + 108, R(11));
    gm_set_u32(f + 112, R(0));
    BL(0x80107208u, vsnprintf_802E15DC);
    R(3) = R(30) + 28;
    R(4) = f + 120;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80107218u, hle_fn_8022DFB0);
    FMR(31, 1);
    R(3) = R(30) + 28;
    R(4) = f + 120;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8010722Cu, hle_fn_8022E1C0);
    LFS(0, F_0__D248);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (!CR_BIT(ctx, 0)) {
        FMR(0, 31);
    }
    LFS(2, F_0__D248);
    STFS(R(29) + 0, 0);
    cr_fcmp(ctx, 0, F(2), F(31));
    if (!CR_BIT(ctx, 1)) {
        FMR(2, 31);
    }
    LFS(0, F_0__D248);
    STFS(R(29) + 8, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        FMR(0, 1);
    }
    LFS(2, F_0__D248);
    STFS(R(29) + 4, 0);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (!CR_BIT(ctx, 1)) {
        FMR(2, 1);
    }
    STFS(R(29) + 12, 2);
}
/* 0x801072B0 fn_801072B0: dRomFontMgr_c, virtual slot 0x20 of its vtable 0x80321BD8 (by use) */
static void rfm_vf20(GM_CTX) {
    LFS(1, R(3) + 8);
}
/* 0x801072C0 fn_801072C0: dRomFontMgr_c, virtual slot 0x1C of its vtable 0x80321BD8 (by use) */
static void rfm_vf1C(GM_CTX) {
    LFS(1, R(3) + 4);
}
/* 0x801072D0 fn_801072D0: dRomFontMgr_c, virtual slot 0x18 of its vtable 0x80321BD8 (by use) */
static void rfm_vf18(GM_CTX) {
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 12, 1);
}
/* 0x801072E0 fn_801072E0 (by use) */
static void rfm_072e0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(D_8042A2A0, R(3));
    gm_set_u8(D_8042A29C, R(0));
}
/* 0x801072F0 fn_801072F0 (by use); calls fn_801CF580 */
static void rfm_072f0(GM_CTX) {
    I2_FN(0x801072F0u);
    R(3) = 0x80370000u;
    R(4) = 0x80100000u;
    R(0) = 0;
    R(3) = D_80374920;
    R(4) = FN_801072E0;
    gm_set_u8(D_8042A29C, R(0));
    BL(0x80107318u, fn_801CF580);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x80107340 fn_80107340 (by use) */
static void rfm_07340(GM_CTX) {
    for (;;) {
        R(0) = gm_u8(D_8042A29C);
        if (CMPS(R(0), 0) != 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(D_8042A2A0);
}
/* 0x80107360 fn_80107360 (by use); calls fn_80107890 */
static void rfm_07360(GM_CTX) {
    I2_FN(0x80107360u);
    R(31) = R(3);
    R(3) = R(3) + 8;
    BL(0x8010737Cu, hle_fn_80107890);
    R(0) = 0;
    gm_set_u32(R(31) + 0, R(0));
    R(3) = R(31);
    gm_set_u8(R(31) + 4, R(0));
    gm_set_u32(R(31) + 432, R(0));
    gm_set_u32(R(31) + 436, R(0));
}
/* ================================================================== dDvdErr_c (the disc error screen) */
/* 0x801073B0 createInstance__9dDvdErr_cFPQ23EGG4Heap (the symbol map's name); calls
 * __nw__FUlPQ23EGG4Heapi_802B9240, fn_80107360, fn_80107410 */
static void dvderr_createInstance(GM_CTX) {
    I2_FN(0x801073B0u);
    R(5) = 4;
    R(31) = R(3);
    R(3) = 452;
    R(4) = R(31);
    BL(0x801073D4u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        BL(0x801073E0u, hle_fn_80107360);
    }
    R(4) = 0x80320000u;
    gm_set_u32(DDVDERR_C_M_PINSTANCE, R(3));
    R(5) = gm_u32(D_8042A288);
    R(6) = R(31);
    R(4) = D_80321C20;
    BL(0x801073F8u, hle_fn_80107410);
}
/* 0x80107410 fn_80107410 (by use); calls fn_80107920 */
static void dvderr_07410(GM_CTX) {
    I2_FN(0x80107410u);
    R(31) = R(5);
    R(30) = R(3);
    R(3) = R(3) + 8;
    BL(0x80107434u, hle_fn_80107920);
    R(0) = 0;
    gm_set_u32(R(30) + 0, R(31));
    gm_set_u8(R(30) + 4, R(0));
    gm_set_u8(R(30) + 440, R(0));
    gm_set_u32(R(30) + 444, R(0));
}
/* 0x80107460 draw__9dDvdErr_cFv (the symbol map's name); calls isErrorOccured__9dDvdErr_cFv,
 * fn_802BFF30, __ct__Q23EGG12ProjectOrthoFv, hle_fn_802BFF70, hle_fn_802C0110, hle_fn_802BF650, hle_fn_802BED10,
 * hle_GXSetCullMode ... */
static void dvderr_draw(GM_CTX) {
    I2_FN(0x80107460u);
    gptr f = gm_frame_sp;
    R(30) = R(3);
    BL(0x80107484u, hle_isErrorOccured__9dDvdErr_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = f + 64;
        BL(0x80107494u, hle_fn_802BFF30);
        R(3) = f + 224;
        BL(0x8010749Cu, hle___ct__Q23EGG12ProjectOrthoFv);
        R(3) = f + 64;
        R(4) = 0;
        R(5) = 0;
        R(6) = 640;
        R(7) = 456;
        BL(0x801074B4u, hle_fn_802BFF70);
        R(3) = f + 64;
        BL(0x801074BCu, hle_fn_802C0110);
        R(0) = f + 64;
        gm_set_u32(f + 292, R(0));
        R(3) = f + 224;
        BL(0x801074CCu, hle_fn_802BF650);
        BL(0x801074D0u, hle_fn_802BED10);
        R(3) = 0;
        BL(0x801074D8u, hle_GXSetCullMode);
        R(3) = 0x80420000u;
        R(4) = 0;
        R(3) = D_80424558;
        BL(0x801074E8u, hle_fn_802BE5D0);
        LFS(0, F_M400);
        R(5) = 0;
        LFS(1, F_400);
        R(0) = 255;
        STFS(f + 48, 0);
        R(3) = f + 48;
        R(4) = f + 12;
        STFS(f + 56, 1);
        STFS(f + 52, 0);
        STFS(f + 60, 1);
        gm_set_u8(f + 12, R(5));
        gm_set_u8(f + 13, R(5));
        gm_set_u8(f + 14, R(5));
        gm_set_u8(f + 15, R(0));
        BL(0x80107524u, hle_fn_802BEF00);
        R(0) = gm_u32(R(30) + 432);
        R(4) = 4;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(30) + 436);
            if (CMPS(R(0), 4) == 0) {
                R(4) = 0;
            } else if (CMPS(R(0), 11) == 0) {
                R(4) = 1;
            } else if (CMPS(R(0), 6) == 0) {
                R(4) = 2;
            }
        } else if (CMPS(R(0), 4) == 0) {
            R(4) = 0;
        } else if (CMPS(R(0), 11) == 0) {
            R(4) = 1;
        } else if (CMPS(R(0), 6) == 0) {
            R(4) = 2;
        }
        R(3) = R(30) + 8;
        BL(0x801075A4u, hle_fn_801079B0);
        R(31) = R(3);
        R(3) = f + 96;
        BL(0x801075B0u, hle_fn_80106EE0);
        R(4) = gm_u32(R(30) + 0);
        R(3) = f + 96;
        BL(0x801075BCu, hle_fn_80106F80);
        R(3) = f + 96;
        BL(0x801075C4u, hle_fn_80106FC0);
        R(0) = 255;
        gm_set_u8(f + 8, R(0));
        LFS(1, F_24);
        R(3) = f + 96;
        gm_set_u8(f + 9, R(0));
        LFS(2, F_M24);
        gm_set_u8(f + 10, R(0));
        gm_set_u8(f + 11, R(0));
        gm_set_u8(f + 96, R(0));
        gm_set_u8(f + 97, R(0));
        gm_set_u8(f + 98, R(0));
        gm_set_u8(f + 99, R(0));
        BL(0x801075F8u, hle_fn_80106FA0);
        R(5) = R(31);
        R(3) = f + 32;
        R(4) = f + 96;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8010760Cu, hle_fn_80107170);
        LFS(2, f + 40);
        R(5) = R(31);
        LFS(1, f + 32);
        R(3) = f + 16;
        LFS(0, F_0_5);
        R(4) = f + 96;
        FS(1, F(2) - F(1));
        FS(31, F(0) * F(1));
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80107634u, hle_fn_80107170);
        LFS(2, f + 28);
        ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
        LFS(0, f + 20);
        R(3) = f + 96;
        R(12) = gm_u32(f + 120);
        FS(2, F(2) - F(0));
        LFS(0, F_0_5);
        R(12) = gm_u32(R(12) + 24);
        FS(2, F(0) * F(2));
        ctx->ctr = R(12);
        BL_CTR(0x80107660u);
        R(4) = R(31);
        R(3) = f + 96;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80107670u, hle_fn_80107050);
        R(3) = f + 96;
        BL(0x80107678u, hle_fn_80107020);
        R(3) = f + 124;
        R(4) = -1;
        BL(0x80107684u, hle_fn_8022DE40);
    }
}
/* 0x801076B0 execute__9dDvdErr_cFv (the symbol map's name); calls DVDGetDriveStatus_801CEF60,
 * GetInstance__Q26dReset8Manage_cFv */
static void dvderr_execute(GM_CTX) {
    I2_FN(0x801076B0u);
    R(31) = R(3);
    BL(0x801076CCu, hle_DVDGetDriveStatus);
    R(0) = gm_u8(R(31) + 4);
    gm_set_u32(R(31) + 432, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(3), 4) == 0) {
            gm_set_u32(R(31) + 436, R(3));
        } else if (CMPS(R(3), 6) == 0) {
            gm_set_u32(R(31) + 436, R(3));
        } else if (CMPS(R(3), 11) == 0) {
            gm_set_u32(R(31) + 436, R(3));
        } else if (CMPS(R(3), 0) == 0) {
            BL(0x80107780u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(0) = gm_u32(R(3) + 12);
            R(4) = 0;
            if (CMPS(R(0), 5) == 0) {
                R(4) = 1;
            } else {
                R(0) = gm_u32(R(3) + 8);
                if (CMPS(R(0), 5) == 0) {
                    R(4) = 1;
                }
            }
            if (CMPS(R(4), 0) == 0) {
                R(3) = gm_u32(R(31) + 444);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 444, R(0));
                if (CMPS(R(0), 20) >= 0) {
                    R(0) = gm_u8(R(31) + 441);
                    R(3) = 0;
                    gm_set_u8(R(31) + 4, R(3));
                    gm_set_u8(R(31) + 440, R(3));
                    gm_set_u32(R(31) + 436, R(3));
                    gm_set_u32(R(31) + 444, R(3));
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
                        R(4) = gm_u32(EGGTSYSTEM_POINTER);
                        R(12) = gm_u32(R(3) + 0);
                        R(30) = gm_u32(R(4) + 76);
                        R(12) = gm_u32(R(12) + 8);
                        ctx->ctr = R(12);
                        BL_CTR(0x801077F8u);
                        R(0) = gm_u8(R(3) + 4);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 0;
                        } else {
                            R(0) = gm_u8(R(30) + 9);
                            R(0) = R(0) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0;
                            } else {
                                R(0) = gm_u8(R(30) + 9);
                                R(3) = 1;
                                R(0) = R(0) | 0x1u;
                                gm_set_u8(R(30) + 9, R(0));
                            }
                        }
                        gm_set_u8(R(31) + 441, R(3));
                    }
                }
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 444, R(0));
        }
    } else if (CMPS(R(3), 4) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 4, R(0));
        R(3) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
        R(4) = gm_u32(EGGTSYSTEM_POINTER);
        R(12) = gm_u32(R(3) + 0);
        R(30) = gm_u32(R(4) + 76);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BL_CTR(0x80107718u);
        R(0) = gm_u8(R(3) + 4);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = gm_u8(R(30) + 9);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u8(R(30) + 9);
                R(3) = 1;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(30) + 9, R(0));
            }
        }
        gm_set_u8(R(31) + 441, R(3));
    } else if (CMPS(R(3), 6) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 4, R(0));
        R(3) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
        R(4) = gm_u32(EGGTSYSTEM_POINTER);
        R(12) = gm_u32(R(3) + 0);
        R(30) = gm_u32(R(4) + 76);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BL_CTR(0x80107718u);
        R(0) = gm_u8(R(3) + 4);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = gm_u8(R(30) + 9);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u8(R(30) + 9);
                R(3) = 1;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(30) + 9, R(0));
            }
        }
        gm_set_u8(R(31) + 441, R(3));
    } else if (CMPS(R(3), 11) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 4, R(0));
        R(3) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
        R(4) = gm_u32(EGGTSYSTEM_POINTER);
        R(12) = gm_u32(R(3) + 0);
        R(30) = gm_u32(R(4) + 76);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BL_CTR(0x80107718u);
        R(0) = gm_u8(R(3) + 4);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = gm_u8(R(30) + 9);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u8(R(30) + 9);
                R(3) = 1;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(30) + 9, R(0));
            }
        }
        gm_set_u8(R(31) + 441, R(3));
    }
}
/* 0x80107850 isErrorOccured__9dDvdErr_cFv (the symbol map's name) */
static void dvderr_isErrorOccured(GM_CTX) {
    R(3) = gm_u8(R(3) + 4);
}
/* 0x80107860 fn_80107860 (by use); calls fn_801072F0, fn_80107340 */
static void dvderr_07860(GM_CTX) {
    I2_FN(0x80107860u);
    BL(0x80107870u, hle_fn_801072F0);
    BL(0x80107874u, hle_fn_80107340);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x80107890 fn_80107890 (by use); calls fn_80107C70, fn_80107AD0 */
static void dvderr_07890(GM_CTX) {
    I2_FN(0x80107890u);
    R(31) = R(3);
    R(3) = R(3) + 224;
    BL(0x801078ACu, hle_fn_80107C70);
    R(3) = R(31) + 244;
    BL(0x801078B4u, hle_fn_80107AD0);
    R(0) = 7;
    R(5) = R(31);
    R(4) = R(31) + 168;
    R(6) = 0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(4) + 0, R(3));
        R(6) = R(6) + 1;
        gm_set_u32(R(5) + 0, R(3));
        gm_set_u32(R(5) + 4, R(3));
        gm_set_u32(R(5) + 8, R(3));
        gm_set_u32(R(4) + 4, R(3));
        R(4) = R(4) + 8;
        gm_set_u32(R(5) + 12, R(3));
        gm_set_u32(R(5) + 16, R(3));
        gm_set_u32(R(5) + 20, R(3));
        R(5) = R(5) + 24;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}
/* 0x80107920 fn_80107920 (by use); calls fn_801079E0, fn_80107C90 */
static void dvderr_07920(GM_CTX) {
    I2_FN(0x80107920u);
    gptr f = gm_frame_sp;
    R(27) = R(3);
    R(30) = R(4);
    R(31) = R(3) + 168;
    R(29) = 0;
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        R(28) = 0;
        gm_set_u32(R(31) + 0, R(0));
        for (;;) {
            R(3) = R(27);
            R(4) = R(29);
            R(5) = R(28);
            BL(0x80107960u, hle_fn_801079E0);
            R(28) = R(28) + 1;
            if (CMPU(R(28), 0x3u) >= 0) break;
            GM_LOOP();
        }
        R(29) = R(29) + 1;
        R(30) = R(30) + 4;
        R(31) = R(31) + 4;
        if (CMPU(R(29), 0xEu) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27) + 224;
    R(5) = R(27) + 244;
    R(4) = 1;
    BL(0x80107990u, hle_fn_80107C90);
    R(11) = f + 32;
}
/* 0x801079B0 fn_801079B0 (by use) */
static void dvderr_079b0(GM_CTX) {
    if (CMPS(R(4), 4) != 0) {
        R(0) = gm_u32(R(3) + 224);
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(0) = ((int32_t)R(0) * 12);
        R(0) = R(3) + R(0);
        R(3) = gm_u32(R(4) + R(0));
        return;
    }
    R(3) = D_804290A8;
}
/* 0x801079E0 fn_801079E0 (by use); calls fn_80107AB0, strlen_802DC69C, __nwa__FUl_802B9250,
 * hle_memset, hle_snprintf */
static void dvderr_079e0(GM_CTX) {
    I2_FN(0x801079E0u);
    gptr f = gm_frame_sp;
    R(30) = ((int32_t)R(4) * 12);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = 0x80320000u;
    R(29) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(7) = R(3) + R(0);
    R(6) = D_80322130;
    R(0) = R(29) + R(30);
    R(28) = gm_u32(R(7) + 168);
    R(27) = gm_u32(R(6) + R(0));
    R(4) = R(5);
    R(25) = R(3);
    BL(0x80107A24u, hle_fn_80107AB0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = R(25) + R(30);
        gm_set_u32(R(29) + R(0), R(27));
    } else {
        R(3) = R(28);
        BL(0x80107A34u, strlen_802DC69C);
        R(31) = R(3);
        R(3) = R(27);
        BL(0x80107A40u, strlen_802DC69C);
        R(26) = R(31) + R(3);
        R(31) = R(25) + R(30);
        R(26) = R(26) + 1;
        R(3) = R(26);
        BL(0x80107A54u, hle___nwa__FUl);
        gm_set_u32(R(31) + R(29), R(3));
        R(30) = R(3);
        R(5) = R(26);
        R(4) = 0;
        BL(0x80107A68u, hle_memset);
        R(3) = R(30);
        R(4) = R(26);
        R(5) = R(27);
        R(6) = R(28);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80107A80u, hle_snprintf);
    }
    R(11) = f + 48;
}
/* 0x80107AB0 fn_80107AB0 (by use) */
static void dvderr_07ab0(GM_CTX) {
    R(3) = 0;
    if (CMPS(R(4), 0) == 0) {
        R(3) = 1;
        return;
    }
    if (CMPS(R(4), 2) != 0) return;
    R(3) = 1;
}
/* 0x80107AD0 fn_80107AD0 (by use) */
static void dvderr_07ad0(GM_CTX) {
    I2_FN(0x80107AD0u);
    gptr f = gm_frame_sp;
    R(15) = D_804290B0;
    R(16) = D_804290B8;
    R(17) = D_804290C0;
    R(18) = D_804290C8;
    R(19) = D_804290D0;
    R(20) = D_804290D8;
    R(21) = D_804290E0;
    R(22) = D_804290E8;
    R(23) = D_804290F0;
    R(24) = D_804290F8;
    R(25) = D_80429100;
    R(26) = D_80429108;
    R(27) = D_80429110;
    R(28) = D_80429118;
    R(29) = D_80429120;
    R(30) = D_80429128;
    R(31) = D_80429130;
    R(12) = D_80429138;
    R(11) = D_80429140;
    R(10) = D_80429148;
    R(9) = D_80429150;
    R(8) = D_80429158;
    R(7) = D_80429160;
    R(6) = D_80429168;
    R(5) = D_80429170;
    R(4) = D_80429178;
    R(0) = D_80429180;
    R(14) = D_80429188;
    gm_set_u32(R(3) + 72, R(11));
    R(11) = f + 80;
    gm_set_u32(R(3) + 104, R(0));
    R(0) = D_80429190;
    gm_set_u32(R(3) + 112, R(0));
    R(0) = D_80429194;
    gm_set_u32(R(3) + 116, R(0));
    R(0) = D_80429198;
    gm_set_u32(R(3) + 120, R(0));
    R(0) = D_8042919C;
    gm_set_u32(R(3) + 124, R(0));
    R(0) = D_804291A0;
    gm_set_u32(R(3) + 128, R(0));
    R(0) = D_804291A4;
    gm_set_u32(R(3) + 132, R(0));
    R(0) = D_804291A8;
    gm_set_u32(R(3) + 136, R(0));
    R(0) = D_804291AC;
    gm_set_u32(R(3) + 140, R(0));
    R(0) = D_804291B0;
    gm_set_u32(R(3) + 144, R(0));
    R(0) = D_804291B4;
    gm_set_u32(R(3) + 148, R(0));
    R(0) = D_804291B8;
    gm_set_u32(R(3) + 152, R(0));
    R(0) = D_804291BC;
    gm_set_u32(R(3) + 156, R(0));
    R(0) = D_804291C0;
    gm_set_u32(R(3) + 160, R(0));
    R(0) = D_804291C4;
    gm_set_u32(R(3) + 164, R(0));
    R(0) = D_804291C8;
    gm_set_u32(R(3) + 168, R(0));
    R(0) = D_804291CC;
    gm_set_u32(R(3) + 172, R(0));
    R(0) = D_804291D0;
    gm_set_u32(R(3) + 0, R(15));
    gm_set_u32(R(3) + 4, R(16));
    gm_set_u32(R(3) + 8, R(17));
    gm_set_u32(R(3) + 12, R(18));
    gm_set_u32(R(3) + 16, R(19));
    gm_set_u32(R(3) + 20, R(20));
    gm_set_u32(R(3) + 24, R(21));
    gm_set_u32(R(3) + 28, R(22));
    gm_set_u32(R(3) + 32, R(23));
    gm_set_u32(R(3) + 36, R(24));
    gm_set_u32(R(3) + 40, R(25));
    gm_set_u32(R(3) + 44, R(26));
    gm_set_u32(R(3) + 48, R(27));
    gm_set_u32(R(3) + 52, R(28));
    gm_set_u32(R(3) + 56, R(29));
    gm_set_u32(R(3) + 60, R(30));
    gm_set_u32(R(3) + 64, R(31));
    gm_set_u32(R(3) + 68, R(12));
    gm_set_u32(R(3) + 76, R(10));
    gm_set_u32(R(3) + 80, R(9));
    gm_set_u32(R(3) + 84, R(8));
    gm_set_u32(R(3) + 88, R(7));
    gm_set_u32(R(3) + 92, R(6));
    gm_set_u32(R(3) + 96, R(5));
    gm_set_u32(R(3) + 100, R(4));
    gm_set_u32(R(3) + 108, R(14));
    gm_set_u32(R(3) + 176, R(0));
}
/* 0x80107C70 fn_80107C70 (by use) */
static void dvderr_07c70(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(4));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
}
/* 0x80107C90 fn_80107C90 (by use); calls SCGetLanguage_801DD320 */
static void dvderr_07c90(GM_CTX) {
    I2_FN(0x80107C90u);
    R(31) = R(3);
    gm_set_u32(R(3) + 8, R(4));
    gm_set_u32(R(3) + 16, R(5));
    BL(0x80107CB0u, hle_SCGetLanguage);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x9u) <= 0) {
        R(3) = 0x80320000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_803221D8;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x80107CD4u:
            R(0) = 0;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107CE0u:
            R(0) = 1;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107CECu:
            R(0) = 4;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107CF8u:
            R(0) = 2;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D04u:
            R(0) = 3;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D10u:
            R(0) = 5;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D1Cu:
            R(0) = 6;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D28u:
            R(0) = 7;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D34u:
            R(0) = 8;
            gm_set_u32(R(31) + 4, R(0));
            break;
        case 0x80107D40u:
            R(0) = 9;
            gm_set_u32(R(31) + 4, R(0));
            break;
        default: rt_fatal("80107C90: jump table target %08X", ctx->ctr); return;
        }
    }
    R(0) = gm_u32(R(31) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 0, R(0));
    } else if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(31) + 4);
        if (CMPS(R(0), 1) == 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 2) == 0) {
            R(0) = 3;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 3) == 0) {
            R(0) = 5;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 0, R(0));
        }
    } else if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + 4);
        if (CMPS(R(0), 1) == 0) {
            R(0) = 2;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 2) == 0) {
            R(0) = 4;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 3) == 0) {
            R(0) = 6;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 4) == 0) {
            R(0) = 7;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 5) == 0) {
            R(0) = 8;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 6) == 0) {
            R(0) = 9;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            R(0) = 2;
            gm_set_u32(R(31) + 0, R(0));
        }
    } else if (CMPS(R(0), 3) == 0) {
        R(0) = gm_u32(R(31) + 4);
        if (CMPS(R(0), 7) == 0) {
            R(0) = 10;
            gm_set_u32(R(31) + 0, R(0));
        } else if (CMPS(R(0), 8) == 0) {
            R(0) = 11;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            R(0) = 10;
            gm_set_u32(R(31) + 0, R(0));
        }
    } else if (CMPS(R(0), 4) == 0) {
        R(0) = 12;
        gm_set_u32(R(31) + 0, R(0));
    }
    R(0) = 1;
    gm_set_u8(R(31) + 12, R(0));
}
/* ================================================================== dReset::Manage_c (the soft reset / power off manager) */
/* 0x80107EC0 CreateInstance__Q26dReset8Manage_cFPQ23EGG4Heap (the symbol map's name); calls
 * __nw__FUlPQ23EGG4Heapi_802B9240, fn_80107F20 */
static void reset_CreateInstance(GM_CTX) {
    I2_FN(0x80107EC0u);
    R(5) = 4;
    R(31) = R(3);
    R(3) = 64;
    R(4) = R(31);
    BL(0x80107EE4u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        BL(0x80107EF4u, hle_fn_80107F20);
    }
    gm_set_u32(D_8042A2AC, R(3));
}
/* 0x80107F10 GetInstance__Q26dReset8Manage_cFv (the symbol map's name) */
static void reset_GetInstance(GM_CTX) {
    R(3) = gm_u32(D_8042A2AC);
}
/* 0x80107F20 fn_80107F20 (by use); calls fn_80107FC0 */
static void reset_07f20(GM_CTX) {
    I2_FN(0x80107F20u);
    R(5) = 0;
    R(0) = 5;
    R(31) = R(3);
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(5));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u8(R(3) + 24, R(5));
    gm_set_u8(R(3) + 25, R(5));
    gm_set_u8(R(3) + 26, R(5));
    gm_set_u8(R(3) + 27, R(5));
    gm_set_u8(R(3) + 28, R(5));
    gm_set_u32(R(3) + 32, R(5));
    gm_set_u32(R(3) + 36, R(5));
    gm_set_u32(R(3) + 40, R(5));
    gm_set_u8(R(3) + 44, R(5));
    gm_set_u8(R(3) + 45, R(5));
    gm_set_u8(R(3) + 46, R(5));
    gm_set_u8(R(3) + 47, R(5));
    gm_set_u8(R(3) + 48, R(5));
    gm_set_u32(R(3) + 52, R(5));
    gm_set_u32(R(3) + 56, R(5));
    gm_set_u8(R(3) + 60, R(5));
    gm_set_u8(R(3) + 61, R(5));
    gm_set_u8(R(3) + 62, R(5));
    BL(0x80107FA0u, hle_fn_80107FC0);
    R(3) = R(31);
}
/* 0x80107FC0 fn_80107FC0 (by use); calls __nw__FUlPQ23EGG4Heapi_802B9240, fn_802BB030, fn_80108BE0,
 * fn_80108BF0 */
static void reset_07fc0(GM_CTX) {
    I2_FN(0x80107FC0u);
    gptr f = gm_frame_sp;
    R(5) = 4;
    R(31) = R(3);
    R(3) = 36;
    R(4) = gm_u32(R(31) + 0);
    BL(0x80107FE4u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(D_8042A2A8);
        R(6) = 0x43300000u;
        gm_set_u32(f + 8, R(0));
        R(4) = f + 8;
        R(7) = gm_u32(MVIDEO_M_VIDEO);
        R(5) = 1;
        LFS(1, F_0__D270);
        R(8) = gm_u32(R(7) + 0);
        gm_set_u32(f + 16, R(6));
        FMR(2, 1);
        R(7) = gm_u16(R(8) + 4);
        gm_set_u32(f + 20, R(7));
        R(0) = gm_u16(R(8) + 6);
        LFD(4, D_I2F_U);
        LFD(0, f + 16);
        gm_set_u32(f + 28, R(0));
        FS(3, F(0) - F(4));
        gm_set_u32(f + 24, R(6));
        LFD(0, f + 24);
        FS(4, F(0) - F(4));
        BL(0x80108040u, hle_fn_802BB030);
    }
    gm_set_u32(R(31) + 4, R(3));
    R(3) = R(31);
    BL(0x8010804Cu, hle_fn_80108BE0);
    R(3) = R(31);
    BL(0x80108054u, hle_fn_80108BF0);
}
/* 0x80108070 fn_80108070 (by use); calls fn_80108BE0, fn_80108BF0 */
static void reset_08070(GM_CTX) {
    I2_FN(0x80108070u);
    R(0) = 5;
    R(31) = 0;
    R(30) = R(3);
    gm_set_u32(R(3) + 8, R(31));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 20, R(0));
    BL(0x801080A0u, hle_fn_80108BE0);
    R(3) = R(30);
    BL(0x801080A8u, hle_fn_80108BF0);
    gm_set_u8(R(30) + 24, R(31));
    gm_set_u8(R(30) + 25, R(31));
    gm_set_u8(R(30) + 26, R(31));
    gm_set_u8(R(30) + 27, R(31));
    gm_set_u8(R(30) + 28, R(31));
    gm_set_u32(R(30) + 32, R(31));
    gm_set_u32(R(30) + 36, R(31));
    gm_set_u32(R(30) + 40, R(31));
    gm_set_u8(R(30) + 45, R(31));
    gm_set_u8(R(30) + 46, R(31));
    gm_set_u8(R(30) + 47, R(31));
    gm_set_u8(R(30) + 48, R(31));
}
/* 0x801080F0 Calculate__Q26dReset8Manage_cFv (the symbol map's name); calls fn_801084E0 */
static void reset_Calculate(GM_CTX) {
    I2_FN(0x801080F0u);
    R(31) = R(3);
    BL(0x80108108u, hle_fn_801084E0);
    R(3) = gm_u32(R(31) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BL_CTR(0x8010811Cu);
}
/* 0x80108130 Draw__Q26dReset8Manage_cFv (the symbol map's name) */
static void reset_Draw(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x80108150 BootComplete__Q26dReset8Manage_cFv (the symbol map's name) */
static void reset_BootComplete(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 60, R(0));
}
/* 0x80108160 ActiveSaveWindow__Q26dReset8Manage_cFb (the symbol map's name) */
static void reset_ActiveSaveWindow(GM_CTX) {
    gm_set_u8(R(3) + 61, R(4));
}
/* 0x80108170 PermitSoftReset__Q26dReset8Manage_cFb (the symbol map's name) */
static void reset_PermitSoftReset(GM_CTX) {
    gm_set_u8(R(3) + 44, R(4));
}
/* 0x80108180 fn_80108180 (by use); calls GetInstance__Q24dHbm8Manage_cFv, fn_800E0430 */
static void reset_08180(GM_CTX) {
    I2_FN(0x80108180u);
    R(0) = gm_u8(R(3) + 47);
    R(31) = 0;
    R(30) = 0;
    R(29) = 0;
    R(28) = R(3);
    if (CMPS(R(0), 0) == 0) {
        BL(0x801081BCu, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(0) = gm_u32(R(3) + 464);
        if (CMPS(R(0), 2) != 0) {
            R(29) = 1;
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
        BL(0x801081DCu, hle_fn_800E0430);
        if (CMPS(R(3), 0) == 0) {
            R(30) = 1;
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u8(R(28) + 61);
        if (CMPS(R(0), 0) == 0) {
            R(31) = 1;
        }
    }
    R(3) = R(31);
}
/* 0x80108230 SetSoftResetFinish__Q26dReset8Manage_cFv (the symbol map's name); calls hle_fn_80194DA0 */
static void reset_SetSoftResetFinish(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) != 0) return;
    R(0) = gm_u32(R(3) + 40);
    if (CMPS(R(0), 1) != 0) return;
    R(0) = 2;
    gm_set_u32(R(3) + 40, R(0));
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    hle_fn_80194DA0(ctx, base); return;
}
/* 0x80108260 SetSoftResetScene__Q26dReset8Manage_cFv (the symbol map's name); calls fn_80108180,
 * fn_800E1DD0 */
static void reset_SetSoftResetScene(GM_CTX) {
    I2_FN(0x80108260u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(3) + 40);
        if (CMPS(R(0), 0) == 0) {
            BL(0x80108290u, hle_fn_80108180);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(31) + 60);
                if (CMPS(R(0), 0) != 0) {
                    BL(0x801082A8u, hle_fn_800E1DD0);
                }
                R(0) = 1;
                gm_set_u32(R(31) + 40, R(0));
            }
        }
    }
}
/* 0x801082D0 PostDeleteScene__Q26dReset8Manage_cFv (the symbol map's name); calls
 * AllWarningEnd__17dWarningManager_cFb_8010E490 */
static void reset_PostDeleteScene(GM_CTX) {
    I2_FN(0x801082D0u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u8(R(3) + 45);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 40);
            if (CMPS(R(0), 1) == 0) {
                R(3) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
                R(4) = 0;
                BL(0x80108314u, hle_AllWarningEnd__17dWarningManager_cFb);
                R(0) = 0;
                gm_set_u8(R(31) + 45, R(0));
            }
        }
    }
}
/* 0x80108330 IsFaderBlank__Q26dReset8Manage_cCFv (the symbol map's name) */
static void reset_IsFaderBlank(GM_CTX) {
    I2_FN(0x80108330u);
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BL_CTR(0x80108350u);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x80108370 getStatus__Q23EGG10ColorFaderCFv (the symbol map's name) */
static void reset_getStatus(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}
/* 0x80108380 fn_80108380 (by use) */
static void reset_08380(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 25, R(0));
}
/* 0x80108390 fn_80108390 (by use) */
static void reset_08390(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 24, R(0));
}
/* 0x801083A0 fn_801083A0 (by use) */
static void reset_083a0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 32, R(0));
}
/* 0x801083B0 fn_801083B0 (by use) */
static void reset_083b0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 36, R(0));
}
/* 0x801083C0 fn_801083C0 (by use) */
static void reset_083c0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 28, R(0));
}
/* 0x801083D0 fn_801083D0 (by use); calls fn_80108C60, fn_80108CF0 */
static void reset_083d0(GM_CTX) {
    I2_FN(0x801083D0u);
    R(31) = R(3);
    BL(0x801083E8u, hle_fn_80108C60);
    R(12) = gm_u32(R(31) + 56);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        BL_CTR(0x801083FCu);
    }
    R(3) = R(31);
    BL(0x80108404u, hle_fn_80108CF0);
}
/* 0x80108420 fn_80108420 (by use); calls fn_801B3670, fn_801B3B40, OSReturnToMenu, fn_801B3590,
 * fn_801B3790 */
static void reset_08420(GM_CTX) {
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) return;
                    fn_801B3670(ctx, base); return;
                    return;
                }
                hle_fn_801B3B40(ctx, base); return;
                return;
            }
            hle_OSReturnToMenu(ctx, base); return;
            return;
        }
        fn_801B3590(ctx, base); return;
        return;
    }
    R(3) = 0;
    fn_801B3790(ctx, base); return;
}
/* 0x80108470 fn_80108470 (by use); calls fn_80107860, fn_801086B0, fn_80108670 */
static void reset_08470(GM_CTX) {
    I2_FN(0x80108470u);
    R(31) = R(3);
    R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
    BL(0x8010848Cu, hle_fn_80107860);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 44);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x801084B8u, hle_fn_801086B0);
        }
    } else {
        R(3) = R(31);
        R(4) = 2;
        BL(0x801084A0u, hle_fn_80108670);
    }
}
/* 0x801084D0 fn_801084D0 (by use) */
static void reset_084d0(GM_CTX) {
}
/* 0x801084E0 fn_801084E0 (by use); calls fn_80108EA0, fn_80108EF0, GetInstance__Q24dHbm8Manage_cFv,
 * fn_80108660, hle___ptmf_scall, fn_80108D80, fn_80108BE0, fn_80108BF0 */
static void reset_084e0(GM_CTX) {
    I2_FN(0x801084E0u);
    R(31) = R(3);
    BL(0x801084FCu, hle_fn_80108EA0);
    R(30) = R(3);
    BL(0x80108504u, hle_fn_80108EF0);
    if (CMPS(R(30), 0) == 0) {
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 8);
            if (CMPS(R(0), 0) == 0) {
                BL(0x80108584u, hle_GetInstance__Q24dHbm8Manage_cFv);
                R(0) = gm_u32(R(3) + 464);
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(31);
                    R(4) = 2;
                    BL(0x8010859Cu, hle_fn_80108660);
                }
            }
        } else {
            R(0) = gm_u32(R(31) + 8);
            if (CMPS(R(0), 3) != 0) {
                if (CMPS(R(0), 5) != 0) {
                    if (CMPS(R(0), 2) != 0) {
                        R(0) = gm_u32(R(31) + 12);
                        if (CMPS(R(0), 5) != 0) {
                            R(3) = R(31);
                            R(4) = 3;
                            BL(0x80108570u, hle_fn_80108660);
                        }
                    } else {
                        R(0) = gm_u32(R(31) + 12);
                        if (CMPS(R(0), 1) != 0) {
                            R(0) = gm_u32(R(31) + 12);
                            if (CMPS(R(0), 5) != 0) {
                                R(3) = R(31);
                                R(4) = 3;
                                BL(0x80108570u, hle_fn_80108660);
                            }
                        }
                    }
                }
            }
        }
    } else {
        R(0) = gm_u32(R(31) + 8);
        if (CMPS(R(0), 4) != 0) {
            R(3) = R(31);
            R(4) = 4;
            BL(0x80108524u, hle_fn_80108660);
        }
    }
    R(6) = gm_u32(R(31) + 12);
    if (CMPS(R(6), 6) != 0) {
        R(3) = gm_u32(R(31) + 8);
        R(0) = ((int32_t)R(6) * 12);
        R(4) = 0x802F0000u;
        gm_set_u32(R(31) + 16, R(3));
        R(5) = 6;
        R(4) = D_802F4A38;
        gm_set_u32(R(31) + 8, R(6));
        R(3) = R(31);
        gm_set_u32(R(31) + 12, R(5));
        R(12) = R(4) + R(0);
        BL(0x801085D4u, hle___ptmf_scall);
        R(0) = R(0) | 0x0u;
    }
    R(3) = R(31);
    BL(0x801085E0u, hle_fn_80108D80);
    R(0) = gm_u32(R(31) + 8);
    R(4) = 0x802F0000u;
    R(4) = D_802F4A80;
    R(3) = R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x801085FCu, hle___ptmf_scall);
    R(0) = R(0) | 0x0u;
    R(0) = gm_u8(R(31) + 26);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80108614u, hle_fn_80108BE0);
    }
    R(0) = gm_u8(R(31) + 27);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80108628u, hle_fn_80108BF0);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 24, R(0));
    gm_set_u8(R(31) + 25, R(0));
    gm_set_u8(R(31) + 26, R(0));
    gm_set_u8(R(31) + 27, R(0));
    gm_set_u8(R(31) + 28, R(0));
}
/* 0x80108660 fn_80108660 (by use) */
static void reset_08660(GM_CTX) {
    gm_set_u32(R(3) + 12, R(4));
}
/* 0x80108670 fn_80108670 (by use); calls fn_80108660, fn_80108D00 */
static void reset_08670(GM_CTX) {
    I2_FN(0x80108670u);
    R(31) = R(3);
    gm_set_u32(R(3) + 20, R(4));
    R(4) = 5;
    BL(0x80108690u, hle_fn_80108660);
    R(3) = R(31);
    BL(0x80108698u, hle_fn_80108D00);
}
/* 0x801086B0 fn_801086B0 (by use); calls fn_80108660, fn_80108D00 */
static void reset_086b0(GM_CTX) {
    I2_FN(0x801086B0u);
    R(4) = 1;
    R(0) = 1;
    R(31) = R(3);
    gm_set_u8(R(3) + 46, R(0));
    BL(0x801086D4u, hle_fn_80108660);
    R(3) = R(31);
    BL(0x801086DCu, hle_fn_80108D00);
}
/* 0x801086F0 fn_801086F0: a dReset::Manage_c state function (member pointer 0 of the table at
 * 0x802F4A40; by use); calls fn_801084D0 */
static void reset_ptmf00(GM_CTX) {
    I2_FN(0x801086F0u);
    R(4) = D_804291D8;
    R(31) = R(3);
    BL(0x8010870Cu, hle_fn_801084D0);
    R(0) = 5;
    gm_set_u32(R(31) + 20, R(0));
}
/* 0x80108730 fn_80108730: a dReset::Manage_c state function (member pointer 6 of the table at
 * 0x802F4A40; by use); calls fn_80108470, fn_80108670 */
static void reset_ptmf06(GM_CTX) {
    R(0) = gm_u8(R(3) + 27);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 28);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 26);
            if (CMPS(R(0), 0) == 0) return;
            hle_fn_80108470(ctx, base); return;
            return;
        }
        R(4) = 3;
        hle_fn_80108670(ctx, base); return;
        return;
    }
    R(4) = 4;
    hle_fn_80108670(ctx, base); return;
}
/* 0x80108770 fn_80108770: a dReset::Manage_c state function (member pointer 1 of the table at
 * 0x802F4A40; by use); calls fn_801084D0, hle_fn_800B4540, fn_801087E0, fn_80108D70 */
static void reset_ptmf01(GM_CTX) {
    I2_FN(0x80108770u);
    R(4) = 0x80320000u;
    R(4) = D_80322200;
    R(31) = R(3);
    BL(0x80108790u, hle_fn_801084D0);
    R(0) = gm_u8(R(31) + 46);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(31) + 46, R(3));
        gm_set_u32(R(31) + 40, R(3));
        gm_set_u8(R(31) + 45, R(0));
        BL(0x801087B4u, hle_fn_800B4540);
        BL(0x801087B8u, hle_fn_801087E0);
        R(3) = R(31);
        BL(0x801087C0u, hle_fn_80108D70);
    }
}
/* 0x801087E0 fn_801087E0 (by use) */
static void reset_087e0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(DWARNINGMANAGER_C_M_WARNINGCHECK, R(0));
}
/* 0x801087F0 fn_801087F0: a dReset::Manage_c state function (member pointer 7 of the table at
 * 0x802F4A40; by use); calls IsFaderBlank__Q26dReset8Manage_cCFv, fn_801BDE50, fn_80108D60,
 * fn_80108070 */
static void reset_ptmf07(GM_CTX) {
    I2_FN(0x801087F0u);
    R(31) = R(3);
    BL(0x80108808u, hle_IsFaderBlank__Q26dReset8Manage_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 40);
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(31) + 4);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            BL_CTR(0x80108834u);
            R(3) = 0;
            BL(0x8010883Cu, hle_fn_801BDE50);
            R(3) = R(31);
            BL(0x80108844u, hle_fn_80108D60);
            R(3) = R(31);
            BL(0x8010884Cu, hle_fn_80108070);
        }
    }
}
/* 0x80108860 fn_80108860: a dReset::Manage_c state function (member pointer 2 of the table at
 * 0x802F4A40; by use); calls fn_801084D0 */
static void reset_ptmf02(GM_CTX) {
    R(4) = D_804291E0;
    hle_fn_801084D0(ctx, base); return;
}
/* 0x80108870 fn_80108870: a dReset::Manage_c state function (member pointer 8 of the table at
 * 0x802F4A40; by use); calls fn_80108470, fn_80108670, GetInstance__Q24dHbm8Manage_cFv,
 * fn_80108660, fn_8010A090 */
static void reset_ptmf08(GM_CTX) {
    I2_FN(0x80108870u);
    R(31) = 0;
    R(30) = R(3);
    R(4) = gm_u32(R(3) + 36);
    if (CMPS(R(4), 0) != 0) {
        if (CMPS(R(4), 2) != 0) {
            R(0) = gm_u32(R(3) + 32);
            if (CMPS(R(0), 2) == 0) {
                R(0) = 0;
                gm_set_u32(R(3) + 32, R(0));
                R(3) = R(30);
                BL(0x801089C0u, hle_fn_80108470);
                R(31) = 1;
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(3) + 36, R(0));
            R(3) = R(30);
            R(4) = 4;
            BL(0x8010899Cu, hle_fn_80108670);
            R(31) = 1;
        }
    } else {
        R(0) = gm_u32(R(3) + 32);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(4), 2) != 0) {
                R(0) = gm_u32(R(3) + 32);
                if (CMPS(R(0), 2) == 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 32, R(0));
                    R(3) = R(30);
                    BL(0x801089C0u, hle_fn_80108470);
                    R(31) = 1;
                }
            } else {
                R(0) = 0;
                gm_set_u32(R(3) + 36, R(0));
                R(3) = R(30);
                R(4) = 4;
                BL(0x8010899Cu, hle_fn_80108670);
                R(31) = 1;
            }
        } else {
            R(0) = gm_u8(R(3) + 25);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(3) + 24);
                if (CMPS(R(0), 0) == 0) {
                    BL(0x801088D8u, hle_GetInstance__Q24dHbm8Manage_cFv);
                    R(0) = gm_u32(R(3) + 464);
                    if (CMPS(R(0), 2) != 0) {
                        R(0) = gm_u8(R(30) + 27);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = gm_u8(R(30) + 26);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(30);
                                R(4) = 0;
                                BL(0x8010897Cu, hle_fn_80108660);
                            } else {
                                R(3) = R(30);
                                BL(0x8010896Cu, hle_fn_80108470);
                            }
                        } else {
                            R(3) = R(30);
                            R(4) = 4;
                            BL(0x80108954u, hle_fn_80108670);
                        }
                    } else {
                        R(0) = gm_u8(R(30) + 27);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = gm_u8(R(30) + 26);
                            if (CMPS(R(0), 0) != 0) {
                                BL(0x80108920u, hle_GetInstance__Q24dHbm8Manage_cFv);
                                R(4) = 1;
                                BL(0x80108928u, hle_fn_8010A090);
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = 1;
                                    gm_set_u32(R(30) + 32, R(0));
                                }
                            }
                        } else {
                            BL(0x801088F4u, hle_GetInstance__Q24dHbm8Manage_cFv);
                            R(4) = 2;
                            BL(0x801088FCu, hle_fn_8010A090);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = 1;
                                gm_set_u32(R(30) + 36, R(0));
                            }
                        }
                    }
                } else {
                    BL(0x801088CCu, hle_fn_80108470);
                    R(31) = 1;
                }
            } else {
                R(4) = 2;
                BL(0x801088B8u, hle_fn_80108670);
            }
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = gm_u32(R(30) + 4);
        R(4) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BL_CTR(0x801089E4u);
    }
}
/* 0x80108A00 fn_80108A00: a dReset::Manage_c state function (member pointer 3 of the table at
 * 0x802F4A40; by use); calls fn_801084D0 */
static void reset_ptmf03(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_8032220C;
    hle_fn_801084D0(ctx, base); return;
}
/* 0x80108A10 fn_80108A10: a dReset::Manage_c state function (member pointer 9 of the table at
 * 0x802F4A40; by use); calls fn_80108EF0, fn_80108660, fn_80108670 */
static void reset_ptmf09(GM_CTX) {
    I2_FN(0x80108A10u);
    R(31) = R(3);
    BL(0x80108A28u, hle_fn_80108EF0);
    if (CMPS(R(3), 0) == 0) {
        R(4) = gm_u32(R(31) + 16);
        R(3) = R(31);
        BL(0x80108A84u, hle_fn_80108660);
    } else {
        R(0) = gm_u8(R(31) + 27);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + 26);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                R(4) = 2;
                BL(0x80108A6Cu, hle_fn_80108670);
                R(0) = 1;
                gm_set_u8(R(31) + 62, R(0));
            }
        } else {
            R(3) = R(31);
            R(4) = 4;
            BL(0x80108A48u, hle_fn_80108670);
            R(0) = 1;
            gm_set_u8(R(31) + 62, R(0));
        }
    }
}
/* 0x80108AA0 fn_80108AA0: a dReset::Manage_c state function (member pointer 4 of the table at
 * 0x802F4A40; by use); calls fn_801084D0, fn_80108E80 */
static void reset_ptmf04(GM_CTX) {
    I2_FN(0x80108AA0u);
    R(4) = 0x80320000u;
    R(4) = D_80322218;
    R(31) = R(3);
    BL(0x80108AC0u, hle_fn_801084D0);
    R(3) = R(31);
    BL(0x80108AC8u, hle_fn_80108E80);
}
/* 0x80108AE0 fn_80108AE0: a dReset::Manage_c state function (member pointer 10 of the table at
 * 0x802F4A40; by use) */
static void reset_ptmf10(GM_CTX) {
}
/* 0x80108AF0 fn_80108AF0: a dReset::Manage_c state function (member pointer 5 of the table at
 * 0x802F4A40; by use); calls fn_801084D0, fn_80108D70 */
static void reset_ptmf05(GM_CTX) {
    I2_FN(0x80108AF0u);
    R(4) = 0x80320000u;
    R(4) = D_80322224;
    R(31) = R(3);
    BL(0x80108B10u, hle_fn_801084D0);
    R(3) = R(31);
    BL(0x80108B18u, hle_fn_80108D70);
}
/* 0x80108B30 fn_80108B30: a dReset::Manage_c state function (member pointer 11 of the table at
 * 0x802F4A40; by use); calls fn_80108EF0, fn_80108E80, fn_80108D70,
 * IsFaderBlank__Q26dReset8Manage_cCFv, fn_800E0430, fn_801083D0, fn_80108420 */
static void reset_ptmf11(GM_CTX) {
    I2_FN(0x80108B30u);
    R(30) = R(3);
    R(0) = gm_u8(R(3) + 62);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80108B58u, hle_fn_80108EF0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x80108B68u, hle_fn_80108E80);
            R(3) = R(30);
            BL(0x80108B70u, hle_fn_80108D70);
        }
    }
    R(3) = R(30);
    BL(0x80108B78u, hle_IsFaderBlank__Q26dReset8Manage_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
        R(31) = 0;
        BL(0x80108B8Cu, hle_fn_800E0430);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(30) + 61);
            if (CMPS(R(0), 0) == 0) {
                R(31) = 1;
            } else {
                BL(0x80108BA4u, hle_fn_80108EF0);
                if (CMPS(R(3), 0) != 0) {
                    R(31) = 1;
                }
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(30);
            BL(0x80108BC0u, hle_fn_801083D0);
            R(3) = R(30);
            BL(0x80108BC8u, hle_fn_80108420);
        }
    }
}
/* 0x80108BE0 fn_80108BE0 (by use); calls fn_801B6640 */
static void reset_08be0(GM_CTX) {
    R(3) = 0x80110000u;
    R(3) = FN_80108C00;
    hle_fn_801B6640(ctx, base); return;
}
/* 0x80108BF0 fn_80108BF0 (by use); calls fn_801B6730 */
static void reset_08bf0(GM_CTX) {
    R(3) = 0x80110000u;
    R(3) = FN_80108C30;
    hle_fn_801B6730(ctx, base); return;
}
/* 0x80108C00 fn_80108C00 (by use); calls GetInstance__Q26dReset8Manage_cFv */
static void reset_08c00(GM_CTX) {
    I2_FN(0x80108C00u);
    R(31) = 1;
    BL(0x80108C18u, hle_GetInstance__Q26dReset8Manage_cFv);
    gm_set_u8(R(3) + 26, R(31));
}
/* 0x80108C30 fn_80108C30 (by use); calls GetInstance__Q26dReset8Manage_cFv */
static void reset_08c30(GM_CTX) {
    I2_FN(0x80108C30u);
    R(31) = 1;
    BL(0x80108C48u, hle_GetInstance__Q26dReset8Manage_cFv);
    gm_set_u8(R(3) + 27, R(31));
}
/* 0x80108C60 fn_80108C60 (by use); calls fn_801BDE50, fn_801BDCB0, VIWaitForRetrace_801BCCF0,
 * hle_fn_801C37B0, OSDisableInterrupts_801B1140, OSGetCurrentThread, OSCancelThread_801B5490,
 * hle_GXSetCurrentGXThread ... */
static void reset_08c60(GM_CTX) {
    I2_FN(0x80108C60u);
    R(3) = 1;
    BL(0x80108C7Cu, hle_fn_801BDE50);
    BL(0x80108C80u, hle_fn_801BDCB0);
    BL(0x80108C84u, hle_VIWaitForRetrace);
    BL(0x80108C88u, hle_VIWaitForRetrace);
    BL(0x80108C8Cu, hle_fn_801C37B0);
    R(31) = R(3);
    BL(0x80108C94u, hle_OSDisableInterrupts);
    R(30) = R(3);
    BL(0x80108C9Cu, hle_OSGetCurrentThread);
    if (CMPU(R(31), R(3)) != 0) {
        R(3) = R(31);
        BL(0x80108CACu, hle_OSCancelThread);
        BL(0x80108CB0u, hle_GXSetCurrentGXThread);
    }
    BL(0x80108CB4u, hle_fn_801C4AD0);
    BL(0x80108CB8u, hle_fn_801C4CE0);
    BL(0x80108CBCu, hle_GXDrawDone);
    R(3) = R(30);
    BL(0x80108CC4u, hle_OSRestoreInterrupts);
    R(3) = 0;
    BL(0x80108CCCu, hle_fn_801C51B0);
    BL(0x80108CD0u, hle_VIWaitForRetrace);
}
/* 0x80108CF0 fn_80108CF0 (by use); calls LCDisable_801AC6E0 */
static void reset_08cf0(GM_CTX) {
    hle_LCDisable(ctx, base); return;
}
/* 0x80108D00 fn_80108D00 (by use); calls hle_fn_800DC9A0 */
static void reset_08d00(GM_CTX) {
    I2_FN(0x80108D00u);
    R(31) = 0;
    R(30) = 0;
    for (;;) {
        R(0) = gm_u32(DREMOCONMNG_C_M_INSTANCE);
        R(3) = R(0) + R(31);
        R(3) = gm_u32(R(3) + 4);
        BL(0x80108D2Cu, hle_fn_800DC9A0);
        R(30) = R(30) + 1;
        R(31) = R(31) + 4;
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* 0x80108D60 fn_80108D60 (by use) */
static void reset_08d60(GM_CTX) {
}
/* 0x80108D70 fn_80108D70 (by use) */
static void reset_08d70(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 47, R(0));
}
/* 0x80108D80 fn_80108D80 (by use); calls fn_800E0430, fn_80108EF0, hle_fn_802BB0E0 */
static void reset_08d80(GM_CTX) {
    I2_FN(0x80108D80u);
    R(29) = R(3);
    R(0) = gm_u8(R(3) + 47);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 48);
        R(30) = 0;
        R(31) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(31) = 1;
        } else {
            R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
            BL(0x80108DC4u, hle_fn_800E0430);
            if (CMPS(R(3), 0) != 0) {
                R(31) = 1;
            }
        }
        if (CMPS(R(31), 0) == 0) {
            R(0) = gm_u8(R(29) + 61);
            if (CMPS(R(0), 0) == 0) {
                R(30) = 1;
            }
        }
        R(0) = gm_u8(R(29) + 62);
        R(31) = 0;
        if (CMPS(R(0), 0) != 0) {
            BL(0x80108DFCu, hle_fn_80108EF0);
            if (CMPS(R(3), 0) != 0) {
                R(31) = 1;
            }
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = gm_u32(R(29) + 4);
            R(4) = 30;
            BL(0x80108E24u, hle_fn_802BB0E0);
            R(3) = gm_u32(R(29) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            BL_CTR(0x80108E38u);
            R(12) = gm_u32(R(29) + 52);
            if (CMPS(R(12), 0) != 0) {
                R(3) = 30;
                ctx->ctr = R(12);
                BL_CTR(0x80108E50u);
            }
            R(0) = 0;
            gm_set_u8(R(29) + 47, R(0));
        } else if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(R(29) + 4);
            R(4) = 30;
            BL(0x80108E24u, hle_fn_802BB0E0);
            R(3) = gm_u32(R(29) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            BL_CTR(0x80108E38u);
            R(12) = gm_u32(R(29) + 52);
            if (CMPS(R(12), 0) != 0) {
                R(3) = 30;
                ctx->ctr = R(12);
                BL_CTR(0x80108E50u);
            }
            R(0) = 0;
            gm_set_u8(R(29) + 47, R(0));
        }
    }
}
/* 0x80108E80 fn_80108E80 (by use) */
static void reset_08e80(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 47, R(0));
    R(3) = gm_u32(R(3) + 4);
    R(4) = 1;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x80108EA0 fn_80108EA0 (by use) */
static void reset_08ea0(GM_CTX) {
    R(4) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    R(3) = 0;
    R(0) = gm_u32(R(4) + 116);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(4) + 120);
        R(0) = 1;
        if (CMPS(R(4), 1) != 0) {
            if (CMPS(R(4), 5) != 0) {
                R(0) = 0;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
        }
    }
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x80108EF0 fn_80108EF0 (by use); calls isErrorOccured__9dDvdErr_cFv */
static void reset_08ef0(GM_CTX) {
    R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
    hle_isErrorOccured__9dDvdErr_cFv(ctx, base); return;
}
/* 0x80108F00 fn_80108F00: dReset's unit static init */
static void reset_sinit(GM_CTX) {
    R(0) = 255;
    gm_set_u32(D_8042A2A8, R(0));
}
/* ================================================================== dHbm::Manage_c (the HOME Menu's driver) */
/* 0x80108F10 fn_80108F10 (by use); calls fn_802D3700 */
static void hbm_08f10(GM_CTX) {
    R(3) = gm_u32(MVIDEO_M_VIDEO);
    R(5) = 6;
    R(4) = gm_u32(R(3) + 0);
    R(3) = gm_u16(R(4) + 4);
    R(4) = gm_u16(R(4) + 6);
    hle_fn_802D3700(ctx, base); return;
}
/* 0x80108F30 fn_80108F30 (by use); calls fn_802D3370 */
static void hbm_08f30(GM_CTX) {
    hle_fn_802D3370(ctx, base); return;
}
/* 0x80108F40 fn_80108F40 (by use); calls fn_802C02C0 */
static void hbm_08f40(GM_CTX) {
    R(0) = gm_u8(R(3) + 24);
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(0) = R(0) & 0xFEu;
    R(7) = -1;
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    R(0) = R(0) | 0x30u;
    gm_set_u8(R(3) + 24, R(0));
    hle_fn_802C02C0(ctx, base); return;
}
/* 0x80108F70 fn_80108F70 (by use); calls GXSetViewport, GXSetScissor, hle_fn_801C9D20,
 * hle_C_MTXOrtho, GXSetProjection, load__10mTexture_cFUi, hle_GXSetNumChans,
 * hle_GXSetNumTexGens ... */
static void hbm_08f70(GM_CTX) {
    I2_FN(0x80108F70u);
    gptr f = gm_frame_sp;
    LFS(1, F_0__D280);
    R(0) = 0x43300000u;
    LFD(4, D_I2F_U__D288);
    FMR(2, 1);
    FMR(5, 1);
    LFS(6, F_1__D284);
    R(29) = R(4);
    R(28) = R(3);
    R(31) = gm_u16(R(3) + 4);
    gm_set_u32(f + 84, R(31));
    R(30) = gm_u16(R(3) + 6);
    gm_set_u32(f + 80, R(0));
    LFD(0, f + 80);
    gm_set_u32(f + 92, R(30));
    FS(3, F(0) - F(4));
    gm_set_u32(f + 88, R(0));
    LFD(0, f + 88);
    FS(4, F(0) - F(4));
    BL(0x80108FD8u, hle_GXSetViewport);
    R(5) = R(31);
    R(6) = R(30);
    R(3) = 0;
    R(4) = 0;
    BL(0x80108FECu, hle_GXSetScissor);
    R(3) = 0;
    R(4) = 0;
    BL(0x80108FF8u, hle_fn_801C9D20);
    LFS(1, F_0__D280);
    R(3) = f + 16;
    LFS(2, F_1__D284);
    FMR(3, 1);
    FMR(4, 2);
    FMR(5, 1);
    FMR(6, 2);
    BL(0x80109018u, hle_C_MTXOrtho);
    R(3) = f + 16;
    R(4) = 1;
    BL(0x80109024u, hle_GXSetProjection);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80109030u, hle_load__10mTexture_cFUi);
    R(3) = 0;
    BL(0x80109038u, hle_GXSetNumChans);
    R(3) = 1;
    BL(0x80109040u, hle_GXSetNumTexGens);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8010905Cu, hle_GXSetTexCoordGen2);
    R(3) = 0;
    BL(0x80109064u, hle_GXSetNumIndStages);
    R(3) = 1;
    BL(0x8010906Cu, hle_GXSetNumTevStages);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x80109080u, hle_GXSetTevOrder);
    R(3) = 0;
    R(4) = 15;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80109098u, hle_GXSetTevColorIn);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x801090B4u, hle_GXSetTevColorOp);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 7;
    BL(0x801090CCu, hle_GXSetTevAlphaIn);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x801090E8u, hle_GXSetTevAlphaOp);
    R(3) = 1;
    BL(0x801090F0u, hle_GXSetZCompLoc);
    R(3) = 0;
    R(4) = 1;
    R(5) = 1;
    R(6) = 15;
    BL(0x80109104u, hle_GXSetBlendMode);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x80109114u, hle_GXSetZMode);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8010912Cu, hle_GXSetAlphaCompare);
    LFS(1, F_0__D280);
    R(31) = 0;
    gm_set_u32(f + 12, R(31));
    R(4) = f + 12;
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80109150u, hle_GXSetFog);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80109160u, hle_GXSetFogRangeAdj);
    R(3) = 0;
    BL(0x80109168u, hle_GXSetCullMode);
    R(3) = 1;
    BL(0x80109170u, hle_GXSetDither);
    R(0) = gm_u32(R(29) + 0);
    R(4) = f + 8;
    gm_set_u32(f + 8, R(0));
    R(3) = 1;
    BL(0x80109184u, hle_GXSetTevColor);
    R(3) = 0x80370000u;
    R(4) = 0;
    R(3) = D_80377C58;
    BL(0x80109194u, hle_GXLoadPosMtxImm);
    R(3) = 0;
    BL(0x8010919Cu, hle_GXSetCurrentMtx);
    BL(0x801091A0u, hle_GXClearVtxDesc);
    R(3) = 9;
    R(4) = 1;
    BL(0x801091ACu, hle_GXSetVtxDesc);
    R(3) = 13;
    R(4) = 1;
    BL(0x801091B8u, hle_GXSetVtxDesc);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x801091D0u, hle_GXSetVtxAttrFmt);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x801091E8u, hle_GXSetVtxAttrFmt);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x801091F8u, hle_GXBegin);
    R(3) = 0xCC010000u;
    R(0) = 1;
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(31));
    gm_set_u8(D_CC008000, R(0));
}
/* 0x80109260 fn_80109260 (by use); calls fn_80108F10, fn_80108F40 */
static void hbm_09260(GM_CTX) {
    I2_FN(0x80109260u);
    R(0) = gm_u32(D_8042A2B0);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8010927Cu, hle_fn_80108F10);
        gm_set_u32(D_8042A2B0, R(3));
    }
    R(3) = gm_u32(D_8042A2B0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80109290u, hle_fn_80108F40);
    }
}
/* 0x801092A0 fn_801092A0 (by use); calls fn_80108F30 */
static void hbm_092a0(GM_CTX) {
    I2_FN(0x801092A0u);
    R(3) = gm_u32(D_8042A2B0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x801092BCu, hle_fn_80108F30);
        R(0) = 0;
        gm_set_u32(D_8042A2B0, R(0));
    }
}
/* 0x801092E0 fn_801092E0 (by use); calls fn_80108F70 */
static void hbm_092e0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(D_8042A2B0);
    hle_fn_80108F70(ctx, base); return;
}
/* 0x801092F0 CreateInstance__Q24dHbm8Manage_cFPQ23EGG4Heap (the symbol map's name); calls
 * __nw__FUlPQ23EGG4Heapi_802B9240, fn_80109350 */
static void hbm_CreateInstance(GM_CTX) {
    I2_FN(0x801092F0u);
    R(5) = 4;
    R(31) = R(3);
    R(3) = 504;
    R(4) = R(31);
    BL(0x80109314u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        BL(0x80109324u, hle_fn_80109350);
    }
    gm_set_u32(D_8042A2B4, R(3));
}
/* 0x80109340 GetInstance__Q24dHbm8Manage_cFv (the symbol map's name) */
static void hbm_GetInstance(GM_CTX) {
    R(3) = gm_u32(D_8042A2B4);
}
/* 0x80109350 fn_80109350 (by use); calls __ct__Q24dDvd8loader_cFv, fn_80109950, fn_80109A40,
 * hle_memset, fn_80109A50, fn_80109AD0, fn_80109AE0, fn_80109AF0 ... */
static void hbm_09350(GM_CTX) {
    I2_FN(0x80109350u);
    R(31) = R(4);
    R(30) = R(3);
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x80109378u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(30) + 24;
    BL(0x80109380u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(30) + 44;
    BL(0x80109388u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(30) + 64;
    BL(0x80109390u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(30) + 84;
    BL(0x80109398u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(30) + 104;
    BL(0x801093A0u, hle___ct__Q24dDvd8loader_cFv);
    LFS(0, F_0__D280);
    R(4) = 0;
    R(0) = 8;
    gm_set_u32(R(30) + 124, R(4));
    R(3) = R(30);
    gm_set_u32(R(30) + 128, R(4));
    gm_set_u32(R(30) + 132, R(4));
    gm_set_u32(R(30) + 136, R(4));
    gm_set_u32(R(30) + 140, R(4));
    gm_set_u32(R(30) + 144, R(4));
    gm_set_u32(R(30) + 148, R(4));
    gm_set_u32(R(30) + 152, R(4));
    gm_set_u32(R(30) + 156, R(4));
    gm_set_u32(R(30) + 464, R(4));
    gm_set_u32(R(30) + 468, R(4));
    gm_set_u32(R(30) + 472, R(0));
    gm_set_u32(R(30) + 476, R(4));
    STFS(R(30) + 480, 0);
    gm_set_u32(R(30) + 484, R(4));
    gm_set_u32(R(30) + 488, R(4));
    gm_set_u32(R(30) + 492, R(4));
    gm_set_u32(R(30) + 496, R(4));
    BL(0x801093FCu, hle_fn_80109950);
    R(3) = R(30);
    BL(0x80109404u, hle_fn_80109A40);
    R(3) = R(30) + 288;
    R(4) = 0;
    R(5) = 176;
    BL(0x80109414u, hle_memset);
    R(3) = R(30);
    BL(0x8010941Cu, hle_fn_80109A50);
    R(3) = R(30);
    BL(0x80109424u, hle_fn_80109AD0);
    R(3) = R(30);
    BL(0x8010942Cu, hle_fn_80109AE0);
    R(3) = R(30);
    BL(0x80109434u, hle_fn_80109AF0);
    R(3) = R(30);
    BL(0x8010943Cu, hle_fn_80109B00);
    R(3) = R(30);
    BL(0x80109444u, hle_fn_80109B10);
    R(3) = 0x20000u;
    R(4) = R(31);
    R(3) = R(3) - 30976;
    R(5) = 32;
    BL(0x80109458u, hle___nwa__FUlPQ23EGG4Heapi);
    gm_set_u32(R(30) + 132, R(3));
    R(3) = R(30);
}
/* 0x80109480 Load__Q24dHbm8Manage_cFv (the symbol map's name); calls
 * request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap, fn_8023A010, fn_8023ECE0, hle_fn_80174E10, hle_fn_801750E0,
 * hle_fn_80174FD0, hle_fn_801750A0, hle_fn_80175040 */
static void hbm_Load(GM_CTX) {
    I2_FN(0x80109480u);
    gptr f = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 160);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 136);
        R(5) = 0;
        R(6) = gm_u32(R(3) + 0);
        R(3) = R(3) + 4;
        BL(0x801094B8u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        gm_set_u32(R(31) + 160, R(3));
    }
    R(0) = gm_u32(R(31) + 164);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 140);
        R(3) = R(31) + 24;
        R(6) = gm_u32(R(31) + 0);
        R(5) = 0;
        BL(0x801094DCu, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        gm_set_u32(R(31) + 164, R(3));
    }
    R(0) = gm_u32(R(31) + 168);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 144);
        R(3) = R(31) + 44;
        R(6) = gm_u32(R(31) + 0);
        R(5) = 0;
        BL(0x80109500u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        gm_set_u32(R(31) + 168, R(3));
    }
    R(0) = gm_u32(R(31) + 172);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 148);
        R(3) = R(31) + 64;
        R(6) = gm_u32(R(31) + 0);
        R(5) = 0;
        BL(0x80109524u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        R(0) = gm_u32(R(31) + 68);
        gm_set_u32(R(31) + 172, R(3));
        gm_set_u32(R(31) + 200, R(0));
    }
    R(0) = gm_u32(R(31) + 124);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 152);
        R(3) = R(31) + 84;
        R(6) = gm_u32(R(31) + 0);
        R(5) = 0;
        BL(0x80109550u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(f + 8, R(3));
            R(3) = f + 8;
            R(4) = 0;
            BL(0x80109568u, hle_fn_8023A010);
            gm_set_u32(R(31) + 124, R(3));
            R(3) = R(31) + 124;
            BL(0x80109574u, hle_fn_8023ECE0);
        }
    }
    R(0) = gm_u32(R(31) + 128);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 156);
        R(3) = R(31) + 104;
        R(6) = gm_u32(R(31) + 0);
        R(5) = 0;
        BL(0x80109594u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        gm_set_u32(R(31) + 128, R(3));
    }
    R(0) = gm_u32(R(31) + 160);
    R(30) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(31) + 164);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 168);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(31) + 172);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(31) + 124);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(31) + 128);
                        if (CMPS(R(0), 0) != 0) {
                            R(30) = 1;
                        }
                    }
                }
            }
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31) + 160;
        BL(0x801095F8u, hle_fn_80174E10);
        R(5) = 0x20000u;
        R(3) = gm_u32(R(31) + 128);
        R(4) = gm_u32(R(31) + 132);
        R(5) = R(5) - 30976;
        BL(0x8010960Cu, hle_fn_801750E0);
        R(3) = 1;
        BL(0x80109614u, hle_fn_80174FD0);
        R(3) = 0;
        BL(0x8010961Cu, hle_fn_801750A0);
        R(5) = D_8042A2A8;
        R(3) = gm_u8(D_8042A2A8);
        R(4) = gm_u8(R(5) + 1);
        R(5) = gm_u8(R(5) + 2);
        BL(0x80109630u, hle_fn_80175040);
        R(0) = 1;
        gm_set_u32(R(31) + 464, R(0));
    }
    R(3) = R(30);
}
/* 0x80109660 Calculate__Q24dHbm8Manage_cFv (the symbol map's name); calls fn_80109C80, fn_8010A0F0,
 * fn_80109C00, fn_80109E70, fn_8010A010, isErrorOccured__9dDvdErr_cFv, fn_80109B20, fn_80109D10 ... */
static void hbm_Calculate(GM_CTX) {
    I2_FN(0x80109660u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 464);
    if (CMPS(R(0), 3) == 0) {
        BL(0x80109684u, hle_fn_80109C80);
    }
    R(0) = gm_u32(R(31) + 464);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x80109698u, hle_fn_8010A0F0);
        R(3) = R(31);
        BL(0x801096A0u, hle_fn_80109C00);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 472);
            R(0) = gm_u32(R(31) + 472);
            R(3) = R(3) & 0xDu;
            CR0(ctx, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = cntlzw(R(3));
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31);
                    BL(0x801096E8u, hle_fn_80109E70);
                }
            } else {
                R(3) = R(31);
                BL(0x801096CCu, hle_fn_8010A010);
                R(0) = 3;
                gm_set_u32(R(31) + 464, R(0));
            }
        }
    }
    R(0) = gm_u32(R(31) + 464);
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
        BL(0x801096FCu, hle_isErrorOccured__9dDvdErr_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x8010970Cu, hle_fn_80109B20);
            R(3) = R(31);
            BL(0x80109714u, hle_fn_80109D10);
        }
    }
    R(3) = R(31);
    BL(0x8010971Cu, hle_fn_80109EC0);
}
/* 0x80109730 DrawMenu__Q24dHbm8Manage_cFv (the symbol map's name); calls fn_801092E0, fn_80109780,
 * hle_fn_80174FA0 */
static void hbm_paused(GM_CTX);                     /* (the port's HOME Menu: below, with RT_TEST_HBM) */
static void hbm_DrawMenu(GM_CTX) {
    I2_FN(0x80109730u);
    gptr f = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 464);
    if (CMPS(R(0), 2) == 0) {
        R(0) = -1;
        gm_set_u32(f + 8, R(0));
        R(3) = f + 8;
        BL(0x80109760u, hle_fn_801092E0);
        R(3) = R(31);
        BL(0x80109768u, hle_fn_80109780);
        hbm_paused(GM_PASS);                        /* (the port's HOME Menu: its buttons hidden, "Paused") */
        BL(0x8010976Cu, hle_fn_80174FA0);
    }
}
/* 0x80109780 fn_80109780 (by use); calls __ct__Q23EGG6ScreenFv, SetProjectionGX__Q23EGG6ScreenCFv */
static void hbm_09780(GM_CTX) {
    I2_FN(0x80109780u);
    gptr f = gm_frame_sp;
    R(3) = f + 8;
    BL(0x80109794u, hle___ct__Q23EGG6ScreenFv);
    R(0) = gm_u32(f + 12);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u16(f + 60);
        R(0) = 0;
        gm_set_u32(f + 12, R(0));
        R(0) = R(3) | 0x1u;
        gm_set_u16(f + 60, R(0));
    }
    LFS(1, F_M10000);
    R(0) = 0;
    LFS(0, F_10000);
    R(3) = f + 8;
    gm_set_u32(f + 8, R(0));
    STFS(f + 32, 1);
    STFS(f + 36, 0);
    BL(0x801097D4u, hle_SetProjectionGX__Q23EGG6ScreenCFv);
}
/* 0x801097F0 DrawIcon__Q24dHbm8Manage_cFv (the symbol map's name); calls
 * hle___cvt_fp2unsigned, __ct__Q23EGG6ScreenFv, SetProjectionGX__Q23EGG6ScreenCFv,
 * fn_802C17E0, hle_fn_802C2300, hle_fn_802D1850, fn_802C2F70 */
static void hbm_DrawIcon(GM_CTX) {
    I2_FN(0x801097F0u);
    gptr f = gm_frame_sp;
    LFS(0, F_0__D280);
    R(31) = R(3);
    LFS(1, R(3) + 480);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_255_5);
        R(0) = 255;
        gm_set_u8(f + 16, R(0));
        FS(1, F(0) * F(1));
        gm_set_u8(f + 17, R(0));
        gm_set_u8(f + 18, R(0));
        BL(0x80109830u, hle___cvt_fp2unsigned);
        gm_set_u8(f + 19, R(3));
        R(3) = f + 80;
        BL(0x8010983Cu, hle___ct__Q23EGG6ScreenFv);
        R(0) = gm_u32(f + 84);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u16(f + 132);
            R(0) = 0;
            gm_set_u32(f + 84, R(0));
            R(0) = R(3) | 0x1u;
            gm_set_u16(f + 132, R(0));
        }
        LFS(1, F_M10000);
        R(0) = 0;
        LFS(0, F_10000);
        R(3) = f + 80;
        gm_set_u32(f + 80, R(0));
        STFS(f + 104, 1);
        STFS(f + 108, 0);
        BL(0x8010987Cu, hle_SetProjectionGX__Q23EGG6ScreenCFv);
        R(0) = gm_u32(EGG_SCREEN_STVMODE);
        if (CMPS(R(0), 1) != 0) {
            LFS(1, F_552);
            LFS(0, F_388);
        } else {
            LFS(1, F_760);
            LFS(0, F_418);
        }
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(3, F_0_5__D2AC);
        LFS(2, F_28);
        R(3) = 0;
        FS(1, F(3) * F(1));
        R(4) = 1;
        FS(0, F(3) * F(0));
        R(5) = 0;
        FS(1, F(1) - F(2));
        FS(0, F(2) + F(0));
        STFS(f + 24, 1);
        STFS(f + 28, 0);
        BL(0x801098D0u, hle_fn_802C17E0);
        R(0) = gm_u32(R(31) + 124);
        R(3) = f + 12;
        gm_set_u32(f + 12, R(0));
        R(4) = 0;
        BL(0x801098E4u, hle_fn_802C2300);
        LFS(1, f + 28);
        R(3) = f + 80;
        LFS(3, F_28);
        R(4) = f + 32;
        LFS(0, f + 24);
        FS(2, F(3) + F(1));
        FS(4, F(1) - F(3));
        FS(1, F(0) - F(3));
        FS(0, F(3) + F(0));
        FS(3, F(4) - F(2));
        FS(0, F(0) - F(1));
        ctx->f[4].u = ctx->f[3].u & ~0x8000000000000000ull;
        ctx->f[3].u = ctx->f[0].u & ~0x8000000000000000ull;
        BL(0x8010991Cu, hle_fn_802D1850);
        R(0) = gm_u32(f + 16);
        R(4) = f + 32;
        gm_set_u32(f + 8, R(0));
        R(5) = f + 8;
        R(3) = 16;
        BL(0x80109934u, hle_fn_802C2F70);
    }
}
/* 0x80109950 fn_80109950 (by use); calls hle_memset, __nwa__FUlPQ23EGG4Heapi_802B9270 */
static void hbm_09950(GM_CTX) {
    I2_FN(0x80109950u);
    gptr f = gm_frame_sp;
    R(4) = 0;
    R(5) = 64;
    R(30) = R(3);
    R(3) = R(3) + 160;
    BL(0x80109978u, hle_memset);
    R(31) = 0;
    gm_set_u32(R(30) + 160, R(31));
    R(4) = gm_u32(R(30) + 0);
    R(3) = 0x80000u;
    gm_set_u32(R(30) + 164, R(31));
    R(5) = 4;
    gm_set_u32(R(30) + 168, R(31));
    gm_set_u32(R(30) + 172, R(31));
    BL(0x8010999Cu, hle___nwa__FUlPQ23EGG4Heapi);
    LFS(3, F_1__D284);
    R(4) = 0x43300000u;
    R(0) = 0x80000u;
    gm_set_u32(R(30) + 176, R(3));
    R(5) = 0x80350000u;
    LFD(2, D_I2F_U__D288);
    gm_set_u32(R(30) + 204, R(0));
    R(3) = EGG_SCREEN_STVMODEINFO;
    gm_set_u32(R(30) + 220, R(31));
    gm_set_u32(R(30) + 180, R(31));
    gm_set_u32(R(30) + 484, R(31));
    gm_set_u32(R(30) + 488, R(31));
    gm_set_u32(R(30) + 492, R(31));
    gm_set_u32(R(30) + 184, R(31));
    gm_set_u32(R(30) + 188, R(31));
    gm_set_u32(R(30) + 192, R(31));
    gm_set_u32(R(30) + 196, R(31));
    gm_set_u32(R(30) + 200, R(31));
    STFS(R(30) + 208, 3);
    R(0) = gm_u16(EGG_SCREEN_STVMODEINFO);
    R(6) = gm_u32(EGG_SCREEN_STVMODE);
    gm_set_u32(f + 20, R(0));
    R(5) = ((int32_t)R(6) * 12);
    gm_set_u32(f + 16, R(4));
    R(0) = gm_u16(R(3) + R(5));
    LFD(0, f + 16);
    gm_set_u32(f + 8, R(4));
    FS(0, F(0) - F(2));
    gm_set_u32(f + 12, R(0));
    LFD(1, f + 8);
    STFS(R(30) + 216, 3);
    FS(1, F(1) - F(2));
    FS(0, F(1) / F(0));
    STFS(R(30) + 212, 0);
}
/* 0x80109A40 fn_80109A40 (by use); calls hle_memset */
static void hbm_09a40(GM_CTX) {
    R(4) = 0;
    R(5) = 64;
    R(3) = R(3) + 224;
    hle_memset(ctx, base); return;
}
/* 0x80109A50 fn_80109A50 (by use); calls GetLanguageHBM__8dGameComFv_800B4610, hle_snprintf */
static void hbm_09a50(GM_CTX) {
    I2_FN(0x80109A50u);
    R(30) = R(3);
    BL(0x80109A6Cu, hle_GetLanguageHBM__8dGameComFv);
    R(4) = R(3) & 0xFFu;
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = 0x802F0000u;
    R(31) = 0x80370000u;
    R(5) = 0x802F0000u;
    gm_set_u32(R(30) + 188, R(4));
    R(0) = R(0) + R(4);
    R(6) = D_802F4AC8;
    R(7) = R(6) + R(0);
    R(3) = D_80374950;
    R(5) = D_802F4B00;
    R(4) = 32;
    R(6) = 4;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80109AA8u, hle_snprintf);
    R(0) = D_80374950;
    gm_set_u32(R(30) + 136, R(0));
}
/* 0x80109AD0 fn_80109AD0 (by use) */
static void hbm_09ad0(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_80322230;
    gm_set_u32(R(3) + 140, R(4));
}
/* 0x80109AE0 fn_80109AE0 (by use) */
static void hbm_09ae0(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_8032224C;
    gm_set_u32(R(3) + 144, R(4));
}
/* 0x80109AF0 fn_80109AF0 (by use) */
static void hbm_09af0(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_80322264;
    gm_set_u32(R(3) + 148, R(4));
}
/* 0x80109B00 fn_80109B00 (by use) */
static void hbm_09b00(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_8032227C;
    gm_set_u32(R(3) + 152, R(4));
}
/* 0x80109B10 fn_80109B10 (by use) */
static void hbm_09b10(GM_CTX) {
    R(4) = 0x80320000u;
    R(4) = D_8032229C;
    gm_set_u32(R(3) + 156, R(4));
}
/* 0x80109B20 fn_80109B20 (by use); calls WPADProbe_801E0F40 */
static void hbm_09b20(GM_CTX) {
    I2_FN(0x80109B20u);
    gptr f = gm_frame_sp;
    R(25) = 0;
    R(29) = 0x80370000u;
    R(24) = R(3);
    R(31) = 0;
    R(27) = R(25);
    R(28) = R(25);
    R(29) = MPAD_G_CORE;
    R(30) = 0;
    for (;;) {
        R(3) = R(25);
        R(26) = R(24) + R(31);
        R(4) = f + 8;
        BL(0x80109B64u, hle_WPADProbe);
        R(0) = gm_u32(f + 8);
        if (CMPU(R(0), 0x2u) != 0) {
            gm_set_u32(R(26) + 236, R(0));
        } else {
            gm_set_u32(R(26) + 236, R(27));
        }
        if (CMPS(R(3), -1) != 0) {
            R(3) = gm_u32(R(29) + R(30));
            R(0) = gm_u32(R(3) + 2840);
            R(3) = R(3) + 24;
            if (CMPS(R(0), 0) <= 0) {
                R(0) = R(24) + 288;
                gm_set_u32(R(26) + 224, R(0));
            } else {
                gm_set_u32(R(26) + 224, R(3));
                R(0) = gm_u8(R(3) + 94);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(3) + 36);
                    LFS(1, R(3) + 32);
                    STFS(R(26) + 228, 1);
                    STFS(f + 16, 1);
                    STFS(f + 20, 0);
                    STFS(R(26) + 232, 0);
                }
            }
        } else {
            gm_set_u32(R(26) + 224, R(28));
        }
        R(25) = R(25) + 1;
        R(30) = R(30) + 4;
        R(31) = R(31) + 16;
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = f + 64;
}
/* 0x80109C00 fn_80109C00 (by use) */
static void hbm_09c00(GM_CTX) {
    I2_FN(0x80109C00u);
    gptr f = gm_frame_sp;
    R(29) = 0x80370000u;
    R(28) = 0;
    R(29) = MPAD_G_CORE;
    R(27) = 0;
    R(31) = 0;
    R(30) = 0x10000u;
    for (;;) {
        R(3) = gm_u32(R(29) + R(31));
        R(4) = R(30) - 32768;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        BL_CTR(0x80109C44u);
        if (CMPS(R(3), 0) == 0) {
            R(27) = R(27) + 1;
            R(31) = R(31) + 4;
            if (CMPS(R(27), 4) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(28) = 1;
        break;
    }
    R(11) = f + 32;
    R(3) = R(28);
}
/* 0x80109C80 fn_80109C80 (by use); calls hle_fn_80174F30, fn_8010A030, fn_801EE170, fn_8010A010,
 * fn_80109260, hle_fn_8016F660, _Z8WpadShiti_8016F640, VIEnableDimming_801BE2F0 */
static void hbm_09c80(GM_CTX) {
    I2_FN(0x80109C80u);
    R(30) = R(3);
    BL(0x80109C9Cu, hle_fn_80174F30);
    BL(0x80109CA0u, hle_fn_8010A030);
    R(12) = gm_u32(R(30) + 484);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        BL_CTR(0x80109CB4u);
    }
    R(31) = 0;
    for (;;) {
        R(3) = R(31);
        BL(0x80109CC0u, hle_fn_801EE170);
        R(31) = R(31) + 1;
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    BL(0x80109CD4u, hle_fn_8010A010);
    BL(0x80109CD8u, hle_fn_80109260);
    BL(0x80109CDCu, hle_fn_8016F660);
    gm_set_u32(R(30) + 496, R(3));
    R(3) = 0;
    BL(0x80109CE8u, hle__Z8WpadShiti);
    R(3) = 1;
    BL(0x80109CF0u, hle_VIEnableDimming);
    R(0) = 2;
    gm_set_u32(R(30) + 464, R(0));
}
/* RT_TEST_HBM=1 (testing, tools/ab_inputs: with an input that presses HOME, hm_home_pause.txt): the first time the
   HOME Menu is open, the first Wii Remote's pointer and buttons come from here until the menu has closed. The
   pointer goes over the whole screen once (onto and off every button), then to each button of HBM_TEST in turn - found
   by trying the screen until the menu says that its pane is pointed at - and presses A there: close, the only button
   the port's menu has (hbm_paused hides the others; before that, the Wii Remote settings and the two main buttons'
   questions answered No were pressed here too).
   It writes the KPADStatus the library is about to read and calls nothing; it is outside the library's
   own functions, so an `orig:` list of those has the same input. Inert without the variable. */
#define HBM_TEST_INSTANCE   0x80377FB8u     /* the HomeButton (gm_hbm_1.c) */
#define HBM_TEST_MODE       0               /* its mode: 0 the menu, 1 the settings, 2 a question */
#define HBM_TEST_STATE      20              /* its state: 2 waits for a button */
#define HBM_TEST_ASKS       160             /* (one word for each main button: it asks first) */
#define HBM_TEST_PANES      592             /* its PaneManager: at +24 the list of (pane, component) */
#define HBM_TEST_PANE_NAME  180
#define KPAD_HOLD           0               /* KPADStatus */
#define KPAD_TRIG           4
#define KPAD_RELEASE        8
#define KPAD_POS_X          32
#define KPAD_POS_Y          36
#define KPAD_DPD_VALID      94
#define KPAD_BUTTON_A       0x800u
#define HBM_TEST_GRID       20              /* the screen in 20 x 20 points */
#define HBM_TEST_GIVE_UP    1200            /* frames without the button found: the next one */
#define HBM_TEST_PAUSE      12              /* frames between two presses */
static int hbm_test_pointed(GM_CTX, gptr hb, const char *name) {    /* Remote 1 is on the button with this pane */
    (void)ctx;
    const gptr list = gm_u32(hb + HBM_TEST_PANES) + 24;
    const uint32_t link = gm_u16(list + 10);
    int n = gm_u16(list + 8);
    for (gptr e = gm_u32(list); e && n > 0; e = gm_u32(e + link + 4), n--) {
        const gptr pane = gm_u32(e), comp = gm_u32(e + 4);
        if (!gm_u8(comp + 4)) continue;
        int i = 0;
        while (i < 16 && name[i] && gm_u8(pane + HBM_TEST_PANE_NAME + i) == (uint8_t)name[i]) i++;
        if (!name[i] && (i == 16 || !gm_u8(pane + HBM_TEST_PANE_NAME + i))) return 1;
    }
    return 0;
}
/* The port's HOME Menu: a pause screen. Wii Menu, Reset, the Wii Remote Settings and the batteries (the bar under
   them) lead to what a PC cannot do (a hot reset, the system menu, the Remotes' own settings: s7-os's open item), so
   their panes are hidden - before the menu reads the pointer and before it draws, every frame, since its animations
   could show them again. A hidden pane's button is neither pointed at nor pressed (PaneComponent::isVisible, the
   first thing Component::update asks), so the menu's own code never reaches them. Close (the top bar) and the HOME
   button still close it; rt_menu.c draws "Paused" in the middle of the window while it is open (menu_hbm_paused).
   Only the panes' visible flag is written: the same in a native run and in a PowerPC one. */
#define HBM_PANE_FLAGS      207             /* nw4hbm::lyt::Pane: its flags, bit 0 visible */
static void hbm_paused(GM_CTX) {
    static const char *const HIDDEN[] = { "N_btnL_00", "B_btnL_00", "N_btnL_01", "B_btnL_01", "bar_10" };
    (void)ctx;
    const gptr hb = gm_u32(HBM_TEST_INSTANCE);
    if (!hb || !gm_u32(hb + HBM_TEST_PANES)) return;
    menu_hbm_paused();
    const gptr list = gm_u32(hb + HBM_TEST_PANES) + 24;
    const uint32_t link = gm_u16(list + 10);
    int n = gm_u16(list + 8);
    for (gptr e = gm_u32(list); e && n > 0; e = gm_u32(e + link + 4), n--) {
        const gptr pane = gm_u32(e);
        if (!pane) continue;
        for (unsigned k = 0; k < sizeof HIDDEN / sizeof *HIDDEN; k++) {
            const char *name = HIDDEN[k];
            int i = 0;
            while (i < 16 && name[i] && gm_u8(pane + HBM_TEST_PANE_NAME + i) == (uint8_t)name[i]) i++;
            if (!name[i] && (i == 16 || !gm_u8(pane + HBM_TEST_PANE_NAME + i))) {
                gm_set_u8(pane + HBM_PANE_FLAGS, gm_u8(pane + HBM_PANE_FLAGS) & ~1u);
                break;
            }
        }
    }
}
static void hbm_test_input(GM_CTX, gptr data) {
    static const struct { const char *pane; int presses, mode, asks; } HBM_TEST[] = {   /* asks: the main button's number, -1 none */
        { "B_btn_00", 1, 0, -1 },                                           /* close (the port's menu has no other button: hbm_paused) */
    };
    enum { STEPS = sizeof HBM_TEST / sizeof *HBM_TEST };
    static const char *e RT_LOCAL; static int init RT_LOCAL;
    static int swept, step, pressed, at, tries, pause, down, done;
    if (!init) { init = 1; e = getenv("RT_TEST_HBM"); }
    if (!e || done) return;
    const gptr kpad = gm_u32(data), hb = gm_u32(HBM_TEST_INSTANCE);
    if (!kpad || !hb) return;
    const int waits = gm_u32(hb + HBM_TEST_STATE) == 2, mode = (int)gm_u32(hb + HBM_TEST_MODE);
    uint32_t trig = 0, release = down ? KPAD_BUTTON_A : 0;
    down = 0;
    if (pause > 0) pause--;
    else if (waits && !swept) {
        if (++at == HBM_TEST_GRID * HBM_TEST_GRID) { at = 0; swept = 1; rt_log("test", "RT_TEST_HBM: the pointer has been everywhere"); }
    } else if (waits) {
        while (step < STEPS && (HBM_TEST[step].mode != mode || (HBM_TEST[step].asks >= 0 && !gm_u32(hb + HBM_TEST_ASKS + 4 * HBM_TEST[step].asks)))) {
            rt_log("test", "RT_TEST_HBM: %s left out (mode %d)", HBM_TEST[step].pane, mode); step++;
        }
        if (step < STEPS && hbm_test_pointed(ctx, base, hb, HBM_TEST[step].pane) && !hbm_test_pointed(ctx, base, hb, "B_BtnA")) {
            trig = KPAD_BUTTON_A; down = 1; pause = HBM_TEST_PAUSE; tries = 0;
            if (++pressed == HBM_TEST[step].presses) { rt_log("test", "RT_TEST_HBM: %s pressed %d", HBM_TEST[step].pane, pressed); pressed = 0; step++; }
        } else if (step < STEPS) {
            at = (at + 1) % (HBM_TEST_GRID * HBM_TEST_GRID);
            if (++tries == HBM_TEST_GIVE_UP) { rt_log("test", "RT_TEST_HBM: %s not found", HBM_TEST[step].pane); tries = pressed = 0; step++; }
        }
        if (step == STEPS && !trig) { done = 1; return; }     /* (the last press has been seen: the Remote's own input again) */
    } else if (step == STEPS) { done = 1; return; }
    const int row = at / HBM_TEST_GRID, col = row & 1 ? HBM_TEST_GRID - 1 - at % HBM_TEST_GRID : at % HBM_TEST_GRID;
    gm_set_u32(kpad + KPAD_HOLD, trig); gm_set_u32(kpad + KPAD_TRIG, trig); gm_set_u32(kpad + KPAD_RELEASE, release);
    stfs(base, kpad + KPAD_POS_X, -0.95 + 0.1 * col); stfs(base, kpad + KPAD_POS_Y, -0.95 + 0.1 * row);
    gm_set_u8(kpad + KPAD_DPD_VALID, 1);
}
/* 0x80109D10 fn_80109D10 (by use); calls hle_fn_80175140, hle_fn_80174F60,
 * GetInstance__Q26dReset8Manage_cFv, fn_80108390, fn_80108380, fn_801083B0, fn_801083A0,
 * KPADDisableDPD_801EE150 ... */
static void hbm_09d10(GM_CTX) {
    I2_FN(0x80109D10u);
    R(30) = R(3);
    BL(0x80109D2Cu, hle_fn_80175140);
    R(3) = R(30) + 224;
    hbm_paused(GM_PASS);                            /* (the port's HOME Menu: its buttons hidden before it reads the pointer) */
    hbm_test_input(GM_PASS, R(30) + 224);           /* (RT_TEST_HBM: inert without it) */
    BL(0x80109D34u, hle_fn_80174F60);
    cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 4)) {
        R(0) = gm_u32(R(30) + 468);
        R(31) = 0;
        if (CMPS(R(0), 0) == 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(3), 1) != 0) {
                    if (CMPS(R(3), 2) == 0) {
                        BL(0x80109DD0u, hle_GetInstance__Q26dReset8Manage_cFv);
                        BL(0x80109DD4u, hle_fn_80108390);
                        R(12) = gm_u32(R(30) + 492);
                        R(31) = 1;
                        if (CMPS(R(12), 0) != 0) {
                            ctx->ctr = R(12);
                            BL_CTR(0x80109DECu);
                        }
                        R(0) = gm_u16(D_80428732);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = gm_u32(D_8042A340);
                            R(3) = gm_u32(R(3) + 252);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u8(R(3) + 521);
                                if (CMPS(R(0), 0) != 0) {
                                    R(0) = 0;
                                    gm_set_u8(R(3) + 521, R(0));
                                }
                            }
                        }
                    }
                } else {
                    BL(0x80109DA4u, hle_GetInstance__Q26dReset8Manage_cFv);
                    BL(0x80109DA8u, hle_fn_80108380);
                    R(12) = gm_u32(R(30) + 492);
                    R(31) = 1;
                    if (CMPS(R(12), 0) != 0) {
                        ctx->ctr = R(12);
                        BL_CTR(0x80109DC0u);
                    }
                }
            } else {
                R(12) = gm_u32(R(30) + 488);
                R(31) = 1;
                if (CMPS(R(12), 0) != 0) {
                    ctx->ctr = R(12);
                    BL_CTR(0x80109D94u);
                }
            }
        } else {
            if (CMPS(R(0), 1) != 0) {
                BL(0x80109D64u, hle_GetInstance__Q26dReset8Manage_cFv);
                BL(0x80109D68u, hle_fn_801083B0);
            } else {
                BL(0x80109D58u, hle_GetInstance__Q26dReset8Manage_cFv);
                BL(0x80109D5Cu, hle_fn_801083A0);
            }
            R(0) = 0;
            gm_set_u32(R(30) + 468, R(0));
            R(31) = 1;
        }
        if (CMPS(R(31), 0) != 0) {
            R(31) = 0;
            for (;;) {
                R(3) = R(31);
                BL(0x80109E30u, hle_KPADDisableDPD);
                R(31) = R(31) + 1;
                if (CMPS(R(31), 4) >= 0) break;
                GM_LOOP();
            }
            BL(0x80109E40u, hle_fn_801092A0);
            R(3) = gm_u32(R(30) + 496);
            BL(0x80109E48u, hle__Z8WpadShiti);
            R(0) = 1;
            gm_set_u32(R(30) + 464, R(0));
        }
    }
}
/* 0x80109E70 fn_80109E70 (by use); calls OSGetTick */
static void hbm_09e70(GM_CTX) {
    I2_FN(0x80109E70u);
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 476);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80109E94u, hle_OSGetTick);
        LFS(0, F_0__D280);
        gm_set_u32(R(31) + 476, R(3));
        STFS(R(31) + 480, 0);
    }
}
/* 0x80109EC0 fn_80109EC0 (by use); calls OSGetTick, fn_8010A010 */
static void hbm_09ec0(GM_CTX) {
    I2_FN(0x80109EC0u);
    gptr f = gm_frame_sp;
    R(31) = R(3);
    R(0) = gm_u32(R(3) + 476);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80109EE4u, hle_OSGetTick);
        R(5) = 0x80000000u;
        R(4) = 0x10620000u;
        R(5) = gm_u32(D_800000F8);
        R(6) = R(4) + 19923;
        R(0) = 0x43300000u;
        R(7) = gm_u32(R(31) + 476);
        R(4) = rotl32(R(5), 30) & 0x3FFFFFFFu;
        gm_set_u32(f + 8, R(0));
        R(0) = (((uint64_t)R(6) * R(4)) >> 32);
        R(3) = R(3) - R(7);
        LFD(1, D_I2F_U__D288);
        R(4) = 0;
        LFS(2, F_0__D280);
        R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
        R(0) = divwu(R(3), R(0));
        gm_set_u32(f + 12, R(0));
        LFD(0, f + 8);
        FS(3, F(0) - F(1));
        cr_fcmp(ctx, 0, F(3), F(2));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, F_250);
            cr_fcmp(ctx, 0, F(3), F(0));
            if (!CR_BIT(ctx, 0)) {
                LFS(1, F_1250);
                cr_fcmp(ctx, 0, F(3), F(1));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, F_1500);
                    cr_fcmp(ctx, 0, F(3), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(4) = 1;
                    } else {
                        FS(1, F(3) - F(1));
                        LFS(0, F_0_004);
                        LFS(3, F_1__D284);
                        FS(0, F(0) * F(1));
                        FS(0, F(3) - F(0));
                        STFS(R(31) + 480, 0);
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 0)) {
                            cr_fcmp(ctx, 0, F(0), F(3));
                            if (!CR_BIT(ctx, 1)) {
                                FMR(3, 0);
                            }
                            FMR(2, 3);
                        }
                        STFS(R(31) + 480, 2);
                    }
                } else {
                    LFS(0, F_1__D284);
                    STFS(R(31) + 480, 0);
                }
            } else {
                LFS(0, F_0_004);
                FS(0, F(0) * F(3));
                STFS(R(31) + 480, 0);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 0)) {
                    LFS(2, F_1__D284);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 1)) {
                        FMR(2, 0);
                    }
                }
                STFS(R(31) + 480, 2);
            }
        } else {
            R(4) = 1;
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(31);
            BL(0x80109FF4u, hle_fn_8010A010);
        }
    }
}
/* 0x8010A010 fn_8010A010 (by use) */
static void hbm_0a010(GM_CTX) {
    LFS(0, F_0__D280);
    R(0) = 0;
    gm_set_u32(R(3) + 476, R(0));
    STFS(R(3) + 480, 0);
}
/* 0x8010A030 fn_8010A030 (by use); calls hle_fn_802BC9C0 */
static void hbm_0a030(GM_CTX) {
    I2_FN(0x8010A030u);
    R(31) = 0;
    R(30) = 0x80370000u;
    R(30) = MPAD_G_CORE;
    R(29) = 0;
    for (;;) {
        R(3) = gm_u32(R(30) + R(31));
        BL(0x8010A060u, hle_fn_802BC9C0);
        R(29) = R(29) + 1;
        R(31) = R(31) + 4;
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}
/* 0x8010A090 fn_8010A090 (by use); calls hle_fn_80175010 */
static void hbm_0a090(GM_CTX) {
    I2_FN(0x8010A090u);
    R(31) = 0;
    R(0) = gm_u32(R(3) + 464);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(3) + 468);
        if (CMPS(R(0), 0) == 0) {
            R(31) = 1;
        }
    }
    if (CMPS(R(31), 0) != 0) {
        gm_set_u32(R(3) + 468, R(4));
        BL(0x8010A0D0u, hle_fn_80175010);
    }
    R(3) = R(31);
}
/* 0x8010A0F0 fn_8010A0F0 (by use); calls isErrorOccured__9dDvdErr_cFv,
 * GetInstance__Q26dReset8Manage_cFv */
static void hbm_0a0f0(GM_CTX) {
    I2_FN(0x8010A0F0u);
    R(4) = 0;
    R(31) = R(3);
    R(5) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    R(0) = gm_u32(R(5) + 116);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(5) + 120);
        R(0) = 1;
        if (CMPS(R(5), 1) != 0) {
            if (CMPS(R(5), 5) != 0) {
                R(0) = 0;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFFEu;
        gm_set_u32(R(3) + 472, R(0));
    } else {
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(3) + 472, R(0));
    }
    R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
    BL(0x8010A16Cu, hle_isErrorOccured__9dDvdErr_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + 472, R(0));
    } else {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) | 0x2u;
        gm_set_u32(R(31) + 472, R(0));
    }
    BL(0x8010A194u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(6) = gm_u32(R(3) + 12);
    R(5) = 1;
    R(4) = 1;
    if (CMPS(R(6), 1) != 0) {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 1) != 0) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(4) = 0;
        if (CMPS(R(6), 5) == 0) {
            R(4) = 1;
        } else {
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 5) == 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) == 0) {
            R(5) = 0;
        }
    }
    if (CMPS(R(5), 0) == 0) {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) & 0xFFFFFFFBu;
        gm_set_u32(R(31) + 472, R(0));
    } else {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(31) + 472, R(0));
    }
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8010A220u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) & 0xFFFFFFEFu;
        gm_set_u32(R(31) + 472, R(0));
    } else {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) | 0x10u;
        gm_set_u32(R(31) + 472, R(0));
    }
    R(3) = gm_u16(D_80428732);
    R(4) = 0;
    R(0) = R(3) - 6;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    } else if (CMPU(R(3), 0x7u) == 0) {
        R(3) = 0x80310000u;
        R(3) = DINFO_C_M_STARTGAMEINFO;
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) & 0xFFFFFF7Fu;
        gm_set_u32(R(31) + 472, R(0));
    } else {
        R(0) = gm_u32(R(31) + 472);
        R(0) = R(0) | 0x80u;
        gm_set_u32(R(31) + 472, R(0));
    }
}
/* 0x8010A2C0 fn_8010A2C0 (by use) */
static void hbm_0a2c0(GM_CTX) {
    R(0) = gm_u8(D_8042A2B8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = 0x80370000u;
        R(9) = 255;
        R(7) = D_80374970;
        R(6) = 200;
        R(4) = 230;
        R(5) = 225;
        R(0) = 1;
        gm_set_u8(D_80374970, R(9));
        gm_set_u8(R(7) + 1, R(9));
        gm_set_u8(R(7) + 2, R(9));
        gm_set_u8(R(7) + 3, R(9));
        gm_set_u8(R(7) + 4, R(6));
        gm_set_u8(R(7) + 5, R(6));
        gm_set_u8(R(7) + 6, R(6));
        gm_set_u8(R(7) + 7, R(9));
        gm_set_u8(R(7) + 8, R(6));
        gm_set_u8(R(7) + 9, R(5));
        gm_set_u8(R(7) + 10, R(9));
        gm_set_u8(R(7) + 11, R(9));
        gm_set_u8(R(7) + 12, R(9));
        gm_set_u8(R(7) + 13, R(4));
        gm_set_u8(R(7) + 14, R(4));
        gm_set_u8(R(7) + 15, R(9));
        gm_set_u8(D_8042A2B8, R(0));
    }
    R(0) = gm_u8(D_8042A225);
    R(4) = 0x80370000u;
    R(4) = D_80374970;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 0, R(0));
}
/* 0x8010A350 fn_8010A350 (by use) */
static void hbm_0a350(GM_CTX) {
    R(0) = gm_u8(D_8042A2B9);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(7) = 0x80370000u;
        R(8) = 0;
        R(6) = D_80374980;
        R(4) = 5;
        R(5) = 255;
        R(0) = 1;
        gm_set_u8(D_80374980, R(8));
        gm_set_u8(R(6) + 1, R(8));
        gm_set_u8(R(6) + 2, R(8));
        gm_set_u8(R(6) + 3, R(5));
        gm_set_u8(R(6) + 4, R(4));
        gm_set_u8(R(6) + 5, R(4));
        gm_set_u8(R(6) + 6, R(4));
        gm_set_u8(R(6) + 7, R(5));
        gm_set_u8(R(6) + 8, R(8));
        gm_set_u8(R(6) + 9, R(8));
        gm_set_u8(R(6) + 10, R(4));
        gm_set_u8(R(6) + 11, R(5));
        gm_set_u8(R(6) + 12, R(4));
        gm_set_u8(R(6) + 13, R(8));
        gm_set_u8(R(6) + 14, R(8));
        gm_set_u8(R(6) + 15, R(5));
        gm_set_u8(D_8042A2B9, R(0));
    }
    R(0) = gm_u8(D_8042A225);
    R(4) = 0x80370000u;
    R(4) = D_80374980;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 0, R(0));
}
/* 0x8010A3E0 fn_8010A3E0 (by use); calls hle_GXClearVtxDesc, hle_GXSetVtxDesc,
 * hle_GXSetVtxAttrFmt, hle_GXSetChanCtrl, hle_GXSetNumChans,
 * hle_GXSetTexCoordGen2, hle_GXSetNumTexGens, hle_GXSetTevOrder ... */
static void hbm_0a3e0(GM_CTX) {
    I2_FN(0x8010A3E0u);
    gptr f = gm_frame_sp;
    R(4) = gm_u32(D_8042D2C8);
    R(0) = 0;
    R(31) = R(3);
    gm_set_u32(f + 32, R(4));
    gm_set_u32(f + 28, R(0));
    BL(0x8010A408u, hle_GXClearVtxDesc);
    R(3) = 9;
    R(4) = 1;
    BL(0x8010A414u, hle_GXSetVtxDesc);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 2;
    R(7) = 0;
    BL(0x8010A42Cu, hle_GXSetVtxAttrFmt);
    R(3) = 13;
    R(4) = 1;
    BL(0x8010A438u, hle_GXSetVtxDesc);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8010A450u, hle_GXSetVtxAttrFmt);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8010A470u, hle_GXSetChanCtrl);
    R(3) = 1;
    BL(0x8010A478u, hle_GXSetNumChans);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8010A494u, hle_GXSetTexCoordGen2);
    R(3) = 1;
    BL(0x8010A49Cu, hle_GXSetNumTexGens);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x8010A4B0u, hle_GXSetTevOrder);
    R(3) = 0;
    R(4) = 15;
    R(5) = 8;
    R(6) = 2;
    R(7) = 4;
    BL(0x8010A4C8u, hle_GXSetTevColorIn);
    R(3) = 0;
    R(4) = 7;
    R(5) = 4;
    R(6) = 1;
    R(7) = 7;
    BL(0x8010A4E0u, hle_GXSetTevAlphaIn);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8010A4FCu, hle_GXSetTevColorOp);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8010A518u, hle_GXSetTevAlphaOp);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8010A528u, hle_GXSetTevSwapMode);
    R(3) = 0;
    BL(0x8010A530u, hle_GXSetTevDirect);
    R(3) = 1;
    BL(0x8010A538u, hle_GXSetNumTevStages);
    R(3) = 0;
    BL(0x8010A540u, hle_GXSetNumIndStages);
    R(3) = 0;
    BL(0x8010A548u, hle_GXSetZCompLoc);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8010A560u, hle_GXSetAlphaCompare);
    LFS(1, F_0__D2CC);
    R(4) = f + 24;
    R(0) = gm_u32(D_8042FBF0);
    R(3) = 0;
    FMR(2, 1);
    gm_set_u32(f + 24, R(0));
    FMR(3, 1);
    LFS(4, F_1__D2D0);
    BL(0x8010A584u, hle_GXSetFog);
    R(3) = 1;
    BL(0x8010A58Cu, hle_GXSetColorUpdate);
    R(3) = 0;
    BL(0x8010A594u, hle_GXSetAlphaUpdate);
    R(3) = 0;
    BL(0x8010A59Cu, hle_GXSetCullMode);
    R(3) = f + 20;
    BL(0x8010A5A4u, hle_fn_8010A2C0);
    R(6) = gm_u8(f + 20);
    R(3) = f + 16;
    R(5) = gm_u8(f + 21);
    R(4) = gm_u8(f + 22);
    R(0) = gm_u8(f + 23);
    gm_set_u8(f + 32, R(6));
    gm_set_u8(f + 33, R(5));
    gm_set_u8(f + 34, R(4));
    gm_set_u8(f + 35, R(0));
    BL(0x8010A5CCu, hle_fn_8010A350);
    R(8) = gm_u8(f + 16);
    R(4) = f + 12;
    R(7) = gm_u8(f + 17);
    R(3) = 1;
    R(6) = gm_u8(f + 18);
    R(5) = gm_u8(f + 19);
    R(0) = gm_u32(f + 32);
    gm_set_u8(f + 28, R(8));
    gm_set_u8(f + 29, R(7));
    gm_set_u8(f + 30, R(6));
    gm_set_u8(f + 31, R(5));
    gm_set_u32(f + 12, R(0));
    BL(0x8010A600u, hle_GXSetTevColor);
    R(0) = gm_u32(f + 28);
    R(4) = f + 8;
    gm_set_u32(f + 8, R(0));
    R(3) = 2;
    BL(0x8010A614u, hle_GXSetTevColor);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8010A62Cu, hle_GXSetTevSwapModeTable);
    if (CMPS(R(31), 0) == 0) {
        R(3) = 1;
        R(4) = 2;
        R(5) = 4;
        R(6) = 15;
        BL(0x8010A660u, hle_GXSetBlendMode);
        R(3) = 7;
        R(4) = 0;
        R(5) = 0;
        R(6) = 7;
        R(7) = 0;
        BL(0x8010A678u, hle_GXSetAlphaCompare);
    } else {
        R(3) = 1;
        R(4) = 4;
        R(5) = 5;
        R(6) = 15;
        BL(0x8010A648u, hle_GXSetBlendMode);
    }
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8010A688u, hle_GXSetZMode);
    R(3) = 1;
    BL(0x8010A690u, hle_GXSetDither);
    R(3) = 0;
    R(4) = 0;
    BL(0x8010A69Cu, hle_GXSetDstAlpha);
    BL(0x8010A6A0u, hle_GXInvalidateVtxCache);
}
/* 0x8010A6C0 fn_8010A6C0 (by use) */
static void hbm_0a6c0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(7) = 0x43300000u;
    R(8) = rotl32(R(3), 5) & 0x3E0u;
    R(6) = R(3) & 0x3E0u;
    R(0) = R(8) + 4;
    gm_set_u32(f + 12, R(0));
    R(6) = R(6) + 4;
    LFD(3, D_I2F_U__D2E0);
    gm_set_u32(f + 8, R(7));
    R(0) = R(3) & 0x400u;
    CR0(ctx, R(0));
    LFS(1, F_0_000976562);
    LFD(0, f + 8);
    gm_set_u32(f + 20, R(6));
    FS(2, F(0) - F(3));
    gm_set_u32(f + 16, R(7));
    LFD(0, f + 16);
    FS(2, F(1) * F(2));
    FS(0, F(0) - F(3));
    FS(1, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_0234375);
        FS(3, F(0) + F(2));
    } else {
        LFS(0, F_0_0234375);
        FMR(3, 2);
        FS(2, F(0) + F(2));
    }
    R(0) = R(3) & 0x800u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_0234375);
        FS(4, F(0) + F(1));
    } else {
        LFS(0, F_0_0234375);
        FMR(4, 1);
        FS(1, F(0) + F(1));
    }
    R(3) = 0xCC010000u;
    R(6) = rotl32(R(4), 4) & 0xFFF0u;
    gm_set_u16(D_CC008000, R(6));
    R(0) = rotl32(R(5), 4) & 0xFFF0u;
    R(4) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(5) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    gm_set_u16(D_CC008000, R(0));
    R(4) = R(4) + 16;
    R(5) = R(5) + 16;
    STFS(D_CC008000, 2);
    STFS(D_CC008000, 1);
    gm_set_u16(D_CC008000, R(4));
    gm_set_u16(D_CC008000, R(0));
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 1);
    gm_set_u16(D_CC008000, R(4));
    gm_set_u16(D_CC008000, R(5));
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 4);
    gm_set_u16(D_CC008000, R(6));
    gm_set_u16(D_CC008000, R(5));
    STFS(D_CC008000, 2);
    STFS(D_CC008000, 4);
}
/* 0x8010A7B0 fn_8010A7B0 (by use) */
static void hbm_0a7b0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(5) = 0x43300000u;
    R(6) = rotl32(R(3), 5) & 0x3E0u;
    R(4) = R(3) & 0x3E0u;
    R(0) = R(6) + 4;
    gm_set_u32(f + 12, R(0));
    R(4) = R(4) + 4;
    LFD(6, D_I2F_U__D2E0);
    gm_set_u32(f + 8, R(5));
    R(0) = R(3) & 0x400u;
    CR0(ctx, R(0));
    LFS(4, F_0_000976562);
    LFD(0, f + 8);
    gm_set_u32(f + 20, R(4));
    FS(5, F(0) - F(6));
    gm_set_u32(f + 16, R(5));
    LFD(0, f + 16);
    FS(5, F(4) * F(5));
    FS(0, F(0) - F(6));
    FS(6, F(4) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_0234375);
        FS(7, F(0) + F(5));
    } else {
        LFS(0, F_0_0234375);
        FMR(7, 5);
        FS(5, F(0) + F(5));
    }
    R(0) = R(3) & 0x800u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_0234375);
        FS(8, F(0) + F(6));
    } else {
        LFS(0, F_0_0234375);
        FMR(8, 6);
        FS(6, F(0) + F(6));
    }
    R(3) = 0xCC010000u;
    LFS(0, F_16__D2E8);
    STFS(D_CC008000, 1);
    FS(4, F(0) + F(1));
    STFS(D_CC008000, 2);
    FS(0, F(0) + F(2));
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 5);
    STFS(D_CC008000, 6);
    STFS(D_CC008000, 4);
    STFS(D_CC008000, 2);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 7);
    STFS(D_CC008000, 6);
    STFS(D_CC008000, 4);
    STFS(D_CC008000, 0);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 7);
    STFS(D_CC008000, 8);
    STFS(D_CC008000, 1);
    STFS(D_CC008000, 0);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 5);
    STFS(D_CC008000, 8);
}
/* 0x8010A8A0 fn_8010A8A0 (by use) */
static void hbm_0a8a0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(6) = rotl32(R(3), 5) & 0x3E0u;
    R(5) = 0x43300000u;
    R(3) = R(3) & 0x3E0u;
    R(6) = R(6) + 4;
    gm_set_u32(f + 8, R(5));
    R(0) = R(3) + 4;
    LFD(6, D_I2F_U__D2E0);
    gm_set_u32(f + 12, R(6));
    LFS(4, F_0_000976562);
    LFD(0, f + 8);
    gm_set_u32(f + 20, R(0));
    FS(5, F(0) - F(6));
    LFS(7, F_8__D2EC);
    gm_set_u32(f + 16, R(5));
    LFD(0, f + 16);
    FS(5, F(4) * F(5));
    FS(0, F(0) - F(6));
    FS(4, F(4) * F(0));
    if (CMPS(R(4), 1) != 0) {
        if (CMPS(R(4), 2) != 0) {
            if (CMPS(R(4), 3) == 0) {
                LFS(0, F_0_0117188);
                FS(1, F(1) + F(7));
                FS(2, F(2) + F(7));
                FS(5, F(5) + F(0));
                FS(4, F(4) + F(0));
            }
        } else {
            LFS(0, F_0_0117188);
            FS(2, F(2) + F(7));
            FS(4, F(4) + F(0));
        }
    } else {
        LFS(0, F_0_0117188);
        FS(1, F(1) + F(7));
        FS(5, F(5) + F(0));
    }
    R(3) = 0xCC010000u;
    FS(6, F(1) + F(7));
    STFS(D_CC008000, 1);
    FS(7, F(2) + F(7));
    LFS(0, F_0_0117188);
    STFS(D_CC008000, 2);
    FS(8, F(0) + F(5));
    STFS(D_CC008000, 3);
    FS(0, F(0) + F(4));
    STFS(D_CC008000, 5);
    STFS(D_CC008000, 4);
    STFS(D_CC008000, 6);
    STFS(D_CC008000, 2);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 8);
    STFS(D_CC008000, 4);
    STFS(D_CC008000, 6);
    STFS(D_CC008000, 7);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 8);
    STFS(D_CC008000, 0);
    STFS(D_CC008000, 1);
    STFS(D_CC008000, 7);
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 5);
    STFS(D_CC008000, 0);
}
/* 0x8010A9B0 fn_8010A9B0 (by use); calls fn_80014380, fn_8010A3E0, hle_GXInitTexObj,
 * hle_GXLoadTexObj */
static void hbm_0a9b0(GM_CTX) {
    I2_FN(0x8010A9B0u);
    gptr f = gm_frame_sp;
    R(5) = 0x80370000u;
    R(4) = 511;
    R(31) = R(6);
    R(30) = R(3);
    R(3) = D_803749A0;
    BL(0x8010A9DCu, hle_fn_80014380);
    R(3) = R(31) & 0xFFu;
    BL(0x8010A9E4u, hle_fn_8010A3E0);
    R(4) = R(30);
    R(3) = f + 8;
    R(5) = 1024;
    R(6) = 1024;
    R(7) = 5;
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    BL(0x8010AA08u, hle_GXInitTexObj);
    R(3) = f + 8;
    R(4) = 0;
    BL(0x8010AA14u, hle_GXLoadTexObj);
}
/* 0x8010AA30 fn_8010AA30 (by use); calls fn_80014480 */
static void hbm_0aa30(GM_CTX) {
    R(3) = 0x80370000u;
    R(3) = D_803749A0;
    hle_fn_80014480(ctx, base); return;
}
/* 0x8010AA40 fn_8010AA40 (by use); calls hle_GXBegin */
static void hbm_0aa40(GM_CTX) {
    R(0) = R(3);
    R(3) = 128;
    R(5) = rotl32(R(0), 2) & 0xFFFCu;
    R(4) = 0;
    hle_GXBegin(ctx, base); return;
}
/* 0x8010AA60 fn_8010AA60 (by use); calls fn_8010A6C0 */
static void hbm_0aa60(GM_CTX) {
    hle_fn_8010A6C0(ctx, base); return;
}
/* 0x8010AA70 fn_8010AA70 (by use); calls fn_8010A7B0 */
static void hbm_0aa70(GM_CTX) {
    hle_fn_8010A7B0(ctx, base); return;
}
/* 0x8010AA80 fn_8010AA80 (by use); calls fn_8010A8A0 */
static void hbm_0aa80(GM_CTX) {
    hle_fn_8010A8A0(ctx, base); return;
}
/* 0x8010AA90 fn_8010AA90 (by use) */
static void hbm_0aa90(GM_CTX) {
}
/* 0x8010AAA0 fn_8010AAA0 (by use); calls fn_80014380, GetRenderModeObj__Q34nw4r3g3d8G3DStateFv,
 * fn_8010A3E0, hle_C_MTXOrtho, GXSetProjection, GXSetViewport, GXSetScissor,
 * hle_GXClearVtxDesc ... */
static void hbm_0aaa0(GM_CTX) {
    I2_FN(0x8010AAA0u);
    gptr f = gm_frame_sp;
    R(3) = 0x80370000u;
    R(4) = 511;
    R(0) = 0x43300000u;
    R(3) = D_803749A0;
    gm_set_u32(f + 128, R(0));
    gm_set_u32(f + 136, R(0));
    BL(0x8010AAD4u, hle_fn_80014380);
    BL(0x8010AAD8u, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(29) = gm_u16(R(3) + 6);
    R(3) = 1;
    BL(0x8010AAE4u, hle_fn_8010A3E0);
    gm_set_u32(f + 132, R(29));
    R(0) = R(29) + 32;
    R(30) = 0;
    R(31) = 32;
    gm_set_u32(f + 140, R(0));
    R(3) = f + 64;
    LFD(0, f + 128);
    LFD(2, f + 136);
    LFD(4, D_I2F_U__D2E0);
    gm_set_u32(f + 132, R(30));
    FS(1, F(0) - F(4));
    LFS(5, F_0__D2CC);
    gm_set_u32(f + 140, R(31));
    FS(2, F(2) - F(4));
    LFD(3, f + 128);
    LFD(0, f + 136);
    FS(3, F(3) - F(4));
    LFS(6, F_1__D2D0);
    FS(4, F(0) - F(4));
    BL(0x8010AB34u, hle_C_MTXOrtho);
    R(3) = f + 64;
    R(4) = 1;
    BL(0x8010AB40u, hle_GXSetProjection);
    gm_set_u32(f + 132, R(30));
    LFD(4, D_I2F_U__D2E0);
    LFD(0, f + 128);
    gm_set_u32(f + 140, R(29));
    FS(1, F(0) - F(4));
    LFS(5, F_0__D2CC);
    LFD(0, f + 136);
    gm_set_u32(f + 132, R(31));
    FS(2, F(0) - F(4));
    LFS(6, F_1__D2D0);
    gm_set_u32(f + 140, R(31));
    LFD(3, f + 128);
    LFD(0, f + 136);
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8010AB80u, hle_GXSetViewport);
    R(4) = R(29);
    R(3) = 0;
    R(5) = 32;
    R(6) = 32;
    BL(0x8010AB94u, hle_GXSetScissor);
    BL(0x8010AB98u, hle_GXClearVtxDesc);
    R(3) = 9;
    R(4) = 1;
    BL(0x8010ABA4u, hle_GXSetVtxDesc);
    R(3) = 13;
    R(4) = 1;
    BL(0x8010ABB0u, hle_GXSetVtxDesc);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8010ABC8u, hle_GXSetVtxAttrFmt);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8010ABE0u, hle_GXSetVtxAttrFmt);
    R(3) = 1;
    R(4) = 0;
    BL(0x8010ABECu, hle_fn_801C8EE0);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8010AC04u, hle_GXSetAlphaCompare);
    R(3) = 1;
    BL(0x8010AC0Cu, hle_GXSetColorUpdate);
    R(3) = 1;
    BL(0x8010AC14u, hle_GXSetAlphaUpdate);
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    R(6) = 3;
    BL(0x8010AC28u, hle_GXSetBlendMode);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x8010AC38u, hle_GXSetZMode);
    R(3) = 0;
    BL(0x8010AC40u, hle_GXSetDither);
    LFS(1, F_0__D2CC);
    R(4) = f + 8;
    R(0) = gm_u32(D_8042FBF0);
    R(3) = 0;
    FMR(2, 1);
    gm_set_u32(f + 8, R(0));
    FMR(3, 1);
    LFS(4, F_1__D2D0);
    BL(0x8010AC64u, hle_GXSetFog);
    R(3) = 0;
    R(4) = 0;
    BL(0x8010AC70u, hle_GXSetDstAlpha);
    R(3) = f + 16;
    BL(0x8010AC78u, hle_PSMTXIdentity);
    R(3) = 27;
    BL(0x8010AC80u, hle_GXSetCurrentMtx);
    R(3) = f + 16;
    R(4) = 27;
    BL(0x8010AC8Cu, hle_GXLoadPosMtxImm);
    R(3) = f + 16;
    R(4) = 27;
    BL(0x8010AC98u, hle_GXLoadNrmMtxImm);
}
/* 0x8010ACC0 fn_8010ACC0 (by use); calls fn_80014480, hle_GXSetCurrentMtx,
 * hle_GXPixModeSync */
static void hbm_0acc0(GM_CTX) {
    I2_FN(0x8010ACC0u);
    R(3) = 0x80370000u;
    R(3) = D_803749A0;
    BL(0x8010ACD8u, hle_fn_80014480);
    R(3) = 0;
    BL(0x8010ACE0u, hle_GXSetCurrentMtx);
    BL(0x8010ACE4u, hle_GXPixModeSync);
}
/* 0x8010AD00 fn_8010AD00 (by use); calls GetRenderModeObj__Q34nw4r3g3d8G3DStateFv,
 * hle_GXInitTexObj, hle_GXInitTexObjLOD, hle_GXLoadTexObj, hle_GXBegin,
 * GXSetTexCopySrc, hle_GXSetTexCopyDst, hle_GXSetCopyFilter ... */
static void hbm_0ad00(GM_CTX) {
    I2_FN(0x8010AD00u);
    gptr f = gm_frame_sp;
    R(0) = 0x43300000u;
    R(31) = R(6);
    R(30) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    gm_set_u32(f + 40, R(0));
    gm_set_u32(f + 48, R(0));
    BL(0x8010AD3Cu, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(0) = rotl32(R(31), 11) & 0xFFFFF800u;
    R(31) = gm_u16(R(3) + 6);
    R(3) = f + 8;
    R(5) = 32;
    R(4) = R(30) + R(0);
    R(6) = 32;
    R(7) = 5;
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    BL(0x8010AD68u, hle_GXInitTexObj);
    LFS(1, F_0__D2CC);
    R(3) = f + 8;
    R(4) = 0;
    R(5) = 0;
    FMR(2, 1);
    R(6) = 0;
    FMR(3, 1);
    R(7) = 0;
    R(8) = 0;
    BL(0x8010AD90u, hle_GXInitTexObjLOD);
    R(3) = f + 8;
    R(4) = 0;
    BL(0x8010AD9Cu, hle_GXLoadTexObj);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x8010ADACu, hle_GXBegin);
    R(0) = 0;
    gm_set_u32(f + 44, R(0));
    LFD(5, D_I2F_U__D2E0);
    R(0) = 32;
    LFD(1, f + 40);
    R(7) = 0xCC010000u;
    gm_set_u32(f + 52, R(31));
    R(5) = 32;
    FS(6, F(1) - F(5));
    LFS(8, F_0__D2CC);
    LFD(0, f + 48);
    R(6) = 32;
    gm_set_u32(f + 44, R(0));
    FS(7, F(0) - F(5));
    LFD(0, f + 40);
    ctx->f[1].u = fctiw_bits(F(6), 1);
    STFS(R(7) - 32768, 6);
    FS(2, F(0) - F(5));
    LFS(9, F_1__D2D0);
    STFS(R(7) - 32768, 7);
    ctx->f[0].u = fctiw_bits(F(7), 1);
    STFS(R(7) - 32768, 8);
    FS(3, F(6) + F(2));
    gm_set_u32(f + 52, R(0));
    LFD(2, f + 48);
    STFS(R(7) - 32768, 8);
    FS(2, F(2) - F(5));
    STFS(R(7) - 32768, 3);
    STFS(R(7) - 32768, 7);
    FS(4, F(6) + F(2));
    gm_set_u32(f + 44, R(0));
    LFD(2, f + 40);
    STFS(R(7) - 32768, 9);
    FS(2, F(2) - F(5));
    STFS(R(7) - 32768, 8);
    STFD(f + 56, 1);
    FS(3, F(7) + F(2));
    gm_set_u32(f + 52, R(0));
    R(3) = gm_u32(f + 60);
    STFS(R(7) - 32768, 4);
    LFD(2, f + 48);
    R(3) = R(3) & 0xFFFFu;
    STFS(R(7) - 32768, 3);
    FS(2, F(2) - F(5));
    STFS(R(7) - 32768, 9);
    STFS(R(7) - 32768, 9);
    FS(2, F(7) + F(2));
    STFS(R(7) - 32768, 6);
    STFS(R(7) - 32768, 2);
    STFD(f + 64, 0);
    STFS(R(7) - 32768, 8);
    R(4) = gm_u32(f + 68);
    STFS(R(7) - 32768, 9);
    R(4) = R(4) & 0xFFFFu;
    BL(0x8010AE88u, hle_GXSetTexCopySrc);
    R(3) = 1024;
    R(4) = 1024;
    R(5) = 5;
    R(6) = 0;
    BL(0x8010AE9Cu, hle_GXSetTexCopyDst);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    BL(0x8010AEB0u, hle_GXSetCopyFilter);
    R(3) = R(29) & 0x1Fu;
    R(0) = rotl32(R(29), 3) & 0x1F00u;
    R(0) = R(3) + R(0);
    R(4) = 0;
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(3) = R(28) + R(0);
    BL(0x8010AECCu, hle_GXCopyTex);
}
/* 0x8010AEF0 fn_8010AEF0: dHbm's unit static init; calls fn_80014330,
 * __register_global_object_802DC780 */
static void hbm_sinit(GM_CTX) {
    I2_FN(0x8010AEF0u);
    R(31) = 0x80370000u;
    R(3) = D_803749A0;
    BL(0x8010AF0Cu, hle_fn_80014330);
    R(4) = 0x80010000u;
    R(5) = 0x80370000u;
    R(3) = D_803749A0;
    R(4) = FN_80014340;
    R(5) = D_80374990;
    BL(0x8010AF24u, __register_global_object_802DC780);
}
/* ================================================================== dfukidashiManager_c (rest: the unit's static init) */
/* 0x801573B0 fn_801573B0: dfukidashiInfo_c's unit static init: its state IDs (StartWait,
 * OnStageStart, Move, Exit) and global objects [was in gm_pf_family.c] */
static void fuki_sinit(GM_CTX) {
    GM_FRAME(384); gptr f = gm_frame_sp;
    STFD(f + 368, 31);
    psq_st(ctx, base, 31, f + 376, 0, 0);
    STFD(f + 352, 30);
    psq_st(ctx, base, 30, f + 360, 0, 0);
    STFD(f + 336, 29);
    psq_st(ctx, base, 29, f + 344, 0, 0);
    STFD(f + 320, 28);
    psq_st(ctx, base, 28, f + 328, 0, 0);
    STFD(f + 304, 27);
    psq_st(ctx, base, 27, f + 312, 0, 0);
    STFD(f + 288, 26);
    psq_st(ctx, base, 26, f + 296, 0, 0);
    STFD(f + 272, 25);
    psq_st(ctx, base, 25, f + 280, 0, 0);
    STFD(f + 256, 24);
    psq_st(ctx, base, 24, f + 264, 0, 0);
    STFD(f + 240, 23);
    psq_st(ctx, base, 23, f + 248, 0, 0);
    STFD(f + 224, 22);
    psq_st(ctx, base, 22, f + 232, 0, 0);
    STFD(f + 208, 21);
    psq_st(ctx, base, 21, f + 216, 0, 0);
    STFD(f + 192, 20);
    psq_st(ctx, base, 20, f + 200, 0, 0);
    STFD(f + 176, 19);
    psq_st(ctx, base, 19, f + 184, 0, 0);
    STFD(f + 160, 18);
    psq_st(ctx, base, 18, f + 168, 0, 0);
    STFD(f + 144, 17);
    psq_st(ctx, base, 17, f + 152, 0, 0);
    STFD(f + 128, 16);
    psq_st(ctx, base, 16, f + 136, 0, 0);
    STFD(f + 112, 15);
    psq_st(ctx, base, 15, f + 120, 0, 0);
    STFD(f + 96, 14);
    psq_st(ctx, base, 14, f + 104, 0, 0);
    R(0) = gm_u8(D_8042A324);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, DFUKIDASHIINFO_C_C_MARIO_PROPEL_OFFSET_Y);
        R(3) = 0x80370000u;
        STFD(f + 8, 0);
        R(4) = D_80376F78;
        LFS(0, DFUKIDASHIINFO_C_C_MARIO_PENGUIN_OFFSET_Y);
        LFS(7, DFUKIDASHIINFO_C_C_MARIO_MAME_OFFSET_Y);
        STFD(f + 16, 0);
        LFS(0, DFUKIDASHIINFO_C_C_MARIO_ICE_OFFSET_Y);
        STFD(f + 24, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_NORMAL_OFFSET_Y);
        STFS(R(4) + 124, 7);
        LFD(7, f + 8);
        STFD(f + 32, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_SUPER_OFFSET_Y);
        LFS(28, F_0__C50C);
        LFS(29, F_0__C514);
        LFS(30, F_0__C51C);
        LFS(31, F_0__C524);
        LFS(13, F_0__C52C);
        LFS(12, F_0__C534);
        LFS(11, F_0__C53C);
        LFS(6, DFUKIDASHIINFO_C_C_KINOPIO_NORMAL_OFFSET_Y);
        LFS(5, DFUKIDASHIINFO_C_C_KINOPIO_SUPER_OFFSET_Y);
        LFS(4, DFUKIDASHIINFO_C_C_KINOPIO_FIRE_OFFSET_Y);
        STFS(R(4) + 128, 7);
        LFD(7, f + 16);
        STFD(f + 40, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_FIRE_OFFSET_Y);
        STFS(R(4) + 132, 7);
        LFD(7, f + 24);
        STFD(f + 48, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_MAME_OFFSET_Y);
        STFS(R(4) + 136, 7);
        LFD(7, f + 32);
        STFD(f + 56, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_PROPEL_OFFSET_Y);
        STFS(R(4) + 140, 7);
        LFD(7, f + 40);
        STFD(f + 64, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_PENGUIN_OFFSET_Y);
        STFS(R(4) + 144, 7);
        LFD(7, f + 48);
        STFD(f + 72, 0);
        LFS(0, DFUKIDASHIINFO_C_C_LUIGI_ICE_OFFSET_Y);
        STFS(R(4) + 148, 7);
        LFD(7, f + 56);
        STFD(f + 80, 0);
        LFS(14, F_0__C49C);
        STFS(R(4) + 152, 7);
        LFD(7, f + 64);
        STFS(R(4) + 156, 7);
        LFD(7, f + 72);
        LFS(15, F_0__C4A4);
        LFS(16, F_0__C4AC);
        LFS(17, F_0__C4B4);
        LFS(18, F_0__C4BC);
        LFS(19, F_0__C4C4);
        LFS(20, F_0__C4CC);
        LFS(21, F_0__C4D4);
        LFS(22, F_0__C4DC);
        LFS(23, F_0__C4E4);
        LFS(24, F_0__C4EC);
        LFS(25, F_0__C4F4);
        LFS(26, F_0__C4FC);
        LFS(27, F_0__C504);
        LFS(10, DFUKIDASHIINFO_C_C_MARIO_NORMAL_OFFSET_Y);
        LFS(9, DFUKIDASHIINFO_C_C_MARIO_SUPER_OFFSET_Y);
        LFS(8, DFUKIDASHIINFO_C_C_MARIO_FIRE_OFFSET_Y);
        LFS(3, DFUKIDASHIINFO_C_C_KINOPIO_MAME_OFFSET_Y);
        LFS(2, DFUKIDASHIINFO_C_C_KINOPIO_PROPEL_OFFSET_Y);
        LFS(1, DFUKIDASHIINFO_C_C_KINOPIO_PENGUIN_OFFSET_Y);
        LFS(0, DFUKIDASHIINFO_C_C_KINOPIO_ICE_OFFSET_Y);
        STFS(R(4) + 160, 7);
        LFD(7, f + 80);
        STFS(D_80376F78, 14);
        STFS(R(4) + 4, 15);
        STFS(R(4) + 8, 16);
        STFS(R(4) + 12, 17);
        STFS(R(4) + 16, 18);
        STFS(R(4) + 20, 19);
        STFS(R(4) + 24, 20);
        STFS(R(4) + 28, 21);
        STFS(R(4) + 32, 22);
        STFS(R(4) + 36, 23);
        STFS(R(4) + 40, 24);
        STFS(R(4) + 44, 25);
        STFS(R(4) + 48, 26);
        STFS(R(4) + 52, 27);
        STFS(R(4) + 56, 28);
        STFS(R(4) + 60, 29);
        STFS(R(4) + 64, 30);
        STFS(R(4) + 68, 31);
        STFS(R(4) + 72, 13);
        STFS(R(4) + 76, 12);
        STFS(R(4) + 80, 11);
        STFS(R(4) + 84, 28);
        STFS(R(4) + 88, 29);
        STFS(R(4) + 92, 30);
        STFS(R(4) + 96, 31);
        STFS(R(4) + 100, 13);
        STFS(R(4) + 104, 12);
        STFS(R(4) + 108, 11);
        STFS(R(4) + 112, 10);
        STFS(R(4) + 116, 9);
        STFS(R(4) + 120, 8);
        STFS(R(4) + 164, 7);
        STFS(R(4) + 168, 6);
        STFS(R(4) + 172, 5);
        STFS(R(4) + 176, 4);
        STFS(R(4) + 180, 3);
        STFS(R(4) + 184, 2);
        STFS(R(4) + 188, 1);
        STFS(R(4) + 192, 0);
        STFS(R(4) + 196, 6);
        STFS(R(4) + 200, 5);
        STFS(R(4) + 204, 4);
        R(3) = gm_u32(D_8042C498);
        R(0) = 1;
        STFS(R(4) + 208, 3);
        STFS(R(4) + 212, 2);
        STFS(R(4) + 216, 1);
        STFS(R(4) + 220, 0);
        gm_set_u16(R(4) + 224, R(3));
        gm_set_u8(D_8042A324, R(0));
    }
    psq_l(ctx, base, 31, f + 376, 0, 0);
    LFD(31, f + 368);
    psq_l(ctx, base, 30, f + 360, 0, 0);
    LFD(30, f + 352);
    psq_l(ctx, base, 29, f + 344, 0, 0);
    LFD(29, f + 336);
    psq_l(ctx, base, 28, f + 328, 0, 0);
    LFD(28, f + 320);
    psq_l(ctx, base, 27, f + 312, 0, 0);
    LFD(27, f + 304);
    psq_l(ctx, base, 26, f + 296, 0, 0);
    LFD(26, f + 288);
    psq_l(ctx, base, 25, f + 280, 0, 0);
    LFD(25, f + 272);
    psq_l(ctx, base, 24, f + 264, 0, 0);
    LFD(24, f + 256);
    psq_l(ctx, base, 23, f + 248, 0, 0);
    LFD(23, f + 240);
    psq_l(ctx, base, 22, f + 232, 0, 0);
    LFD(22, f + 224);
    psq_l(ctx, base, 21, f + 216, 0, 0);
    LFD(21, f + 208);
    psq_l(ctx, base, 20, f + 200, 0, 0);
    LFD(20, f + 192);
    psq_l(ctx, base, 19, f + 184, 0, 0);
    LFD(19, f + 176);
    psq_l(ctx, base, 18, f + 168, 0, 0);
    LFD(18, f + 160);
    psq_l(ctx, base, 17, f + 152, 0, 0);
    LFD(17, f + 144);
    psq_l(ctx, base, 16, f + 136, 0, 0);
    LFD(16, f + 128);
    psq_l(ctx, base, 15, f + 120, 0, 0);
    LFD(15, f + 112);
    psq_l(ctx, base, 14, f + 104, 0, 0);
    LFD(14, f + 96);
}
/* ================================================================== dScBoot_c (BOOT, the boot scene) */
/* 0x8015B930 fn_8015B930 (by use); calls AllocateMemoryBlock, fn_8015C130 [was in gm_pf_family.c] */
static void boot_5b930(GM_CTX) {
    I2_FN(0x8015B930u);
    R(3) = 272;
    BL(0x8015B944u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015B950u, hle_fn_8015C130);
    }
}
/* 0x8015B960 fn_8015B960 (by use); calls RenderAllLayouts__Fv [was in gm_pf_family.c] */
static void boot_5b960(GM_CTX) {
    hle_RenderAllLayouts__Fv(ctx, base); return;
}
/* 0x8015B970 fn_8015B970 (by use); calls hle_fn_80160020, hle_fn_8015FF40 [was in gm_pf_family.c] */
static void boot_5b970(GM_CTX) {
    I2_FN(0x8015B970u);
    R(31) = 0x80370000u;
    R(3) = D_80377300;
    BL(0x8015B98Cu, hle_fn_80160020);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31) + 29440;
        BL(0x8015B99Cu, hle_fn_8015FF40);
        R(3) = 1;
    }
}
/* 0x8015B9C0 fn_8015B9C0 (by use); calls hle_fn_80160020, hle_fn_8015FF40 [was in gm_pf_family.c] */
static void boot_5b9c0(GM_CTX) {
    I2_FN(0x8015B9C0u);
    R(31) = 0x80370000u;
    R(3) = D_80377358;
    BL(0x8015B9DCu, hle_fn_80160020);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31) + 29528;
        BL(0x8015B9ECu, hle_fn_8015FF40);
        R(3) = 1;
    }
}
/* 0x8015BA10 fn_8015BA10 (by use); calls hle_fn_80160020, hle_fn_8015FF40 [was in gm_pf_family.c] */
static void boot_5ba10(GM_CTX) {
    I2_FN(0x8015BA10u);
    R(31) = 0x80370000u;
    R(3) = D_803773B0;
    BL(0x8015BA2Cu, hle_fn_80160020);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31) + 29616;
        BL(0x8015BA3Cu, hle_fn_8015FF40);
        R(3) = 1;
    }
}
/* 0x8015BA60 fn_8015BA60 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5ba60(GM_CTX) {
    I2_FN(0x8015BA60u);
    R(3) = 7;
    BL(0x8015BA74u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
    } else {
        R(3) = 5;
        BL(0x8015BA84u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
        } else {
            R(3) = 6;
            BL(0x8015BA94u, hle_fn_8008F620);
            if (CMPS(R(3), 1) != 0) {
                R(3) = 0;
            } else {
                R(3) = 9;
                BL(0x8015BAA4u, hle_fn_8008F620);
                if (CMPS(R(3), 1) != 0) {
                    R(3) = 0;
                } else {
                    R(3) = 711;
                    BL(0x8015BAB4u, hle_fn_8008F620);
                    if (CMPS(R(3), 1) != 0) {
                        R(3) = 0;
                    } else {
                        R(3) = 8;
                        BL(0x8015BAC4u, hle_fn_8008F620);
                        if (CMPS(R(3), 1) != 0) {
                            R(3) = 0;
                        } else {
                            R(3) = 1;
                        }
                    }
                }
            }
        }
    }
}
/* 0x8015BAF0 fn_8015BAF0 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5baf0(GM_CTX) {
    I2_FN(0x8015BAF0u);
    R(3) = 0;
    BL(0x8015BB04u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BB20 fn_8015BB20 (by use) */
static void boot_5bb20(GM_CTX) {
    R(3) = 1;
}
/* 0x8015BB30 fn_8015BB30 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5bb30(GM_CTX) {
    I2_FN(0x8015BB30u);
    R(3) = 4;
    BL(0x8015BB44u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BB60 fn_8015BB60 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5bb60(GM_CTX) {
    I2_FN(0x8015BB60u);
    R(3) = 3;
    BL(0x8015BB74u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BB90 fn_8015BB90 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5bb90(GM_CTX) {
    I2_FN(0x8015BB90u);
    R(3) = 10;
    BL(0x8015BBA4u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BBC0 fn_8015BBC0 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5bbc0(GM_CTX) {
    I2_FN(0x8015BBC0u);
    R(3) = 11;
    BL(0x8015BBD4u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BBF0 fn_8015BBF0 (by use); calls hle_fn_8008F620 [was in gm_pf_family.c] */
static void boot_5bbf0(GM_CTX) {
    I2_FN(0x8015BBF0u);
    R(3) = 704;
    BL(0x8015BC04u, hle_fn_8008F620);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 741;
        BL(0x8015BC1Cu, hle_fn_8008F620);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 0;
    }
}
/* 0x8015BC40 fn_8015BC40 (by use); calls _Z20CreateParentedObjectsPvic [was in gm_pf_family.c] */
static void boot_5bc40(GM_CTX) {
    I2_FN(0x8015BC40u);
    R(5) = 0;
    R(6) = 0;
    R(31) = R(3);
    R(3) = 620;
    R(4) = R(31);
    BL(0x8015BC68u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 240, R(3));
    R(3) = 1;
}
/* 0x8015BC90 fn_8015BC90 (by use) [was in gm_pf_family.c] */
static void boot_5bc90(GM_CTX) {
    R(3) = gm_u32(R(3) + 240);
    R(3) = gm_u8(R(3) + 520);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x8015BCB0 fn_8015BCB0 (by use); calls CreateWarningManager__17dWarningManager_cFv_8010D190,
 * fn_8015BCE0 [was in gm_pf_family.c] */
static void boot_5bcb0(GM_CTX) {
    I2_FN(0x8015BCB0u);
    BL(0x8015BCC0u, hle_CreateWarningManager__17dWarningManager_cFv);
    BL(0x8015BCC4u, hle_fn_8015BCE0);
    R(3) = 1;
}
/* 0x8015BCE0 fn_8015BCE0 (by use) [was in gm_pf_family.c] */
static void boot_5bce0(GM_CTX) {
    R(3) = gm_u32(DWARNINGMANAGER_C_M_WARNINGFORBID);
    R(0) = R(3) + 1;
    gm_set_u32(DWARNINGMANAGER_C_M_WARNINGFORBID, R(0));
}
/* 0x8015BCF0 fn_8015BCF0 (by use) [was in gm_pf_family.c] */
static void boot_5bcf0(GM_CTX) {
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = 0x80160000u;
    R(5) = FN_8015B960;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}
/* 0x8015BD10 fn_8015BD10 (by use); calls boot__6dAudioFv_8006A280 [was in gm_pf_family.c] */
static void boot_5bd10(GM_CTX) {
    I2_FN(0x8015BD10u);
    BL(0x8015BD20u, hle_boot__6dAudioFv);
    R(3) = 1;
}
/* 0x8015BD40 fn_8015BD40 (by use); calls createOrDie__15mDvd_callback_cFPFPv_PvPv_8016B950 [was in
 * gm_pf_family.c] */
static void boot_5bd40(GM_CTX) {
    I2_FN(0x8015BD40u);
    R(3) = 0x80160000u;
    R(4) = 0;
    R(3) = FN_8015BD10;
    BL(0x8015BD5Cu, hle_createOrDie__15mDvd_callback_cFPFPv_PvPv);
    gm_set_u32(D_8042A350, R(3));
    R(3) = 1;
}
/* 0x8015BD80 fn_8015BD80 (by use); calls destroy__14mDvd_command_cFv_8016B7E0,
 * FUN_8006a6a0__6dAudioFb_8006A6A0, loadSceneSnd__6dAudioFv_8006A6F0 [was in gm_pf_family.c] */
static void boot_5bd80(GM_CTX) {
    I2_FN(0x8015BD80u);
    R(3) = gm_u32(D_8042A350);
    R(0) = gm_u8(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8015BDA8u, hle_destroy__14mDvd_command_cFv);
        R(0) = 0;
        gm_set_u32(D_8042A350, R(0));
        R(3) = 1;
        BL(0x8015BDB8u, hle_FUN_8006a6a0__6dAudioFb);
        BL(0x8015BDBCu, hle_loadSceneSnd__6dAudioFv);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8015BDD0 fn_8015BDD0 (by use); calls isLoadedSceneSnd__6dAudioFv_8006A760 [was in
 * gm_pf_family.c] */
static void boot_5bdd0(GM_CTX) {
    I2_FN(0x8015BDD0u);
    R(31) = R(3);
    BL(0x8015BDE8u, hle_isLoadedSceneSnd__6dAudioFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 258, R(0));
        R(3) = 1;
    }
}
/* 0x8015BE20 fn_8015BE20 (by use); calls GetInstance__Q24dHbm8Manage_cFv, Load__Q24dHbm8Manage_cFv
 * [was in gm_pf_family.c] */
static void boot_5be20(GM_CTX) {
    I2_FN(0x8015BE20u);
    R(31) = 0;
    BL(0x8015BE38u, hle_GetInstance__Q24dHbm8Manage_cFv);
    BL(0x8015BE3Cu, hle_Load__Q24dHbm8Manage_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(31) = 1;
    }
    R(3) = R(31);
}
/* 0x8015BE60 fn_8015BE60 (by use); calls QueueArcLoad [was in gm_pf_family.c] */
static void boot_5be60(GM_CTX) {
    I2_FN(0x8015BE60u);
    R(4) = 0x80330000u;
    R(5) = 0x802F0000u;
    R(4) = D_803280A0;
    R(5) = D_802F5A30;
    R(6) = 0;
    R(3) = gm_u32(DVDCLASS);
    BL(0x8015BE88u, hle_QueueArcLoad);
    R(3) = 1;
}
/* 0x8015BEA0 fn_8015BEA0 (by use); calls fn_800DF7D0 [was in gm_pf_family.c] */
static void boot_5bea0(GM_CTX) {
    I2_FN(0x8015BEA0u);
    R(5) = 0x80330000u;
    R(4) = D_804293F8;
    R(5) = D_803280D4;
    R(6) = 3;
    R(7) = 0;
    R(3) = gm_u32(DVDCLASS);
    BL(0x8015BEC8u, hle_fn_800DF7D0);
    R(3) = 1;
}
/* 0x8015BEE0 fn_8015BEE0 (by use); calls EnsureAllArcsAreLoaded [was in gm_pf_family.c] */
static void boot_5bee0(GM_CTX) {
    I2_FN(0x8015BEE0u);
    R(3) = gm_u32(DVDCLASS);
    R(3) = R(3) + 4;
    BL(0x8015BEF8u, hle_EnsureAllArcsAreLoaded);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8015BF10 fn_8015BF10 (by use); calls hle_fn_8001C240 [was in gm_pf_family.c] */
static void boot_5bf10(GM_CTX) {
    I2_FN(0x8015BF10u);
    R(3) = gm_u32(D_80429C40);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8015BF2Cu, hle_fn_8001C240);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}
/* 0x8015BF50 fn_8015BF50 (by use); calls hle_fn_8001BC60 [was in gm_pf_family.c] */
static void boot_5bf50(GM_CTX) {
    I2_FN(0x8015BF50u);
    R(3) = gm_u32(D_80429C38);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8015BF6Cu, hle_fn_8001BC60);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}
/* 0x8015BF90 fn_8015BF90 (by use); calls hle_fn_8001C760 [was in gm_pf_family.c] */
static void boot_5bf90(GM_CTX) {
    I2_FN(0x8015BF90u);
    R(3) = gm_u32(D_80429C48);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8015BFACu, hle_fn_8001C760);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}
/* 0x8015BFD0 fn_8015BFD0 (by use); calls hle_fn_8001B470 [was in gm_pf_family.c] */
static void boot_5bfd0(GM_CTX) {
    I2_FN(0x8015BFD0u);
    R(3) = gm_u32(D_80429C30);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8015BFECu, hle_fn_8001B470);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}
/* 0x8015C010 fn_8015C010 (by use); calls _Z20CreateParentedObjectsPvic [was in gm_pf_family.c] */
static void boot_5c010(GM_CTX) {
    I2_FN(0x8015C010u);
    R(5) = 0;
    R(6) = 0;
    R(31) = R(3);
    R(3) = 704;
    R(4) = R(31);
    BL(0x8015C038u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 244, R(3));
    R(4) = R(31);
    R(3) = 719;
    R(5) = 0;
    R(6) = 0;
    BL(0x8015C050u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 248, R(3));
    R(3) = 1;
}
/* 0x8015C070 fn_8015C070 (by use) [was in gm_pf_family.c] */
static void boot_5c070(GM_CTX) {
    R(3) = gm_u8(DWARNINGMANAGER_C_M_CREATED);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x8015C090 fn_8015C090 (by use); calls _Z20CreateParentedObjectsPvic [was in gm_pf_family.c] */
static void boot_5c090(GM_CTX) {
    I2_FN(0x8015C090u);
    R(5) = 0;
    R(6) = 0;
    R(31) = R(3);
    R(3) = 741;
    R(4) = R(31);
    BL(0x8015C0B8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 252, R(3));
    R(3) = 1;
}
/* 0x8015C0E0 fn_8015C0E0 (by use) [was in gm_pf_family.c] */
static void boot_5c0e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 252);
    R(3) = gm_u8(R(3) + 520);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x8015C100 fn_8015C100 (by use) [was in gm_pf_family.c] */
static void boot_5c100(GM_CTX) {
    R(4) = gm_u32(R(3) + 244);
    R(3) = gm_u32(R(3) + 248);
    R(0) = gm_u8(R(4) + 660);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(3) + 3384);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}
/* 0x8015C130 fn_8015C130 (by use); calls __ct__8dScene_cFv,
 * __ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c [was in
 * gm_pf_family.c] */
static void boot_5c130(GM_CTX) {
    I2_FN(0x8015C130u);
    gptr f = gm_frame_sp;
    R(25) = R(3);
    BL(0x8015C14Cu, hle___ct__8dScene_cFv);
    R(3) = 0x80330000u;
    R(26) = 0x80330000u;
    R(27) = 0x80300000u;
    R(28) = 0x80330000u;
    R(29) = 0x80330000u;
    R(3) = D_80328180;
    R(26) = D_80328200;
    R(27) = D_802FEAF8;
    R(28) = D_80328230;
    R(29) = D_80328248;
    R(30) = 0;
    R(6) = 0x80370000u;
    gm_set_u32(R(25) + 96, R(3));
    R(5) = R(25) + 124;
    R(4) = R(25) + 120;
    R(3) = R(25) + 140;
    gm_set_u32(R(25) + 116, R(26));
    R(6) = D_803774C8;
    gm_set_u32(R(25) + 120, R(27));
    gm_set_u32(R(25) + 124, R(28));
    gm_set_u32(R(25) + 128, R(29));
    gm_set_u32(R(25) + 132, R(25));
    gm_set_u32(R(25) + 136, R(30));
    BL(0x8015C1ACu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(31) = 0x80330000u;
    R(6) = 0x80370000u;
    R(31) = D_803281D0;
    gm_set_u32(R(25) + 116, R(31));
    R(5) = R(25) + 184;
    R(4) = R(25) + 180;
    gm_set_u32(R(25) + 176, R(26));
    R(3) = R(25) + 200;
    R(6) = D_80377408;
    gm_set_u32(R(25) + 180, R(27));
    gm_set_u32(R(25) + 184, R(28));
    gm_set_u32(R(25) + 188, R(29));
    gm_set_u32(R(25) + 192, R(25));
    gm_set_u32(R(25) + 196, R(30));
    BL(0x8015C1E8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = D_8042A348;
    gm_set_u32(R(25) + 176, R(31));
    R(11) = f + 48;
    R(3) = R(25);
    gm_set_u32(R(25) + 112, R(0));
    gm_set_u32(D_8042A340, R(25));
}
/* 0x8015C220 fn_8015C220 (by use); calls __dl__FPv_802B9280 */
static void boot_5c220(GM_CTX) {
    I2_FN(0x8015C220u);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8015C248u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}
/* 0x8015C260 fn_8015C260 (by use); calls __dl__FPv_802B9280 */
static void boot_5c260(GM_CTX) {
    I2_FN(0x8015C260u);
    R(31) = R(3);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8015C288u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}
/* 0x8015C2A0 fn_8015C2A0 (by use); calls __dt__15dStateMgrBase_cFv, __dl__FPv_802B9280 */
static void boot_5c2a0(GM_CTX) {
    I2_FN(0x8015C2A0u);
    R(31) = R(4);
    R(30) = R(3);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8015C2D4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8015C2E4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}
/* 0x8015C300 fn_8015C300 (by use); calls __dt__15dStateMgrBase_cFv, __dl__FPv_802B9280 */
static void boot_5c300(GM_CTX) {
    I2_FN(0x8015C300u);
    R(31) = R(4);
    R(30) = R(3);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8015C338u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8015C348u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}
/* 0x8015C370 fn_8015C370: dScBoot_c::~dScBoot_c (its vtable 0x80328180, slot 16); calls
 * __dt__15dStateMgrBase_cFv, __dt__8dScene_cFv, _Z17FreeFromGameHeap1Pv [was in gm_pf_family.c] */
static void boot_dtor(GM_CTX) {
    I2_FN(0x8015C370u);
    R(31) = R(4);
    R(30) = R(3);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(3) = a_ + 0xB0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        R(0) = 0;
        gm_set_u32(D_8042A340, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x8015C3B8u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x74u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x8015C3D4u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8015C3E0u, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8015C3F0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}
/* 0x8015C410 fn_8015C410: dScBoot_c::onCreate (its vtable 0x80328180, slot 0); calls fn_800E4850,
 * fn_800E4830, AXSetAuxCReturnVolume_800E1F50, fn_800E1F60, initRandomSeed__8dGameComFv_800B2E70,
 * __nw__FUl_802B9210, fn_800DF680, __ct__7dInfo_cFv ... [was in gm_pf_family.c] */
static void boot_onCreate(GM_CTX) {
    I2_FN(0x8015C410u);
    gptr f = gm_frame_sp;
    R(0) = 255;
    R(31) = R(3);
    R(3) = f + 8;
    gm_set_u32(f + 8, R(0));
    BL(0x8015C434u, hle_fn_800E4850);
    R(3) = 1;
    BL(0x8015C43Cu, hle_fn_800E4830);
    R(3) = 30;
    BL(0x8015C444u, hle_AXSetAuxCReturnVolume);
    R(3) = 30;
    BL(0x8015C44Cu, hle_fn_800E1F60);
    BL(0x8015C450u, hle_initRandomSeed__8dGameComFv);
    R(3) = 20;
    BL(0x8015C458u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015C464u, hle_fn_800DF680);
    }
    R(3) = 2908;
    BL(0x8015C46Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015C478u, hle___ct__7dInfo_cFv);
    }
    BL(0x8015C47Cu, hle_setTitleReplayRandomTable__10dScStage_cFv);
    BL(0x8015C480u, hle_initGame__8dGameComFv);
    R(0) = 0;
    gm_set_u8(R(31) + 260, R(0));
    R(3) = 1;
    gm_set_u8(R(31) + 261, R(0));
    BL(0x8015C494u, hle_VIEnableDimming);
    R(3) = 1;
}
/* 0x8015C4B0 fn_8015C4B0: dScBoot_c::willBeDeleted (its vtable 0x80328180, slot 12) [was in
 * gm_pf_family.c] */
static void boot_willBeDeleted(GM_CTX) {
    R(3) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
}
/* 0x8015C4C0 fn_8015C4C0: dScBoot_c::onDelete (its vtable 0x80328180, slot 3); calls fn_8015F620,
 * GetInstance__Q26dReset8Manage_cFv, BootComplete__Q26dReset8Manage_cFv,
 * AXSetAuxCReturnVolume_800E1F50, fn_800E1F60, hle_fn_8008F610, hle_fn_800E5060 [was in gm_pf_family.c] */
static void boot_onDelete(GM_CTX) {
    I2_FN(0x8015C4C0u);
    R(4) = R(3);
    R(3) = D_8042A358;
    BL(0x8015C4D8u, hle_fn_8015F620);
    if (CMPS(R(3), 2) == 0) {
        BL(0x8015C4ECu, hle_GetInstance__Q26dReset8Manage_cFv);
        BL(0x8015C4F0u, hle_BootComplete__Q26dReset8Manage_cFv);
        R(0) = 0;
        gm_set_u8(DREMOCONMNG_C_DCONNECT_C_M_ISBOOT, R(0));
        R(3) = 30;
        BL(0x8015C500u, hle_AXSetAuxCReturnVolume);
        R(3) = 30;
        BL(0x8015C508u, hle_fn_800E1F60);
        R(3) = 704;
        BL(0x8015C510u, hle_fn_8008F610);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 741;
            BL(0x8015C528u, hle_fn_8008F610);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                BL(0x8015C540u, hle_fn_800E5060);
                R(3) = 1;
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8015C560 fn_8015C560: dScBoot_c::beforeExecute (its vtable 0x80328180, slot 7); calls
 * beforeExecute__8dScene_cFv, GetInstance__Q26dReset8Manage_cFv,
 * PermitSoftReset__Q26dReset8Manage_cFb [was in gm_pf_family.c] */
static void boot_beforeExecute(GM_CTX) {
    I2_FN(0x8015C560u);
    BL(0x8015C570u, hle_beforeExecute__8dScene_cFv);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015C584u, hle_GetInstance__Q26dReset8Manage_cFv);
        R(4) = 1;
        BL(0x8015C58Cu, hle_PermitSoftReset__Q26dReset8Manage_cFb);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8015C5A0 fn_8015C5A0: dScBoot_c::onExecute (its vtable 0x80328180, slot 6); calls fn_8015F620
 * [was in gm_pf_family.c] */
static void boot_onExecute(GM_CTX) {
    I2_FN(0x8015C5A0u);
    R(31) = R(3);
    R(3) = D_8042A358;
    R(4) = R(31);
    BL(0x8015C5C0u, hle_fn_8015F620);
    R(12) = gm_u32(R(31) + 176);
    R(3) = R(31) + 176;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015C5D4u);
    R(0) = gm_u8(R(31) + 259);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 116);
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BL_CTR(0x8015C5F4u);
    }
    R(3) = 1;
}
/* 0x8015C610 fn_8015C610 (by use) [was in gm_pf_family.c] */
static void boot_5c610(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015C620 fn_8015C620: dScBoot_c::onDraw (its vtable 0x80328180, slot 9) [was in gm_pf_family.c] */
static void boot_onDraw(GM_CTX) {
    R(3) = 1;
}
/* 0x8015C630 fn_8015C630: dScBoot_c::initializeState_ResetWait; calls fn_801637D0, fn_801644D0 [was
 * in gm_pf_family.c] */
static void boot_initializeState_ResetWait(GM_CTX) {
    I2_FN(0x8015C630u);
    LFS(1, F_0__DBF0);
    R(0) = 0;
    gm_set_u8(R(3) + 259, R(0));
    R(3) = gm_u32(R(3) + 240);
    R(31) = gm_u32(R(3) + 500);
    R(3) = gm_u32(R(31) + 0);
    BL(0x8015C65Cu, hle_fn_801637D0);
    R(3) = R(31);
    BL(0x8015C664u, hle_fn_801644D0);
}
/* 0x8015C680 fn_8015C680: dScBoot_c::executeState_ResetWait; calls
 * GetInstance__Q26dReset8Manage_cFv, GetInstance__Q24dHbm8Manage_cFv [was in gm_pf_family.c] */
static void boot_executeState_ResetWait(GM_CTX) {
    I2_FN(0x8015C680u);
    R(31) = R(3);
    BL(0x8015C698u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(0) = gm_u32(R(3) + 40);
    if (CMPS(R(0), 1) == 0) {
        BL(0x8015C6A8u, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(0) = gm_u32(R(3) + 472);
        R(4) = 0x80370000u;
        R(4) = D_80377448;
        R(0) = R(0) | 0x40u;
        gm_set_u32(R(3) + 472, R(0));
        R(3) = R(31) + 176;
        R(12) = gm_u32(R(31) + 176);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BL_CTR(0x8015C6D0u);
    }
}
/* 0x8015C6F0 fn_8015C6F0 (by use) [was in gm_pf_family.c] */
static void boot_5c6f0(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015C700 fn_8015C700: dScBoot_c::finalizeState_ResetWait */
static void boot_finalizeState_ResetWait(GM_CTX) {
}
/* 0x8015C710 fn_8015C710: dScBoot_c::initializeState_ResetFadeOut; calls
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeOut__8dFader_cFUs_800B0A90 */
static void boot_initializeState_ResetFadeOut(GM_CTX) {
    I2_FN(0x8015C710u);
    R(0) = 1;
    R(31) = 0;
    R(30) = R(3);
    gm_set_u8(R(3) + 259, R(0));
    R(3) = 0;
    gm_set_u8(D_8042873C, R(31));
    BL(0x8015C740u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015C748u, hle_startFadeOut__8dFader_cFUs);
    gm_set_u8(R(30) + 260, R(3));
    gm_set_u8(R(30) + 257, R(31));
}
/* 0x8015C770 fn_8015C770: dScBoot_c::executeState_ResetFadeOut; calls
 * GetInstance__Q26dReset8Manage_cFv, IsFaderBlank__Q26dReset8Manage_cCFv,
 * AllWarningEnd__17dWarningManager_cFb_8010E490, fn_8015CB20, HideSelectCursor,
 * startFadeOut__8dFader_cFUs_800B0A90 */
static void boot_executeState_ResetFadeOut(GM_CTX) {
    I2_FN(0x8015C770u);
    R(30) = R(3);
    R(0) = gm_u8(R(3) + 260);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 257);
        if (CMPS(R(0), 0) == 0) {
            BL(0x8015C7B4u, hle_GetInstance__Q26dReset8Manage_cFv);
            BL(0x8015C7B8u, hle_IsFaderBlank__Q26dReset8Manage_cCFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 257, R(0));
            }
        }
        R(0) = gm_u8(R(30) + 257);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SOMEWIPECLASS);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            BL_CTR(0x8015C7E8u);
            R(0) = cntlzw(R(3));
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(30) + 252);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(3) + 520);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
                        R(0) = gm_u32(R(3) + 2816);
                        if (CMPS(R(0), 1) >= 0) {
                            R(4) = 0;
                            BL(0x8015C824u, hle_AllWarningEnd__17dWarningManager_cFb);
                        }
                        R(0) = gm_u8(R(30) + 261);
                        if (CMPS(R(0), 0) == 0) {
                            R(12) = gm_u32(R(30) + 176);
                            R(4) = 0x80370000u;
                            R(3) = R(30) + 176;
                            R(12) = gm_u32(R(12) + 24);
                            R(4) = D_80377488;
                            ctx->ctr = R(12);
                            BL_CTR(0x8015C8B0u);
                        } else {
                            R(3) = R(30);
                            BL(0x8015C838u, hle_fn_8015CB20);
                            R(12) = gm_u32(R(30) + 116);
                            R(4) = 0x80370000u;
                            R(3) = R(30) + 116;
                            R(12) = gm_u32(R(12) + 24);
                            R(4) = D_80377948;
                            ctx->ctr = R(12);
                            BL_CTR(0x8015C854u);
                            R(31) = gm_u32(R(30) + 244);
                            R(4) = 0;
                            R(3) = gm_u32(SELECTCURSORPOINTER);
                            BL(0x8015C864u, hle_HideSelectCursor);
                            R(0) = 0;
                            gm_set_u8(R(31) + 661, R(0));
                            R(4) = 0x80370000u;
                            R(3) = R(30) + 176;
                            R(5) = gm_u32(R(30) + 252);
                            R(4) = D_80377408;
                            gm_set_u8(R(5) + 521, R(0));
                            R(12) = gm_u32(R(30) + 176);
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            BL_CTR(0x8015C890u);
                        }
                    }
                }
            }
        }
    } else {
        R(3) = 30;
        BL(0x8015C79Cu, hle_startFadeOut__8dFader_cFUs);
        gm_set_u8(R(30) + 260, R(3));
    }
}
/* 0x8015C8D0 fn_8015C8D0: dScBoot_c::finalizeState_ResetFadeOut; calls
 * GetInstance__Q26dReset8Manage_cFv, SetSoftResetFinish__Q26dReset8Manage_cFv,
 * AllWarningEnd__17dWarningManager_cFb_8010E490 */
static void boot_finalizeState_ResetFadeOut(GM_CTX) {
    I2_FN(0x8015C8D0u);
    R(30) = R(3);
    BL(0x8015C8ECu, hle_GetInstance__Q26dReset8Manage_cFv);
    BL(0x8015C8F0u, hle_SetSoftResetFinish__Q26dReset8Manage_cFv);
    R(12) = gm_u32(R(30) + 116);
    R(3) = R(30) + 116;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BL_CTR(0x8015C904u);
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = D_80377548;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BL_CTR(0x8015C91Cu);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(31) = 0;
        gm_set_u8(R(30) + 257, R(31));
        R(3) = R(30) + 116;
        R(12) = gm_u32(R(30) + 116);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BL_CTR(0x8015C984u);
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = D_80377548;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BL_CTR(0x8015C99Cu);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(30) + 252);
            R(4) = 0x80370000u;
            R(3) = R(30) + 116;
            gm_set_u8(R(5) + 521, R(31));
            R(4) = D_803776C8;
            R(12) = gm_u32(R(30) + 116);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015CA10u);
        } else {
            R(3) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
            R(4) = 0;
            BL(0x8015C9B8u, hle_AllWarningEnd__17dWarningManager_cFb);
            R(5) = gm_u32(R(30) + 252);
            R(0) = 1;
            R(4) = 0x80370000u;
            R(3) = R(30) + 116;
            gm_set_u8(R(5) + 521, R(0));
            R(4) = D_80377608;
            R(5) = gm_u32(R(30) + 240);
            gm_set_u8(R(5) + 521, R(31));
            R(12) = gm_u32(R(30) + 116);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015C9E8u);
        }
        R(0) = 0;
        gm_set_u32(R(30) + 264, R(0));
        gm_set_u32(R(30) + 268, R(0));
    } else {
        R(12) = gm_u32(R(30) + 116);
        R(3) = R(30) + 116;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BL_CTR(0x8015C940u);
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = D_80377688;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BL_CTR(0x8015C958u);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(31) = 0;
            gm_set_u8(R(30) + 257, R(31));
            R(3) = R(30) + 116;
            R(12) = gm_u32(R(30) + 116);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            BL_CTR(0x8015C984u);
            R(12) = gm_u32(R(3) + 0);
            R(4) = 0x80370000u;
            R(4) = D_80377548;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            BL_CTR(0x8015C99Cu);
            R(0) = -(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(30) + 252);
                R(4) = 0x80370000u;
                R(3) = R(30) + 116;
                gm_set_u8(R(5) + 521, R(31));
                R(4) = D_803776C8;
                R(12) = gm_u32(R(30) + 116);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BL_CTR(0x8015CA10u);
            } else {
                R(3) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
                R(4) = 0;
                BL(0x8015C9B8u, hle_AllWarningEnd__17dWarningManager_cFb);
                R(5) = gm_u32(R(30) + 252);
                R(0) = 1;
                R(4) = 0x80370000u;
                R(3) = R(30) + 116;
                gm_set_u8(R(5) + 521, R(0));
                R(4) = D_80377608;
                R(5) = gm_u32(R(30) + 240);
                gm_set_u8(R(5) + 521, R(31));
                R(12) = gm_u32(R(30) + 116);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BL_CTR(0x8015C9E8u);
            }
            R(0) = 0;
            gm_set_u32(R(30) + 264, R(0));
            gm_set_u32(R(30) + 268, R(0));
        }
    }
    R(0) = 0;
    gm_set_u8(R(30) + 260, R(0));
}
/* 0x8015CA40 fn_8015CA40 (by use) */
static void boot_5ca40(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015CA50 fn_8015CA50: dScBoot_c::initializeState_ResetFadeIn; calls
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb,
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeIn__8dFader_cFUs_800B0A20,
 * fn_801637D0, fn_801644D0 */
static void boot_initializeState_ResetFadeIn(GM_CTX) {
    I2_FN(0x8015CA50u);
    R(31) = R(3);
    BL(0x8015CA68u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 1;
    BL(0x8015CA70u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
    R(3) = 0;
    BL(0x8015CA78u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015CA80u, hle_startFadeIn__8dFader_cFUs);
    R(3) = gm_u32(R(31) + 240);
    LFS(1, F_0__DBF0);
    R(31) = gm_u32(R(3) + 500);
    R(3) = gm_u32(R(31) + 0);
    BL(0x8015CA94u, hle_fn_801637D0);
    R(3) = R(31);
    BL(0x8015CA9Cu, hle_fn_801644D0);
}
/* 0x8015CAB0 fn_8015CAB0: dScBoot_c::executeState_ResetFadeIn */
static void boot_executeState_ResetFadeIn(GM_CTX) {
    I2_FN(0x8015CAB0u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015CAD8u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 176);
        R(4) = 0x80370000u;
        R(3) = R(31) + 176;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377408;
        ctx->ctr = R(12);
        BL_CTR(0x8015CB04u);
    }
}
/* 0x8015CB20 fn_8015CB20: dScBoot_c::finalizeState_ResetFadeIn; calls
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb,
 * GetInstance__Q24dHbm8Manage_cFv */
static void boot_finalizeState_ResetFadeIn(GM_CTX) {
    I2_FN(0x8015CB20u);
    R(0) = 1;
    R(31) = R(3);
    gm_set_u8(D_8042873C, R(0));
    BL(0x8015CB40u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 0;
    BL(0x8015CB48u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
    BL(0x8015CB4Cu, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) & 0xFFFFFFBFu;
    gm_set_u32(R(3) + 472, R(0));
    R(3) = R(31) + 116;
    R(12) = gm_u32(R(31) + 116);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BL_CTR(0x8015CB6Cu);
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = D_80377988;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BL_CTR(0x8015CB84u);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377808;
        ctx->ctr = R(12);
        BL_CTR(0x8015CBECu);
    } else {
        R(12) = gm_u32(R(31) + 116);
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BL_CTR(0x8015CBA8u);
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = D_803779C8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BL_CTR(0x8015CBC0u);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377808;
            ctx->ctr = R(12);
            BL_CTR(0x8015CBECu);
        }
    }
    R(12) = gm_u32(R(31) + 116);
    R(3) = R(31) + 116;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BL_CTR(0x8015CC00u);
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = D_80377648;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BL_CTR(0x8015CC18u);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 264, R(0));
        gm_set_u32(R(31) + 268, R(0));
    } else {
        R(12) = gm_u32(R(31) + 116);
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BL_CTR(0x8015CC3Cu);
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = D_80377688;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BL_CTR(0x8015CC54u);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1200;
            R(0) = 60;
            gm_set_u32(R(31) + 264, R(3));
            gm_set_u32(R(31) + 268, R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 264, R(0));
            gm_set_u32(R(31) + 268, R(0));
        }
    }
    R(0) = 0;
    gm_set_u8(R(31) + 257, R(0));
    gm_set_u8(R(31) + 259, R(0));
}
/* 0x8015CCB0 fn_8015CCB0: dScBoot_c::initializeState_FadeOutWait [was in gm_pf_family.c] */
static void boot_initializeState_FadeOutWait(GM_CTX) {
}
/* 0x8015CCC0 fn_8015CCC0: dScBoot_c::executeState_FadeOutWait [was in gm_pf_family.c] */
static void boot_executeState_FadeOutWait(GM_CTX) {
    I2_FN(0x8015CCC0u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015CCE8u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377508;
        ctx->ctr = R(12);
        BL_CTR(0x8015CD14u);
    }
}
/* 0x8015CD30 fn_8015CD30: dScBoot_c::finalizeState_FadeOutWait [was in gm_pf_family.c] */
static void boot_finalizeState_FadeOutWait(GM_CTX) {
}
/* 0x8015CD40 fn_8015CD40: dScBoot_c::initializeState_WiiStrapKeyWait; calls fn_801637D0,
 * fn_801644D0 [was in gm_pf_family.c] */
static void boot_initializeState_WiiStrapKeyWait(GM_CTX) {
    I2_FN(0x8015CD40u);
    R(4) = 1200;
    LFS(1, F_0__DBF0);
    R(0) = 60;
    gm_set_u32(R(3) + 264, R(4));
    R(4) = gm_u32(R(3) + 240);
    gm_set_u32(R(3) + 268, R(0));
    R(31) = gm_u32(R(4) + 500);
    R(3) = gm_u32(R(31) + 0);
    BL(0x8015CD74u, hle_fn_801637D0);
    R(3) = R(31);
    BL(0x8015CD7Cu, hle_fn_801644D0);
}
/* 0x8015CD90 fn_8015CD90: dScBoot_c::executeState_WiiStrapKeyWait [was in gm_pf_family.c] */
static void boot_executeState_WiiStrapKeyWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 268);
    R(5) = gm_u32(R(3) + 264);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 268, R(0));
    R(0) = R(5) - 1;
    gm_set_u32(R(3) + 264, R(0));
    if (CR_BIT(ctx, 1)) return;
    R(3) = R(3) + 116; R(12) = gm_u32(R(3));
    R(4) = 0x80370000u;
    R(4) = D_80377548;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015CDD0 fn_8015CDD0: dScBoot_c::finalizeState_WiiStrapKeyWait [was in gm_pf_family.c] */
static void boot_finalizeState_WiiStrapKeyWait(GM_CTX) {
}
/* 0x8015CDE0 fn_8015CDE0: dScBoot_c::initializeState_WiiStrapDispEndWait [was in gm_pf_family.c] */
static void boot_initializeState_WiiStrapDispEndWait(GM_CTX) {
}
/* 0x8015CDF0 fn_8015CDF0: dScBoot_c::executeState_WiiStrapDispEndWait [was in gm_pf_family.c] */
static void boot_executeState_WiiStrapDispEndWait(GM_CTX) {
    I2_FN(0x8015CDF0u);
    R(31) = R(3);
    R(4) = gm_u32(R(3) + 264);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 264, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377588;
        ctx->ctr = R(12);
        BL_CTR(0x8015CE5Cu);
    } else {
        R(3) = gm_u32(MPAD_G_CURRENTCORE);
        R(4) = 32543;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        BL_CTR(0x8015CE2Cu);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377588;
            ctx->ctr = R(12);
            BL_CTR(0x8015CE5Cu);
        } else {
            R(0) = gm_u32(DINFO_C_MGAMEFLAG);
            R(0) = R(0) & 0x80000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 116);
                R(4) = 0x80370000u;
                R(3) = R(31) + 116;
                R(12) = gm_u32(R(12) + 24);
                R(4) = D_80377588;
                ctx->ctr = R(12);
                BL_CTR(0x8015CE5Cu);
            }
        }
    }
}
/* 0x8015CE70 fn_8015CE70: dScBoot_c::finalizeState_WiiStrapDispEndWait [was in gm_pf_family.c] */
static void boot_finalizeState_WiiStrapDispEndWait(GM_CTX) {
}
/* 0x8015CE80 fn_8015CE80: dScBoot_c::initializeState_WiiStrapFadeOut; calls
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeOut__8dFader_cFUs_800B0A90,
 * GetInstance__Q24dHbm8Manage_cFv, GetInstance__Q26dReset8Manage_cFv,
 * ActiveSaveWindow__Q26dReset8Manage_cFb [was in gm_pf_family.c] */
static void boot_initializeState_WiiStrapFadeOut(GM_CTX) {
    I2_FN(0x8015CE80u);
    R(3) = 0;
    R(0) = 0;
    gm_set_u8(D_8042873C, R(0));
    BL(0x8015CE9Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015CEA4u, hle_startFadeOut__8dFader_cFUs);
    BL(0x8015CEA8u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) | 0x40u;
    gm_set_u32(R(3) + 472, R(0));
    BL(0x8015CEB8u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 1;
    BL(0x8015CEC0u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
}
/* 0x8015CED0 fn_8015CED0: dScBoot_c::executeState_WiiStrapFadeOut [was in gm_pf_family.c] */
static void boot_executeState_WiiStrapFadeOut(GM_CTX) {
    I2_FN(0x8015CED0u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015CEF8u);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 252);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 520);
            if (CMPS(R(0), 0) != 0) {
                R(5) = gm_u32(R(31) + 240);
                R(0) = 0;
                R(4) = 0x80370000u;
                R(3) = R(31) + 116;
                gm_set_u8(R(5) + 521, R(0));
                R(4) = D_803775C8;
                R(12) = gm_u32(R(31) + 116);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BL_CTR(0x8015CF44u);
            }
        }
    }
}
/* 0x8015CF60 fn_8015CF60: dScBoot_c::finalizeState_WiiStrapFadeOut; calls
 * AllWarningEnd__17dWarningManager_cFb_8010E490 [was in gm_pf_family.c] */
static void boot_finalizeState_WiiStrapFadeOut(GM_CTX) {
    R(3) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
    R(4) = 0;
    hle_AllWarningEnd__17dWarningManager_cFb(ctx, base); return;
}
/* 0x8015CF70 fn_8015CF70: dScBoot_c::initializeState_ControllerInformationFadeIn; calls
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeIn__8dFader_cFUs_800B0A20 [was
 * in gm_pf_family.c] */
static void boot_initializeState_ControllerInformationFadeIn(GM_CTX) {
    I2_FN(0x8015CF70u);
    R(31) = R(3);
    R(3) = 0;
    BL(0x8015CF8Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015CF94u, hle_startFadeIn__8dFader_cFUs);
    R(3) = gm_u32(R(31) + 252);
    R(0) = 1;
    gm_set_u8(R(3) + 521, R(0));
}
/* 0x8015CFC0 fn_8015CFC0: dScBoot_c::executeState_ControllerInformationFadeIn [was in
 * gm_pf_family.c] */
static void boot_executeState_ControllerInformationFadeIn(GM_CTX) {
    I2_FN(0x8015CFC0u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015CFE8u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377608;
        ctx->ctr = R(12);
        BL_CTR(0x8015D014u);
    }
}
/* 0x8015D030 fn_8015D030: dScBoot_c::finalizeState_ControllerInformationFadeIn; calls
 * GetInstance__Q24dHbm8Manage_cFv, GetInstance__Q26dReset8Manage_cFv,
 * ActiveSaveWindow__Q26dReset8Manage_cFb, fn_8015D080 [was in gm_pf_family.c] */
static void boot_finalizeState_ControllerInformationFadeIn(GM_CTX) {
    I2_FN(0x8015D030u);
    R(0) = 1;
    gm_set_u8(D_8042873C, R(0));
    BL(0x8015D048u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) & 0xFFFFFFBFu;
    gm_set_u32(R(3) + 472, R(0));
    BL(0x8015D058u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 0;
    BL(0x8015D060u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
    BL(0x8015D064u, hle_fn_8015D080);
}
/* 0x8015D080 fn_8015D080 (by use) [was in gm_pf_family.c] */
static void boot_5d080(GM_CTX) {
    R(3) = gm_u32(DWARNINGMANAGER_C_M_WARNINGFORBID);
    if (CMPS(R(3), 0) <= 0) return;
    R(0) = R(3) - 1;
    gm_set_u32(DWARNINGMANAGER_C_M_WARNINGFORBID, R(0));
}
/* 0x8015D0A0 fn_8015D0A0: dScBoot_c::initializeState_ControllerInformationSoundWait; calls
 * GetInstance__Q24dHbm8Manage_cFv [was in gm_pf_family.c] */
static void boot_initializeState_ControllerInformationSoundWait(GM_CTX) {
    I2_FN(0x8015D0A0u);
    R(31) = R(3);
    BL(0x8015D0B8u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(5) = gm_u32(R(3) + 472);
    R(4) = 300;
    R(0) = 30;
    R(5) = R(5) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 472, R(5));
    gm_set_u32(R(31) + 264, R(4));
    gm_set_u32(R(31) + 268, R(0));
}
/* 0x8015D0F0 fn_8015D0F0: dScBoot_c::executeState_ControllerInformationSoundWait [was in
 * gm_pf_family.c] */
static void boot_executeState_ControllerInformationSoundWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 264);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 264, R(0));
    }
    R(4) = gm_u32(R(3) + 268);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 268, R(0));
    }
    R(0) = gm_u8(R(3) + 258);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 116; R(12) = gm_u32(R(3));
    R(4) = 0x80370000u;
    R(4) = D_80377648;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015D140 fn_8015D140: dScBoot_c::finalizeState_ControllerInformationSoundWait [was in
 * gm_pf_family.c] */
static void boot_finalizeState_ControllerInformationSoundWait(GM_CTX) {
}
/* 0x8015D150 fn_8015D150: dScBoot_c::initializeState_ControllerInformationKeyWait [was in
 * gm_pf_family.c] */
static void boot_initializeState_ControllerInformationKeyWait(GM_CTX) {
}
/* 0x8015D160 fn_8015D160: dScBoot_c::executeState_ControllerInformationKeyWait [was in
 * gm_pf_family.c] */
static void boot_executeState_ControllerInformationKeyWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 264);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 264, R(0));
    }
    R(4) = gm_u32(R(3) + 268);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 268, R(0));
    if (CR_BIT(ctx, 1)) return;
    R(5) = gm_u32(R(3) + 252);
    R(0) = 1;
    R(4) = 0x80370000u;
    gm_set_u32(R(5) + 524, R(0));
    R(4) = D_80377688;
    R(3) = R(3) + 116; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015D1B0 fn_8015D1B0: dScBoot_c::finalizeState_ControllerInformationKeyWait [was in
 * gm_pf_family.c] */
static void boot_finalizeState_ControllerInformationKeyWait(GM_CTX) {
}
/* 0x8015D1C0 fn_8015D1C0: dScBoot_c::initializeState_ControllerInformationDispEndWait [was in
 * gm_pf_family.c] */
static void boot_initializeState_ControllerInformationDispEndWait(GM_CTX) {
}
/* 0x8015D1D0 fn_8015D1D0: dScBoot_c::executeState_ControllerInformationDispEndWait [was in
 * gm_pf_family.c] */
static void boot_executeState_ControllerInformationDispEndWait(GM_CTX) {
    I2_FN(0x8015D1D0u);
    R(31) = R(3);
    R(4) = gm_u32(R(3) + 264);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 264, R(0));
    }
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(4) = 32543;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BL_CTR(0x8015D210u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 252);
        R(4) = 4;
        R(0) = 0;
        gm_set_u32(R(3) + 524, R(4));
        gm_set_u32(R(31) + 264, R(0));
    } else {
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x80000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 252);
            R(4) = 4;
            R(0) = 0;
            gm_set_u32(R(3) + 524, R(4));
            gm_set_u32(R(31) + 264, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 264);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_803776C8;
        ctx->ctr = R(12);
        BL_CTR(0x8015D260u);
    }
}
/* 0x8015D280 fn_8015D280: dScBoot_c::finalizeState_ControllerInformationDispEndWait [was in
 * gm_pf_family.c] */
static void boot_finalizeState_ControllerInformationDispEndWait(GM_CTX) {
}
/* 0x8015D290 fn_8015D290: dScBoot_c::initializeState_NandCommandEndWait [was in gm_pf_family.c] */
static void boot_initializeState_NandCommandEndWait(GM_CTX) {
}
/* 0x8015D2A0 fn_8015D2A0: dScBoot_c::executeState_NandCommandEndWait; calls
 * GetInstance__Q26dReset8Manage_cFv [was in gm_pf_family.c] */
static void boot_executeState_NandCommandEndWait(GM_CTX) {
    I2_FN(0x8015D2A0u);
    R(31) = R(3);
    R(4) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    R(0) = gm_u32(R(4) + 116);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8015D2C8u, hle_GetInstance__Q26dReset8Manage_cFv);
        R(0) = gm_u32(R(3) + 12);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(4) = 1;
        } else {
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 5) == 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) == 0) {
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377708;
            ctx->ctr = R(12);
            BL_CTR(0x8015D30Cu);
        }
    }
}
/* 0x8015D320 fn_8015D320: dScBoot_c::finalizeState_NandCommandEndWait [was in gm_pf_family.c] */
static void boot_finalizeState_NandCommandEndWait(GM_CTX) {
}
/* 0x8015D330 fn_8015D330: dScBoot_c::initializeState_ExistFileCheck; calls
 * GetInstance__Q24dHbm8Manage_cFv, GetInstance__Q26dReset8Manage_cFv,
 * ActiveSaveWindow__Q26dReset8Manage_cFb, cmdExistCheck__13dNandThread_cFv [was in gm_pf_family.c] */
static void boot_initializeState_ExistFileCheck(GM_CTX) {
    I2_FN(0x8015D330u);
    R(31) = R(3);
    BL(0x8015D348u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) | 0x40u;
    gm_set_u32(R(3) + 472, R(0));
    BL(0x8015D358u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 1;
    BL(0x8015D360u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
    R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    BL(0x8015D368u, hle_cmdExistCheck__13dNandThread_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 256, R(0));
}
/* 0x8015D390 fn_8015D390: dScBoot_c::finalizeState_ExistFileCheck [was in gm_pf_family.c] */
static void boot_finalizeState_ExistFileCheck(GM_CTX) {
}
/* 0x8015D3A0 fn_8015D3A0: dScBoot_c::executeState_ExistFileCheck; calls isNandBusy__10dSaveMng_cFv
 * [was in gm_pf_family.c] */
static void boot_executeState_ExistFileCheck(GM_CTX) {
    I2_FN(0x8015D3A0u);
    R(31) = 0x80370000u;
    R(31) = D_803772F0;
    R(30) = R(3);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    BL(0x8015D3C8u, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 124);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + 116);
                R(3) = R(30) + 116;
                R(4) = R(31) + 1112;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BL_CTR(0x8015D43Cu);
            } else {
                R(12) = gm_u32(R(30) + 116);
                R(3) = R(30) + 116;
                R(4) = R(31) + 1240;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BL_CTR(0x8015D420u);
            }
        } else {
            R(12) = gm_u32(R(30) + 116);
            R(3) = R(30) + 116;
            R(4) = R(31) + 1304;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015D3F8u);
        }
    }
}
/* 0x8015D460 fn_8015D460: dScBoot_c::initializeState_NandSpaceCheck; calls
 * cmdSpaceCheck__13dNandThread_cFv */
static void boot_initializeState_NandSpaceCheck(GM_CTX) {
    R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    hle_cmdSpaceCheck__13dNandThread_cFv(ctx, base); return;
}
/* 0x8015D470 fn_8015D470: dScBoot_c::finalizeState_NandSpaceCheck */
static void boot_finalizeState_NandSpaceCheck(GM_CTX) {
}
/* 0x8015D480 fn_8015D480: dScBoot_c::executeState_NandSpaceCheck; calls isNandBusy__10dSaveMng_cFv,
 * _Z19RetrieveFileFromArcPvPcS0_ */
static void boot_executeState_NandSpaceCheck(GM_CTX) {
    I2_FN(0x8015D480u);
    R(31) = R(3);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    BL(0x8015D49Cu, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(DVDCLASS);
            R(5) = 0x80330000u;
            R(4) = 0x80330000u;
            R(5) = D_80328160;
            R(3) = R(3) + 4;
            R(4) = D_80328170;
            BL(0x8015D4F0u, hle__Z19RetrieveFileFromArcPvPcS0_);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 116);
                R(4) = 0x80370000u;
                R(3) = R(31) + 116;
                R(12) = gm_u32(R(12) + 24);
                R(4) = D_80377788;
                ctx->ctr = R(12);
                BL_CTR(0x8015D514u);
            }
        } else {
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377808;
            ctx->ctr = R(12);
            BL_CTR(0x8015D4D0u);
        }
    }
}
/* 0x8015D530 fn_8015D530: dScBoot_c::initializeState_CreateFile; calls fn_800CE580,
 * getSaveGame__10dSaveMng_cFSc, fn_800CDED0, getTempGame__10dSaveMng_cFSc, calcCRC__10dSaveMng_cFv,
 * startNandSave__10dSaveMng_cFv */
static void boot_initializeState_CreateFile(GM_CTX) {
    I2_FN(0x8015D530u);
    R(31) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    R(3) = R(31) + 32;
    BL(0x8015D550u, hle_fn_800CE580);
    R(30) = 0;
    for (;;) {
        R(3) = R(31);
        R(4) = (int8_t)R(30);
        BL(0x8015D560u, hle_getSaveGame__10dSaveMng_cFSc);
        BL(0x8015D564u, hle_fn_800CDED0);
        R(3) = R(31);
        R(4) = (int8_t)R(30);
        BL(0x8015D570u, hle_getTempGame__10dSaveMng_cFSc);
        BL(0x8015D574u, hle_fn_800CDED0);
        R(30) = R(30) + 1;
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x8015D588u, hle_calcCRC__10dSaveMng_cFv);
    R(3) = R(31);
    BL(0x8015D590u, hle_startNandSave__10dSaveMng_cFv);
}
/* 0x8015D5B0 fn_8015D5B0: dScBoot_c::executeState_CreateFile; calls isNandBusy__10dSaveMng_cFv */
static void boot_executeState_CreateFile(GM_CTX) {
    I2_FN(0x8015D5B0u);
    R(31) = R(3);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    BL(0x8015D5CCu, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 256, R(0));
        }
        R(0) = 0;
        gm_set_u8(D_8042873C, R(0));
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(31) + 116);
        R(4) = D_80377848;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BL_CTR(0x8015D610u);
    }
}
/* 0x8015D630 fn_8015D630: dScBoot_c::finalizeState_CreateFile */
static void boot_finalizeState_CreateFile(GM_CTX) {
}
/* 0x8015D640 fn_8015D640: dScBoot_c::initializeState_Load; calls startNandLoad__10dSaveMng_cFv [was
 * in gm_pf_family.c] */
static void boot_initializeState_Load(GM_CTX) {
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    hle_startNandLoad__10dSaveMng_cFv(ctx, base); return;
}
/* 0x8015D650 fn_8015D650: dScBoot_c::executeState_Load; calls isNandBusy__10dSaveMng_cFv,
 * GetInstance__Q24dHbm8Manage_cFv, GetInstance__Q26dReset8Manage_cFv,
 * ActiveSaveWindow__Q26dReset8Manage_cFb [was in gm_pf_family.c] */
static void boot_executeState_Load(GM_CTX) {
    I2_FN(0x8015D650u);
    R(31) = R(3);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    BL(0x8015D66Cu, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) == 0) {
            BL(0x8015D6A8u, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(0) = R(0) & 0xFFFFFFBFu;
            gm_set_u32(R(3) + 472, R(0));
            BL(0x8015D6B8u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 0;
            BL(0x8015D6C0u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377948;
            ctx->ctr = R(12);
            BL_CTR(0x8015D6DCu);
        } else {
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377808;
            ctx->ctr = R(12);
            BL_CTR(0x8015D6A0u);
        }
    }
}
/* 0x8015D6F0 fn_8015D6F0: dScBoot_c::finalizeState_Load [was in gm_pf_family.c] */
static void boot_finalizeState_Load(GM_CTX) {
}
/* 0x8015D700 fn_8015D700: dScBoot_c::initializeState_ProcEnd [was in gm_pf_family.c] */
static void boot_initializeState_ProcEnd(GM_CTX) {
}
/* 0x8015D710 fn_8015D710: dScBoot_c::executeState_ProcEnd; calls
 * startTitle__17dScRestartCrsin_cFUcb */
static void boot_executeState_ProcEnd(GM_CTX) {
    R(3) = 0;
    R(4) = 0;
    hle_startTitle__17dScRestartCrsin_cFUcb(ctx, base); return;
}
/* 0x8015D720 fn_8015D720: dScBoot_c::finalizeState_ProcEnd */
static void boot_finalizeState_ProcEnd(GM_CTX) {
}
/* 0x8015D730 fn_8015D730: dScBoot_c::initializeState_NewSaveFileDisp */
static void boot_initializeState_NewSaveFileDisp(GM_CTX) {
    R(4) = gm_u32(R(3) + 244);
    R(5) = 0;
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 244);
    gm_set_u8(R(3) + 661, R(0));
}
/* 0x8015D750 fn_8015D750: dScBoot_c::executeState_NewSaveFileDisp */
static void boot_executeState_NewSaveFileDisp(GM_CTX) {
    R(4) = gm_u32(R(3) + 244);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = R(3) + 116; R(12) = gm_u32(R(3));
    R(4) = 0x80370000u;
    R(4) = D_803778C8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015D780 fn_8015D780: dScBoot_c::finalizeState_NewSaveFileDisp; calls
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb */
static void boot_finalizeState_NewSaveFileDisp(GM_CTX) {
    I2_FN(0x8015D780u);
    BL(0x8015D790u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 0;
    BL(0x8015D798u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
}
/* 0x8015D7B0 fn_8015D7B0: dScBoot_c::initializeState_ButtonInputWait */
static void boot_initializeState_ButtonInputWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 261, R(0));
}
/* 0x8015D7C0 fn_8015D7C0: dScBoot_c::executeState_ButtonInputWait; calls
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb */
static void boot_executeState_ButtonInputWait(GM_CTX) {
    I2_FN(0x8015D7C0u);
    R(4) = 2304;
    R(31) = R(3);
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BL_CTR(0x8015D7ECu);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015D804u, hle_GetInstance__Q26dReset8Manage_cFv);
        R(4) = 1;
        BL(0x8015D80Cu, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
        R(12) = gm_u32(R(31) + 116);
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80377908;
        ctx->ctr = R(12);
        BL_CTR(0x8015D828u);
    } else {
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x80000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x8015D804u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 1;
            BL(0x8015D80Cu, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377908;
            ctx->ctr = R(12);
            BL_CTR(0x8015D828u);
        }
    }
}
/* 0x8015D840 fn_8015D840: dScBoot_c::finalizeState_ButtonInputWait */
static void boot_finalizeState_ButtonInputWait(GM_CTX) {
}
/* 0x8015D850 fn_8015D850: dScBoot_c::initializeState_WindowExitWait */
static void boot_initializeState_WindowExitWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 244);
    R(0) = 1;
    gm_set_u8(R(3) + 662, R(0));
}
/* 0x8015D860 fn_8015D860: dScBoot_c::executeState_WindowExitWait; calls
 * GetInstance__Q24dHbm8Manage_cFv, GetInstance__Q26dReset8Manage_cFv,
 * ActiveSaveWindow__Q26dReset8Manage_cFb */
static void boot_executeState_WindowExitWait(GM_CTX) {
    I2_FN(0x8015D860u);
    R(31) = R(3);
    R(4) = gm_u32(R(3) + 244);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8015D888u, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFBFu;
        gm_set_u32(R(3) + 472, R(0));
        BL(0x8015D898u, hle_GetInstance__Q26dReset8Manage_cFv);
        R(4) = 0;
        BL(0x8015D8A0u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
        R(0) = 0;
        gm_set_u8(R(31) + 256, R(0));
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(31) + 116);
        R(4) = D_80377948;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BL_CTR(0x8015D8C4u);
    }
}
/* 0x8015D8E0 fn_8015D8E0: dScBoot_c::finalizeState_WindowExitWait */
static void boot_finalizeState_WindowExitWait(GM_CTX) {
}
/* 0x8015D8F0 fn_8015D8F0: dScBoot_c::initializeState_GoToErrorFadeOut; calls
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeOut__8dFader_cFUs_800B0A90,
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb */
static void boot_initializeState_GoToErrorFadeOut(GM_CTX) {
    I2_FN(0x8015D8F0u);
    R(3) = 0;
    R(0) = 0;
    gm_set_u8(D_8042873C, R(0));
    BL(0x8015D90Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015D914u, hle_startFadeOut__8dFader_cFUs);
    BL(0x8015D918u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 1;
    BL(0x8015D920u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
}
/* 0x8015D930 fn_8015D930: dScBoot_c::executeState_GoToErrorFadeOut */
static void boot_executeState_GoToErrorFadeOut(GM_CTX) {
    I2_FN(0x8015D930u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015D958u);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(31) + 240);
        R(0) = 0;
        R(4) = 0x80370000u;
        R(3) = R(31) + 116;
        gm_set_u8(R(5) + 521, R(0));
        R(4) = D_80377848;
        R(5) = gm_u32(R(31) + 252);
        gm_set_u8(R(5) + 521, R(0));
        R(12) = gm_u32(R(31) + 116);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BL_CTR(0x8015D994u);
    }
}
/* 0x8015D9B0 fn_8015D9B0: dScBoot_c::finalizeState_GoToErrorFadeOut */
static void boot_finalizeState_GoToErrorFadeOut(GM_CTX) {
}
/* 0x8015D9C0 fn_8015D9C0: dScBoot_c::initializeState_GoToErrorFadeIn; calls
 * setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0, startFadeIn__8dFader_cFUs_800B0A20 */
static void boot_initializeState_GoToErrorFadeIn(GM_CTX) {
    I2_FN(0x8015D9C0u);
    R(3) = 0;
    BL(0x8015D9D4u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x8015D9DCu, hle_startFadeIn__8dFader_cFUs);
}
/* 0x8015D9F0 fn_8015D9F0: dScBoot_c::executeState_GoToErrorFadeIn; calls
 * GetInstance__Q26dReset8Manage_cFv, ActiveSaveWindow__Q26dReset8Manage_cFb */
static void boot_executeState_GoToErrorFadeIn(GM_CTX) {
    I2_FN(0x8015D9F0u);
    R(31) = R(3);
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BL_CTR(0x8015DA18u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 256);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(D_8042873C, R(0));
            BL(0x8015DA68u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 0;
            BL(0x8015DA70u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(12) = gm_u32(R(31) + 116);
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80377988;
            ctx->ctr = R(12);
            BL_CTR(0x8015DA8Cu);
        } else {
            R(0) = 1;
            gm_set_u8(D_8042873C, R(0));
            R(4) = 0x80370000u;
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(31) + 116);
            R(4) = D_80377888;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015DA58u);
        }
    }
}
/* 0x8015DAA0 fn_8015DAA0: dScBoot_c::finalizeState_GoToErrorFadeIn; calls
 * GetInstance__Q24dHbm8Manage_cFv */
static void boot_finalizeState_GoToErrorFadeIn(GM_CTX) {
    I2_FN(0x8015DAA0u);
    BL(0x8015DAB0u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) & 0xFFFFFFBFu;
    gm_set_u32(R(3) + 472, R(0));
}
/* 0x8015DAD0 fn_8015DAD0: dScBoot_c::initializeState_ErrorWindowOnStageWait */
static void boot_initializeState_ErrorWindowOnStageWait(GM_CTX) {
    R(3) = gm_u32(DNANDTHREAD_C_M_INSTANCE);
    R(0) = 1;
    R(4) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
    R(3) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 2959, R(0));
    gm_set_u32(R(4) + 2896, R(3));
}
/* 0x8015DAF0 fn_8015DAF0: dScBoot_c::executeState_ErrorWindowOnStageWait; calls
 * GetInstance__Q24dHbm8Manage_cFv */
static void boot_executeState_ErrorWindowOnStageWait(GM_CTX) {
    I2_FN(0x8015DAF0u);
    R(30) = R(3);
    R(31) = gm_u32(DWARNINGMANAGER_C_M_INSTANCE);
    BL(0x8015DB10u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) & 0xFFFFFFBFu;
    gm_set_u32(R(3) + 472, R(0));
    R(0) = gm_u32(R(31) + 2896);
    if (CMPS(R(0), 6) != 0) {
        R(0) = gm_u8(DWARNINGMANAGER_C_M_CREATED);
        R(3) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(DWARNINGMANAGER_C_M_WARNINGCHECK);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            BL(0x8015DB90u, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(4) = 0x80370000u;
            R(4) = D_803779C8;
            R(0) = R(0) & 0xFFFFFFBFu;
            gm_set_u32(R(3) + 472, R(0));
            R(3) = R(30) + 116;
            R(12) = gm_u32(R(30) + 116);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015DBB8u);
        }
    } else {
        R(0) = gm_u8(R(31) + 2825);
        if (CMPS(R(0), 0) == 0) {
            BL(0x8015DB38u, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(4) = 0x80370000u;
            R(4) = D_803776C8;
            R(0) = R(0) & 0xFFFFFFBFu;
            gm_set_u32(R(3) + 472, R(0));
            R(3) = R(30) + 116;
            R(12) = gm_u32(R(30) + 116);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BL_CTR(0x8015DB60u);
        }
    }
}
/* 0x8015DBD0 fn_8015DBD0: dScBoot_c::finalizeState_ErrorWindowOnStageWait */
static void boot_finalizeState_ErrorWindowOnStageWait(GM_CTX) {
}
/* 0x8015DBE0 fn_8015DBE0: dScBoot_c::initializeState_ErrorInfinityDisp */
static void boot_initializeState_ErrorInfinityDisp(GM_CTX) {
}
/* 0x8015DBF0 fn_8015DBF0: dScBoot_c::executeState_ErrorInfinityDisp */
static void boot_executeState_ErrorInfinityDisp(GM_CTX) {
}
/* 0x8015DC00 fn_8015DC00: dScBoot_c::finalizeState_ErrorInfinityDisp */
static void boot_finalizeState_ErrorInfinityDisp(GM_CTX) {
}
/* 0x8015DC10 fn_8015DC10 (by use) */
static void boot_5dc10(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DC20 fn_8015DC20 (by use) */
static void boot_5dc20(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DC30 fn_8015DC30 (by use) */
static void boot_5dc30(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DC40 fn_8015DC40 (by use) [was in gm_pf_family.c] */
static void boot_5dc40(GM_CTX) {
    I2_FN(0x8015DC40u);
    R(31) = R(4);
    R(30) = R(3);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BL_CTR(0x8015DC70u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8015DCA0 fn_8015DCA0 (by use) [was in gm_pf_family.c] */
static void boot_5dca0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x8015DCB0 fn_8015DCB0 (by use) [was in gm_pf_family.c] */
static void boot_5dcb0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DCD0 fn_8015DCD0 (by use) [was in gm_pf_family.c] */
static void boot_5dcd0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DCF0 fn_8015DCF0 (by use) [was in gm_pf_family.c] */
static void boot_5dcf0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DD10 fn_8015DD10 (by use) */
static void boot_5dd10(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DD20 fn_8015DD20 (by use) */
static void boot_5dd20(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DD30 fn_8015DD30 (by use) */
static void boot_5dd30(GM_CTX) {
    R(3) = R(3) + 24; R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    GM_TAIL(ctx->ctr, 0); return;
}
/* 0x8015DDD0 fn_8015DDD0: the unit's static init: dScBoot_c's 24 state IDs (sFStateID_c, each with
 * its initialize / execute / finalize member pointers from 0x803282E0) and the global objects it
 * registers; calls hle_fn_8008F870, __register_global_object_802DC780,
 * setup__13FunctionChainFPPFPv_bUs, __ct__12dStateBase_cFPCc [was in gm_pf_family.c] */
static void boot_sinit(GM_CTX) {
    I2_FN(0x8015DDD0u);
    gptr f = gm_frame_sp;
    R(29) = 0x80370000u;
    R(28) = 0x80330000u;
    R(29) = D_803772F0;
    R(4) = D_80429400;
    R(28) = D_80328090;
    R(5) = 0;
    R(3) = R(29) + 16;
    BL(0x8015DE04u, hle_fn_8008F870);
    R(27) = 0x80090000u;
    R(3) = R(29) + 16;
    R(4) = FN_8008F810;
    R(5) = R(29) + 0;
    BL(0x8015DE18u, __register_global_object_802DC780);
    R(3) = R(29) + 104;
    R(4) = R(28) + 1456;
    R(5) = 0;
    BL(0x8015DE28u, hle_fn_8008F870);
    R(3) = R(29) + 104;
    R(4) = FN_8008F810;
    R(5) = R(29) + 88;
    BL(0x8015DE38u, __register_global_object_802DC780);
    R(3) = R(29) + 192;
    R(4) = R(28) + 1468;
    R(5) = 0;
    BL(0x8015DE48u, hle_fn_8008F870);
    R(3) = R(29) + 192;
    R(4) = FN_8008F810;
    R(5) = R(29) + 176;
    BL(0x8015DE58u, __register_global_object_802DC780);
    R(4) = R(28) + 0;
    R(3) = D_8042A348;
    R(5) = 3;
    BL(0x8015DE68u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(4) = R(28) + 80;
    R(3) = D_8042A358;
    R(5) = 32;
    BL(0x8015DE78u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(28) + 592;
    R(6) = R(28) + 604;
    R(5) = R(28) + 616;
    R(27) = gm_u32(R(28) + 592);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1480;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 280;
    R(10) = gm_u32(R(28) + 604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 616);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 836, R(27));
    gm_set_u32(f + 840, R(12));
    gm_set_u32(f + 844, R(11));
    gm_set_u32(f + 848, R(10));
    gm_set_u32(f + 852, R(9));
    gm_set_u32(f + 856, R(8));
    gm_set_u32(f + 860, R(7));
    gm_set_u32(f + 864, R(6));
    gm_set_u32(f + 868, R(0));
    BL(0x8015DED8u, hle___ct__12dStateBase_cFPCc);
    R(30) = 0x80330000u;
    R(3) = R(29) + 280;
    R(27) = gm_u32(f + 860);
    R(30) = D_803289E4;
    R(12) = gm_u32(f + 864);
    R(31) = 0x80160000u;
    R(11) = gm_u32(f + 868);
    R(4) = FN_8015F040;
    R(10) = gm_u32(f + 848);
    R(5) = R(29) + 264;
    R(9) = gm_u32(f + 852);
    R(8) = gm_u32(f + 856);
    R(7) = gm_u32(f + 836);
    R(6) = gm_u32(f + 840);
    R(0) = gm_u32(f + 844);
    gm_set_u32(R(29) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015DF40u, __register_global_object_802DC780);
    R(3) = R(28) + 628;
    R(6) = R(28) + 640;
    R(5) = R(28) + 652;
    R(27) = gm_u32(R(28) + 628);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 344;
    R(10) = gm_u32(R(28) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 652);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 800, R(27));
    gm_set_u32(f + 804, R(12));
    gm_set_u32(f + 808, R(11));
    gm_set_u32(f + 812, R(10));
    gm_set_u32(f + 816, R(9));
    gm_set_u32(f + 820, R(8));
    gm_set_u32(f + 824, R(7));
    gm_set_u32(f + 828, R(6));
    gm_set_u32(f + 832, R(0));
    BL(0x8015DFA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 344;
    R(27) = gm_u32(f + 824);
    R(12) = gm_u32(f + 828);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 832);
    R(5) = R(29) + 328;
    R(10) = gm_u32(f + 812);
    R(9) = gm_u32(f + 816);
    R(8) = gm_u32(f + 820);
    R(7) = gm_u32(f + 800);
    R(6) = gm_u32(f + 804);
    R(0) = gm_u32(f + 808);
    gm_set_u32(R(29) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015DFFCu, __register_global_object_802DC780);
    R(3) = R(28) + 664;
    R(6) = R(28) + 676;
    R(5) = R(28) + 688;
    R(27) = gm_u32(R(28) + 664);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 408;
    R(10) = gm_u32(R(28) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 688);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 764, R(27));
    gm_set_u32(f + 768, R(12));
    gm_set_u32(f + 772, R(11));
    gm_set_u32(f + 776, R(10));
    gm_set_u32(f + 780, R(9));
    gm_set_u32(f + 784, R(8));
    gm_set_u32(f + 788, R(7));
    gm_set_u32(f + 792, R(6));
    gm_set_u32(f + 796, R(0));
    BL(0x8015E05Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 408;
    R(27) = gm_u32(f + 788);
    R(12) = gm_u32(f + 792);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 796);
    R(5) = R(29) + 392;
    R(10) = gm_u32(f + 776);
    R(9) = gm_u32(f + 780);
    R(8) = gm_u32(f + 784);
    R(7) = gm_u32(f + 764);
    R(6) = gm_u32(f + 768);
    R(0) = gm_u32(f + 772);
    gm_set_u32(R(29) + 408, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E0B8u, __register_global_object_802DC780);
    R(3) = R(28) + 700;
    R(6) = R(28) + 712;
    R(5) = R(28) + 724;
    R(27) = gm_u32(R(28) + 700);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1576;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 472;
    R(10) = gm_u32(R(28) + 712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 724);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 728, R(27));
    gm_set_u32(f + 732, R(12));
    gm_set_u32(f + 736, R(11));
    gm_set_u32(f + 740, R(10));
    gm_set_u32(f + 744, R(9));
    gm_set_u32(f + 748, R(8));
    gm_set_u32(f + 752, R(7));
    gm_set_u32(f + 756, R(6));
    gm_set_u32(f + 760, R(0));
    BL(0x8015E118u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 472;
    R(27) = gm_u32(f + 752);
    R(12) = gm_u32(f + 756);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 760);
    R(5) = R(29) + 456;
    R(10) = gm_u32(f + 740);
    R(9) = gm_u32(f + 744);
    R(8) = gm_u32(f + 748);
    R(7) = gm_u32(f + 728);
    R(6) = gm_u32(f + 732);
    R(0) = gm_u32(f + 736);
    gm_set_u32(R(29) + 472, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E174u, __register_global_object_802DC780);
    R(3) = R(28) + 736;
    R(6) = R(28) + 748;
    R(5) = R(28) + 760;
    R(27) = gm_u32(R(28) + 736);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1608;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 536;
    R(10) = gm_u32(R(28) + 748);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 760);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 692, R(27));
    gm_set_u32(f + 696, R(12));
    gm_set_u32(f + 700, R(11));
    gm_set_u32(f + 704, R(10));
    gm_set_u32(f + 708, R(9));
    gm_set_u32(f + 712, R(8));
    gm_set_u32(f + 716, R(7));
    gm_set_u32(f + 720, R(6));
    gm_set_u32(f + 724, R(0));
    BL(0x8015E1D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 536;
    R(27) = gm_u32(f + 716);
    R(12) = gm_u32(f + 720);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 724);
    R(5) = R(29) + 520;
    R(10) = gm_u32(f + 704);
    R(9) = gm_u32(f + 708);
    R(8) = gm_u32(f + 712);
    R(7) = gm_u32(f + 692);
    R(6) = gm_u32(f + 696);
    R(0) = gm_u32(f + 700);
    gm_set_u32(R(29) + 536, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E230u, __register_global_object_802DC780);
    R(3) = R(28) + 772;
    R(6) = R(28) + 784;
    R(5) = R(28) + 796;
    R(27) = gm_u32(R(28) + 772);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 600;
    R(10) = gm_u32(R(28) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 796);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 656, R(27));
    gm_set_u32(f + 660, R(12));
    gm_set_u32(f + 664, R(11));
    gm_set_u32(f + 668, R(10));
    gm_set_u32(f + 672, R(9));
    gm_set_u32(f + 676, R(8));
    gm_set_u32(f + 680, R(7));
    gm_set_u32(f + 684, R(6));
    gm_set_u32(f + 688, R(0));
    BL(0x8015E290u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 600;
    R(27) = gm_u32(f + 680);
    R(12) = gm_u32(f + 684);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 688);
    R(5) = R(29) + 584;
    R(10) = gm_u32(f + 668);
    R(9) = gm_u32(f + 672);
    R(8) = gm_u32(f + 676);
    R(7) = gm_u32(f + 656);
    R(6) = gm_u32(f + 660);
    R(0) = gm_u32(f + 664);
    gm_set_u32(R(29) + 600, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E2ECu, __register_global_object_802DC780);
    R(3) = R(28) + 808;
    R(6) = R(28) + 820;
    R(5) = R(28) + 832;
    R(27) = gm_u32(R(28) + 808);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1684;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 664;
    R(10) = gm_u32(R(28) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 832);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 620, R(27));
    gm_set_u32(f + 624, R(12));
    gm_set_u32(f + 628, R(11));
    gm_set_u32(f + 632, R(10));
    gm_set_u32(f + 636, R(9));
    gm_set_u32(f + 640, R(8));
    gm_set_u32(f + 644, R(7));
    gm_set_u32(f + 648, R(6));
    gm_set_u32(f + 652, R(0));
    BL(0x8015E34Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 664;
    R(27) = gm_u32(f + 644);
    R(12) = gm_u32(f + 648);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 652);
    R(5) = R(29) + 648;
    R(10) = gm_u32(f + 632);
    R(9) = gm_u32(f + 636);
    R(8) = gm_u32(f + 640);
    R(7) = gm_u32(f + 620);
    R(6) = gm_u32(f + 624);
    R(0) = gm_u32(f + 628);
    gm_set_u32(R(29) + 664, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E3A8u, __register_global_object_802DC780);
    R(3) = R(28) + 844;
    R(6) = R(28) + 856;
    R(5) = R(28) + 868;
    R(27) = gm_u32(R(28) + 844);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1720;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 728;
    R(10) = gm_u32(R(28) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 868);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 584, R(27));
    gm_set_u32(f + 588, R(12));
    gm_set_u32(f + 592, R(11));
    gm_set_u32(f + 596, R(10));
    gm_set_u32(f + 600, R(9));
    gm_set_u32(f + 604, R(8));
    gm_set_u32(f + 608, R(7));
    gm_set_u32(f + 612, R(6));
    gm_set_u32(f + 616, R(0));
    BL(0x8015E408u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 728;
    R(27) = gm_u32(f + 608);
    R(12) = gm_u32(f + 612);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 616);
    R(5) = R(29) + 712;
    R(10) = gm_u32(f + 596);
    R(9) = gm_u32(f + 600);
    R(8) = gm_u32(f + 604);
    R(7) = gm_u32(f + 584);
    R(6) = gm_u32(f + 588);
    R(0) = gm_u32(f + 592);
    gm_set_u32(R(29) + 728, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E464u, __register_global_object_802DC780);
    R(3) = R(28) + 880;
    R(6) = R(28) + 892;
    R(5) = R(28) + 904;
    R(27) = gm_u32(R(28) + 880);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1768;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 792;
    R(10) = gm_u32(R(28) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 904);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 548, R(27));
    gm_set_u32(f + 552, R(12));
    gm_set_u32(f + 556, R(11));
    gm_set_u32(f + 560, R(10));
    gm_set_u32(f + 564, R(9));
    gm_set_u32(f + 568, R(8));
    gm_set_u32(f + 572, R(7));
    gm_set_u32(f + 576, R(6));
    gm_set_u32(f + 580, R(0));
    BL(0x8015E4C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 792;
    R(27) = gm_u32(f + 572);
    R(12) = gm_u32(f + 576);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 580);
    R(5) = R(29) + 776;
    R(10) = gm_u32(f + 560);
    R(9) = gm_u32(f + 564);
    R(8) = gm_u32(f + 568);
    R(7) = gm_u32(f + 548);
    R(6) = gm_u32(f + 552);
    R(0) = gm_u32(f + 556);
    gm_set_u32(R(29) + 792, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E520u, __register_global_object_802DC780);
    R(3) = R(28) + 916;
    R(6) = R(28) + 928;
    R(5) = R(28) + 940;
    R(27) = gm_u32(R(28) + 916);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1824;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 856;
    R(10) = gm_u32(R(28) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 940);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 512, R(27));
    gm_set_u32(f + 516, R(12));
    gm_set_u32(f + 520, R(11));
    gm_set_u32(f + 524, R(10));
    gm_set_u32(f + 528, R(9));
    gm_set_u32(f + 532, R(8));
    gm_set_u32(f + 536, R(7));
    gm_set_u32(f + 540, R(6));
    gm_set_u32(f + 544, R(0));
    BL(0x8015E580u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 856;
    R(27) = gm_u32(f + 536);
    R(12) = gm_u32(f + 540);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 544);
    R(5) = R(29) + 840;
    R(10) = gm_u32(f + 524);
    R(9) = gm_u32(f + 528);
    R(8) = gm_u32(f + 532);
    R(7) = gm_u32(f + 512);
    R(6) = gm_u32(f + 516);
    R(0) = gm_u32(f + 520);
    gm_set_u32(R(29) + 856, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E5DCu, __register_global_object_802DC780);
    R(3) = R(28) + 952;
    R(6) = R(28) + 964;
    R(5) = R(28) + 976;
    R(27) = gm_u32(R(28) + 952);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 920;
    R(10) = gm_u32(R(28) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 976);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 476, R(27));
    gm_set_u32(f + 480, R(12));
    gm_set_u32(f + 484, R(11));
    gm_set_u32(f + 488, R(10));
    gm_set_u32(f + 492, R(9));
    gm_set_u32(f + 496, R(8));
    gm_set_u32(f + 500, R(7));
    gm_set_u32(f + 504, R(6));
    gm_set_u32(f + 508, R(0));
    BL(0x8015E63Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 920;
    R(27) = gm_u32(f + 500);
    R(12) = gm_u32(f + 504);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 508);
    R(5) = R(29) + 904;
    R(10) = gm_u32(f + 488);
    R(9) = gm_u32(f + 492);
    R(8) = gm_u32(f + 496);
    R(7) = gm_u32(f + 476);
    R(6) = gm_u32(f + 480);
    R(0) = gm_u32(f + 484);
    gm_set_u32(R(29) + 920, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E698u, __register_global_object_802DC780);
    R(3) = R(28) + 988;
    R(6) = R(28) + 1000;
    R(5) = R(28) + 1012;
    R(27) = gm_u32(R(28) + 988);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1924;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 984;
    R(10) = gm_u32(R(28) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1012);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 440, R(27));
    gm_set_u32(f + 444, R(12));
    gm_set_u32(f + 448, R(11));
    gm_set_u32(f + 452, R(10));
    gm_set_u32(f + 456, R(9));
    gm_set_u32(f + 460, R(8));
    gm_set_u32(f + 464, R(7));
    gm_set_u32(f + 468, R(6));
    gm_set_u32(f + 472, R(0));
    BL(0x8015E6F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 984;
    R(27) = gm_u32(f + 464);
    R(12) = gm_u32(f + 468);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 472);
    R(5) = R(29) + 968;
    R(10) = gm_u32(f + 452);
    R(9) = gm_u32(f + 456);
    R(8) = gm_u32(f + 460);
    R(7) = gm_u32(f + 440);
    R(6) = gm_u32(f + 444);
    R(0) = gm_u32(f + 448);
    gm_set_u32(R(29) + 984, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E754u, __register_global_object_802DC780);
    R(3) = R(28) + 1024;
    R(6) = R(28) + 1036;
    R(5) = R(28) + 1048;
    R(27) = gm_u32(R(28) + 1024);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1964;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1048;
    R(10) = gm_u32(R(28) + 1036);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1048);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 404, R(27));
    gm_set_u32(f + 408, R(12));
    gm_set_u32(f + 412, R(11));
    gm_set_u32(f + 416, R(10));
    gm_set_u32(f + 420, R(9));
    gm_set_u32(f + 424, R(8));
    gm_set_u32(f + 428, R(7));
    gm_set_u32(f + 432, R(6));
    gm_set_u32(f + 436, R(0));
    BL(0x8015E7B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1048;
    R(27) = gm_u32(f + 428);
    R(12) = gm_u32(f + 432);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 436);
    R(5) = R(29) + 1032;
    R(10) = gm_u32(f + 416);
    R(9) = gm_u32(f + 420);
    R(8) = gm_u32(f + 424);
    R(7) = gm_u32(f + 404);
    R(6) = gm_u32(f + 408);
    R(0) = gm_u32(f + 412);
    gm_set_u32(R(29) + 1048, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E810u, __register_global_object_802DC780);
    R(3) = R(28) + 1060;
    R(6) = R(28) + 1072;
    R(5) = R(28) + 1084;
    R(27) = gm_u32(R(28) + 1060);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1112;
    R(10) = gm_u32(R(28) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1084);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 368, R(27));
    gm_set_u32(f + 372, R(12));
    gm_set_u32(f + 376, R(11));
    gm_set_u32(f + 380, R(10));
    gm_set_u32(f + 384, R(9));
    gm_set_u32(f + 388, R(8));
    gm_set_u32(f + 392, R(7));
    gm_set_u32(f + 396, R(6));
    gm_set_u32(f + 400, R(0));
    BL(0x8015E870u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1112;
    R(27) = gm_u32(f + 392);
    R(12) = gm_u32(f + 396);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 400);
    R(5) = R(29) + 1096;
    R(10) = gm_u32(f + 380);
    R(9) = gm_u32(f + 384);
    R(8) = gm_u32(f + 388);
    R(7) = gm_u32(f + 368);
    R(6) = gm_u32(f + 372);
    R(0) = gm_u32(f + 376);
    gm_set_u32(R(29) + 1112, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E8CCu, __register_global_object_802DC780);
    R(3) = R(28) + 1096;
    R(6) = R(28) + 1108;
    R(5) = R(28) + 1120;
    R(27) = gm_u32(R(28) + 1096);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2036;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1176;
    R(10) = gm_u32(R(28) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1120);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 332, R(27));
    gm_set_u32(f + 336, R(12));
    gm_set_u32(f + 340, R(11));
    gm_set_u32(f + 344, R(10));
    gm_set_u32(f + 348, R(9));
    gm_set_u32(f + 352, R(8));
    gm_set_u32(f + 356, R(7));
    gm_set_u32(f + 360, R(6));
    gm_set_u32(f + 364, R(0));
    BL(0x8015E92Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1176;
    R(27) = gm_u32(f + 356);
    R(12) = gm_u32(f + 360);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 364);
    R(5) = R(29) + 1160;
    R(10) = gm_u32(f + 344);
    R(9) = gm_u32(f + 348);
    R(8) = gm_u32(f + 352);
    R(7) = gm_u32(f + 332);
    R(6) = gm_u32(f + 336);
    R(0) = gm_u32(f + 340);
    gm_set_u32(R(29) + 1176, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015E988u, __register_global_object_802DC780);
    R(3) = R(28) + 1132;
    R(6) = R(28) + 1144;
    R(5) = R(28) + 1156;
    R(27) = gm_u32(R(28) + 1132);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2072;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1240;
    R(10) = gm_u32(R(28) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1156);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 296, R(27));
    gm_set_u32(f + 300, R(12));
    gm_set_u32(f + 304, R(11));
    gm_set_u32(f + 308, R(10));
    gm_set_u32(f + 312, R(9));
    gm_set_u32(f + 316, R(8));
    gm_set_u32(f + 320, R(7));
    gm_set_u32(f + 324, R(6));
    gm_set_u32(f + 328, R(0));
    BL(0x8015E9E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1240;
    R(27) = gm_u32(f + 320);
    R(12) = gm_u32(f + 324);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 328);
    R(5) = R(29) + 1224;
    R(10) = gm_u32(f + 308);
    R(9) = gm_u32(f + 312);
    R(8) = gm_u32(f + 316);
    R(7) = gm_u32(f + 296);
    R(6) = gm_u32(f + 300);
    R(0) = gm_u32(f + 304);
    gm_set_u32(R(29) + 1240, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EA44u, __register_global_object_802DC780);
    R(3) = R(28) + 1168;
    R(6) = R(28) + 1180;
    R(5) = R(28) + 1192;
    R(27) = gm_u32(R(28) + 1168);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1304;
    R(10) = gm_u32(R(28) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1192);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 260, R(27));
    gm_set_u32(f + 264, R(12));
    gm_set_u32(f + 268, R(11));
    gm_set_u32(f + 272, R(10));
    gm_set_u32(f + 276, R(9));
    gm_set_u32(f + 280, R(8));
    gm_set_u32(f + 284, R(7));
    gm_set_u32(f + 288, R(6));
    gm_set_u32(f + 292, R(0));
    BL(0x8015EAA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1304;
    R(27) = gm_u32(f + 284);
    R(12) = gm_u32(f + 288);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 292);
    R(5) = R(29) + 1288;
    R(10) = gm_u32(f + 272);
    R(9) = gm_u32(f + 276);
    R(8) = gm_u32(f + 280);
    R(7) = gm_u32(f + 260);
    R(6) = gm_u32(f + 264);
    R(0) = gm_u32(f + 268);
    gm_set_u32(R(29) + 1304, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EB00u, __register_global_object_802DC780);
    R(3) = R(28) + 1204;
    R(6) = R(28) + 1216;
    R(5) = R(28) + 1228;
    R(27) = gm_u32(R(28) + 1204);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1368;
    R(10) = gm_u32(R(28) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1228);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 224, R(27));
    gm_set_u32(f + 228, R(12));
    gm_set_u32(f + 232, R(11));
    gm_set_u32(f + 236, R(10));
    gm_set_u32(f + 240, R(9));
    gm_set_u32(f + 244, R(8));
    gm_set_u32(f + 248, R(7));
    gm_set_u32(f + 252, R(6));
    gm_set_u32(f + 256, R(0));
    BL(0x8015EB60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1368;
    R(27) = gm_u32(f + 248);
    R(12) = gm_u32(f + 252);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 256);
    R(5) = R(29) + 1352;
    R(10) = gm_u32(f + 236);
    R(9) = gm_u32(f + 240);
    R(8) = gm_u32(f + 244);
    R(7) = gm_u32(f + 224);
    R(6) = gm_u32(f + 228);
    R(0) = gm_u32(f + 232);
    gm_set_u32(R(29) + 1368, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EBBCu, __register_global_object_802DC780);
    R(3) = R(28) + 1240;
    R(6) = R(28) + 1252;
    R(5) = R(28) + 1264;
    R(27) = gm_u32(R(28) + 1240);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2168;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1432;
    R(10) = gm_u32(R(28) + 1252);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1264);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 188, R(27));
    gm_set_u32(f + 192, R(12));
    gm_set_u32(f + 196, R(11));
    gm_set_u32(f + 200, R(10));
    gm_set_u32(f + 204, R(9));
    gm_set_u32(f + 208, R(8));
    gm_set_u32(f + 212, R(7));
    gm_set_u32(f + 216, R(6));
    gm_set_u32(f + 220, R(0));
    BL(0x8015EC1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1432;
    R(27) = gm_u32(f + 212);
    R(12) = gm_u32(f + 216);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 220);
    R(5) = R(29) + 1416;
    R(10) = gm_u32(f + 200);
    R(9) = gm_u32(f + 204);
    R(8) = gm_u32(f + 208);
    R(7) = gm_u32(f + 188);
    R(6) = gm_u32(f + 192);
    R(0) = gm_u32(f + 196);
    gm_set_u32(R(29) + 1432, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EC78u, __register_global_object_802DC780);
    R(3) = R(28) + 1276;
    R(6) = R(28) + 1288;
    R(5) = R(28) + 1300;
    R(27) = gm_u32(R(28) + 1276);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2204;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1496;
    R(10) = gm_u32(R(28) + 1288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1300);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 152, R(27));
    gm_set_u32(f + 156, R(12));
    gm_set_u32(f + 160, R(11));
    gm_set_u32(f + 164, R(10));
    gm_set_u32(f + 168, R(9));
    gm_set_u32(f + 172, R(8));
    gm_set_u32(f + 176, R(7));
    gm_set_u32(f + 180, R(6));
    gm_set_u32(f + 184, R(0));
    BL(0x8015ECD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1496;
    R(27) = gm_u32(f + 176);
    R(12) = gm_u32(f + 180);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 184);
    R(5) = R(29) + 1480;
    R(10) = gm_u32(f + 164);
    R(9) = gm_u32(f + 168);
    R(8) = gm_u32(f + 172);
    R(7) = gm_u32(f + 152);
    R(6) = gm_u32(f + 156);
    R(0) = gm_u32(f + 160);
    gm_set_u32(R(29) + 1496, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015ED34u, __register_global_object_802DC780);
    R(3) = R(28) + 1312;
    R(6) = R(28) + 1324;
    R(5) = R(28) + 1336;
    R(27) = gm_u32(R(28) + 1312);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2240;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1560;
    R(10) = gm_u32(R(28) + 1324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1336);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 116, R(27));
    gm_set_u32(f + 120, R(12));
    gm_set_u32(f + 124, R(11));
    gm_set_u32(f + 128, R(10));
    gm_set_u32(f + 132, R(9));
    gm_set_u32(f + 136, R(8));
    gm_set_u32(f + 140, R(7));
    gm_set_u32(f + 144, R(6));
    gm_set_u32(f + 148, R(0));
    BL(0x8015ED94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1560;
    R(27) = gm_u32(f + 140);
    R(12) = gm_u32(f + 144);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 148);
    R(5) = R(29) + 1544;
    R(10) = gm_u32(f + 128);
    R(9) = gm_u32(f + 132);
    R(8) = gm_u32(f + 136);
    R(7) = gm_u32(f + 116);
    R(6) = gm_u32(f + 120);
    R(0) = gm_u32(f + 124);
    gm_set_u32(R(29) + 1560, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EDF0u, __register_global_object_802DC780);
    R(3) = R(28) + 1348;
    R(6) = R(28) + 1360;
    R(5) = R(28) + 1372;
    R(27) = gm_u32(R(28) + 1348);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2276;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1624;
    R(10) = gm_u32(R(28) + 1360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1372);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 80, R(27));
    gm_set_u32(f + 84, R(12));
    gm_set_u32(f + 88, R(11));
    gm_set_u32(f + 92, R(10));
    gm_set_u32(f + 96, R(9));
    gm_set_u32(f + 100, R(8));
    gm_set_u32(f + 104, R(7));
    gm_set_u32(f + 108, R(6));
    gm_set_u32(f + 112, R(0));
    BL(0x8015EE50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1624;
    R(27) = gm_u32(f + 104);
    R(12) = gm_u32(f + 108);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 112);
    R(5) = R(29) + 1608;
    R(10) = gm_u32(f + 92);
    R(9) = gm_u32(f + 96);
    R(8) = gm_u32(f + 100);
    R(7) = gm_u32(f + 80);
    R(6) = gm_u32(f + 84);
    R(0) = gm_u32(f + 88);
    gm_set_u32(R(29) + 1624, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EEACu, __register_global_object_802DC780);
    R(3) = R(28) + 1384;
    R(6) = R(28) + 1396;
    R(5) = R(28) + 1408;
    R(27) = gm_u32(R(28) + 1384);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1688;
    R(10) = gm_u32(R(28) + 1396);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1408);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 44, R(27));
    gm_set_u32(f + 48, R(12));
    gm_set_u32(f + 52, R(11));
    gm_set_u32(f + 56, R(10));
    gm_set_u32(f + 60, R(9));
    gm_set_u32(f + 64, R(8));
    gm_set_u32(f + 68, R(7));
    gm_set_u32(f + 72, R(6));
    gm_set_u32(f + 76, R(0));
    BL(0x8015EF0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1688;
    R(27) = gm_u32(f + 68);
    R(12) = gm_u32(f + 72);
    R(4) = FN_8015F040;
    R(11) = gm_u32(f + 76);
    R(5) = R(29) + 1672;
    R(10) = gm_u32(f + 56);
    R(9) = gm_u32(f + 60);
    R(8) = gm_u32(f + 64);
    R(7) = gm_u32(f + 44);
    R(6) = gm_u32(f + 48);
    R(0) = gm_u32(f + 52);
    gm_set_u32(R(29) + 1688, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015EF68u, __register_global_object_802DC780);
    R(3) = R(28) + 1420;
    R(6) = R(28) + 1432;
    R(5) = R(28) + 1444;
    R(27) = gm_u32(R(28) + 1420);
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2348;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1752;
    R(10) = gm_u32(R(28) + 1432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1444);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 8, R(27));
    gm_set_u32(f + 12, R(12));
    gm_set_u32(f + 16, R(11));
    gm_set_u32(f + 20, R(10));
    gm_set_u32(f + 24, R(9));
    gm_set_u32(f + 28, R(8));
    gm_set_u32(f + 32, R(7));
    gm_set_u32(f + 36, R(6));
    gm_set_u32(f + 40, R(0));
    BL(0x8015EFC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1752;
    R(28) = gm_u32(f + 32);
    R(12) = gm_u32(f + 36);
    R(7) = R(27);
    R(11) = gm_u32(f + 40);
    R(4) = FN_8015F040;
    R(10) = gm_u32(f + 20);
    R(5) = R(29) + 1736;
    R(9) = gm_u32(f + 24);
    R(8) = gm_u32(f + 28);
    R(6) = gm_u32(f + 12);
    R(0) = gm_u32(f + 16);
    gm_set_u32(R(29) + 1752, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8015F024u, __register_global_object_802DC780);
    R(11) = f + 896;
}

/* ================================================================== the hle entries */
#define A(i) GM_ARG(i)
static void db_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=dolboot) */
GM_HLE_INT (fn_800F1920, 0, 0) { anm_f1920(GM_PASS); }
GM_HLE_INT (fn_800F1940, A(0), 16) { anm_f1940(GM_PASS); }
GM_HLE_INT (fn_800F1980, 0, 0) { anm_f1980(GM_PASS); }
GM_HLE_INT (fn_800F1A00, 0, 0) { anm_f1a00(GM_PASS); }
GM_HLE_INT (fn_800F1AA0, 0, 0) { anm_f1aa0(GM_PASS); }
GM_HLE_VOID(fn_800F1AB0, A(0), 16) { anm_f1ab0(GM_PASS); }
GM_HLE_INT (fn_800F1B60, 0, 0) { anm_f1b60(GM_PASS); }
GM_HLE_INT (fn_800F1B70, 0, 0) { anm_f1b70(GM_PASS); }
GM_HLE_INT (fn_800F1B80, 0, 0) { anm_f1b80(GM_PASS); }
GM_HLE_INT (fn_800F1B90, 0, 0) { anm_f1b90(GM_PASS); }
GM_HLE_INT (fn_800F1BD0, 0, 0) { anm_f1bd0(GM_PASS); }
GM_HLE_INT (fn_800F1BE0, 0, 0) { anm_f1be0(GM_PASS); }
GM_HLE_INT (fn_800F1BF0, A(0), 148) { anm_f1bf0(GM_PASS); }
GM_HLE_INT (fn_800F1C60, 0, 0) { anm_f1c60(GM_PASS); }
GM_HLE_VOID(fn_800F1D10, 0, 0) { anm_f1d10(GM_PASS); }
GM_HLE_INT (fn_800F1E10, 0, 0) { anm_f1e10(GM_PASS); }
GM_HLE_VOID(fn_800F1E30, 0, 0) { anm_f1e30(GM_PASS); }
GM_HLE_INT (fn_800F1E90, 0, 0) { anm_f1e90(GM_PASS); }
GM_HLE_VOID(fn_800F1F80, A(0), 148) { anm_f1f80(GM_PASS); }
GM_HLE_VOID(fn_800F20B0, A(0), 80) { anm_f20b0(GM_PASS); }
GM_HLE_VOID(fn_800F21A0, A(0), 80) { anm_f21a0(GM_PASS); }
GM_HLE_INT (fn_800F22B0, 0, 0) { anm_f22b0(GM_PASS); }
GM_HLE_INT (fn_800F22F0, 0, 0) { anm_f22f0(GM_PASS); }
GM_HLE_VOID(fn_800F2300, D_8042A118, 4) { anm_sinit(GM_PASS); }
GM_HLE_INT (fn_800F2370, 0, 0) { wmu_f2370(GM_PASS); }
GM_HLE_INT (fn_800F2390, 0, 0) { wmu_f2390(GM_PASS); }
GM_HLE_VOID(fn_800F2470, 0, 0) { wmu_f2470(GM_PASS); }
GM_HLE_INT (fn_800F24B0, A(0), 12) { wmu_vf20(GM_PASS); }
GM_HLE_VOID(fn_800F2530, 0, 0) { wmu_vf18(GM_PASS); }
GM_HLE_VOID(fn_800F2610, 0, 0) { wmu_vf1C(GM_PASS); }
GM_HLE_INT (fn_800F2620, 0, 0) { wmu_vf08(GM_PASS); }
GM_HLE_VOID(fn_800F2680, D_8042A120, 4) { wmu_sinit(GM_PASS); }
GM_HLE_INT (fn_800F26F0, 0, 0) { wmu_f26f0(GM_PASS); }
GM_HLE_INT (fn_800F2A10, 0, 0) { wma_setSoftLight_Map(GM_PASS); }
GM_HLE_INT (fn_800F2A50, 0, 0) { wma_GetActorType(GM_PASS); }
GM_HLE_VOID(fn_800F2A60, D_8042A128, 4) { wma_sinit(GM_PASS); }
GM_HLE_VOID(createInstance__13dRomFontMgr_cFPQ23EGG4Heap, D_8042A288, 4) { rfm_createInstance(GM_PASS); }
GM_HLE_VOID(fn_80106E60, A(0), 36, D_8042A290, 4) { rfm_06e60(GM_PASS); }
GM_HLE_INT (fn_80106EE0, A(0), 104) { rfm_06ee0(GM_PASS); }
GM_HLE_INT (fn_80106F80, A(0), 104) { rfm_06f80(GM_PASS); }
GM_HLE_INT (fn_80106FA0, A(0), 28) { rfm_vf08(GM_PASS); }
GM_HLE_VOID(fn_80106FC0, 0, 0) { rfm_vf0C(GM_PASS); }
GM_HLE_VOID(fn_80107020, 0, 0) { rfm_vf10(GM_PASS); }
GM_HLE_VOID(fn_80107050, A(0), 96) { rfm_vf14(GM_PASS); }
GM_HLE_VOID(fn_80107170, A(0), 20) { rfm_vf24(GM_PASS); }
GM_HLE_VOID(fn_801072B0, 0, 0) { rfm_vf20(GM_PASS); }
GM_HLE_VOID(fn_801072C0, 0, 0) { rfm_vf1C(GM_PASS); }
GM_HLE_VOID(fn_801072D0, A(0), 20) { rfm_vf18(GM_PASS); }
GM_HLE_VOID(fn_801072E0, D_8042A29C, 4, D_8042A2A0, 4) { rfm_072e0(GM_PASS); }
GM_HLE_INT (fn_801072F0, D_8042A29C, 4) { rfm_072f0(GM_PASS); }
GM_HLE_INT (fn_80107340, 0, 0) { rfm_07340(GM_PASS); }
GM_HLE_INT (fn_80107360, A(0), 440) { rfm_07360(GM_PASS); }
GM_HLE_VOID(createInstance__9dDvdErr_cFPQ23EGG4Heap, DDVDERR_C_M_PINSTANCE, 4) { dvderr_createInstance(GM_PASS); }
GM_HLE_VOID(fn_80107410, A(0), 448) { dvderr_07410(GM_PASS); }
GM_HLE_VOID(draw__9dDvdErr_cFv, 0, 0) { dvderr_draw(GM_PASS); }
GM_HLE_INT (execute__9dDvdErr_cFv, A(0), 448) { dvderr_execute(GM_PASS); }
GM_HLE_INT (isErrorOccured__9dDvdErr_cFv, 0, 0) { dvderr_isErrorOccured(GM_PASS); }
GM_HLE_INT (fn_80107860, 0, 0) { dvderr_07860(GM_PASS); }
GM_HLE_INT (fn_80107890, A(0), 24) { dvderr_07890(GM_PASS); }
GM_HLE_VOID(fn_80107920, 0, 0) { dvderr_07920(GM_PASS); }
GM_HLE_INT (fn_801079B0, 0, 0) { dvderr_079b0(GM_PASS); }
GM_HLE_VOID(fn_801079E0, 0, 0) { dvderr_079e0(GM_PASS); }
GM_HLE_INT (fn_80107AB0, 0, 0) { dvderr_07ab0(GM_PASS); }
GM_HLE_VOID(fn_80107AD0, A(0), 180) { dvderr_07ad0(GM_PASS); }
GM_HLE_VOID(fn_80107C70, A(0), 20) { dvderr_07c70(GM_PASS); }
GM_HLE_INT (fn_80107C90, A(0), 20) { dvderr_07c90(GM_PASS); }
GM_HLE_VOID(CreateInstance__Q26dReset8Manage_cFPQ23EGG4Heap, D_8042A2AC, 4) { reset_CreateInstance(GM_PASS); }
GM_HLE_INT (GetInstance__Q26dReset8Manage_cFv, 0, 0) { reset_GetInstance(GM_PASS); }
GM_HLE_INT (fn_80107F20, A(0), 64) { reset_07f20(GM_PASS); }
GM_HLE_VOID(fn_80107FC0, A(0), 8) { reset_07fc0(GM_PASS); }
GM_HLE_VOID(fn_80108070, A(0), 52) { reset_08070(GM_PASS); }
GM_HLE_INT (Calculate__Q26dReset8Manage_cFv, 0, 0) { reset_Calculate(GM_PASS); }
GM_HLE_INT (Draw__Q26dReset8Manage_cFv, 0, 0) { reset_Draw(GM_PASS); }
GM_HLE_VOID(BootComplete__Q26dReset8Manage_cFv, A(0), 64) { reset_BootComplete(GM_PASS); }
GM_HLE_VOID(ActiveSaveWindow__Q26dReset8Manage_cFb, A(0), 64) { reset_ActiveSaveWindow(GM_PASS); }
GM_HLE_VOID(PermitSoftReset__Q26dReset8Manage_cFb, A(0), 48) { reset_PermitSoftReset(GM_PASS); }
GM_HLE_INT (fn_80108180, 0, 0) { reset_08180(GM_PASS); }
GM_HLE_INT (SetSoftResetFinish__Q26dReset8Manage_cFv, A(0), 44) { reset_SetSoftResetFinish(GM_PASS); }
GM_HLE_VOID(SetSoftResetScene__Q26dReset8Manage_cFv, A(0), 44) { reset_SetSoftResetScene(GM_PASS); }
GM_HLE_VOID(PostDeleteScene__Q26dReset8Manage_cFv, A(0), 48) { reset_PostDeleteScene(GM_PASS); }
GM_HLE_INT (IsFaderBlank__Q26dReset8Manage_cCFv, 0, 0) { reset_IsFaderBlank(GM_PASS); }
GM_HLE_INT (getStatus__Q23EGG10ColorFaderCFv, 0, 0) { reset_getStatus(GM_PASS); }
GM_HLE_VOID(fn_80108380, A(0), 28) { reset_08380(GM_PASS); }
GM_HLE_VOID(fn_80108390, A(0), 28) { reset_08390(GM_PASS); }
GM_HLE_VOID(fn_801083A0, A(0), 36) { reset_083a0(GM_PASS); }
GM_HLE_VOID(fn_801083B0, A(0), 40) { reset_083b0(GM_PASS); }
GM_HLE_VOID(fn_801083C0, A(0), 32) { reset_083c0(GM_PASS); }
GM_HLE_VOID(fn_801083D0, 0, 0) { reset_083d0(GM_PASS); }
GM_HLE_INT (fn_80108420, 0, 0) { reset_08420(GM_PASS); }
GM_HLE_VOID(fn_80108470, 0, 0) { reset_08470(GM_PASS); }
GM_HLE_VOID(fn_801084D0, 0, 0) { reset_084d0(GM_PASS); }
GM_HLE_VOID(fn_801084E0, A(0), 32) { reset_084e0(GM_PASS); }
GM_HLE_VOID(fn_80108660, A(0), 16) { reset_08660(GM_PASS); }
GM_HLE_VOID(fn_80108670, A(0), 24) { reset_08670(GM_PASS); }
GM_HLE_VOID(fn_801086B0, A(0), 48) { reset_086b0(GM_PASS); }
GM_HLE_VOID(fn_801086F0, A(0), 24) { reset_ptmf00(GM_PASS); }
GM_HLE_INT (fn_80108730, 0, 0) { reset_ptmf06(GM_PASS); }
GM_HLE_VOID(fn_80108770, A(0), 48) { reset_ptmf01(GM_PASS); }
GM_HLE_VOID(fn_801087E0, DWARNINGMANAGER_C_M_WARNINGCHECK, 4) { reset_087e0(GM_PASS); }
GM_HLE_VOID(fn_801087F0, 0, 0) { reset_ptmf07(GM_PASS); }
GM_HLE_INT (fn_80108860, 0, 0) { reset_ptmf02(GM_PASS); }
GM_HLE_INT (fn_80108870, A(0), 40) { reset_ptmf08(GM_PASS); }
GM_HLE_INT (fn_80108A00, 0, 0) { reset_ptmf03(GM_PASS); }
GM_HLE_VOID(fn_80108A10, A(0), 64) { reset_ptmf09(GM_PASS); }
GM_HLE_VOID(fn_80108AA0, 0, 0) { reset_ptmf04(GM_PASS); }
GM_HLE_VOID(fn_80108AE0, 0, 0) { reset_ptmf10(GM_PASS); }
GM_HLE_VOID(fn_80108AF0, 0, 0) { reset_ptmf05(GM_PASS); }
GM_HLE_VOID(fn_80108B30, 0, 0) { reset_ptmf11(GM_PASS); }
GM_HLE_INT (fn_80108BE0, 0, 0) { reset_08be0(GM_PASS); }
GM_HLE_INT (fn_80108BF0, 0, 0) { reset_08bf0(GM_PASS); }
GM_HLE_VOID(fn_80108C00, 0, 0) { reset_08c00(GM_PASS); }
GM_HLE_VOID(fn_80108C30, 0, 0) { reset_08c30(GM_PASS); }
GM_HLE_VOID(fn_80108C60, 0, 0) { reset_08c60(GM_PASS); }
GM_HLE_INT (fn_80108CF0, 0, 0) { reset_08cf0(GM_PASS); }
GM_HLE_VOID(fn_80108D00, 0, 0) { reset_08d00(GM_PASS); }
GM_HLE_VOID(fn_80108D60, 0, 0) { reset_08d60(GM_PASS); }
GM_HLE_VOID(fn_80108D70, A(0), 48) { reset_08d70(GM_PASS); }
GM_HLE_INT (fn_80108D80, A(0), 48) { reset_08d80(GM_PASS); }
GM_HLE_INT (fn_80108E80, A(0), 48) { reset_08e80(GM_PASS); }
GM_HLE_INT (fn_80108EA0, 0, 0) { reset_08ea0(GM_PASS); }
GM_HLE_INT (fn_80108EF0, 0, 0) { reset_08ef0(GM_PASS); }
GM_HLE_VOID(fn_80108F00, D_8042A2A8, 4) { reset_sinit(GM_PASS); }
GM_HLE_INT (fn_80108F10, 0, 0) { hbm_08f10(GM_PASS); }
GM_HLE_INT (fn_80108F30, 0, 0) { hbm_08f30(GM_PASS); }
GM_HLE_INT (fn_80108F40, A(0), 28) { hbm_08f40(GM_PASS); }
GM_HLE_INT (fn_80108F70, D_CC008000, 4) { hbm_08f70(GM_PASS); }
GM_HLE_VOID(fn_80109260, D_8042A2B0, 4) { hbm_09260(GM_PASS); }
GM_HLE_VOID(fn_801092A0, D_8042A2B0, 4) { hbm_092a0(GM_PASS); }
GM_HLE_INT (fn_801092E0, 0, 0) { hbm_092e0(GM_PASS); }
GM_HLE_VOID(CreateInstance__Q24dHbm8Manage_cFPQ23EGG4Heap, D_8042A2B4, 4) { hbm_CreateInstance(GM_PASS); }
GM_HLE_INT (GetInstance__Q24dHbm8Manage_cFv, 0, 0) { hbm_GetInstance(GM_PASS); }
GM_HLE_INT (fn_80109350, A(0), 500) { hbm_09350(GM_PASS); }
GM_HLE_INT (Load__Q24dHbm8Manage_cFv, A(0), 468) { hbm_Load(GM_PASS); }
GM_HLE_VOID(Calculate__Q24dHbm8Manage_cFv, A(0), 468) { hbm_Calculate(GM_PASS); }
GM_HLE_VOID(DrawMenu__Q24dHbm8Manage_cFv, 0, 0) { hbm_DrawMenu(GM_PASS); }
GM_HLE_VOID(fn_80109780, 0, 0) { hbm_09780(GM_PASS); }
GM_HLE_VOID(DrawIcon__Q24dHbm8Manage_cFv, 0, 0) { hbm_DrawIcon(GM_PASS); }
GM_HLE_INT (fn_80109950, A(0), 496) { hbm_09950(GM_PASS); }
GM_HLE_INT (fn_80109A40, 0, 0) { hbm_09a40(GM_PASS); }
GM_HLE_VOID(fn_80109A50, A(0), 192) { hbm_09a50(GM_PASS); }
GM_HLE_VOID(fn_80109AD0, A(0), 144) { hbm_09ad0(GM_PASS); }
GM_HLE_VOID(fn_80109AE0, A(0), 148) { hbm_09ae0(GM_PASS); }
GM_HLE_VOID(fn_80109AF0, A(0), 152) { hbm_09af0(GM_PASS); }
GM_HLE_VOID(fn_80109B00, A(0), 156) { hbm_09b00(GM_PASS); }
GM_HLE_VOID(fn_80109B10, A(0), 160) { hbm_09b10(GM_PASS); }
GM_HLE_INT (fn_80109B20, 0, 0) { hbm_09b20(GM_PASS); }
GM_HLE_INT (fn_80109C00, 0, 0) { hbm_09c00(GM_PASS); }
GM_HLE_VOID(fn_80109C80, A(0), 500) { hbm_09c80(GM_PASS); }
GM_HLE_VOID(fn_80109D10, A(0), 472) { hbm_09d10(GM_PASS); }
GM_HLE_VOID(fn_80109E70, A(0), 488) { hbm_09e70(GM_PASS); }
GM_HLE_VOID(fn_80109EC0, A(0), 488) { hbm_09ec0(GM_PASS); }
GM_HLE_VOID(fn_8010A010, A(0), 488) { hbm_0a010(GM_PASS); }
GM_HLE_VOID(fn_8010A030, 0, 0) { hbm_0a030(GM_PASS); }
GM_HLE_INT (fn_8010A090, A(0), 472) { hbm_0a090(GM_PASS); }
GM_HLE_INT (fn_8010A0F0, A(0), 476) { hbm_0a0f0(GM_PASS); }
GM_HLE_VOID(fn_8010A2C0, A(0), 4, D_80374970, 4, D_8042A2B8, 4) { hbm_0a2c0(GM_PASS); }
GM_HLE_VOID(fn_8010A350, A(0), 4, D_80374980, 4, D_8042A2B9, 4) { hbm_0a350(GM_PASS); }
GM_HLE_VOID(fn_8010A3E0, 0, 0) { hbm_0a3e0(GM_PASS); }
GM_HLE_INT (fn_8010A6C0, D_CC008000, 4) { hbm_0a6c0(GM_PASS); }
GM_HLE_INT (fn_8010A7B0, 0, 0) { hbm_0a7b0(GM_PASS); }
GM_HLE_INT (fn_8010A8A0, 0, 0) { hbm_0a8a0(GM_PASS); }
GM_HLE_VOID(fn_8010A9B0, 0, 0) { hbm_0a9b0(GM_PASS); }
GM_HLE_INT (fn_8010AA30, 0, 0) { hbm_0aa30(GM_PASS); }
GM_HLE_INT (fn_8010AA40, 0, 0) { hbm_0aa40(GM_PASS); }
GM_HLE_INT (fn_8010AA60, 0, 0) { hbm_0aa60(GM_PASS); }
GM_HLE_INT (fn_8010AA70, 0, 0) { hbm_0aa70(GM_PASS); }
GM_HLE_INT (fn_8010AA80, 0, 0) { hbm_0aa80(GM_PASS); }
GM_HLE_VOID(fn_8010AA90, 0, 0) { hbm_0aa90(GM_PASS); }
GM_HLE_VOID(fn_8010AAA0, 0, 0) { hbm_0aaa0(GM_PASS); }
GM_HLE_VOID(fn_8010ACC0, 0, 0) { hbm_0acc0(GM_PASS); }
GM_HLE_VOID(fn_8010AD00, 0, 0) { hbm_0ad00(GM_PASS); }
GM_HLE_VOID(fn_8010AEF0, 0, 0) { hbm_sinit(GM_PASS); }
GM_HLE_INT (fn_801573B0, D_8042A324, 4) { fuki_sinit(GM_PASS); }
GM_HLE_VOID(fn_8015B930, 0, 0) { boot_5b930(GM_PASS); }
GM_HLE_INT (fn_8015B960, 0, 0) { boot_5b960(GM_PASS); }
GM_HLE_INT (fn_8015B970, 0, 0) { boot_5b970(GM_PASS); }
GM_HLE_INT (fn_8015B9C0, 0, 0) { boot_5b9c0(GM_PASS); }
GM_HLE_INT (fn_8015BA10, 0, 0) { boot_5ba10(GM_PASS); }
GM_HLE_INT (fn_8015BA60, 0, 0) { boot_5ba60(GM_PASS); }
GM_HLE_INT (fn_8015BAF0, 0, 0) { boot_5baf0(GM_PASS); }
GM_HLE_INT (fn_8015BB20, 0, 0) { boot_5bb20(GM_PASS); }
GM_HLE_INT (fn_8015BB30, 0, 0) { boot_5bb30(GM_PASS); }
GM_HLE_INT (fn_8015BB60, 0, 0) { boot_5bb60(GM_PASS); }
GM_HLE_INT (fn_8015BB90, 0, 0) { boot_5bb90(GM_PASS); }
GM_HLE_INT (fn_8015BBC0, 0, 0) { boot_5bbc0(GM_PASS); }
GM_HLE_INT (fn_8015BBF0, 0, 0) { boot_5bbf0(GM_PASS); }
GM_HLE_INT (fn_8015BC40, A(0), 244) { boot_5bc40(GM_PASS); }
GM_HLE_INT (fn_8015BC90, 0, 0) { boot_5bc90(GM_PASS); }
GM_HLE_INT (fn_8015BCB0, 0, 0) { boot_5bcb0(GM_PASS); }
GM_HLE_INT (fn_8015BCE0, DWARNINGMANAGER_C_M_WARNINGFORBID, 4) { boot_5bce0(GM_PASS); }
GM_HLE_INT (fn_8015BCF0, 0, 0) { boot_5bcf0(GM_PASS); }
GM_HLE_INT (fn_8015BD10, 0, 0) { boot_5bd10(GM_PASS); }
GM_HLE_INT (fn_8015BD40, D_8042A350, 4) { boot_5bd40(GM_PASS); }
GM_HLE_INT (fn_8015BD80, D_8042A350, 4) { boot_5bd80(GM_PASS); }
GM_HLE_INT (fn_8015BDD0, A(0), 260) { boot_5bdd0(GM_PASS); }
GM_HLE_INT (fn_8015BE20, 0, 0) { boot_5be20(GM_PASS); }
GM_HLE_INT (fn_8015BE60, 0, 0) { boot_5be60(GM_PASS); }
GM_HLE_INT (fn_8015BEA0, 0, 0) { boot_5bea0(GM_PASS); }
GM_HLE_INT (fn_8015BEE0, 0, 0) { boot_5bee0(GM_PASS); }
GM_HLE_INT (fn_8015BF10, 0, 0) { boot_5bf10(GM_PASS); }
GM_HLE_INT (fn_8015BF50, 0, 0) { boot_5bf50(GM_PASS); }
GM_HLE_INT (fn_8015BF90, 0, 0) { boot_5bf90(GM_PASS); }
GM_HLE_INT (fn_8015BFD0, 0, 0) { boot_5bfd0(GM_PASS); }
GM_HLE_INT (fn_8015C010, A(0), 252) { boot_5c010(GM_PASS); }
GM_HLE_INT (fn_8015C070, 0, 0) { boot_5c070(GM_PASS); }
GM_HLE_INT (fn_8015C090, A(0), 256) { boot_5c090(GM_PASS); }
GM_HLE_INT (fn_8015C0E0, 0, 0) { boot_5c0e0(GM_PASS); }
GM_HLE_INT (fn_8015C100, 0, 0) { boot_5c100(GM_PASS); }
GM_HLE_INT (fn_8015C130, A(0), 200, D_8042A340, 4) { boot_5c130(GM_PASS); }
GM_HLE_INT (fn_8015C220, 0, 0) { boot_5c220(GM_PASS); }
GM_HLE_INT (fn_8015C260, 0, 0) { boot_5c260(GM_PASS); }
GM_HLE_INT (fn_8015C2A0, 0, 0) { boot_5c2a0(GM_PASS); }
GM_HLE_INT (fn_8015C300, 0, 0) { boot_5c300(GM_PASS); }
GM_HLE_INT (fn_8015C370, D_8042A340, 4) { boot_dtor(GM_PASS); }
GM_HLE_INT (fn_8015C410, A(0), 264) { db_selftest(GM_PASS); boot_onCreate(GM_PASS); }
GM_HLE_INT (fn_8015C4B0, 0, 0) { boot_willBeDeleted(GM_PASS); }
GM_HLE_INT (fn_8015C4C0, DREMOCONMNG_C_DCONNECT_C_M_ISBOOT, 4) { boot_onDelete(GM_PASS); }
GM_HLE_INT (fn_8015C560, 0, 0) { boot_beforeExecute(GM_PASS); }
GM_HLE_INT (fn_8015C5A0, 0, 0) { boot_onExecute(GM_PASS); }
GM_HLE_INT (fn_8015C610, 0, 0) { boot_5c610(GM_PASS); }
GM_HLE_INT (fn_8015C620, 0, 0) { boot_onDraw(GM_PASS); }
GM_HLE_VOID(fn_8015C630, A(0), 260) { boot_initializeState_ResetWait(GM_PASS); }
GM_HLE_INT (fn_8015C680, 0, 0) { boot_executeState_ResetWait(GM_PASS); }
GM_HLE_INT (fn_8015C6F0, 0, 0) { boot_5c6f0(GM_PASS); }
GM_HLE_VOID(fn_8015C700, 0, 0) { boot_finalizeState_ResetWait(GM_PASS); }
GM_HLE_VOID(fn_8015C710, A(0), 264, D_8042873C, 4) { boot_initializeState_ResetFadeOut(GM_PASS); }
GM_HLE_VOID(fn_8015C770, A(0), 264) { boot_executeState_ResetFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015C8D0, A(0), 272) { boot_finalizeState_ResetFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015CA40, 0, 0) { boot_5ca40(GM_PASS); }
GM_HLE_VOID(fn_8015CA50, 0, 0) { boot_initializeState_ResetFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015CAB0, 0, 0) { boot_executeState_ResetFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015CB20, A(0), 272, D_8042873C, 4) { boot_finalizeState_ResetFadeIn(GM_PASS); }
GM_HLE_VOID(fn_8015CCB0, 0, 0) { boot_initializeState_FadeOutWait(GM_PASS); }
GM_HLE_INT (fn_8015CCC0, 0, 0) { boot_executeState_FadeOutWait(GM_PASS); }
GM_HLE_VOID(fn_8015CD30, 0, 0) { boot_finalizeState_FadeOutWait(GM_PASS); }
GM_HLE_VOID(fn_8015CD40, A(0), 272) { boot_initializeState_WiiStrapKeyWait(GM_PASS); }
GM_HLE_INT (fn_8015CD90, A(0), 272) { boot_executeState_WiiStrapKeyWait(GM_PASS); }
GM_HLE_VOID(fn_8015CDD0, 0, 0) { boot_finalizeState_WiiStrapKeyWait(GM_PASS); }
GM_HLE_VOID(fn_8015CDE0, 0, 0) { boot_initializeState_WiiStrapDispEndWait(GM_PASS); }
GM_HLE_INT (fn_8015CDF0, A(0), 268) { boot_executeState_WiiStrapDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015CE70, 0, 0) { boot_finalizeState_WiiStrapDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015CE80, D_8042873C, 4) { boot_initializeState_WiiStrapFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015CED0, 0, 0) { boot_executeState_WiiStrapFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015CF60, 0, 0) { boot_finalizeState_WiiStrapFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015CF70, 0, 0) { boot_initializeState_ControllerInformationFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015CFC0, 0, 0) { boot_executeState_ControllerInformationFadeIn(GM_PASS); }
GM_HLE_VOID(fn_8015D030, D_8042873C, 4) { boot_finalizeState_ControllerInformationFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015D080, DWARNINGMANAGER_C_M_WARNINGFORBID, 4) { boot_5d080(GM_PASS); }
GM_HLE_VOID(fn_8015D0A0, A(0), 272) { boot_initializeState_ControllerInformationSoundWait(GM_PASS); }
GM_HLE_INT (fn_8015D0F0, A(0), 272) { boot_executeState_ControllerInformationSoundWait(GM_PASS); }
GM_HLE_VOID(fn_8015D140, 0, 0) { boot_finalizeState_ControllerInformationSoundWait(GM_PASS); }
GM_HLE_VOID(fn_8015D150, 0, 0) { boot_initializeState_ControllerInformationKeyWait(GM_PASS); }
GM_HLE_INT (fn_8015D160, A(0), 272) { boot_executeState_ControllerInformationKeyWait(GM_PASS); }
GM_HLE_VOID(fn_8015D1B0, 0, 0) { boot_finalizeState_ControllerInformationKeyWait(GM_PASS); }
GM_HLE_VOID(fn_8015D1C0, 0, 0) { boot_initializeState_ControllerInformationDispEndWait(GM_PASS); }
GM_HLE_INT (fn_8015D1D0, A(0), 268) { boot_executeState_ControllerInformationDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015D280, 0, 0) { boot_finalizeState_ControllerInformationDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015D290, 0, 0) { boot_initializeState_NandCommandEndWait(GM_PASS); }
GM_HLE_INT (fn_8015D2A0, 0, 0) { boot_executeState_NandCommandEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015D320, 0, 0) { boot_finalizeState_NandCommandEndWait(GM_PASS); }
GM_HLE_VOID(fn_8015D330, A(0), 260) { boot_initializeState_ExistFileCheck(GM_PASS); }
GM_HLE_VOID(fn_8015D390, 0, 0) { boot_finalizeState_ExistFileCheck(GM_PASS); }
GM_HLE_INT (fn_8015D3A0, 0, 0) { boot_executeState_ExistFileCheck(GM_PASS); }
GM_HLE_INT (fn_8015D460, 0, 0) { boot_initializeState_NandSpaceCheck(GM_PASS); }
GM_HLE_VOID(fn_8015D470, 0, 0) { boot_finalizeState_NandSpaceCheck(GM_PASS); }
GM_HLE_INT (fn_8015D480, 0, 0) { boot_executeState_NandSpaceCheck(GM_PASS); }
GM_HLE_VOID(fn_8015D530, 0, 0) { boot_initializeState_CreateFile(GM_PASS); }
GM_HLE_INT (fn_8015D5B0, A(0), 260, D_8042873C, 4) { boot_executeState_CreateFile(GM_PASS); }
GM_HLE_VOID(fn_8015D630, 0, 0) { boot_finalizeState_CreateFile(GM_PASS); }
GM_HLE_INT (fn_8015D640, 0, 0) { boot_initializeState_Load(GM_PASS); }
GM_HLE_INT (fn_8015D650, 0, 0) { boot_executeState_Load(GM_PASS); }
GM_HLE_VOID(fn_8015D6F0, 0, 0) { boot_finalizeState_Load(GM_PASS); }
GM_HLE_VOID(fn_8015D700, 0, 0) { boot_initializeState_ProcEnd(GM_PASS); }
GM_HLE_INT (fn_8015D710, 0, 0) { boot_executeState_ProcEnd(GM_PASS); }
GM_HLE_VOID(fn_8015D720, 0, 0) { boot_finalizeState_ProcEnd(GM_PASS); }
GM_HLE_INT (fn_8015D730, 0, 0) { boot_initializeState_NewSaveFileDisp(GM_PASS); }
GM_HLE_INT (fn_8015D750, 0, 0) { boot_executeState_NewSaveFileDisp(GM_PASS); }
GM_HLE_VOID(fn_8015D780, 0, 0) { boot_finalizeState_NewSaveFileDisp(GM_PASS); }
GM_HLE_VOID(fn_8015D7B0, A(0), 264) { boot_initializeState_ButtonInputWait(GM_PASS); }
GM_HLE_INT (fn_8015D7C0, 0, 0) { boot_executeState_ButtonInputWait(GM_PASS); }
GM_HLE_VOID(fn_8015D840, 0, 0) { boot_finalizeState_ButtonInputWait(GM_PASS); }
GM_HLE_INT (fn_8015D850, 0, 0) { boot_initializeState_WindowExitWait(GM_PASS); }
GM_HLE_INT (fn_8015D860, A(0), 260) { boot_executeState_WindowExitWait(GM_PASS); }
GM_HLE_VOID(fn_8015D8E0, 0, 0) { boot_finalizeState_WindowExitWait(GM_PASS); }
GM_HLE_VOID(fn_8015D8F0, D_8042873C, 4) { boot_initializeState_GoToErrorFadeOut(GM_PASS); }
GM_HLE_INT (fn_8015D930, 0, 0) { boot_executeState_GoToErrorFadeOut(GM_PASS); }
GM_HLE_VOID(fn_8015D9B0, 0, 0) { boot_finalizeState_GoToErrorFadeOut(GM_PASS); }
GM_HLE_VOID(fn_8015D9C0, 0, 0) { boot_initializeState_GoToErrorFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015D9F0, D_8042873C, 4) { boot_executeState_GoToErrorFadeIn(GM_PASS); }
GM_HLE_VOID(fn_8015DAA0, 0, 0) { boot_finalizeState_GoToErrorFadeIn(GM_PASS); }
GM_HLE_INT (fn_8015DAD0, 0, 0) { boot_initializeState_ErrorWindowOnStageWait(GM_PASS); }
GM_HLE_INT (fn_8015DAF0, 0, 0) { boot_executeState_ErrorWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_8015DBD0, 0, 0) { boot_finalizeState_ErrorWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_8015DBE0, 0, 0) { boot_initializeState_ErrorInfinityDisp(GM_PASS); }
GM_HLE_VOID(fn_8015DBF0, 0, 0) { boot_executeState_ErrorInfinityDisp(GM_PASS); }
GM_HLE_VOID(fn_8015DC00, 0, 0) { boot_finalizeState_ErrorInfinityDisp(GM_PASS); }
GM_HLE_INT (fn_8015DC10, 0, 0) { boot_5dc10(GM_PASS); }
GM_HLE_INT (fn_8015DC20, 0, 0) { boot_5dc20(GM_PASS); }
GM_HLE_INT (fn_8015DC30, 0, 0) { boot_5dc30(GM_PASS); }
GM_HLE_INT (fn_8015DC40, A(0), 16) { boot_5dc40(GM_PASS); }
GM_HLE_VOID(fn_8015DCA0, 0, 0) { boot_5dca0(GM_PASS); }
GM_HLE_INT (fn_8015DCB0, 0, 0) { boot_5dcb0(GM_PASS); }
GM_HLE_INT (fn_8015DCD0, 0, 0) { boot_5dcd0(GM_PASS); }
GM_HLE_INT (fn_8015DCF0, 0, 0) { boot_5dcf0(GM_PASS); }
GM_HLE_INT (fn_8015DD10, 0, 0) { boot_5dd10(GM_PASS); }
GM_HLE_INT (fn_8015DD20, 0, 0) { boot_5dd20(GM_PASS); }
GM_HLE_INT (fn_8015DD30, 0, 0) { boot_5dd30(GM_PASS); }
GM_HLE_VOID(fn_8015DDD0, 0, 0) { boot_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=dolboot)
   The leaves that touch only their object (no calls, no globals, no floats): random object
   contents in a scratch area (put back), random r4-r6. Run once, at dScBoot_c::onCreate. */
#define DB_SCRATCH 0x80380000u
#define DB_SCRATCH_LEN 0x2000
static const gm_test_t db_tests[] = {
    GM_TEST(fn_800F1BD0, 0, "vvv"), GM_TEST(fn_800F22F0, 0, "vvv"), GM_TEST(fn_800F2610, 0, "vvv"),
    GM_TEST(fn_800F2A50, 0, "vvv"), GM_TEST(isErrorOccured__9dDvdErr_cFv, 0, "vvv"), GM_TEST(fn_80107AB0, 0, "vvv"),
    GM_TEST(fn_80107AD0, 0, "vvv"), GM_TEST(fn_80107C70, 0, "vvv"), GM_TEST(BootComplete__Q26dReset8Manage_cFv, 0, "vvv"),
    GM_TEST(ActiveSaveWindow__Q26dReset8Manage_cFb, 0, "vvv"), GM_TEST(PermitSoftReset__Q26dReset8Manage_cFb, 0, "vvv"), GM_TEST(getStatus__Q23EGG10ColorFaderCFv, 0, "vvv"),
    GM_TEST(fn_80108380, 0, "vvv"), GM_TEST(fn_80108390, 0, "vvv"), GM_TEST(fn_801083A0, 0, "vvv"),
    GM_TEST(fn_801083B0, 0, "vvv"), GM_TEST(fn_801083C0, 0, "vvv"), GM_TEST(fn_801084D0, 0, "vvv"),
    GM_TEST(fn_80108660, 0, "vvv"), GM_TEST(fn_80108AE0, 0, "vvv"), GM_TEST(fn_80108D60, 0, "vvv"),
    GM_TEST(fn_80108D70, 0, "vvv"), GM_TEST(fn_80109AD0, 0, "vvv"), GM_TEST(fn_80109AE0, 0, "vvv"),
    GM_TEST(fn_80109AF0, 0, "vvv"), GM_TEST(fn_80109B00, 0, "vvv"), GM_TEST(fn_80109B10, 0, "vvv"),
    GM_TEST(fn_8010AA90, 0, "vvv"), GM_TEST(fn_8015BB20, 0, "vvv"), GM_TEST(fn_8015C620, 0, "vvv"),
    GM_TEST(fn_8015C700, 0, "vvv"), GM_TEST(fn_8015CCB0, 0, "vvv"), GM_TEST(fn_8015CD30, 0, "vvv"),
    GM_TEST(fn_8015CDD0, 0, "vvv"), GM_TEST(fn_8015CDE0, 0, "vvv"), GM_TEST(fn_8015CE70, 0, "vvv"),
    GM_TEST(fn_8015D140, 0, "vvv"), GM_TEST(fn_8015D150, 0, "vvv"), GM_TEST(fn_8015D1B0, 0, "vvv"),
    GM_TEST(fn_8015D1C0, 0, "vvv"), GM_TEST(fn_8015D280, 0, "vvv"), GM_TEST(fn_8015D290, 0, "vvv"),
    GM_TEST(fn_8015D320, 0, "vvv"), GM_TEST(fn_8015D390, 0, "vvv"), GM_TEST(fn_8015D470, 0, "vvv"),
    GM_TEST(fn_8015D630, 0, "vvv"), GM_TEST(fn_8015D6F0, 0, "vvv"), GM_TEST(fn_8015D700, 0, "vvv"),
    GM_TEST(fn_8015D720, 0, "vvv"), GM_TEST(fn_8015D7B0, 0, "vvv"), GM_TEST(fn_8015D840, 0, "vvv"),
    GM_TEST(fn_8015D8E0, 0, "vvv"), GM_TEST(fn_8015D9B0, 0, "vvv"), GM_TEST(fn_8015DBD0, 0, "vvv"),
    GM_TEST(fn_8015DBE0, 0, "vvv"), GM_TEST(fn_8015DBF0, 0, "vvv"), GM_TEST(fn_8015DC00, 0, "vvv"),
};
static void db_selftest(GM_CTX) {
    if (!gm_selftest_wanted("dolboot")) return;
    const gptr r[] = { DB_SCRATCH, DB_SCRATCH_LEN };
    const gm_selftest_t t = { "dolboot", db_tests, (int)(sizeof db_tests / sizeof *db_tests), 300, r, 1, NULL, NULL };
    gm_selftest(GM_PASS, &t);
}
