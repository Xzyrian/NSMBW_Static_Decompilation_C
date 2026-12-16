/* gm_actor_core.c - the actor core of the main program: daLightBase_c, daRotObjsBase_c,
 * daSpinChildBase_c; dActor_c (d_actor.cpp, the symbol map's dStageActor_c), dActorGroupIdMng_c,
 * dActorMng_c, dActorState_c / dActorMultiState_c, dActorCreateMng_c, dHeapAllocator_c,
 * dAttention_c, dAudio, dBase_c, dBaseActor_c (the rest of each); dCoin_c, dCdFile_c / dCd_c,
 * dCurtainMng_c, dCyuukan_c, dDvd / dDvdLoader_c, d_dylink: E2 0x800613B0-0x8006CF40 and
 * 0x8008DED0-0x8008F920, the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_dol-actor-core.md). The 311 functions of the two ranges that were recompiled only; the
 * older natives in the units (gm_d_actor.c, gm_d_base.c, gm_d_actorcreate.c, gm_d_cd.c ...) and the
 * state-ID template copies (gm_state_ids.c) stay where they are, and dAudio::setMainBgmNo /
 * setBgmMode stay hooked (rt_lyt.c).
 *
 * The units (NSMBW-Decomp's slices, the static initialisers and the class names their functions
 * use):
 * 800613B0-80061D50 daLightBase_c (the light-mask actors' base: the light's position follows a parent
 * actor, mode 0-3 at +0x3E4; by use); 80061D50-80062B60 daRotObjsBase_c (the rotating objects' base;
 * its state-ID template copies stay in gm_state_ids.c); 80062B60-80063E00 daSpinChildBase_c (the
 * spinning platforms' children; template copies in gm_state_ids.c); 80063E00-80064110 the unit after
 * daSpinChildBase_c (by use; template copies in gm_state_ids.c); 80064110-800660C0 dStageActor_c
 * (d_actor.cpp's dActor_c, the rest: its virtual defaults and helpers; the older natives of the unit
 * stay in gm_d_actor.c); 800660C0-80066380 dActorGroupIdMng_c (the actor groups by id);
 * 80066380-80066FB0 dActorMng_c (the actor manager: coins out of blocks, all enemies' death ...);
 * 80066FB0-80068040 dActorState_c / dActorMultiState_c (d_actor_state.cpp; template copies in
 * gm_state_ids.c); 80068040-80069020 dActorCreateMng_c (d_actorcreate_manager.cpp; its older natives
 * stay in gm_d_actorcreate.c); 80069020-80069240 dHeapAllocator_c; 80069240-80069530 dAttention_c;
 * 80069530-8006C090 dAudio (the game's sound glue: the scene sound, the BGM info, the sound objects;
 * setMainBgmNo / setBgmMode stay hooked by rt_lyt.c); 8006C090-8006C420 the dAcPy_c helpers in the
 * unit (by use); 8006C420-8006C6D0 dBase_c (d_base.cpp, the rest); 8006C6D0-8006CF40 dBaseActor_c
 * (d_base_actor.cpp; the symbol map's dActor_c; the rest); 8008DED0-8008ED70 dCoin_c, dCdFile_c /
 * dCd_c (d_coin.cpp, d_cd.cpp: the symbol map's dCourse_c; the rest), dCurtainMng_c; 8008ED70-8008F110
 * dCyuukan_c (d_cyuukan.cpp: the midway point); 8008F110-8008F460 dDvd / dDvd::loader_c /
 * dDvdLoader_c; 8008F460-8008F920 d_dylink.cpp (dDyl / dDynamicModuleControl: the REL modules' link /
 * unlink).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, and NSMBW-Decomp's (a reference
 * only, nothing of its code) where the older natives already used them or, marked "by its order",
 * where a unit's functions line up one to one with its source file; the rest by address with what
 * they call and use ("calls ... uses ..." lists a function's calls and the globals it reads, not a
 * reading of every branch). Field offsets stay numbers. Addresses are #defines named from the
 * symbol map, the rest D_<address> with their section; float / double constants of the small data
 * as F_ / D_<value>.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second step (no
 * PowerPC-branch gotos: if / else, for (;;) with break / continue, small shared tails repeated),
 * the two sound-handle searches (0x8006BBA0, 0x8006BDB0) by hand with a helper. Register-exact
 * (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define DACTORGROUPIDMNG_C_M_INSTANCE  0x80429D30u /* dActorGroupIdMng_c::m_instance */
#define DACTORMNG_C_M_INSTANCE         0x80429D40u /* dActorMng_c::m_instance */
#define DANCEVALUES_ANIMSPEED          0x8042792Eu /* DanceValues_AnimSpeed */
#define DANCEVALUES_BAHPS              0x80429D6Au /* DanceValues_Bahps */
#define DANCEVALUES_CREDITSCONTROL     0x80429D6Bu /* DanceValues_CreditsControl */
#define DANCEVALUES_DUMMYBLOCKANDGRASS 0x80429D69u /* DanceValues_DummyBlockAndGrass */
#define DAPYMNG_C_MACTPLAYERINFO       0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define DAPYMNG_C_MNUM                 0x80429CA0u /* daPyMng_c::mNum */
#define DAPYMNG_C_MPLAYERTYPE          0x80354E60u /* daPyMng_c::mPlayerType */
#define DATTENTION_C_MSPINSTANCE       0x80429D50u /* dAttention_c::mspInstance */
#define DAUDIO_G_PSNDOBJEMY            0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP            0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P   0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P                   0x80429DD0u /* dBg_c::m_bg_p */
#define DCD_C_M_INSTANCE               0x80429E98u /* dCd_c::m_instance */
#define DDVDERR_C_M_PINSTANCE          0x8042A298u /* dDvdErr_c::m_pInstance */
#define DEFFACTORMNG_C_M_INSTANCE      0x80429EE8u /* dEffActorMng_c::m_instance */
#define DFUKIDASHIMANAGER_C_M_INSTANCE 0x8042A320u /* dfukidashiManager_c::m_instance */
#define DINFO_C_MGAMEFLAG              0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_INSTANCE             0x80429F7Cu /* dInfo_c::m_instance */
#define DINFO_C_M_STARTGAMEINFO        0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCOREMNG_C_M_INSTANCE         0x8042A050u /* dScoreMng_c::m_instance */
#define DSCSTAGE_C_MCDARCNAME          0x80373D7Cu /* dScStage_c::mCdArcName */
#define DSCSTAGE_C_MCOLLECTIONCOIN     0x803741B0u /* dScStage_c::mCollectionCoin */
#define DSCSTAGE_C_M_INSTANCE          0x8042A1C8u /* dScStage_c::m_instance */
#define DSTAGEACTORMGR_C_INSTANCE      0x80429D48u /* dStageActorMgr_c::instance */
#define DSTATEBASE_C_MNOSTATE          0x80377A04u /* dStateBase_c::mNoState */
#define DSWITCHFLAGMNG_C_M_INSTANCE    0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define DVDCLASS                       0x8042A038u /* DVDClass */
#define D_4_50359963e15                0x8042BAD0u /* 4503599627370496.0 (double) */
#define D_4_50359963e15_AT_8042BAF0    0x8042BAF0u /* 4503599627370496.0 (double) */
#define D_4_50359963e15_AT_8042BB00    0x8042BB00u /* 4503599627370496.0 (double) */
#define D_4_50359963e15_AT_8042BBA8    0x8042BBA8u /* 4503599627370496.0 (double) */
#define D_4_50359963e15_AT_8042BC08    0x8042BC08u /* 4503599627370496.0 (double) */
#define D_4_50360177e15                0x8042BAE8u /* 4503601774854144.0 (double) */
#define D_4_50360177e15_AT_8042BB78    0x8042BB78u /* 4503601774854144.0 (double) */
#define D_802EF318                     0x802EF318u /* (data, by use) */
#define D_802EF340                     0x802EF340u /* (data, by use) */
#define D_802EF368                     0x802EF368u /* (data, by use) */
#define D_802EF398                     0x802EF398u /* (data, by use) */
#define D_802EF3A8                     0x802EF3A8u /* (data, by use) */
#define D_802EF3B8                     0x802EF3B8u /* (data, by use) */
#define D_802EF3E0                     0x802EF3E0u /* (data, by use) */
#define D_802F00F8                     0x802F00F8u /* (data, by use) */
#define D_802FEAF8                     0x802FEAF8u /* (data, by use) */
#define D_80309758                     0x80309758u /* (data, by use) */
#define D_80309848                     0x80309848u /* (data, by use) */
#define D_80309854                     0x80309854u /* (data, by use) */
#define D_80309860                     0x80309860u /* (data, by use) */
#define D_8030986C                     0x8030986Cu /* (data, by use) */
#define D_80309878                     0x80309878u /* (data, by use) */
#define D_80309884                     0x80309884u /* (data, by use) */
#define D_803098CC                     0x803098CCu /* (data, by use) */
#define D_80309900                     0x80309900u /* (data, by use) */
#define D_80309A40                     0x80309A40u /* (data, by use) */
#define D_80309B44                     0x80309B44u /* (data, by use) */
#define D_80309B50                     0x80309B50u /* (data, by use) */
#define D_80309B5C                     0x80309B5Cu /* (data, by use) */
#define D_80309B68                     0x80309B68u /* (data, by use) */
#define D_80309B74                     0x80309B74u /* (data, by use) */
#define D_80309B80                     0x80309B80u /* (data, by use) */
#define D_80309BD0                     0x80309BD0u /* (data, by use) */
#define D_80309C54                     0x80309C54u /* (data, by use) */
#define D_80309DA0                     0x80309DA0u /* (data, by use) */
#define D_80309E8C                     0x80309E8Cu /* (data, by use) */
#define D_80309E98                     0x80309E98u /* (data, by use) */
#define D_80309EA4                     0x80309EA4u /* (data, by use) */
#define D_80309EB0                     0x80309EB0u /* (data, by use) */
#define D_80309EBC                     0x80309EBCu /* (data, by use) */
#define D_80309EC8                     0x80309EC8u /* (data, by use) */
#define D_80309F18                     0x80309F18u /* (data, by use) */
#define D_8030EBB8                     0x8030EBB8u /* (data, by use) */
#define D_8030ECA0                     0x8030ECA0u /* (data, by use) */
#define D_8030ED80                     0x8030ED80u /* (data, by use) */
#define D_8030EDB0                     0x8030EDB0u /* (data, by use) */
#define D_8030EDE0                     0x8030EDE0u /* (data, by use) */
#define D_8030EDF8                     0x8030EDF8u /* (data, by use) */
#define D_8030EE90                     0x8030EE90u /* (data, by use) */
#define D_8030EE9C                     0x8030EE9Cu /* (data, by use) */
#define D_8030EEA8                     0x8030EEA8u /* (data, by use) */
#define D_8030EEB4                     0x8030EEB4u /* (data, by use) */
#define D_8030EEC0                     0x8030EEC0u /* (data, by use) */
#define D_8030EECC                     0x8030EECCu /* (data, by use) */
#define D_8030EF24                     0x8030EF24u /* (data, by use) */
#define D_8030EF8C                     0x8030EF8Cu /* (data, by use) */
#define D_8030EFF8                     0x8030EFF8u /* (data, by use) */
#define D_8030F010                     0x8030F010u /* (data, by use) */
#define D_8030F020                     0x8030F020u /* (data, by use) */
#define D_8030F044                     0x8030F044u /* (data, by use) */
#define D_8030F058                     0x8030F058u /* (data, by use) */
#define D_8030F088                     0x8030F088u /* (data, by use) */
#define D_8030F0B8                     0x8030F0B8u /* (data, by use) */
#define D_8030F0F0                     0x8030F0F0u /* (data, by use) */
#define D_8030F120                     0x8030F120u /* (data, by use) */
#define D_8030F154                     0x8030F154u /* (data, by use) */
#define D_8030F188                     0x8030F188u /* (data, by use) */
#define D_8030F1D8                     0x8030F1D8u /* (data, by use) */
#define D_80310E20                     0x80310E20u /* (data, by use) */
#define D_80310E30                     0x80310E30u /* (data, by use) */
#define D_80310E50                     0x80310E50u /* (data, by use) */
#define D_80310E98                     0x80310E98u /* (data, by use) */
#define D_80355CC0                     0x80355CC0u /* (bss, by use) */
#define D_80355CD0                     0x80355CD0u /* (bss, by use) */
#define D_80355D00                     0x80355D00u /* (bss, by use) */
#define D_80355D0C                     0x80355D0Cu /* (bss, by use) */
#define D_80355D40                     0x80355D40u /* (bss, by use) */
#define D_80355D4C                     0x80355D4Cu /* (bss, by use) */
#define D_80355D80                     0x80355D80u /* (bss, by use) */
#define D_80355D8C                     0x80355D8Cu /* (bss, by use) */
#define D_80355DC0                     0x80355DC0u /* (bss, by use) */
#define D_80355DD0                     0x80355DD0u /* (bss, by use) */
#define D_80355E00                     0x80355E00u /* (bss, by use) */
#define D_80355E10                     0x80355E10u /* (bss, by use) */
#define D_80355E68                     0x80355E68u /* (bss, by use) */
#define D_80355E74                     0x80355E74u /* (bss, by use) */
#define D_80355EA8                     0x80355EA8u /* (bss, by use) */
#define D_80355EB4                     0x80355EB4u /* (bss, by use) */
#define D_80355EE8                     0x80355EE8u /* (bss, by use) */
#define D_80355EF8                     0x80355EF8u /* (bss, by use) */
#define D_80355FA8                     0x80355FA8u /* (bss, by use) */
#define D_80355FB8                     0x80355FB8u /* (bss, by use) */
#define D_80370004                     0x80370004u /* (bss, by use) */
#define D_80370008                     0x80370008u /* (bss, by use) */
#define D_803741D0                     0x803741D0u /* (bss, by use) */
#define D_80427930                     0x80427930u /* (data, by use) */
#define D_80427934                     0x80427934u /* (data, by use) */
#define D_80427938                     0x80427938u /* (data, by use) */
#define D_8042793C                     0x8042793Cu /* (data, by use) */
#define D_80429418                     0x80429418u /* (data, by use) */
#define D_80429D08                     0x80429D08u /* (sbss / bss, by use) */
#define D_80429D18                     0x80429D18u /* (sbss / bss, by use) */
#define D_80429D20                     0x80429D20u /* (sbss / bss, by use) */
#define D_80429D24                     0x80429D24u /* (sbss / bss, by use) */
#define D_80429D28                     0x80429D28u /* (sbss / bss, by use) */
#define D_80429D38                     0x80429D38u /* (sbss / bss, by use) */
#define D_80429D58                     0x80429D58u /* (sbss / bss, by use) */
#define D_80429D64                     0x80429D64u /* (sbss / bss, by use) */
#define D_80429D68                     0x80429D68u /* (sbss / bss, by use) */
#define D_80429D6C                     0x80429D6Cu /* (sbss / bss, by use) */
#define D_80429D70                     0x80429D70u /* (sbss / bss, by use) */
#define D_80429D71                     0x80429D71u /* (sbss / bss, by use) */
#define D_80429D74                     0x80429D74u /* (sbss / bss, by use) */
#define D_80429D78                     0x80429D78u /* (sbss / bss, by use) */
#define D_80429D7C                     0x80429D7Cu /* (sbss / bss, by use) */
#define D_80429D80                     0x80429D80u /* (sbss / bss, by use) */
#define D_80429D84                     0x80429D84u /* (sbss / bss, by use) */
#define D_80429D85                     0x80429D85u /* (sbss / bss, by use) */
#define D_80429D86                     0x80429D86u /* (sbss / bss, by use) */
#define D_80429EB0                     0x80429EB0u /* (sbss / bss, by use) */
#define D_80429EB4                     0x80429EB4u /* (sbss / bss, by use) */
#define D_80429EB8                     0x80429EB8u /* (sbss / bss, by use) */
#define D_80429EBC                     0x80429EBCu /* (sbss / bss, by use) */
#define D_80429EC0                     0x80429EC0u /* (sbss / bss, by use) */
#define D_80429EC4                     0x80429EC4u /* (sbss / bss, by use) */
#define D_80429EC8                     0x80429EC8u /* (sbss / bss, by use) */
#define D_80429FB0                     0x80429FB0u /* (sbss / bss, by use) */
#define D_8042A37C                     0x8042A37Cu /* (sbss / bss, by use) */
#define D_8042A384                     0x8042A384u /* (sbss / bss, by use) */
#define D_8042BB58                     0x8042BB58u /* (data, by use) */
#define D_8042BB60                     0x8042BB60u /* (data, by use) */
#define D_8042C048                     0x8042C048u /* (data, by use) */
#define D_8042CF6C                     0x8042CF6Cu /* (data, by use) */
#define D_8042CF84                     0x8042CF84u /* (data, by use) */
#define FN_80014200                    0x80014200u /* fn_80014200 (a function pointer) */
#define FN_80061D50                    0x80061D50u /* fn_80061D50 (a function pointer) */
#define FN_80061DB0                    0x80061DB0u /* fn_80061DB0 (a function pointer) */
#define FN_80062260                    0x80062260u /* fn_80062260 (a function pointer) */
#define FN_80062BC0                    0x80062BC0u /* fn_80062BC0 (a function pointer) */
#define FN_80063E00                    0x80063E00u /* fn_80063E00 (a function pointer) */
#define FN_800663D0                    0x800663D0u /* fn_800663D0 (a function pointer) */
#define FN_800663E0                    0x800663E0u /* fn_800663E0 (a function pointer) */
#define FN_80067A80                    0x80067A80u /* fn_80067A80 (a function pointer) */
#define FN_80067B40                    0x80067B40u /* fn_80067B40 (a function pointer) */
#define FN_800695A0                    0x800695A0u /* fn_800695A0 (a function pointer) */
#define FN_800695B0                    0x800695B0u /* fn_800695B0 (a function pointer) */
#define FN_800695C0                    0x800695C0u /* fn_800695C0 (a function pointer) */
#define FN_800695D0                    0x800695D0u /* fn_800695D0 (a function pointer) */
#define FN_800695E0                    0x800695E0u /* fn_800695E0 (a function pointer) */
#define FN_800699D0                    0x800699D0u /* fn_800699D0 (a function pointer) */
#define FN_80069A00                    0x80069A00u /* fn_80069A00 (a function pointer) */
#define FN_80069B60                    0x80069B60u /* fn_80069B60 (a function pointer) */
#define FN_80069B70                    0x80069B70u /* fn_80069B70 (a function pointer) */
#define FN_80069F30                    0x80069F30u /* fn_80069F30 (a function pointer) */
#define FN_8006A6E0                    0x8006A6E0u /* fn_8006A6E0 (a function pointer) */
#define FN_8006C090                    0x8006C090u /* fn_8006C090 (a function pointer) */
#define FN_8007F810                    0x8007F810u /* __dt__9dBg_ctr_cFv (a function pointer) */
#define FN_8008EB90                    0x8008EB90u /* fn_8008EB90 (a function pointer) */
#define FN_8008EBA0                    0x8008EBA0u /* fn_8008EBA0 (a function pointer) */
#define FN_8008F640                    0x8008F640u /* fn_8008F640 (a function pointer) */
#define FN_80160110                    0x80160110u /* fn_80160110 (a function pointer) */
#define FN_8016A340                    0x8016A340u /* fn_8016A340 (a function pointer) */
#define F_0                            0x8042BAB4u /* 0.0 (float) */
#define F_0_00390625                   0x8042BAA0u /* 0.00390625 (float) */
#define F_0_00390625_AT_8042BAB8       0x8042BAB8u /* 0.00390625 (float) */
#define F_0_00390625_AT_8042BAD8       0x8042BAD8u /* 0.00390625 (float) */
#define F_0_00390625_AT_8042BC38       0x8042BC38u /* 0.00390625 (float) */
#define F_0_5                          0x8042BAA8u /* 0.5 (float) */
#define F_0_5_AT_8042BADC              0x8042BADCu /* 0.5 (float) */
#define F_0_5_AT_8042BAF8              0x8042BAF8u /* 0.5 (float) */
#define F_0_5_AT_8042BB3C              0x8042BB3Cu /* 0.5 (float) */
#define F_0_5_AT_8042BBFC              0x8042BBFCu /* 0.5 (float) */
#define F_0_AT_8042BACC                0x8042BACCu /* 0.0 (float) */
#define F_0_AT_8042BB2C                0x8042BB2Cu /* 0.0 (float) */
#define F_0_AT_8042BBB8                0x8042BBB8u /* 0.0 (float) */
#define F_0_AT_8042BBEC                0x8042BBECu /* 0.0 (float) */
#define F_0_AT_8042BC14                0x8042BC14u /* 0.0 (float) */
#define F_0_AT_8042BC28                0x8042BC28u /* 0.0 (float) */
#define F_0_AT_8042C040                0x8042C040u /* 0.0 (float) */
#define F_0_AT_8042CC88                0x8042CC88u /* 0.0 (float) */
#define F_1                            0x8042BAC4u /* 1.0 (float) */
#define F_10                           0x8042BB6Cu /* 10.0 (float) */
#define F_12                           0x8042BB88u /* 12.0 (float) */
#define F_16                           0x8042BAC8u /* 16.0 (float) */
#define F_16_AT_8042BAFC               0x8042BAFCu /* 16.0 (float) */
#define F_1_25                         0x8042BB74u /* 1.25 (float) */
#define F_1_5                          0x8042BAB0u /* 1.5 (float) */
#define F_1_AT_8042BB28                0x8042BB28u /* 1.0 (float) */
#define F_1_AT_8042BBF8                0x8042BBF8u /* 1.0 (float) */
#define F_1e09                         0x8042BB38u /* 1000000000.0 (float) */
#define F_2                            0x8042BB40u /* 2.0 (float) */
#define F_2160                         0x8042BC18u /* 2160.0 (float) */
#define F_24                           0x8042CC8Cu /* 24.0 (float) */
#define F_2_AT_8042BC00                0x8042BC00u /* 2.0 (float) */
#define F_4                            0x8042BB54u /* 4.0 (float) */
#define F_40                           0x8042BB68u /* 40.0 (float) */
#define F_400                          0x8042BB98u /* 400.0 (float) */
#define F_500                          0x8042BBB0u /* 500.0 (float) */
#define F_6500                         0x8042BB80u /* 6500.0 (float) */
#define F_65536                        0x8042BBF0u /* 65536.0 (float) */
#define F_7300                         0x8042BC2Cu /* 7300.0 (float) */
#define F_8                            0x8042BAE0u /* 8.0 (float) */
#define F_8_AT_8042BBA0                0x8042BBA0u /* 8.0 (float) */
#define F_9                            0x8042BB84u /* 9.0 (float) */
#define F_M0_5                         0x8042BAACu /* -0.5 (float) */
#define F_M1                           0x8042BBE8u /* -1.0 (float) */
#define F_M1_AT_8042BC10               0x8042BC10u /* -1.0 (float) */
#define F_M30                          0x8042BC1Cu /* -30.0 (float) */
#define F_M3000                        0x8042BBB4u /* -3000.0 (float) */
#define F_M3100                        0x8042BB9Cu /* -3100.0 (float) */
#define F_M478                         0x8042BC20u /* -478.0 (float) */
#define F_M7                           0x8042BB70u /* -7.0 (float) */
#define F_M8000                        0x8042BB94u /* -8000.0 (float) */
#define HI_43300000                    0x43300000u /* (an address's high half, lis) */
#define HI_80070000                    0x80070000u /* (an address's high half, lis) */
#define MHEAP_DYLINKHEAP               0x8042A454u /* mHeap::dylinkHeap */
#define MHEAP_GAMEHEAPS                0x80377C48u /* mHeap::gameHeaps */
#define MVIDEO_M_VIDEO                 0x8042A480u /* mVideo::m_video */
#define SNDAUDIOMGR_SINSTANCE          0x8042A488u /* SndAudioMgr::sInstance */
#define SNDSCENEMGR_SINSTANCE          0x8042A4A8u /* SndSceneMgr::sInstance */
#define STR_80309890                   0x80309890u /* "daLightBase_c::StateID_SearchID" */
#define STR_803098B0                   0x803098B0u /* "daLightBase_c::StateID_Move" */
#define STR_80309B90                   0x80309B90u /* "daRotObjsBase_c::StateID_Search" */
#define STR_80309BB0                   0x80309BB0u /* "daRotObjsBase_c::StateID_Move" */
#define STR_80309C38                   0x80309C38u /* "obj_dokan_A" */
#define STR_80309C78                   0x80309C78u /* "g3d/obj_dokan.brres" */
#define STR_80309C8C                   0x80309C8Cu /* "obj_dokan" */
#define STR_80309ED4                   0x80309ED4u /* "daSpinChildBase_c::StateID_SearchID" */
#define STR_80309EF8                   0x80309EF8u /* "daSpinChildBase_c::StateID_Move" */
#define STR_80309F5C                   0x80309F5Cu /* "Wm_en_burst_s" */
#define STR_8030EED8                   0x8030EED8u /* "dActorState_c::StateID_Gegneric" */
#define STR_8030EEF8                   0x8030EEF8u /* "dActorMultiState_c::StateID_GegnericMulti" */
#define STR_80310E00                   0x80310E00u /* "course/course%d.bin" */
#define STR_80310E14                   0x80310E14u /* "%02d-%02d" */
#define STR_80310E84                   0x80310E84u /* "/WIIMJ2DNP.str" */
#define STR_80310EC8                   0x80310EC8u /* "d_profile" */
#define STR_80427A08                   0x80427A08u /* "/rels" */

/* ================================================================== 800613B0-80061D50: light */
/* daLightBase_c (the light-mask actors' base: the light's position follows a parent actor, mode 0-3 at
 * +0x3E4; by use) */

/* 0x800613B0: uses dStateBase_c::mNoState */
static void light_613b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800613C0: calls fBase_c::search */
static void light_613c0(GM_CTX) {
    I2_FN(0x800613C0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 489;
        BL(0x800613FCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 28) & 0xFu;
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x80061420: calls fBase_c::search */
static void light_61420(GM_CTX) {
    I2_FN(0x80061420u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 448;
        BL(0x8006145Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 8) & 0xFFu;
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x80061480: calls fBase_c::search */
static void light_61480(GM_CTX) {
    I2_FN(0x80061480u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x800614B8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x800614E0: calls fBase_c::search */
static void light_614e0(GM_CTX) {
    I2_FN(0x800614E0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x80061518u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x80061540: calls fn_800613C0, fn_80061420, fn_80061480, fn_800614E0 */
static void light_61540(GM_CTX) {
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(4);
        hle_fn_800613C0(ctx, base);                  /* (a tail call: b) */
        return;
    }
    if (CMPU(R(3), 0x1u) == 0) {
        R(3) = R(4);
        hle_fn_80061420(ctx, base);                  /* (a tail call: b) */
        return;
    }
    if (CMPU(R(3), 0x2u) == 0) {
        R(3) = R(4);
        hle_fn_80061480(ctx, base);                  /* (a tail call: b) */
        return;
    }
    if (CMPU(R(3), 0x3u) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(4);
    hle_fn_800614E0(ctx, base);                  /* (a tail call: b) */
}

/* 0x80061590: calls dBaseActor_c::getCenterPos */
static void light_61590(GM_CTX) {
    I2_FN(0x80061590u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 996);
    R(0) = gm_u32(R(4));
    gm_set_u32(R(3) + 976, R(0));
    if (CMPS(R(5), 0) != 0) {
        if (CMPU(R(5), 0x1u) != 0) {
            R(0) = R(5) - 2;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(4) = R(30);
                R(3) = R(1) + 32;
                BL(0x80061644u, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, R(1) + 40);
                LFS(0, R(31) + 180);
                LFS(3, R(1) + 36);
                FS(4, F(1) - F(0));
                LFS(2, R(31) + 176);
                LFS(1, R(1) + 32);
                LFS(0, R(31) + 172);
                FS(2, F(3) - F(2));
                STFS(R(1) + 16, 4);
                FS(0, F(1) - F(0));
                STFS(R(1) + 12, 2);
                STFS(R(1) + 8, 0);
                STFS(R(30) + 980, 0);
                STFS(R(30) + 984, 2);
                STFS(R(30) + 988, 4);
            }
        } else {
            LFS(2, R(3) + 172);
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 180);
            STFS(R(3) + 980, 2);
            STFS(R(3) + 984, 1);
            STFS(R(3) + 988, 0);
            R(0) = gm_u8(R(4) + 1441);
            gm_set_u8(R(3) + 997, R(0));
        }
    } else {
        LFS(3, R(3) + 180);
        LFS(0, R(4) + 1012);
        LFS(2, R(3) + 176);
        FS(3, F(3) - F(0));
        LFS(1, R(4) + 1008);
        LFS(0, R(4) + 1004);
        FS(2, F(2) - F(1));
        LFS(1, R(3) + 172);
        STFS(R(1) + 28, 3);
        FS(0, F(1) - F(0));
        STFS(R(1) + 24, 2);
        STFS(R(1) + 20, 0);
        STFS(R(3) + 980, 0);
        STFS(R(3) + 984, 2);
        STFS(R(3) + 988, 3);
    }
}

/* 0x800616A0: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx */
static void light_616a0(GM_CTX) {
    I2_FN(0x800616A0u);
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 996);
    if (CMPS(R(5), 0) != 0) {
        if (CMPU(R(5), 0x1u) != 0) {
            R(0) = R(5) - 2;
            if (CMPU(R(0), 0x1u) <= 0) {
                LFS(0, R(4) + 180);
                R(5) = R(1) + 10;
                LFS(1, R(4) + 176);
                LFS(2, R(4) + 172);
                NV_R(31, (int16_t)gm_u16(R(4) + 260));
                STFS(R(1) + 24, 2);
                NV_R(31, R(31) + 16384);
                gm_set_u16(R(3) + 992, R(31));
                gm_set_u16(R(1) + 10, R(31));
                STFS(R(1) + 28, 1);
                STFS(R(1) + 32, 0);
                psq_l(ctx, base, 1, R(5), 1, 3);
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8006178Cu, hle_CosFIdx__Q24nw4r4mathFf);
                gm_set_u16(R(1) + 8, R(31));
                R(3) = R(1) + 8;
                FMR(31, 1);
                psq_l(ctx, base, 1, R(3), 1, 3);
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x800617A8u, hle_SinFIdx__Q24nw4r4mathFf);
                LFS(2, R(30) + 980);
                LFS(5, R(30) + 984);
                FS(8, F(2) * F(31));
                LFS(7, R(1) + 24);
                FS(0, F(5) * F(1));
                LFS(4, R(1) + 28);
                FS(6, F(2) * F(1));
                LFS(1, R(30) + 180);
                FS(5, F(5) * F(31));
                LFS(3, R(30) + 208);
                FS(8, F(8) - F(0));
                LFS(0, R(30) + 216);
                LFS(2, R(30) + 212);
                FS(5, F(6) + F(5));
                FS(0, F(1) - F(0));
                FS(6, F(7) + F(8));
                FS(4, F(4) + F(5));
                STFS(R(30) + 180, 0);
                FS(1, F(6) - F(3));
                FS(0, F(4) - F(2));
                STFS(R(30) + 172, 1);
                STFS(R(30) + 176, 0);
            }
        } else {
            R(0) = gm_u8(R(3) + 997);
            LFS(1, R(4) + 1316);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(3) + 984);
                FS(0, F(0) + F(1));
                STFS(R(3) + 176, 0);
            } else {
                LFS(0, R(3) + 980);
                FS(0, F(0) + F(1));
                STFS(R(3) + 172, 0);
            }
        }
    } else {
        LFS(3, R(4) + 180);
        LFS(1, R(3) + 988);
        LFS(2, R(4) + 176);
        FS(3, F(3) + F(1));
        LFS(0, R(3) + 984);
        LFS(1, R(4) + 172);
        FS(2, F(2) + F(0));
        LFS(0, R(3) + 980);
        STFS(R(1) + 20, 3);
        FS(0, F(1) + F(0));
        STFS(R(1) + 16, 2);
        STFS(R(1) + 12, 0);
        STFS(R(3) + 172, 0);
        STFS(R(3) + 176, 2);
        STFS(R(3) + 180, 3);
    }
}

/* 0x80061820: uses dSwitchFlagMng_c::m_instance */
static void light_61820(GM_CTX) {
    R(7) = gm_u32(R(3) + 4);
    R(0) = 0;
    R(4) = -1;
    gm_set_u32(R(3) + 976, R(0));
    R(5) = rotl32(R(7), 20) & 0x3u;
    R(0) = R(5) - 1;
    gm_set_u8(R(3) + 998, R(5));
    gm_set_u8(R(3) + 999, R(4));
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 994, R(0));
    } else {
        R(4) = D_80429D18;
        R(0) = gm_u8(R(4) + 1);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
            R(0) = gm_u32(D_80429D20);
            R(5) = gm_u32(R(4));
            R(6) = gm_u32(R(4) + 4);
            R(4) = gm_u32(D_80429D24);
            R(0) = R(5) & R(0);
            R(4) = R(6) & R(4);
            R(0) = R(4) | R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(3) + 994, R(0));
                R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
                R(0) = gm_u8(R(4) + 1736);
                gm_set_u8(R(3) + 999, R(0));
            }
        }
    }
    R(0) = rotl32(R(7), 24) & 0x3u;
    gm_set_u8(R(3) + 995, R(7));
    gm_set_u8(R(3) + 996, R(0));
    R(3) = 1;
}

/* 0x800618B0: calls virtual calls */
static void light_618b0(GM_CTX) {
    I2_FN(0x800618B0u);
    R(0) = gm_u8(R(3) + 994);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x800618D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x800618F0: calls fManager_c::searchBaseByID, fn_800616A0 */
static void light_618f0(GM_CTX) {
    I2_FN(0x800618F0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 976);
    BL(0x80061910u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80061928u, hle_fn_800616A0);
    }
    R(3) = R(31);
}

/* 0x80061950: calls fn_80061540, fn_80061590, fn_800616A0 */
static void light_61950(GM_CTX) {
    I2_FN(0x80061950u);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 996);
    R(4) = gm_u8(R(30) + 995);
    BL(0x80061974u, hle_fn_80061540);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8006198Cu, hle_fn_80061590);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80061998u, hle_fn_800616A0);
    }
    R(3) = R(31);
}

/* 0x800619C0: uses dSwitchFlagMng_c::m_instance */
static void light_619c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 998);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
        R(0) = gm_u32(R(3) + 856);
        R(5) = gm_u32(R(4));
        R(6) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(3) + 860);
        R(0) = R(5) & R(0);
        R(4) = R(6) & R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) return;
        R(0) = 1;
        gm_set_u8(R(3) + 994, R(0));
        R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
        R(0) = gm_u8(R(4) + 1736);
        gm_set_u8(R(3) + 999, R(0));
        return;
    }
    if (CMPU(R(0), 0x2u) != 0) return;
    R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
    R(0) = gm_u32(R(3) + 856);
    R(5) = gm_u32(R(4));
    R(6) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(3) + 860);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(0) = -1;
        gm_set_u8(R(3) + 994, R(4));
        gm_set_u8(R(3) + 999, R(0));
        return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 994, R(0));
    R(4) = gm_u32(DSWITCHFLAGMNG_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 1736);
    gm_set_u8(R(3) + 999, R(0));
}

/* 0x80061A60: a leaf (its arguments' fields only) */
static void light_61a60(GM_CTX) {

}

/* 0x80061A70: a leaf (its arguments' fields only) */
static void light_61a70(GM_CTX) {

}

/* 0x80061A80: calls fn_80061950, virtual calls */
static void light_61a80(GM_CTX) {
    I2_FN(0x80061A80u);
    NV_R(31, R(3));
    BL(0x80061A98u, hle_fn_80061950);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(4) = GM_HA(D_80355D0C);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355D0C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80061ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80061AD0: a leaf (its arguments' fields only) */
static void light_61ad0(GM_CTX) {

}

/* 0x80061AE0: a leaf (its arguments' fields only) */
static void light_61ae0(GM_CTX) {

}

/* 0x80061AF0: calls fn_800619C0 */
static void light_61af0(GM_CTX) {
    hle_fn_800619C0(ctx, base);                  /* (a tail call: b) */
}

/* 0x80061B00: calls dActorState_c::__dt, fBase_c::operator */
static void light_61b00(GM_CTX) {
    I2_FN(0x80061B00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x80061B2Cu, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80061B3Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80061B60: calls sStateID_c::sStateID_c, __register_global_object, fn_800613B0; uses "daLightBase_c::StateID_SearchID", "daLightBase_c::StateID_Move" */
static void light_61b60(GM_CTX) {
    I2_FN(0x80061B60u);
    NV_R(31, D_80309758);
    NV_R(30, GM_HA(D_80355CC0));
    R(3) = D_80309848;
    R(6) = D_80309854;
    R(5) = D_80309860;
    NV_R(30, D_80355CC0);
    R(4) = STR_80309890;
    NV_R(28, gm_u32(D_80309758 + 0xF0));
    R(12) = gm_u32(D_80309848 + 0x4);
    R(11) = gm_u32(D_80309848 + 0x8);
    R(3) = D_80355CD0;
    R(10) = gm_u32(D_80309758 + 0xFC);
    R(9) = gm_u32(D_80309854 + 0x4);
    R(8) = gm_u32(D_80309854 + 0x8);
    R(7) = gm_u32(D_80309758 + 0x108);
    R(6) = gm_u32(D_80309860 + 0x4);
    R(0) = gm_u32(D_80309860 + 0x8);
    gm_set_u32(R(1) + 44, R(28));
    gm_set_u32(R(1) + 48, R(12));
    gm_set_u32(R(1) + 52, R(11));
    gm_set_u32(R(1) + 56, R(10));
    gm_set_u32(R(1) + 60, R(9));
    gm_set_u32(R(1) + 64, R(8));
    gm_set_u32(R(1) + 68, R(7));
    gm_set_u32(R(1) + 72, R(6));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x80061BECu, hle___ct__12dStateBase_cFPCc);
    NV_R(29, GM_HA(D_80309900));
    R(3) = D_80355CD0;
    NV_R(28, gm_u32(R(1) + 68));
    NV_R(29, D_80309900);
    R(12) = gm_u32(R(1) + 72);
    R(4) = GM_HA(FN_80061D50);
    R(11) = gm_u32(R(1) + 76);
    R(4) = FN_80061D50;
    R(10) = gm_u32(R(1) + 56);
    R(5) = D_80355CC0;
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(D_80355CC0 + 0x10, R(29));
    gm_set_u32(D_80355CD0 + 0xC, R(28));
    gm_set_u32(D_80355CD0 + 0x10, R(12));
    gm_set_u32(D_80355CD0 + 0x14, R(11));
    gm_set_u32(D_80355CD0 + 0x18, R(10));
    gm_set_u32(D_80355CD0 + 0x1C, R(9));
    gm_set_u32(D_80355CD0 + 0x20, R(8));
    gm_set_u32(D_80355CD0 + 0x24, R(7));
    gm_set_u32(D_80355CD0 + 0x28, R(6));
    gm_set_u32(D_80355CD0 + 0x2C, R(0));
    BL(0x80061C54u, __register_global_object_802DC780);
    R(5) = D_8030986C;
    R(4) = D_80309878;
    R(3) = D_80309884;
    R(11) = gm_u32(D_80309758 + 0x114);
    R(10) = gm_u32(D_8030986C + 0x4);
    NV_R(29, STR_803098B0);
    R(9) = gm_u32(D_8030986C + 0x8);
    R(8) = gm_u32(D_80309758 + 0x120);
    R(7) = gm_u32(D_80309878 + 0x4);
    R(6) = gm_u32(D_80309878 + 0x8);
    R(5) = gm_u32(D_80309758 + 0x12C);
    R(4) = gm_u32(D_80309884 + 0x4);
    R(0) = gm_u32(D_80309884 + 0x8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x80061CB0u, hle_fn_800613B0);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = D_80355D0C;
    BL(0x80061CC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355D0C;
    NV_R(29, gm_u32(R(1) + 32));
    NV_R(31, gm_u32(R(1) + 36));
    R(6) = GM_HA(D_803098CC);
    R(12) = gm_u32(R(1) + 40);
    R(6) = D_803098CC;
    R(11) = gm_u32(R(1) + 20);
    R(4) = GM_HA(FN_80061DB0);
    R(10) = gm_u32(R(1) + 24);
    R(4) = FN_80061DB0;
    R(9) = gm_u32(R(1) + 28);
    R(5) = D_80355D00;
    R(8) = gm_u32(R(1) + 8);
    R(7) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(D_80355D0C + 0xC, R(29));
    gm_set_u32(D_80355D0C + 0x10, R(31));
    gm_set_u32(D_80355D0C + 0x14, R(12));
    gm_set_u32(D_80355D0C + 0x18, R(11));
    gm_set_u32(D_80355D0C + 0x1C, R(10));
    gm_set_u32(D_80355D0C + 0x20, R(9));
    gm_set_u32(D_80355D0C + 0x24, R(8));
    gm_set_u32(D_80355D0C + 0x28, R(7));
    gm_set_u32(D_80355D0C + 0x2C, R(0));
    gm_set_u32(D_80355CC0 + 0x4C, R(6));
    gm_set_u32(D_80355D0C + 0x30, R(28));
    BL(0x80061D2Cu, __register_global_object_802DC780);
}

/* ================================================================== 80061D50-80062B60: rotobj */
/* daRotObjsBase_c (the rotating objects' base; its state-ID template copies stay in gm_state_ids.c) */

/* 0x800620F0: calls fn_80062600 */
static void rotobj_620f0(GM_CTX) {
    I2_FN(0x800620F0u);
    LFS(3, F_0_5);
    cr_fcmp(ctx, 0, F(1), F(2));
    LFS(0, F_M0_5);
    FS(5, F(3) * F(1));
    LFS(4, R(3) + 172);
    FS(3, F(0) * F(2));
    LFS(0, R(3) + 176);
    FS(4, F(4) + F(5));
    FS(0, F(0) + F(3));
    STFS(R(3) + 172, 4);
    STFS(R(3) + 176, 0);
    if (!CR_BIT(ctx, 1)) {
        FMR(7, 2);
    } else {
        FMR(7, 1);
    }
    ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(4, F_0_5);
    ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(6, F_1_5);
    FS(2, F(4) * F(2));
    LFS(5, F_0);
    FS(6, F(7) * F(6));
    R(5) = R(3) + 1232;
    FS(3, F(4) * F(3));
    STFS(R(3) + 800, 5);
    FS(1, F(4) * F(1));
    R(6) = R(5);
    FS(0, F(4) * F(0));
    STFS(R(3) + 804, 5);
    R(4) = R(3) + 1004;
    STFS(R(3) + 792, 6);
    STFS(R(3) + 796, 6);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    STFS(R(3) + 1232, 3);
    STFS(R(3) + 1236, 2);
    STFS(R(1) + 8, 1);
    STFS(R(1) + 12, 0);
    STFS(R(3) + 1240, 1);
    STFS(R(3) + 1244, 0);
    BL(0x800621A0u, hle_fn_80062600);
}

/* 0x800621B0: a leaf (its arguments' fields only) */
static void rotobj_621b0(GM_CTX) {
    R(3) = 0;
}

/* 0x800621C0: calls __destroy_arr, dActorState_c::__dt, fBase_c::operator */
static void rotobj_621c0(GM_CTX) {
    I2_FN(0x800621C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(FN_80062260);
        R(5) = 16;
        R(4) = FN_80062260;
        R(6) = 1;
        R(3) = R(3) + 1232;
        BL(0x800621FCu, __destroy_arr_802DCA98);
        R(4) = GM_HA(FN_8007F810);
        R(3) = R(30) + 1004;
        R(4) = FN_8007F810;
        R(5) = 228;
        R(6) = 1;
        BL(0x80062214u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80062228u, hle___dt__13dActorState_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80062238u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80062260: calls __dl__FPv */
static void rotobj_62260(GM_CTX) {
    I2_FN(0x80062260u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80062288u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x800622A0: calls dActorState_c::__dt, fBase_c::operator */
static void rotobj_622a0(GM_CTX) {
    I2_FN(0x800622A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x800622CCu, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800622DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80062300: uses dStateBase_c::mNoState */
static void rotobj_62300(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80062310: uses dStateBase_c::mNoState */
static void rotobj_62310(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80062320: calls fBase_c::search */
static void rotobj_62320(GM_CTX) {
    I2_FN(0x80062320u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x80062358u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x80062380: calls fBase_c::search */
static void rotobj_62380(GM_CTX) {
    I2_FN(0x80062380u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x800623B8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x800623E0: calls fn_80062320, fn_80062380 */
static void rotobj_623e0(GM_CTX) {
    I2_FN(0x800623E0u);
    NV_R(31, R(3));
    BL(0x800623F8u, hle_fn_80062320);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x8006240Cu, hle_fn_80062380);
    }
}

/* 0x80062420: a leaf (its arguments' fields only) */
static void rotobj_62420(GM_CTX) {
    LFS(3, R(3) + 176);
    LFS(2, R(4) + 176);
    LFS(1, R(3) + 172);
    LFS(0, R(4) + 172);
    FS(2, F(3) - F(2));
    R(0) = gm_u32(R(4));
    FS(0, F(1) - F(0));
    gm_set_u32(R(3) + 984, R(0));
    STFS(R(3) + 976, 0);
    STFS(R(3) + 980, 2);
}

/* 0x80062450: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx */
static void rotobj_62450(GM_CTX) {
    I2_FN(0x80062450u);
    R(5) = R(1) + 10;
    NV_R(31, (int16_t)gm_u16(R(4) + 260));
    NV_R(30, R(4));
    NV_R(31, R(31) + 16384);
    NV_R(29, R(3));
    gm_set_u16(R(3) + 260, R(31));
    gm_set_u16(R(1) + 10, R(31));
    psq_l(ctx, base, 1, R(5), 1, 3);
    LFS(0, F_0_00390625_AT_8042BAB8);
    FS(1, F(0) * F(1));
    BL(0x8006249Cu, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(R(1) + 8, R(31));
    R(3) = R(1) + 8;
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_AT_8042BAB8);
    FS(1, F(0) * F(1));
    BL(0x800624B8u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 976);
    LFS(6, R(29) + 980);
    FS(5, F(2) * F(31));
    LFS(3, R(30) + 172);
    FS(4, F(6) * F(1));
    LFS(0, R(30) + 176);
    FS(2, F(2) * F(1));
    FS(1, F(6) * F(31));
    FS(4, F(5) - F(4));
    FS(1, F(2) + F(1));
    FS(2, F(3) + F(4));
    FS(0, F(0) + F(1));
    STFS(R(29) + 172, 2);
    STFS(R(29) + 176, 0);
}

/* 0x80062520: calls fn_800623E0, fn_80062420, fn_80062450, virtual calls */
static void rotobj_62520(GM_CTX) {
    I2_FN(0x80062520u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80062540u, hle_fn_800623E0);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80062558u, hle_fn_80062420);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80062564u, hle_fn_80062450);
        R(12) = gm_u32(R(30) + 916);
        R(4) = GM_HA(D_80355D8C);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355D8C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80062580u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800625A0: calls fManager_c::searchBaseByID, fn_80062450 */
static void rotobj_625a0(GM_CTX) {
    I2_FN(0x800625A0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 984);
    BL(0x800625C0u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800625D8u, hle_fn_80062450);
    }
    R(3) = R(31);
}

/* 0x80062600: a leaf (its arguments' fields only) */
static void rotobj_62600(GM_CTX) {
    gm_set_u32(R(3) + 988, R(4));
    gm_set_u32(R(3) + 992, R(5));
    gm_set_u32(R(3) + 996, R(6));
}

/* 0x80062610: calls virtual calls, fn_80062520 */
static void rotobj_62610(GM_CTX) {
    I2_FN(0x80062610u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(R(31) + 4);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = R(31);
        R(4) = R(5) & 0xFFu;
        gm_set_u8(R(31) + 1000, R(5));
        BL(0x80062660u, hle_fn_80062520);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(4) = GM_HA(D_80355D4C);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80355D4C;
            ctx->ctr = R(12);
            { ctx->lr = 0x80062684u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x800626A0: calls virtual calls, fn_800625A0, dActor_c::deleteActor */
static void rotobj_626a0(GM_CTX) {
    I2_FN(0x800626A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x800626C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 984);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80062718u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 232);
            ctx->ctr = R(12);
            { ctx->lr = 0x8006272Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
        } else {
            R(3) = R(31);
            BL(0x800626E8u, hle_fn_800625A0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80062718u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 232);
                ctx->ctr = R(12);
                { ctx->lr = 0x8006272Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
            } else {
                R(3) = R(31);
                R(4) = 1;
                BL(0x800626FCu, hle_Delete__13dStageActor_cFUc);
                R(3) = 1;
            }
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80062750: calls dActor_c::preDraw */
static void rotobj_62750(GM_CTX) {
    I2_FN(0x80062750u);
    NV_R(31, R(3));
    BL(0x80062768u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 984);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x800627A0: calls dBg_ctr_c::release */
static void rotobj_627a0(GM_CTX) {
    I2_FN(0x800627A0u);
    R(0) = gm_u32(R(3) + 984);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, gm_u32(R(3) + 988));
        NV_R(30, gm_u32(R(3) + 992));
        for (;;) {
            R(3) = R(31);
            BL(0x800627D0u, hle_release__9dBg_ctr_cFv);
            NV_R(31, R(31) + 228);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 1;
}

/* 0x80062800: calls dActor_c::ActorScrOutCheck */
static void rotobj_62800(GM_CTX) {
    R(4) = 0;
    hle_checkZoneBoundaries__13dStageActor_cFUi(ctx, base);                  /* (a tail call: b) */
}

/* 0x80062810: a leaf (its arguments' fields only) */
static void rotobj_62810(GM_CTX) {

}

/* 0x80062820: a leaf (its arguments' fields only) */
static void rotobj_62820(GM_CTX) {

}

/* 0x80062830: a leaf (its arguments' fields only) */
static void rotobj_62830(GM_CTX) {

}

/* 0x80062840: calls fn_80062520 */
static void rotobj_62840(GM_CTX) {
    R(4) = gm_u8(R(3) + 1000);
    hle_fn_80062520(ctx, base);                  /* (a tail call: b) */
}

/* 0x80062850: calls fn_8007FAD0, dBg_ctr_c::entry */
static void rotobj_62850(GM_CTX) {
    I2_FN(0x80062850u);
    R(11) = R(1) + 64;
    R(0) = gm_u32(R(3) + 984);
    NV_R(26, R(3));
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, gm_u32(R(3) + 996));
        NV_R(31, 1);
        NV_R(28, gm_u32(R(3) + 988));
        NV_R(30, 0);
        NV_R(27, gm_u32(R(3) + 992));
        for (;;) {
            LFS(0, R(29) + 4);
            R(3) = R(28);
            LFS(1, R(29));
            R(4) = R(26);
            STFS(R(1) + 24, 1);
            R(5) = R(1) + 24;
            R(6) = R(1) + 16;
            R(7) = 0;
            STFS(R(1) + 28, 0);
            R(8) = 0;
            R(9) = 0;
            R(10) = 3;
            LFS(0, R(29) + 12);
            LFS(1, R(29) + 8);
            STFS(R(1) + 16, 1);
            STFS(R(1) + 20, 0);
            gm_set_u32(R(1) + 8, R(30));
            gm_set_u32(R(1) + 12, R(30));
            BL(0x800628D4u, hle_fn_8007FAD0);
            gm_set_u32(R(28) + 208, R(31));
            R(3) = R(28);
            BL(0x800628E0u, hle_entry__9dBg_ctr_cFv);
            NV_R(28, R(28) + 228);
            NV_R(29, R(29) + 16);
            if (CMPU(R(28), R(27)) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = R(1) + 64;
}

/* 0x80062910: a leaf (its arguments' fields only) */
static void rotobj_62910(GM_CTX) {

}

/* 0x80062920: calls dBg_ctr_c::calc */
static void rotobj_62920(GM_CTX) {
    I2_FN(0x80062920u);
    R(0) = gm_u32(R(3) + 984);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, gm_u32(R(3) + 988));
        NV_R(30, gm_u32(R(3) + 992));
        for (;;) {
            R(3) = R(31);
            BL(0x80062950u, hle_calc__9dBg_ctr_cFv);
            NV_R(31, R(31) + 228);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x80062980: calls fn_80062300, sStateID_c::sStateID_c, __register_global_object, fn_80062310; uses "daRotObjsBase_c::StateID_Search", "daRotObjsBase_c::StateID_Move" */
static void rotobj_62980(GM_CTX) {
    I2_FN(0x80062980u);
    R(11) = R(1) + 112;
    NV_R(29, GM_HA(D_80309A40));
    NV_R(28, GM_HA(D_80355D40));
    NV_R(29, D_80309A40);
    R(5) = D_80309B44;
    R(11) = gm_u32(D_80309A40 + 0x104);
    R(4) = D_80309B50;
    R(3) = D_80309B5C;
    R(10) = gm_u32(D_80309B44 + 0x4);
    NV_R(28, D_80355D40);
    R(9) = gm_u32(D_80309B44 + 0x8);
    NV_R(27, STR_80309B90);
    R(8) = gm_u32(D_80309A40 + 0x110);
    R(7) = gm_u32(D_80309B50 + 0x4);
    R(6) = gm_u32(D_80309B50 + 0x8);
    R(5) = gm_u32(D_80309A40 + 0x11C);
    R(4) = gm_u32(D_80309B5C + 0x4);
    R(0) = gm_u32(D_80309B5C + 0x8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x80062A00u, hle_fn_80062300);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = D_80355D4C;
    BL(0x80062A10u, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355D4C;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    NV_R(30, GM_HA(D_80309BD0));
    R(11) = gm_u32(R(1) + 76);
    NV_R(30, D_80309BD0);
    R(10) = gm_u32(R(1) + 56);
    NV_R(31, GM_HA(FN_80062BC0));
    R(9) = gm_u32(R(1) + 60);
    R(4) = FN_80062BC0;
    R(8) = gm_u32(R(1) + 64);
    R(5) = D_80355D40;
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(D_80355D4C + 0xC, R(27));
    gm_set_u32(D_80355D4C + 0x10, R(12));
    gm_set_u32(D_80355D4C + 0x14, R(11));
    gm_set_u32(D_80355D4C + 0x18, R(10));
    gm_set_u32(D_80355D4C + 0x1C, R(9));
    gm_set_u32(D_80355D4C + 0x20, R(8));
    gm_set_u32(D_80355D4C + 0x24, R(7));
    gm_set_u32(D_80355D4C + 0x28, R(6));
    gm_set_u32(D_80355D4C + 0x2C, R(0));
    gm_set_u32(D_80355D40 + 0xC, R(30));
    gm_set_u32(D_80355D4C + 0x30, R(26));
    BL(0x80062A7Cu, __register_global_object_802DC780);
    R(5) = D_80309B68;
    R(4) = D_80309B74;
    R(3) = D_80309B80;
    R(11) = gm_u32(D_80309A40 + 0x128);
    R(10) = gm_u32(D_80309B68 + 0x4);
    NV_R(27, STR_80309BB0);
    R(9) = gm_u32(D_80309B68 + 0x8);
    R(8) = gm_u32(D_80309A40 + 0x134);
    R(7) = gm_u32(D_80309B74 + 0x4);
    R(6) = gm_u32(D_80309B74 + 0x8);
    R(5) = gm_u32(D_80309A40 + 0x140);
    R(4) = gm_u32(D_80309B80 + 0x4);
    R(0) = gm_u32(D_80309B80 + 0x8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x80062AD8u, hle_fn_80062310);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = D_80355D8C;
    BL(0x80062AE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355D8C;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = FN_80062BC0;
    R(11) = gm_u32(R(1) + 40);
    R(5) = D_80355D80;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(D_80355D8C + 0xC, R(27));
    gm_set_u32(D_80355D8C + 0x10, R(12));
    gm_set_u32(D_80355D8C + 0x14, R(11));
    gm_set_u32(D_80355D8C + 0x18, R(10));
    gm_set_u32(D_80355D8C + 0x1C, R(9));
    gm_set_u32(D_80355D8C + 0x20, R(8));
    gm_set_u32(D_80355D8C + 0x24, R(7));
    gm_set_u32(D_80355D8C + 0x28, R(6));
    gm_set_u32(D_80355D8C + 0x2C, R(0));
    gm_set_u32(D_80355D40 + 0x4C, R(30));
    gm_set_u32(D_80355D8C + 0x30, R(29));
    BL(0x80062B48u, __register_global_object_802DC780);
    R(11) = R(1) + 112;
}

/* ================================================================== 80062B60-80063E00: spinchild */
/* daSpinChildBase_c (the spinning platforms' children; template copies in gm_state_ids.c) */

/* 0x80062F00: calls fn_800630B0, virtual calls, dBg_ctr_c::entry, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; uses dAudio::g_pSndObjMap */
static void spinchild_62f00(GM_CTX) {
    I2_FN(0x80062F00u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(4) = rotl32(R(0), 28) & 0x3u;
    R(0) = rotl32(R(0), 24) & 0x3u;
    gm_set_u32(R(3) + 1600, R(4));
    gm_set_u32(R(3) + 1596, R(0));
    BL(0x80062F30u, hle_fn_800630B0);
    R(5) = gm_u32(R(30) + 4);
    R(4) = HI_43300000;
    LFS(3, F_1);
    R(3) = R(30);
    R(0) = rotl32(R(5), 16) & 0xFFu;
    gm_set_u32(R(1) + 20, R(0));
    R(0) = R(5) & 0x3u;
    ctx->f[2].u = ld64(base, D_4_50359963e15);
    gm_set_u32(R(1) + 16, R(4));
    LFS(0, F_16);
    ctx->f[1].u = ld64(base, R(1) + 16);
    STFS(R(30) + 220, 3);
    FS(1, F(1) - F(2));
    STFS(R(30) + 224, 3);
    FS(0, F(0) * F(1));
    STFS(R(30) + 228, 3);
    STFS(R(30) + 1604, 0);
    gm_set_u8(R(30) + 909, R(0));
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 232);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 216);
    ctx->ctr = R(12);
    { ctx->lr = 0x80062FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1368;
    BL(0x80062FE0u, hle_entry__9dBg_ctr_cFv);
    R(0) = gm_u32(R(30) + 1600);
    R(3) = (int16_t)gm_u16(R(30) + 260);
    gm_set_u16(R(30) + 1616, R(3));
    if (CMPS(R(0), 2) != 0) {
        gm_set_u16(R(30) + 1618, R(3));
    } else {
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        gm_set_u16(R(30) + 1618, R(0));
    }
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = R(1) + 8;
    R(4) = R(30) + 172;
    BL(0x80063018u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 1806;
    R(6) = 0;
    BL(0x8006302Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(3, F_0_AT_8042BACC);
    R(3) = 1;
    LFS(2, R(30) + 172);
    LFS(1, R(30) + 176);
    LFS(0, R(30) + 180);
    STFS(R(30) + 232, 3);
    STFS(R(30) + 236, 3);
    STFS(R(30) + 240, 3);
    STFS(R(30) + 1356, 2);
    STFS(R(30) + 1360, 1);
    STFS(R(30) + 1364, 0);
}

/* 0x80063070: a leaf (its arguments' fields only) */
static void spinchild_63070(GM_CTX) {

}

/* 0x80063080: a leaf (its arguments' fields only) */
static void spinchild_63080(GM_CTX) {

}

/* 0x80063090: a leaf (its arguments' fields only) */
static void spinchild_63090(GM_CTX) {
    LFS(1, F_16);
    LFS(0, R(3) + 1612);
    STFS(R(3) + 1608, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) return;
    STFS(R(3) + 1608, 0);
}

/* 0x800630B0: calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, dActor_c::setSoftLight_MapObj, dHeapAllocator_c::adjustFrmHeap; uses mHeap::gameHeaps, "obj_dokan_A", DVDClass, "g3d/obj_dokan.brres", "obj_dokan" */
static void spinchild_630b0(GM_CTX) {
    I2_FN(0x800630B0u);
    R(4) = GM_HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(31, STR_80309C38);
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x800630F4u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = STR_80309C78;
    R(4) = STR_80309C8C;
    R(3) = R(3) + 4;
    BL(0x80063108u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(28) + 1600);
    R(4) = D_80309C54;
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80063124u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(28) + 948;
    R(4) = R(1) + 16;
    R(5) = R(28) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80063144u, hle_fn_8016A3A0);
    R(3) = R(28) + 948;
    BL(0x8006314Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    NV_R(30, R(28) + 960);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(28) + 944;
        R(4) = R(31) + 96;
        BL(0x80063160u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(1) + 12, R(3));
        R(3) = R(30);
        R(4) = R(1) + 12;
        R(5) = R(28) + 916;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80063180u, hle_fn_8016A3A0);
        R(3) = R(30);
        BL(0x80063188u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 12);
        if (CMPS(R(29), 32) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(28) + 1600);
    R(4) = R(31) + 52;
    R(3) = R(28) + 944;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800631B0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(1) + 8;
    R(5) = R(28) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800631D0u, hle_fn_8016A3A0);
    R(3) = R(28) + 1344;
    BL(0x800631D8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 916;
    BL(0x800631E0u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80063200: calls fn_800636E0, fBase_c::deleteRequest, virtual calls, dBg_ctr_c::calc */
static void spinchild_63200(GM_CTX) {
    I2_FN(0x80063200u);
    LFS(1, F_0_AT_8042BACC);
    NV_R(31, R(3));
    LFS(0, R(3) + 1608);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80063244u, hle_fn_800636E0);
        R(3) = R(31);
        BL(0x8006324Cu, hle_Delete__7fBase_cFv);
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80063234u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + 1368;
            BL(0x80063258u, hle_calc__9dBg_ctr_cFv);
        } else {
            R(3) = R(31);
            BL(0x80063244u, hle_fn_800636E0);
            R(3) = R(31);
            BL(0x8006324Cu, hle_Delete__7fBase_cFv);
        }
    }
    R(3) = 1;
}

/* 0x80063270: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx, dActor_c::changePosAngle, PSMTXTrans, mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld, virtual calls */
static void spinchild_63270(GM_CTX) {
    I2_FN(0x80063270u);
    R(5) = R(1) + 10;
    NV_R(31, R(3));
    R(4) = (int16_t)gm_u16(R(3) + 260);
    R(0) = R(4) + 16384;
    gm_set_u16(R(1) + 10, R(0));
    psq_l(ctx, base, 1, R(5), 1, 3);
    LFS(0, F_0_00390625_AT_8042BAD8);
    FS(1, F(0) * F(1));
    BL(0x800632E8u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = (int16_t)gm_u16(R(31) + 260);
    R(4) = R(1) + 8;
    FMR(30, 1);
    R(0) = R(3) + 16384;
    gm_set_u16(R(1) + 8, R(0));
    psq_l(ctx, base, 1, R(4), 1, 3);
    LFS(0, F_0_00390625_AT_8042BAD8);
    FS(1, F(0) * F(1));
    BL(0x8006330Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = gm_u32(R(31) + 4);
    R(0) = HI_43300000;
    gm_set_u32(R(1) + 48, R(0));
    FMR(31, 1);
    NV_R(30, rotl32(R(3), 16) & 0xFFu);
    ctx->f[2].u = ld64(base, D_4_50360177e15);
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(R(1) + 52, R(0));
    LFS(3, F_16);
    ctx->f[1].u = ld64(base, R(1) + 48);
    R(3) = R(1) + 32;
    LFS(0, F_0_5_AT_8042BADC);
    R(4) = R(1) + 24;
    FS(4, F(1) - F(2));
    LFS(1, R(31) + 172);
    LFS(2, R(31) + 176);
    R(5) = 1;
    FS(29, F(3) * F(4));
    FS(28, F(0) * F(29));
    FS(29, F(29) - F(3));
    FS(4, F(28) * F(30));
    FS(3, F(28) * F(31));
    FS(0, F(29) - F(28));
    FS(27, F(1) - F(4));
    FS(26, F(2) - F(3));
    FS(1, F(30) * F(0));
    FS(0, F(31) * F(0));
    FS(1, F(27) + F(1));
    FS(0, F(26) + F(0));
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 0);
    LFS(0, R(31) + 180);
    STFS(R(1) + 40, 0);
    R(0) = (int16_t)gm_u16(R(31) + 256);
    gm_set_u16(R(1) + 24, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 258);
    gm_set_u16(R(1) + 26, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(1) + 28, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 1616);
    gm_set_u16(R(1) + 28, R(0));
    BL(0x800633B4u, hle_fn_80064AF0);
    LFS(3, R(1) + 40);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 36);
    LFS(1, R(1) + 32);
    BL(0x800633C8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 28);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 20, R(0));
    R(4) = R(1) + 20;
    BL(0x800633DCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x800633E8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + 220;
    BL(0x800633F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x80063400u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80063414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, F_8);
    NV_R(29, R(31) + 960);
    LFS(25, F_16);
    NV_R(30, R(30) - 2);
    FS(29, F(29) - F(0));
    NV_R(28, 0);
    for (;;) {
        if (CMPS(R(28), R(30)) >= 0) break;
        GM_LOOP();
        FS(0, F(29) - F(28));
        R(3) = R(1) + 32;
        R(4) = R(1) + 24;
        R(5) = 1;
        FS(1, F(30) * F(0));
        FS(0, F(31) * F(0));
        FS(1, F(27) + F(1));
        FS(0, F(26) + F(0));
        STFS(R(1) + 32, 1);
        STFS(R(1) + 36, 0);
        LFS(0, R(31) + 180);
        STFS(R(1) + 40, 0);
        R(0) = (int16_t)gm_u16(R(31) + 256);
        gm_set_u16(R(1) + 24, R(0));
        R(0) = (int16_t)gm_u16(R(31) + 258);
        gm_set_u16(R(1) + 26, R(0));
        R(0) = (int16_t)gm_u16(R(31) + 260);
        gm_set_u16(R(1) + 28, R(0));
        BL(0x8006347Cu, hle_fn_80064AF0);
        LFS(3, R(1) + 40);
        R(3) = R(31) + 124;
        LFS(2, R(1) + 36);
        LFS(1, R(1) + 32);
        BL(0x80063490u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(R(1) + 28);
        R(3) = R(31) + 124;
        gm_set_u16(R(1) + 16, R(0));
        R(4) = R(1) + 16;
        BL(0x800634A4u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(29);
        R(4) = R(31) + 124;
        BL(0x800634B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(29);
        R(4) = R(31) + 220;
        BL(0x800634BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(29);
        R(4) = 0;
        BL(0x800634C8u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(29));
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800634DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        FS(29, F(29) - F(25));
        NV_R(29, R(29) + 12);
        NV_R(28, R(28) + 1);
    }
    R(0) = gm_u32(R(31) + 1600);
    R(5) = D_802EF318;
    R(3) = R(1) + 32;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(1) + 24;
    LFS(0, R(5) + R(0));
    R(5) = 1;
    FS(0, F(0) - F(28));
    FS(1, F(30) * F(0));
    FS(0, F(31) * F(0));
    FS(1, F(27) + F(1));
    FS(0, F(26) + F(0));
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 0);
    LFS(0, R(31) + 180);
    STFS(R(1) + 40, 0);
    R(0) = (int16_t)gm_u16(R(31) + 256);
    gm_set_u16(R(1) + 24, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 258);
    gm_set_u16(R(1) + 26, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(1) + 28, R(0));
    R(0) = (int16_t)gm_u16(R(31) + 1618);
    gm_set_u16(R(1) + 28, R(0));
    BL(0x80063558u, hle_fn_80064AF0);
    LFS(3, R(1) + 40);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 36);
    LFS(1, R(1) + 32);
    BL(0x8006356Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 28);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x80063580u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1344;
    R(4) = R(31) + 124;
    BL(0x8006358Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1344;
    R(4) = R(31) + 220;
    BL(0x80063598u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1344;
    R(4) = 0;
    BL(0x800635A4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1344);
    R(3) = R(31) + 1344;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800635B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80063620: a leaf (its arguments' fields only) */
static void spinchild_63620(GM_CTX) {

}

/* 0x80063630: calls dBg_ctr_c::release, fn_8016A5D0, virtual calls */
static void spinchild_63630(GM_CTX) {
    I2_FN(0x80063630u);
    NV_R(29, R(3));
    R(3) = R(3) + 1368;
    BL(0x80063654u, hle_release__9dBg_ctr_cFv);
    BL(0x80063658u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(29) + 936);
    if (CMPU(R(0), R(3)) != 0) {
        NV_R(31, R(29) + 960);
        NV_R(30, 0);
        for (;;) {
            R(12) = gm_u32(R(31));
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80063680u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 12);
            if (CMPS(R(30), 32) >= 0) break;
            GM_LOOP();
        }
        R(12) = gm_u32(R(29) + 948);
        R(3) = R(29) + 948;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x800636A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1344);
        R(3) = R(29) + 1344;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x800636B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x800636E0: calls virtual calls */
static void spinchild_636e0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1600);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 236);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 240);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
        return;
    }
    if (CMPS(R(0), 2) != 0) return;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 244);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80063730: a leaf (its arguments' fields only) */
static void spinchild_63730(GM_CTX) {

}

/* 0x80063740: a leaf (its arguments' fields only) */
static void spinchild_63740(GM_CTX) {

}

/* 0x80063750: a leaf (its arguments' fields only) */
static void spinchild_63750(GM_CTX) {

}

/* 0x80063760: a leaf (its arguments' fields only) */
static void spinchild_63760(GM_CTX) {

}

/* 0x80063770: calls dBg_ctr_c::__dt, fn_8016A340, __destroy_arr, dHeapAllocator_c::__dt, dStageActor_c::__dt, fBase_c::operator */
static void spinchild_63770(GM_CTX) {
    I2_FN(0x80063770u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = -1;
        R(3) = R(3) + 1368;
        BL(0x800637A0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1344;
        R(4) = -1;
        BL(0x800637ACu, hle_fn_8016A340);
        R(4) = GM_HA(FN_8016A340);
        R(3) = R(30) + 960;
        R(4) = FN_8016A340;
        R(5) = 12;
        R(6) = 32;
        BL(0x800637C4u, __destroy_arr_802DCA98);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x800637D0u, hle_fn_8016A340);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x800637DCu, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800637E8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800637F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80063820: calls fBase_c::search */
static void spinchild_63820(GM_CTX) {
    I2_FN(0x80063820u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 572;
        BL(0x80063858u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u8(R(3) + 1080);
        if (CMPU(R(31), R(0)) == 0) break;
    }
}

/* 0x80063880: a leaf (its arguments' fields only) */
static void spinchild_63880(GM_CTX) {
    R(0) = gm_u32(R(4));
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x80063890: a leaf (its arguments' fields only) */
static void spinchild_63890(GM_CTX) {
    R(0) = gm_u8(R(3) + 989);
    LFS(1, R(4) + 1076);
    LFS(0, R(3) + 980);
    FS(1, F(1) * F(0));
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 984);
        FS(0, F(0) + F(1));
        STFS(R(3) + 172, 0);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        LFS(0, R(3) + 984);
        FS(0, F(0) - F(1));
        STFS(R(3) + 172, 0);
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        LFS(0, R(3) + 984);
        FS(0, F(0) + F(1));
        STFS(R(3) + 176, 0);
        return;
    }
    LFS(0, R(3) + 984);
    FS(0, F(0) - F(1));
    STFS(R(3) + 176, 0);
}

/* 0x80063900: calls fManager_c::searchBaseByID, fn_80063890 */
static void spinchild_63900(GM_CTX) {
    I2_FN(0x80063900u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 976);
    BL(0x80063920u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80063938u, hle_fn_80063890);
    }
    R(3) = R(31);
}

/* 0x80063960: calls fn_80063820, fn_80063880, fn_80063890, virtual calls */
static void spinchild_63960(GM_CTX) {
    I2_FN(0x80063960u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80063980u, hle_fn_80063820);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80063998u, hle_fn_80063880);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800639A4u, hle_fn_80063890);
        R(12) = gm_u32(R(30) + 916);
        R(4) = GM_HA(D_80355E10);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355E10;
        ctx->ctr = R(12);
        { ctx->lr = 0x800639C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800639E0: calls virtual calls, fn_80063960 */
static void spinchild_639e0(GM_CTX) {
    I2_FN(0x800639E0u);
    R(4) = HI_43300000;
    ctx->f[1].u = ld64(base, D_4_50359963e15_AT_8042BAF0);
    R(6) = 0;
    R(0) = 3;
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 8, R(4));
    R(5) = rotl32(R(7), 24) & 0x1u;
    NV_R(31, rotl32(R(7), 4) & 0xFu);
    gm_set_u32(R(1) + 12, R(5));
    ctx->f[0].u = ld64(base, R(1) + 8);
    gm_set_u32(R(3) + 976, R(6));
    FS(0, F(0) - F(1));
    gm_set_u8(R(3) + 988, R(31));
    STFS(R(3) + 980, 0);
    gm_set_u8(R(3) + 989, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80063A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 989);
        if (CMPU(R(0), 0x1u) > 0) {
            LFS(0, R(30) + 176);
            STFS(R(30) + 984, 0);
        } else {
            LFS(0, R(30) + 172);
            STFS(R(30) + 984, 0);
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80063A80u, hle_fn_80063960);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(4) = GM_HA(D_80355DD0);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80355DD0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80063AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80063AC0: calls dActor_c::ActorScrOutCheck, virtual calls, fn_80063900, dActor_c::deleteActor */
static void spinchild_63ac0(GM_CTX) {
    I2_FN(0x80063AC0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80063ADCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80063B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 232);
            ctx->ctr = R(12);
            { ctx->lr = 0x80063B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
        } else {
            R(3) = R(31);
            BL(0x80063B00u, hle_fn_80063900);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80063B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 232);
                ctx->ctr = R(12);
                { ctx->lr = 0x80063B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
            } else {
                R(3) = R(31);
                R(4) = 1;
                BL(0x80063B14u, hle_Delete__13dStageActor_cFUc);
                R(3) = 1;
            }
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80063B60: calls dActor_c::preDraw */
static void spinchild_63b60(GM_CTX) {
    I2_FN(0x80063B60u);
    NV_R(31, R(3));
    BL(0x80063B78u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 976);
        R(0) = -(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x80063BB0: a leaf (its arguments' fields only) */
static void spinchild_63bb0(GM_CTX) {
    R(3) = 1;
}

/* 0x80063BC0: a leaf (its arguments' fields only) */
static void spinchild_63bc0(GM_CTX) {

}

/* 0x80063BD0: a leaf (its arguments' fields only) */
static void spinchild_63bd0(GM_CTX) {

}

/* 0x80063BE0: a leaf (its arguments' fields only) */
static void spinchild_63be0(GM_CTX) {

}

/* 0x80063BF0: a leaf (its arguments' fields only) */
static void spinchild_63bf0(GM_CTX) {

}

/* 0x80063C00: calls fn_80063960 */
static void spinchild_63c00(GM_CTX) {
    R(4) = gm_u8(R(3) + 988);
    hle_fn_80063960(ctx, base);                  /* (a tail call: b) */
}

/* 0x80063C10: calls virtual calls */
static void spinchild_63c10(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80063C20: a leaf (its arguments' fields only) */
static void spinchild_63c20(GM_CTX) {

}

/* 0x80063C30: a leaf (its arguments' fields only) */
static void spinchild_63c30(GM_CTX) {

}

/* 0x80063C40: calls sStateID_c::sStateID_c, __register_global_object; uses "daSpinChildBase_c::StateID_SearchID", "daSpinChildBase_c::StateID_Move" */
static void spinchild_63c40(GM_CTX) {
    I2_FN(0x80063C40u);
    R(11) = R(1) + 112;
    NV_R(29, GM_HA(D_80309DA0));
    NV_R(28, GM_HA(D_80355DC0));
    NV_R(29, D_80309DA0);
    R(3) = D_80309E8C;
    NV_R(27, gm_u32(D_80309DA0 + 0xEC));
    R(6) = D_80309E98;
    R(5) = D_80309EA4;
    R(12) = gm_u32(D_80309E8C + 0x4);
    NV_R(28, D_80355DC0);
    R(11) = gm_u32(D_80309E8C + 0x8);
    R(4) = STR_80309ED4;
    R(10) = gm_u32(D_80309DA0 + 0xF8);
    R(3) = D_80355DD0;
    R(9) = gm_u32(D_80309E98 + 0x4);
    R(8) = gm_u32(D_80309E98 + 0x8);
    R(7) = gm_u32(D_80309DA0 + 0x104);
    R(6) = gm_u32(D_80309EA4 + 0x4);
    R(0) = gm_u32(D_80309EA4 + 0x8);
    gm_set_u32(R(1) + 44, R(27));
    gm_set_u32(R(1) + 48, R(12));
    gm_set_u32(R(1) + 52, R(11));
    gm_set_u32(R(1) + 56, R(10));
    gm_set_u32(R(1) + 60, R(9));
    gm_set_u32(R(1) + 64, R(8));
    gm_set_u32(R(1) + 68, R(7));
    gm_set_u32(R(1) + 72, R(6));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x80063CC4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, GM_HA(D_80309F18));
    R(3) = D_80355DD0;
    NV_R(27, gm_u32(R(1) + 68));
    NV_R(30, D_80309F18);
    R(12) = gm_u32(R(1) + 72);
    NV_R(31, GM_HA(FN_80063E00));
    R(11) = gm_u32(R(1) + 76);
    R(4) = FN_80063E00;
    R(10) = gm_u32(R(1) + 56);
    R(5) = D_80355DC0;
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(D_80355DC0 + 0x10, R(30));
    gm_set_u32(D_80355DD0 + 0xC, R(27));
    gm_set_u32(D_80355DD0 + 0x10, R(12));
    gm_set_u32(D_80355DD0 + 0x14, R(11));
    gm_set_u32(D_80355DD0 + 0x18, R(10));
    gm_set_u32(D_80355DD0 + 0x1C, R(9));
    gm_set_u32(D_80355DD0 + 0x20, R(8));
    gm_set_u32(D_80355DD0 + 0x24, R(7));
    gm_set_u32(D_80355DD0 + 0x28, R(6));
    gm_set_u32(D_80355DD0 + 0x2C, R(0));
    BL(0x80063D2Cu, __register_global_object_802DC780);
    R(3) = D_80309EB0;
    R(6) = D_80309EBC;
    R(5) = D_80309EC8;
    NV_R(27, gm_u32(D_80309DA0 + 0x110));
    R(12) = gm_u32(D_80309EB0 + 0x4);
    R(4) = STR_80309EF8;
    R(11) = gm_u32(D_80309EB0 + 0x8);
    R(3) = D_80355E10;
    R(10) = gm_u32(D_80309DA0 + 0x11C);
    R(9) = gm_u32(D_80309EBC + 0x4);
    R(8) = gm_u32(D_80309EBC + 0x8);
    R(7) = gm_u32(D_80309DA0 + 0x128);
    R(6) = gm_u32(D_80309EC8 + 0x4);
    R(0) = gm_u32(D_80309EC8 + 0x8);
    gm_set_u32(R(1) + 8, R(27));
    gm_set_u32(R(1) + 12, R(12));
    gm_set_u32(R(1) + 16, R(11));
    gm_set_u32(R(1) + 20, R(10));
    gm_set_u32(R(1) + 24, R(9));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(7));
    gm_set_u32(R(1) + 36, R(6));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x80063D8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355E10;
    NV_R(29, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(7) = R(27);
    R(11) = gm_u32(R(1) + 40);
    R(4) = FN_80063E00;
    R(10) = gm_u32(R(1) + 20);
    R(5) = D_80355E00;
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(D_80355DC0 + 0x50, R(30));
    gm_set_u32(D_80355E10 + 0xC, R(29));
    gm_set_u32(D_80355E10 + 0x10, R(12));
    gm_set_u32(D_80355E10 + 0x14, R(11));
    gm_set_u32(D_80355E10 + 0x18, R(10));
    gm_set_u32(D_80355E10 + 0x1C, R(9));
    gm_set_u32(D_80355E10 + 0x20, R(8));
    gm_set_u32(D_80355E10 + 0x24, R(7));
    gm_set_u32(D_80355E10 + 0x28, R(6));
    gm_set_u32(D_80355E10 + 0x2C, R(0));
    BL(0x80063DE8u, __register_global_object_802DC780);
    R(11) = R(1) + 112;
}

/* ================================================================== 80063E00-80064110: unit63e */
/* the unit after daSpinChildBase_c (by use; template copies in gm_state_ids.c) */

/* 0x80063F80: calls fn_80045A10 */
static void unit63e_63f80(GM_CTX) {
    I2_FN(0x80063F80u);
    R(6) = HI_43300000;
    ctx->f[5].u = ld64(base, D_4_50359963e15_AT_8042BB00);
    LFS(3, F_16_AT_8042BAFC);
    R(5) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 8, R(6));
    R(0) = rotl32(R(5), 24) & 0xFu;
    R(8) = rotl32(R(5), 28) & 0xFu;
    gm_set_u32(R(1) + 12, R(0));
    R(7) = R(5) & 0xFu;
    R(0) = rotl32(R(5), 16) & 0x3u;
    LFS(4, F_0_5_AT_8042BAF8);
    ctx->f[0].u = ld64(base, R(1) + 8);
    R(5) = 1;
    gm_set_u32(R(1) + 16, R(6));
    R(6) = 0;
    FS(6, F(0) - F(5));
    gm_set_u32(R(1) + 12, R(7));
    R(7) = 0;
    gm_set_u32(R(1) + 20, R(8));
    FS(6, F(6) * F(4));
    ctx->f[0].u = ld64(base, R(1) + 8);
    ctx->f[2].u = ld64(base, R(1) + 16);
    FS(1, F(0) - F(5));
    FS(7, F(2) - F(5));
    gm_set_u32(R(1) + 20, R(0));
    FS(6, F(6) + F(4));
    FS(1, F(1) * F(3));
    ctx->f[0].u = ld64(base, R(1) + 16);
    FS(7, F(7) * F(3));
    FS(2, F(0) - F(5));
    STFS(R(3) + 1492, 6);
    FS(1, F(1) + F(3));
    FS(7, F(7) + F(3));
    STFS(R(3) + 1488, 1);
    STFS(R(3) + 1484, 7);
    STFS(R(3) + 1496, 7);
    BL(0x80064020u, fn_80045A10);
}

/* 0x80064030: calls dActor_c::ActorScrOutCheck, fn_80045D00, fn_80045B10 */
static void unit63e_64030(GM_CTX) {
    I2_FN(0x80064030u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8006404Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) == 0) {
        LFS(2, R(31) + 1496);
        LFS(0, R(31) + 1480);
        LFS(1, R(31) + 1492);
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FS(1, F(0) - F(1));
            cr_fcmp(ctx, 0, F(1), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(31) + 1500);
                FMR(1, 2);
                R(3) = R(3) + 1;
                R(3) = R(3) & 0x1u;
                gm_set_u8(R(31) + 1500, R(3));
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(0);
                LFS(0, R(3) + 1484);
                STFS(R(31) + 1496, 0);
            }
        } else {
            FS(1, F(0) + F(1));
            cr_fcmp(ctx, 0, F(1), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(31) + 1500);
                FMR(1, 2);
                R(3) = R(3) + 1;
                R(3) = R(3) & 0x1u;
                gm_set_u8(R(31) + 1500, R(3));
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(0);
                LFS(0, R(3) + 1484);
                STFS(R(31) + 1496, 0);
            }
        }
        R(3) = R(31);
        BL(0x800640E8u, fn_80045D00);
        R(3) = R(31);
        BL(0x800640F0u, fn_80045B10);
    } else {
        R(3) = 1;
    }
}

/* ================================================================== 80064110-800660C0: stage */
/* dStageActor_c (d_actor.cpp's dActor_c, the rest: its virtual defaults and helpers; the older natives
 * of the unit stay in gm_d_actor.c) */

/* 0x800645E0 dStageActor_c::afterDraw: calls dBaseActor_c::postDraw */
static void dstageactor_afterDraw(GM_CTX) {
    hle_fn_8006CA40(ctx, base);                  /* (a tail call: b) */
}

/* 0x80064880 (NSMBW-Decomp: dActor_c::searchNearPlayerLoop): calls dScStage_c::getLoopPosX, daPyMng_c::getPlayer, dBaseActor_c::getCenterPos; uses dBg_c::m_bg_p, daPyMng_c::mActPlayerInfo */
static void dactor_searchNearPlayerLoop(GM_CTX) {
    I2_FN(0x80064880u);
    R(11) = R(1) + 80;
    R(5) = gm_u32(DBG_C_M_BG_P);
    NV_R(27, R(3));
    LFS(1, R(4));
    NV_R(28, R(4));
    R(3) = R(5) + 0x90000u;
    NV_R(30, 0);
    LFS(31, R(3) - 352);
    BL(0x800648D4u, hle_getLoopPosX__10dScStage_cFf);
    LFS(0, R(28) + 4);
    NV_R(28, 0);
    STFS(R(1) + 24, 1);
    NV_R(31, 1);
    LFS(30, F_1e09);
    STFS(R(1) + 28, 0);
    LFS(28, F_0_AT_8042BB2C);
    LFS(29, F_0_5_AT_8042BB3C);
    for (;;) {
        R(3) = R(28);
        BL(0x800648FCu, hle_getPlayer__9daPyMng_cFi);
        NV_R(29, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(28) & 0xFFu;
            R(3) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(29);
                R(3) = R(1) + 44;
                BL(0x80064928u, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, R(1) + 44);
                BL(0x80064930u, hle_getLoopPosX__10dScStage_cFf);
                STFS(R(1) + 16, 1);
                R(4) = R(29);
                R(3) = R(1) + 32;
                BL(0x80064940u, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, R(1) + 16);
                LFS(0, R(1) + 24);
                LFS(2, R(1) + 36);
                FS(1, F(1) - F(0));
                STFS(R(1) + 20, 2);
                STFS(R(1) + 8, 1);
                cr_fcmp(ctx, 0, F(1), F(28));
                if (!CR_BIT(ctx, 0)) {
                    FS(0, F(31) * F(29));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        FS(0, F(1) - F(31));
                        STFS(R(1) + 8, 0);
                    }
                } else {
                    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
                    FS(0, F(0) * F(29));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(1) + F(31));
                        STFS(R(1) + 8, 0);
                    }
                }
                LFS(1, R(1) + 20);
                LFS(0, R(1) + 28);
                LFS(2, R(1) + 8);
                FS(3, F(1) - F(0));
                FS(1, F(2) * F(2));
                STFS(R(1) + 12, 3);
                FS(0, F(3) * F(3));
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(30), F(0));
                if (CR_BIT(ctx, 1)) {
                    FMR(30, 0);
                    STFS(R(27), 2);
                    NV_R(30, R(29));
                    STFS(R(27) + 4, 3);
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(11) = R(1) + 80;
}

/* 0x80064A50 (NSMBW-Decomp: dActor_c::getTrgToSrcDirLoop): calls dScStage_c::getLoopPosX; uses dBg_c::m_bg_p */
static void dactor_getTrgToSrcDirLoop(GM_CTX) {
    I2_FN(0x80064A50u);
    FMR(30, 2);
    BL(0x80064A74u, hle_getLoopPosX__10dScStage_cFf);
    FMR(31, 1);
    FMR(1, 30);
    BL(0x80064A80u, hle_getLoopPosX__10dScStage_cFf);
    R(3) = gm_u32(DBG_C_M_BG_P);
    FS(3, F(31) - F(1));
    LFS(0, F_0_AT_8042BB2C);
    R(3) = R(3) + 0x90000u;
    LFS(1, F_0_5_AT_8042BB3C);
    LFS(2, R(3) - 352);
    cr_fcmp(ctx, 0, F(3), F(0));
    FS(0, F(2) * F(1));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(3), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 2) & 0x1u;
    } else {
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(3), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80064B00 (NSMBW-Decomp: dActor_c::setChangePosAngleFunc): calls dScStage_c::setChangePosFunc */
static void dactor_setChangePosAngleFunc(GM_CTX) {
    hle_setChangePosFunc__10dScStage_cFi(ctx, base);                  /* (a tail call: b) */
}

/* 0x80064BC0 (NSMBW-Decomp: dActor_c::setSoftLight_Player): calls dGameCom::SetSoftLight_Player */
static void dactor_setSoftLight_Player(GM_CTX) {
    R(4) = 0;
    SetSoftLight_Player__8dGameComFRQ23m3d6bmdl_ci_800B3E50(ctx, base);                  /* (a tail call: b) */
}

/* 0x80064C00 (NSMBW-Decomp: dActor_c::setSoftLight_Boss): calls dGameCom::SetSoftLight_Boss */
static void dactor_setSoftLight_Boss(GM_CTX) {
    R(4) = 0;
    SetSoftLight_Boss__8dGameComFRQ23m3d6bmdl_ci_800B4050(ctx, base);                  /* (a tail call: b) */
}

/* 0x800651C0: calls dBaseActor_c::getCenterPos, fn_80065520, fn_80147B60, fn_80141F70, dScStage_c::getLoopPosX, dGameCom::checkRectangleOverlap, virtual calls, daPyMng_c::getPlayer, dGameCom::showFukidashi, dGameCom::hideFukidashiTemporarily; uses dInfo_c::m_instance, dfukidashiManager_c::m_instance */
static void stage_651c0(GM_CTX) {
    I2_FN(0x800651C0u);
    NV_R(31, R(3));
    R(3) = R(1) + 144;
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(4) = R(31);
    BL(0x80065204u, hle_Actor_GetVec3WithValuesAdded);
    LFS(3, R(1) + 148);
    LFS(2, R(29) + 4);
    LFS(1, R(1) + 144);
    FS(4, F(3) - F(2));
    LFS(0, R(29));
    LFS(5, R(31) + 180);
    FS(3, F(3) + F(2));
    FS(2, F(1) - F(0));
    STFS(R(1) + 140, 5);
    FS(0, F(1) + F(0));
    STFS(R(1) + 132, 2);
    STFS(R(1) + 136, 4);
    STFS(R(1) + 120, 0);
    STFS(R(1) + 124, 3);
    STFS(R(1) + 128, 5);
    R(0) = gm_u32(R(31) + 296);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(0) = (int32_t)R(0) * 22;
        R(3) = gm_u32(DINFO_C_M_INSTANCE);
        R(0) = R(3) + R(0);
        R(3) = R(0) + R(28);
        R(0) = gm_u8(R(3) + 2814);
        if (CMPS(R(0), 0) != 0) {
            R(0) = -1;
            gm_set_u32(R(31) + 296, R(0));
        }
    }
    R(3) = gm_u32(R(31) + 296);
    if (CMPU(R(3), 0x3u) > 0) {
        R(3) = R(31);
        R(4) = R(28);
        BL(0x80065380u, hle_fn_80065520);
        NV_R(29, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80065390u, hle_fn_80147B60);
            NV_R(30, R(3));
            R(3) = R(29);
            R(4) = R(1) + 48;
            BL(0x800653A0u, hle_fn_80141F70);
            LFS(3, R(1) + 52);
            LFS(2, R(29) + 176);
            LFS(1, R(1) + 48);
            LFS(0, R(29) + 172);
            FS(30, F(3) + F(2));
            LFS(31, R(29) + 180);
            FS(1, F(1) + F(0));
            BL(0x800653C0u, hle_getLoopPosX__10dScStage_cFf);
            F(2) = frsp(F(1));
            LFS(3, R(1) + 60);
            LFS(0, R(1) + 56);
            R(3) = R(1) + 132;
            FS(5, F(30) - F(3));
            STFS(R(1) + 32, 1);
            FS(4, F(2) - F(0));
            STFS(R(1) + 36, 30);
            FS(3, F(30) + F(3));
            LFS(1, F_0_AT_8042BB2C);
            FS(0, F(2) + F(0));
            STFS(R(1) + 40, 31);
            STFS(R(1) + 20, 4);
            R(4) = R(1) + 120;
            R(5) = R(1) + 20;
            R(6) = R(1) + 8;
            STFS(R(1) + 24, 5);
            STFS(R(1) + 28, 31);
            STFS(R(1) + 8, 0);
            STFS(R(1) + 12, 3);
            STFS(R(1) + 16, 31);
            BL(0x80065418u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
            if (CMPS(R(30), 0) != 0) {
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8006543Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3));
                    R(0) = (int8_t)R(0);
                    gm_set_u32(R(31) + 296, R(0));
                }
            }
        }
    } else {
        BL(0x80065280u, hle_getPlayer__9daPyMng_cFi);
        NV_R(29, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80065290u, hle_fn_80147B60);
            NV_R(30, R(3));
            R(3) = R(29);
            R(4) = R(1) + 104;
            BL(0x800652A0u, hle_fn_80141F70);
            LFS(3, R(1) + 108);
            LFS(2, R(29) + 176);
            LFS(1, R(1) + 104);
            LFS(0, R(29) + 172);
            FS(31, F(3) + F(2));
            LFS(30, R(29) + 180);
            FS(1, F(1) + F(0));
            BL(0x800652C0u, hle_getLoopPosX__10dScStage_cFf);
            F(4) = frsp(F(1));
            LFS(0, R(1) + 112);
            LFS(5, R(1) + 116);
            LFS(2, F_2);
            FS(3, F(4) - F(0));
            STFS(R(1) + 84, 30);
            FS(0, F(4) + F(0));
            R(4) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
            FS(4, F(31) - F(5));
            STFS(R(1) + 72, 30);
            FS(3, F(3) - F(2));
            STFS(R(1) + 80, 4);
            FS(4, F(31) + F(5));
            FS(0, F(2) + F(0));
            STFS(R(1) + 76, 3);
            STFS(R(1) + 64, 0);
            STFS(R(1) + 68, 4);
            R(3) = gm_u32(R(31) + 296);
            STFS(R(1) + 88, 1);
            R(0) = (int32_t)R(3) * 572;
            STFS(R(1) + 92, 31);
            R(4) = R(4) + R(0);
            STFS(R(1) + 96, 30);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(4) = R(28);
                BL(0x80065330u, showFukidashi__8dGameComFii_800B3600);
            }
            LFS(1, F_0_AT_8042BB2C);
            R(3) = R(1) + 132;
            R(4) = R(1) + 120;
            R(5) = R(1) + 76;
            R(6) = R(1) + 64;
            BL(0x80065348u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
            if (CMPS(R(30), 0) == 0) {
                R(3) = gm_u32(R(31) + 296);
                R(4) = R(28);
                R(5) = 0;
                BL(0x80065368u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
                R(0) = -1;
                gm_set_u32(R(31) + 296, R(0));
            } else {
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 296);
                    R(4) = R(28);
                    R(5) = 0;
                    BL(0x80065368u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
                    R(0) = -1;
                    gm_set_u32(R(31) + 296, R(0));
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80065480: calls dGameCom::hideFukidashiTemporarily, dGameCom::hideFukidashiForLevel, dGameCom::hideFukidashiForSession */
static void stage_65480(GM_CTX) {
    I2_FN(0x80065480u);
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        if (CMPS(R(31), R(30)) != 0) {
            R(3) = R(31);
            R(4) = R(29);
            R(5) = 0;
            BL(0x800654E4u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
        } else {
            R(3) = R(31);
            R(4) = R(29);
            R(5) = 0;
            BL(0x800654C4u, hideFukidashiForLevel__8dGameComFiii_800B3720);
            R(3) = R(31);
            R(4) = R(29);
            BL(0x800654D0u, hideFukidashiForSession__8dGameComFii_800B3780);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u32(R(28) + 296, R(0));
}

/* 0x80065520: calls dBaseActor_c::getCenterPos, daPyMng_c::getPlayer; uses daPyMng_c::mActPlayerInfo, dInfo_c::m_instance */
static void stage_65520(GM_CTX) {
    I2_FN(0x80065520u);
    R(11) = R(1) + 48;
    NV_R(27, R(4));
    R(4) = R(3);
    R(3) = R(1) + 8;
    BL(0x8006554Cu, hle_Actor_GetVec3WithValuesAdded);
    LFS(31, F_1e09);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 1);
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DINFO_C_M_INSTANCE);
            R(0) = R(30) + R(27);
            R(3) = R(3) + R(0);
            R(0) = gm_u8(R(3) + 2814);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(28);
                BL(0x80065594u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    LFS(3, R(3) + 172);
                    LFS(2, R(3) + 208);
                    LFS(1, R(3) + 176);
                    LFS(0, R(3) + 212);
                    FS(3, F(3) + F(2));
                    LFS(2, R(1) + 8);
                    FS(1, F(1) + F(0));
                    LFS(0, R(1) + 12);
                    FS(2, F(3) - F(2));
                    FS(0, F(1) - F(0));
                    FS(1, F(2) * F(2));
                    FS(0, F(0) * F(0));
                    FS(0, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (CR_BIT(ctx, 1)) {
                        NV_R(29, R(3));
                        FMR(31, 0);
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 22);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    R(11) = R(1) + 48;
}

/* 0x80065650 dStageActor_c::kill: a leaf (its arguments' fields only) */
static void dstageactor_kill(GM_CTX) {

}

/* 0x80065660 dStageActor_c::killedByLevelClear (NSMBW-Decomp: dActor_c::allEnemyDeathEffSet): calls dBaseActor_c::getCenterPos, mEf::createEffect; uses "Wm_en_burst_s" */
static void dactor_allEnemyDeathEffSet(GM_CTX) {
    I2_FN(0x80065660u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    BL(0x80065678u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, R(1) + 12);
    R(3) = GM_HA(STR_80309F5C);
    LFS(0, F_4);
    R(3) = STR_80309F5C;
    R(5) = R(1) + 8;
    R(4) = 0;
    FS(0, F(1) + F(0));
    R(6) = 0;
    R(7) = 0;
    STFS(R(1) + 12, 0);
    BL(0x800656A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x800656C0 (NSMBW-Decomp: dActor_c::killActor): calls daPyMng_c::getPlayer, fManager_c::searchBaseByID, fn_8012E510, mEf::createEffect, dActor_c::deleteActor, dScoreMng_c::ScoreSet, dScoreMng_c::UnKnownScoreSet; uses daPyMng_c::mNum, "Wm_en_burst_s", dScoreMng_c::m_instance */
static void dactor_killActor(GM_CTX) {
    I2_FN(0x800656C0u);
    R(11) = R(1) + 64;
    LFS(0, R(3) + 180);
    R(0) = 1;
    LFS(1, R(3) + 176);
    NV_R(27, R(3));
    LFS(2, R(3) + 172);
    NV_R(28, R(4));
    STFS(R(1) + 20, 2);
    NV_R(29, R(5));
    NV_R(31, 0);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 0);
    LFS(0, R(3) + 216);
    LFS(1, R(3) + 212);
    LFS(2, R(3) + 208);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    gm_set_u8(R(3) + 912, R(0));
    for (;;) {
        R(0) = gm_u32(DAPYMNG_C_MNUM);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80065728u, hle_getPlayer__9daPyMng_cFi);
        NV_R(30, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x8006573Cu, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(27)) == 0) {
                R(3) = R(30);
                R(4) = R(27);
                BL(0x80065750u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
    }
    LFS(1, R(1) + 20);
    R(3) = GM_HA(STR_80309F5C);
    LFS(0, R(1) + 8);
    R(3) = STR_80309F5C;
    LFS(3, R(1) + 24);
    R(5) = R(1) + 20;
    FS(4, F(1) + F(0));
    LFS(2, R(1) + 12);
    LFS(1, R(1) + 28);
    R(4) = 0;
    LFS(0, R(1) + 16);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(1) + 20, 4);
    R(6) = 0;
    R(7) = 0;
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 0);
    BL(0x800657ACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(27);
    R(4) = 1;
    BL(0x800657B8u, hle_Delete__13dStageActor_cFUc);
    if (CMPS(R(29), 0) == 0) {
        R(6) = (int8_t)R(28);
        CR0(ctx, R(6));
        if (!CR_BIT(ctx, 0)) {
            R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
            R(4) = R(27);
            LFS(1, F_0_AT_8042CC88);
            R(5) = 1;
            LFS(2, F_24);
            BL(0x800657FCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            R(3) = gm_u32(DSCOREMNG_C_M_INSTANCE);
            R(4) = R(27);
            LFS(1, F_0_AT_8042CC88);
            R(5) = 1;
            LFS(2, F_24);
            BL(0x800657E0u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
        }
    }
    R(11) = R(1) + 64;
}

/* 0x80065820 dStageActor_c::itemPickedUp: a leaf (its arguments' fields only) */
static void dstageactor_itemPickedUp(GM_CTX) {

}

/* 0x80065850 dStageActor_c::disableEatIn: a leaf (its arguments' fields only) */
static void dstageactor_disableEatIn(GM_CTX) {

}

/* 0x80065860 dStageActor_c::_vf88: a leaf (its arguments' fields only) */
static void dstageactor__vf88(GM_CTX) {

}

/* 0x80065870 dStageActor_c::_vf8C: a leaf (its arguments' fields only) */
static void dstageactor__vf8C(GM_CTX) {
    R(3) = 1;
}

/* 0x80065880 dStageActor_c::_vf90 (NSMBW-Decomp: dActor_c::setEatGlupDown): calls virtual calls, dGameCom::CreateSmallScore, daPyMng_c::addScore, fn_800CEA20, fBase_c::deleteRequest */
static void dactor_setEatGlupDown(GM_CTX) {
    I2_FN(0x80065880u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 892);
    if (CMPS(R(0), 2) != 0) {
        LFS(2, R(4) + 176);
        R(3) = R(4);
        LFS(0, F_40);
        LFS(1, R(4) + 180);
        LFS(3, R(4) + 172);
        FS(0, F(2) + F(0));
        STFS(R(1) + 8, 3);
        STFS(R(1) + 16, 1);
        STFS(R(1) + 12, 0);
        R(12) = gm_u32(R(4) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x800658D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(30) + 892);
        R(4) = D_8042BB58;
        NV_R(31, gm_u8(R(3)));
        R(3) = R(1) + 8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(R(4) + R(0));
        R(5) = (int8_t)R(31);
        BL(0x800658FCu, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
        R(4) = (int8_t)R(31);
        if (CMPS(R(4), -1) != 0) {
            R(0) = gm_u32(R(30) + 892);
            R(3) = D_8042BB60;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) + R(0));
            BL(0x8006591Cu, hle_addScore__9daPyMng_cFii);
            R(3) = gm_u32(D_80429FB0);
            R(4) = (int8_t)R(31);
            BL(0x80065928u, fn_800CEA20);
        }
    }
    R(3) = R(30);
    BL(0x80065930u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80065970 dStageActor_c::_vfA4 (NSMBW-Decomp: dActor_c::calcSpitOutPos): calls daYoshi_c::getMouthMtx, PSMTXTrans, PSMTXConcat */
static void dactor_calcSpitOutPos(GM_CTX) {
    I2_FN(0x80065970u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(1) + 80;
    BL(0x80065990u, hle_getMouthMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, F_10);
    R(3) = R(1) + 32;
    LFS(2, F_M7);
    LFS(3, F_0_AT_8042BB2C);
    BL(0x800659A4u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 80;
    R(4) = R(1) + 32;
    R(5) = R(3);
    BL(0x800659B4u, PSMTXConcat_801C0540);
    LFS(1, R(1) + 108);
    LFS(2, R(1) + 124);
    LFS(0, R(1) + 92);
    STFS(R(31) + 172, 0);
    LFS(3, R(1) + 92);
    LFS(5, R(1) + 124);
    LFS(4, R(1) + 108);
    STFS(R(31) + 176, 4);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 2);
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 5);
}

/* 0x80065A00 dStageActor_c::_vfA8 (NSMBW-Decomp: dActor_c::calcEatScaleRate): a leaf (its arguments' fields only) */
static void dactor_calcEatScaleRate(GM_CTX) {
    GM_FN(0x80065A00u); GM_NV_KEEP;
    LFS(1, F_1_AT_8042BB28);
    R(0) = gm_u32(R(4) + 5424);
    if (CMPS(R(0), 1) <= 0) {
        R(3) = R(0) ^ 0x80000000u;
        R(0) = HI_43300000;
        gm_set_u32(R(1) + 12, R(3));
        ctx->f[2].u = ld64(base, D_4_50360177e15_AT_8042BB78);
        gm_set_u32(R(1) + 8, R(0));
        LFS(0, F_1_25);
        ctx->f[1].u = ld64(base, R(1) + 8);
        FS(1, F(1) - F(2));
        FS(1, F(1) / F(0));
    }
}

/* 0x80065A40 dStageActor_c::_vfAC (NSMBW-Decomp: dActor_c::calcEatInScale): calls virtual calls */
static void dactor_calcEatInScale(GM_CTX) {
    I2_FN(0x80065A40u);
    NV_R(31, R(3));
    LFS(2, R(3) + 880);
    LFS(1, R(3) + 884);
    LFS(0, R(3) + 888);
    STFS(R(3) + 220, 2);
    STFS(R(3) + 224, 1);
    STFS(R(3) + 228, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 168);
    ctx->ctr = R(12);
    { ctx->lr = 0x80065A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, F_1_AT_8042BB28);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(3, R(31) + 220);
        LFS(2, R(31) + 224);
        LFS(0, R(31) + 228);
        FS(3, F(3) * F(1));
        FS(2, F(2) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(31) + 220, 3);
        STFS(R(31) + 224, 2);
        STFS(R(31) + 228, 0);
    }
}

/* 0x80065AC0 dStageActor_c::_vf94 (NSMBW-Decomp: dActor_c::eatMove): calls daYoshi_c::getTongueTipMtx */
static void dactor_eatMove(GM_CTX) {
    I2_FN(0x80065AC0u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(1) + 32;
    BL(0x80065AE0u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(2, R(1) + 60);
    LFS(3, R(1) + 76);
    LFS(1, R(1) + 44);
    STFS(R(31) + 172, 1);
    LFS(0, R(31) + 212);
    LFS(5, R(1) + 60);
    LFS(4, R(1) + 44);
    LFS(6, R(1) + 76);
    FS(0, F(5) - F(0));
    STFS(R(1) + 20, 1);
    STFS(R(31) + 176, 0);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 3);
    STFS(R(1) + 8, 4);
    STFS(R(1) + 12, 5);
    STFS(R(1) + 16, 6);
}

/* 0x80065B40 dStageActor_c::_vfB4: a leaf (its arguments' fields only) */
static void dstageactor__vfB4(GM_CTX) {

}

/* 0x80065B50 dStageActor_c::_vfBC: a leaf (its arguments' fields only) */
static void dstageactor__vfBC(GM_CTX) {

}

/* 0x80065B60 dStageActor_c::_vfC0: a leaf (its arguments' fields only) */
static void dstageactor__vfC0(GM_CTX) {

}

/* 0x80065B70 dStageActor_c::_vfC4: a leaf (its arguments' fields only) */
static void dstageactor__vfC4(GM_CTX) {

}

/* 0x80065DC0 dStageActor_c::_vfCC (NSMBW-Decomp: dActor_c::yoganSplashEffect): calls dEffActorMng_c::createWaterSplashEff, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound, dBg_c::setWaterInWave; uses dEffActorMng_c::m_instance, dAudio::g_pSndObjMap, dBg_c::m_bg_p */
static void dactor_yoganSplashEffect(GM_CTX) {
    I2_FN(0x80065DC0u);
    LFS(3, R(4));
    F(4) = frsp(F(1));
    R(7) = R(1) + 16;
    LFS(2, R(4) + 4);
    R(6) = -1;
    LFS(0, F_6500);
    FMR(31, 1);
    NV_R(30, R(4));
    R(4) = R(1) + 40;
    STFS(R(1) + 40, 3);
    STFS(R(1) + 44, 2);
    STFS(R(1) + 48, 0);
    R(0) = gm_u8(R(3) + 911);
    STFS(R(1) + 28, 1);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(R(1) + 32, 1);
    R(5) = R(0) | 0x4u;
    STFS(R(1) + 36, 1);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 4);
    STFS(R(1) + 24, 4);
    BL(0x80065E38u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = R(1) + 8;
    R(4) = R(1) + 40;
    BL(0x80065E48u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 644;
    R(6) = 0;
    BL(0x80065E5Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(0, F_1_AT_8042BB28);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = 14;
        LFS(1, R(30));
        LFS(2, R(30) + 4);
        BL(0x80065E94u, hle_setWaterInWave__5dBg_cFffUc);
    } else {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = 16;
        LFS(1, R(30));
        LFS(2, R(30) + 4);
        BL(0x80065E7Cu, hle_setWaterInWave__5dBg_cFffUc);
    }
}

/* 0x80065EC0 dStageActor_c::_vfD0 (NSMBW-Decomp: dActor_c::poisonSplashEffect): calls dEffActorMng_c::createWaterSplashEff, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound, dBg_c::setWaterInWave; uses dEffActorMng_c::m_instance, dAudio::g_pSndObjMap, dBg_c::m_bg_p */
static void dactor_poisonSplashEffect(GM_CTX) {
    I2_FN(0x80065EC0u);
    F(3) = frsp(F(1));
    R(6) = -1;
    R(7) = R(1) + 16;
    FMR(31, 1);
    NV_R(30, R(4));
    LFS(0, R(4));
    STFS(R(1) + 40, 0);
    LFS(0, F_6500);
    LFS(2, R(4) + 4);
    R(4) = R(1) + 40;
    STFS(R(1) + 44, 2);
    STFS(R(1) + 48, 0);
    R(0) = gm_u8(R(3) + 911);
    STFS(R(1) + 28, 1);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(R(1) + 32, 1);
    R(5) = R(0) | 0x6u;
    STFS(R(1) + 36, 1);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 3);
    STFS(R(1) + 24, 3);
    BL(0x80065F38u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30);
    R(3) = R(1) + 8;
    BL(0x80065F48u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 643;
    R(6) = 0;
    BL(0x80065F5Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(0, F_1_AT_8042BB28);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = 21;
        LFS(1, R(30));
        LFS(2, R(30) + 4);
        BL(0x80065F94u, hle_setWaterInWave__5dBg_cFffUc);
    } else {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = 23;
        LFS(1, R(30));
        LFS(2, R(30) + 4);
        BL(0x80065F7Cu, hle_setWaterInWave__5dBg_cFffUc);
    }
}

/* 0x800660A0: a leaf (its arguments' fields only) */
static void stage_660a0(GM_CTX) {
    LFS(1, F_9);
    R(3) = D_80429D08;
    LFS(0, F_12);
    STFS(D_80429D08, 1);
    STFS(R(3) + 4, 0);
}

/* ================================================================== 800660C0-80066380: grpid */
/* dActorGroupIdMng_c (the actor groups by id) */

/* 0x800660C0: calls cLineMg_c::removeLineNode, __dl__FPv */
static void grpid_660c0(GM_CTX) {
    I2_FN(0x800660C0u);
    NV_R(30, gm_u32(D_80429D38));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + 8));
        NV_R(30, gm_u32(R(30) + 4));
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(31);
            R(3) = D_80429D38;
            BL(0x800660F8u, hle_fn_80160F60);
            R(3) = R(31);
            BL(0x80066100u, __dl__FPv_802B9280);
            continue;
        }
    }
}

/* 0x80066120: calls __nw__FUl, cLineMg_c::addLastLineNode */
static void grpid_66120(GM_CTX) {
    I2_FN(0x80066120u);
    R(11) = R(1) + 32;
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    R(3) = 40;
    BL(0x8006614Cu, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3), R(0));
        R(4) = R(31);
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(3));
        R(3) = D_80429D38;
        BL(0x80066174u, hle_fn_80160FE0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(27) + 4);
        R(3) = gm_u32(R(27));
        gm_set_u32(R(31) + 12, R(3));
        gm_set_u32(R(31) + 16, R(0));
        R(0) = gm_u32(R(27) + 12);
        R(3) = gm_u32(R(27) + 8);
        gm_set_u32(R(31) + 20, R(3));
        gm_set_u32(R(31) + 24, R(0));
        gm_set_u32(R(31) + 28, R(28));
        gm_set_u8(R(31) + 32, R(29));
        gm_set_u32(R(31) + 36, R(30));
    }
    R(11) = R(1) + 32;
}

/* 0x800661C0 dActorGroupIdMng_c::process: calls fn_80066120 */
static void dactorgroupidmng_process(GM_CTX) {
    R(10) = gm_u32(D_80429D38);
    for (;;) {
        if (CMPS(R(10), 0) == 0) break;
        GM_LOOP();
        R(9) = gm_u32(R(10) + 8);
        R(8) = gm_u16(R(4) + 2);
        R(0) = gm_u16(R(9) + 14);
        R(10) = gm_u32(R(10) + 4);
        if (CMPU(R(8), R(0)) == 0) {
            R(8) = gm_u16(R(4) + 4);
            R(0) = gm_u16(R(9) + 16);
            if (CMPU(R(8), R(0)) == 0) {
                R(0) = gm_u32(R(9) + 28);
                if (CMPS(R(5), R(0)) == 0) {
                    R(0) = gm_u8(R(9) + 32);
                    if (CMPU(R(6), R(0)) == 0) return;
                    continue;
                }
                continue;
            }
            continue;
        }
    }
    hle_fn_80066120(ctx, base);                  /* (a tail call: b) */
}

/* 0x80066220: a leaf (its arguments' fields only) */
static void grpid_66220(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 512, R(0));
    R(9) = R(3);
    R(11) = 0;
    gm_set_u32(R(3) + 516, R(0));
    R(7) = 1;
    gm_set_u32(R(3) + 520, R(0));
    gm_set_u32(R(3) + 524, R(0));
    gm_set_u32(R(3) + 528, R(0));
    gm_set_u32(R(3) + 532, R(0));
    gm_set_u32(R(3) + 536, R(0));
    gm_set_u32(R(3) + 540, R(0));
    gm_set_u32(R(3) + 544, R(0));
    gm_set_u32(R(3) + 548, R(0));
    gm_set_u32(R(3) + 552, R(0));
    gm_set_u32(R(3) + 556, R(0));
    gm_set_u32(R(3) + 560, R(0));
    gm_set_u32(R(3) + 564, R(0));
    gm_set_u32(R(3) + 568, R(0));
    gm_set_u32(R(3) + 572, R(0));
    gm_set_u32(R(3) + 576, R(0));
    gm_set_u32(R(3) + 580, R(0));
    gm_set_u32(R(3) + 584, R(0));
    gm_set_u32(R(3) + 588, R(0));
    gm_set_u32(R(3) + 592, R(0));
    gm_set_u32(R(3) + 596, R(0));
    gm_set_u32(R(3) + 600, R(0));
    gm_set_u32(R(3) + 604, R(0));
    gm_set_u32(R(3) + 608, R(0));
    gm_set_u32(R(3) + 612, R(0));
    gm_set_u32(R(3) + 616, R(0));
    gm_set_u32(R(3) + 620, R(0));
    gm_set_u32(R(3) + 624, R(0));
    gm_set_u32(R(3) + 628, R(0));
    gm_set_u32(R(3) + 632, R(0));
    gm_set_u32(R(3) + 636, R(0));
    R(10) = gm_u32(D_80429D38);
    for (;;) {
        if (CMPS(R(10), 0) == 0) break;
        GM_LOOP();
        R(8) = gm_u32(R(10) + 8);
        R(10) = gm_u32(R(10) + 4);
        R(0) = gm_u32(R(8) + 28);
        if (CMPS(R(4), R(0)) == 0) {
            R(0) = gm_u8(R(8) + 32);
            if (CMPU(R(5), R(0)) == 0) {
                if (CMPS(R(11), 32) < 0) {
                    gm_set_u32(R(3) + 512, R(7));
                    R(11) = R(11) + 1;
                    R(0) = gm_u32(R(8) + 16);
                    R(6) = gm_u32(R(8) + 12);
                    gm_set_u32(R(9), R(6));
                    gm_set_u32(R(9) + 4, R(0));
                    R(0) = gm_u32(R(8) + 24);
                    R(6) = gm_u32(R(8) + 20);
                    gm_set_u32(R(9) + 8, R(6));
                    gm_set_u32(R(9) + 12, R(0));
                    R(9) = R(9) + 16;
                    R(0) = gm_u32(R(8) + 36);
                    gm_set_u32(R(3) + 640, R(0));
                    R(3) = R(3) + 4;
                    continue;
                }
                continue;
            }
            continue;
        }
    }
}

/* 0x80066330: a leaf (its arguments' fields only) */
static void grpid_66330(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    R(0) = gm_u32(R(6) + 512);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = gm_u32(R(6) + 640);
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    gm_set_u32(R(5), R(6));
    R(3) = R(3) + R(0);
}

/* 0x80066360: a leaf (its arguments' fields only) */
static void grpid_66360(GM_CTX) {
    R(3) = D_80429D38;
    R(0) = 0;
    gm_set_u32(D_80429D38, R(0));
    gm_set_u32(R(3) + 4, R(0));
}

/* ================================================================== 80066380-80066FB0: actmng */
/* dActorMng_c (the actor manager: coins out of blocks, all enemies' death ...) */

/* 0x80066380: calls __construct_array; uses dActorMng_c::m_instance */
static void actmng_66380(GM_CTX) {
    I2_FN(0x80066380u);
    R(4) = GM_HA(FN_800663D0);
    R(5) = GM_HA(FN_800663E0);
    R(4) = FN_800663D0;
    R(5) = FN_800663E0;
    R(6) = 16;
    NV_R(31, R(3));
    R(7) = 32;
    R(3) = R(3) + 72;
    BL(0x800663B4u, __construct_array_802DC9A0);
    gm_set_u32(DACTORMNG_C_M_INSTANCE, R(31));
    R(3) = R(31);
}

/* 0x800663D0: a leaf (its arguments' fields only) */
static void actmng_663d0(GM_CTX) {

}

/* 0x800663E0: calls __dl__FPv */
static void actmng_663e0(GM_CTX) {
    I2_FN(0x800663E0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80066408u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80066420: calls __destroy_arr, __dl__FPv; uses dActorMng_c::m_instance */
static void actmng_66420(GM_CTX) {
    I2_FN(0x80066420u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        R(4) = GM_HA(FN_800663E0);
        gm_set_u32(DACTORMNG_C_M_INSTANCE, R(0));
        R(4) = FN_800663E0;
        R(5) = 16;
        R(6) = 32;
        R(3) = R(3) + 72;
        BL(0x80066464u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80066474u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80066490: calls fn_80066820, fn_800DBE30 */
static void actmng_66490(GM_CTX) {
    I2_FN(0x80066490u);
    LFS(0, F_M8000);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
    STFS(R(3) + 68, 0);
    gm_set_u32(R(3) + 48, R(0));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 40, R(0));
    BL(0x800664D4u, hle_fn_80066820);
    R(3) = R(31);
    BL(0x800664DCu, fn_800DBE30);
}

/* 0x800664F0: calls fn_8008E6B0; uses dScStage_c::m_instance, dCd_c::m_instance */
static void actmng_664f0(GM_CTX) {
    I2_FN(0x800664F0u);
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (int32_t)R(0) * 944;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(4) + 4623);
    BL(0x8006652Cu, hle_fn_8008E6B0);
    R(3) = R(3) & 0xFFFFu;
}

/* 0x80066540: calls fn_800664F0 */
static void actmng_66540(GM_CTX) {
    I2_FN(0x80066540u);
    BL(0x80066550u, hle_fn_800664F0);
    R(0) = R(3) - 2;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80066570: calls fn_800664F0 */
static void actmng_66570(GM_CTX) {
    I2_FN(0x80066570u);
    BL(0x80066580u, hle_fn_800664F0);
    R(0) = R(3) - 12;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x800665A0: calls fn_8006A1F0 */
static void actmng_665a0(GM_CTX) {
    I2_FN(0x800665A0u);
    BL(0x800665B0u, hle_fn_8006A1F0);
    R(3) = R(3) & 0xFFu;
    R(0) = -(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800665D0: a leaf (its arguments' fields only) */
static void actmng_665d0(GM_CTX) {
    GM_FN(0x800665D0u); GM_NV_KEEP;
    LFS(3, F_400);
    R(5) = gm_u8(R(3) + 12);
    R(5) = R(5) & 0x1Fu;
    if (CMPU(R(4), 0x1u) == 0) {
        LFS(3, F_M3100);
    }
    R(4) = HI_43300000;
    gm_set_u32(R(1) + 12, R(5));
    R(0) = R(5) + 1;
    ctx->f[2].u = ld64(base, D_4_50359963e15_AT_8042BBA8);
    gm_set_u32(R(1) + 8, R(4));
    R(0) = R(0) & 0x1Fu;
    LFS(0, F_8_AT_8042BBA0);
    ctx->f[1].u = ld64(base, R(1) + 8);
    gm_set_u8(R(3) + 12, R(0));
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FS(1, F(3) - F(0));
}

/* 0x80066630 dActorMng_c::createUpCoin: calls dScStage_c::getLoopPosX, dActor_c::construct */
static void dactormng_createUpCoin(GM_CTX) {
    I2_FN(0x80066630u);
    LFS(1, R(4));
    LFS(0, R(4) + 8);
    LFS(2, R(4) + 4);
    NV_R(31, R(5));
    NV_R(29, R(7));
    NV_R(28, R(6));
    STFS(R(1) + 8, 1);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 0);
    BL(0x8006667Cu, hle_getLoopPosX__10dScStage_cFf);
    STFS(R(1) + 8, 1);
    if (CMPS(R(29), 0) != 0) {
        LFS(0, F_M3000);
        STFS(R(1) + 16, 0);
    } else {
        LFS(0, F_500);
        STFS(R(1) + 16, 0);
    }
    gm_set_u8(D_80429D28, R(29));
    NV_R(30, 0);
    LFS(31, F_8_AT_8042BBA0);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) break;
        GM_LOOP();
        R(0) = rotl32(R(31), 4) & 0xFF0u;
        R(7) = R(29);
        R(4) = R(30) | R(0);
        R(5) = R(1) + 8;
        R(3) = 403;
        R(6) = 0;
        BL(0x800666C8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 172);
            STFS(R(1) + 8, 0);
            FS(0, F(0) - F(31));
            LFS(1, R(3) + 176);
            STFS(R(1) + 12, 1);
            LFS(1, R(3) + 180);
            STFS(R(1) + 16, 1);
            STFS(R(1) + 8, 0);
            STFS(R(3) + 172, 0);
            LFS(0, R(1) + 12);
            STFS(R(3) + 176, 0);
            LFS(0, R(1) + 16);
            STFS(R(3) + 180, 0);
        }
        R(0) = cntlzw(R(31));
        NV_R(30, R(30) + 1);
        NV_R(31, rotl32(R(0), 27) & 0xFFu);
    }
}

/* 0x80066740: calls dActor_c::construct */
static void actmng_66740(GM_CTX) {
    I2_FN(0x80066740u);
    R(11) = R(1) + 32;
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) break;
        GM_LOOP();
        R(5) = R(27);
        R(7) = R(29);
        R(4) = R(31) | 0xCu;
        R(3) = 401;
        R(6) = 0;
        BL(0x80066784u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(31, R(31) + 16);
        NV_R(30, R(30) + 1);
    }
    R(11) = R(1) + 32;
}

/* 0x800667B0: calls dActor_c::construct */
static void actmng_667b0(GM_CTX) {
    I2_FN(0x800667B0u);
    R(11) = R(1) + 32;
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) break;
        GM_LOOP();
        R(5) = R(27);
        R(7) = R(29);
        R(4) = R(31) | 0x6u;
        R(3) = 401;
        R(6) = 0;
        BL(0x800667F4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(31, R(31) + 16);
        NV_R(30, R(30) + 1);
    }
    R(11) = R(1) + 32;
}

/* 0x80066820: a leaf (its arguments' fields only) */
static void actmng_66820(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 16, R(0));
    R(4) = R(3) + 72;
    LFS(0, F_0_AT_8042BBB8);
    R(3) = R(3) + 584;
    R(0) = R(0) | 0x0u;
    for (;;) {
        STFS(R(4), 0);
        STFS(R(4) + 4, 0);
        STFS(R(4) + 8, 0);
        gm_set_u32(R(4) + 12, R(0));
        R(4) = R(4) + 16;
        if (CMPU(R(4), R(3)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80066860: a leaf (its arguments' fields only) */
static void actmng_66860(GM_CTX) {
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    LFS(0, F_0_AT_8042BBB8);
    R(3) = R(3) + R(0);
    STFS(R(3) + 72, 0);
    R(0) = 0;
    STFS(R(3) + 76, 0);
    STFS(R(3) + 80, 0);
    gm_set_u32(R(3) + 84, R(0));
}

/* 0x80066890: a leaf (its arguments' fields only) */
static void actmng_66890(GM_CTX) {
    R(0) = 32;
    R(5) = R(3);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 84);
        if (CMPS(R(0), 0) == 0) break;
        R(5) = R(5) + 16;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = -1;
            return;
        }
        GM_LOOP();
    }
    R(0) = rotl32(R(6), 4) & 0xFFFFFFF0u;
    LFS(0, R(4));
    R(5) = R(3) + R(0);
    R(3) = R(6);
    STFS(R(5) + 72, 0);
    R(0) = 1;
    LFS(0, R(4) + 4);
    STFS(R(5) + 76, 0);
    LFS(0, R(4) + 8);
    STFS(R(5) + 80, 0);
    gm_set_u32(R(5) + 84, R(0));
}

/* 0x800668F0: calls sqrt__Q23EGG7Math<f>Ff */
static void actmng_668f0(GM_CTX) {
    I2_FN(0x800668F0u);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, R(4));
    for (;;) {
        R(0) = gm_u32(R(31) + 84);
        if (CMPS(R(0), 0) != 0) {
            LFS(3, R(31) + 72);
            LFS(2, R(29));
            LFS(1, R(31) + 76);
            LFS(0, R(29) + 4);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            ctx->f[1].u = ctx->f[2].u & ~0x8000000000000000ull;
            ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
            F(0) = frsp(F(1));
            F(2) = frsp(F(2));
            STFS(R(1) + 8, 0);
            FS(1, F(0) * F(0));
            STFS(R(1) + 12, 2);
            FS(0, F(2) * F(2));
            FS(1, F(1) + F(0));
            BL(0x80066960u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            LFS(0, R(31) + 80);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) {
                R(3) = 1;
                break;
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 16);
        if (CMPS(R(30), 32) >= 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
}

/* 0x800669B0: calls dBaseActor_c::getCenterPos; uses dBgParameter_c::ms_Instance_p */
static void actmng_669b0(GM_CTX) {
    I2_FN(0x800669B0u);
    R(3) = R(1) + 8;
    BL(0x800669C4u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(1) + 8);
    LFS(2, R(3) + 56);
    LFS(0, F_0_AT_8042BBB8);
    FS(3, F(1) - F(2));
    LFS(2, R(3) + 60);
    LFS(1, R(1) + 12);
    cr_fcmp(ctx, 0, F(3), F(0));
    FS(2, F(2) - F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        LFS(1, R(3) + 64);
        cr_fcmp(ctx, 0, F(3), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
        } else {
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
            } else {
                LFS(0, R(3) + 68);
                cr_fcmp(ctx, 0, F(2), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 1;
                } else {
                    R(3) = 0;
                }
            }
        }
    }
}

/* 0x80066A40 dActorMng_c::allEnemyDeath: calls fBase_c::searchByBaseType, virtual calls, fBase_c::deleteRequest, fn_800669B0, dBaseActor_c::getCenterPos, daPyMng_c::getNumInGame, fn_800B35B0, fn_80060460, dGameCom::CreateSmallScore, daPyMng_c::addScore, fn_80060590 */
static void dactormng_allEnemyDeath(GM_CTX) {
    I2_FN(0x80066A40u);
    R(11) = R(1) + 64;
    NV_R(31, GM_HA(D_802EF340));
    NV_R(30, GM_HA(D_802EF368));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(31, D_802EF340);
    NV_R(30, D_802EF368);
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        R(4) = R(28);
        R(3) = 2;
        BL(0x80066C34u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(28, R(3));
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        if (CMPS(R(3), 0) == 0) break;
        R(4) = gm_u32(R(3) + 288);
        R(0) = R(4) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0x20u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) continue;
        }
        NV_R(25, gm_u16(R(3) + 8));
        if (CMPS(R(27), 2) != 0) {
            if (CMPU(R(25), 0x1F1u) != 0) {
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 176);
                ctx->ctr = R(12);
                { ctx->lr = 0x80066ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(28);
                BL(0x80066AE4u, hle_Delete__7fBase_cFv);
            }
        } else {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 176);
            ctx->ctr = R(12);
            { ctx->lr = 0x80066AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(28);
            BL(0x80066ABCu, hle_Delete__7fBase_cFv);
        }
        R(0) = gm_u8(R(28) + 908);
        NV_R(24, 0);
        if (CMPU(R(0), 0x3u) != 0) {
            R(0) = gm_u8(R(28) + 912);
            if (CMPS(R(0), 0) == 0) {
                NV_R(24, 1);
            }
        } else {
            R(0) = gm_u8(R(28) + 1074);
            R(3) = 0;
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
            } else {
                R(0) = gm_u8(R(28) + 912);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                NV_R(24, 1);
            }
        }
        R(0) = gm_u32(R(28) + 288);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(24, 0);
        }
        R(3) = R(26);
        R(4) = R(28);
        BL(0x80066B50u, hle_fn_800669B0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(24, 0);
        }
        if (CMPS(R(24), 0) != 0) {
            if (CMPU(R(25), 0x153u) != 0) {
                R(0) = R(27) - 1;
                if (CMPU(R(0), 0x1u) <= 0) {
                    R(4) = R(28);
                    R(3) = R(1) + 8;
                    NV_R(31, R(31) + 4);
                    NV_R(30, R(30) + 4);
                    NV_R(29, R(29) + 1);
                    BL(0x80066B90u, hle_Actor_GetVec3WithValuesAdded);
                    BL(0x80066B94u, hle_getNumInGame__9daPyMng_cFv);
                    R(0) = R(3) - 1;
                    R(0) = cntlzw(R(0));
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(29), 8) >= 0) {
                            R(3) = R(1) + 8;
                            BL(0x80066BB4u, fn_800B35B0);
                            R(3) = 0;
                            R(4) = 1;
                            R(5) = 1;
                            BL(0x80066BC4u, hle_fn_80060460);
                            continue;
                        }
                        R(4) = gm_u32(R(31));
                        R(3) = R(1) + 8;
                        R(5) = -1;
                        R(6) = 0;
                        BL(0x80066BDCu, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
                        R(3) = gm_u32(R(30));
                        R(4) = 0;
                        BL(0x80066BE8u, hle_addScore__9daPyMng_cFii);
                        continue;
                    }
                    if (CMPS(R(29), 8) >= 0) {
                        R(3) = R(1) + 8;
                        BL(0x80066BFCu, fn_800B35B0);
                        R(3) = 1;
                        BL(0x80066C04u, hle_fn_80060590);
                        continue;
                    }
                    R(4) = gm_u32(R(31));
                    R(3) = R(1) + 8;
                    R(5) = -1;
                    R(6) = 0;
                    BL(0x80066C1Cu, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
                    R(3) = gm_u32(R(30));
                    R(4) = -1;
                    BL(0x80066C28u, hle_addScore__9daPyMng_cFii);
                    continue;
                }
                continue;
            }
            continue;
        }
    }
    R(11) = R(1) + 64;
    R(3) = R(29);
}

/* 0x80066C60: calls daPyMng_c::getEntryNum, daPyMng_c::getPlayer, daPlBase_c::testFlag, virtual calls, dGameCom::rndInt, dAudio::getRemotePlayer, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; uses daPyMng_c::mActPlayerInfo, dActorMng_c::m_instance, dBgParameter_c::ms_Instance_p, dAudio::g_pSndObjMap */
static void actmng_66c60(GM_CTX) {
    I2_FN(0x80066C60u);
    R(11) = R(1) + 80;
    NV_R(31, R(3));
    BL(0x80066C7Cu, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
    R(0) = R(0) & R(3);
    R(0) = R(4) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 13);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(31) + 14);
            R(3) = (int8_t)R(3);
            BL(0x80066CACu, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
            NV_R(30, 0);
            if (CMPS(R(3), 0) == 0) {
                NV_R(30, 1);
            } else {
                R(4) = 4;
                BL(0x80066CC4u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(30, 1);
                }
                R(3) = R(29);
                R(4) = 83;
                BL(0x80066CDCu, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(30, 1);
                }
            }
            if (CMPS(R(30), 0) != 0) {
                R(0) = -1;
                gm_set_u8(R(1) + 8, R(0));
                NV_R(29, R(1) + 8);
                NV_R(28, 0);
                gm_set_u8(R(1) + 9, R(0));
                NV_R(27, 0);
                NV_R(30, 1);
                gm_set_u8(R(1) + 10, R(0));
                gm_set_u8(R(1) + 11, R(0));
                for (;;) {
                    R(3) = R(27);
                    BL(0x80066D24u, hle_getPlayer__9daPyMng_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = R(27) & 0xFFu;
                        R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                        R(0) = R(4) & R(0);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(26, R(3));
                            R(4) = 83;
                            BL(0x80066D4Cu, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) == 0) {
                                R(12) = gm_u32(R(26) + 96);
                                R(3) = R(26);
                                R(12) = gm_u32(R(12) + 224);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80066D68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                if (CMPS(R(3), 0) == 0) {
                                    gm_set_u8(R(29), R(27));
                                    NV_R(29, R(29) + 1);
                                    NV_R(28, R(28) + 1);
                                }
                            }
                        }
                    }
                    NV_R(27, R(27) + 1);
                    if (CMPS(R(27), 4) >= 0) break;
                    GM_LOOP();
                }
                if (CMPS(R(28), 0) != 0) {
                    R(3) = R(28);
                    BL(0x80066D98u, rndInt__8dGameComFUl_800B2EE0);
                    R(5) = gm_u32(DACTORMNG_C_M_INSTANCE);
                    R(4) = R(1) + 8;
                    NV_R(26, gm_u8(R(4) + R(3)));
                    R(0) = gm_u8(R(5) + 13);
                    R(0) = (int8_t)R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u8(R(5) + 15, R(0));
                    }
                    R(3) = (int8_t)R(26);
                    BL(0x80066DC0u, hle_getPlayer__9daPyMng_cFi);
                    R(3) = gm_u32(R(3) + 5332);
                    R(0) = 3;
                    R(3) = R(3) + 1;
                    gm_set_u8(R(31) + 13, R(3));
                    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
                    gm_set_u8(R(3) + 14, R(26));
                    gm_set_u32(R(31) + 52, R(0));
                    gm_set_u8(R(31) + 64, R(26));
                }
            }
        }
        R(3) = gm_u32(R(31) + 52);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 52, R(0));
        }
        R(0) = gm_u32(R(31) + 52);
        if (CMPS(R(0), 1) == 0) {
            R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            LFS(0, F_0_AT_8042BBB8);
            LFS(1, R(3) + 72);
            STFS(R(1) + 32, 1);
            LFS(1, R(3) + 76);
            STFS(R(1) + 36, 1);
            STFS(R(1) + 40, 0);
            R(3) = gm_u8(R(31) + 64);
            R(3) = (int8_t)R(3);
            BL(0x80066E28u, hle_getRemotePlayer__6dAudioFi);
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            NV_R(30, R(3));
            R(3) = R(1) + 24;
            R(4) = R(1) + 32;
            BL(0x80066E3Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(29);
            R(6) = R(30);
            R(5) = R(1) + 24;
            R(4) = 679;
            BL(0x80066E50u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = gm_u8(R(31) + 64);
            R(3) = (int8_t)R(3);
            BL(0x80066E5Cu, hle_getRemotePlayer__6dAudioFi);
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            NV_R(29, R(3));
            R(3) = R(1) + 16;
            R(4) = R(1) + 32;
            BL(0x80066E70u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(30);
            R(6) = R(29);
            R(5) = R(1) + 16;
            R(4) = 678;
            BL(0x80066E84u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(11) = R(1) + 80;
}

/* 0x80066EA0: calls fn_800DBE80 */
static void actmng_66ea0(GM_CTX) {
    R(0) = gm_u8(R(3) + 13);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = -1;
    } else {
        R(4) = gm_u8(R(3) + 14);
        R(4) = (int8_t)R(4);
    }
    fn_800DBE80(ctx, base);                  /* (a tail call: b) */
}

/* 0x80066EC0: calls fBase_c::search, virtual calls, fBase_c::searchByBaseType */
static void actmng_66ec0(GM_CTX) {
    I2_FN(0x80066EC0u);
    NV_R(31, 0);
    for (;;) {
        R(4) = R(31);
        R(3) = 411;
        BL(0x80066F04u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 11);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 92);
            ctx->ctr = R(12);
            { ctx->lr = 0x80066EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            continue;
        }
    }
    NV_R(31, 0);
    for (;;) {
        R(4) = R(31);
        R(3) = 2;
        BL(0x80066F50u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + 8);
        if (CMPU(R(0), 0x19Bu) != 0) {
            R(0) = gm_u8(R(3) + 11);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x80066F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                continue;
            }
            continue;
        }
    }
}

/* 0x80066F70: calls fn_80066C60, fn_80066EA0 */
static void actmng_66f70(GM_CTX) {
    I2_FN(0x80066F70u);
    NV_R(31, R(3));
    BL(0x80066F88u, hle_fn_80066C60);
    R(3) = R(31);
    BL(0x80066F90u, hle_fn_80066EA0);
}

/* ================================================================== 80066FB0-80068040: astate */
/* dActorState_c / dActorMultiState_c (d_actor_state.cpp; template copies in gm_state_ids.c) */

/* 0x80066FB0: uses dStateBase_c::mNoState */
static void astate_66fb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80066FC0 dActorState_c::__ct: calls dActor_c::dActor_c, sStateMethodUsr_FI_c::sStateMethodUsr_FI_c; uses dStateBase_c::mNoState */
static void dactorstate__ct(GM_CTX) {
    I2_FN(0x80066FC0u);
    NV_R(31, R(3));
    BL(0x80066FD8u, hle___ct__13dStageActor_cFv);
    R(3) = GM_HA(D_8030ECA0);
    R(10) = GM_HA(D_8030EDB0);
    R(9) = GM_HA(D_802FEAF8);
    R(8) = GM_HA(D_8030EDE0);
    R(7) = GM_HA(D_8030EDF8);
    R(3) = D_8030ECA0;
    R(10) = D_8030EDB0;
    R(9) = D_802FEAF8;
    R(8) = D_8030EDE0;
    R(7) = D_8030EDF8;
    R(0) = 0;
    R(6) = GM_HA(DSTATEBASE_C_MNOSTATE);
    gm_set_u32(R(31) + 96, R(3));
    R(5) = R(31) + 924;
    R(4) = R(31) + 920;
    R(3) = R(31) + 940;
    gm_set_u32(R(31) + 916, R(10));
    R(6) = DSTATEBASE_C_MNOSTATE;
    gm_set_u32(R(31) + 920, R(9));
    gm_set_u32(R(31) + 924, R(8));
    gm_set_u32(R(31) + 928, R(7));
    gm_set_u32(R(31) + 932, R(31));
    gm_set_u32(R(31) + 936, R(0));
    BL(0x80067038u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = GM_HA(D_8030ED80);
    R(3) = R(31);
    R(4) = D_8030ED80;
    gm_set_u32(R(31) + 916, R(4));
}

/* 0x80067060: calls __dl__FPv */
static void astate_67060(GM_CTX) {
    I2_FN(0x80067060u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80067088u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x800670A0: calls __dl__FPv */
static void astate_670a0(GM_CTX) {
    I2_FN(0x800670A0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x800670C8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x800670E0: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_670e0(GM_CTX) {
    I2_FN(0x800670E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80067114u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80067124u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80067140: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_67140(GM_CTX) {
    I2_FN(0x80067140u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80067178u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80067188u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800671B0 dActorState_c::__dt: calls dStateMgrBase_c::__dt, dStageActor_c::__dt, fBase_c::operator */
static void dactorstate__dt(GM_CTX) {
    I2_FN(0x800671B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x394u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800671F0u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x800671FCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8006720Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80067230 dActorState_c::beginState_Gegneric: a leaf (its arguments' fields only) */
static void dactorstate_beginState_Gegneric(GM_CTX) {

}

/* 0x80067240 dActorState_c::endState_Gegneric: a leaf (its arguments' fields only) */
static void dactorstate_endState_Gegneric(GM_CTX) {

}

/* 0x80067250 dActorState_c::executeState_Gegneric: a leaf (its arguments' fields only) */
static void dactorstate_executeState_Gegneric(GM_CTX) {

}

/* 0x80067260: uses dStateBase_c::mNoState */
static void astate_67260(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80067270: calls dStateMgrBase_c::__dt, dStageActor_c::__dt, fBase_c::operator */
static void astate_67270(GM_CTX) {
    I2_FN(0x80067270u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x394u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(31); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x800672C0u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
                { uint32_t a_ = R(31); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x800672DCu, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x800672E8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x800672F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80067320: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_67320(GM_CTX) {
    I2_FN(0x80067320u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80067364u, hle___dt__15dStateMgrBase_cFv);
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
                        BL(0x80067380u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80067390u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800673B0: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_673b0(GM_CTX) {
    I2_FN(0x800673B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800673F0u, hle___dt__15dStateMgrBase_cFv);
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
                    BL(0x8006740Cu, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8006741Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80067440: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_67440(GM_CTX) {
    I2_FN(0x80067440u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80067478u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80067488u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800674B0: calls dStateMgrBase_c::__dt, __dl__FPv */
static void astate_674b0(GM_CTX) {
    I2_FN(0x800674B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800674E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800674F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80067510: calls __dl__FPv */
static void astate_67510(GM_CTX) {
    I2_FN(0x80067510u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80067538u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80067550: calls __dl__FPv */
static void astate_67550(GM_CTX) {
    I2_FN(0x80067550u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80067578u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80067590 dActorMultiState_c::_vfD8: a leaf (its arguments' fields only) */
static void dactormultistate__vfD8(GM_CTX) {

}

/* 0x800675A0 dActorMultiState_c::_vfE0: a leaf (its arguments' fields only) */
static void dactormultistate__vfE0(GM_CTX) {

}

/* 0x800675B0 dActorMultiState_c::_vfDC: a leaf (its arguments' fields only) */
static void dactormultistate__vfDC(GM_CTX) {

}

/* 0x800675C0: calls virtual calls */
static void astate_675c0(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800675D0: calls virtual calls */
static void astate_675d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800675F0: calls virtual calls */
static void astate_675f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80067600: calls virtual calls */
static void astate_67600(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80067610: calls virtual calls */
static void astate_67610(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80067620: calls virtual calls */
static void astate_67620(GM_CTX) {
    I2_FN(0x80067620u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80067650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}

/* 0x80067680: a leaf (its arguments' fields only) */
static void astate_67680(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4), R(0));
}

/* 0x80067690: calls virtual calls */
static void astate_67690(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800676B0: calls virtual calls */
static void astate_676b0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800676D0: calls virtual calls */
static void astate_676d0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800676F0: calls virtual calls */
static void astate_676f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80067700: calls virtual calls */
static void astate_67700(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80067830: calls fn_80066FB0, sStateID_c::sStateID_c, __register_global_object, fn_80067260; uses "dActorState_c::StateID_Gegneric", "dActorMultiState_c::StateID_GegnericMulti" */
static void astate_67830(GM_CTX) {
    I2_FN(0x80067830u);
    R(11) = R(1) + 112;
    NV_R(31, GM_HA(D_8030EBB8));
    NV_R(30, GM_HA(D_80355E68));
    NV_R(31, D_8030EBB8);
    R(5) = D_8030EE90;
    R(11) = gm_u32(D_8030EBB8 + 0x2D8);
    R(4) = D_8030EE9C;
    R(3) = D_8030EEA8;
    R(10) = gm_u32(D_8030EE90 + 0x4);
    NV_R(30, D_80355E68);
    R(9) = gm_u32(D_8030EE90 + 0x8);
    NV_R(28, STR_8030EED8);
    R(8) = gm_u32(D_8030EBB8 + 0x2E4);
    R(7) = gm_u32(D_8030EE9C + 0x4);
    R(6) = gm_u32(D_8030EE9C + 0x8);
    R(5) = gm_u32(D_8030EBB8 + 0x2F0);
    R(4) = gm_u32(D_8030EEA8 + 0x4);
    R(0) = gm_u32(D_8030EEA8 + 0x8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x800678B0u, hle_fn_80066FB0);
    NV_R(27, R(3));
    R(4) = R(28);
    R(3) = D_80355E74;
    BL(0x800678C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355E74;
    NV_R(29, gm_u32(R(1) + 68));
    NV_R(28, gm_u32(R(1) + 72));
    R(6) = GM_HA(D_8030EF8C);
    R(12) = gm_u32(R(1) + 76);
    R(6) = D_8030EF8C;
    R(11) = gm_u32(R(1) + 56);
    R(4) = GM_HA(FN_80067A80);
    R(10) = gm_u32(R(1) + 60);
    R(4) = FN_80067A80;
    R(9) = gm_u32(R(1) + 64);
    R(5) = D_80355E68;
    R(8) = gm_u32(R(1) + 44);
    R(7) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(D_80355E74 + 0xC, R(29));
    gm_set_u32(D_80355E74 + 0x10, R(28));
    gm_set_u32(D_80355E74 + 0x14, R(12));
    gm_set_u32(D_80355E74 + 0x18, R(11));
    gm_set_u32(D_80355E74 + 0x1C, R(10));
    gm_set_u32(D_80355E74 + 0x20, R(9));
    gm_set_u32(D_80355E74 + 0x24, R(8));
    gm_set_u32(D_80355E74 + 0x28, R(7));
    gm_set_u32(D_80355E74 + 0x2C, R(0));
    gm_set_u32(D_80355E68 + 0xC, R(6));
    gm_set_u32(D_80355E74 + 0x30, R(27));
    BL(0x8006792Cu, __register_global_object_802DC780);
    R(5) = D_8030EEB4;
    R(4) = D_8030EEC0;
    R(3) = D_8030EECC;
    R(11) = gm_u32(D_8030EBB8 + 0x2FC);
    R(10) = gm_u32(D_8030EEB4 + 0x4);
    NV_R(27, STR_8030EEF8);
    R(9) = gm_u32(D_8030EEB4 + 0x8);
    R(8) = gm_u32(D_8030EBB8 + 0x308);
    R(7) = gm_u32(D_8030EEC0 + 0x4);
    R(6) = gm_u32(D_8030EEC0 + 0x8);
    R(5) = gm_u32(D_8030EBB8 + 0x314);
    R(4) = gm_u32(D_8030EECC + 0x4);
    R(0) = gm_u32(D_8030EECC + 0x8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x80067988u, hle_fn_80067260);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = D_80355EB4;
    BL(0x80067998u, hle___ct__12dStateBase_cFPCc);
    R(3) = D_80355EB4;
    NV_R(29, gm_u32(R(1) + 32));
    NV_R(31, gm_u32(R(1) + 36));
    R(6) = GM_HA(D_8030EF24);
    R(12) = gm_u32(R(1) + 40);
    R(6) = D_8030EF24;
    R(11) = gm_u32(R(1) + 20);
    R(4) = GM_HA(FN_80067B40);
    R(10) = gm_u32(R(1) + 24);
    R(4) = FN_80067B40;
    R(9) = gm_u32(R(1) + 28);
    R(5) = D_80355EA8;
    R(8) = gm_u32(R(1) + 8);
    R(7) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(D_80355EB4 + 0xC, R(29));
    gm_set_u32(D_80355EB4 + 0x10, R(31));
    gm_set_u32(D_80355EB4 + 0x14, R(12));
    gm_set_u32(D_80355EB4 + 0x18, R(11));
    gm_set_u32(D_80355EB4 + 0x1C, R(10));
    gm_set_u32(D_80355EB4 + 0x20, R(9));
    gm_set_u32(D_80355EB4 + 0x24, R(8));
    gm_set_u32(D_80355EB4 + 0x28, R(7));
    gm_set_u32(D_80355EB4 + 0x2C, R(0));
    gm_set_u32(D_80355E68 + 0x4C, R(6));
    gm_set_u32(D_80355EB4 + 0x30, R(28));
    BL(0x80067A04u, __register_global_object_802DC780);
    R(11) = R(1) + 112;
}

/* ================================================================== 80068040-80069020: acmng */
/* dActorCreateMng_c (d_actorcreate_manager.cpp; its older natives stay in gm_d_actorcreate.c) */

/* 0x80068140 (NSMBW-Decomp: dActorCreateMng_c::setMapActorCreate_next): calls dActorCreateMng_c::MapActorInital_next; uses dInfo_c::mGameFlag */
static void dactorcreatemng_setMapActorCreate_next(GM_CTX) {
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 3018);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 125;
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = R(3) + R(5);
        R(5) = R(5) + 8;
        R(0) = gm_u8(R(4) + 2016);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2016, R(0));
        R(0) = gm_u8(R(4) + 2017);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2017, R(0));
        R(0) = gm_u8(R(4) + 2018);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2018, R(0));
        R(0) = gm_u8(R(4) + 2019);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2019, R(0));
        R(0) = gm_u8(R(4) + 2020);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2020, R(0));
        R(0) = gm_u8(R(4) + 2021);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2021, R(0));
        R(0) = gm_u8(R(4) + 2022);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2022, R(0));
        R(0) = gm_u8(R(4) + 2023);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 2023, R(0));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(3) + 3020, R(0));
    gm_set_u32(R(3) + 3024, R(0));
    gm_set_u32(R(3) + 3028, R(0));
    gm_set_u32(R(3) + 3032, R(0));
    hle_fn_80068230(ctx, base);                  /* (a tail call: b) */
}

/* 0x80068230 (NSMBW-Decomp: dActorCreateMng_c::MapActorInital_next): calls dActorCreateMng_c::MapActorInitialCreate; uses dScStage_c::m_instance, dCd_c::m_instance */
static void dactorcreatemng_MapActorInital_next(GM_CTX) {
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (int32_t)R(0) * 944;
    R(5) = R(5) + R(0);
    R(0) = gm_u32(R(5) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(5) = 0;
    }
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(8) = 1;
    R(0) = gm_u8(R(4) + 4623);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = R(5) + R(0);
    R(5) = gm_u32(R(7) + 688);
    R(4) = gm_u32(R(7) + 176);
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(6) = R(3) + R(5);
    R(5) = R(3) + R(0);
    R(7) = gm_u32(R(7) + 432);
    R(5) = R(5) + 16;
    R(6) = R(6) + 2016;
    hle_fn_80068320(ctx, base);                  /* (a tail call: b) */
}

/* 0x800682F0 (NSMBW-Decomp: dActorCreateMng_c::processGroupId): calls dActorGroupIdMng_c::process; uses dActorGroupIdMng_c::m_instance */
static void dactorcreatemng_processGroupId(GM_CTX) {
    R(0) = gm_u32(R(4) + 8);
    R(7) = R(6);
    R(3) = gm_u32(DACTORGROUPIDMNG_C_M_INSTANCE);
    R(6) = R(5);
    R(5) = rotl32(R(0), 8) & 0xFFu;
    hle_process__18dActorGroupIdMng_cFP13sMapActorDataiUci(ctx, base);                  /* (a tail call: b) */
}

/* 0x80068310 (NSMBW-Decomp: dActorCreateMng_c::GroupIdCheck): a leaf (its arguments' fields only) */
static void dactorcreatemng_GroupIdCheck(GM_CTX) {
    R(0) = rotl32(R(4), 8) & 0xFFu;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* ================================================================== 80069020-80069240: heapa */
/* dHeapAllocator_c */

/* 0x80069020 dHeapAllocator_c::__ct: calls fn_8016A740 */
static void dheapallocator__ct(GM_CTX) {
    I2_FN(0x80069020u);
    NV_R(31, R(3));
    BL(0x80069038u, hle_fn_8016A740);
    R(4) = GM_HA(D_8030EFF8);
    R(3) = R(31);
    R(4) = D_8030EFF8;
    gm_set_u32(R(31) + 16, R(4));
}

/* 0x80069060 dHeapAllocator_c::__dt: calls fn_8016A780, __dl__FPv */
static void dheapallocator__dt(GM_CTX) {
    I2_FN(0x80069060u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x8006908Cu, hle_fn_8016A780);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8006909Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800690C0 dHeapAllocator_c::createFrmHeap: calls fn_8016A7F0 */
static void dheapallocator_createFrmHeap(GM_CTX) {
    R(0) = R(4) + 0x10000u;
    R(8) = 0;
    if (CMPU(R(0), 0xFFFFu) != 0) {
        R(8) = R(8) | 0x1u;
    }
    hle_fn_8016A7F0(ctx, base);                  /* (a tail call: b) */
}

/* 0x800690E0 dHeapAllocator_c::adjustFrmHeap: calls fn_8016A8E0 */
static void dheapallocator_adjustFrmHeap(GM_CTX) {
    hle_fn_8016A8E0(ctx, base);                  /* (a tail call: b) */
}

/* 0x800690F0: uses dAttention_c::mspInstance */
static void heapa_690f0(GM_CTX) {
    R(4) = D_8030F010;
    gm_set_u32(R(3), R(4));
    gm_set_u32(DATTENTION_C_MSPINSTANCE, R(3));
}

/* 0x80069110: calls __dl__FPv */
static void heapa_69110(GM_CTX) {
    I2_FN(0x80069110u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80069138u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80069150: a leaf (its arguments' fields only) */
static void heapa_69150(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 48, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 64, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 68, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 72, R(0));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 76, R(0));
    gm_set_u32(R(3) + 36, R(0));
    gm_set_u32(R(3) + 80, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u32(R(3) + 84, R(0));
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x800691B0: a leaf (its arguments' fields only) */
static void heapa_691b0(GM_CTX) {
    R(4) = 0;
    gm_set_u32(R(3) + 4, R(4));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(3) + 48, R(0));
    gm_set_u32(R(3) + 8, R(4));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 12, R(4));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 16, R(4));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u32(R(3) + 20, R(4));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(3) + 64, R(0));
    gm_set_u32(R(3) + 24, R(4));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(3) + 68, R(0));
    gm_set_u32(R(3) + 28, R(4));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(3) + 72, R(0));
    gm_set_u32(R(3) + 32, R(4));
    R(0) = gm_u32(R(3) + 36);
    gm_set_u32(R(3) + 76, R(0));
    gm_set_u32(R(3) + 36, R(4));
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(3) + 80, R(0));
    gm_set_u32(R(3) + 40, R(4));
    R(0) = gm_u32(R(3) + 44);
    gm_set_u32(R(3) + 84, R(0));
    gm_set_u32(R(3) + 44, R(4));
}

/* ================================================================== 80069240-80069530: attn */
/* dAttention_c */

/* 0x80069240 dAttention_c::entry: a leaf (its arguments' fields only) */
static void dattention_entry(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 10) >= 0) return;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    gm_set_u32(R(5) + 8, R(4));
    R(4) = gm_u32(R(3) + 4);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80069270 dAttention_c::search: calls fManager_c::searchBaseByID, virtual calls */
static void dattention_search(GM_CTX) {
    I2_FN(0x80069270u);
    R(11) = R(1) + 64;
    NV_R(31, GM_HA(D_802EF398));
    LFS(29, F_M1);
    LFS(31, F_0_AT_8042BBEC);
    NV_R(29, R(3));
    NV_R(26, R(4));
    NV_R(31, D_802EF398);
    NV_R(28, 0);
    NV_R(27, 0);
    for (;;) {
        R(3) = gm_u32(R(29) + 48);
        BL(0x800692C4u, hle_search__7fBase_cFUi);
        NV_R(30, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 288);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 96);
                R(4) = R(30);
                R(0) = gm_u32(R(3) + 896);
                R(3) = R(1) + 16;
                R(12) = gm_u32(R(12) + 112);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(30, R(31) + R(0));
                ctx->ctr = R(12);
                { ctx->lr = 0x80069300u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + 96);
                R(4) = R(30);
                R(3) = R(1) + 8;
                R(12) = gm_u32(R(12) + 112);
                ctx->ctr = R(12);
                { ctx->lr = 0x80069318u; ppc_call_indirect(ctx, base, ctx->ctr); }
                LFS(3, R(1) + 12);
                cr_fcmp(ctx, 0, F(29), F(31));
                LFS(2, R(26) + 4);
                LFS(1, R(1) + 16);
                LFS(0, R(26));
                FS(2, F(3) - F(2));
                FS(0, F(1) - F(0));
                STFS(R(1) + 28, 2);
                STFS(R(1) + 24, 0);
                if (!CR_BIT(ctx, 0)) {
                    FS(1, F(0) * F(0));
                    FS(0, F(2) * F(2));
                    FS(0, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(29), F(0));
                    if (CR_BIT(ctx, 1)) {
                        NV_R(28, R(30));
                        FMR(29, 0);
                    }
                } else {
                    cr_fcmp(ctx, 0, F(30), F(31));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(1) + 24);
                        NV_R(28, R(30));
                        LFS(0, R(1) + 28);
                        FS(1, F(1) * F(1));
                        FS(0, F(0) * F(0));
                        FS(29, F(1) + F(0));
                    } else {
                        FS(1, F(0) * F(0));
                        FS(0, F(2) * F(2));
                        FS(0, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(30), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(1, R(1) + 24);
                            NV_R(28, R(30));
                            LFS(0, R(1) + 28);
                            FS(1, F(1) * F(1));
                            FS(0, F(0) * F(0));
                            FS(29, F(1) + F(0));
                        }
                    }
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 10) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    R(11) = R(1) + 64;
}

/* 0x800693E0 dAttention_c::searchPlayer: calls daPyMng_c::getPlayer, fn_8004DD00, virtual calls, daPlBase_c::testFlag */
static void dattention_searchPlayer(GM_CTX) {
    I2_FN(0x800693E0u);
    R(11) = R(1) + 64;
    LFS(31, F_65536);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x80069418u, hle_getPlayer__9daPyMng_cFi);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) != 0) {
            if (CMPU(R(3), R(27)) != 0) {
                BL(0x80069430u, hle_fn_8004DD00);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = R(31);
                    R(3) = R(1) + 16;
                    R(12) = gm_u32(R(12) + 112);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80069450u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = R(31);
                    R(3) = R(1) + 8;
                    R(12) = gm_u32(R(12) + 112);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80069468u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(3, R(1) + 12);
                    R(3) = R(31);
                    LFS(2, R(28) + 4);
                    R(4) = 83;
                    LFS(1, R(1) + 16);
                    LFS(0, R(28));
                    FS(2, F(3) - F(2));
                    FS(0, F(1) - F(0));
                    STFS(R(1) + 28, 2);
                    STFS(R(1) + 24, 0);
                    BL(0x80069494u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        LFS(1, R(1) + 24);
                        LFS(0, R(1) + 28);
                        FS(1, F(1) * F(1));
                        FS(0, F(0) * F(0));
                        FS(0, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(0), F(31));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            FMR(31, 0);
                            NV_R(30, R(31));
                        }
                    }
                }
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(11) = R(1) + 64;
}

/* 0x80069500: a leaf (its arguments' fields only) */
static void attn_69500(GM_CTX) {
    R(0) = 1;
    gm_set_u8(D_80429D68, R(0));
}

/* 0x80069510: a leaf (its arguments' fields only) */
static void attn_69510(GM_CTX) {
    R(0) = 0;
    gm_set_u8(D_80429D68, R(0));
}

/* 0x80069520: a leaf (its arguments' fields only) */
static void attn_69520(GM_CTX) {
    R(3) = gm_u8(D_80429D68);
}

/* ================================================================== 80069530-8006C090: audio */
/* dAudio (the game's sound glue: the scene sound, the BGM info, the sound objects; setMainBgmNo /
 * setBgmMode stay hooked by rt_lyt.c) */

/* 0x80069530 dAudio::getRemotePlayer: calls fn_80069520 */
static void daudio_getRemotePlayer(GM_CTX) {
    I2_FN(0x80069530u);
    NV_R(31, R(3));
    BL(0x80069548u, hle_fn_80069520);
    if (CMPS(R(3), 0) == 0) {
        R(3) = GM_HA(D_802EF3A8);
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(3) = D_802EF3A8;
        R(3) = gm_u32(R(3) + R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80069580: calls fn_8019CE70; uses SndSceneMgr::sInstance */
static void audio_69580(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CE70(ctx, base);                  /* (a tail call: b) */
}

/* 0x80069590: calls fn_8019CEF0; uses SndSceneMgr::sInstance */
static void audio_69590(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CEF0(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695A0: calls fn_8019CD30; uses SndSceneMgr::sInstance */
static void audio_695a0(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CD30(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695B0: calls fn_8019CD70; uses SndSceneMgr::sInstance */
static void audio_695b0(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CD70(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695C0: calls fn_8019CE00; uses SndSceneMgr::sInstance */
static void audio_695c0(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CE00(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695D0: calls fn_80194D40; uses SndAudioMgr::sInstance */
static void audio_695d0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    fn_80194D40(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695E0: calls fn_80194DF0; uses SndAudioMgr::sInstance */
static void audio_695e0(GM_CTX) {
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    fn_80194DF0(ctx, base);                  /* (a tail call: b) */
}

/* 0x800695F0: calls fn_8019CFB0; uses SndSceneMgr::sInstance */
static void audio_695f0(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019CFB0(ctx, base);                  /* (a tail call: b) */
}

/* 0x80069600: calls fn_8019D040; uses SndSceneMgr::sInstance */
static void audio_69600(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019D040(ctx, base);                  /* (a tail call: b) */
}

/* 0x80069610: uses dInfo_c::mGameFlag, dInfo_c::m_startGameInfo */
static void audio_69610(GM_CTX) {
    if (CMPS(R(3), 7) != 0) {
        if (!CR_BIT(ctx, 0)) {
            if (CMPS(R(3), 11) == 0) {
                R(3) = 6;
                return;
            }
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(3), 711) != 0) {
                    for (;;) {
                        GM_LOOP();
                    }
                }
                R(3) = 19;
                return;
            }
            if (CMPS(R(3), 9) == 0) {
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                R(3) = 18;
                R(0) = R(0) & 0x10u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) return;
                R(3) = 20;
                return;
            }
            if (!CR_BIT(ctx, 0)) {
                R(3) = 5;
                return;
            }
            R(3) = GM_HA(D_802EF3E0);
            R(0) = rotl32(R(4), 2) & 0xCu;
            R(3) = D_802EF3E0;
            R(3) = gm_u32(R(3) + R(0));
            return;
        }
        if (CMPS(R(3), 3) == 0) {
            R(3) = GM_HA(D_802EF3B8);
            R(0) = rotl32(R(4), 2) & 0x3Cu;
            R(3) = D_802EF3B8;
            R(3) = gm_u32(R(3) + R(0));
            return;
        }
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(3), 0) != 0) {
                for (;;) {
                    GM_LOOP();
                }
            }
            R(3) = 0;
            return;
        }
        if (CMPS(R(3), 5) == 0) {
            R(4) = GM_HA(DINFO_C_M_STARTGAMEINFO);
            R(3) = 17;
            R(4) = DINFO_C_M_STARTGAMEINFO;
            R(4) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
            R(0) = R(4) - 2;
            if (CMPU(R(0), 0x1u) > 0) return;
            R(3) = 3;
            return;
        }
        if (CR_BIT(ctx, 0)) {
            R(3) = 2;
            return;
        }
        R(4) = GM_HA(DINFO_C_M_STARTGAMEINFO);
        R(3) = 2;
        R(4) = DINFO_C_M_STARTGAMEINFO;
        R(0) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
        if (CMPS(R(0), 2) != 0) return;
        R(3) = 3;
        return;
        for (;;) {
            GM_LOOP();
        }
    }
    R(4) = GM_HA(DINFO_C_M_STARTGAMEINFO);
    R(3) = 17;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(4) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x1u) > 0) return;
    R(3) = 3;
}

/* 0x80069720 dAudio::init: calls fn_8016E630, EGG::Heap::becomeCurrentHeap, fn_80194950, fn_802D4830, virtual calls, dHbm::Manage_c::GetInstance, dReset::Manage_c::GetInstance; uses SndAudioMgr::sInstance */
static void daudio_init(GM_CTX) {
    I2_FN(0x80069720u);
    R(5) = GM_HA(D_8030F044);
    R(4) = R(3);
    R(6) = 32;
    R(5) = D_8030F044;
    R(7) = 0;
    NV_R(31, 0xD00000u);
    R(3) = R(31) + 4096;
    BL(0x80069758u, hle_fn_8016E630);
    NV_R(30, R(3));
    BL(0x80069760u, becomeCurrentHeap__Q23EGG4HeapFv_802B9170);
    NV_R(29, R(3));
    BL(0x80069768u, fn_80194950);
    R(3) = R(1) + 8;
    BL(0x80069770u, hle_fn_802D4830);
    gm_set_u32(R(1) + 8, R(30));
    R(4) = R(1) + 8;
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    gm_set_u32(R(1) + 36, R(31));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x80069790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80069794u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    R(4) = FN_800695A0;
    gm_set_u32(R(3) + 484, R(4));
    BL(0x800697A4u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    R(4) = FN_800695B0;
    gm_set_u32(R(3) + 488, R(4));
    BL(0x800697B4u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    R(4) = FN_800695C0;
    gm_set_u32(R(3) + 492, R(4));
    BL(0x800697C4u, GetInstance__Q26dReset8Manage_cFv_80107F10);
    R(4) = FN_800695D0;
    gm_set_u32(R(3) + 52, R(4));
    BL(0x800697D4u, GetInstance__Q26dReset8Manage_cFv_80107F10);
    R(4) = FN_800695E0;
    gm_set_u32(R(3) + 56, R(4));
    R(3) = R(30);
    R(12) = gm_u32(R(30));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x800697F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x800697FCu, becomeCurrentHeap__Q23EGG4HeapFv_802B9170);
}

/* 0x80069820 dAudio::createSndObjctCmn: calls __nw__FUl, NMSndObjectBase::__ct, __construct_array, SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii; uses SndAudioMgr::sInstance, dAudio::g_pSndObjEmy, dAudio::g_pSndObjMap */
static void daudio_createSndObjctCmn(GM_CTX) {
    I2_FN(0x80069820u);
    R(3) = 380;
    BL(0x80069838u, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(4) = 1;
        R(5) = gm_u32(R(5) + 1468);
        BL(0x80069854u, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
        R(3) = GM_HA(D_8030F154);
        R(4) = GM_HA(FN_800699D0);
        R(3) = D_8030F154;
        R(5) = GM_HA(FN_80069A00);
        gm_set_u32(R(31), R(3));
        R(3) = R(31) + 100;
        R(4) = FN_800699D0;
        R(5) = FN_80069A00;
        R(6) = 20;
        R(7) = 14;
        BL(0x80069880u, __construct_array_802DC9A0);
        R(3) = R(31);
        R(4) = 0;
        R(5) = 12;
        BL(0x80069890u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(0) = 14;
        gm_set_u32(R(31) + 84, R(0));
        R(0) = 1;
        R(3) = GM_HA(D_8030F120);
        gm_set_u32(R(31) + 88, R(0));
        R(3) = D_8030F120;
        gm_set_u32(R(31), R(3));
    }
    gm_set_u32(DAUDIO_G_PSNDOBJEMY, R(31));
    R(3) = 380;
    BL(0x800698B8u, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(4) = 1;
        R(5) = gm_u32(R(5) + 1468);
        BL(0x800698D4u, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
        R(3) = GM_HA(D_8030F154);
        R(4) = GM_HA(FN_800699D0);
        R(3) = D_8030F154;
        R(5) = GM_HA(FN_80069A00);
        gm_set_u32(R(31), R(3));
        R(3) = R(31) + 100;
        R(4) = FN_800699D0;
        R(5) = FN_80069A00;
        R(6) = 20;
        R(7) = 14;
        BL(0x80069900u, __construct_array_802DC9A0);
        R(3) = R(31);
        R(4) = 0;
        R(5) = 12;
        BL(0x80069910u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(0) = 14;
        gm_set_u32(R(31) + 84, R(0));
        R(0) = 1;
        R(3) = GM_HA(D_8030F0B8);
        gm_set_u32(R(31) + 88, R(0));
        R(3) = D_8030F0B8;
        gm_set_u32(R(31), R(3));
    }
    gm_set_u32(DAUDIO_G_PSNDOBJMAP, R(31));
    R(3) = 116;
    BL(0x80069938u, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(4) = 1;
        R(5) = gm_u32(R(5) + 1468);
        BL(0x80069954u, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
        R(3) = GM_HA(D_8030F0F0);
        R(4) = GM_HA(FN_80069B60);
        R(3) = D_8030F0F0;
        R(5) = GM_HA(FN_80069B70);
        gm_set_u32(R(31), R(3));
        R(3) = R(31) + 100;
        R(4) = FN_80069B60;
        R(5) = FN_80069B70;
        R(6) = 4;
        R(7) = 4;
        BL(0x80069980u, __construct_array_802DC9A0);
        R(3) = R(31);
        R(4) = 0;
        R(5) = 2;
        BL(0x80069990u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(0) = 4;
        gm_set_u32(R(31) + 84, R(0));
        R(0) = 1;
        R(3) = GM_HA(D_8030F058);
        gm_set_u32(R(31) + 88, R(0));
        R(3) = D_8030F058;
        gm_set_u32(R(31), R(3));
    }
    gm_set_u32(D_80429D64, R(31));
}

/* 0x800699D0: a leaf (its arguments' fields only) */
static void audio_699d0(GM_CTX) {
    LFS(0, F_1_AT_8042BBF8);
    R(5) = 0;
    R(4) = -1;
    R(0) = 64;
    gm_set_u32(R(3), R(5));
    gm_set_u32(R(3) + 4, R(4));
    STFS(R(3) + 12, 0);
    gm_set_u32(R(3) + 16, R(0));
}

/* 0x80069A00: calls DetachSound__Q34nw4r3snd11SoundHandleFv, __dl__FPv */
static void audio_69a00(GM_CTX) {
    I2_FN(0x80069A00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80069A2Cu, DetachSound__Q34nw4r3snd11SoundHandleFv_8027A200);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069A3Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069A60: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69a60(GM_CTX) {
    I2_FN(0x80069A60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(FN_80069A00);
        R(5) = 20;
        R(4) = FN_80069A00;
        R(6) = 14;
        R(3) = R(3) + 100;
        BL(0x80069A9Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80069AA8u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069AB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069AE0: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69ae0(GM_CTX) {
    I2_FN(0x80069AE0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(FN_80069A00);
            R(5) = 20;
            R(4) = FN_80069A00;
            R(6) = 14;
            R(3) = R(3) + 100;
            BL(0x80069B20u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80069B2Cu, __dt__15NMSndObjectBaseFv_80197380);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069B3Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069B60: a leaf (its arguments' fields only) */
static void audio_69b60(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3), R(0));
}

/* 0x80069B70: calls DetachSound__Q34nw4r3snd11SoundHandleFv, __dl__FPv */
static void audio_69b70(GM_CTX) {
    I2_FN(0x80069B70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80069B9Cu, DetachSound__Q34nw4r3snd11SoundHandleFv_8027A200);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069BACu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069BD0: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69bd0(GM_CTX) {
    I2_FN(0x80069BD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(FN_80069B70);
        R(5) = 4;
        R(4) = FN_80069B70;
        R(6) = 4;
        R(3) = R(3) + 100;
        BL(0x80069C0Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80069C18u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069C28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069C50 dAudio::deleteSndObjctCmn: calls virtual calls; uses dAudio::g_pSndObjEmy, dAudio::g_pSndObjMap */
static void daudio_deleteSndObjctCmn(GM_CTX) {
    I2_FN(0x80069C50u);
    R(3) = gm_u32(DAUDIO_G_PSNDOBJEMY);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3));
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80069C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = 0;
        gm_set_u32(DAUDIO_G_PSNDOBJEMY, R(0));
    }
    R(3) = gm_u32(DAUDIO_G_PSNDOBJMAP);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3));
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80069CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = 0;
        gm_set_u32(DAUDIO_G_PSNDOBJMAP, R(0));
    }
    R(3) = gm_u32(D_80429D64);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3));
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80069CD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = 0;
        gm_set_u32(D_80429D64, R(0));
    }
}

/* 0x80069CF0: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69cf0(GM_CTX) {
    I2_FN(0x80069CF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(FN_80069A00);
                R(5) = 20;
                R(4) = FN_80069A00;
                R(6) = 14;
                R(3) = R(3) + 100;
                BL(0x80069D34u, __destroy_arr_802DCA98);
                R(3) = R(30);
                R(4) = 0;
                BL(0x80069D40u, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069D50u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069D70: calls fn_80198BB0, __dl__FPv */
static void audio_69d70(GM_CTX) {
    I2_FN(0x80069D70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x80069D9Cu, fn_80198BB0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069DACu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069DD0: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69dd0(GM_CTX) {
    I2_FN(0x80069DD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(FN_80069B70);
                R(5) = 4;
                R(4) = FN_80069B70;
                R(6) = 4;
                R(3) = R(3) + 100;
                BL(0x80069E14u, __destroy_arr_802DCA98);
                R(3) = R(30);
                R(4) = 0;
                BL(0x80069E20u, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069E30u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069E50: calls __nw__FUl, NMSndObjectBase::__ct, __construct_array, SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii; uses SndAudioMgr::sInstance */
static void audio_69e50(GM_CTX) {
    I2_FN(0x80069E50u);
    R(11) = R(1) + 48;
    NV_R(24, GM_HA(D_80355EF8));
    NV_R(26, GM_HA(D_8030F188));
    NV_R(31, GM_HA(D_8030F088));
    NV_R(23, 0);
    NV_R(24, D_80355EF8);
    NV_R(26, D_8030F188);
    NV_R(31, D_8030F088);
    NV_R(27, HI_80070000);
    NV_R(28, HI_80070000);
    NV_R(29, 3);
    NV_R(30, 1);
    for (;;) {
        R(3) = 112;
        BL(0x80069E98u, __nw__FUl_802B9210);
        NV_R(25, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = 1;
            R(5) = gm_u32(R(5) + 1468);
            BL(0x80069EB4u, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
            gm_set_u32(R(25), R(26));
            R(3) = R(25) + 100;
            R(4) = R(27) - 24800;
            R(5) = R(28) - 24784;
            R(6) = 4;
            R(7) = 3;
            BL(0x80069ED0u, __construct_array_802DC9A0);
            R(3) = R(25);
            R(4) = 0;
            R(5) = 1;
            BL(0x80069EE0u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
            gm_set_u32(R(25) + 84, R(29));
            gm_set_u32(R(25) + 88, R(30));
            gm_set_u32(R(25), R(31));
        }
        NV_R(23, R(23) + 1);
        gm_set_u32(R(24), R(25));
        NV_R(24, R(24) + 4);
        if (CMPS(R(23), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = R(1) + 48;
}

/* 0x80069F20: a leaf (its arguments' fields only) */
static void audio_69f20(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3), R(0));
}

/* 0x80069F30: calls DetachSound__Q34nw4r3snd11SoundHandleFv, __dl__FPv */
static void audio_69f30(GM_CTX) {
    I2_FN(0x80069F30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80069F5Cu, DetachSound__Q34nw4r3snd11SoundHandleFv_8027A200);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069F6Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80069F90: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_69f90(GM_CTX) {
    I2_FN(0x80069F90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(FN_80069F30);
        R(5) = 4;
        R(4) = FN_80069F30;
        R(6) = 3;
        R(3) = R(3) + 100;
        BL(0x80069FCCu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80069FD8u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80069FE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8006A010: calls virtual calls */
static void audio_6a010(GM_CTX) {
    I2_FN(0x8006A010u);
    NV_R(31, 0);
    NV_R(30, D_80355EF8);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(30));
        if (CMPS(R(3), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3));
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x8006A05Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            gm_set_u32(R(30), R(31));
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8006A090: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv */
static void audio_6a090(GM_CTX) {
    I2_FN(0x8006A090u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(FN_80069F30);
                R(5) = 4;
                R(4) = FN_80069F30;
                R(6) = 3;
                R(3) = R(3) + 100;
                BL(0x8006A0D4u, __destroy_arr_802DCA98);
                R(3) = R(30);
                R(4) = 0;
                BL(0x8006A0E0u, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8006A0F0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8006A110: uses DanceValues_AnimSpeed, DanceValues_DummyBlockAndGrass, DanceValues_Bahps, DanceValues_CreditsControl */
static void audio_6a110(GM_CTX) {
    R(0) = 0;
    R(3) = 120;
    gm_set_u16(DANCEVALUES_ANIMSPEED, R(3));
    gm_set_u8(DANCEVALUES_DUMMYBLOCKANDGRASS, R(0));
    gm_set_u8(DANCEVALUES_BAHPS, R(0));
    gm_set_u8(DANCEVALUES_CREDITSCONTROL, R(0));
}

/* 0x8006A130 dAudio::updateBgmInfo: calls fn_80196690, fn_80196820, fn_80196830, fn_801969B0, fn_801021B0; uses SndAudioMgr::sInstance, DanceValues_AnimSpeed, DanceValues_DummyBlockAndGrass, DanceValues_Bahps, DanceValues_CreditsControl */
static void daudio_updateBgmInfo(GM_CTX) {
    I2_FN(0x8006A130u);
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    BL(0x8006A144u, fn_80196690);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    gm_set_u16(DANCEVALUES_ANIMSPEED, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 120;
        gm_set_u16(DANCEVALUES_ANIMSPEED, R(0));
    }
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    BL(0x8006A160u, fn_80196820);
    gm_set_u8(DANCEVALUES_DUMMYBLOCKANDGRASS, R(3));
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    BL(0x8006A16Cu, fn_80196830);
    gm_set_u8(DANCEVALUES_BAHPS, R(3));
    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
    BL(0x8006A178u, fn_801969B0);
    gm_set_u8(DANCEVALUES_CREDITSCONTROL, R(3));
    BL(0x8006A180u, hle_fn_801021B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = GM_HA(D_803741D0);
        R(3) = gm_u32(D_803741D0);
        R(0) = gm_u32(R(3) + 160);
        gm_set_u8(DANCEVALUES_BAHPS, R(0));
        R(3) = rotl32(R(0), 16) & 0xFFFFu;
        R(0) = rotl32(R(0), 24) & 0xFFu;
        gm_set_u16(DANCEVALUES_ANIMSPEED, R(3));
        gm_set_u8(DANCEVALUES_DUMMYBLOCKANDGRASS, R(0));
    }
}

/* 0x8006A1C0: uses DanceValues_DummyBlockAndGrass */
static void audio_6a1c0(GM_CTX) {
    R(3) = gm_u8(DANCEVALUES_DUMMYBLOCKANDGRASS);
}

/* 0x8006A1D0: uses DanceValues_DummyBlockAndGrass */
static void audio_6a1d0(GM_CTX) {
    R(0) = gm_u8(DANCEVALUES_DUMMYBLOCKANDGRASS);
    R(0) = R(3) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8006A1F0: uses DanceValues_Bahps */
static void audio_6a1f0(GM_CTX) {
    R(3) = gm_u8(DANCEVALUES_BAHPS);
}

/* 0x8006A200 dAudio::isBgmAccentSign: uses DanceValues_Bahps */
static void daudio_isBgmAccentSign(GM_CTX) {
    R(0) = gm_u8(DANCEVALUES_BAHPS);
    R(3) = R(0) & R(3);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8006A220: uses DanceValues_CreditsControl */
static void audio_6a220(GM_CTX) {
    R(3) = gm_u8(DANCEVALUES_CREDITSCONTROL);
}

/* 0x8006A230 __CARDGetFontEncode: uses DanceValues_AnimSpeed */
static void audio___CARDGetFontEncode(GM_CTX) {
    R(3) = gm_u16(DANCEVALUES_ANIMSPEED);
}

/* 0x8006A250: a leaf (its arguments' fields only) */
static void audio_6a250(GM_CTX) {
    R(3) = gm_u32(D_80427930);
}

/* 0x8006A270: a leaf (its arguments' fields only) */
static void audio_6a270(GM_CTX) {
    R(3) = gm_u32(D_80429D6C);
}

/* 0x8006A280 dAudio::boot: calls dAudio::FUN_8006a6a0 */
static void daudio_boot(GM_CTX) {
    I2_FN(0x8006A280u);
    R(3) = 0;
    BL(0x8006A294u, hle_FUN_8006a6a0__6dAudioFb);
    R(0) = 1;
    gm_set_u8(D_80429D7C, R(0));
}

/* 0x8006A2B0 dAudio::requestStartScene: calls fn_8006A110; uses dInfo_c::m_startGameInfo */
static void daudio_requestStartScene(GM_CTX) {
    I2_FN(0x8006A2B0u);
    NV_R(31, R(3));
    BL(0x8006A2C8u, hle_fn_8006A110);
    R(0) = R(31) - 8;
    if (CMPU(R(0), 0x3u) <= 0) {
        gm_set_u16(D_8042793C, R(31));
    } else {
        R(0) = R(31) - 3;
        if (CMPU(R(0), 0x1u) <= 0) {
            gm_set_u16(D_8042793C, R(31));
        } else {
            if (CMPS(R(31), 5) == 0) {
                R(3) = DINFO_C_M_STARTGAMEINFO;
                R(0) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
                if (CMPS(R(0), 3) != 0) {
                    gm_set_u16(D_8042793C, R(31));
                }
            } else {
                if (CMPS(R(31), 711) == 0) {
                    gm_set_u16(D_8042793C, R(31));
                }
            }
        }
    }
}

/* 0x8006A320 dAudio::execute: calls fn_8019B560, fn_8006A270, SndSceneMgr::fn_8019bd90, fn_80060700, dDvdErr_c::isErrorOccured, fn_80069590, fn_80069580, virtual calls; uses SndSceneMgr::sInstance, dDvdErr_c::m_pInstance, SndAudioMgr::sInstance */
static void daudio_execute(GM_CTX) {
    I2_FN(0x8006A320u);
    R(0) = gm_u8(D_80429D7C);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u16(D_8042793C);
        if (CMPU(R(0), 0x2EEu) != 0) {
            R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
            BL(0x8006A34Cu, fn_8019B560);
            R(0) = gm_u16(D_80427934);
            if (CMPU(R(0), 0x5u) == 0) {
                BL(0x8006A35Cu, hle_fn_8006A270);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                    R(4) = 1;
                    BL(0x8006A370u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
                    BL(0x8006A374u, hle_fn_80060700);
                }
            }
            R(0) = 750;
            gm_set_u16(D_8042793C, R(0));
        }
        R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
        BL(0x8006A384u, isErrorOccured__9dDvdErr_cFv_80107850);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(D_80429D70);
            if (CMPS(R(0), 0) != 0) {
                R(0) = 0;
                gm_set_u8(D_80429D70, R(0));
                BL(0x8006A3C0u, hle_fn_80069590);
            }
        } else {
            R(0) = gm_u8(D_80429D70);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u8(D_80429D70, R(0));
                BL(0x8006A3A4u, hle_fn_80069580);
            }
        }
        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8006A3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8006A3F0 dAudio::cvtSndObjctPos: calls dBgParameter_c::getLoopScrollDispPosX, dGameCom::getDispCenterY; uses dBgParameter_c::ms_Instance_p */
static void daudio_cvtSndObjctPos(GM_CTX) {
    I2_FN(0x8006A3F0u);
    LFS(1, R(4));
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    LFS(31, R(31) + 64);
    R(3) = R(31);
    BL(0x8006A434u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    LFS(0, F_0_5_AT_8042BBFC);
    LFS(30, R(31) + 68);
    FS(0, F(0) * F(31));
    FS(31, F(1) + F(0));
    BL(0x8006A448u, getDispCenterY__8dGameComFv_800B30E0);
    LFS(2, R(30) + 4);
    LFS(0, R(30));
    FS(1, F(2) - F(1));
    LFS(2, F_2_AT_8042BC00);
    FS(0, F(0) - F(31));
    LFS(3, R(31) + 64);
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    FS(1, F(1) / F(30));
    STFS(R(29) + 4, 1);
    FS(0, F(0) / F(3));
    STFS(R(29), 0);
}

/* 0x8006A4B0 dAudio::cvtSndObjctPos: calls dBgParameter_c::getLoopScrollDispPosX, dGameCom::getDispCenterY; uses dBgParameter_c::ms_Instance_p */
static void daudio_cvtSndObjctPos_6a4b0(GM_CTX) {
    I2_FN(0x8006A4B0u);
    LFS(1, R(4));
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    LFS(31, R(31) + 64);
    R(3) = R(31);
    BL(0x8006A4F4u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    LFS(0, F_0_5_AT_8042BBFC);
    LFS(30, R(31) + 68);
    FS(0, F(0) * F(31));
    FS(31, F(1) + F(0));
    BL(0x8006A508u, getDispCenterY__8dGameComFv_800B30E0);
    LFS(2, R(30) + 4);
    LFS(0, R(30));
    FS(1, F(2) - F(1));
    LFS(2, F_2_AT_8042BC00);
    FS(0, F(0) - F(31));
    LFS(3, R(31) + 64);
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    FS(1, F(1) / F(30));
    STFS(R(29) + 4, 1);
    FS(0, F(0) / F(3));
    STFS(R(29), 0);
}

/* 0x8006A570: uses mVideo::m_video */
static void audio_6a570(GM_CTX) {
    GM_FN(0x8006A570u); GM_NV_KEEP;
    R(0) = HI_43300000;
    LFS(5, F_2_AT_8042BC00);
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    LFS(1, R(4) + 4);
    R(6) = gm_u32(R(5));
    gm_set_u32(R(1) + 8, R(0));
    FS(4, F(5) * F(1));
    R(5) = gm_u16(R(6) + 6);
    gm_set_u32(R(1) + 16, R(0));
    R(0) = gm_u16(R(6) + 4);
    gm_set_u32(R(1) + 12, R(5));
    LFS(0, R(4));
    gm_set_u32(R(1) + 20, R(0));
    FS(1, F(5) * F(0));
    ctx->f[3].u = ld64(base, D_4_50359963e15_AT_8042BC08);
    ctx->f[2].u = ld64(base, R(1) + 8);
    ctx->f[0].u = ld64(base, R(1) + 16);
    FS(2, F(2) - F(3));
    FS(0, F(0) - F(3));
    FS(2, F(4) / F(2));
    STFS(R(3) + 4, 2);
    FS(0, F(1) / F(0));
    STFS(R(3), 0);
}

/* 0x8006A5E0: calls fn_800F9EA0 */
static void audio_6a5e0(GM_CTX) {
    I2_FN(0x8006A5E0u);
    LFS(1, F_M1_AT_8042BC10);
    R(5) = R(1) + 16;
    LFS(0, F_1_AT_8042BBF8);
    R(6) = R(1) + 8;
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 1);
    BL(0x8006A610u, hle_fn_800F9EA0);
}

/* 0x8006A620 dAudio::setNextScene: calls fn_80069610, dAudio::FUN_8006a6a0, fn_8006A250, fn_8006A270, fn_8006A730 */
static void daudio_setNextScene(GM_CTX) {
    I2_FN(0x8006A620u);
    NV_R(30, R(3));
    if (CMPU(R(3), 0x2EEu) != 0) {
        BL(0x8006A644u, hle_fn_80069610);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8006A650u, hle_FUN_8006a6a0__6dAudioFb);
        }
        R(0) = gm_u16(D_80427934);
        if (CMPU(R(0), 0x5u) == 0) {
            if (CMPU(R(30), 0x5u) == 0) {
                BL(0x8006A668u, hle_fn_8006A250);
                NV_R(31, R(3));
                BL(0x8006A670u, hle_fn_8006A270);
                R(0) = -(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(3) = R(31);
                R(4) = rotl32(R(0), 1) & 0x1u;
                BL(0x8006A684u, hle_fn_8006A730);
            }
        }
        gm_set_u16(D_80427934, R(30));
    }
}

/* 0x8006A6A0 dAudio::FUN_8006a6a0: calls fn_8019B660; uses SndSceneMgr::sInstance */
static void daudio_FUN_8006a6a0(GM_CTX) {
    I2_FN(0x8006A6A0u);
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    BL(0x8006A6C0u, fn_8019B660);
    gm_set_u32(D_80427938, R(31));
}

/* 0x8006A6E0: calls fn_8019B9C0; uses SndSceneMgr::sInstance */
static void audio_6a6e0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    R(4) = gm_u32(R(4));
    fn_8019B9C0(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006A6F0 dAudio::loadSceneSnd: calls mDvd_callback_c::createOrDie */
static void daudio_loadSceneSnd(GM_CTX) {
    I2_FN(0x8006A6F0u);
    R(3) = GM_HA(FN_8006A6E0);
    R(4) = D_80427938;
    R(3) = FN_8006A6E0;
    BL(0x8006A70Cu, createOrDie__15mDvd_callback_cFPFPv_PvPv_8016B950);
    gm_set_u32(D_80429D80, R(3));
    R(3) = 1;
}

/* 0x8006A730: calls fn_8019B880; uses SndSceneMgr::sInstance */
static void audio_6a730(GM_CTX) {
    R(0) = R(3);
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    R(5) = R(4);
    R(4) = R(0);
    fn_8019B880(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006A750: calls fn_8019BA00; uses SndSceneMgr::sInstance */
static void audio_6a750(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019BA00(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006A760 dAudio::isLoadedSceneSnd: calls mDvd_command_c::destroy, fn_8019B9F0; uses SndSceneMgr::sInstance */
static void daudio_isLoadedSceneSnd(GM_CTX) {
    I2_FN(0x8006A760u);
    R(3) = gm_u32(D_80429D80);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8006A78Cu, destroy__14mDvd_command_cFv_8016B7E0);
            R(0) = 0;
            gm_set_u32(D_80429D80, R(0));
        }
    }
    R(0) = gm_u32(D_80429D80);
    NV_R(31, 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
        BL(0x8006A7ACu, fn_8019B9F0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x8006A7D0 dAudio::pauseMove: a leaf (its arguments' fields only) */
static void daudio_pauseMove(GM_CTX) {
    R(0) = 1;
    R(4) = gm_u8(D_80429D84);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(0) & 0xFFu;
    R(0) = R(4) | R(0);
    gm_set_u8(D_80429D84, R(0));
}

/* 0x8006A7F0 dAudio::pauseOffMove: a leaf (its arguments' fields only) */
static void daudio_pauseOffMove(GM_CTX) {
    R(0) = 1;
    R(4) = gm_u8(D_80429D84);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = ~(R(0) | R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = R(4) & R(0);
    gm_set_u8(D_80429D84, R(0));
}

/* 0x8006A810: a leaf (its arguments' fields only) */
static void audio_6a810(GM_CTX) {
    R(0) = 0;
    gm_set_u8(D_80429D84, R(0));
    gm_set_u8(D_80429D85, R(0));
    gm_set_u8(D_80429D86, R(0));
}

/* 0x8006A830: calls fn_8019C670, fn_8019C730, dHbm::Manage_c::GetInstance, fn_8019C7F0, fn_800695F0, SndAudioMgr::startSystemSe, fn_8006A9A0, fn_8019C880, fn_80069600; uses SndSceneMgr::sInstance, SndAudioMgr::sInstance */
static void audio_6a830(GM_CTX) {
    I2_FN(0x8006A830u);
    NV_R(30, R(3));
    R(0) = gm_u8(D_80429D86);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(D_80429D85);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
            BL(0x8006A880u, fn_8019C670);
        }
    } else {
        R(0) = gm_u8(D_80429D85);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
            BL(0x8006A868u, fn_8019C730);
        }
    }
    R(3) = gm_u8(D_80429D85);
    R(0) = gm_u8(D_80429D84);
    gm_set_u8(D_80429D86, R(3));
    gm_set_u8(D_80429D85, R(0));
    BL(0x8006A894u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    R(0) = gm_u32(R(3) + 464);
    if (CMPS(R(0), 2) == 0) {
        NV_R(30, R(30) | 0x8u);
    }
    NV_R(30, R(30) & 0xBu);
    CR0(ctx, R(30));
    NV_R(31, R(30) & 0x2u);
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_80429D74);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 0;
            gm_set_u32(D_80429D78, R(0));
            if (CMPS(R(30), 0) != 0) {
                gm_set_u32(D_80429D74, R(30));
                R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                BL(0x8006A904u, fn_8019C7F0);
            }
        }
    } else {
        R(0) = gm_u8(D_80429D71);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(D_80429D71, R(0));
            BL(0x8006A8C8u, hle_fn_800695F0);
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = 127;
            R(5) = 1;
            BL(0x8006A8D8u, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
    }
    R(0) = gm_u8(D_80429D71);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(D_80429D74);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8006A944u, hle_fn_8006A9A0);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(30), 0) == 0) {
                    R(0) = gm_u32(D_80429D78);
                    R(3) = 0;
                    gm_set_u32(D_80429D74, R(3));
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                        BL(0x8006A970u, fn_8019C880);
                    }
                }
            }
        }
    } else {
        BL(0x8006A914u, hle_fn_8006A9A0);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(31), 0) == 0) {
                R(0) = 0;
                gm_set_u8(D_80429D71, R(0));
                BL(0x8006A930u, hle_fn_80069600);
            }
        }
    }
}

/* 0x8006A990 dAudio::pauseOffGameWithReset: calls fn_8019C920; uses SndSceneMgr::sInstance */
static void daudio_pauseOffGameWithReset(GM_CTX) {
    R(0) = 1;
    gm_set_u32(D_80429D78, R(0));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019C920(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006A9A0: calls fn_8019D420; uses SndSceneMgr::sInstance */
static void audio_6a9a0(GM_CTX) {
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    fn_8019D420(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006A9B0: calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote */
static void audio_6a9b0(GM_CTX) {
    I2_FN(0x8006A9B0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    if (CMPU(R(0), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                break;
            }
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006AA38u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8006AA60u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8006AA90: calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; uses SndAudioMgr::sInstance */
static void audio_6aa90(GM_CTX) {
    I2_FN(0x8006AA90u);
    R(11) = R(1) + 48;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    if (CMPU(R(0), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                break;
            }
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8006AB18u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x8006AB40u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006AB50u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(31);
                R(3) = R(1) + 8;
                BL(0x8006AB64u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(29);
                    R(4) = 0;
                    BL(0x8006AB7Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8006AB84u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8006ABB0: calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote */
static void audio_6abb0(GM_CTX) {
    I2_FN(0x8006ABB0u);
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = R(28);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    if (CMPU(R(8), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(31, R(4) + 100);
                    break;
                }
            }
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) <= 0) {
            NV_R(31, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    break;
                }
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(31, 0);
                    break;
                }
                GM_LOOP();
            }
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006AC98u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8006ACC0u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8006ACF0: calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv, NMSndObjectBase::sendRemote; uses SndAudioMgr::sInstance */
static void audio_6acf0(GM_CTX) {
    I2_FN(0x8006ACF0u);
    R(11) = R(1) + 48;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    if (CMPU(R(8), 0x0u) <= 0) {
        NV_R(27, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 100);
                    break;
                }
            }
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(27, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) <= 0) {
            NV_R(27, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(27, R(3) + 100);
                    break;
                }
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(27, 0);
                    break;
                }
                GM_LOOP();
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006ADD8u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27));
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006ADFCu, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(27);
                R(3) = R(1) + 8;
                BL(0x8006AE10u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(30);
                    R(4) = 0;
                    BL(0x8006AE28u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8006AE30u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x8006AE44u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(27);
        } else {
            R(3) = 0;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8006AE70: calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote */
static void audio_6ae70(GM_CTX) {
    I2_FN(0x8006AE70u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    if (CMPU(R(0), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                break;
            }
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006AEF8u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8006AF20u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8006AF50: calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; uses SndAudioMgr::sInstance */
static void audio_6af50(GM_CTX) {
    I2_FN(0x8006AF50u);
    R(11) = R(1) + 48;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    if (CMPU(R(0), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                break;
            }
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8006AFD8u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x8006B000u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006B010u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(31);
                R(3) = R(1) + 8;
                BL(0x8006B024u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(29);
                    R(4) = 0;
                    BL(0x8006B03Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8006B044u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8006B070: calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, NMSndObjectBase::sendRemote */
static void audio_6b070(GM_CTX) {
    I2_FN(0x8006B070u);
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = R(28);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    if (CMPU(R(8), 0x0u) <= 0) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(31, R(4) + 100);
                    break;
                }
            }
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(31, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) <= 0) {
            NV_R(31, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    break;
                }
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(31, 0);
                    break;
                }
                GM_LOOP();
            }
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006B158u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8006B180u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8006B1B0: calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv, NMSndObjectBase::sendRemote; uses SndAudioMgr::sInstance */
static void audio_6b1b0(GM_CTX) {
    I2_FN(0x8006B1B0u);
    R(11) = R(1) + 48;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    if (CMPU(R(8), 0x0u) <= 0) {
        NV_R(27, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 100);
                    break;
                }
            }
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                NV_R(27, 0);
                break;
            }
            GM_LOOP();
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) <= 0) {
            NV_R(27, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(27, R(3) + 100);
                    break;
                }
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(27, 0);
                    break;
                }
                GM_LOOP();
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8006B298u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27));
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006B2BCu, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(27);
                R(3) = R(1) + 8;
                BL(0x8006B2D0u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(30);
                    R(4) = 0;
                    BL(0x8006B2E8u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8006B2F0u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x8006B304u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
            R(3) = R(27);
        } else {
            R(3) = 0;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8006B330: calls fn_8019DC90, fn_80275760, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo, Stop__Q44nw4r3snd6detail10BasicSoundFi, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi, SetPan__Q44nw4r3snd6detail10BasicSoundFf, NMSndObjectBase::sendRemote; uses SndSceneMgr::sInstance, SndAudioMgr::sInstance */
static void audio_6b330(GM_CTX) {
    I2_FN(0x8006B330u);
    R(11) = R(1) + 128;
    NV_R(25, R(3));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    BL(0x8006B35Cu, fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(4) = R(26);
        R(3) = gm_u32(R(3) + 256);
        BL(0x8006B37Cu, hle_fn_80275760);
        R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        NV_R(30, R(3) & 0xFu);
        R(4) = R(26);
        R(3) = gm_u32(R(5) + 256);
        BL(0x8006B390u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(0) = -(int32_t)R(5);
        R(4) = R(26);
        R(0) = R(0) | R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 56;
        BL(0x8006B3B4u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
        if (CMPS(R(30), 0) == 0) {
            NV_R(30, 2);
        }
        R(5) = gm_u32(R(1) + 68);
        R(8) = R(25);
        R(7) = 0;
        NV_R(31, -1);
        R(6) = -1;
        R(4) = 0;
        for (;;) {
            R(0) = gm_u32(R(25) + 84);
            R(3) = (int16_t)R(4);
            if (CMPU(R(3), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(8) + 100);
            if (CMPS(R(3), 0) == 0) {
                R(0) = (int16_t)R(6);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    if (CMPS(R(3), 0) == 0) {
                        R(6) = R(4);
                    }
                }
            } else {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(3) + 156);
                }
                if (CMPU(R(26), R(0)) != 0) {
                    R(0) = (int16_t)R(6);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(6) = R(4);
                        }
                    }
                } else {
                    R(3) = gm_u32(R(8) + 116);
                    R(7) = R(7) + 1;
                    R(0) = R(3) - 1;
                    gm_set_u32(R(8) + 116, R(0));
                    if (CMPS(R(5), R(0)) > 0) {
                        R(5) = R(0);
                        NV_R(31, R(4));
                    }
                }
            }
            R(8) = R(8) + 20;
            R(4) = R(4) + 1;
        }
        R(3) = R(7) & 0xFFFFu;
        R(0) = R(30) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(30, (int16_t)R(6));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (int16_t)R(31);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(25) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x8006B498u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(30, (int16_t)R(31));
            } else {
                NV_R(30, -1);
            }
        }
        if (CMPS(R(30), 0) < 0) {
            NV_R(30, -1);
        } else {
            R(0) = gm_u32(R(25) + 84);
            if (CMPU(R(30), R(0)) >= 0) {
                NV_R(30, -1);
            } else {
                R(0) = (int32_t)R(30) * 20;
                LFS(0, F_1_AT_8042BBF8);
                R(3) = R(25) + R(0);
                STFS(R(3) + 112, 0);
                R(0) = gm_u32(R(1) + 68);
                gm_set_u32(R(3) + 116, R(0));
            }
        }
        if (CMPS(R(30), 0) >= 0) {
            NV_R(31, (int32_t)R(30) * 20);
            R(0) = R(25) + R(31);
            { uint32_t a_ = R(0); R(29) = a_ + 0x64u; ctx->xer_ca = R(29) < a_; }
            CR0(ctx, R(29));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = R(25);
                R(4) = R(29);
                R(5) = R(26);
                R(6) = 0;
                BL(0x8006B50Cu, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
                R(0) = gm_u32(R(29));
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_AT_8042BBF8);
                    R(0) = 0;
                    LFS(0, F_0_AT_8042BC14);
                    R(5) = R(27);
                    STFS(R(1) + 8, 1);
                    R(4) = R(1) + 8;
                    R(6) = 0;
                    gm_set_u32(R(1) + 12, R(0));
                    STFS(R(1) + 16, 1);
                    STFS(R(1) + 20, 0);
                    R(3) = gm_u32(R(25) + 92);
                    BL(0x8006B550u, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
                    if (CMPS(R(30), 0) >= 0) {
                        R(4) = gm_u32(R(29));
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            BL(0x8006B57Cu, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
                            NV_R(27, ~(R(3) | R(3)));
                            R(0) = R(27) & 0x1u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                                R(0) = gm_u32(R(3) + 20);
                                if (CMPS(R(0), 3) == 0) {
                                    R(3) = R(25) + R(31);
                                    LFS(0, R(1) + 8);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29));
                                    LFS(1, R(1) + 8);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x8006B5F8u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                    }
                                } else {
                                    if (CMPS(R(0), 2) == 0) {
                                        R(0) = gm_u32(R(3) + 16);
                                        if (CMPS(R(0), 3) == 0) {
                                            R(3) = R(25) + R(31);
                                            LFS(0, R(1) + 8);
                                            STFS(R(3) + 108, 0);
                                            R(3) = gm_u32(R(29));
                                            LFS(1, R(1) + 8);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(4) = 0;
                                                BL(0x8006B5F8u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                            }
                                        }
                                    }
                                }
                            } else {
                                R(3) = R(25) + R(31);
                                LFS(0, R(1) + 8);
                                STFS(R(3) + 108, 0);
                                R(3) = gm_u32(R(29));
                                LFS(1, R(1) + 8);
                                if (CMPS(R(3), 0) != 0) {
                                    R(4) = 0;
                                    BL(0x8006B5ACu, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                }
                            }
                            R(0) = R(27) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(29));
                                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                                R(3) = gm_u32(R(3) + 256);
                                if (CMPS(R(4), 0) == 0) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 24;
                                BL(0x8006B628u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                                R(4) = gm_u32(R(1) + 12);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(29));
                                    R(4) = gm_u32(R(1) + 36);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x8006B664u, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                                    }
                                } else {
                                    R(3) = gm_u32(R(29));
                                    R(0) = gm_u32(R(1) + 36);
                                    R(4) = R(0) + R(4);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x8006B64Cu, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                                    }
                                }
                            }
                            R(0) = R(27) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(29));
                                LFS(1, R(1) + 20);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x8006B680u, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
                                }
                            }
                        }
                    }
                    R(3) = R(25);
                    R(4) = R(29);
                    R(5) = R(26);
                    R(6) = R(28);
                    BL(0x8006B694u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
                    R(3) = R(29);
                } else {
                    R(3) = 0;
                }
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 128;
}

/* 0x8006B6C0: calls fn_8019DC90, fn_80275760, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo, Stop__Q44nw4r3snd6detail10BasicSoundFi, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi, SetPan__Q44nw4r3snd6detail10BasicSoundFf, NMSndObjectBase::sendRemote, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; uses SndSceneMgr::sInstance, SndAudioMgr::sInstance */
static void audio_6b6c0(GM_CTX) {
    I2_FN(0x8006B6C0u);
    R(11) = R(1) + 128;
    NV_R(24, R(3));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    BL(0x8006B6F0u, fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(4) = R(25);
        R(3) = gm_u32(R(3) + 256);
        BL(0x8006B710u, hle_fn_80275760);
        R(5) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        NV_R(30, R(3) & 0xFu);
        R(4) = R(25);
        R(3) = gm_u32(R(5) + 256);
        BL(0x8006B724u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
        R(0) = -(int32_t)R(5);
        R(4) = R(25);
        R(0) = R(0) | R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 64;
        BL(0x8006B748u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
        if (CMPS(R(30), 0) == 0) {
            NV_R(30, 2);
        }
        R(5) = gm_u32(R(1) + 76);
        R(8) = R(24);
        R(7) = 0;
        NV_R(31, -1);
        R(6) = -1;
        R(4) = 0;
        for (;;) {
            R(0) = gm_u32(R(24) + 84);
            R(3) = (int16_t)R(4);
            if (CMPU(R(3), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(8) + 100);
            if (CMPS(R(3), 0) == 0) {
                R(0) = (int16_t)R(6);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    if (CMPS(R(3), 0) == 0) {
                        R(6) = R(4);
                    }
                }
            } else {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(3) + 156);
                }
                if (CMPU(R(25), R(0)) != 0) {
                    R(0) = (int16_t)R(6);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(6) = R(4);
                        }
                    }
                } else {
                    R(3) = gm_u32(R(8) + 116);
                    R(7) = R(7) + 1;
                    R(0) = R(3) - 1;
                    gm_set_u32(R(8) + 116, R(0));
                    if (CMPS(R(5), R(0)) > 0) {
                        R(5) = R(0);
                        NV_R(31, R(4));
                    }
                }
            }
            R(8) = R(8) + 20;
            R(4) = R(4) + 1;
        }
        R(3) = R(7) & 0xFFFFu;
        R(0) = R(30) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(30, (int16_t)R(6));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (int16_t)R(31);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(24) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x8006B828u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(30, (int16_t)R(31));
            } else {
                NV_R(30, -1);
            }
        }
        if (CMPS(R(30), 0) < 0) {
            NV_R(30, -1);
        } else {
            R(0) = gm_u32(R(24) + 84);
            if (CMPU(R(30), R(0)) >= 0) {
                NV_R(30, -1);
            } else {
                R(0) = (int32_t)R(30) * 20;
                LFS(0, F_1_AT_8042BBF8);
                R(3) = R(24) + R(0);
                STFS(R(3) + 112, 0);
                R(0) = gm_u32(R(1) + 76);
                gm_set_u32(R(3) + 116, R(0));
            }
        }
        if (CMPS(R(30), 0) >= 0) {
            NV_R(31, (int32_t)R(30) * 20);
            R(0) = R(24) + R(31);
            { uint32_t a_ = R(0); R(29) = a_ + 0x64u; ctx->xer_ca = R(29) < a_; }
            CR0(ctx, R(29));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = R(24);
                R(4) = R(29);
                R(5) = R(25);
                R(6) = 0;
                BL(0x8006B89Cu, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
                R(0) = gm_u32(R(29));
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_AT_8042BBF8);
                    R(0) = 0;
                    LFS(0, F_0_AT_8042BC14);
                    R(5) = R(26);
                    STFS(R(1) + 16, 1);
                    R(4) = R(1) + 16;
                    R(6) = 0;
                    gm_set_u32(R(1) + 20, R(0));
                    STFS(R(1) + 24, 1);
                    STFS(R(1) + 28, 0);
                    R(3) = gm_u32(R(24) + 92);
                    BL(0x8006B8E0u, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
                    if (CMPS(R(30), 0) >= 0) {
                        R(4) = gm_u32(R(29));
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            BL(0x8006B90Cu, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
                            NV_R(26, ~(R(3) | R(3)));
                            R(0) = R(26) & 0x1u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                                R(0) = gm_u32(R(3) + 20);
                                if (CMPS(R(0), 3) == 0) {
                                    R(3) = R(24) + R(31);
                                    LFS(0, R(1) + 16);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29));
                                    LFS(1, R(1) + 16);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x8006B988u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                    }
                                } else {
                                    if (CMPS(R(0), 2) == 0) {
                                        R(0) = gm_u32(R(3) + 16);
                                        if (CMPS(R(0), 3) == 0) {
                                            R(3) = R(24) + R(31);
                                            LFS(0, R(1) + 16);
                                            STFS(R(3) + 108, 0);
                                            R(3) = gm_u32(R(29));
                                            LFS(1, R(1) + 16);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(4) = 0;
                                                BL(0x8006B988u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                            }
                                        }
                                    }
                                }
                            } else {
                                R(3) = R(24) + R(31);
                                LFS(0, R(1) + 16);
                                STFS(R(3) + 108, 0);
                                R(3) = gm_u32(R(29));
                                LFS(1, R(1) + 16);
                                if (CMPS(R(3), 0) != 0) {
                                    R(4) = 0;
                                    BL(0x8006B93Cu, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                                }
                            }
                            R(0) = R(26) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(29));
                                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                                R(3) = gm_u32(R(3) + 256);
                                if (CMPS(R(4), 0) == 0) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 32;
                                BL(0x8006B9B8u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                                R(4) = gm_u32(R(1) + 20);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(29));
                                    R(4) = gm_u32(R(1) + 44);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x8006B9F4u, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                                    }
                                } else {
                                    R(3) = gm_u32(R(29));
                                    R(0) = gm_u32(R(1) + 44);
                                    R(4) = R(0) + R(4);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x8006B9DCu, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                                    }
                                }
                            }
                            R(0) = R(26) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(29));
                                LFS(1, R(1) + 28);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x8006BA10u, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
                                }
                            }
                        }
                    }
                    R(3) = R(24);
                    R(4) = R(29);
                    R(5) = R(25);
                    R(6) = R(28);
                    BL(0x8006BA24u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
                    R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                    R(4) = R(25);
                    R(3) = gm_u32(R(3) + 256);
                    BL(0x8006BA34u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(4) = R(29);
                        R(3) = R(1) + 8;
                        BL(0x8006BA48u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                        R(3) = gm_u32(R(1) + 8);
                        if (CMPS(R(3), 0) != 0) {
                            R(5) = R(27);
                            R(4) = 0;
                            BL(0x8006BA60u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                        }
                        R(3) = R(1) + 8;
                        BL(0x8006BA68u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    }
                    R(3) = R(29);
                } else {
                    R(3) = 0;
                }
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 128;
}

/* 0x8006BA90: calls fn_8019DC90, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; uses SndSceneMgr::sInstance, SndAudioMgr::sInstance */
static void audio_6ba90(GM_CTX) {
    I2_FN(0x8006BA90u);
    R(11) = R(1) + 32;
    NV_R(27, R(3));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    BL(0x8006BABCu, fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(27) + 84);
        R(4) = R(27);
        R(3) = 0;
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) <= 0) {
            NV_R(31, 0);
        } else {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(4) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = (int32_t)R(3) * 20;
                    LFS(0, F_1_AT_8042BBF8);
                    R(3) = R(27) + R(0);
                    STFS(R(3) + 112, 0);
                    NV_R(31, R(3) + 100);
                    break;
                }
                R(4) = R(4) + 20;
                R(3) = R(3) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(31, 0);
                    break;
                }
                GM_LOOP();
            }
        }
        if (CMPS(R(31), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = 0;
            BL(0x8006BB38u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
            R(0) = gm_u32(R(31));
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                R(4) = R(31);
                R(5) = R(29);
                BL(0x8006BB5Cu, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
                R(3) = R(27);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(30);
                BL(0x8006BB70u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
                R(3) = R(31);
            } else {
                R(3) = 0;
            }
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* the third search of the two below (0x8006BCD0 / 0x8006BEE8, the same code in both): the first of
   the object's sound handles (+0x64, 20 bytes each; the count in R(6)) holding no sound; its id
   (+0x68) set when one is given, its volume (+0x70) 1; the handle in r<rres>, or 0. Registers:
   the object in r<robj>, the id in r<rid> */
static void audio_findFreeHandle(GM_CTX, int robj, int rid, int rres) {
    R(3) = R(robj);
    R(4) = 0;
    ctx->ctr = R(6);
    if (CMPU(R(6), 0x0u) <= 0) {
        NV_R(rres, 0);
        return;
    }
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0), 0) == 0) break;
        R(3) = R(3) + 20;
        R(4) = R(4) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            NV_R(rres, 0);
            return;
        }
        GM_LOOP();
    }
    if (CMPS(R(rid), 0) != 0) {
        R(0) = (int32_t)R(4) * 20;
        R(3) = R(robj) + R(0);
        gm_set_u32(R(3) + 104, R(rid));
    }
    R(0) = (int32_t)R(4) * 20;
    LFS(0, F_1);
    R(3) = R(robj) + R(0);
    STFS(R(3) + 112, 0);
    NV_R(rres, R(3) + 100);
}

/* 0x8006BBA0 (by use: a sound object's start of a sound by id, with a limit on how many of it play
   at once): none while the scene's sound is paused (fn_8019DC90); a handle already playing this id
   for this owner (r5) is reused; else the sound's limit (fn_80275760 & 0xF, 0 = 4) is checked
   against the handles that play it, and a free one taken (audio_findFreeHandle); the sound starts
   (SoundStartable::detail_HoldSound), at the position r6 (SndAudioMgr::setSoundPosition), sent to
   the remote (NMSndObjectBase::sendRemote, r7). Returns the handle or 0 */
static void audio_6bba0(GM_CTX) {
    I2_FN(0x8006BBA0u);
    R(11) = R(1) + 32;
    NV_R(27, R(3));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    BL(0x8006BBD0u, fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(27) + 84);
        R(4) = R(27);
        R(3) = 0;
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) <= 0) {
            NV_R(26, 0);
        } else {
            for (;;) {
                R(5) = gm_u32(R(4) + 100);
                if (CMPS(R(5), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(5) + 156);
                    }
                    if (CMPU(R(28), R(0)) == 0) {
                        if (CMPS(R(29), 0) != 0) {
                            R(0) = gm_u32(R(4) + 104);
                            if (CMPS(R(29), R(0)) == 0) {
                                R(0) = (int32_t)R(3) * 20;
                                R(3) = R(27) + R(0);
                                NV_R(26, R(3) + 100);
                                break;
                            }
                        }
                    }
                }
                R(4) = R(4) + 20;
                R(3) = R(3) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(26, 0);
                    break;
                }
                GM_LOOP();
            }
        }
        if (CMPS(R(26), 0) == 0) {
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006BC68u, hle_fn_80275760);
            R(0) = R(3) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 4;
            }
            R(6) = gm_u32(R(27) + 84);
            R(5) = R(27);
            R(0) = R(0) & 0xFFu;
            R(4) = 0;
            ctx->ctr = R(6);
            if (CMPU(R(6), 0x0u) <= 0) {
                audio_findFreeHandle(GM_PASS, 27, 29, 26);
            } else {
                for (;;) {
                    R(3) = gm_u32(R(5) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(3) = -1;
                        } else {
                            R(3) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(28), R(3)) == 0) {
                            R(4) = R(4) + 1;
                            if (CMPS(R(4), R(0)) >= 0) {
                                NV_R(26, 0);
                                break;
                            }
                        }
                    }
                    R(5) = R(5) + 20;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        audio_findFreeHandle(GM_PASS, 27, 29, 26);
                        break;
                    }
                    GM_LOOP();
                }
            }
        }
        if (CMPS(R(26), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(27);
            R(4) = R(26);
            R(5) = R(28);
            R(6) = 0;
            BL(0x8006BD4Cu, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
            R(0) = gm_u32(R(26));
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                R(4) = R(26);
                R(5) = R(30);
                BL(0x8006BD70u, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
                R(3) = R(27);
                R(4) = R(26);
                R(5) = R(28);
                R(6) = R(31);
                BL(0x8006BD84u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
                R(3) = R(26);
            } else {
                R(3) = 0;
            }
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x8006BDB0 (by use): the same as 0x8006BBA0, and a sequence sound gets its variables 0 and 1
   (r7, r6: SeqSoundHandle, SeqSound::WriteVariable) */
static void audio_6bdb0(GM_CTX) {
    I2_FN(0x8006BDB0u);
    R(11) = R(1) + 48;
    NV_R(26, R(3));
    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    BL(0x8006BDE4u, fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(26) + 84);
        R(4) = R(26);
        R(3) = 0;
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) <= 0) {
            NV_R(25, 0);
        } else {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(5) = gm_u32(R(4) + 100);
                if (CMPS(R(5), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(5) + 156);
                    }
                    if (CMPU(R(27), R(0)) == 0) {
                        if (CMPS(R(28), 0) != 0) {
                            R(0) = gm_u32(R(4) + 104);
                            if (CMPS(R(28), R(0)) == 0) {
                                R(0) = (int32_t)R(3) * 20;
                                R(3) = R(26) + R(0);
                                NV_R(25, R(3) + 100);
                                break;
                            }
                        }
                    }
                }
                R(4) = R(4) + 20;
                R(3) = R(3) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    NV_R(25, 0);
                    break;
                }
                GM_LOOP();
            }
        }
        if (CMPS(R(25), 0) == 0) {
            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
            R(4) = R(27);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8006BE80u, hle_fn_80275760);
            R(0) = R(3) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 4;
            }
            R(6) = gm_u32(R(26) + 84);
            R(5) = R(26);
            R(0) = R(0) & 0xFFu;
            R(4) = 0;
            ctx->ctr = R(6);
            if (CMPU(R(6), 0x0u) <= 0) {
                audio_findFreeHandle(GM_PASS, 26, 28, 25);
            } else {
                for (;;) {
                    R(3) = gm_u32(R(5) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(3) = -1;
                        } else {
                            R(3) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(27), R(3)) == 0) {
                            R(4) = R(4) + 1;
                            if (CMPS(R(4), R(0)) >= 0) {
                                NV_R(25, 0);
                                break;
                            }
                        }
                    }
                    R(5) = R(5) + 20;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        audio_findFreeHandle(GM_PASS, 26, 28, 25);
                        break;
                    }
                    GM_LOOP();
                }
            }
        }
        if (CMPS(R(25), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(26);
            R(4) = R(25);
            R(5) = R(27);
            R(6) = 0;
            BL(0x8006BF64u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
            R(0) = gm_u32(R(25));
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                R(4) = R(25);
                R(5) = R(29);
                BL(0x8006BF88u, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + 256);
                BL(0x8006BF98u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                if (CMPS(R(3), 1) == 0) {
                    R(4) = R(25);
                    R(3) = R(1) + 8;
                    BL(0x8006BFACu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = R(30);
                        R(4) = 0;
                        BL(0x8006BFC4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = (int16_t)R(28);
                        R(4) = 1;
                        BL(0x8006BFDCu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = R(1) + 8;
                    BL(0x8006BFE4u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                }
                R(3) = R(26);
                R(4) = R(25);
                R(5) = R(27);
                R(6) = R(31);
                BL(0x8006BFF8u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
                R(3) = R(25);
            } else {
                R(3) = 0;
            }
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x8006C020: calls __register_global_object */
static void audio_6c020(GM_CTX) {
    I2_FN(0x8006C020u);
    R(6) = GM_HA(D_8030F020);
    LFS(2, F_2160);
    R(6) = D_8030F020;
    LFS(1, F_M30);
    R(4) = GM_HA(FN_8006C090);
    LFS(0, F_M478);
    R(5) = GM_HA(D_80355EE8);
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_8006C090;
    gm_set_u32(D_8030F020 + 0xC, R(0));
    R(5) = D_80355EE8;
    R(3) = 0;
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    STFS(D_8030F020 + 0x18, 2);
    STFS(D_8030F020 + 0x1C, 1);
    STFS(D_8030F020 + 0x20, 0);
    BL(0x8006C078u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_80429D58, R(0));
}

/* ================================================================== 8006C090-8006C420: acpy */
/* the dAcPy_c helpers in the unit (by use) */

/* 0x8006C090: calls __destroy_arr */
static void acpy_6c090(GM_CTX) {
    R(3) = GM_HA(D_8030F020);
    R(4) = GM_HA(FN_80014200);
    R(3) = D_8030F020;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);                  /* (a tail call: b) */
}

/* 0x8006C0B0: a leaf (its arguments' fields only) */
static void acpy_6c0b0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3), R(0));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
}

/* 0x8006C0E0: a leaf (its arguments' fields only) */
static void acpy_6c0e0(GM_CTX) {
    R(0) = 5;
    R(5) = R(3);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 4);
        if (CMPS(R(0), 0) == 0) break;
        R(5) = R(5) + 4;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x8006C120: calls fManager_c::searchBaseByID */
static void acpy_6c120(GM_CTX) {
    I2_FN(0x8006C120u);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 4);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8006C15Cu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                gm_set_u32(R(30) + 4, R(31));
            }
        }
        R(0) = gm_u32(R(30) + 4);
        if (CMPS(R(0), 0) != 0) {
            NV_R(29, R(29) + 1);
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 5) >= 0) break;
        GM_LOOP();
    }
    R(0) = R(29) - 5;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8006C1C0: calls daPyMng_c::getNumInGame, fn_8006C120, daPyMng_c::getPlayer, dActor_c::construct, fManager_c::searchBaseByID, daPlBase_c::testFlag, virtual calls; uses dInfo_c::mGameFlag, dStageActorMgr_c::instance, dActorMng_c::m_instance, daPyMng_c::mActPlayerInfo */
static void acpy_6c1c0(GM_CTX) {
    I2_FN(0x8006C1C0u);
    R(11) = R(1) + 48;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    NV_R(31, R(3));
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8006C1E8u, hle_getNumInGame__9daPyMng_cFv);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
            R(0) = gm_u8(R(3) + 3018);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u32(R(31) + 32);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = gm_u32(R(31) + 28);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = gm_u32(R(31) + 24);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(31) + 24, R(0));
                            if (CMPS(R(0), 1800) >= 0) {
                                R(0) = 1800;
                                gm_set_u32(R(31) + 24, R(0));
                            }
                            R(3) = gm_u32(R(31));
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(31);
                                BL(0x8006C324u, hle_fn_8006C120);
                                if (CMPS(R(3), 0) == 0) {
                                    NV_R(27, 0);
                                    NV_R(28, 1);
                                    NV_R(29, 0);
                                    for (;;) {
                                        R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                        R(0) = R(28) & R(0);
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = R(29);
                                            BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(0) = gm_u32(R(3) + 4240);
                                                R(0) = (int8_t)R(0);
                                                CR0(ctx, R(0));
                                                if (CR_BIT(ctx, 2)) {
                                                    NV_R(27, R(27) + 1);
                                                }
                                            }
                                        }
                                        NV_R(29, R(29) + 1);
                                        NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                        if (CMPS(R(29), 4) >= 0) break;
                                        GM_LOOP();
                                    }
                                    if (CMPS(R(27), 0) != 0) {
                                        R(3) = 1200;
                                        if (CMPS(R(27), 3) < 0) {
                                            if (CMPS(R(27), 2) >= 0) {
                                                R(3) = 900;
                                            }
                                        } else {
                                            R(3) = 600;
                                        }
                                        R(0) = gm_u32(R(31) + 24);
                                        if (CMPS(R(0), R(3)) >= 0) {
                                            LFS(1, F_0_AT_8042BC28);
                                            R(5) = R(1) + 8;
                                            LFS(0, F_7300);
                                            R(3) = 221;
                                            STFS(R(1) + 8, 1);
                                            R(4) = 256;
                                            R(6) = 0;
                                            R(7) = 0;
                                            STFS(R(1) + 12, 1);
                                            STFS(R(1) + 16, 0);
                                            BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(0) = gm_u32(R(3));
                                                gm_set_u32(R(31), R(0));
                                            }
                                        }
                                    }
                                }
                            } else {
                                BL(0x8006C304u, hle_search__7fBase_cFUi);
                                if (CMPS(R(3), 0) == 0) {
                                    R(0) = 0;
                                    gm_set_u32(R(31), R(0));
                                    R(3) = R(31);
                                    BL(0x8006C324u, hle_fn_8006C120);
                                    if (CMPS(R(3), 0) == 0) {
                                        NV_R(27, 0);
                                        NV_R(28, 1);
                                        NV_R(29, 0);
                                        for (;;) {
                                            R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                            R(0) = R(28) & R(0);
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = R(29);
                                                BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                                if (CMPS(R(3), 0) != 0) {
                                                    R(0) = gm_u32(R(3) + 4240);
                                                    R(0) = (int8_t)R(0);
                                                    CR0(ctx, R(0));
                                                    if (CR_BIT(ctx, 2)) {
                                                        NV_R(27, R(27) + 1);
                                                    }
                                                }
                                            }
                                            NV_R(29, R(29) + 1);
                                            NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                            if (CMPS(R(29), 4) >= 0) break;
                                            GM_LOOP();
                                        }
                                        if (CMPS(R(27), 0) != 0) {
                                            R(3) = 1200;
                                            if (CMPS(R(27), 3) < 0) {
                                                if (CMPS(R(27), 2) >= 0) {
                                                    R(3) = 900;
                                                }
                                            } else {
                                                R(3) = 600;
                                            }
                                            R(0) = gm_u32(R(31) + 24);
                                            if (CMPS(R(0), R(3)) >= 0) {
                                                LFS(1, F_0_AT_8042BC28);
                                                R(5) = R(1) + 8;
                                                LFS(0, F_7300);
                                                R(3) = 221;
                                                STFS(R(1) + 8, 1);
                                                R(4) = 256;
                                                R(6) = 0;
                                                R(7) = 0;
                                                STFS(R(1) + 12, 1);
                                                STFS(R(1) + 16, 0);
                                                BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                                if (CMPS(R(3), 0) != 0) {
                                                    R(0) = gm_u32(R(3));
                                                    gm_set_u32(R(31), R(0));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            NV_R(29, 0);
                            NV_R(28, 0);
                            NV_R(30, 1);
                            for (;;) {
                                R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = R(28);
                                    BL(0x8006C27Cu, hle_getPlayer__9daPyMng_cFi);
                                    NV_R(27, R(3));
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 4;
                                        BL(0x8006C290u, hle_testFlag__10daPlBase_cFi);
                                        if (CMPS(R(3), 0) != 0) {
                                            NV_R(29, 1);
                                        }
                                        R(12) = gm_u32(R(27) + 96);
                                        R(3) = R(27);
                                        R(12) = gm_u32(R(12) + 288);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8006C2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        if (CMPS(R(3), 0) != 0) {
                                            NV_R(29, 1);
                                        }
                                    }
                                    if (CMPS(R(29), 0) != 0) {
                                        gm_set_u32(R(31) + 28, R(30));
                                    }
                                }
                                NV_R(28, R(28) + 1);
                                if (CMPS(R(28), 4) >= 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                } else {
                    R(3) = gm_u32(R(3) + 984);
                    BL(0x8006C220u, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(31) + 32);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = gm_u32(R(31) + 28);
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = gm_u32(R(31) + 24);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(31) + 24, R(0));
                                if (CMPS(R(0), 1800) >= 0) {
                                    R(0) = 1800;
                                    gm_set_u32(R(31) + 24, R(0));
                                }
                                R(3) = gm_u32(R(31));
                                if (CMPS(R(3), 0) == 0) {
                                    R(3) = R(31);
                                    BL(0x8006C324u, hle_fn_8006C120);
                                    if (CMPS(R(3), 0) == 0) {
                                        NV_R(27, 0);
                                        NV_R(28, 1);
                                        NV_R(29, 0);
                                        for (;;) {
                                            R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                            R(0) = R(28) & R(0);
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = R(29);
                                                BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                                if (CMPS(R(3), 0) != 0) {
                                                    R(0) = gm_u32(R(3) + 4240);
                                                    R(0) = (int8_t)R(0);
                                                    CR0(ctx, R(0));
                                                    if (CR_BIT(ctx, 2)) {
                                                        NV_R(27, R(27) + 1);
                                                    }
                                                }
                                            }
                                            NV_R(29, R(29) + 1);
                                            NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                            if (CMPS(R(29), 4) >= 0) break;
                                            GM_LOOP();
                                        }
                                        if (CMPS(R(27), 0) != 0) {
                                            R(3) = 1200;
                                            if (CMPS(R(27), 3) < 0) {
                                                if (CMPS(R(27), 2) >= 0) {
                                                    R(3) = 900;
                                                }
                                            } else {
                                                R(3) = 600;
                                            }
                                            R(0) = gm_u32(R(31) + 24);
                                            if (CMPS(R(0), R(3)) >= 0) {
                                                LFS(1, F_0_AT_8042BC28);
                                                R(5) = R(1) + 8;
                                                LFS(0, F_7300);
                                                R(3) = 221;
                                                STFS(R(1) + 8, 1);
                                                R(4) = 256;
                                                R(6) = 0;
                                                R(7) = 0;
                                                STFS(R(1) + 12, 1);
                                                STFS(R(1) + 16, 0);
                                                BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                                if (CMPS(R(3), 0) != 0) {
                                                    R(0) = gm_u32(R(3));
                                                    gm_set_u32(R(31), R(0));
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    BL(0x8006C304u, hle_search__7fBase_cFUi);
                                    if (CMPS(R(3), 0) == 0) {
                                        R(0) = 0;
                                        gm_set_u32(R(31), R(0));
                                        R(3) = R(31);
                                        BL(0x8006C324u, hle_fn_8006C120);
                                        if (CMPS(R(3), 0) == 0) {
                                            NV_R(27, 0);
                                            NV_R(28, 1);
                                            NV_R(29, 0);
                                            for (;;) {
                                                R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                                R(0) = R(28) & R(0);
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(3) = R(29);
                                                    BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                                    if (CMPS(R(3), 0) != 0) {
                                                        R(0) = gm_u32(R(3) + 4240);
                                                        R(0) = (int8_t)R(0);
                                                        CR0(ctx, R(0));
                                                        if (CR_BIT(ctx, 2)) {
                                                            NV_R(27, R(27) + 1);
                                                        }
                                                    }
                                                }
                                                NV_R(29, R(29) + 1);
                                                NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                                if (CMPS(R(29), 4) >= 0) break;
                                                GM_LOOP();
                                            }
                                            if (CMPS(R(27), 0) != 0) {
                                                R(3) = 1200;
                                                if (CMPS(R(27), 3) < 0) {
                                                    if (CMPS(R(27), 2) >= 0) {
                                                        R(3) = 900;
                                                    }
                                                } else {
                                                    R(3) = 600;
                                                }
                                                R(0) = gm_u32(R(31) + 24);
                                                if (CMPS(R(0), R(3)) >= 0) {
                                                    LFS(1, F_0_AT_8042BC28);
                                                    R(5) = R(1) + 8;
                                                    LFS(0, F_7300);
                                                    R(3) = 221;
                                                    STFS(R(1) + 8, 1);
                                                    R(4) = 256;
                                                    R(6) = 0;
                                                    R(7) = 0;
                                                    STFS(R(1) + 12, 1);
                                                    STFS(R(1) + 16, 0);
                                                    BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                                    if (CMPS(R(3), 0) != 0) {
                                                        R(0) = gm_u32(R(3));
                                                        gm_set_u32(R(31), R(0));
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                NV_R(29, 0);
                                NV_R(28, 0);
                                NV_R(30, 1);
                                for (;;) {
                                    R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                    R(0) = R(0) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = R(28);
                                        BL(0x8006C27Cu, hle_getPlayer__9daPyMng_cFi);
                                        NV_R(27, R(3));
                                        if (CMPS(R(3), 0) != 0) {
                                            R(4) = 4;
                                            BL(0x8006C290u, hle_testFlag__10daPlBase_cFi);
                                            if (CMPS(R(3), 0) != 0) {
                                                NV_R(29, 1);
                                            }
                                            R(12) = gm_u32(R(27) + 96);
                                            R(3) = R(27);
                                            R(12) = gm_u32(R(12) + 288);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x8006C2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            if (CMPS(R(3), 0) != 0) {
                                                NV_R(29, 1);
                                            }
                                        }
                                        if (CMPS(R(29), 0) != 0) {
                                            gm_set_u32(R(31) + 28, R(30));
                                        }
                                    }
                                    NV_R(28, R(28) + 1);
                                    if (CMPS(R(28), 4) >= 0) break;
                                    GM_LOOP();
                                }
                            }
                        }
                    } else {
                        R(3) = gm_u32(R(3) + 1528);
                        R(0) = gm_u32(R(3) + 4);
                        if (CMPS(R(0), 0) > 0) {
                            R(0) = gm_u32(R(31) + 32);
                            if (CMPS(R(0), 0) == 0) {
                                R(0) = gm_u32(R(31) + 28);
                                if (CMPS(R(0), 0) != 0) {
                                    R(3) = gm_u32(R(31) + 24);
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(31) + 24, R(0));
                                    if (CMPS(R(0), 1800) >= 0) {
                                        R(0) = 1800;
                                        gm_set_u32(R(31) + 24, R(0));
                                    }
                                    R(3) = gm_u32(R(31));
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(31);
                                        BL(0x8006C324u, hle_fn_8006C120);
                                        if (CMPS(R(3), 0) == 0) {
                                            NV_R(27, 0);
                                            NV_R(28, 1);
                                            NV_R(29, 0);
                                            for (;;) {
                                                R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                                R(0) = R(28) & R(0);
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(3) = R(29);
                                                    BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                                    if (CMPS(R(3), 0) != 0) {
                                                        R(0) = gm_u32(R(3) + 4240);
                                                        R(0) = (int8_t)R(0);
                                                        CR0(ctx, R(0));
                                                        if (CR_BIT(ctx, 2)) {
                                                            NV_R(27, R(27) + 1);
                                                        }
                                                    }
                                                }
                                                NV_R(29, R(29) + 1);
                                                NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                                if (CMPS(R(29), 4) >= 0) break;
                                                GM_LOOP();
                                            }
                                            if (CMPS(R(27), 0) != 0) {
                                                R(3) = 1200;
                                                if (CMPS(R(27), 3) < 0) {
                                                    if (CMPS(R(27), 2) >= 0) {
                                                        R(3) = 900;
                                                    }
                                                } else {
                                                    R(3) = 600;
                                                }
                                                R(0) = gm_u32(R(31) + 24);
                                                if (CMPS(R(0), R(3)) >= 0) {
                                                    LFS(1, F_0_AT_8042BC28);
                                                    R(5) = R(1) + 8;
                                                    LFS(0, F_7300);
                                                    R(3) = 221;
                                                    STFS(R(1) + 8, 1);
                                                    R(4) = 256;
                                                    R(6) = 0;
                                                    R(7) = 0;
                                                    STFS(R(1) + 12, 1);
                                                    STFS(R(1) + 16, 0);
                                                    BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                                    if (CMPS(R(3), 0) != 0) {
                                                        R(0) = gm_u32(R(3));
                                                        gm_set_u32(R(31), R(0));
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        BL(0x8006C304u, hle_search__7fBase_cFUi);
                                        if (CMPS(R(3), 0) == 0) {
                                            R(0) = 0;
                                            gm_set_u32(R(31), R(0));
                                            R(3) = R(31);
                                            BL(0x8006C324u, hle_fn_8006C120);
                                            if (CMPS(R(3), 0) == 0) {
                                                NV_R(27, 0);
                                                NV_R(28, 1);
                                                NV_R(29, 0);
                                                for (;;) {
                                                    R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                                    R(0) = R(28) & R(0);
                                                    CR0(ctx, R(0));
                                                    if (!CR_BIT(ctx, 2)) {
                                                        R(3) = R(29);
                                                        BL(0x8006C34Cu, hle_getPlayer__9daPyMng_cFi);
                                                        if (CMPS(R(3), 0) != 0) {
                                                            R(0) = gm_u32(R(3) + 4240);
                                                            R(0) = (int8_t)R(0);
                                                            CR0(ctx, R(0));
                                                            if (CR_BIT(ctx, 2)) {
                                                                NV_R(27, R(27) + 1);
                                                            }
                                                        }
                                                    }
                                                    NV_R(29, R(29) + 1);
                                                    NV_R(28, rotl32(R(28), 1) & 0xFEu);
                                                    if (CMPS(R(29), 4) >= 0) break;
                                                    GM_LOOP();
                                                }
                                                if (CMPS(R(27), 0) != 0) {
                                                    R(3) = 1200;
                                                    if (CMPS(R(27), 3) < 0) {
                                                        if (CMPS(R(27), 2) >= 0) {
                                                            R(3) = 900;
                                                        }
                                                    } else {
                                                        R(3) = 600;
                                                    }
                                                    R(0) = gm_u32(R(31) + 24);
                                                    if (CMPS(R(0), R(3)) >= 0) {
                                                        LFS(1, F_0_AT_8042BC28);
                                                        R(5) = R(1) + 8;
                                                        LFS(0, F_7300);
                                                        R(3) = 221;
                                                        STFS(R(1) + 8, 1);
                                                        R(4) = 256;
                                                        R(6) = 0;
                                                        R(7) = 0;
                                                        STFS(R(1) + 12, 1);
                                                        STFS(R(1) + 16, 0);
                                                        BL(0x8006C3D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                                        if (CMPS(R(3), 0) != 0) {
                                                            R(0) = gm_u32(R(3));
                                                            gm_set_u32(R(31), R(0));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    NV_R(29, 0);
                                    NV_R(28, 0);
                                    NV_R(30, 1);
                                    for (;;) {
                                        R(0) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                                        R(0) = R(0) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = R(28);
                                            BL(0x8006C27Cu, hle_getPlayer__9daPyMng_cFi);
                                            NV_R(27, R(3));
                                            if (CMPS(R(3), 0) != 0) {
                                                R(4) = 4;
                                                BL(0x8006C290u, hle_testFlag__10daPlBase_cFi);
                                                if (CMPS(R(3), 0) != 0) {
                                                    NV_R(29, 1);
                                                }
                                                R(12) = gm_u32(R(27) + 96);
                                                R(3) = R(27);
                                                R(12) = gm_u32(R(12) + 288);
                                                ctx->ctr = R(12);
                                                { ctx->lr = 0x8006C2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                                if (CMPS(R(3), 0) != 0) {
                                                    NV_R(29, 1);
                                                }
                                            }
                                            if (CMPS(R(29), 0) != 0) {
                                                gm_set_u32(R(31) + 28, R(30));
                                            }
                                        }
                                        NV_R(28, R(28) + 1);
                                        if (CMPS(R(28), 4) >= 0) break;
                                        GM_LOOP();
                                    }
                                }
                            }
                        } else {
                            R(0) = 1;
                            gm_set_u32(R(31) + 32, R(0));
                        }
                    }
                }
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8006C400 dAcPy_c::isChange: a leaf (its arguments' fields only) */
static void dacpy_isChange(GM_CTX) {
    R(0) = gm_u8(R(3) + 5437);
    R(3) = (int8_t)R(0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* ================================================================== 8006C420-8006C6D0: base */
/* dBase_c (d_base.cpp, the rest) */

/* 0x8006C420 dBase_c::__ct: calls fBase_c::fBase_c, virtual calls, dProf_getName__FUs */
static void dbase__ct(GM_CTX) {
    I2_FN(0x8006C420u);
    NV_R(31, R(3));
    BL(0x8006C438u, hle_fn_80161AD0);
    R(4) = GM_HA(D_8030F1D8);
    R(0) = 0;
    R(4) = D_8030F1D8;
    gm_set_u32(R(31) + 100, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 96, R(4));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 76);
    ctx->ctr = R(12);
    { ctx->lr = 0x8006C460u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(31) + 104, R(3));
    R(3) = gm_u16(R(31) + 8);
    BL(0x8006C46Cu, hle_dProf_getName__FUs);
    gm_set_u32(R(31) + 108, R(3));
    R(3) = R(31);
}

/* 0x8006C490 dBase_c::__dt: calls cOwnerSetMg_c::clear, fn_80161C40, fBase_c::operator */
static void dbase__dt(GM_CTX) {
    I2_FN(0x8006C490u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x64u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x8006C4C0u, hle_fn_801618C0);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8006C4CCu, hle_fn_80161C40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8006C4DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8006C680: a leaf (its arguments' fields only) */
static void base_6c680(GM_CTX) {

}

/* ================================================================== 8006C6D0-8006CF40: bactor */
/* dBaseActor_c (d_base_actor.cpp; the symbol map's dActor_c; the rest) */

/* 0x8006CA50 dActor_c::specialDraw1 (NSMBW-Decomp: dBaseActor_c::draw2D): a leaf (its arguments' fields only) */
static void dbaseactor_draw2D(GM_CTX) {

}

/* 0x8006CA60 dActor_c::specialDraw2 (NSMBW-Decomp: dBaseActor_c::draw2D_lyt2): a leaf (its arguments' fields only) */
static void dbaseactor_draw2D_lyt2(GM_CTX) {

}

/* 0x8006CC00 (NSMBW-Decomp: dBaseActor_c::calcSpeed, by its order): calls nw4r::math::SinFIdx, nw4r::math::CosFIdx */
static void dbaseactor_calcSpeed(GM_CTX) {
    I2_FN(0x8006CC00u);
    R(4) = R(1) + 10;
    NV_R(31, R(3));
    R(0) = (int16_t)gm_u16(R(3) + 264);
    gm_set_u16(R(1) + 10, R(0));
    psq_l(ctx, base, 1, R(4), 1, 3);
    LFS(0, F_0_00390625_AT_8042BC38);
    FS(1, F(0) * F(1));
    BL(0x8006CC38u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)gm_u16(R(31) + 264);
    R(3) = R(1) + 8;
    gm_set_u16(R(1) + 8, R(0));
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_AT_8042BC38);
    FS(1, F(0) * F(1));
    BL(0x8006CC58u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 236);
    LFS(0, R(31) + 276);
    LFS(3, R(31) + 268);
    FS(0, F(2) + F(0));
    LFS(2, R(31) + 280);
    FS(1, F(3) * F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        FMR(2, 0);
    }
    LFS(0, R(31) + 268);
    STFS(R(31) + 236, 2);
    FS(0, F(0) * F(31));
    STFS(R(31) + 240, 1);
    STFS(R(31) + 232, 0);
}

/* ================================================================== 8008DED0-8008ED70: course */
/* dCoin_c, dCdFile_c / dCd_c (d_coin.cpp, d_cd.cpp: the symbol map's dCourse_c; the rest),
 * dCurtainMng_c */

/* 0x8008DFF0 (NSMBW-Decomp: dCdFile_c::loadCourseData, by its order): calls sprintf, RetrieveFileFromArcAlt; uses "course/course%d.bin", DVDClass, dScStage_c::mCdArcName */
static void dcdfile_loadCourseData(GM_CTX) {
    I2_FN(0x8008DFF0u);
    R(5) = R(4);
    R(5) = R(5) + 1;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(4));
    R(4) = GM_HA(STR_80310E00);
    R(3) = R(1) + 8;
    R(4) = STR_80310E00;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8008E024u, sprintf_802E17DC);
    R(3) = gm_u32(DVDCLASS);
    R(4) = DSCSTAGE_C_MCDARCNAME;
    R(5) = R(1) + 8;
    R(3) = R(3) + 4;
    BL(0x8008E03Cu, hle_RetrieveFileFromArcAlt);
    R(8) = GM_HA(D_802F00F8);
    R(0) = 7;
    R(6) = R(3);
    R(7) = R(31);
    R(8) = D_802F00F8;
    R(9) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(7) + 8, R(4));
            gm_set_u32(R(7) + 64, R(4));
            gm_set_u32(R(7) + 120, R(4));
        } else {
            R(5) = gm_u32(R(6));
            R(0) = gm_u32(R(8));
            R(5) = R(3) + R(5);
            gm_set_u32(R(7) + 8, R(5));
            R(5) = gm_u32(R(6) + 4);
            gm_set_u32(R(7) + 64, R(5));
            R(0) = divwu(R(5), R(0));
            gm_set_u32(R(7) + 120, R(0));
        }
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(7) + 12, R(4));
            gm_set_u32(R(7) + 68, R(4));
            gm_set_u32(R(7) + 124, R(4));
        } else {
            R(5) = gm_u32(R(6) + 8);
            R(0) = gm_u32(R(8) + 4);
            R(5) = R(3) + R(5);
            gm_set_u32(R(7) + 12, R(5));
            R(5) = gm_u32(R(6) + 12);
            gm_set_u32(R(7) + 68, R(5));
            R(0) = divwu(R(5), R(0));
            gm_set_u32(R(7) + 124, R(0));
        }
        R(6) = R(6) + 16;
        R(7) = R(7) + 8;
        R(8) = R(8) + 8;
        R(9) = R(9) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = 4;
    R(4) = R(31);
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(4) + 176, R(3));
        gm_set_u32(R(4) + 432, R(3));
        gm_set_u32(R(4) + 688, R(3));
        gm_set_u32(R(4) + 180, R(3));
        gm_set_u32(R(4) + 436, R(3));
        gm_set_u32(R(4) + 692, R(3));
        gm_set_u32(R(4) + 184, R(3));
        gm_set_u32(R(4) + 440, R(3));
        gm_set_u32(R(4) + 696, R(3));
        gm_set_u32(R(4) + 188, R(3));
        gm_set_u32(R(4) + 444, R(3));
        gm_set_u32(R(4) + 700, R(3));
        gm_set_u32(R(4) + 192, R(3));
        gm_set_u32(R(4) + 448, R(3));
        gm_set_u32(R(4) + 704, R(3));
        gm_set_u32(R(4) + 196, R(3));
        gm_set_u32(R(4) + 452, R(3));
        gm_set_u32(R(4) + 708, R(3));
        gm_set_u32(R(4) + 200, R(3));
        gm_set_u32(R(4) + 456, R(3));
        gm_set_u32(R(4) + 712, R(3));
        gm_set_u32(R(4) + 204, R(3));
        gm_set_u32(R(4) + 460, R(3));
        gm_set_u32(R(4) + 716, R(3));
        gm_set_u32(R(4) + 208, R(3));
        gm_set_u32(R(4) + 464, R(3));
        gm_set_u32(R(4) + 720, R(3));
        gm_set_u32(R(4) + 212, R(3));
        gm_set_u32(R(4) + 468, R(3));
        gm_set_u32(R(4) + 724, R(3));
        gm_set_u32(R(4) + 216, R(3));
        gm_set_u32(R(4) + 472, R(3));
        gm_set_u32(R(4) + 728, R(3));
        gm_set_u32(R(4) + 220, R(3));
        gm_set_u32(R(4) + 476, R(3));
        gm_set_u32(R(4) + 732, R(3));
        gm_set_u32(R(4) + 224, R(3));
        gm_set_u32(R(4) + 480, R(3));
        gm_set_u32(R(4) + 736, R(3));
        gm_set_u32(R(4) + 228, R(3));
        gm_set_u32(R(4) + 484, R(3));
        gm_set_u32(R(4) + 740, R(3));
        gm_set_u32(R(4) + 232, R(3));
        gm_set_u32(R(4) + 488, R(3));
        gm_set_u32(R(4) + 744, R(3));
        gm_set_u32(R(4) + 236, R(3));
        gm_set_u32(R(4) + 492, R(3));
        gm_set_u32(R(4) + 748, R(3));
        R(4) = R(4) + 64;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + 148);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(31) + 36);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u8(R(5) + 12);
                if (CMPU(R(0), 0x40u) < 0) {
                    R(0) = rotl32(R(0), 2) & 0x3FCu;
                    R(4) = R(31) + R(0);
                    R(3) = gm_u32(R(4) + 432);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(4) + 432, R(0));
                }
                R(5) = R(5) + 16;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
        R(0) = 8;
        R(3) = gm_u32(R(31) + 36);
        R(4) = 0;
        ctx->ctr = R(0);
        for (;;) {
            gm_set_u32(R(31) + 176, R(3));
            R(0) = gm_u32(R(31) + 432);
            gm_set_u32(R(31) + 688, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 432);
            gm_set_u32(R(31) + 180, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 436);
            gm_set_u32(R(31) + 692, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 436);
            gm_set_u32(R(31) + 184, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 440);
            gm_set_u32(R(31) + 696, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 440);
            gm_set_u32(R(31) + 188, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 444);
            gm_set_u32(R(31) + 700, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 444);
            gm_set_u32(R(31) + 192, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 448);
            gm_set_u32(R(31) + 704, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 448);
            gm_set_u32(R(31) + 196, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 452);
            gm_set_u32(R(31) + 708, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 452);
            gm_set_u32(R(31) + 200, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 456);
            gm_set_u32(R(31) + 712, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 456);
            gm_set_u32(R(31) + 204, R(3));
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(31) + 460);
            gm_set_u32(R(31) + 716, R(4));
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(31) + 460);
            NV_R(31, R(31) + 32);
            R(4) = R(4) + R(0);
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
}

/* 0x8008EAF0 (NSMBW-Decomp: dCdFile_c::getScrlAreaDataP): a leaf (its arguments' fields only) */
static void dcdfile_getScrlAreaDataP(GM_CTX) {
    R(0) = gm_u32(R(3) + 164);
    if (CMPU(R(0), R(4)) <= 0) {
        R(3) = 0;
        return;
    }
    R(0) = (int32_t)R(4) * 20;
    R(3) = gm_u32(R(3) + 52);
    R(3) = R(3) + R(0);
}

/* 0x8008EB20 (NSMBW-Decomp: dCd_c::createInstance, by its order): calls fn_8016E4F0, __nw__FUl, __construct_array; uses dCd_c::m_instance */
static void dcd_createInstance(GM_CTX) {
    I2_FN(0x8008EB20u);
    BL(0x8008EB38u, hle_fn_8016E4F0);
    NV_R(30, R(3));
    R(3) = 3776;
    BL(0x8008EB44u, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(FN_8008EB90);
        R(5) = GM_HA(FN_8008EBA0);
        R(4) = FN_8008EB90;
        R(6) = 944;
        R(5) = FN_8008EBA0;
        R(7) = 4;
        BL(0x8008EB6Cu, __construct_array_802DC9A0);
        gm_set_u32(DCD_C_M_INSTANCE, R(31));
    }
    R(3) = R(30);
    BL(0x8008EB78u, hle_fn_8016E4F0);
}

/* 0x8008EB90 (NSMBW-Decomp: dCd_c::deleteInstance, by its order): a leaf (its arguments' fields only) */
static void dcd_deleteInstance(GM_CTX) {
    R(4) = D_80310E20;
    gm_set_u32(R(3), R(4));
}

/* 0x8008EBA0 (NSMBW-Decomp: dCd_c::loadCourseData, by its order): calls __dl__FPv */
static void dcd_loadCourseData(GM_CTX) {
    I2_FN(0x8008EBA0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8008EBC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8008EBE0 (NSMBW-Decomp: dCd_c::setCourseArcName, by its order): calls __destroy_arr, __dl__FPv; uses dCd_c::m_instance */
static void dcd_setCourseArcName(GM_CTX) {
    I2_FN(0x8008EBE0u);
    NV_R(31, gm_u32(DCD_C_M_INSTANCE));
    if (CMPS(R(31), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            R(4) = GM_HA(FN_8008EBA0);
            gm_set_u32(DCD_C_M_INSTANCE, R(0));
            R(3) = R(31);
            R(4) = FN_8008EBA0;
            R(5) = 944;
            R(6) = 4;
            BL(0x8008EC20u, __destroy_arr_802DCA98);
            R(3) = R(31);
            BL(0x8008EC28u, __dl__FPv_802B9280);
        }
    }
}

/* 0x8008EC40: calls dCdFile_c::loadCourseData */
static void course_8ec40(GM_CTX) {
    I2_FN(0x8008EC40u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8008EC68u, hle_fn_8008DFF0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 944);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8008EC90: calls sprintf; uses "%02d-%02d" */
static void course_8ec90(GM_CTX) {
    R(6) = R(4);
    R(7) = R(3);
    R(4) = GM_HA(STR_80310E14);
    R(3) = R(5);
    R(4) = STR_80310E14;
    R(5) = R(7) + 1;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    sprintf_802E17DC(ctx, base);                  /* (a tail call: b) */
}

/* ================================================================== 8008ED70-8008F110: cyuukan */
/* dCyuukan_c (d_cyuukan.cpp: the midway point) */

/* 0x8008ED70 (NSMBW-Decomp: dCyuukan_c::dCyuukan_c, by its order): calls dCyuukan_c::clear */
static void dcyuukan_ct(GM_CTX) {
    I2_FN(0x8008ED70u);
    R(4) = D_80310E30;
    NV_R(31, R(3));
    gm_set_u32(R(3), R(4));
    BL(0x8008ED94u, hle_fn_8008EDB0);
    R(3) = R(31);
}

/* 0x8008EDB0 (NSMBW-Decomp: dCyuukan_c::clear, by its order): a leaf (its arguments' fields only) */
static void dcyuukan_clear(GM_CTX) {
    LFS(0, F_0_AT_8042C040);
    R(5) = 255;
    R(6) = 0;
    R(0) = -1;
    R(4) = 4;
    gm_set_u32(R(3) + 20, R(6));
    gm_set_u8(R(3) + 24, R(5));
    gm_set_u8(R(3) + 25, R(5));
    gm_set_u8(R(3) + 26, R(5));
    gm_set_u8(R(3) + 27, R(5));
    gm_set_u8(R(3) + 28, R(6));
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 44, R(4));
    gm_set_u32(R(3) + 48, R(4));
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u32(R(3) + 36, R(4));
    gm_set_u32(R(3) + 40, R(4));
}

/* 0x8008EE00 (NSMBW-Decomp: dCyuukan_c::courseIN, by its order): calls dCyuukan_c::clear, dCyuukan_c::checkEntry; uses dInfo_c::m_startGameInfo, dInfo_c::m_instance */
static void dcyuukan_courseIN(GM_CTX) {
    I2_FN(0x8008EE00u);
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(31, R(3));
    R(7) = gm_u8(DINFO_C_M_STARTGAMEINFO + 0xD);
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    R(6) = gm_u8(DINFO_C_M_STARTGAMEINFO + 0xC);
    if (CMPU(R(7), 0x19u) < 0) {
        if (CMPU(R(7), 0x28u) != 0) {
            R(0) = gm_u8(R(5) + 947);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                BL(0x8008EE84u, hle_fn_8008EDB0);
            } else {
                R(4) = DINFO_C_M_STARTGAMEINFO;
                R(0) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31);
                    BL(0x8008EE84u, hle_fn_8008EDB0);
                } else {
                    R(0) = gm_u8(R(3) + 25);
                    if (CMPU(R(7), R(0)) != 0) {
                        R(3) = R(31);
                        BL(0x8008EE84u, hle_fn_8008EDB0);
                    } else {
                        R(0) = gm_u8(R(3) + 24);
                        if (CMPU(R(6), R(0)) == 0) {
                            R(3) = R(31);
                            BL(0x8008EE90u, hle_fn_8008EEC0);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(31);
                                BL(0x8008EEA0u, hle_fn_8008EDB0);
                            }
                        } else {
                            R(3) = R(31);
                            BL(0x8008EE84u, hle_fn_8008EDB0);
                        }
                    }
                }
            }
        }
    } else {
        if (CMPU(R(7), 0x1Fu) > 0) {
            if (CMPU(R(7), 0x28u) != 0) {
                R(0) = gm_u8(R(5) + 947);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31);
                    BL(0x8008EE84u, hle_fn_8008EDB0);
                } else {
                    R(4) = DINFO_C_M_STARTGAMEINFO;
                    R(0) = gm_u32(DINFO_C_M_STARTGAMEINFO + 0x8);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = R(31);
                        BL(0x8008EE84u, hle_fn_8008EDB0);
                    } else {
                        R(0) = gm_u8(R(3) + 25);
                        if (CMPU(R(7), R(0)) != 0) {
                            R(3) = R(31);
                            BL(0x8008EE84u, hle_fn_8008EDB0);
                        } else {
                            R(0) = gm_u8(R(3) + 24);
                            if (CMPU(R(6), R(0)) == 0) {
                                R(3) = R(31);
                                BL(0x8008EE90u, hle_fn_8008EEC0);
                                if (CMPS(R(3), 0) == 0) {
                                    R(3) = R(31);
                                    BL(0x8008EEA0u, hle_fn_8008EDB0);
                                }
                            } else {
                                R(3) = R(31);
                                BL(0x8008EE84u, hle_fn_8008EDB0);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x8008EEC0 (NSMBW-Decomp: dCyuukan_c::checkEntry, by its order): calls daPyMng_c::getPlayerIndex, dGameCom::PlayerEnterCheck */
static void dcyuukan_checkEntry(GM_CTX) {
    I2_FN(0x8008EEC0u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 44);
        if (CMPS(R(3), 4) != 0) {
            BL(0x8008EEECu, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
            BL(0x8008EEF0u, PlayerEnterCheck__8dGameComFi_800B4710);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                break;
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 2) >= 0) {
            R(3) = 1;
            break;
        }
        GM_LOOP();
    }
}

/* 0x8008EF30 (NSMBW-Decomp: dCyuukan_c::setCyuukanData, by its order): calls daPyMng_c::getPlayerSetPos; uses daPyMng_c::mPlayerType, dScStage_c::m_instance, dScStage_c::mCollectionCoin */
static void dcyuukan_setCyuukanData(GM_CTX) {
    I2_FN(0x8008EF30u);
    R(0) = (int8_t)R(6);
    R(6) = GM_HA(DAPYMNG_C_MPLAYERTYPE);
    R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = DAPYMNG_C_MPLAYERTYPE;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(10) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    NV_R(31, R(3));
    R(9) = gm_u32(R(6) + R(8));
    R(6) = R(3) + R(0);
    R(8) = gm_u8(R(10) + 4620);
    R(0) = R(7) & 0xFFu;
    gm_set_u8(R(3) + 24, R(8));
    R(7) = gm_u8(R(10) + 4621);
    gm_set_u8(R(3) + 25, R(7));
    R(7) = gm_u8(R(10) + 4622);
    gm_set_u8(R(3) + 26, R(7));
    gm_set_u8(R(3) + 27, R(5));
    gm_set_u32(R(6) + 44, R(9));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 4, R(4));
    R(3) = R(1) + 8;
    R(4) = gm_u8(R(10) + 4622);
    BL(0x8008EF9Cu, hle_getPlayerSetPos__9daPyMng_cFUcUc);
    R(4) = gm_u32(R(1) + 8);
    R(5) = GM_HA(DSCSTAGE_C_MCOLLECTIONCOIN);
    R(3) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(1) + 20, R(4));
    gm_set_u32(R(1) + 24, R(3));
    LFS(2, R(1) + 20);
    gm_set_u32(R(1) + 28, R(0));
    LFS(1, R(1) + 24);
    LFS(0, R(1) + 28);
    STFS(R(31) + 8, 2);
    STFS(R(31) + 12, 1);
    STFS(R(31) + 16, 0);
    { uint32_t ea_ = DSCSTAGE_C_MCOLLECTIONCOIN; R(0) = gm_u32(ea_); R(5) = ea_; }
    gm_set_u32(R(31) + 32, R(0));
    R(0) = gm_u32(D_80370004);
    gm_set_u32(R(31) + 36, R(0));
    R(0) = gm_u32(D_80370008);
    gm_set_u32(R(31) + 40, R(0));
}

/* 0x8008F000 (NSMBW-Decomp: dCyuukan_c::isCyuukanStart, by its order): a leaf (its arguments' fields only) */
static void dcyuukan_isCyuukanStart(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), -1) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPU(R(5), 0xFFu) != 0) {
        if (CMPU(R(6), 0xFFu) != 0) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(3) + R(0);
            R(0) = gm_u32(R(4) + 44);
            if (CMPS(R(0), 4) != 0) {
                R(0) = gm_u8(R(3) + 25);
                if (CMPU(R(6), R(0)) == 0) {
                    R(0) = gm_u8(R(3) + 24);
                    if (CMPU(R(5), R(0)) == 0) {
                        R(3) = 1;
                        return;
                    }
                }
            }
            R(3) = 0;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8008F070 (NSMBW-Decomp: dCyuukan_c::getPlrNo, by its order): calls daPyMng_c::getPlayerIndex */
static void dcyuukan_getPlrNo(GM_CTX) {
    I2_FN(0x8008F070u);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), -1) != 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 44);
        if (CMPS(R(3), 4) != 0) {
            BL(0x8008F0B0u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
            R(3) = (int8_t)R(3);
        } else {
            R(3) = -1;
        }
    } else {
        R(3) = -1;
    }
}

/* 0x8008F0D0: calls __dl__FPv */
static void cyuukan_8f0d0(GM_CTX) {
    I2_FN(0x8008F0D0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8008F0F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== 8008F110-8008F460: dvd */
/* dDvd / dDvd::loader_c / dDvdLoader_c */

/* 0x8008F2B0 dDvd::loader_c::remove: calls fn_8008F3F0 */
static void loader_remove(GM_CTX) {
    I2_FN(0x8008F2B0u);
    NV_R(31, R(3));
    BL(0x8008F2C8u, hle_fn_8008F3F0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        R(0) = -1;
        gm_set_u32(R(31) + 16, R(4));
        R(3) = 1;
        gm_set_u32(R(31) + 12, R(4));
        gm_set_u32(R(31) + 4, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x8008F310 dDvdLoader_c::unload: calls fn_8008F3F0, virtual calls */
static void ddvdloader_unload(GM_CTX) {
    I2_FN(0x8008F310u);
    NV_R(31, R(3));
    BL(0x8008F328u, hle_fn_8008F3F0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8008F34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0;
        R(0) = -1;
        gm_set_u32(R(31) + 16, R(4));
        R(3) = 1;
        gm_set_u32(R(31) + 12, R(4));
        gm_set_u32(R(31) + 4, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x8008F380: calls virtual calls */
static void dvd_8f380(GM_CTX) {
    I2_FN(0x8008F380u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 16);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(0);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8008F3C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0;
            R(0) = -1;
            gm_set_u32(R(31) + 16, R(3));
            gm_set_u32(R(31) + 4, R(0));
        }
    }
}

/* 0x8008F3F0: calls dDvd::loader_c::request, virtual calls */
static void dvd_8f3f0(GM_CTX) {
    I2_FN(0x8008F3F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        BL(0x8008F420u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31));
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x8008F444u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* ================================================================== 8008F460-8008F920: dylink */
/* d_dylink.cpp (dDyl / dDynamicModuleControl: the REL modules' link / unlink) */

/* 0x8008F460 (NSMBW-Decomp: dDyl::cCc_Init, by its order): calls fn_8016E630, fn_8016E4F0, __nwa__FUl, memset, virtual calls, strcmp, __nw__FUl, fn_80160080 */
static void ddyl_cCc_Init(GM_CTX) {
    I2_FN(0x8008F460u);
    R(11) = R(1) + 32;
    R(0) = (int32_t)R(5) * 72;
    NV_R(27, R(4));
    R(4) = R(6);
    R(7) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    NV_R(28, R(3));
    R(6) = GM_HA(D_80310E50);
    NV_R(26, R(5));
    R(3) = R(7) + R(0);
    R(5) = D_80310E50;
    R(6) = 32;
    R(7) = 0;
    BL(0x8008F4A4u, hle_fn_8016E630);
    gm_set_u32(D_80429EC0, R(3));
    BL(0x8008F4ACu, hle_fn_8016E4F0);
    gm_set_u32(D_80429EBC, R(28));
    NV_R(30, R(3));
    R(3) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    BL(0x8008F4BCu, __nwa__FUl_802B9250);
    R(0) = gm_u32(D_80429EBC);
    R(4) = 0;
    gm_set_u32(D_80429EB8, R(3));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    BL(0x8008F4D0u, memset_800046B4);
    gm_set_u32(D_80429EB0, R(27));
    NV_R(29, 0);
    NV_R(31, 0);
    gm_set_u32(D_80429EB4, R(26));
    for (;;) {
        R(0) = gm_u32(D_80429EB4);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(D_80429EB0);
        NV_R(27, R(0) + R(31));
        R(0) = gm_u32(R(27) + 4);
        if (CMPS(R(0), 0) != 0) {
            NV_R(26, 0);
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u32(D_80429EBC);
                if (CMPS(R(26), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = gm_u32(D_80429EB8);
                R(3) = gm_u32(R(3) + R(28));
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(3) + 12);
                    R(12) = gm_u32(R(12) + 12);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8008F524u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                    R(3) = gm_u32(R(27) + 4);
                    BL(0x8008F530u, hle_strcmp);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u16(R(27));
                        R(3) = rotl32(R(26), 2) & 0xFFFFFFFCu;
                        R(4) = gm_u32(D_80429EB8);
                        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(3) = gm_u32(R(4) + R(3));
                        gm_set_u32(R(4) + R(0), R(3));
                        break;
                    }
                }
                NV_R(28, R(28) + 4);
                NV_R(26, R(26) + 1);
            }
            R(0) = gm_u16(R(27));
            R(3) = gm_u32(D_80429EB8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(3) + R(0));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 72;
                BL(0x8008F588u, __nw__FUl_802B9210);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = gm_u32(R(27) + 4);
                    R(5) = 0;
                    BL(0x8008F59Cu, fn_80160080);
                }
                R(0) = gm_u16(R(27));
                R(4) = gm_u32(D_80429EB8);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(4) + R(0), R(3));
            }
        }
        NV_R(31, R(31) + 8);
        NV_R(29, R(29) + 1);
    }
    R(3) = gm_u32(D_80429EC0);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x8008F5D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8008F5DCu, hle_fn_8016E4F0);
    R(11) = R(1) + 32;
    R(3) = 1;
}

/* 0x8008F600 (NSMBW-Decomp: dDyl::Unlink, by its order): a leaf (its arguments' fields only) */
static void ddyl_Unlink(GM_CTX) {
    R(3) = 0;
}

/* 0x8008F610 (NSMBW-Decomp: dDyl::LinkASync, by its order): a leaf (its arguments' fields only) */
static void ddyl_LinkASync(GM_CTX) {
    R(3) = 1;
}

/* 0x8008F620 (NSMBW-Decomp: DynamicModuleCallback::InitCallback, by its order): a leaf (its arguments' fields only) */
static void dynamicmodulecallback_InitCallback(GM_CTX) {
    R(3) = gm_u32(D_80429EC4);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8008F640 (NSMBW-Decomp: dDyl::InitAsync, by its order): calls fn_80160190, virtual calls, OSSetStringTable, fn_8015FF40; uses mHeap::dylinkHeap, "/rels", "/WIIMJ2DNP.str" */
static void ddyl_InitAsync(GM_CTX) {
    I2_FN(0x8008F640u);
    R(3) = gm_u32(MHEAP_DYLINKHEAP);
    BL(0x8008F65Cu, fn_80160190);
    R(0) = STR_80427A08;
    gm_set_u32(D_80429418, R(0));
    R(3) = gm_u32(D_8042A37C);
    R(4) = STR_80310E84;
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8008F680u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_8042A37C);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8008F69Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) + 31;
            R(3) = gm_u32(D_8042A384);
            NV_R(31, R(0) & 0xFFFFFFE0u);
            R(5) = 32;
            R(12) = gm_u32(R(3));
            R(4) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8008F6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(3));
            R(3) = gm_u32(D_8042A37C);
            R(4) = R(30);
            R(5) = R(31);
            R(12) = gm_u32(R(3));
            R(6) = 0;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8008F6ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30);
            BL(0x8008F6F4u, OSSetStringTable_801B1950);
        }
        R(3) = gm_u32(D_8042A37C);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8008F708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = D_80355FB8;
    BL(0x8008F714u, fn_8015FF40);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    R(0) = R(0) | 0x0u;
    for (;;) {
        if (CMPS(R(0), 0) == 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u32(D_80429EC4, R(0));
    R(3) = 1;
}

/* 0x8008F750 (NSMBW-Decomp: dDyl::InitAsyncIsDone, by its order): a leaf (its arguments' fields only) */
static void ddyl_InitAsyncIsDone(GM_CTX) {
    R(3) = gm_u32(R(3) + 112);
}

/* 0x8008F760 (NSMBW-Decomp: dDynamicModuleControl::~dDynamicModuleControl, by its order): calls dDyl::cCc_Init, mDvd_callback_c::create; uses mHeap::dylinkHeap */
static void ddynamicmodulecontrol_dt(GM_CTX) {
    I2_FN(0x8008F760u);
    R(3) = 750;
    R(4) = D_8042C048;
    R(5) = 1;
    R(6) = gm_u32(MHEAP_DYLINKHEAP);
    BL(0x8008F780u, hle_fn_8008F460);
    R(3) = GM_HA(FN_8008F640);
    R(4) = gm_u32(MHEAP_DYLINKHEAP);
    R(3) = FN_8008F640;
    BL(0x8008F790u, create__15mDvd_callback_cFPFPv_PvPv_8016B8D0);
    gm_set_u32(D_80429EC8, R(3));
}

/* 0x8008F7B0 (NSMBW-Decomp: dDynamicModuleControl::dDynamicModuleControl, by its order): calls mDvd_command_c::destroy */
static void ddynamicmodulecontrol_ct(GM_CTX) {
    I2_FN(0x8008F7B0u);
    R(3) = gm_u32(D_80429EC8);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            BL(0x8008F7E0u, destroy__14mDvd_command_cFv_8016B7E0);
            R(0) = 0;
            gm_set_u32(D_80429EC8, R(0));
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8008F810 (NSMBW-Decomp: dDynamicModuleControl::do_link, by its order): calls fn_80160110, __dl__FPv */
static void ddynamicmodulecontrol_do_link(GM_CTX) {
    I2_FN(0x8008F810u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x8008F83Cu, fn_80160110);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8008F84Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8008F870: calls fn_80160080 */
static void dylink_8f870(GM_CTX) {
    I2_FN(0x8008F870u);
    NV_R(31, R(3));
    BL(0x8008F888u, fn_80160080);
    R(4) = GM_HA(D_80310E98);
    R(3) = R(31);
    R(4) = D_80310E98;
    gm_set_u32(R(31) + 12, R(4));
}

/* 0x8008F8B0: calls fn_801605B0 */
static void dylink_8f8b0(GM_CTX) {
    fn_801605B0(ctx, base);                  /* (a tail call: b) */
}

/* 0x8008F8C0: calls fn_80160080, __register_global_object; uses "d_profile" */
static void dylink_8f8c0(GM_CTX) {
    I2_FN(0x8008F8C0u);
    R(4) = GM_HA(STR_80310EC8);
    R(5) = 0;
    R(4) = STR_80310EC8;
    NV_R(31, GM_HA(D_80355FB8));
    R(3) = D_80355FB8;
    BL(0x8008F8E8u, fn_80160080);
    R(4) = GM_HA(FN_80160110);
    R(5) = GM_HA(D_80355FA8);
    R(3) = D_80355FB8;
    R(4) = FN_80160110;
    R(5) = D_80355FA8;
    BL(0x8008F900u, __register_global_object_802DC780);
}

/* ================================================================== the hle entries */
#define A(i) GM_ARG(i)
static void ac_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=actorcore) */
GM_HLE_INT (fn_800613B0, A(0), 4) { light_613b0(GM_PASS); }
GM_HLE_INT (fn_800613C0, A(0), 4) { light_613c0(GM_PASS); }
GM_HLE_INT (fn_80061420, A(0), 4) { light_61420(GM_PASS); }
GM_HLE_INT (fn_80061480, A(0), 4) { light_61480(GM_PASS); }
GM_HLE_INT (fn_800614E0, A(0), 4) { light_614e0(GM_PASS); }
GM_HLE_INT (fn_80061540, A(0), 4) { light_61540(GM_PASS); }
GM_HLE_INT (fn_80061590, A(0), 1008) { light_61590(GM_PASS); }
GM_HLE_INT (fn_800616A0, A(0), 1000) { light_616a0(GM_PASS); }
GM_HLE_INT (fn_80061820, A(0), 1008) { light_61820(GM_PASS); }
GM_HLE_INT (fn_800618B0, A(0), 4) { light_618b0(GM_PASS); }
GM_HLE_INT (fn_800618F0, A(0), 4) { light_618f0(GM_PASS); }
GM_HLE_INT (fn_80061950, A(0), 4) { light_61950(GM_PASS); }
GM_HLE_INT (fn_800619C0, A(0), 1008) { light_619c0(GM_PASS); }
GM_HLE_INT (fn_80061A60, A(0), 4) { light_61a60(GM_PASS); }
GM_HLE_INT (fn_80061A70, A(0), 4) { light_61a70(GM_PASS); }
GM_HLE_INT (fn_80061A80, A(0), 4) { light_61a80(GM_PASS); }
GM_HLE_INT (fn_80061AD0, A(0), 4) { light_61ad0(GM_PASS); }
GM_HLE_INT (fn_80061AE0, A(0), 4) { light_61ae0(GM_PASS); }
GM_HLE_INT (fn_80061AF0, A(0), 4) { light_61af0(GM_PASS); }
GM_HLE_INT (fn_80061B00, A(0), 4) { light_61b00(GM_PASS); }
GM_HLE_INT (fn_80061B60, A(0), 4) { light_61b60(GM_PASS); }
GM_HLE_INT (fn_800620F0, A(0), 1252) { rotobj_620f0(GM_PASS); }
GM_HLE_INT (fn_800621B0, A(0), 4) { rotobj_621b0(GM_PASS); }
GM_HLE_INT (fn_800621C0, A(0), 4) { rotobj_621c0(GM_PASS); }
GM_HLE_INT (fn_80062260, A(0), 4) { rotobj_62260(GM_PASS); }
GM_HLE_INT (fn_800622A0, A(0), 4) { rotobj_622a0(GM_PASS); }
GM_HLE_INT (fn_80062300, A(0), 4) { rotobj_62300(GM_PASS); }
GM_HLE_INT (fn_80062310, A(0), 4) { rotobj_62310(GM_PASS); }
GM_HLE_INT (fn_80062320, A(0), 4) { rotobj_62320(GM_PASS); }
GM_HLE_INT (fn_80062380, A(0), 4) { rotobj_62380(GM_PASS); }
GM_HLE_INT (fn_800623E0, A(0), 4) { rotobj_623e0(GM_PASS); }
GM_HLE_INT (fn_80062420, A(0), 992) { rotobj_62420(GM_PASS); }
GM_HLE_INT (fn_80062450, A(0), 268) { rotobj_62450(GM_PASS); }
GM_HLE_INT (fn_80062520, A(0), 4) { rotobj_62520(GM_PASS); }
GM_HLE_INT (fn_800625A0, A(0), 4) { rotobj_625a0(GM_PASS); }
GM_HLE_INT (fn_80062600, A(0), 1004) { rotobj_62600(GM_PASS); }
GM_HLE_INT (fn_80062610, A(0), 1008) { rotobj_62610(GM_PASS); }
GM_HLE_INT (fn_800626A0, A(0), 4) { rotobj_626a0(GM_PASS); }
GM_HLE_INT (fn_80062750, A(0), 4) { rotobj_62750(GM_PASS); }
GM_HLE_INT (fn_800627A0, A(0), 4) { rotobj_627a0(GM_PASS); }
GM_HLE_INT (fn_80062800, A(0), 4) { rotobj_62800(GM_PASS); }
GM_HLE_INT (fn_80062810, A(0), 4) { rotobj_62810(GM_PASS); }
GM_HLE_INT (fn_80062820, A(0), 4) { rotobj_62820(GM_PASS); }
GM_HLE_INT (fn_80062830, A(0), 4) { rotobj_62830(GM_PASS); }
GM_HLE_INT (fn_80062840, A(0), 4) { rotobj_62840(GM_PASS); }
GM_HLE_INT (fn_80062850, A(0), 4) { rotobj_62850(GM_PASS); }
GM_HLE_INT (fn_80062910, A(0), 4) { rotobj_62910(GM_PASS); }
GM_HLE_INT (fn_80062920, A(0), 4) { rotobj_62920(GM_PASS); }
GM_HLE_INT (fn_80062980, A(0), 4) { rotobj_62980(GM_PASS); }
GM_HLE_INT (fn_80062F00, A(0), 1628) { spinchild_62f00(GM_PASS); }
GM_HLE_INT (fn_80063070, A(0), 4) { spinchild_63070(GM_PASS); }
GM_HLE_INT (fn_80063080, A(0), 4) { spinchild_63080(GM_PASS); }
GM_HLE_INT (fn_80063090, A(0), 1616) { spinchild_63090(GM_PASS); }
GM_HLE_INT (fn_800630B0, A(0), 952) { spinchild_630b0(GM_PASS); }
GM_HLE_INT (fn_80063200, A(0), 4) { spinchild_63200(GM_PASS); }
GM_HLE_INT (fn_80063270, A(0), 4) { spinchild_63270(GM_PASS); }
GM_HLE_INT (fn_80063620, A(0), 4) { spinchild_63620(GM_PASS); }
GM_HLE_INT (fn_80063630, A(0), 4) { spinchild_63630(GM_PASS); }
GM_HLE_INT (fn_800636E0, A(0), 4) { spinchild_636e0(GM_PASS); }
GM_HLE_INT (fn_80063730, A(0), 4) { spinchild_63730(GM_PASS); }
GM_HLE_INT (fn_80063740, A(0), 4) { spinchild_63740(GM_PASS); }
GM_HLE_INT (fn_80063750, A(0), 4) { spinchild_63750(GM_PASS); }
GM_HLE_INT (fn_80063760, A(0), 4) { spinchild_63760(GM_PASS); }
GM_HLE_INT (fn_80063770, A(0), 4) { spinchild_63770(GM_PASS); }
GM_HLE_INT (fn_80063820, A(0), 4) { spinchild_63820(GM_PASS); }
GM_HLE_INT (fn_80063880, A(0), 984) { spinchild_63880(GM_PASS); }
GM_HLE_INT (fn_80063890, A(0), 184) { spinchild_63890(GM_PASS); }
GM_HLE_INT (fn_80063900, A(0), 4) { spinchild_63900(GM_PASS); }
GM_HLE_INT (fn_80063960, A(0), 4) { spinchild_63960(GM_PASS); }
GM_HLE_INT (fn_800639E0, A(0), 1000) { spinchild_639e0(GM_PASS); }
GM_HLE_INT (fn_80063AC0, A(0), 4) { spinchild_63ac0(GM_PASS); }
GM_HLE_INT (fn_80063B60, A(0), 4) { spinchild_63b60(GM_PASS); }
GM_HLE_INT (fn_80063BB0, A(0), 4) { spinchild_63bb0(GM_PASS); }
GM_HLE_INT (fn_80063BC0, A(0), 4) { spinchild_63bc0(GM_PASS); }
GM_HLE_INT (fn_80063BD0, A(0), 4) { spinchild_63bd0(GM_PASS); }
GM_HLE_INT (fn_80063BE0, A(0), 4) { spinchild_63be0(GM_PASS); }
GM_HLE_INT (fn_80063BF0, A(0), 4) { spinchild_63bf0(GM_PASS); }
GM_HLE_INT (fn_80063C00, A(0), 4) { spinchild_63c00(GM_PASS); }
GM_HLE_INT (fn_80063C10, A(0), 4) { spinchild_63c10(GM_PASS); }
GM_HLE_INT (fn_80063C20, A(0), 4) { spinchild_63c20(GM_PASS); }
GM_HLE_INT (fn_80063C30, A(0), 4) { spinchild_63c30(GM_PASS); }
GM_HLE_INT (fn_80063C40, A(0), 4) { spinchild_63c40(GM_PASS); }
GM_HLE_INT (fn_80063F80, A(0), 1504) { unit63e_63f80(GM_PASS); }
GM_HLE_INT (fn_80064030, A(0), 1508) { unit63e_64030(GM_PASS); }
GM_HLE_INT (afterDraw__13dStageActor_cFi, A(0), 4) { dstageactor_afterDraw(GM_PASS); }
GM_HLE_INT (fn_80064880, A(0), 12) { dactor_searchNearPlayerLoop(GM_PASS); }
GM_HLE_INT (fn_80064A50, A(0), 4) { dactor_getTrgToSrcDirLoop(GM_PASS); }
GM_HLE_INT (fn_80064B00, A(0), 4) { dactor_setChangePosAngleFunc(GM_PASS); }
GM_HLE_INT (fn_80064BC0, A(0), 4) { dactor_setSoftLight_Player(GM_PASS); }
GM_HLE_INT (fn_80064C00, A(0), 4) { dactor_setSoftLight_Boss(GM_PASS); }
GM_HLE_INT (fn_800651C0, A(0), 304) { stage_651c0(GM_PASS); }
GM_HLE_INT (fn_80065480, A(0), 304) { stage_65480(GM_PASS); }
GM_HLE_INT (fn_80065520, A(0), 4) { stage_65520(GM_PASS); }
GM_HLE_INT (kill__13dStageActor_cFv, A(0), 4) { dstageactor_kill(GM_PASS); }
GM_HLE_INT (killedByLevelClear__13dStageActor_cFv, A(0), 4) { dactor_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_INT (fn_800656C0, A(0), 920) { dactor_killActor(GM_PASS); }
GM_HLE_INT (itemPickedUp__13dStageActor_cFv, A(0), 4) { dstageactor_itemPickedUp(GM_PASS); }
GM_HLE_INT (disableEatIn__13dStageActor_cFv, A(0), 4) { dstageactor_disableEatIn(GM_PASS); }
GM_HLE_INT (_vf88__13dStageActor_cFv, A(0), 4) { dstageactor__vf88(GM_PASS); }
GM_HLE_INT (_vf8C__13dStageActor_cFPv, A(0), 4) { dstageactor__vf8C(GM_PASS); }
GM_HLE_INT (_vf90__13dStageActor_cFP13dStageActor_c, A(0), 4) { dactor_setEatGlupDown(GM_PASS); }
GM_HLE_INT (_vfA4__13dStageActor_cFPv, A(0), 184) { dactor_calcSpitOutPos(GM_PASS); }
GM_HLE_INT (_vfA8__13dStageActor_cFPv, A(0), 4) { dactor_calcEatScaleRate(GM_PASS); }
GM_HLE_INT (_vfAC__13dStageActor_cFPv, A(0), 236) { dactor_calcEatInScale(GM_PASS); }
GM_HLE_INT (_vf94__13dStageActor_cFPv, A(0), 184) { dactor_eatMove(GM_PASS); }
GM_HLE_INT (_vfB4__13dStageActor_cFv, A(0), 4) { dstageactor__vfB4(GM_PASS); }
GM_HLE_INT (_vfBC__13dStageActor_cFv, A(0), 4) { dstageactor__vfBC(GM_PASS); }
GM_HLE_INT (_vfC0__13dStageActor_cFv, A(0), 4) { dstageactor__vfC0(GM_PASS); }
GM_HLE_INT (_vfC4__13dStageActor_cFv, A(0), 4) { dstageactor__vfC4(GM_PASS); }
GM_HLE_INT (_vfCC__13dStageActor_cFP7Point2df, A(0), 4) { dactor_yoganSplashEffect(GM_PASS); }
GM_HLE_INT (_vfD0__13dStageActor_cFP7Point2df, A(0), 4) { dactor_poisonSplashEffect(GM_PASS); }
GM_HLE_INT (fn_800660A0, A(0), 12) { stage_660a0(GM_PASS); }
GM_HLE_INT (fn_800660C0, A(0), 4) { grpid_660c0(GM_PASS); }
GM_HLE_INT (fn_80066120, A(0), 44) { grpid_66120(GM_PASS); }
GM_HLE_INT (process__18dActorGroupIdMng_cFP13sMapActorDataiUci, A(0), 4) { dactorgroupidmng_process(GM_PASS); }
GM_HLE_INT (fn_80066220, A(0), 648) { grpid_66220(GM_PASS); }
GM_HLE_INT (fn_80066330, A(0), 4) { grpid_66330(GM_PASS); }
GM_HLE_INT (fn_80066360, A(0), 12) { grpid_66360(GM_PASS); }
GM_HLE_INT (fn_80066380, A(0), 4) { actmng_66380(GM_PASS); }
GM_HLE_INT (fn_800663D0, A(0), 4) { actmng_663d0(GM_PASS); }
GM_HLE_INT (fn_800663E0, A(0), 4) { actmng_663e0(GM_PASS); }
GM_HLE_INT (fn_80066420, A(0), 4) { actmng_66420(GM_PASS); }
GM_HLE_INT (fn_80066490, A(0), 76) { actmng_66490(GM_PASS); }
GM_HLE_INT (fn_800664F0, A(0), 4) { actmng_664f0(GM_PASS); }
GM_HLE_INT (fn_80066540, A(0), 4) { actmng_66540(GM_PASS); }
GM_HLE_INT (fn_80066570, A(0), 4) { actmng_66570(GM_PASS); }
GM_HLE_INT (fn_800665A0, A(0), 4) { actmng_665a0(GM_PASS); }
GM_HLE_INT (fn_800665D0, A(0), 20) { actmng_665d0(GM_PASS); }
GM_HLE_INT (createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc, A(0), 188) { dactormng_createUpCoin(GM_PASS); }
GM_HLE_INT (fn_80066740, A(0), 4) { actmng_66740(GM_PASS); }
GM_HLE_INT (fn_800667B0, A(0), 4) { actmng_667b0(GM_PASS); }
GM_HLE_INT (fn_80066820, A(0), 24) { actmng_66820(GM_PASS); }
GM_HLE_INT (fn_80066860, A(0), 92) { actmng_66860(GM_PASS); }
GM_HLE_INT (fn_80066890, A(0), 0x248) { actmng_66890(GM_PASS); }
GM_HLE_INT (fn_800668F0, A(0), 4) { actmng_668f0(GM_PASS); }
GM_HLE_INT (fn_800669B0, A(0), 4) { actmng_669b0(GM_PASS); }
GM_HLE_INT (allEnemyDeath__11dActorMng_cFi, A(0), 4) { dactormng_allEnemyDeath(GM_PASS); }
GM_HLE_INT (fn_80066C60, A(0), 72) { actmng_66c60(GM_PASS); }
GM_HLE_INT (fn_80066EA0, A(0), 4) { actmng_66ea0(GM_PASS); }
GM_HLE_INT (fn_80066EC0, A(0), 4) { actmng_66ec0(GM_PASS); }
GM_HLE_INT (fn_80066F70, A(0), 4) { actmng_66f70(GM_PASS); }
GM_HLE_INT (fn_80066FB0, A(0), 4) { astate_66fb0(GM_PASS); }
GM_HLE_INT (__ct__13dActorState_cFv, A(0), 944) { dactorstate__ct(GM_PASS); }
GM_HLE_INT (fn_80067060, A(0), 4) { astate_67060(GM_PASS); }
GM_HLE_INT (fn_800670A0, A(0), 4) { astate_670a0(GM_PASS); }
GM_HLE_INT (fn_800670E0, A(0), 4) { astate_670e0(GM_PASS); }
GM_HLE_INT (fn_80067140, A(0), 4) { astate_67140(GM_PASS); }
GM_HLE_INT (__dt__13dActorState_cFv, A(0), 4) { dactorstate__dt(GM_PASS); }
GM_HLE_INT (beginState_Gegneric__13dActorState_cFv, A(0), 4) { dactorstate_beginState_Gegneric(GM_PASS); }
GM_HLE_INT (endState_Gegneric__13dActorState_cFv, A(0), 4) { dactorstate_endState_Gegneric(GM_PASS); }
GM_HLE_INT (executeState_Gegneric__13dActorState_cFv, A(0), 4) { dactorstate_executeState_Gegneric(GM_PASS); }
GM_HLE_INT (fn_80067260, A(0), 4) { astate_67260(GM_PASS); }
GM_HLE_INT (fn_80067270, A(0), 4) { astate_67270(GM_PASS); }
GM_HLE_INT (fn_80067320, A(0), 4) { astate_67320(GM_PASS); }
GM_HLE_INT (fn_800673B0, A(0), 4) { astate_673b0(GM_PASS); }
GM_HLE_INT (fn_80067440, A(0), 4) { astate_67440(GM_PASS); }
GM_HLE_INT (fn_800674B0, A(0), 4) { astate_674b0(GM_PASS); }
GM_HLE_INT (fn_80067510, A(0), 4) { astate_67510(GM_PASS); }
GM_HLE_INT (fn_80067550, A(0), 4) { astate_67550(GM_PASS); }
GM_HLE_INT (_vfD8__18dActorMultiState_cFv, A(0), 4) { dactormultistate__vfD8(GM_PASS); }
GM_HLE_INT (_vfE0__18dActorMultiState_cFv, A(0), 4) { dactormultistate__vfE0(GM_PASS); }
GM_HLE_INT (_vfDC__18dActorMultiState_cFv, A(0), 4) { dactormultistate__vfDC(GM_PASS); }
GM_HLE_INT (fn_800675C0, A(0), 4) { astate_675c0(GM_PASS); }
GM_HLE_INT (fn_800675D0, A(0), 4) { astate_675d0(GM_PASS); }
GM_HLE_INT (fn_800675F0, A(0), 4) { astate_675f0(GM_PASS); }
GM_HLE_INT (fn_80067600, A(0), 4) { astate_67600(GM_PASS); }
GM_HLE_INT (fn_80067610, A(0), 4) { astate_67610(GM_PASS); }
GM_HLE_INT (fn_80067620, A(0), 20) { astate_67620(GM_PASS); }
GM_HLE_INT (fn_80067680, A(0), 4) { astate_67680(GM_PASS); }
GM_HLE_INT (fn_80067690, A(0), 4) { astate_67690(GM_PASS); }
GM_HLE_INT (fn_800676B0, A(0), 4) { astate_676b0(GM_PASS); }
GM_HLE_INT (fn_800676D0, A(0), 4) { astate_676d0(GM_PASS); }
GM_HLE_INT (fn_800676F0, A(0), 4) { astate_676f0(GM_PASS); }
GM_HLE_INT (fn_80067700, A(0), 4) { astate_67700(GM_PASS); }
GM_HLE_INT (fn_80067830, A(0), 4) { astate_67830(GM_PASS); }
GM_HLE_INT (fn_80068140, A(0), 3040) { dactorcreatemng_setMapActorCreate_next(GM_PASS); }
GM_HLE_INT (fn_80068230, A(0), 4) { dactorcreatemng_MapActorInital_next(GM_PASS); }
GM_HLE_INT (fn_800682F0, A(0), 4) { dactorcreatemng_processGroupId(GM_PASS); }
GM_HLE_INT (fn_80068310, A(0), 4) { dactorcreatemng_GroupIdCheck(GM_PASS); }
GM_HLE_INT (__ct__16dHeapAllocator_cFv, A(0), 24) { dheapallocator__ct(GM_PASS); }
GM_HLE_INT (__dt__16dHeapAllocator_cFv, A(0), 4) { dheapallocator__dt(GM_PASS); }
GM_HLE_INT (createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, A(0), 4) { dheapallocator_createFrmHeap(GM_PASS); }
GM_HLE_INT (adjustFrmHeap__16dHeapAllocator_cFv, A(0), 4) { dheapallocator_adjustFrmHeap(GM_PASS); }
GM_HLE_INT (fn_800690F0, A(0), 4) { heapa_690f0(GM_PASS); }
GM_HLE_INT (fn_80069110, A(0), 4) { heapa_69110(GM_PASS); }
GM_HLE_INT (fn_80069150, A(0), 92) { heapa_69150(GM_PASS); }
GM_HLE_INT (fn_800691B0, A(0), 92) { heapa_691b0(GM_PASS); }
GM_HLE_INT (entry__12dAttention_cF9fBaseID_e, A(0), 12) { dattention_entry(GM_PASS); }
GM_HLE_INT (search__12dAttention_cF7mVec3_c, A(0), 4) { dattention_search(GM_PASS); }
GM_HLE_INT (searchPlayer__12dAttention_cFPC8dActor_c7mVec3_c, A(0), 4) { dattention_searchPlayer(GM_PASS); }
GM_HLE_INT (fn_80069500, A(0), 4) { attn_69500(GM_PASS); }
GM_HLE_INT (fn_80069510, A(0), 4) { attn_69510(GM_PASS); }
GM_HLE_INT (fn_80069520, A(0), 4) { attn_69520(GM_PASS); }
GM_HLE_INT (getRemotePlayer__6dAudioFi, A(0), 4) { daudio_getRemotePlayer(GM_PASS); }
GM_HLE_INT (fn_80069580, A(0), 4) { audio_69580(GM_PASS); }
GM_HLE_INT (fn_80069590, A(0), 4) { audio_69590(GM_PASS); }
GM_HLE_INT (fn_800695A0, A(0), 4) { audio_695a0(GM_PASS); }
GM_HLE_INT (fn_800695B0, A(0), 4) { audio_695b0(GM_PASS); }
GM_HLE_INT (fn_800695C0, A(0), 4) { audio_695c0(GM_PASS); }
GM_HLE_INT (fn_800695D0, A(0), 4) { audio_695d0(GM_PASS); }
GM_HLE_INT (fn_800695E0, A(0), 4) { audio_695e0(GM_PASS); }
GM_HLE_INT (fn_800695F0, A(0), 4) { audio_695f0(GM_PASS); }
GM_HLE_INT (fn_80069600, A(0), 4) { audio_69600(GM_PASS); }
GM_HLE_INT (fn_80069610, A(0), 4) { audio_69610(GM_PASS); }
GM_HLE_INT (init__6dAudioFPQ23EGG4Heap, A(0), 500) { daudio_init(GM_PASS); }
GM_HLE_INT (createSndObjctCmn__6dAudioFv, A(0), 96) { daudio_createSndObjctCmn(GM_PASS); }
GM_HLE_INT (fn_800699D0, A(0), 24) { audio_699d0(GM_PASS); }
GM_HLE_INT (fn_80069A00, A(0), 4) { audio_69a00(GM_PASS); }
GM_HLE_INT (fn_80069A60, A(0), 4) { audio_69a60(GM_PASS); }
GM_HLE_INT (fn_80069AE0, A(0), 4) { audio_69ae0(GM_PASS); }
GM_HLE_INT (fn_80069B60, A(0), 4) { audio_69b60(GM_PASS); }
GM_HLE_INT (fn_80069B70, A(0), 4) { audio_69b70(GM_PASS); }
GM_HLE_INT (fn_80069BD0, A(0), 4) { audio_69bd0(GM_PASS); }
GM_HLE_INT (deleteSndObjctCmn__6dAudioFv, A(0), 4) { daudio_deleteSndObjctCmn(GM_PASS); }
GM_HLE_INT (fn_80069CF0, A(0), 4) { audio_69cf0(GM_PASS); }
GM_HLE_INT (fn_80069D70, A(0), 4) { audio_69d70(GM_PASS); }
GM_HLE_INT (fn_80069DD0, A(0), 4) { audio_69dd0(GM_PASS); }
GM_HLE_INT (fn_80069E50, A(0), 96) { audio_69e50(GM_PASS); }
GM_HLE_INT (fn_80069F20, A(0), 4) { audio_69f20(GM_PASS); }
GM_HLE_INT (fn_80069F30, A(0), 4) { audio_69f30(GM_PASS); }
GM_HLE_INT (fn_80069F90, A(0), 4) { audio_69f90(GM_PASS); }
GM_HLE_INT (fn_8006A010, A(0), 4) { audio_6a010(GM_PASS); }
GM_HLE_INT (fn_8006A090, A(0), 4) { audio_6a090(GM_PASS); }
GM_HLE_INT (fn_8006A110, A(0), 4) { audio_6a110(GM_PASS); }
GM_HLE_INT (updateBgmInfo__6dAudioFv, A(0), 4) { daudio_updateBgmInfo(GM_PASS); }
GM_HLE_INT (fn_8006A1C0, A(0), 4) { audio_6a1c0(GM_PASS); }
GM_HLE_INT (fn_8006A1D0, A(0), 4) { audio_6a1d0(GM_PASS); }
GM_HLE_INT (fn_8006A1F0, A(0), 4) { audio_6a1f0(GM_PASS); }
GM_HLE_INT (isBgmAccentSign__6dAudioFUc, A(0), 4) { daudio_isBgmAccentSign(GM_PASS); }
GM_HLE_INT (fn_8006A220, A(0), 4) { audio_6a220(GM_PASS); }
GM_HLE_INT (__CARDGetFontEncode, A(0), 4) { audio___CARDGetFontEncode(GM_PASS); }
GM_HLE_INT (fn_8006A250, A(0), 4) { audio_6a250(GM_PASS); }
GM_HLE_INT (fn_8006A270, A(0), 4) { audio_6a270(GM_PASS); }
GM_HLE_INT (boot__6dAudioFv, A(0), 4) { daudio_boot(GM_PASS); }
GM_HLE_INT (requestStartScene__6dAudioFUs, A(0), 4) { daudio_requestStartScene(GM_PASS); }
GM_HLE_INT (execute__6dAudioFv, A(0), 4) { daudio_execute(GM_PASS); }
GM_HLE_INT (cvtSndObjctPos__6dAudioFRC7mVec2_c, A(0), 12) { daudio_cvtSndObjctPos(GM_PASS); }
GM_HLE_INT (cvtSndObjctPos__6dAudioFRC7mVec3_c, A(0), 12) { daudio_cvtSndObjctPos_6a4b0(GM_PASS); }
GM_HLE_INT (fn_8006A570, A(0), 12) { audio_6a570(GM_PASS); }
GM_HLE_INT (fn_8006A5E0, A(0), 4) { audio_6a5e0(GM_PASS); }
GM_HLE_INT (setNextScene__6dAudioFUsUl, A(0), 4) { daudio_setNextScene(GM_PASS); }
GM_HLE_INT (FUN_8006a6a0__6dAudioFb, A(0), 4) { daudio_FUN_8006a6a0(GM_PASS); }
GM_HLE_INT (fn_8006A6E0, A(0), 4) { audio_6a6e0(GM_PASS); }
GM_HLE_INT (loadSceneSnd__6dAudioFv, A(0), 4) { daudio_loadSceneSnd(GM_PASS); }
GM_HLE_INT (fn_8006A730, A(0), 4) { audio_6a730(GM_PASS); }
GM_HLE_INT (fn_8006A750, A(0), 4) { audio_6a750(GM_PASS); }
GM_HLE_INT (isLoadedSceneSnd__6dAudioFv, A(0), 4) { daudio_isLoadedSceneSnd(GM_PASS); }
GM_HLE_INT (pauseMove__6dAudioFi, A(0), 4) { daudio_pauseMove(GM_PASS); }
GM_HLE_INT (pauseOffMove__6dAudioFi, A(0), 4) { daudio_pauseOffMove(GM_PASS); }
GM_HLE_INT (fn_8006A810, A(0), 4) { audio_6a810(GM_PASS); }
GM_HLE_INT (fn_8006A830, A(0), 4) { audio_6a830(GM_PASS); }
GM_HLE_INT (pauseOffGameWithReset__6dAudioFv, A(0), 4) { daudio_pauseOffGameWithReset(GM_PASS); }
GM_HLE_INT (fn_8006A9A0, A(0), 4) { audio_6a9a0(GM_PASS); }
GM_HLE_INT (fn_8006A9B0, A(0), 4) { audio_6a9b0(GM_PASS); }
GM_HLE_INT (fn_8006AA90, A(0), 4) { audio_6aa90(GM_PASS); }
GM_HLE_INT (fn_8006ABB0, A(0), 4) { audio_6abb0(GM_PASS); }
GM_HLE_INT (fn_8006ACF0, A(0), 4) { audio_6acf0(GM_PASS); }
GM_HLE_INT (fn_8006AE70, A(0), 4) { audio_6ae70(GM_PASS); }
GM_HLE_INT (fn_8006AF50, A(0), 4) { audio_6af50(GM_PASS); }
GM_HLE_INT (fn_8006B070, A(0), 4) { audio_6b070(GM_PASS); }
GM_HLE_INT (fn_8006B1B0, A(0), 4) { audio_6b1b0(GM_PASS); }
GM_HLE_INT (fn_8006B330, A(0), 124) { audio_6b330(GM_PASS); }
GM_HLE_INT (fn_8006B6C0, A(0), 124) { audio_6b6c0(GM_PASS); }
GM_HLE_INT (fn_8006BA90, A(0), 120) { audio_6ba90(GM_PASS); }
GM_HLE_INT (fn_8006BBA0, A(0), 120) { audio_6bba0(GM_PASS); }
GM_HLE_INT (fn_8006BDB0, A(0), 4) { audio_6bdb0(GM_PASS); }
GM_HLE_INT (fn_8006C020, A(0), 4) { audio_6c020(GM_PASS); }
GM_HLE_INT (fn_8006C090, A(0), 4) { acpy_6c090(GM_PASS); }
GM_HLE_INT (fn_8006C0B0, A(0), 40) { acpy_6c0b0(GM_PASS); }
GM_HLE_INT (fn_8006C0E0, A(0), 12) { acpy_6c0e0(GM_PASS); }
GM_HLE_INT (fn_8006C120, A(0), 12) { acpy_6c120(GM_PASS); }
GM_HLE_INT (fn_8006C1C0, A(0), 40) { acpy_6c1c0(GM_PASS); }
GM_HLE_INT (isChange__7dAcPy_cFv, A(0), 4) { dacpy_isChange(GM_PASS); }
GM_HLE_INT (__ct__7dBase_cFv, A(0), 116) { dbase__ct(GM_PASS); }
GM_HLE_INT (__dt__7dBase_cFv, A(0), 4) { dbase__dt(GM_PASS); }
GM_HLE_INT (fn_8006C680, A(0), 4) { base_6c680(GM_PASS); }
GM_HLE_INT (specialDraw1__8dActor_cFv, A(0), 4) { dbaseactor_draw2D(GM_PASS); }
GM_HLE_INT (specialDraw2__8dActor_cFv, A(0), 4) { dbaseactor_draw2D_lyt2(GM_PASS); }
GM_HLE_INT (fn_8006CC00, A(0), 248) { ac_selftest(GM_PASS); dbaseactor_calcSpeed(GM_PASS); }
GM_HLE_INT (fn_8008DFF0, A(0), 724) { dcdfile_loadCourseData(GM_PASS); }
GM_HLE_INT (fn_8008EAF0, A(0), 4) { dcdfile_getScrlAreaDataP(GM_PASS); }
GM_HLE_INT (fn_8008EB20, A(0), 4) { dcd_createInstance(GM_PASS); }
GM_HLE_INT (fn_8008EB90, A(0), 4) { dcd_deleteInstance(GM_PASS); }
GM_HLE_INT (fn_8008EBA0, A(0), 4) { dcd_loadCourseData(GM_PASS); }
GM_HLE_INT (fn_8008EBE0, A(0), 4) { dcd_setCourseArcName(GM_PASS); }
GM_HLE_INT (fn_8008EC40, A(0), 4) { course_8ec40(GM_PASS); }
GM_HLE_INT (fn_8008EC90, A(0), 4) { course_8ec90(GM_PASS); }
GM_HLE_INT (fn_8008ED70, A(0), 4) { dcyuukan_ct(GM_PASS); }
GM_HLE_INT (fn_8008EDB0, A(0), 56) { dcyuukan_clear(GM_PASS); }
GM_HLE_INT (fn_8008EE00, A(0), 4) { dcyuukan_courseIN(GM_PASS); }
GM_HLE_INT (fn_8008EEC0, A(0), 4) { dcyuukan_checkEntry(GM_PASS); }
GM_HLE_INT (fn_8008EF30, A(0), 48) { dcyuukan_setCyuukanData(GM_PASS); }
GM_HLE_INT (fn_8008F000, A(0), 4) { dcyuukan_isCyuukanStart(GM_PASS); }
GM_HLE_INT (fn_8008F070, A(0), 4) { dcyuukan_getPlrNo(GM_PASS); }
GM_HLE_INT (fn_8008F0D0, A(0), 4) { cyuukan_8f0d0(GM_PASS); }
GM_HLE_INT (remove__Q24dDvd8loader_cFv, A(0), 24) { loader_remove(GM_PASS); }
GM_HLE_INT (unload__12dDvdLoader_cFv, A(0), 24) { ddvdloader_unload(GM_PASS); }
GM_HLE_INT (fn_8008F380, A(0), 24) { dvd_8f380(GM_PASS); }
GM_HLE_INT (fn_8008F3F0, A(0), 4) { dvd_8f3f0(GM_PASS); }
GM_HLE_INT (fn_8008F460, A(0), 4) { ddyl_cCc_Init(GM_PASS); }
GM_HLE_INT (fn_8008F600, A(0), 4) { ddyl_Unlink(GM_PASS); }
GM_HLE_INT (fn_8008F610, A(0), 4) { ddyl_LinkASync(GM_PASS); }
GM_HLE_INT (fn_8008F620, A(0), 4) { dynamicmodulecallback_InitCallback(GM_PASS); }
GM_HLE_INT (fn_8008F640, A(0), 4) { ddyl_InitAsync(GM_PASS); }
GM_HLE_INT (fn_8008F750, A(0), 4) { ddyl_InitAsyncIsDone(GM_PASS); }
GM_HLE_INT (fn_8008F760, A(0), 4) { ddynamicmodulecontrol_dt(GM_PASS); }
GM_HLE_INT (fn_8008F7B0, A(0), 4) { ddynamicmodulecontrol_ct(GM_PASS); }
GM_HLE_INT (fn_8008F810, A(0), 4) { ddynamicmodulecontrol_do_link(GM_PASS); }
GM_HLE_INT (fn_8008F870, A(0), 20) { dylink_8f870(GM_PASS); }
GM_HLE_INT (fn_8008F8B0, A(0), 4) { dylink_8f8b0(GM_PASS); }
GM_HLE_INT (fn_8008F8C0, A(0), 4) { dylink_8f8c0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=actorcore)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses, no
   floats) over a scratch object whose words are small numbers or pointers into the scratch (and
   the low 128 KB, where a small number used as a pointer lands: compared and put back too); run
   once, from dBaseActor_c::calcSpeed (0x8006CC00), the first time an actor moves. */
#define AC_SCRATCH          0x80380000u
#define AC_SCRATCH_LEN      0x2000
#define AC_S_PTR            (AC_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define AC_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define AC_LOWMEM           0x80000000u
#define AC_LOWMEM_LEN       0x20000
static const gm_test_t ac_tests[] = {
    GM_TEST(fn_80061A60, 0, "!i"), GM_TEST(fn_80061A70, 0, "!i"), GM_TEST(fn_80061AD0, 0, "!i"),
    GM_TEST(fn_80061AE0, 0, "!i"), GM_TEST(fn_800621B0, 0, "!i"), GM_TEST(fn_80062600, 0, "iii"),
    GM_TEST(fn_80062810, 0, "!i"), GM_TEST(fn_80062820, 0, "!i"), GM_TEST(fn_80062830, 0, "!i"),
    GM_TEST(fn_80062910, 0, "!i"), GM_TEST(fn_80063070, 0, "!i"), GM_TEST(fn_80063080, 0, "!i"),
    GM_TEST(fn_80063620, 0, "!i"), GM_TEST(fn_80063730, 0, "!i"), GM_TEST(fn_80063740, 0, "!i"),
    GM_TEST(fn_80063750, 0, "!i"), GM_TEST(fn_80063760, 0, "!i"), GM_TEST(fn_80063880, 0, "i"),
    GM_TEST(fn_80063BB0, 0, "!i"), GM_TEST(fn_80063BC0, 0, "!i"), GM_TEST(fn_80063BD0, 0, "!i"),
    GM_TEST(fn_80063BE0, 0, "!i"), GM_TEST(fn_80063BF0, 0, "!i"), GM_TEST(fn_80063C20, 0, "!i"),
    GM_TEST(fn_80063C30, 0, "!i"), GM_TEST(kill__13dStageActor_cFv, 0, "!i"),
    GM_TEST(itemPickedUp__13dStageActor_cFv, 0, "!i"),
    GM_TEST(disableEatIn__13dStageActor_cFv, 0, "!i"), GM_TEST(_vf88__13dStageActor_cFv, 0, "!i"),
    GM_TEST(_vf8C__13dStageActor_cFPv, 0, "!i"), GM_TEST(_vfB4__13dStageActor_cFv, 0, "!i"),
    GM_TEST(_vfBC__13dStageActor_cFv, 0, "!i"), GM_TEST(_vfC0__13dStageActor_cFv, 0, "!i"),
    GM_TEST(_vfC4__13dStageActor_cFv, 0, "!i"), GM_TEST(fn_80066330, 0, "iii"),
    GM_TEST(fn_800663D0, 0, "!i"), GM_TEST(beginState_Gegneric__13dActorState_cFv, 0, "!i"),
    GM_TEST(endState_Gegneric__13dActorState_cFv, 0, "!i"),
    GM_TEST(executeState_Gegneric__13dActorState_cFv, 0, "!i"),
    GM_TEST(_vfD8__18dActorMultiState_cFv, 0, "!i"),
    GM_TEST(_vfE0__18dActorMultiState_cFv, 0, "!i"),
    GM_TEST(_vfDC__18dActorMultiState_cFv, 0, "!i"), GM_TEST(fn_80067680, 0, "!ii"),
    GM_TEST(fn_80068310, 0, "!ii"), GM_TEST(fn_80069150, 0, ""), GM_TEST(fn_800691B0, 0, "i"),
    GM_TEST(entry__12dAttention_cF9fBaseID_e, 0, "ii"), GM_TEST(fn_80069B60, 0, "!i"),
    GM_TEST(fn_80069F20, 0, "!i"), GM_TEST(fn_8006C0B0, 0, ""),
    GM_TEST(isChange__7dAcPy_cFv, 0, ""), GM_TEST(fn_8006C680, 0, "!i"),
    GM_TEST(specialDraw1__8dActor_cFv, 0, "!i"), GM_TEST(specialDraw2__8dActor_cFv, 0, "!i"),
    GM_TEST(fn_8008EAF0, 0, "i"), GM_TEST(fn_8008F000, 0, "iii"), GM_TEST(fn_8008F600, 0, "!i"),
    GM_TEST(fn_8008F610, 0, "!i"), GM_TEST(fn_8008F750, 0, ""),
};
static void ac_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < AC_SCRATCH_LEN; a += 4)
        gm_set_u32(AC_SCRATCH + a, gm_rand() % 2 ? AC_SCRATCH + (gm_rand() % AC_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t ac_arg(char k) {
    if (k == 'P') return AC_S_PTR;
    if (k == 'i') return gm_rand() % 2 ? gm_rand() % 4 : AC_SCRATCH + (gm_rand() % AC_S_PTRS & ~3u);
    return 0xDEADBEEFu;
}
static void ac_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("actorcore")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { AC_SCRATCH, AC_SCRATCH_LEN, AC_LOWMEM, AC_LOWMEM_LEN };
    const gm_selftest_t t = { "actorcore", ac_tests, (int)(sizeof ac_tests / sizeof *ac_tests), 300, r, 2, ac_randomize, ac_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

