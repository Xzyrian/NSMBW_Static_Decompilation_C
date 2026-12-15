/* gm_d_sys.c - the main program's systems (stage 6, dol-sys; HANDOFF_dol-sys.md): the screen fader
 * and the fonts, dGameKey_c (the Wii Remotes as the game reads them) and dGraph_c, the rest of
 * LytBase_c's unit and main(), dMaskMng, dMdActor, the rest of dMessage_c and of the save block,
 * dPad, dRc_c and the ride colliders, dRemoconMng_c (the Wii Remotes' connection and extensions),
 * the rest of dRes_c / dResMng_c, dSaveMng_c and dsChrLib, dSys_c, TagProcessor_c and the frame
 * counter: the 411 functions of these ranges that were recompiled only (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6), and dGameKey_c::read under rt_menu.c's hook.
 *
 * The ranges (this build's addresses), by unit:
 *   0x800B03E0-0x800B14E0   25  dFader_c (the screen fader: createFader, setFader, fade in / out), the fader's StateIDs' helpers (RestoreObjectState / StoreObjectState, by use), dFontMng_c (the fonts)
 *   0x800B58C0-0x800B80E0   74  dGameKey_c / dGameKeyCore_c (the Wii Remotes' buttons, accelerometer and shake as the game reads them) and dGraph_c (the painter)
 *   0x800B80E0-0x800B8440    7  the unit after dGraph_c (by use: small helpers the layouts and actors call)
 *   0x800C8950-0x800CA060    6  LytBase_c's unit (the rest of m2d::EmbedLayout_c's, by use) and the unit of main()
 *   0x800CD1A0-0x800CD710   19  dMaskMng (the cave / spotlight masks)
 *   0x800CD710-0x800CDA70   14  dMdActor (d_md_actor.cpp, the model-display actors, by use)
 *   0x800CDA70-0x800CDEC0    2  dMessage_c (the rest: the message resources' helpers)
 *   0x800CDEC0-0x800CE700    2  the save block (SaveBlock: the rest)
 *   0x800CE700-0x800CE800    1  the unit after the save block (by use)
 *   0x800CE800-0x800CEC10   10  the sound helpers after it (OneofManySoundPlayers, by use)
 *   0x800D0610-0x800D0910    3  dPad (the begin / end of the pad reads, beginPad_BR / endPad_BR)
 *   0x800D9760-0x800DD770  128  dRc_c (the ride check), BasicCollider / StandOnTopCollider / RideableActorCollider (the ride colliders), dRemoconMng_c and dRemoconMng_c::dConnect_c / dExtension_c (the Wii Remotes' connection and extensions)
 *   0x800DE940-0x800DF680    3  dRes_c / dResMng_c (the rest: the resource info and the archive loader, d_res_info.cpp)
 *   0x800DF680-0x800DF860    1  the unit after the archive loader (by use)
 *   0x800DF860-0x800E19B0   14  dSaveMng_c (the rest) and dsChrLib (the character animation helpers)
 *   0x800E45F0-0x800E5400   21  dSys_c (the rest: d_system.cpp, EGG::ConfigurationData, the start-up) and the unit after it
 *   0x800E5400-0x800E77C0   46  TagProcessor_c (the message tags: colours, numbers, pictures)
 *   0x800E77C0-0x800E8130   30  the float helpers before the frame counter (by use)
 *   0x800E8130-0x800E8300    6  the frame counter (d_util_frame_counter.cpp)
 * Functions already native elsewhere in these ranges (the save block's and dSaveMng_c's in
 * gm_save_mng.c / gm_nand.c, m2d::EmbedLayout_c's in gm_d_lytbase.c, dMessage_c's, dRes_c's ...,
 * the StateID template copies in gm_state_ids.c) stay where they are.
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, demangled in each function's
 * comment; the rest by address, each with what it calls and the globals it uses ("calls ...;
 * uses ...": a summary, not a reading of every branch). Addresses are #defines named from the symbol
 * map (Class::member as CLASS_MEMBER), the rest D_<address> with their section; float / double
 * constants of the DOL as F_<value> / D_<value>. Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script (tools/gm_conv.py's step), the statements put in
 * the natives' macros and the addresses named by a second one, and the branches restructured by a
 * third one (if / else, for (;;), break / continue / return, short-circuit && / || where the
 * PowerPC code tests two conditions in a row): no gotos. Each function's flow graph after the
 * restructuring was checked against the PowerPC one (the same statements and conditions in the
 * same order on every path, the loop back-edges' polls included). Register-exact (gm_i2.h,
 * RT_GM_VERIFY_REGS=1), as the other natives: CMPS / CMPU set CR0 as cmpw / cmplw do, CR_BIT reads
 * it, BL(return address, callee) is the bl. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define LFD(n, a)   (ctx->f[n].u = ld64(base, (a)))             /* lfd: ps0 only */
#define STFD(a, n)  st64(base, (a), ctx->f[n].u)
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */
#define BLCTR(ra)   (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))   /* bctrl: a call through CTR (virtual calls) */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define ACTIVEWIIMOTEID                     0x8042A464u /* ActiveWiimoteID (sbss) */
#define BASICCOLLIDER_GLOBALLISTHEAD        0x8042A01Cu /* BasicCollider::globalListHead (sbss) */
#define DAUDIO_G_PSNDOBJMAP                 0x80429D60u /* dAudio::g_pSndObjMap (sbss) */
#define DBGPARAMETER_C_MS_INSTANCE_P        0x80429E00u /* dBgParameter_c::ms_Instance_p (sbss) */
#define DBG_C_M_BG_P                        0x80429DD0u /* dBg_c::m_bg_p (sbss) */
#define DCD_C_M_INSTANCE                    0x80429E98u /* dCd_c::m_instance (sbss) */
#define DDVD_LOADER_C_CT                    0x8008F140u /* dDvd::loader_c::__ct (text) */
#define DDVD_LOADER_C_DT                    0x8008F170u /* dDvd::loader_c::__dt (text) */
#define DEFFACTORMNG_C_M_INSTANCE           0x80429EE8u /* dEffActorMng_c::m_instance (sbss) */
#define DGAMEKEY_C_M_INSTANCE               0x80429F50u /* dGameKey_c::m_instance (sbss) */
#define DGRAPH_C_MS_INSTANCE                0x80429F58u /* dGraph_c::ms_Instance (sbss) */
#define DINFO_C_MGAMEFLAG                   0x80429F80u /* dInfo_c::mGameFlag (sbss) */
#define DINFO_C_M_INSTANCE                  0x80429F7Cu /* dInfo_c::m_instance (sbss) */
#define DREMOCONMNG_C_DCONNECT_C_M_ISBOOT   0x80427F70u /* dRemoconMng_c::dConnect_c::m_isBoot (sdata) */
#define DREMOCONMNG_C_M_INSTANCE            0x8042A028u /* dRemoconMng_c::m_instance (sbss) */
#define DSCSTAGE_C_M_INSTANCE               0x8042A1C8u /* dScStage_c::m_instance (sbss) */
#define DSYS_C_ROOTHEAPMEM1                 0x8042A090u /* dSys_c__RootHeapMEM1 (sbss) */
#define DSYS_C_ROOTHEAPMEM2                 0x8042A094u /* dSys_c__RootHeapMEM2 (sbss) */
#define DT_14TAGPROCESSOR_CFV               0x800E5480u /* __dt__14TagProcessor_cFv (text) */
#define DVDCLASS                            0x8042A038u /* DVDClass (sbss) */
#define DWCAMERA_C_M_INSTANCE               0x8042A284u /* dWCamera_c::m_instance (sbss) */
#define D_4_5036e15                         0x8042C618u /* 4503601774854144.0 (double, sdata2) */
#define D_4_5036e15_CC40                    0x8042CC40u /* 4503601774854144.0 (double, sdata2) */
#define D_4_5036e15_CCF8                    0x8042CCF8u /* 4503601774854144.0 (double, sdata2) */
#define D_4_5036e15_CD08                    0x8042CD08u /* 4503599627370496.0 (double, sdata2) */
#define D_80014200                          0x80014200u /* (text, by use) */
#define D_800B1250                          0x800B1250u /* (text, by use) */
#define D_800C9F60                          0x800C9F60u /* (text, by use) */
#define D_800CDA50                          0x800CDA50u /* (text, by use) */
#define D_800CDAB0                          0x800CDAB0u /* (text, by use) */
#define D_800D0910                          0x800D0910u /* (text, by use) */
#define D_800D0940                          0x800D0940u /* (text, by use) */
#define D_800D0980                          0x800D0980u /* (text, by use) */
#define D_800DBF10                          0x800DBF10u /* (text, by use) */
#define D_800DD770                          0x800DD770u /* (text, by use) */
#define D_800DD7D0                          0x800DD7D0u /* (text, by use) */
#define D_800DE970                          0x800DE970u /* (text, by use) */
#define D_8022C300                          0x8022C300u /* (text, by use) */
#define D_8022C340                          0x8022C340u /* (text, by use) */
#define D_802F1160                          0x802F1160u /* (rodata, by use) */
#define D_802F2FFC                          0x802F2FFCu /* (rodata, by use) */
#define D_802F300C                          0x802F300Cu /* (rodata, by use) */
#define D_802F3024                          0x802F3024u /* (rodata, by use) */
#define D_802FEAF8                          0x802FEAF8u /* (data, by use) */
#define D_80315038                          0x80315038u /* (data, by use) */
#define D_803155D8                          0x803155D8u /* (data, by use) */
#define D_80315600                          0x80315600u /* (data, by use) */
#define D_80315610                          0x80315610u /* (data, by use) */
#define D_80315620                          0x80315620u /* (data, by use) */
#define D_803158D8                          0x803158D8u /* (data, by use) */
#define D_803178E0                          0x803178E0u /* (data, by use) */
#define D_803178F0                          0x803178F0u /* (data, by use) */
#define D_80317918                          0x80317918u /* (data, by use) */
#define D_803179B0                          0x803179B0u /* (data, by use) */
#define D_80318D98                          0x80318D98u /* (data, by use) */
#define D_80318E10                          0x80318E10u /* (data, by use) */
#define D_80318E28                          0x80318E28u /* (data, by use) */
#define D_80318E40                          0x80318E40u /* (data, by use) */
#define D_80318E58                          0x80318E58u /* (data, by use) */
#define D_80318E70                          0x80318E70u /* (data, by use) */
#define D_80318E80                          0x80318E80u /* (data, by use) */
#define D_80318E8C                          0x80318E8Cu /* (data, by use) */
#define D_80318E98                          0x80318E98u /* (data, by use) */
#define D_80318EC8                          0x80318EC8u /* (data, by use) */
#define D_80318EF8                          0x80318EF8u /* (data, by use) */
#define D_80318F10                          0x80318F10u /* (data, by use) */
#define D_80318F28                          0x80318F28u /* (data, by use) */
#define D_80318F38                          0x80318F38u /* (data, by use) */
#define D_80318F68                          0x80318F68u /* (data, by use) */
#define D_80318F98                          0x80318F98u /* (data, by use) */
#define D_80318FB0                          0x80318FB0u /* (data, by use) */
#define D_8031925C                          0x8031925Cu /* (data, by use) */
#define D_80319290                          0x80319290u /* (data, by use) */
#define D_8031B080                          0x8031B080u /* (data, by use) */
#define D_8031B0CC                          0x8031B0CCu /* (data, by use) */
#define D_8031B194                          0x8031B194u /* (data, by use) */
#define D_8031B1A8                          0x8031B1A8u /* (data, by use) */
#define D_803576B4                          0x803576B4u /* (bss, by use) */
#define D_80357734                          0x80357734u /* (bss, by use) */
#define D_803577B4                          0x803577B4u /* (bss, by use) */
#define D_80358838                          0x80358838u /* (bss, by use) */
#define D_80358848                          0x80358848u /* (bss, by use) */
#define D_80358AA0                          0x80358AA0u /* (bss, by use) */
#define D_80359460                          0x80359460u /* (bss, by use) */
#define D_80359470                          0x80359470u /* (bss, by use) */
#define D_80359938                          0x80359938u /* (bss, by use) */
#define D_80359C80                          0x80359C80u /* (bss, by use) */
#define D_80359C90                          0x80359C90u /* (bss, by use) */
#define D_80359C9C                          0x80359C9Cu /* (bss, by use) */
#define D_80370D00                          0x80370D00u /* (bss, by use) */
#define D_80370D10                          0x80370D10u /* (bss, by use) */
#define D_80371810                          0x80371810u /* (bss, by use) */
#define D_80371820                          0x80371820u /* (bss, by use) */
#define D_80371830                          0x80371830u /* (bss, by use) */
#define D_80371870                          0x80371870u /* (bss, by use) */
#define D_803718B0                          0x803718B0u /* (bss, by use) */
#define D_803718F0                          0x803718F0u /* (bss, by use) */
#define D_80371930                          0x80371930u /* (bss, by use) */
#define D_80371970                          0x80371970u /* (bss, by use) */
#define D_80371AA0                          0x80371AA0u /* (bss, by use) */
#define D_803741D0                          0x803741D0u /* (bss, by use) */
#define D_80377CA8                          0x80377CA8u /* (bss, by use) */
#define D_80427B78                          0x80427B78u /* (sdata, by use) */
#define D_80427B80                          0x80427B80u /* (sdata, by use) */
#define D_80427B88                          0x80427B88u /* (sdata, by use) */
#define D_80427B90                          0x80427B90u /* (sdata, by use) */
#define D_80427C78                          0x80427C78u /* (sdata, by use) */
#define D_80429C30                          0x80429C30u /* (sbss, by use) */
#define D_80429F18                          0x80429F18u /* (sbss, by use) */
#define D_80429F1C                          0x80429F1Cu /* (sbss, by use) */
#define D_80429F20                          0x80429F20u /* (sbss, by use) */
#define D_80429F24                          0x80429F24u /* (sbss, by use) */
#define D_80429F28                          0x80429F28u /* (sbss, by use) */
#define D_80429F2C                          0x80429F2Cu /* (sbss, by use) */
#define D_80429F60                          0x80429F60u /* (sbss, by use) */
#define D_80429F98                          0x80429F98u /* (sbss, by use) */
#define D_80429F9C                          0x80429F9Cu /* (sbss, by use) */
#define D_80429FA0                          0x80429FA0u /* (sbss, by use) */
#define D_80429FA4                          0x80429FA4u /* (sbss, by use) */
#define D_80429FA8                          0x80429FA8u /* (sbss, by use) */
#define D_80429FB0                          0x80429FB0u /* (sbss, by use) */
#define D_8042A010                          0x8042A010u /* (sbss, by use) */
#define D_8042A014                          0x8042A014u /* (sbss, by use) */
#define D_8042A018                          0x8042A018u /* (sbss, by use) */
#define D_8042A020                          0x8042A020u /* (sbss, by use) */
#define D_8042A080                          0x8042A080u /* (sbss, by use) */
#define D_8042A084                          0x8042A084u /* (sbss, by use) */
#define D_8042A088                          0x8042A088u /* (sbss, by use) */
#define D_8042A098                          0x8042A098u /* (sbss, by use) */
#define D_8042A0A0                          0x8042A0A0u /* (sbss, by use) */
#define D_8042A0A8                          0x8042A0A8u /* (sbss, by use) */
#define D_8042A0AC                          0x8042A0ACu /* (sbss, by use) */
#define D_8042A0B0                          0x8042A0B0u /* (sbss, by use) */
#define D_8042A0B4                          0x8042A0B4u /* (sbss, by use) */
#define D_8042A0B8                          0x8042A0B8u /* (sbss, by use) */
#define D_8042A0BC                          0x8042A0BCu /* (sbss, by use) */
#define D_8042A0C0                          0x8042A0C0u /* (sbss, by use) */
#define D_8042A0C9                          0x8042A0C9u /* (sbss, by use) */
#define D_8042A0CC                          0x8042A0CCu /* (sbss, by use) */
#define D_8042A0D0                          0x8042A0D0u /* (sbss, by use) */
#define D_8042A0D8                          0x8042A0D8u /* (sbss, by use) */
#define D_8042A460                          0x8042A460u /* (sbss, by use) */
#define D_8042CCE0                          0x8042CCE0u /* (sdata2, by use) */
#define D_8042CF6C                          0x8042CF6Cu /* (sdata2, by use) */
#define D_8042CF84                          0x8042CF84u /* (sdata2, by use) */
#define EGGTSYSTEM_POINTER                  0x8042A08Cu /* EGGTSystem_Pointer (sbss) */
#define EGG_BASESYSTEM_MCONFIGDATA          0x8042AE48u /* EGG::BaseSystem::mConfigData (sbss) */
#define EGG_CORECONTROLLERMGR_SWPADWORKSIZE 0x80429B30u /* EGG::CoreControllerMgr::sWPADWorkSize (sdata) */
#define EGG_HEAP_SCURRENTHEAP               0x8042AE10u /* EGG::Heap::sCurrentHeap (sbss) */
#define F_0                                 0x8042C488u /* 0.0 (float, sdata2) */
#define F_0_00390625                        0x8042CC60u /* 0.00390625 (float, sdata2) */
#define F_0_1                               0x8042CCD8u /* 0.10000000149011612 (float, sdata2) */
#define F_0_1875                            0x8042C5ECu /* 0.1875 (float, sdata2) */
#define F_0_28                              0x8042C5C4u /* 0.2800000011920929 (float, sdata2) */
#define F_0_5                               0x8042C5E0u /* 0.5 (float, sdata2) */
#define F_0_5_C630                          0x8042C630u /* 0.5 (float, sdata2) */
#define F_0_5_C9B0                          0x8042C9B0u /* 0.5 (float, sdata2) */
#define F_0_5_CD18                          0x8042CD18u /* 0.5 (float, sdata2) */
#define F_0_6                               0x8042CD14u /* 0.6000000238418579 (float, sdata2) */
#define F_0_75                              0x8042CD1Cu /* 0.75 (float, sdata2) */
#define F_0_8                               0x8042C638u /* 0.800000011920929 (float, sdata2) */
#define F_0_C5B0                            0x8042C5B0u /* 0.0 (float, sdata2) */
#define F_0_C5CC                            0x8042C5CCu /* 0.0 (float, sdata2) */
#define F_0_C990                            0x8042C990u /* 0.0 (float, sdata2) */
#define F_0_C998                            0x8042C998u /* 0.0 (float, sdata2) */
#define F_0_CC38                            0x8042CC38u /* 0.0 (float, sdata2) */
#define F_0_CCF0                            0x8042CCF0u /* 0.0 (float, sdata2) */
#define F_0_CD28                            0x8042CD28u /* 0.0 (float, sdata2) */
#define F_0_CD40                            0x8042CD40u /* 0.0 (float, sdata2) */
#define F_0_CD50                            0x8042CD50u /* 0.0 (float, sdata2) */
#define F_1                                 0x8042C5B8u /* 1.0 (float, sdata2) */
#define F_10                                0x8042C490u /* 10.0 (float, sdata2) */
#define F_100                               0x8042CD00u /* 100.0 (float, sdata2) */
#define F_10_C5D0                           0x8042C5D0u /* 10.0 (float, sdata2) */
#define F_16                                0x8042CC5Cu /* 16.0 (float, sdata2) */
#define F_16384                             0x8042C5C0u /* 16384.0 (float, sdata2) */
#define F_168                               0x8042CD38u /* 168.0 (float, sdata2) */
#define F_182_044                           0x8042DCDCu /* 182.04444885253906 (float, sdata2) */
#define F_1_19209eM07                       0x8042C99Cu /* 1.1920928955078125e-07 (float, sdata2) */
#define F_1_2                               0x8042C5BCu /* 1.2000000476837158 (float, sdata2) */
#define F_1_3                               0x8042C63Cu /* 1.2999999523162842 (float, sdata2) */
#define F_1_4                               0x8042C634u /* 1.399999976158142 (float, sdata2) */
#define F_1_5                               0x8042C64Cu /* 1.5 (float, sdata2) */
#define F_1_6                               0x8042C648u /* 1.600000023841858 (float, sdata2) */
#define F_1_7                               0x8042C640u /* 1.7000000476837158 (float, sdata2) */
#define F_1_8                               0x8042C644u /* 1.7999999523162842 (float, sdata2) */
#define F_1_C5E8                            0x8042C5E8u /* 1.0 (float, sdata2) */
#define F_1_C62C                            0x8042C62Cu /* 1.0 (float, sdata2) */
#define F_1_C9D8                            0x8042C9D8u /* 1.0 (float, sdata2) */
#define F_1_CC50                            0x8042CC50u /* 1.0 (float, sdata2) */
#define F_1_CC70                            0x8042CC70u /* 1.0 (float, sdata2) */
#define F_1_CCDC                            0x8042CCDCu /* 1.0 (float, sdata2) */
#define F_1_CD44                            0x8042CD44u /* 1.0 (float, sdata2) */
#define F_2                                 0x8042C650u /* 2.0 (float, sdata2) */
#define F_20                                0x8042C600u /* 20.0 (float, sdata2) */
#define F_2160                              0x8042C9A0u /* 2160.0 (float, sdata2) */
#define F_224                               0x8042CD30u /* 224.0 (float, sdata2) */
#define F_228                               0x8042C9DCu /* 228.0 (float, sdata2) */
#define F_24                                0x8042C5FCu /* 24.0 (float, sdata2) */
#define F_2_5                               0x8042C654u /* 2.5 (float, sdata2) */
#define F_2_8                               0x8042C658u /* 2.799999952316284 (float, sdata2) */
#define F_3                                 0x8042C620u /* 3.0 (float, sdata2) */
#define F_304                               0x8042C9D4u /* 304.0 (float, sdata2) */
#define F_384                               0x8042CD34u /* 384.0 (float, sdata2) */
#define F_3_40282e38                        0x8042CD10u /* 3.4028234663852886e+38 (float, sdata2) */
#define F_3_5                               0x8042C60Cu /* 3.5 (float, sdata2) */
#define F_3_C65C                            0x8042C65Cu /* 3.0 (float, sdata2) */
#define F_3_CC58                            0x8042CC58u /* 3.0 (float, sdata2) */
#define F_4                                 0x8042C48Cu /* 4.0 (float, sdata2) */
#define F_40                                0x8042C608u /* 40.0 (float, sdata2) */
#define F_4096                              0x8042CC68u /* 4096.0 (float, sdata2) */
#define F_448                               0x8042CD3Cu /* 448.0 (float, sdata2) */
#define F_4_CC54                            0x8042CC54u /* 4.0 (float, sdata2) */
#define F_5500                              0x8042C5DCu /* 5500.0 (float, sdata2) */
#define F_5500_C628                         0x8042C628u /* 5500.0 (float, sdata2) */
#define F_60                                0x80317890u /* 60.0 (float, data) */
#define F_6500                              0x8042C604u /* 6500.0 (float, sdata2) */
#define F_7                                 0x8042C610u /* 7.0 (float, sdata2) */
#define F_7000                              0x8042C994u /* 7000.0 (float, sdata2) */
#define F_8                                 0x8042C5D8u /* 8.0 (float, sdata2) */
#define F_8_CC4C                            0x8042CC4Cu /* 8.0 (float, sdata2) */
#define F_9                                 0x8042C5F4u /* 9.0 (float, sdata2) */
#define F_M0_5                              0x8042C5E4u /* -0.5 (float, sdata2) */
#define F_M0_7                              0x8042C5F8u /* -0.699999988079071 (float, sdata2) */
#define F_M1                                0x8042C5B4u /* -1.0 (float, sdata2) */
#define F_M10                               0x8042C5D4u /* -10.0 (float, sdata2) */
#define F_M10000                            0x8042CC48u /* -10000.0 (float, sdata2) */
#define F_M1_CC64                           0x8042CC64u /* -1.0 (float, sdata2) */
#define F_M1_CD20                           0x8042CD20u /* -1.0 (float, sdata2) */
#define F_M1_CD54                           0x8042CD54u /* -1.0 (float, sdata2) */
#define F_M1e06                             0x8042CD48u /* -999999.875 (float, sdata2) */
#define F_M228                              0x8042C9E0u /* -228.0 (float, sdata2) */
#define F_M30                               0x8042C9A4u /* -30.0 (float, sdata2) */
#define F_M304                              0x8042C9D0u /* -304.0 (float, sdata2) */
#define F_M478                              0x8042C9A8u /* -478.0 (float, sdata2) */
#define F_M5                                0x8042C5F0u /* -5.0 (float, sdata2) */
#define JUMPTABLE_8031B108                  0x8031B108u /* jumptable_8031B108 (data) */
#define MEF_LEVELEFFECT_C_VT                0x80329958u /* mEf::levelEffect_c::__vt (data) */
#define MHEAP_ARCHIVEHEAP                   0x8042A44Cu /* mHeap::archiveHeap (sbss) */
#define MHEAP_COMMANDHEAP                   0x8042A450u /* mHeap::commandHeap (sbss) */
#define MHEAP_GAMEHEAPS                     0x80377C48u /* mHeap::gameHeaps (bss) */
#define MPAD_G_CORE                         0x80377C88u /* mPad::g_core (bss) */
#define MPAD_G_CURRENTCORE                  0x8042A468u /* mPad::g_currentCore (sbss) */
#define MVIDEO_M_VIDEO                      0x8042A480u /* mVideo::m_video (sbss) */
#define NW4R_G3D_ANMOBJCHRRES_TYPE_NAME     0x802F86C8u /* nw4r::g3d::AnmObjChrRes::TYPE_NAME (rodata) */
#define NW4R_G3D_SCNMDL_TYPE_NAME           0x802F8FF0u /* nw4r::g3d::ScnMdl::TYPE_NAME (rodata) */
#define SOMEWIPECLASS                       0x8042A440u /* SomeWipeClass (sbss) */
#define S_DMASKMNG_C_M_ALLOCATOR            0x803178C8u /* "dMaskMng_c::m_allocator" (data) */
#define S_DSYS_C_ROOTHEAPMEM1               0x8031B050u /* "dSys_c::RootHeapMEM1" (data) */
#define S_DSYS_C_ROOTHEAPMEM2               0x8031B068u /* "dSys_c::RootHeapMEM2" (data) */
#define S_EFFECT_EFFECT_WNMARIO_BR          0x8031B08Cu /* "/Effect/effect_wnmario.breff" (data) */
#define S_EFFECT_EFFECT_WNMARIO_BR_B0AC     0x8031B0ACu /* "/Effect/effect_wnmario.breft" (data) */
#define S_FLOWER_2                          0x80315664u /* "flower_2" (data) */
#define S_LEG_L1                            0x80427B98u /* "leg_L1" (sdata) */
#define S_LEG_R1                            0x80427BA0u /* "leg_R1" (sdata) */
#define S_SKL_ROOT                          0x80315670u /* "skl_root" (data) */
#define S_WM_EN_BURST_BIG                   0x80315708u /* "Wm_en_burst_big" (data) */
#define S_WM_EN_HANASNORT                   0x80315680u /* "Wm_en_hanasnort" (data) */
#define TAGPROCESSOR_C_ISZEROWIDTHSPACE     0x8042A0C8u /* TagProcessor_c::isZeroWidthSpace (sbss) */
#define TIMESTOPFLAG                        0x80429CFAu /* TimeStopFlag (sbss) */

/* ==== 0x800B03E0-0x800B14E0: dFader_c (the screen fader: createFader, setFader, fade in / out), the fader's StateIDs' helpers (RestoreObjectState / StoreObjectState, by use), dFontMng_c (the fonts) ==== */

/* 0x800B04A0: a leaf (its arguments' fields only) */
static void sys_b04a0(GM_CTX) {
    R(3) = D_803576B4;
}

/* 0x800B04B0: a leaf (its arguments' fields only) */
static void sys_b04b0(GM_CTX) {
    R(3) = D_803577B4;
}

/* 0x800B04C0: a leaf (its arguments' fields only) */
static void sys_b04c0(GM_CTX) {
    R(3) = D_80357734;
}

/* 0x800B07B0: a leaf (its arguments' fields only) */
static void sys_b07b0(GM_CTX) {
    R(5) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(5) + 4);
    R(0) = gm_u8(R(4) + 908);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u8(R(5) + 45);
        if (CMPU(R(0), 0xBu) != 0) {
            R(3) = gm_u32(R(3) + 4);
            LFS(1, R(3) + 112);
            return;
        }
        R(3) = gm_u32(R(3) + 4);
        LFS(1, R(3) + 116);
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(R(3) + 4);
        LFS(1, R(3) + 120);
    } else {
        return;
    }
}

/* 0x800B0800: a leaf (its arguments' fields only) */
static void sys_b0800(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
    R(3) = gm_u32(R(6) + 8);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 4308);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 236);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u32(R(4) + 0, R(0));
        }
    }
    R(3) = 1;
}

/* 0x800B0840: calls isFoot__5dBc_cFv; virtual calls */
static void sys_b0840(GM_CTX) {
    I2_FN(0x800B0840u);
    R(0) = ctx->lr;
    R(7) = 0;
    NV_R(31, R(4));
    NV_R(29, R(5));
    gm_set_u32(R(4) + 0, R(7));
    R(3) = gm_u32(R(6) + 8);
    NV_R(30, gm_u32(R(3) + 4));
    R(3) = gm_u32(R(30) + 4212);
    R(0) = gm_u32(R(30) + 4216);
    R(0) = R(3) |R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 236);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            gm_set_u32(R(4) + 0, R(7));
            R(3) = 1;
            return;
        }
    }
    R(3) = R(30) + 492;
    BL(0x800B08A4u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(29) + 236);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(R(30) + 4240);
            if (CMPS(R(0), 3) != 0) {
                LFS(1, F_10);
                LFS(0, R(29) + 176);
                LFS(2, R(30) + 176);
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    BLCTR(0x800B0950u);
                    R(4) = gm_u8(R(3) + 0);
                    R(5) = 24;
                    R(0) = 1;
                    R(3) = 1;
                    R(4) = (int8_t)R(4);
                    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                    R(4) = R(29) + R(4);
                    gm_set_u16(R(4) + 1284, R(5));
                    gm_set_u32(R(31) + 0, R(0));
                    return;
                }
            } else {
                LFS(1, F_4);
                LFS(0, R(29) + 176);
                LFS(2, R(30) + 176);
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    BLCTR(0x800B08F8u);
                    R(4) = gm_u8(R(3) + 0);
                    R(5) = 24;
                    R(0) = 1;
                    R(3) = 1;
                    R(4) = (int8_t)R(4);
                    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                    R(4) = R(29) + R(4);
                    gm_set_u16(R(4) + 1284, R(5));
                    gm_set_u32(R(31) + 0, R(0));
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x800B09A0: calls __dl__FPv */
static void sys_b09a0(GM_CTX) {
    I2_FN(0x800B09A0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800B09C8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800B09E0: calls __dl__FPv */
static void sys_b09e0(GM_CTX) {
    I2_FN(0x800B09E0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800B0A08u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800B0A20 dFader_c::startFadeIn: calls fn_8016DCE0; virtual calls; uses DINFO_C_MGAMEFLAG, SOMEWIPECLASS */
static void sys_b0a20(GM_CTX) {
    I2_FN(0x800B0A20u);
    R(0) = ctx->lr;
    R(4) = R(3);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x4000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SOMEWIPECLASS);
        BL(0x800B0A68u, hle_fn_8016DCE0);
        R(3) = gm_u32(SOMEWIPECLASS);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BLCTR(0x800B0A7Cu);
    } else {
        R(3) = gm_u32(SOMEWIPECLASS);
        R(4) = 1;
        BL(0x800B0A48u, hle_fn_8016DCE0);
        R(3) = gm_u32(SOMEWIPECLASS);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BLCTR(0x800B0A5Cu);
    }
}

/* 0x800B0A90 dFader_c::startFadeOut: calls fn_8016DCE0; virtual calls; uses DINFO_C_MGAMEFLAG, SOMEWIPECLASS */
static void sys_b0a90(GM_CTX) {
    I2_FN(0x800B0A90u);
    R(0) = ctx->lr;
    R(4) = R(3);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x4000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SOMEWIPECLASS);
        BL(0x800B0AD8u, hle_fn_8016DCE0);
        R(3) = gm_u32(SOMEWIPECLASS);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800B0AECu);
    } else {
        R(3) = gm_u32(SOMEWIPECLASS);
        R(4) = 1;
        BL(0x800B0AB8u, hle_fn_8016DCE0);
        R(3) = gm_u32(SOMEWIPECLASS);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800B0ACCu);
    }
}

/* 0x800B0B00 dFader_c::calc: uses SOMEWIPECLASS */
static void sys_b0b00(GM_CTX) {
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800B0B20 dFader_c::draw: calls fn_8016DAA0, RenderAllLayouts__Fv */
static void sys_b0b20(GM_CTX) {
    I2_FN(0x800B0B20u);
    R(0) = ctx->lr;
    BL(0x800B0B30u, hle_fn_8016DAA0);
    BL(0x800B0B34u, hle_RenderAllLayouts__Fv);
}

/* 0x800B0B50 dFader_c::createFader: calls __nw__FUlPQ23EGG4Heapi, fn_8001C170, fn_8001BB90, fn_8001C690, fn_8001B3A0, fn_8016AB90, fn_800EDF20, fn_800EDF70; uses MHEAP_GAMEHEAPS */
static void sys_b0b50(GM_CTX) {
    I2_FN(0x800B0B50u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    if (CMPS(R(3), 0) == 0) {
        R(3) = GM_HA(MHEAP_GAMEHEAPS);
        NV_R(31, gm_u32(MHEAP_GAMEHEAPS));
    } else {
        NV_R(31, R(3));
    }
    R(0) = gm_u32(D_80429F20);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(31);
        R(3) = 444;
        R(5) = 4;
        BL(0x800B0B94u, __nw__FUlPQ23EGG4Heapi_802B9240);
        if (CMPS(R(3), 0) != 0) {
            R(6) = 0;
            R(0) = 255;
            gm_set_u8(f + 32, R(6));
            R(4) = (f + 32);
            R(5) = 0;
            gm_set_u8(f + 33, R(6));
            gm_set_u8(f + 34, R(6));
            gm_set_u8(f + 35, R(0));
            BL(0x800B0BC0u, fn_8001C170);
        }
        CMPS(R(3), 0);
        gm_set_u32(D_80429F20, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u32(D_80429F24);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(31);
        R(3) = 444;
        R(5) = 4;
        BL(0x800B0BF0u, __nw__FUlPQ23EGG4Heapi_802B9240);
        if (CMPS(R(3), 0) != 0) {
            R(6) = 0;
            R(0) = 255;
            gm_set_u8(f + 28, R(6));
            R(4) = (f + 28);
            R(5) = 0;
            gm_set_u8(f + 29, R(6));
            gm_set_u8(f + 30, R(6));
            gm_set_u8(f + 31, R(0));
            BL(0x800B0C1Cu, fn_8001BB90);
        }
        CMPS(R(3), 0);
        gm_set_u32(D_80429F24, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u32(D_80429F28);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(31);
        R(3) = 444;
        R(5) = 4;
        BL(0x800B0C4Cu, __nw__FUlPQ23EGG4Heapi_802B9240);
        if (CMPS(R(3), 0) != 0) {
            R(6) = 0;
            R(0) = 255;
            gm_set_u8(f + 24, R(6));
            R(4) = (f + 24);
            R(5) = 0;
            gm_set_u8(f + 25, R(6));
            gm_set_u8(f + 26, R(6));
            gm_set_u8(f + 27, R(0));
            BL(0x800B0C78u, fn_8001C690);
        }
        CMPS(R(3), 0);
        gm_set_u32(D_80429F28, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u32(D_80429F2C);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(31);
        R(3) = 452;
        R(5) = 4;
        BL(0x800B0CA8u, __nw__FUlPQ23EGG4Heapi_802B9240);
        if (CMPS(R(3), 0) != 0) {
            R(6) = 0;
            R(0) = 255;
            gm_set_u8(f + 20, R(6));
            R(4) = (f + 20);
            R(5) = 0;
            gm_set_u8(f + 21, R(6));
            gm_set_u8(f + 22, R(6));
            gm_set_u8(f + 23, R(0));
            BL(0x800B0CD4u, fn_8001B3A0);
        }
        CMPS(R(3), 0);
        gm_set_u32(D_80429F2C, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(4) = R(31);
    R(3) = 24;
    R(5) = 4;
    BL(0x800B0CF8u, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) {
        R(6) = 0;
        R(0) = 128;
        gm_set_u8(f + 16, R(6));
        R(4) = (f + 12);
        R(5) = 0;
        gm_set_u8(f + 17, R(6));
        gm_set_u8(f + 18, R(6));
        gm_set_u8(f + 19, R(0));
        R(0) = gm_u32(f + 16);
        gm_set_u32(f + 12, R(0));
        BL(0x800B0D2Cu, hle_fn_8016AB90);
    }
    CMPS(R(3), 0);
    gm_set_u32(D_80429F18, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = R(31);
    R(3) = 88;
    R(5) = 4;
    BL(0x800B0D50u, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) {
        R(6) = 0;
        R(0) = 255;
        gm_set_u8(f + 8, R(6));
        R(4) = (f + 8);
        R(5) = 0;
        gm_set_u8(f + 9, R(6));
        gm_set_u8(f + 10, R(6));
        gm_set_u8(f + 11, R(0));
        BL(0x800B0D7Cu, fn_800EDF20);
    }
    CMPS(R(3), 0);
    gm_set_u32(D_80429F1C, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    BL(0x800B0D94u, fn_800EDF70);
    R(3) = 1;
}

/* 0x800B0DB0 dFader_c::setFader: calls fn_8016DAE0; uses DINFO_C_MGAMEFLAG */
static void sys_b0db0(GM_CTX) {
    I2_FN(0x800B0DB0u);
    R(0) = ctx->lr;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x4000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429F18);
        BL(0x800B0DD0u, hle_fn_8016DAE0);
        return;
    }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(D_80429F18);
        BL(0x800B0E10u, hle_fn_8016DAE0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    } else {
        if (CMPS(R(3), 5) == 0) {
            R(3) = gm_u32(D_80429C30);
            R(0) = 1;
            gm_set_u8(R(3) + 449, R(0));
            R(3) = gm_u32(D_80429F2C);
            BL(0x800B0E34u, hle_fn_8016DAE0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        } else {
            if (CMPS(R(3), 1) == 0) {
                R(3) = gm_u32(D_80429F2C);
                BL(0x800B0E34u, hle_fn_8016DAE0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 1;
                    return;
                }
            } else {
                if (CMPS(R(3), 2) == 0) {
                    R(3) = gm_u32(D_80429F20);
                    BL(0x800B0E4Cu, hle_fn_8016DAE0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        return;
                    }
                } else {
                    if (CMPS(R(3), 3) == 0) {
                        R(3) = gm_u32(D_80429F24);
                        BL(0x800B0E64u, hle_fn_8016DAE0);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 1;
                            return;
                        }
                    } else {
                        if (CMPS(R(3), 4) == 0) {
                            R(3) = gm_u32(D_80429F28);
                            BL(0x800B0E7Cu, hle_fn_8016DAE0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = 1;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x800B0EA0: calls fn_800B0EB0 */
static void sys_b0ea0(GM_CTX) {
    hle_fn_800B0EB0(ctx, base);
}

/* 0x800B0EB0: a leaf (its arguments' fields only) */
static void sys_b0eb0(GM_CTX) {
    R(4) = 0x10000u;
    R(0) = 2;
    R(4) = R(4) + -1;
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u16(R(3) + 2, R(5));
        gm_set_u16(R(3) + 4, R(5));
        gm_set_u16(R(3) + 6, R(5));
        gm_set_u16(R(3) + 0, R(4));
        gm_set_u16(R(3) + 10, R(5));
        gm_set_u16(R(3) + 12, R(5));
        gm_set_u16(R(3) + 14, R(5));
        gm_set_u16(R(3) + 8, R(4));
        gm_set_u16(R(3) + 18, R(5));
        gm_set_u16(R(3) + 20, R(5));
        gm_set_u16(R(3) + 22, R(5));
        gm_set_u16(R(3) + 16, R(4));
        gm_set_u16(R(3) + 26, R(5));
        gm_set_u16(R(3) + 28, R(5));
        gm_set_u16(R(3) + 30, R(5));
        gm_set_u16(R(3) + 24, R(4));
        gm_set_u16(R(3) + 34, R(5));
        gm_set_u16(R(3) + 36, R(5));
        gm_set_u16(R(3) + 38, R(5));
        gm_set_u16(R(3) + 32, R(4));
        gm_set_u16(R(3) + 42, R(5));
        gm_set_u16(R(3) + 44, R(5));
        gm_set_u16(R(3) + 46, R(5));
        gm_set_u16(R(3) + 40, R(4));
        gm_set_u16(R(3) + 50, R(5));
        gm_set_u16(R(3) + 52, R(5));
        gm_set_u16(R(3) + 54, R(5));
        gm_set_u16(R(3) + 48, R(4));
        gm_set_u16(R(3) + 58, R(5));
        gm_set_u16(R(3) + 60, R(5));
        gm_set_u16(R(3) + 62, R(5));
        gm_set_u16(R(3) + 56, R(4));
        gm_set_u16(R(3) + 66, R(5));
        gm_set_u16(R(3) + 68, R(5));
        gm_set_u16(R(3) + 70, R(5));
        gm_set_u16(R(3) + 64, R(4));
        gm_set_u16(R(3) + 74, R(5));
        gm_set_u16(R(3) + 76, R(5));
        gm_set_u16(R(3) + 78, R(5));
        gm_set_u16(R(3) + 72, R(4));
        gm_set_u16(R(3) + 82, R(5));
        gm_set_u16(R(3) + 84, R(5));
        gm_set_u16(R(3) + 86, R(5));
        gm_set_u16(R(3) + 80, R(4));
        gm_set_u16(R(3) + 90, R(5));
        gm_set_u16(R(3) + 92, R(5));
        gm_set_u16(R(3) + 94, R(5));
        gm_set_u16(R(3) + 88, R(4));
        gm_set_u16(R(3) + 98, R(5));
        gm_set_u16(R(3) + 100, R(5));
        gm_set_u16(R(3) + 102, R(5));
        gm_set_u16(R(3) + 96, R(4));
        gm_set_u16(R(3) + 106, R(5));
        gm_set_u16(R(3) + 108, R(5));
        gm_set_u16(R(3) + 110, R(5));
        gm_set_u16(R(3) + 104, R(4));
        gm_set_u16(R(3) + 114, R(5));
        gm_set_u16(R(3) + 116, R(5));
        gm_set_u16(R(3) + 118, R(5));
        gm_set_u16(R(3) + 112, R(4));
        gm_set_u16(R(3) + 122, R(5));
        gm_set_u16(R(3) + 124, R(5));
        gm_set_u16(R(3) + 126, R(5));
        gm_set_u16(R(3) + 120, R(4));
        R(3) = R(3) + 128;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
}

/* 0x800B0FD0 RestoreObjectState: a leaf (its arguments' fields only) */
static void sys_b0fd0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(2), 1);
    R(0) = 8;
    STFD(f + 8, 1);
    R(7) = R(3);
    R(9) = 0;
    STFD(f + 16, 0);
    R(5) = gm_u32(f + 12);
    R(8) = gm_u32(f + 20);
    R(6) = R(5) & 0xFFFFu;
    R(5) = R(8) & 0xFFFFu;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u16(R(7) + 0);
        if (!(CMPU(R(4), R(0)) != 0 || (R(0) = gm_u16(R(7) + 2), CMPU(R(6), R(0)) != 0) || (R(0) = gm_u16(R(7) + 4), CMPU(R(5), R(0)) != 0))) break;
        R(0) = gm_u16(R(7) + 8);
        R(9) = R(9) + 1;
        if (!(CMPU(R(4), R(0)) != 0 || (R(0) = gm_u16(R(7) + 10), CMPU(R(6), R(0)) != 0) || (R(0) = gm_u16(R(7) + 12), CMPU(R(5), R(0)) != 0))) {
            R(0) = rotl32(R(9), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            R(3) = gm_u16(R(3) + 6);
            return;
        }
        R(0) = gm_u16(R(7) + 16);
        R(9) = R(9) + 1;
        if (!(CMPU(R(4), R(0)) != 0 || (R(0) = gm_u16(R(7) + 18), CMPU(R(6), R(0)) != 0) || (R(0) = gm_u16(R(7) + 20), CMPU(R(5), R(0)) != 0))) {
            R(0) = rotl32(R(9), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            R(3) = gm_u16(R(3) + 6);
            return;
        }
        R(0) = gm_u16(R(7) + 24);
        R(9) = R(9) + 1;
        if (!(CMPU(R(4), R(0)) != 0 || (R(0) = gm_u16(R(7) + 26), CMPU(R(6), R(0)) != 0) || (R(0) = gm_u16(R(7) + 28), CMPU(R(5), R(0)) != 0))) {
            R(0) = rotl32(R(9), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            R(3) = gm_u16(R(3) + 6);
            return;
        }
        R(7) = R(7) + 32;
        R(9) = R(9) + 1;
        ctx->ctr--;
        if (ctx->ctr != 0) { GM_LOOP(); continue; }
        R(3) = 0;
        return;
    }
    R(0) = rotl32(R(9), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
    R(3) = gm_u16(R(3) + 6);
}

/* 0x800B1100 StoreObjectState: a leaf (its arguments' fields only) */
static void sys_b1100(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(2), 1);
    R(12) = 32;
    STFD(f + 8, 1);
    R(8) = R(3);
    STFD(f + 16, 0);
    R(10) = gm_u32(f + 12);
    R(11) = gm_u32(f + 20);
    gm_set_u32(f + 28, R(31));
    NV_R(31, 0);
    R(7) = R(10) & 0xFFFFu;
    R(6) = R(11) & 0xFFFFu;
    ctx->ctr = R(12);
    for (;;) {
        R(9) = gm_u16(R(8) + 0);
        if (!(CMPU(R(4), R(9)) != 0 || (R(0) = gm_u16(R(8) + 2), CMPU(R(7), R(0)) != 0) || (R(0) = gm_u16(R(8) + 4), CMPU(R(6), R(0)) != 0))) break;
        if (CMPU(R(9), 0xFFFFu) == 0) {
            R(12) = R(31);
            if (CMPS(R(12), 32) >= 0) {
                R(3) = 0;
                NV_R(31, gm_u32(f + 28));
                return;
            }
            R(0) = rotl32(R(12), 3) & 0xFFFFFFF8u;
            gm_set_u16(R(3) + R(0), R(4));
            R(4) = R(3) + R(0);
            R(3) = 1;
            gm_set_u16(R(4) + 2, R(10));
            gm_set_u16(R(4) + 4, R(11));
            gm_set_u16(R(4) + 6, R(5));
            NV_R(31, gm_u32(f + 28));
            return;
        }
        R(8) = R(8) + 8;
        NV_R(31, R(31) + 1);
        ctx->ctr--;
        if (ctx->ctr != 0) { GM_LOOP(); continue; }
        if (CMPS(R(12), 32) >= 0) {
            R(3) = 0;
        } else {
            R(0) = rotl32(R(12), 3) & 0xFFFFFFF8u;
            gm_set_u16(R(3) + R(0), R(4));
            R(4) = R(3) + R(0);
            R(3) = 1;
            gm_set_u16(R(4) + 2, R(10));
            gm_set_u16(R(4) + 4, R(11));
            gm_set_u16(R(4) + 6, R(5));
        }
        NV_R(31, gm_u32(f + 28));
        return;
    }
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(4) = R(3) + R(0);
    R(3) = 1;
    gm_set_u16(R(4) + 6, R(5));
    NV_R(31, gm_u32(f + 28));
}

/* 0x800B11D0: calls __construct_array; uses DDVD_LOADER_C_CT, DDVD_LOADER_C_DT */
static void sys_b11d0(GM_CTX) {
    I2_FN(0x800B11D0u);
    R(0) = ctx->lr;
    R(6) = 28;
    R(4) = D_8022C300;
    R(5) = D_8022C340;
    NV_R(31, R(3));
    R(7) = 4;
    BL(0x800B1200u, __construct_array_802DC9A0);
    R(3) = R(31) + 112;
    R(6) = 20;
    R(4) = DDVD_LOADER_C_CT;
    R(5) = DDVD_LOADER_C_DT;
    R(7) = 4;
    BL(0x800B1220u, __construct_array_802DC9A0);
    R(0) = 0;
    gm_set_u32(R(31) + 192, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 196, R(0));
    gm_set_u32(R(31) + 200, R(0));
    gm_set_u32(R(31) + 204, R(0));
}

/* 0x800B1250: calls __destroy_arr, __dl__FPv; uses DDVD_LOADER_C_DT */
static void sys_b1250(GM_CTX) {
    I2_FN(0x800B1250u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 20;
        R(4) = DDVD_LOADER_C_DT;
        R(6) = 4;
        R(3) = R(3) + 112;
        BL(0x800B128Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = D_8022C340;
        R(5) = 28;
        R(6) = 4;
        BL(0x800B12A4u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800B12B4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800B12D0 dFontMng_c::getResFontData: calls getResFontIndex__10dFontMng_cFPCc */
static void sys_b12d0(GM_CTX) {
    I2_FN(0x800B12D0u);
    R(0) = ctx->lr;
    BL(0x800B12E0u, hle_getResFontIndex__10dFontMng_cFPCc);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = D_80358848;
    R(3) = R(4) + R(0);
    R(3) = gm_u32(R(3) + 192);
}

/* 0x800B1310 dFontMng_c::getFont: a leaf (its arguments' fields only) */
static void sys_b1310(GM_CTX) {
    R(0) = ((int32_t)R(3) * 28);
    R(3) = D_80358848;
    R(3) = R(3) + R(0);
}

/* 0x800B1330 dFontMng_c::create: calls AreaLanguageFolder__8dGameComFPCcPc, request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap, fn_8022C3A0 */
static void sys_b1330(GM_CTX) {
    I2_FN(0x800B1330u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 160);
    R(6) = 0x802F0000u;
    { uint32_t ea_ = R(6) + 2448; R(5) = gm_u32(ea_); R(6) = ea_; }
    NV_R(26, R(3));
    R(4) = gm_u32(R(6) + 4);
    NV_R(31, D_80358848);
    R(3) = gm_u32(R(6) + 8);
    NV_R(28, R(31));
    R(0) = gm_u32(R(6) + 12);
    NV_R(30, (f + 8));
    gm_set_u32(f + 8, R(5));
    NV_R(29, R(31) + 112);
    NV_R(27, 0);
    gm_set_u32(f + 12, R(4));
    gm_set_u32(f + 16, R(3));
    gm_set_u32(f + 20, R(0));
    for (;;) {
        R(0) = gm_u32(R(31) + 192);
        if (!(CMPS(R(0), 0) != 0 || (R(3) = gm_u32(R(30) + 0), CMPS(R(3), 0) == 0))) {
            R(4) = (f + 24);
            BL(0x800B13A4u, AreaLanguageFolder__8dGameComFPCcPc_800B4650);
            R(3) = R(29);
            R(6) = R(26);
            R(4) = (f + 24);
            R(5) = 0;
            BL(0x800B13B8u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
            CMPS(R(3), 0);
            R(4) = R(3);
            if (CR_BIT(ctx, 2)) break;
            gm_set_u32(R(31) + 192, R(3));
            R(3) = R(28);
            BL(0x800B13D8u, hle_fn_8022C3A0);
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        CMPS(R(27), 4);
        NV_R(29, R(29) + 20);
        NV_R(28, R(28) + 28);
        NV_R(31, R(31) + 4);
        if (CR_BIT(ctx, 0)) { GM_LOOP(); continue; }
        R(3) = 1;
        R(11) = (f + 160);
        return;
    }
    R(3) = 0;
    R(11) = (f + 160);
}

/* 0x800B1410 dFontMng_c::getResFontIndex: calls strcmp */
static void sys_b1410(GM_CTX) {
    I2_FN(0x800B1410u);
    R(0) = ctx->lr;
    NV_R(31, D_80315038);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = rotl32(R(30), 2) & 0x3FCu;
        R(4) = gm_u32(R(31) + R(0));
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(29);
            BL(0x800B1450u, hle_strcmp);
            if (CMPS(R(3), 0) == 0) break;
        }
        NV_R(30, R(30) + 1);
        if (CMPU(R(30), 0x4u) < 0) { GM_LOOP(); continue; }
        R(3) = 0;
        return;
    }
    R(3) = R(30);
}

/* 0x800B1490: calls fn_800B11D0, __register_global_object */
static void sys_b1490(GM_CTX) {
    I2_FN(0x800B1490u);
    R(0) = ctx->lr;
    NV_R(31, GM_HA(D_80358848));
    R(3) = D_80358848;
    BL(0x800B14ACu, hle_fn_800B11D0);
    R(3) = R(31) + -30648;
    R(4) = D_800B1250;
    R(5) = D_80358838;
    BL(0x800B14C4u, __register_global_object_802DC780);
}

/* ==== 0x800B58C0-0x800B80E0: dGameKey_c / dGameKeyCore_c (the Wii Remotes' buttons, accelerometer and shake as the game reads them) and dGraph_c (the painter) ==== */

/* 0x800B58C0: calls __destroy_arr */
static void sys_b58c0(GM_CTX) {
    R(3) = D_803155D8;
    R(5) = 36;
    R(4) = D_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x800B58E0 dGameKey_c::createInstance: calls fn_8016E4F0, __nw__FUl, fn_800B5930 */
static void sys_b58e0(GM_CTX) {
    I2_FN(0x800B58E0u);
    R(0) = ctx->lr;
    BL(0x800B58F4u, hle_fn_8016E4F0);
    NV_R(31, R(3));
    R(3) = 20;
    BL(0x800B5900u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800B590Cu, hle_fn_800B5930);
    }
    R(3) = R(31);
    BL(0x800B5914u, hle_fn_8016E4F0);
}

/* 0x800B5930: calls __nw__FUl, fn_800B5B00; uses DGAMEKEY_C_M_INSTANCE */
static void sys_b5930(GM_CTX) {
    I2_FN(0x800B5930u);
    R(0) = ctx->lr;
    R(4) = D_80315600;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    gm_set_u32(R(3) + 0, R(4));
    for (;;) {
        R(3) = 148;
        BL(0x800B5968u, __nw__FUl_802B9210);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30);
            BL(0x800B5978u, hle_fn_800B5B00);
        }
        NV_R(30, R(30) + 1);
        { uint32_t ea_ = R(31) + 4; st32(base, ea_, R(3)); R(31) = ea_; }
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    gm_set_u32(DGAMEKEY_C_M_INSTANCE, R(29));
    R(3) = R(29);
}

/* 0x800B59B0: calls __dl__FPv; virtual calls; uses DGAMEKEY_C_M_INSTANCE */
static void sys_b59b0(GM_CTX) {
    I2_FN(0x800B59B0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(28));
        R(4) = D_80315600;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(R(31) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                BLCTR(0x800B5A10u);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        CMPS(R(29), 0);
        R(0) = 0;
        gm_set_u32(DGAMEKEY_C_M_INSTANCE, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x800B5A38u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(28);
}

/* 0x800B5A60: calls fn_800B5B90 */
static void sys_b5a60(GM_CTX) {
    I2_FN(0x800B5A60u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 4);
        BL(0x800B5A84u, hle_fn_800B5B90);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800B5AB0 dGameKey_c::read: calls fn_800B5C60 */
static void sys_b5ab0(GM_CTX) {
    I2_FN(0x800B5AB0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 4);
        BL(0x800B5AD4u, hle_fn_800B5C60);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x800B5B00: calls fn_800B5B90 */
static void sys_b5b00(GM_CTX) {
    I2_FN(0x800B5B00u);
    R(0) = ctx->lr;
    R(0) = 0;
    R(5) = D_80315610;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    BL(0x800B5B30u, hle_fn_800B5B90);
    R(3) = R(31);
}

/* 0x800B5B50: calls __dl__FPv */
static void sys_b5b50(GM_CTX) {
    I2_FN(0x800B5B50u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800B5B78u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800B5B90: a leaf (its arguments' fields only) */
static void sys_b5b90(GM_CTX) {
    LFS(2, F_0_C5B0);
    R(5) = 0;
    LFS(0, F_1);
    R(4) = 16;
    LFS(1, F_M1);
    R(0) = 8;
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 20, R(5));
    gm_set_u32(R(3) + 28, R(5));
    gm_set_u32(R(3) + 32, R(5));
    gm_set_u32(R(3) + 36, R(5));
    gm_set_u32(R(3) + 40, R(4));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(3) + 48, R(5));
    STFS(R(3) + 52, 2);
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 2);
    STFS(R(3) + 76, 0);
    STFS(R(3) + 80, 2);
    STFS(R(3) + 92, 2);
    STFS(R(3) + 96, 2);
    STFS(R(3) + 108, 2);
    STFS(R(3) + 112, 2);
    STFS(R(3) + 116, 0);
    STFS(R(3) + 120, 2);
    STFS(R(3) + 132, 0);
    gm_set_u8(R(3) + 146, R(5));
    gm_set_u8(R(3) + 144, R(5));
    gm_set_u8(R(3) + 145, R(5));
    gm_set_u8(R(3) + 140, R(5));
    gm_set_u8(R(3) + 141, R(5));
    gm_set_u16(R(3) + 142, R(5));
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 24, R(5));
    STFS(R(3) + 64, 2);
    STFS(R(3) + 68, 1);
    STFS(R(3) + 72, 2);
    STFS(R(3) + 84, 0);
    STFS(R(3) + 88, 2);
    STFS(R(3) + 100, 2);
    STFS(R(3) + 104, 2);
    STFS(R(3) + 124, 0);
    STFS(R(3) + 128, 2);
    STFS(R(3) + 136, 0);
}

/* 0x800B5C50 dGameKeyCore_c::getAccVerticalAngleX: a leaf (its arguments' fields only) */
static void sys_b5c50(GM_CTX) {
    R(0) = gm_u16(R(3) + 142);
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
}

/* 0x800B5C60: calls fn_800B6080, fn_800B61A0, fn_802E8868, fn_800B6250; uses DREMOCONMNG_C_M_INSTANCE, MPAD_G_CORE */
static void sys_b5c60(GM_CTX) {
    I2_FN(0x800B5C60u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = D_803741D0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 12);
    R(5) = gm_u32(R(3) + 20);
    LFS(9, R(3) + 52);
    LFS(8, R(3) + 56);
    LFS(7, R(3) + 60);
    LFS(6, R(3) + 76);
    LFS(5, R(3) + 80);
    LFS(4, R(3) + 92);
    LFS(3, R(3) + 96);
    LFS(2, R(3) + 116);
    LFS(1, R(3) + 120);
    LFS(0, R(3) + 132);
    R(6) = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 16, R(0));
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + 24, R(5));
    STFS(R(3) + 64, 9);
    STFS(R(3) + 68, 8);
    STFS(R(3) + 72, 7);
    STFS(R(3) + 84, 6);
    STFS(R(3) + 88, 5);
    STFS(R(3) + 100, 4);
    STFS(R(3) + 104, 3);
    STFS(R(3) + 124, 2);
    STFS(R(3) + 128, 1);
    STFS(R(3) + 136, 0);
    R(4) = gm_u32(R(4) + R(0));
    if (CMPS(R(4), 0) == 0) {
        R(4) = gm_u32(DREMOCONMNG_C_M_INSTANCE);
        R(4) = R(4) + 4;
        R(4) = gm_u32(R(4) + R(0));
        R(0) = gm_u32(R(4) + 16);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(0) = 1;
                gm_set_u32(R(3) + 8, R(0));
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(3) + 8, R(0));
        }
        R(0) = gm_u32(R(3) + 4);
        R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = MPAD_G_CORE;
        R(5) = gm_u32(R(6) + R(7));
        R(8) = ((int32_t)R(0) * 24);
        R(4) = D_80377CA8;
        R(0) = gm_u32(R(5) + 24);
        R(4) = R(4) + R(8);
        R(0) = R(0) & 0x7FFFFFFFu;
        gm_set_u32(R(3) + 12, R(0));
        R(5) = gm_u32(R(6) + R(7));
        LFS(0, R(5) + 44);
        LFS(1, R(5) + 40);
        LFS(2, R(5) + 36);
        STFS(R(3) + 52, 2);
        STFS(R(3) + 56, 1);
        STFS(R(3) + 60, 0);
        R(5) = gm_u32(R(6) + R(7));
        STFS(f + 72, 2);
        LFS(4, R(5) + 112);
        LFS(3, R(5) + 108);
        STFS(R(3) + 76, 3);
        STFS(R(3) + 80, 4);
        LFS(6, R(4) + 12);
        LFS(5, R(4) + 8);
        STFS(R(3) + 92, 5);
        STFS(R(3) + 96, 6);
        LFS(8, R(4) + 20);
        LFS(7, R(4) + 16);
        STFS(f + 76, 1);
        STFS(f + 80, 0);
        STFS(f + 84, 2);
        STFS(f + 88, 1);
        STFS(f + 92, 0);
        STFS(f + 40, 3);
        STFS(f + 44, 4);
        STFS(f + 32, 5);
        STFS(f + 36, 6);
        STFS(f + 24, 7);
        STFS(f + 28, 8);
        STFS(R(3) + 108, 7);
        STFS(R(3) + 112, 8);
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 8, R(0));
        R(0) = gm_u32(R(4) + 100);
        R(0) = R(0) & 0x10000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(4) + 112);
            gm_set_u32(R(3) + 16, R(0));
        }
        R(0) = gm_u32(R(4) + 108);
        gm_set_u32(R(3) + 12, R(0));
        LFS(2, R(4) + 128);
        LFS(1, R(4) + 124);
        LFS(0, R(4) + 120);
        STFS(R(3) + 52, 0);
        STFS(R(3) + 56, 1);
        STFS(R(3) + 60, 2);
        LFS(4, R(4) + 136);
        LFS(3, R(4) + 132);
        STFS(R(3) + 76, 3);
        STFS(R(3) + 80, 4);
        LFS(6, R(4) + 144);
        LFS(5, R(4) + 140);
        STFS(R(3) + 92, 5);
        STFS(R(3) + 96, 6);
        LFS(8, R(4) + 152);
        LFS(7, R(4) + 148);
        STFS(f + 96, 0);
        STFS(f + 100, 1);
        STFS(f + 104, 2);
        STFS(f + 64, 3);
        STFS(f + 68, 4);
        STFS(f + 56, 5);
        STFS(f + 60, 6);
        STFS(f + 48, 7);
        STFS(f + 52, 8);
        STFS(R(3) + 108, 7);
        STFS(R(3) + 112, 8);
    }
    R(0) = gm_u32(R(3) + 4);
    R(5) = MPAD_G_CORE;
    R(4) = gm_u32(R(31) + 16);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(5) + R(0));
    LFS(1, R(5) + 80);
    LFS(0, R(5) + 76);
    STFS(f + 8, 0);
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    STFS(f + 20, 1);
    STFS(R(3) + 116, 0);
    STFS(R(3) + 120, 1);
    R(3) = R(31);
    BL(0x800B5EA8u, hle_fn_800B6080);
    gm_set_u32(R(31) + 24, R(3));
    R(3) = R(31);
    R(4) = gm_u32(R(31) + 12);
    BL(0x800B5EB8u, hle_fn_800B6080);
    R(5) = gm_u32(R(31) + 8);
    R(4) = gm_u32(R(31) + 24);
    R(0) = R(5) + -1;
    gm_set_u32(R(31) + 20, R(3));
    R(4) = R(3) ^R(4);
    R(3) = R(3) &R(4);
    CMPU(R(0), 0x1u);
    gm_set_u32(R(31) + 28, R(3));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, R(31) + 52);
        LFS(0, R(31) + 60);
        LFS(1, R(31) + 56);
        STFS(f + 108, 0);
        STFS(f + 112, 1);
        STFS(f + 116, 2);
        STFS(R(31) + 52, 0);
        STFS(R(31) + 56, 1);
        STFS(R(31) + 60, 2);
    }
    R(0) = 2;
    R(3) = 0;
    gm_set_u32(R(31) + 32, R(3));
    R(6) = 0;
    R(4) = 1;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(31) + 28);
        { uint32_t s_ = R(6) & 63; R(5) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(0) &R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 20);
            R(0) = R(0) &R(5);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 36);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 32);
                    R(0) = gm_u32(R(31) + 44);
                    R(3) = R(3) |R(5);
                    gm_set_u32(R(31) + 32, R(3));
                    gm_set_u32(R(31) + 36, R(0));
                } else {
                    R(0) = R(3) + -1;
                    gm_set_u32(R(31) + 36, R(0));
                }
            }
        } else {
            R(3) = gm_u32(R(31) + 32);
            R(0) = gm_u32(R(31) + 40);
            R(3) = R(3) |R(5);
            gm_set_u32(R(31) + 32, R(3));
            gm_set_u32(R(31) + 36, R(0));
        }
        R(6) = R(6) + 1;
        R(0) = gm_u32(R(31) + 28);
        { uint32_t s_ = R(6) & 63; R(5) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(0) &R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 20);
            R(0) = R(0) &R(5);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 36);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 32);
                    R(0) = gm_u32(R(31) + 44);
                    R(3) = R(3) |R(5);
                    gm_set_u32(R(31) + 32, R(3));
                    gm_set_u32(R(31) + 36, R(0));
                } else {
                    R(0) = R(3) + -1;
                    gm_set_u32(R(31) + 36, R(0));
                }
            }
        } else {
            R(3) = gm_u32(R(31) + 32);
            R(0) = gm_u32(R(31) + 40);
            R(3) = R(3) |R(5);
            gm_set_u32(R(31) + 32, R(3));
            gm_set_u32(R(31) + 36, R(0));
        }
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x800B5FECu, hle_fn_800B61A0);
    LFS(1, R(31) + 52);
    LFS(0, R(31) + 56);
    FS(1, F(1) * F(1));
    LFS(2, R(31) + 60);
    FS(0, F(0) * F(0));
    FS(2, F(2) * F(2));
    FS(0, F(1) + F(0));
    FS(1, F(2) + F(0));
    BL(0x800B6010u, hle_fn_802E8868);
    F(1) = frsp(F(1));
    LFS(0, F_1_2);
    STFS(R(31) + 132, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_1);
        STFS(R(31) + 132, 0);
    }
    R(3) = R(31);
    BL(0x800B6034u, hle_fn_800B6250);
    R(4) = gm_u32(R(31) + 48);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(31) + 28);
        R(0) = 0;
        gm_set_u32(R(31) + 48, R(0));
        R(0) = R(3) |R(4);
        gm_set_u32(R(31) + 28, R(0));
    }
    R(3) = gm_u8(R(31) + 141);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 140, R(3));
        gm_set_u8(R(31) + 141, R(0));
    }
}

/* 0x800B6080: a leaf (its arguments' fields only) */
static void sys_b6080(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) < 0 || CMPS(R(0), 2) > 0) {
        R(5) = R(4);
    } else {
        R(0) = R(4) & 0x40000u;
        R(5) = R(4) & 0x9010u;
        CR0(ctx, R(5));
        if (!(!(CMPS(R(0), 0) != 0 || (R(0) = R(4) & 0x80000u, CR0(ctx, R(0)), !CR_BIT(ctx, 2)) || (R(0) = R(4) & 0x20000u, CR0(ctx, R(0)), !CR_BIT(ctx, 2))) && (R(0) = R(4) & 0x10000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
            R(4) = R(4) & 0xFFFFFFF0u;
        }
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2) && (R(0) = R(4) & 0x40000u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
            R(0) = R(4) & 0x2u;
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) && (R(0) = R(4) & 0x80000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
                R(5) = R(5) | 0x4u;
            }
        } else {
            R(5) = R(5) | 0x8u;
        }
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2) && (R(0) = R(4) & 0x20000u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) && (R(0) = R(4) & 0x10000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
                R(5) = R(5) | 0x2u;
            }
        } else {
            R(5) = R(5) | 0x1u;
        }
        R(0) = R(4) & 0x4000u;
        CR0(ctx, R(0));
        if (!(!(!CR_BIT(ctx, 2) || (R(0) = R(4) & 0x200u, CR0(ctx, R(0)), !CR_BIT(ctx, 2))) && (R(0) = R(4) & 0x100u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
            R(5) = R(5) | 0x800u;
        }
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 1) != 0) {
            R(0) = R(4) & 0x800u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) | 0x600u;
            }
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) && (R(0) = R(4) & 0x2000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
                R(5) = R(5) | 0x100u;
            }
        } else {
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) | 0x600u;
            }
            R(0) = R(4) & 0x2000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) | 0x2200u;
            }
            R(0) = R(4) & 0x800u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) | 0x100u;
            }
        }
    }
    R(3) = R(5);
}

/* 0x800B61A0: calls fn_8015F200 */
static void sys_b61a0(GM_CTX) {
    I2_FN(0x800B61A0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = D_803741D0;
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(3) + 60);
            R(5) = 10;
            LFS(0, F_16384);
            R(6) = 4096;
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            R(7) = 0;
            R(3) = R(3) + 142;
            FS(0, F(0) * F(1));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            STFD(f + 8, 0);
            R(0) = gm_u32(f + 12);
            R(4) = (int16_t)R(0);
            BL(0x800B6234u, hle_fn_8015F200);
        } else {
            LFS(1, F_16384);
            LFS(0, R(3) + 80);
            FS(0, F(1) * F(0));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            STFD(f + 8, 0);
            R(0) = gm_u32(f + 12);
            gm_set_u16(R(3) + 142, R(0));
        }
    } else {
        R(0) = gm_u16(R(4) + 156);
        gm_set_u16(R(3) + 142, R(0));
    }
}

/* 0x800B6250: a leaf (its arguments' fields only) */
static void sys_b6250(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(4) = D_803741D0;
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 100);
        R(0) = rotl32(R(0), 3) & 0x1u;
        gm_set_u8(R(3) + 140, R(0));
        return;
    }
    R(4) = gm_u8(R(3) + 146);
    R(0) = (int8_t)R(4);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + -1;
        R(0) = 0;
        gm_set_u8(R(3) + 146, R(4));
        gm_set_u8(R(3) + 140, R(0));
        return;
    }
    LFS(1, R(3) + 56);
    LFS(0, R(3) + 68);
    LFS(3, R(3) + 52);
    FS(4, F(1) - F(0));
    LFS(2, R(3) + 64);
    LFS(1, R(3) + 60);
    LFS(0, R(3) + 72);
    FS(2, F(3) - F(2));
    ctx->f[4].u = ctx->f[4].u & ~0x8000000000000000ull;
    FS(1, F(1) - F(0));
    LFS(0, F_0_28);
    ctx->f[3].u = ctx->f[2].u & ~0x8000000000000000ull;
    STFS(f + 12, 4);
    F(2) = frsp(F(4));
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    STFS(f + 8, 3);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(f + 16, 1);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 144);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(3) + 145);
            R(0) = R(4) + 1;
            gm_set_u8(R(3) + 145, R(0));
            R(0) = R(0) & 0xFFu;
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), 3) >= 0) {
                R(0) = 0;
                gm_set_u8(R(3) + 145, R(0));
                gm_set_u8(R(3) + 144, R(0));
            }
        }
        R(0) = 0;
        gm_set_u8(R(3) + 140, R(0));
        return;
    }
    R(4) = gm_u8(R(3) + 144);
    R(0) = R(4) + 1;
    gm_set_u8(R(3) + 144, R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), 4) < 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 140, R(0));
        return;
    }
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 1)) {
        F(0) = frsp(F(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 0;
            gm_set_u8(R(3) + 140, R(0));
            return;
        }
    }
    R(5) = 5;
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(3) + 146, R(5));
    gm_set_u8(R(3) + 144, R(4));
    gm_set_u8(R(3) + 140, R(0));
}

/* 0x800B63A0: calls fn_800B6080; uses DREMOCONMNG_C_M_INSTANCE, MPAD_G_CORE */
static void sys_b63a0(GM_CTX) {
    I2_FN(0x800B63A0u);
    R(0) = ctx->lr;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(5) = gm_u32(DREMOCONMNG_C_M_INSTANCE);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(31, gm_u32(R(3) + 8));
    R(4) = R(5) + 4;
    R(4) = gm_u32(R(4) + R(0));
    R(0) = gm_u32(R(4) + 16);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 8, R(0));
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 8, R(0));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = MPAD_G_CORE;
    R(3) = R(29);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    R(4) = gm_u32(R(4) + 28);
    BL(0x800B6420u, hle_fn_800B6080);
    R(3) = R(3) &R(30);
    gm_set_u32(R(29) + 8, R(31));
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800B6450: uses DGRAPH_C_MS_INSTANCE */
static void sys_b6450(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(DGRAPH_C_MS_INSTANCE, R(3));
}

/* 0x800B6460 dGraph_c::create: calls fn_80007520, fn_800C0AE0, fn_80163180, fn_80006C50, __nw__FUlPQ23EGG4Heapi, fn_800B6450 */
static void sys_b6460(GM_CTX) {
    I2_FN(0x800B6460u);
    R(0) = ctx->lr;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800B6488u, fn_80007520);
    BL(0x800B648Cu, fn_800C0AE0);
    R(3) = R(30);
    R(4) = 0x100000u;
    BL(0x800B6498u, fn_80163180);
    R(3) = R(31);
    R(4) = 0x300000u;
    BL(0x800B64A4u, fn_80006C50);
    R(4) = R(29);
    R(3) = 4;
    R(5) = 4;
    BL(0x800B64B4u, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800B64C0u, hle_fn_800B6450);
    }
}

/* 0x800B64E0 dGraph_c::painter: calls RenderAllLayouts__Fv; virtual calls */
static void sys_b64e0(GM_CTX) {
    I2_FN(0x800B64E0u);
    R(0) = ctx->lr;
    R(12) = gm_u32(R(3) + 0);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        BLCTR(0x800B6500u);
    }
    BL(0x800B6504u, hle_RenderAllLayouts__Fv);
}

/* 0x800B6520: a leaf (its arguments' fields only) */
static void sys_b6520(GM_CTX) {
    { uint32_t ea_ = R(3) + 8; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800B6530: calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, PSMTXConcat, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ...; virtual calls */
static void sys_b6530(GM_CTX) {
    I2_FN(0x800B6530u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(5) = 1;
    NV_R(31, R(4));
    R(4) = (f + 20);
    NV_R(30, R(3));
    LFS(0, R(3) + 136);
    LFS(1, R(3) + 132);
    LFS(2, R(3) + 128);
    STFS(f + 28, 2);
    STFS(f + 32, 1);
    STFS(f + 36, 0);
    R(0) = gm_s16(R(3) + 140);
    gm_set_u16(f + 20, R(0));
    R(0) = gm_s16(R(3) + 142);
    gm_set_u16(f + 22, R(0));
    R(0) = gm_s16(R(3) + 144);
    R(3) = (f + 28);
    gm_set_u16(f + 24, R(0));
    BL(0x800B658Cu, hle_fn_80064AF0);
    LFS(3, f + 36);
    R(3) = (f + 136);
    LFS(2, f + 32);
    LFS(1, f + 28);
    BL(0x800B65A0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(f + 22);
    R(3) = (f + 136);
    gm_set_u16(f + 16, R(0));
    R(4) = (f + 16);
    BL(0x800B65B4u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(f + 20);
    R(3) = (f + 136);
    gm_set_u16(f + 12, R(0));
    R(4) = (f + 12);
    BL(0x800B65C8u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_C5CC);
    R(3) = (f + 88);
    LFS(2, F_10_C5D0);
    FMR(3, 1);
    BL(0x800B65DCu, PSMTXTrans_801C0BD0);
    R(3) = (f + 136);
    R(4) = (f + 88);
    R(5) = R(3);
    BL(0x800B65ECu, PSMTXConcat_801C0540);
    R(0) = gm_u16(f + 24);
    R(3) = (f + 136);
    gm_set_u16(f + 8, R(0));
    R(4) = (f + 8);
    BL(0x800B6600u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_C5CC);
    R(3) = (f + 40);
    LFS(2, F_M10);
    FMR(3, 1);
    BL(0x800B6614u, PSMTXTrans_801C0BD0);
    R(3) = (f + 136);
    R(4) = (f + 40);
    R(5) = R(3);
    BL(0x800B6624u, PSMTXConcat_801C0540);
    R(3) = R(30) + 8;
    R(4) = (f + 136);
    BL(0x800B6630u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = R(31);
    R(3) = R(30) + 8;
    BL(0x800B663Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 8;
    R(4) = 0;
    BL(0x800B6648u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 72);
    ctx->ctr = R(12);
    BLCTR(0x800B665Cu);
}

/* 0x800B6680: a leaf (its arguments' fields only) */
static void sys_b6680(GM_CTX) {

}

/* 0x800B6690: calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c */
static void sys_b6690(GM_CTX) {
    I2_FN(0x800B6690u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(1, F_8);
    R(4) = GM_HA(D_80315620);
    R(5) = (f + 8);
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + 132);
    LFS(2, R(3) + 128);
    R(3) = D_80315620;
    FS(1, F(1) + F(0));
    LFS(0, F_5500);
    STFS(f + 8, 2);
    R(4) = 0;
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    BL(0x800B66D8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x800B66F0: calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void sys_b66f0(GM_CTX) {
    I2_FN(0x800B66F0u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    R(5) = R(31);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 548);
    R(3) = R(3) + 196;
    BL(0x800B671Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 196;
    BL(0x800B6724u, hle_ActivePhysics_AddToList);
    LFS(3, R(31) + 0);
    R(0) = 0;
    LFS(2, R(31) + 4);
    LFS(1, R(30) + 128);
    LFS(0, R(30) + 132);
    gm_set_u8(R(30) + 354, R(0));
    FS(4, F(1) + F(3));
    R(3) = gm_u32(R(30) + 548);
    FS(5, F(0) + F(2));
    gm_set_u32(R(30) + 220, R(0));
    STFS(R(30) + 532, 3);
    STFS(R(30) + 536, 2);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 172);
    FS(1, F(5) - F(1));
    FS(0, F(4) - F(0));
    STFS(R(30) + 228, 1);
    STFS(R(30) + 224, 0);
}

/* 0x800B6790: calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void sys_b6790(GM_CTX) {
    I2_FN(0x800B6790u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    R(5) = R(31);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 548);
    R(3) = R(3) + 360;
    BL(0x800B67BCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 360;
    BL(0x800B67C4u, hle_ActivePhysics_AddToList);
    LFS(3, R(31) + 0);
    R(0) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(30) + 128);
    LFS(0, R(30) + 132);
    gm_set_u8(R(30) + 518, R(0));
    FS(4, F(1) + F(3));
    R(3) = gm_u32(R(30) + 548);
    FS(5, F(0) + F(2));
    gm_set_u32(R(30) + 384, R(0));
    STFS(R(30) + 540, 3);
    STFS(R(30) + 544, 2);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 172);
    FS(1, F(5) - F(1));
    FS(0, F(4) - F(0));
    STFS(R(30) + 392, 1);
    STFS(R(30) + 388, 0);
}

/* 0x800B6830: calls PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXMultVec */
static void sys_b6830(GM_CTX) {
    I2_FN(0x800B6830u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(3, R(4) + 8);
    LFS(2, R(4) + 4);
    FMR(31, 1);
    LFS(1, R(4) + 0);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = (f + 40);
    BL(0x800B6874u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + 2);
    R(3) = (f + 40);
    gm_set_u16(f + 8, R(0));
    R(4) = (f + 8);
    BL(0x800B6888u, hle_applyRotationY__4mMtxFPs);
    LFS(0, F_0_5);
    R(3) = (f + 40);
    LFS(1, F_0_C5CC);
    R(4) = (f + 24);
    FS(0, F(0) * F(31));
    STFS(f + 24, 1);
    R(5) = R(29) + 172;
    STFS(f + 28, 1);
    STFS(f + 32, 0);
    BL(0x800B68B0u, PSMTXMultVec_801C1160);
    LFS(0, F_M0_5);
    R(3) = (f + 40);
    LFS(1, F_0_C5CC);
    R(4) = (f + 12);
    FS(0, F(0) * F(31));
    STFS(f + 12, 1);
    R(5) = R(29) + 184;
    STFS(f + 16, 1);
    STFS(f + 20, 0);
    BL(0x800B68D8u, PSMTXMultVec_801C1160);
    LFS(2, R(30) + 0);
    LFS(1, R(30) + 4);
    LFS(0, R(30) + 8);
    R(4) = gm_s16(R(31) + 0);
    R(3) = gm_s16(R(31) + 2);
    R(0) = gm_s16(R(31) + 4);
    STFS(R(29) + 128, 2);
    STFS(R(29) + 132, 1);
    STFS(R(29) + 136, 0);
    gm_set_u16(R(29) + 140, R(4));
    gm_set_u16(R(29) + 142, R(3));
    gm_set_u16(R(29) + 144, R(0));
}

/* 0x800B6930: calls fn_801611C0 */
static void sys_b6930(GM_CTX) {
    I2_FN(0x800B6930u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    LFS(2, R(3) + 192);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 184);
    FS(2, F(2) - F(0));
    LFS(0, R(3) + 172);
    LFS(3, R(3) + 188);
    FS(1, F(1) - F(0));
    LFS(0, R(3) + 176);
    STFS(f + 16, 2);
    FS(0, F(3) - F(0));
    STFS(f + 8, 1);
    STFS(f + 12, 0);
    BL(0x800B6978u, hle_fn_801611C0);
    LFS(3, R(31) + 172);
    R(0) = 0;
    LFS(2, R(31) + 184);
    R(3) = (int16_t)R(3);
    LFS(1, R(31) + 176);
    R(3) = R(3) + 0x10000u;
    LFS(0, R(31) + 188);
    FS(3, F(3) + F(2));
    LFS(4, F_0_5);
    R(3) = R(3) + -32768;
    FS(2, F(1) + F(0));
    LFS(1, R(31) + 180);
    LFS(0, R(31) + 192);
    FS(3, F(4) * F(3));
    gm_set_u16(R(31) + 142, R(3));
    FS(0, F(1) + F(0));
    FS(1, F(4) * F(2));
    gm_set_u16(R(31) + 140, R(0));
    FS(0, F(4) * F(0));
    gm_set_u16(R(31) + 144, R(0));
    STFS(R(31) + 128, 3);
    STFS(R(31) + 132, 1);
    STFS(R(31) + 136, 0);
}

/* 0x800B69F0: calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void sys_b69f0(GM_CTX) {
    I2_FN(0x800B69F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 1);
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x800B6A18u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 8, R(3));
    R(3) = R(31) + 72;
    R(4) = R(31) + 8;
    R(5) = (f + 8);
    R(6) = 0;
    BL(0x800B6A30u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FMR(1, 31);
    R(3) = R(31) + 8;
    R(4) = R(31) + 72;
    BL(0x800B6A40u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_C5E8);
    R(3) = R(31) + 72;
    BL(0x800B6A4Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x800B6A70: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b6a70(GM_CTX) {
    R(3) = R(3) + 72;
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800B6A80: calls SmoothRotation__FPsss */
static void sys_b6a80(GM_CTX) {
    I2_FN(0x800B6A80u);
    R(0) = ctx->lr;
    LFS(1, F_0_1875);
    LFS(0, F_M5);
    LFS(2, R(3) + 152);
    FS(1, F(2) - F(1));
    STFS(R(3) + 152, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 152, 0);
    }
    LFS(1, R(3) + 132);
    NV_R(31, 0);
    LFS(0, R(3) + 152);
    LFS(2, R(3) + 128);
    FS(3, F(1) + F(0));
    LFS(0, R(3) + 148);
    LFS(1, R(3) + 164);
    FS(4, F(2) + F(0));
    LFS(2, R(3) + 136);
    LFS(0, R(3) + 156);
    cr_fcmp(ctx, 0, F(3), F(1));
    STFS(R(3) + 128, 4);
    FS(0, F(2) + F(0));
    STFS(R(3) + 132, 3);
    STFS(R(3) + 136, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_C5CC);
        NV_R(31, 1);
        STFS(R(3) + 152, 0);
        STFS(R(3) + 132, 1);
    }
    R(4) = -32768;
    R(5) = 2048;
    R(3) = R(3) + 144;
    BL(0x800B6B14u, hle_SmoothRotation__FPsss);
    if (CMPS(R(31), 0) == 0 || CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x800B6B50: calls SmoothRotation__FPsss */
static void sys_b6b50(GM_CTX) {
    I2_FN(0x800B6B50u);
    R(0) = ctx->lr;
    LFS(1, F_0_1875);
    LFS(0, F_M5);
    LFS(2, R(3) + 152);
    FS(1, F(2) - F(1));
    STFS(R(3) + 152, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 152, 0);
    }
    LFS(1, R(3) + 128);
    R(4) = -32768;
    LFS(0, R(3) + 148);
    R(5) = 2048;
    LFS(3, R(3) + 132);
    FS(4, F(1) + F(0));
    LFS(2, R(3) + 152);
    LFS(1, R(3) + 136);
    LFS(0, R(3) + 156);
    FS(2, F(3) + F(2));
    STFS(R(3) + 128, 4);
    FS(0, F(1) + F(0));
    STFS(R(3) + 132, 2);
    STFS(R(3) + 136, 0);
    R(3) = R(3) + 144;
    BL(0x800B6BBCu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x800B6BE0: calls SmoothRotation__FPsss */
static void sys_b6be0(GM_CTX) {
    I2_FN(0x800B6BE0u);
    R(0) = ctx->lr;
    R(4) = 0;
    R(5) = 2048;
    R(3) = R(3) + 144;
    BL(0x800B6BFCu, hle_SmoothRotation__FPsss);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800B6C20: calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, GetResAnmVis, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi ...; uses DVDCLASS */
static void sys_b6c20(GM_CTX) {
    I2_FN(0x800B6C20u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, D_80315620);
    NV_R(29, R(4));
    R(4) = R(30) + 40;
    NV_R(28, R(3));
    R(5) = gm_u32(DVDCLASS);
    R(3) = R(5) + 4;
    R(5) = R(30) + 16;
    BL(0x800B6C60u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 4, R(3));
    R(3) = R(28) + 4;
    R(4) = R(30) + 40;
    BL(0x800B6C70u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 24, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 8;
    R(4) = (f + 24);
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x800B6C94u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 8;
    BL(0x800B6C9Cu, hle_sub_80064BD0);
    R(3) = R(28) + 4;
    R(4) = R(30) + 56;
    BL(0x800B6CA8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 16, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = (f + 20);
    gm_set_u32(f + 20, R(31));
    R(5) = (f + 16);
    R(7) = 0;
    BL(0x800B6CC8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 4;
    R(4) = R(30) + 40;
    BL(0x800B6CD4u, hle_GetResAnmVis);
    gm_set_u32(f + 8, R(3));
    R(6) = R(29);
    R(3) = R(28) + 632;
    R(4) = (f + 12);
    gm_set_u32(f + 12, R(31));
    R(5) = (f + 8);
    R(7) = 0;
    BL(0x800B6CF4u, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    R(0) = 1;
    gm_set_u8(R(28) + 684, R(0));
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 8;
    R(4) = R(28) + 632;
    BL(0x800B6D0Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 632;
    BL(0x800B6D18u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 632;
    BL(0x800B6D24u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x800B6D50: calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; uses S_FLOWER_2, S_SKL_ROOT */
static void sys_b6d50(GM_CTX) {
    I2_FN(0x800B6D50u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x800B6D6Cu, hle_fn_80168400);
    gm_set_u32(f + 8, R(3));
    R(3) = (f + 8);
    R(4) = S_FLOWER_2;
    BL(0x800B6D80u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 8;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(4) + 12);
    }
    R(5) = (f + 16);
    BL(0x800B6DA0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = (f + 16);
    R(4) = R(31) + 572;
    BL(0x800B6DACu, hle_fn_8016F130);
    R(3) = (f + 8);
    R(4) = S_SKL_ROOT;
    BL(0x800B6DBCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 8;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(4) + 12);
    }
    R(5) = R(31) + 584;
    BL(0x800B6DDCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x800B6DF0: calls fn_8016F130; virtual calls; uses S_WM_EN_HANASNORT */
static void sys_b6df0(GM_CTX) {
    I2_FN(0x800B6DF0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = (f + 8);
    NV_R(31, R(3));
    R(3) = R(3) + 584;
    BL(0x800B6E10u, hle_fn_8016F130);
    R(12) = gm_u32(R(31) + 688);
    R(3) = R(31) + 688;
    R(6) = (f + 8);
    R(12) = gm_u32(R(12) + 160);
    R(4) = S_WM_EN_HANASNORT;
    R(7) = R(31) + 140;
    R(5) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    BLCTR(0x800B6E3Cu);
}

/* 0x800B6E50: calls fn_800B6830; virtual calls */
static void sys_b6e50(GM_CTX) {
    I2_FN(0x800B6E50u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 1);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 8;
    BLCTR(0x800B6E84u);
    R(6) = gm_u32(R(31) + 548);
    FMR(1, 31);
    R(3) = R(31);
    R(4) = (f + 16);
    LFS(0, R(6) + 180);
    R(5) = (f + 8);
    LFS(2, R(6) + 176);
    LFS(3, R(6) + 172);
    STFS(f + 16, 3);
    STFS(f + 20, 2);
    STFS(f + 24, 0);
    R(0) = gm_s16(R(6) + 256);
    gm_set_u16(f + 8, R(0));
    R(0) = gm_s16(R(6) + 258);
    gm_set_u16(f + 10, R(0));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    R(6) = gm_s16(R(6) + 260);
    gm_set_u16(f + 12, R(6));
    gm_set_u16(f + 10, R(0));
    BL(0x800B6ED4u, hle_fn_800B6830);
}

/* 0x800B6EF0: calls SmoothRotation__FPsss; virtual calls */
static void sys_b6ef0(GM_CTX) {
    I2_FN(0x800B6EF0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 8;
    BLCTR(0x800B6F18u);
    R(6) = gm_u32(R(31) + 548);
    R(4) = D_80429F60;
    R(3) = R(31) + 142;
    R(5) = 512;
    R(0) = gm_u8(R(6) + 840);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = gm_s16(R(4) + R(0));
    BL(0x800B6F38u, hle_SmoothRotation__FPsss);
}

/* 0x800B6F50: calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii ...; uses DVDCLASS */
static void sys_b6f50(GM_CTX) {
    I2_FN(0x800B6F50u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, D_80315620);
    NV_R(29, R(4));
    R(4) = R(30) + 168;
    NV_R(28, R(3));
    R(5) = gm_u32(DVDCLASS);
    R(3) = R(5) + 4;
    R(5) = R(30) + 144;
    BL(0x800B6F90u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(28) + 624);
    R(4) = D_80427B78;
    gm_set_u32(R(28) + 4, R(3));
    R(3) = R(28) + 4;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800B6FACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 28, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 8;
    R(4) = (f + 28);
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x800B6FD0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 8;
    BL(0x800B6FD8u, hle_sub_80064BD0);
    R(3) = R(28) + 4;
    R(4) = R(30) + 56;
    BL(0x800B6FE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 20, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = (f + 24);
    gm_set_u32(f + 24, R(31));
    R(5) = (f + 20);
    R(7) = 0;
    BL(0x800B7004u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 624);
    R(4) = D_80427B80;
    R(3) = R(28) + 4;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800B701Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 572, R(3));
    R(6) = R(29);
    R(4) = (f + 16);
    R(5) = (f + 12);
    gm_set_u32(f + 12, R(3));
    R(3) = R(28) + 576;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(f + 16, R(31));
    BL(0x800B7044u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 572);
    R(3) = R(28) + 576;
    gm_set_u32(f + 8, R(0));
    R(4) = R(28) + 8;
    R(5) = (f + 8);
    R(6) = 0;
    R(7) = 1;
    BL(0x800B7064u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(28) + 576;
    R(4) = 1;
    R(5) = 0;
    BL(0x800B7074u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 8;
    R(4) = R(28) + 576;
    BL(0x800B7084u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 576;
    R(4) = 0;
    BL(0x800B7094u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 576;
    R(4) = 0;
    BL(0x800B70A4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x800B70D0: a leaf (its arguments' fields only) */
static void sys_b70d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 548);
    LFS(1, F_9);
    LFS(0, R(3) + 220);
    FS(1, F(1) * F(0));
}

/* 0x800B70F0: calls PSVECMag, fn_800B6930, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc; virtual calls */
static void sys_b70f0(GM_CTX) {
    I2_FN(0x800B70F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 8;
    BLCTR(0x800B712Cu);
    LFS(7, R(31) + 192);
    R(3) = (f + 24);
    LFS(5, R(31) + 184);
    LFS(1, R(30) + 180);
    LFS(0, R(30) + 172);
    FS(8, F(7) - F(1));
    LFS(6, R(31) + 188);
    FS(10, F(5) - F(0));
    LFS(3, F_M0_7);
    LFS(0, R(30) + 176);
    FS(1, F(3) * F(8));
    FS(9, F(6) - F(0));
    LFS(2, R(30) + 188);
    FS(4, F(3) * F(10));
    LFS(0, R(30) + 192);
    LFS(3, R(30) + 184);
    FS(0, F(0) + F(1));
    FS(2, F(2) + F(9));
    STFS(f + 60, 5);
    FS(3, F(3) + F(4));
    FS(1, F(0) - F(7));
    STFS(f + 64, 6);
    FS(4, F(2) - F(6));
    FS(5, F(3) - F(5));
    STFS(f + 68, 7);
    STFS(f + 48, 10);
    STFS(f + 52, 9);
    STFS(f + 56, 8);
    STFS(f + 36, 3);
    STFS(f + 40, 2);
    STFS(f + 44, 0);
    STFS(f + 24, 5);
    STFS(f + 28, 4);
    STFS(f + 32, 1);
    BL(0x800B71B8u, PSVECMag_801C14C0);
    FS(4, F(31) / F(1));
    LFS(3, f + 60);
    LFS(2, f + 64);
    R(3) = R(30);
    LFS(1, f + 68);
    STFS(R(30) + 172, 3);
    STFS(R(30) + 176, 2);
    STFS(R(30) + 180, 1);
    LFS(0, f + 24);
    FS(0, F(4) * F(0));
    FS(0, F(3) + F(0));
    STFS(R(30) + 184, 0);
    LFS(0, f + 28);
    FS(0, F(4) * F(0));
    FS(0, F(2) + F(0));
    STFS(R(30) + 188, 0);
    LFS(0, f + 32);
    FS(0, F(4) * F(0));
    FS(0, F(1) + F(0));
    STFS(R(30) + 192, 0);
    BL(0x800B720Cu, hle_fn_800B6930);
    LFS(1, F_24);
    R(3) = (f + 12);
    LFS(0, f + 64);
    R(4) = (f + 8);
    LFS(3, R(30) + 136);
    R(6) = 1;
    LFS(2, R(30) + 128);
    FS(0, F(1) + F(0));
    STFS(f + 12, 2);
    R(7) = -1;
    STFS(f + 16, 0);
    STFS(f + 20, 3);
    R(5) = gm_u32(R(30) + 548);
    R(5) = gm_u8(R(5) + 911);
    BL(0x800B7248u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, f + 8);
        STFS(R(30) + 132, 0);
    }
    LFS(0, f + 8);
    STFS(R(30) + 176, 0);
    LFS(0, f + 8);
    STFS(R(30) + 188, 0);
}

/* 0x800B7290: calls SmoothRotation__FPsss, checkWater__5dBc_cFffUcPf, fn_80075560, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, setWaterInWave__5dBg_cFffUc; virtual calls; uses DEFFACTORMNG_C_M_INSTANCE, DAUDIO_G_PSNDOBJMAP, DBG_C_M_BG_P */
static void sys_b7290(GM_CTX) {
    I2_FN(0x800B7290u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 8;
    BLCTR(0x800B72C0u);
    LFS(0, R(30) + 4);
    R(3) = R(31) + 142;
    LFS(1, R(30) + 0);
    R(5) = 592;
    R(7) = gm_s16(R(30) + 10);
    R(8) = gm_s16(R(30) + 8);
    R(6) = gm_s16(R(30) + 12);
    R(0) = R(7) & 0xFFFFu;
    LFS(2, R(31) + 136);
    R(4) = (int16_t)R(0);
    STFS(f + 32, 1);
    STFS(f + 36, 0);
    gm_set_u16(f + 24, R(8));
    gm_set_u16(f + 26, R(7));
    gm_set_u16(f + 28, R(6));
    STFS(f + 52, 1);
    STFS(f + 56, 0);
    STFS(f + 60, 2);
    STFS(R(31) + 128, 1);
    STFS(R(31) + 132, 0);
    STFS(R(31) + 136, 2);
    BL(0x800B7318u, hle_SmoothRotation__FPsss);
    R(4) = gm_s16(R(30) + 24);
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 6) || (R(0) = gm_u32(R(30) + 20), CMPU(R(0), 0x1u) != 0)) {
        R(0) = R(4) & 0xFFFFu;
        R(3) = R(31) + 560;
        R(4) = (int16_t)R(0);
        R(5) = 1024;
        BL(0x800B73C0u, hle_SmoothRotation__FPsss);
    } else {
        if (!CR_BIT(ctx, 4)) {
            LFS(1, R(31) + 564);
            LFS(0, F_182_044);
            FS(0, F(1) * F(0));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            STFD(f + 80, 0);
            R(3) = gm_u32(f + 84);
            R(0) = (int16_t)R(3);
            if (CMPS(R(4), R(0)) > 0) {
                R(4) = R(3);
            }
            R(0) = (int16_t)R(4);
        } else {
            LFS(1, R(31) + 564);
            LFS(0, F_182_044);
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            FS(0, F(1) * F(0));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            STFD(f + 80, 0);
            R(3) = gm_u32(f + 84);
            R(0) = (int16_t)R(3);
            if (CMPS(R(4), R(0)) < 0) {
                R(4) = R(3);
            }
            R(0) = (int16_t)R(4);
        }
        R(0) = R(0) & 0xFFFFu;
        R(3) = R(31) + 560;
        R(4) = (int16_t)R(0);
        R(5) = 1024;
        BL(0x800B73A8u, hle_SmoothRotation__FPsss);
    }
    R(4) = gm_s16(R(31) + 560);
    gm_set_u16(R(31) + 630, R(4));
    R(3) = gm_u32(R(31) + 548);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        R(0) = R(4) - R(0);
        gm_set_u16(R(31) + 630, R(0));
    }
    R(0) = gm_u8(R(31) + 629);
    R(4) = (f + 8);
    gm_set_u8(R(31) + 628, R(0));
    LFS(0, F_0_C5CC);
    STFS(f + 8, 0);
    LFS(1, F_20);
    LFS(0, R(31) + 132);
    R(3) = gm_u32(R(31) + 548);
    FS(2, F(1) + F(0));
    LFS(1, R(31) + 128);
    R(3) = gm_u8(R(3) + 911);
    BL(0x800B7414u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, F_20);
        R(0) = 0;
        LFS(0, R(31) + 132);
        R(4) = (f + 8);
        gm_set_u8(R(31) + 629, R(0));
        R(3) = gm_u32(R(31) + 548);
        FS(2, F(1) + F(0));
        LFS(1, R(31) + 128);
        R(3) = gm_u8(R(3) + 911);
        BL(0x800B7450u, fn_80075560);
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 629, R(0));
    }
    R(3) = gm_u8(R(31) + 629);
    R(0) = gm_u8(R(31) + 628);
    if (CMPU(R(3), R(0)) != 0) {
        LFS(2, f + 8);
        LFS(0, F_0_C5CC);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 128);
            R(4) = (f + 64);
            LFS(1, F_6500);
            R(7) = (f + 40);
            STFS(f + 64, 0);
            R(6) = -1;
            LFS(0, F_1_C5E8);
            STFS(f + 68, 2);
            R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
            STFS(f + 72, 1);
            R(5) = gm_u32(R(31) + 548);
            R(0) = gm_u8(R(5) + 911);
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            STFS(f + 40, 0);
            R(5) = R(0) | 0x6u;
            STFS(f + 44, 0);
            STFS(f + 48, 0);
            BL(0x800B74B8u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = (f + 16);
            R(4) = R(31) + 128;
            BL(0x800B74C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = (f + 16);
            R(4) = 643;
            R(6) = 0;
            BL(0x800B74DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(4) = 6;
            LFS(1, R(31) + 128);
            LFS(2, f + 8);
            BL(0x800B74F0u, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
    R(3) = 1;
}

/* 0x800B7510: calls SmoothRotation__FPsss */
static void sys_b7510(GM_CTX) {
    R(0) = R(4) & 0xFFFFu;
    R(5) = 256;
    R(4) = (int16_t)R(0);
    R(3) = R(3) + 560;
    hle_SmoothRotation__FPsss(ctx, base);
}

/* 0x800B7530: calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, GetResAnmVis, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi ...; uses DVDCLASS */
static void sys_b7530(GM_CTX) {
    I2_FN(0x800B7530u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, D_80315620);
    NV_R(29, R(4));
    R(4) = R(30) + 212;
    NV_R(28, R(3));
    R(5) = gm_u32(DVDCLASS);
    R(3) = R(5) + 4;
    R(5) = R(30) + 184;
    BL(0x800B7570u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 4, R(3));
    R(3) = R(28) + 4;
    R(4) = R(30) + 212;
    BL(0x800B7580u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 28, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 8;
    R(4) = (f + 28);
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x800B75A4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 8;
    BL(0x800B75ACu, hle_sub_80064BD0);
    R(3) = R(28) + 4;
    R(4) = R(30) + 56;
    BL(0x800B75B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 20, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = (f + 24);
    gm_set_u32(f + 24, R(31));
    R(5) = (f + 20);
    R(7) = 0;
    BL(0x800B75D8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 4;
    R(4) = R(30) + 212;
    BL(0x800B75E4u, hle_GetResAnmVis);
    gm_set_u32(f + 12, R(3));
    R(6) = R(29);
    R(3) = R(28) + 632;
    R(4) = (f + 16);
    gm_set_u32(f + 16, R(31));
    R(5) = (f + 12);
    R(7) = 0;
    BL(0x800B7604u, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    R(0) = 1;
    gm_set_u8(R(28) + 684, R(0));
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 8;
    R(4) = R(28) + 632;
    BL(0x800B761Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 632;
    BL(0x800B7628u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 632;
    BL(0x800B7634u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 8;
    R(4) = R(28) + 984;
    BL(0x800B7640u, hle_fn_8016A000);
    gm_set_u32(f + 8, R(31));
    R(3) = (f + 8);
    R(4) = R(30) + 80;
    BL(0x800B7650u, hle_fn_80164F00);
    gm_set_u32(R(28) + 992, R(3));
}

/* 0x800B7680: calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; uses S_WM_EN_BURST_BIG */
static void sys_b7680(GM_CTX) {
    I2_FN(0x800B7680u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(1, F_40);
    R(4) = GM_HA(S_WM_EN_BURST_BIG);
    R(5) = (f + 8);
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + 132);
    LFS(2, R(3) + 128);
    R(3) = S_WM_EN_BURST_BIG;
    FS(1, F(1) + F(0));
    LFS(0, F_5500);
    STFS(f + 8, 2);
    R(4) = 0;
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    BL(0x800B76C8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x800B76E0: calls PSMTXCopy, applyRotationZ__4mMtxFPs */
static void sys_b76e0(GM_CTX) {
    I2_FN(0x800B76E0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(6) + 992);
    if (CMPU(R(0), R(4)) == 0) {
        { uint32_t a_ = (f + 16); R(4) = a_; ctx->xer_ca = R(4) < a_ - 16; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x800B771Cu, PSMTXCopy_801C0500);
        }
        R(5) = gm_u32(R(30) + 4);
        R(3) = (f + 16);
        R(4) = (f + 8);
        R(0) = gm_s16(R(5) + 560);
        gm_set_u16(f + 8, R(0));
        BL(0x800B7734u, hle_applyRotationZ__4mMtxFPs);
        R(4) = gm_u32(R(31) + 0);
        R(3) = (f + 16);
        BL(0x800B7740u, PSMTXCopy_801C0500);
    }
}

/* 0x800B7760: calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii ...; uses DVDCLASS, S_LEG_L1, S_LEG_R1 */
static void sys_b7760(GM_CTX) {
    I2_FN(0x800B7760u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, D_80315620);
    NV_R(29, R(4));
    R(4) = R(30) + 316;
    NV_R(28, R(3));
    R(5) = gm_u32(DVDCLASS);
    R(3) = R(5) + 4;
    R(5) = R(30) + 288;
    BL(0x800B77A0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(28) + 624);
    R(4) = D_80427B88;
    gm_set_u32(R(28) + 4, R(3));
    R(3) = R(28) + 4;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800B77BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 36, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 8;
    R(4) = (f + 36);
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x800B77E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 8;
    BL(0x800B77E8u, hle_sub_80064BD0);
    R(3) = R(28) + 4;
    R(4) = R(30) + 56;
    BL(0x800B77F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(f + 28, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = (f + 32);
    gm_set_u32(f + 32, R(31));
    R(5) = (f + 28);
    R(7) = 0;
    BL(0x800B7814u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 624);
    R(4) = D_80427B90;
    R(3) = R(28) + 4;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800B782Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 572, R(3));
    R(6) = R(29);
    R(4) = (f + 24);
    R(5) = (f + 20);
    gm_set_u32(f + 20, R(3));
    R(3) = R(28) + 576;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(f + 24, R(31));
    BL(0x800B7854u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 572);
    R(3) = R(28) + 576;
    gm_set_u32(f + 16, R(0));
    R(4) = R(28) + 8;
    R(5) = (f + 16);
    R(6) = 0;
    R(7) = 1;
    BL(0x800B7874u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(28) + 576;
    R(4) = 1;
    R(5) = 0;
    BL(0x800B7884u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 8;
    R(4) = R(28) + 576;
    BL(0x800B7894u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 576;
    R(4) = 0;
    BL(0x800B78A4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_C5CC);
    R(3) = R(28) + 576;
    R(4) = 0;
    BL(0x800B78B4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 8;
    R(4) = R(28) + 632;
    BL(0x800B78C0u, hle_fn_8016A000);
    gm_set_u32(f + 12, R(31));
    R(3) = (f + 12);
    R(4) = S_LEG_L1;
    BL(0x800B78D0u, hle_fn_80164F00);
    gm_set_u32(R(28) + 640, R(3));
    R(3) = (f + 8);
    R(4) = S_LEG_R1;
    gm_set_u32(f + 8, R(31));
    BL(0x800B78E4u, hle_fn_80164F00);
    gm_set_u32(R(28) + 644, R(3));
}

/* 0x800B7910: calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; uses S_WM_EN_BURST_BIG */
static void sys_b7910(GM_CTX) {
    I2_FN(0x800B7910u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(1, F_40);
    R(4) = GM_HA(S_WM_EN_BURST_BIG);
    R(5) = (f + 8);
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + 132);
    LFS(2, R(3) + 128);
    R(3) = S_WM_EN_BURST_BIG;
    FS(1, F(1) + F(0));
    LFS(0, F_5500);
    STFS(f + 8, 2);
    R(4) = 0;
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    BL(0x800B7958u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x800B7970: calls PSMTXCopy, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs */
static void sys_b7970(GM_CTX) {
    I2_FN(0x800B7970u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(6) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(6) + 640);
    R(3) = gm_u32(R(6) + 644);
    CMPU(R(0), R(4));
    NV_R(31, gm_s16(R(6) + 630));
    if (!(!CR_BIT(ctx, 2) && CMPU(R(3), R(4)) != 0)) {
        { uint32_t a_ = (f + 16); R(4) = a_; ctx->xer_ca = R(4) < a_ - 16; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x800B79C0u, PSMTXCopy_801C0500);
        }
        R(5) = gm_u32(R(29) + 4);
        R(3) = (f + 16);
        R(4) = (f + 12);
        R(0) = gm_s16(R(5) + 560);
        gm_set_u16(f + 12, R(0));
        BL(0x800B79D8u, hle_applyRotationZ__4mMtxFPs);
        R(0) = rotl32(R(31), 1) & 0x1u;
        R(3) = (f + 16);
        R(0) = R(0) + R(31);
        R(4) = (f + 8);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        gm_set_u16(f + 8, R(0));
        BL(0x800B79F4u, hle_applyRotationY__4mMtxFPs);
        R(4) = gm_u32(R(30) + 0);
        R(3) = (f + 16);
        BL(0x800B7A00u, PSMTXCopy_801C0500);
    }
}

/* 0x800B7A20: a leaf (its arguments' fields only) */
static void sys_b7a20(GM_CTX) {
    LFS(4, F_0_C5CC);
    LFS(3, F_3_5);
    LFS(2, R(3) + 128);
    LFS(1, R(3) + 132);
    LFS(0, R(3) + 136);
    STFS(R(3) + 148, 4);
    STFS(R(3) + 152, 3);
    STFS(R(3) + 156, 4);
    STFS(R(3) + 160, 2);
    STFS(R(3) + 164, 1);
    STFS(R(3) + 168, 0);
}

/* 0x800B7A50: a leaf (its arguments' fields only) */
static void sys_b7a50(GM_CTX) {
    LFS(4, F_0_C5CC);
    LFS(3, F_3_5);
    LFS(2, R(3) + 128);
    LFS(1, R(3) + 132);
    LFS(0, R(3) + 136);
    STFS(R(3) + 148, 4);
    STFS(R(3) + 152, 3);
    STFS(R(3) + 156, 4);
    STFS(R(3) + 160, 2);
    STFS(R(3) + 164, 1);
    STFS(R(3) + 168, 0);
}

/* 0x800B7A80: virtual calls */
static void sys_b7a80(GM_CTX) {
    I2_FN(0x800B7A80u);
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 8; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BLCTR(0x800B7A9Cu);
    R(3) = 0;
}

/* 0x800B7AB0: a leaf (its arguments' fields only) */
static void sys_b7ab0(GM_CTX) {
    { uint32_t ea_ = R(3) + 576; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800B7AC0: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7ac0(GM_CTX) {
    I2_FN(0x800B7AC0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFD(2, D_4_5036e15);
    R(0) = 0x43300000u;
    LFS(0, F_7);
    R(4) = gm_u32(R(3) + 624);
    R(3) = R(3) + 72;
    gm_set_u32(f + 8, R(0));
    R(0) = R(4) + 1;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(f + 12, R(0));
    LFD(1, f + 8);
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
    BL(0x800B7B00u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x800B7B10: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7b10(GM_CTX) {
    I2_FN(0x800B7B10u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFD(2, D_4_5036e15);
    R(0) = 0x43300000u;
    LFS(0, F_3);
    R(4) = gm_u32(R(3) + 624);
    R(3) = R(3) + 72;
    gm_set_u32(f + 8, R(0));
    R(0) = R(4) + 1;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(f + 12, R(0));
    LFD(1, f + 8);
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
    BL(0x800B7B50u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x800B7B60: calls setFrameForEntry__Q23m3d11anmTexPat_cFfi */
static void sys_b7b60(GM_CTX) {
    LFS(1, F_1_C5E8);
    R(4) = 0;
    R(3) = R(3) + 576;
    hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi(ctx, base);
}

/* 0x800B7B70: calls setFrameForEntry__Q23m3d11anmTexPat_cFfi */
static void sys_b7b70(GM_CTX) {
    LFS(1, F_0_C5CC);
    R(4) = 0;
    R(3) = R(3) + 576;
    hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi(ctx, base);
}

/* 0x800B7B80: calls __dl__FPv */
static void sys_b7b80(GM_CTX) {
    I2_FN(0x800B7B80u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800B7BA8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800B7BC0: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7bc0(GM_CTX) {
    LFS(1, F_0_C5CC);
    R(3) = R(3) + 72;
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800B7BD0: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7bd0(GM_CTX) {
    LFS(1, F_0_C5CC);
    R(3) = R(3) + 72;
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800B7BE0: a leaf (its arguments' fields only) */
static void sys_b7be0(GM_CTX) {
    { uint32_t ea_ = R(3) + 632; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800B7BF0: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7bf0(GM_CTX) {
    LFS(1, F_1_C5E8);
    R(3) = R(3) + 632;
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800B7C00: calls setCurrentFrame__Q23m3d6fanm_cFf */
static void sys_b7c00(GM_CTX) {
    LFS(1, F_0_C5CC);
    R(3) = R(3) + 632;
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800B7C10: calls __dl__FPv */
static void sys_b7c10(GM_CTX) {
    I2_FN(0x800B7C10u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800B7C38u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800B7C50: calls __dt__Q23m3d11anmTexPat_cFv, removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void sys_b7c50(GM_CTX) {
    I2_FN(0x800B7C50u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 576;
        BL(0x800B7C80u, hle___dt__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 196;
            R(4) = D_803158D8;
            gm_set_u32(R(30) + 0, R(4));
            BL(0x800B7C9Cu, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(30) + 360;
            BL(0x800B7CA4u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(30) + 360;
            R(4) = -1;
            BL(0x800B7CB0u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 196;
            R(4) = -1;
            BL(0x800B7CBCu, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800B7CCCu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 8;
            R(4) = -1;
            BL(0x800B7CD8u, hle___dt__Q23m3d5mdl_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800B7CE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800B7D10: calls removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void sys_b7d10(GM_CTX) {
    I2_FN(0x800B7D10u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_803158D8;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = R(3) + 196;
        BL(0x800B7D48u, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(30) + 360;
        BL(0x800B7D50u, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(30) + 360;
        R(4) = -1;
        BL(0x800B7D5Cu, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 196;
        R(4) = -1;
        BL(0x800B7D68u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800B7D78u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 8;
        R(4) = -1;
        BL(0x800B7D84u, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800B7D94u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800B7DB0: calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d6fanm_cFv, removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, __dt__Q23m3d5mdl_cFv, __dl__FPv; uses MEF_LEVELEFFECT_C_VT */
static void sys_b7db0(GM_CTX) {
    I2_FN(0x800B7DB0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x2B0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = MEF_LEVELEFFECT_C_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x800B7DF4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x800B7E08u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x278u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800B7E18u, hle___dt__Q23m3d6fanm_cFv);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29) + 196;
            R(4) = D_803158D8;
            gm_set_u32(R(29) + 0, R(4));
            BL(0x800B7E34u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(29) + 360;
            BL(0x800B7E3Cu, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(29) + 360;
            R(4) = -1;
            BL(0x800B7E48u, hle___dt__13ActivePhysicsFv);
            R(3) = R(29) + 196;
            R(4) = -1;
            BL(0x800B7E54u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800B7E64u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 8;
            R(4) = -1;
            BL(0x800B7E70u, hle___dt__Q23m3d5mdl_cFv);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x800B7E80u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(29);
}

/* 0x800B7EA0: a leaf (its arguments' fields only) */
static void sys_b7ea0(GM_CTX) {
    R(3) = 0;
}

/* 0x800B7EB0: a leaf (its arguments' fields only) */
static void sys_b7eb0(GM_CTX) {

}

/* 0x800B7EC0: a leaf (its arguments' fields only) */
static void sys_b7ec0(GM_CTX) {

}

/* 0x800B7ED0: a leaf (its arguments' fields only) */
static void sys_b7ed0(GM_CTX) {

}

/* 0x800B7EE0: a leaf (its arguments' fields only) */
static void sys_b7ee0(GM_CTX) {

}

/* 0x800B7EF0: a leaf (its arguments' fields only) */
static void sys_b7ef0(GM_CTX) {

}

/* 0x800B7F00: calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d6fanm_cFv, removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, __dt__Q23m3d5mdl_cFv, __dl__FPv; uses MEF_LEVELEFFECT_C_VT */
static void sys_b7f00(GM_CTX) {
    I2_FN(0x800B7F00u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x2B0u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = MEF_LEVELEFFECT_C_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x800B7F48u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x800B7F5Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(29); R(3) = a_ + 0x278u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800B7F6Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            if (CMPS(R(29), 0) != 0) {
                R(3) = R(29) + 196;
                R(4) = D_803158D8;
                gm_set_u32(R(29) + 0, R(4));
                BL(0x800B7F88u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(29) + 360;
                BL(0x800B7F90u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(29) + 360;
                R(4) = -1;
                BL(0x800B7F9Cu, hle___dt__13ActivePhysicsFv);
                R(3) = R(29) + 196;
                R(4) = -1;
                BL(0x800B7FA8u, hle___dt__13ActivePhysicsFv);
                { uint32_t a_ = R(29); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800B7FB8u, hle___dt__Q23m3d6fanm_cFv);
                }
                R(3) = R(29) + 8;
                R(4) = -1;
                BL(0x800B7FC4u, hle___dt__Q23m3d5mdl_cFv);
            }
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x800B7FD4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(29);
}

/* 0x800B8000: calls __dt__Q23m3d11anmTexPat_cFv, removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void sys_b8000(GM_CTX) {
    I2_FN(0x800B8000u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 576;
            BL(0x800B8034u, hle___dt__Q23m3d11anmTexPat_cFv);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 196;
                R(4) = D_803158D8;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x800B8050u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(30) + 360;
                BL(0x800B8058u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(30) + 360;
                R(4) = -1;
                BL(0x800B8064u, hle___dt__13ActivePhysicsFv);
                R(3) = R(30) + 196;
                R(4) = -1;
                BL(0x800B8070u, hle___dt__13ActivePhysicsFv);
                { uint32_t a_ = R(30); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800B8080u, hle___dt__Q23m3d6fanm_cFv);
                }
                R(3) = R(30) + 8;
                R(4) = -1;
                BL(0x800B808Cu, hle___dt__Q23m3d5mdl_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800B809Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800B80C0: a leaf (its arguments' fields only) */
static void sys_b80c0(GM_CTX) {
    R(3) = D_80429F60;
    R(4) = 10923;
    R(0) = -10923;
    gm_set_u16(D_80429F60, R(4));
    gm_set_u16(R(3) + 2, R(0));
}

/* ==== 0x800B80E0-0x800B8440: the unit after dGraph_c (by use: small helpers the layouts and actors call) ==== */

/* 0x800B80E0: calls fn_800B81C0 */
static void sys_b80e0(GM_CTX) {
    CMPS(R(5), 0);
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(3) + 4, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 5) & 0xFFFFFFE0u;
        R(5) = D_80358AA0;
        R(5) = R(5) + R(0);
    }
    R(4) = R(5);
    hle_fn_800B81C0(ctx, base);
}

/* 0x800B8110: calls Actor_GetVec3WithValuesAdded; virtual calls */
static void sys_b8110(GM_CTX) {
    I2_FN(0x800B8110u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    NV_R(27, R(3));
    R(3) = (f + 8);
    R(4) = gm_u32(R(27) + 2120);
    BL(0x800B8134u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_5500_C628);
    NV_R(30, R(27));
    STFS(f + 16, 0);
    NV_R(28, 0);
    NV_R(31, 1);
    for (;;) {
        R(0) = gm_u32(R(27) + 0);
        { uint32_t s_ = R(28) & 63; R(29) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(0) &R(29);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 2088);
            R(4) = (f + 8);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            BLCTR(0x800B8170u);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(27) + 0);
                R(0) = R(0) & ~R(29);
                gm_set_u32(R(27) + 0, R(0));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 8) >= 0) break;
        GM_LOOP();
    }
    R(11) = (f + 48);
}

/* 0x800B81B0: a leaf (its arguments' fields only) */
static void sys_b81b0(GM_CTX) {

}

/* 0x800B81C0: a leaf (its arguments' fields only) */
static void sys_b81c0(GM_CTX) {
    LFS(0, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 8);
    LFS(3, R(4) + 12);
    LFS(4, R(4) + 16);
    LFS(5, R(4) + 20);
    LFS(6, R(4) + 24);
    LFS(7, R(4) + 28);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(R(3) + 304, 1);
    STFS(R(3) + 308, 1);
    STFS(R(3) + 312, 1);
    STFS(R(3) + 616, 2);
    STFS(R(3) + 620, 2);
    STFS(R(3) + 624, 2);
    STFS(R(3) + 908, 3);
    STFS(R(3) + 912, 3);
    STFS(R(3) + 916, 3);
    STFS(R(3) + 1200, 4);
    STFS(R(3) + 1204, 4);
    STFS(R(3) + 1208, 4);
    STFS(R(3) + 1492, 5);
    STFS(R(3) + 1496, 5);
    STFS(R(3) + 1500, 5);
    STFS(R(3) + 1784, 6);
    STFS(R(3) + 1788, 6);
    STFS(R(3) + 1792, 6);
    STFS(R(3) + 2076, 7);
    STFS(R(3) + 2080, 7);
    STFS(R(3) + 2084, 7);
}

/* 0x800B8250: calls Actor_GetVec3WithValuesAdded; virtual calls */
static void sys_b8250(GM_CTX) {
    I2_FN(0x800B8250u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2120);
    R(3) = (f + 8);
    BL(0x800B8278u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_5500_C628);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    STFS(f + 16, 0);
    R(3) = R(30) + R(0);
    R(4) = (f + 8);
    R(3) = gm_u32(R(3) + 2088);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    BLCTR(0x800B82A0u);
    R(0) = 1;
    R(3) = gm_u32(R(30) + 0);
    { uint32_t s_ = R(31) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) |R(0);
    gm_set_u32(R(30) + 0, R(0));
}

/* 0x800B82D0: calls Actor_GetVec3WithValuesAdded, rndInt__8dGameComFUl, fn_80092720; uses DEFFACTORMNG_C_M_INSTANCE */
static void sys_b82d0(GM_CTX) {
    I2_FN(0x800B82D0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = (f + 8);
    R(4) = gm_u32(R(31) + 2120);
    BL(0x800B82F0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_5500_C628);
    R(3) = 4;
    STFS(f + 16, 0);
    BL(0x800B8300u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u32(R(31) + 4);
    R(5) = R(3);
    if (CMPS(R(0), 3) >= 0) {
        R(5) = R(3) | 0x10u;
    }
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(4) = (f + 8);
    R(6) = -1;
    BL(0x800B8324u, fn_80092720);
}

/* 0x800B8340: a leaf (its arguments' fields only) */
static void sys_b8340(GM_CTX) {
    R(4) = GM_HA(D_80358AA0);
    LFS(12, F_1_C62C);
    R(3) = D_80358AA0;
    LFS(6, F_1_8);
    LFS(8, F_1_3);
    LFS(3, F_2);
    LFS(10, F_1_4);
    LFS(9, F_0_8);
    LFS(7, F_1_7);
    LFS(4, F_1_5);
    LFS(2, F_2_5);
    LFS(1, F_2_8);
    LFS(0, F_3_C65C);
    LFS(11, F_0_5_C630);
    LFS(5, F_1_6);
    STFS(D_80358AA0, 12);
    STFS(R(3) + 4, 12);
    STFS(R(3) + 8, 12);
    STFS(R(3) + 12, 12);
    STFS(R(3) + 16, 12);
    STFS(R(3) + 20, 12);
    STFS(R(3) + 24, 12);
    STFS(R(3) + 28, 11);
    STFS(R(3) + 32, 12);
    STFS(R(3) + 36, 12);
    STFS(R(3) + 40, 12);
    STFS(R(3) + 44, 12);
    STFS(R(3) + 48, 12);
    STFS(R(3) + 52, 10);
    STFS(R(3) + 56, 10);
    STFS(R(3) + 60, 9);
    STFS(R(3) + 64, 12);
    STFS(R(3) + 68, 12);
    STFS(R(3) + 72, 12);
    STFS(R(3) + 76, 12);
    STFS(R(3) + 80, 12);
    STFS(R(3) + 84, 8);
    STFS(R(3) + 88, 8);
    STFS(R(3) + 92, 9);
    STFS(R(3) + 96, 7);
    STFS(R(3) + 100, 6);
    STFS(R(3) + 104, 5);
    STFS(R(3) + 108, 4);
    STFS(R(3) + 112, 3);
    STFS(R(3) + 116, 2);
    STFS(R(3) + 120, 2);
    STFS(R(3) + 124, 8);
    STFS(R(3) + 128, 6);
    STFS(R(3) + 132, 6);
    STFS(R(3) + 136, 6);
    STFS(R(3) + 140, 4);
    STFS(R(3) + 144, 3);
    STFS(R(3) + 148, 1);
    STFS(R(3) + 152, 1);
    STFS(R(3) + 156, 8);
    STFS(R(3) + 160, 6);
    STFS(R(3) + 164, 6);
    STFS(R(3) + 168, 7);
    STFS(R(3) + 172, 6);
    STFS(R(3) + 176, 3);
    STFS(R(3) + 180, 0);
    STFS(R(3) + 184, 0);
    STFS(R(3) + 188, 8);
}

/* ==== 0x800C8950-0x800CA060: LytBase_c's unit (the rest of m2d::EmbedLayout_c's, by use) and the unit of main() ==== */

/* 0x800C91F0: calls __dl__FPv */
static void sys_c91f0(GM_CTX) {
    I2_FN(0x800C91F0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800C9218u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800C9A10: calls __ct__14TagProcessor_cFv, __register_global_object; uses DT_14TAGPROCESSOR_CFV */
static void sys_c9a10(GM_CTX) {
    I2_FN(0x800C9A10u);
    R(0) = ctx->lr;
    NV_R(31, GM_HA(D_80359470));
    R(3) = D_80359470;
    BL(0x800C9A2Cu, hle___ct__14TagProcessor_cFv);
    R(3) = R(31) + -27536;
    R(4) = DT_14TAGPROCESSOR_CFV;
    R(5) = D_80359460;
    BL(0x800C9A44u, __register_global_object_802DC780);
}

/* 0x800C9F10: calls fn_800E48D0, fn_800E47A0 */
static void sys_c9f10(GM_CTX) {
    I2_FN(0x800C9F10u);
    R(0) = ctx->lr;
    BL(0x800C9F20u, hle_fn_800E48D0);
    R(3) = 0;
    BL(0x800C9F28u, hle_fn_800E47A0);
}

/* 0x800C9F40: calls fn_800E4E40 */
static void sys_c9f40(GM_CTX) {
    I2_FN(0x800C9F40u);
    R(0) = ctx->lr;
    for (;;) {
        BL(0x800C9F50u, hle_fn_800E4E40);
        GM_LOOP();
        continue;
    }
}

/* 0x800C9F60: calls fn_800C9F10, fn_800C9F40 */
static void sys_c9f60(GM_CTX) {
    I2_FN(0x800C9F60u);
    R(0) = ctx->lr;
    BL(0x800C9F70u, hle_fn_800C9F10);
    BL(0x800C9F74u, hle_fn_800C9F40);
    R(3) = 0;
}

/* 0x800C9F90 main: calls DVDDiskCheck, OSGetTime, fn_800E51A0, OSGetCurrentThread, OSGetThreadPriority, OSCreateThread, OSResumeThread, OSSetThreadPriority ... */
static void sys_c9f90(GM_CTX) {
    /* (the stack frame as the PowerPC code makes it: its size is computed at run time) */
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    { uint32_t a_ = R(11); R(11) = 0xFFFFFFC0u - a_; ctx->xer_ca = 0xFFFFFFC0u >= a_; }
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(1)); R(1) = ea_; }
    R(0) = ctx->lr;
    R(11) = 0xFFFF0000u;
    gm_set_u32(R(12) + 4, R(0));
    R(11) = R(11) + 4064;
    gm_set_u32(R(12) + -4, R(31));
    NV_R(31, R(1));
    gm_set_u32(R(12) + -8, R(30));
    gm_set_u32(R(12) + -12, R(29));
    R(0) = gm_u32(R(1) + 0);
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(0)); R(1) = ea_; }
    BL(0x800C9FCCu, DVDDiskCheck_80006780);
    BL(0x800C9FD0u, hle_OSGetTime);
    gm_set_u32(D_80429F9C, R(4));
    gm_set_u32(D_80429F98, R(3));
    BL(0x800C9FDCu, hle_fn_800E51A0);
    BL(0x800C9FE0u, hle_OSGetCurrentThread);
    NV_R(29, R(3));
    BL(0x800C9FE8u, hle_OSGetThreadPriority);
    R(5) = R(31) + 0xFFFF0000u;
    R(6) = R(5) + 4128;
    NV_R(30, GM_HA(D_80359938));
    R(5) = 0x10000u;
    R(8) = R(3);
    R(6) = R(6) + 0x10000u;
    R(4) = D_800C9F60;
    R(7) = R(5) + -4096;
    R(3) = D_80359938;
    R(5) = 0;
    R(9) = 0;
    R(6) = R(6) + -4096;
    BL(0x800CA020u, OSCreateThread_801B5130);
    R(3) = R(30) + -26312;
    BL(0x800CA028u, OSResumeThread_801B5860);
    R(3) = R(29);
    R(4) = 31;
    BL(0x800CA034u, OSSetThreadPriority_801B5E80);
    R(3) = R(29);
    BL(0x800CA03Cu, OSSuspendThread_801B5B00);
    R(10) = gm_u32(R(1) + 0);
    R(0) = gm_u32(R(10) + 4);
    NV_R(31, gm_u32(R(10) + -4));
    NV_R(30, gm_u32(R(10) + -8));
    NV_R(29, gm_u32(R(10) + -12));
    ctx->lr = R(0);
    R(1) = R(10);
}

/* ==== 0x800CD1A0-0x800CD710: dMaskMng (the cave / spotlight masks) ==== */

/* 0x800CD1A0: calls fn_800789A0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; uses DBG_C_M_BG_P */
static void sys_cd1a0(GM_CTX) {
    I2_FN(0x800CD1A0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(3) + 0x90000u;
    LFS(31, R(4) + -404);
    BL(0x800CD1C8u, hle_fn_800789A0);
    LFS(0, F_0_C990);
    NV_R(31, 0);
    STFS(f + 8, 1);
    STFS(f + 12, 31);
    STFS(f + 16, 0);
    for (;;) {
        R(4) = R(31) & 0xFFFFu;
        R(5) = (f + 8);
        R(3) = 604;
        R(6) = 0;
        R(7) = 0;
        BL(0x800CD1F4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(31, R(31) + 1);
        if (CMPU(R(31), 0x8u) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800CD220: a leaf (its arguments' fields only) */
static void sys_cd220(GM_CTX) {
    R(3) = GM_HA(F_60);
    LFS(1, F_60);
}

/* 0x800CD230: a leaf (its arguments' fields only) */
static void sys_cd230(GM_CTX) {
    R(3) = F_60;
    LFS(1, R(3) + 4);
}

/* 0x800CD240: a leaf (its arguments' fields only) */
static void sys_cd240(GM_CTX) {
    R(3) = F_60;
    R(3) = gm_u8(R(3) + 32);
}

/* 0x800CD250: calls fn_800CD240 */
static void sys_cd250(GM_CTX) {
    I2_FN(0x800CD250u);
    R(0) = ctx->lr;
    NV_R(31, gm_u32(D_80429FA0));
    if (CMPS(R(31), 0) != 0) {
        BL(0x800CD270u, hle_fn_800CD240);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 32);
            if (!(CMPU(R(0), 0x20u) < 0 || CMPU(R(0), 0x2Fu) > 0)) {
                R(3) = 1;
                return;
            }
            if (CMPU(R(0), 0x30u) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x800CD2C0 dMaskMng::isCaveMask: calls fn_800CD240 */
static void sys_cd2c0(GM_CTX) {
    I2_FN(0x800CD2C0u);
    R(0) = ctx->lr;
    NV_R(31, gm_u32(D_80429FA0));
    if (CMPS(R(31), 0) != 0) {
        BL(0x800CD2E0u, hle_fn_800CD240);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 32);
            if (!(CMPU(R(0), 0x10u) < 0 || CMPU(R(0), 0x1Fu) > 0)) {
                R(3) = 1;
                return;
            }
            if (CMPU(R(0), 0x30u) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x800CD330: a leaf (its arguments' fields only) */
static void sys_cd330(GM_CTX) {
    R(4) = F_60;
    R(0) = gm_u32(R(4) + 36);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x800CD350: a leaf (its arguments' fields only) */
static void sys_cd350(GM_CTX) {
    R(3) = F_60;
    R(3) = gm_u8(R(3) + 34);
}

/* 0x800CD360: a leaf (its arguments' fields only) */
static void sys_cd360(GM_CTX) {
    R(3) = F_60;
    LFS(1, R(3) + 40);
}

/* 0x800CD370: a leaf (its arguments' fields only) */
static void sys_cd370(GM_CTX) {
    R(3) = F_60;
    LFS(1, R(3) + 44);
}

/* 0x800CD380: a leaf (its arguments' fields only) */
static void sys_cd380(GM_CTX) {
    R(3) = F_60;
    R(3) = gm_s16(R(3) + 48);
}

/* 0x800CD390: calls __ct__16dHeapAllocator_cFv */
static void sys_cd390(GM_CTX) {
    I2_FN(0x800CD390u);
    R(0) = ctx->lr;
    R(4) = D_803178E0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x800CD3B8u, __ct__16dHeapAllocator_cFv_80069020);
    gm_set_u32(D_80429FA0, R(31));
    R(3) = R(31);
}

/* 0x800CD3E0: calls fn_8016A5D0, fn_8016A880, __dt__16dHeapAllocator_cFv, __dl__FPv */
static void sys_cd3e0(GM_CTX) {
    I2_FN(0x800CD3E0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_803178E0;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x800CD414u, hle_fn_8016A5D0);
        R(0) = gm_u32(R(30) + 24);
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = R(30) + 4;
            BL(0x800CD428u, hle_fn_8016A880);
        }
        R(0) = 0;
        gm_set_u32(D_80429FA0, R(0));
        R(3) = R(30) + 4;
        R(4) = -1;
        BL(0x800CD43Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800CD44Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800CD470: calls fn_800789A0, fn_8008E770, fn_8008E620; uses DSCSTAGE_C_M_INSTANCE, DCD_C_M_INSTANCE, DBG_C_M_BG_P */
static void sys_cd470(GM_CTX) {
    I2_FN(0x800CD470u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    NV_R(31, R(3) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
    }
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(3) + 0x90000u;
    LFS(31, R(4) + -404);
    BL(0x800CD4C8u, hle_fn_800789A0);
    LFS(0, F_0_C990);
    R(3) = R(31);
    STFS(f + 8, 1);
    R(4) = (f + 8);
    STFS(f + 12, 31);
    STFS(f + 16, 0);
    BL(0x800CD4E4u, hle_fn_8008E770);
    R(0) = R(3);
    R(3) = R(31);
    R(4) = R(0) & 0xFFu;
    BL(0x800CD4F4u, hle_fn_8008E620);
    gm_set_u8(R(30) + 32, R(3));
}

/* 0x800CD520: calls fn_8016A960, fn_800CD580, fn_8016A9B0; uses S_DMASKMNG_C_M_ALLOCATOR, EGG_HEAP_SCURRENTHEAP */
static void sys_cd520(GM_CTX) {
    I2_FN(0x800CD520u);
    R(0) = ctx->lr;
    R(4) = 16384;
    R(6) = S_DMASKMNG_C_M_ALLOCATOR;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    R(5) = gm_u32(EGG_HEAP_SCURRENTHEAP);
    BL(0x800CD554u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x800CD55Cu, hle_fn_800CD580);
    R(3) = R(31) + 4;
    BL(0x800CD564u, hle_fn_8016A9B0);
}

/* 0x800CD580: calls __nw__FUl, fn_800CBF60, fn_800CBFA0, fn_800CC250, fn_800CC2A0 */
static void sys_cd580(GM_CTX) {
    I2_FN(0x800CD580u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = 20;
    BL(0x800CD59Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CD5A8u, hle_fn_800CBF60);
    }
    gm_set_u32(R(31) + 36, R(3));
    R(4) = R(31) + 4;
    R(5) = -1;
    R(6) = 138;
    BL(0x800CD5BCu, hle_fn_800CBFA0);
    R(3) = 24;
    BL(0x800CD5C4u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CD5D0u, hle_fn_800CC250);
    }
    gm_set_u32(R(31) + 40, R(3));
    R(4) = R(31) + 4;
    R(5) = -1;
    R(6) = 135;
    BL(0x800CD5E4u, hle_fn_800CC2A0);
    R(3) = 1;
}

/* 0x800CD600: a leaf (its arguments' fields only) */
static void sys_cd600(GM_CTX) {

}

/* 0x800CD610: calls fn_800CD250, fn_800CD350; virtual calls */
static void sys_cd610(GM_CTX) {
    I2_FN(0x800CD610u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800CD628u, hle_fn_800CD250);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 36);
        LFS(1, F_0_C990);
        STFS(R(3) + 8, 1);
        LFS(0, F_7000);
        STFS(R(3) + 12, 1);
        STFS(R(3) + 16, 0);
        R(3) = gm_u32(R(31) + 36);
        STFS(f + 8, 1);
        R(12) = gm_u32(R(3) + 0);
        STFS(f + 12, 1);
        R(12) = gm_u32(R(12) + 20);
        STFS(f + 16, 0);
        ctx->ctr = R(12);
        BLCTR(0x800CD668u);
        BL(0x800CD66Cu, hle_fn_800CD350);
        R(4) = gm_u32(R(31) + 40);
        LFS(2, f + 8);
        gm_set_u8(R(4) + 20, R(3));
        LFS(1, f + 12);
        R(3) = gm_u32(R(31) + 40);
        LFS(0, f + 16);
        STFS(R(3) + 8, 2);
        STFS(R(3) + 12, 1);
        STFS(R(3) + 16, 0);
        R(3) = gm_u32(R(31) + 40);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BLCTR(0x800CD6A4u);
    }
}

/* 0x800CD6C0: a leaf (its arguments' fields only) */
static void sys_cd6c0(GM_CTX) {
    GM_FRAME(16); gptr f = gm_frame_sp;
    R(0) = gm_u8(D_80429FA4);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0;
    R(3) = 64;
    gm_set_u8(f + 8, R(5));
    R(4) = F_60;
    R(0) = 1;
    gm_set_u8(f + 9, R(5));
    gm_set_u8(f + 10, R(3));
    gm_set_u8(f + 11, R(3));
    R(3) = gm_u32(f + 8);
    gm_set_u32(R(4) + 36, R(3));
    gm_set_u8(D_80429FA4, R(0));
}

/* ==== 0x800CD710-0x800CDA70: dMdActor (d_md_actor.cpp, the model-display actors, by use) ==== */

/* 0x800CD710: calls __ct__8dActor_cFv */
static void sys_cd710(GM_CTX) {
    I2_FN(0x800CD710u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800CD728u, hle___ct__8dActor_cFv);
    R(5) = 0x80370000u;
    R(3) = D_80317918;
    gm_set_u32(R(31) + 96, R(3));
    LFS(0, F_0_C998);
    R(3) = R(31);
    { uint32_t ea_ = R(5) + 32200; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(31) + 300, R(0));
    gm_set_u32(R(31) + 296, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(31) + 304, R(0));
    STFS(R(31) + 308, 0);
}

/* 0x800CD770: calls __dt__8dActor_cFv, _Z17FreeFromGameHeap1Pv */
static void sys_cd770(GM_CTX) {
    I2_FN(0x800CD770u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800CD79Cu, hle___dt__8dActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800CD7ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x800CD7D0: calls fn_8006C870 */
static void sys_cd7d0(GM_CTX) {
    I2_FN(0x800CD7D0u);
    R(0) = ctx->lr;
    BL(0x800CD7E0u, hle_fn_8006C870);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800CD800: calls fn_8006C8A0 */
static void sys_cd800(GM_CTX) {
    hle_fn_8006C8A0(ctx, base);
}

/* 0x800CD810: calls fn_8006C8B0 */
static void sys_cd810(GM_CTX) {
    I2_FN(0x800CD810u);
    R(0) = ctx->lr;
    BL(0x800CD820u, hle_fn_8006C8B0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800CD840: calls fn_8006C8E0 */
static void sys_cd840(GM_CTX) {
    hle_fn_8006C8E0(ctx, base);
}

/* 0x800CD850: calls fn_8006C8F0, isGameStop__8dGameComFUl; uses DINFO_C_M_INSTANCE */
static void sys_cd850(GM_CTX) {
    I2_FN(0x800CD850u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800CD868u, hle_fn_8006C8F0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = -1;
        BL(0x800CD880u, isGameStop__8dGameComFUl_800B3B50);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(DINFO_C_M_INSTANCE);
            R(0) = gm_u8(R(3) + 916);
            if (CMPS(R(0), 0) == 0) {
                LFS(2, R(31) + 172);
                R(3) = 1;
                LFS(1, R(31) + 176);
                LFS(0, R(31) + 180);
                STFS(R(31) + 296, 2);
                STFS(R(31) + 300, 1);
                STFS(R(31) + 304, 0);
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

/* 0x800CD8E0: calls fn_8006C980 */
static void sys_cd8e0(GM_CTX) {
    hle_fn_8006C980(ctx, base);
}

/* 0x800CD8F0: calls fn_8006C9F0, CheckClipSphere__13dWmViewClip_cFPC9mSphere_c; uses DWCAMERA_C_M_INSTANCE, DINFO_C_M_INSTANCE */
static void sys_cd8f0(GM_CTX) {
    I2_FN(0x800CD8F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800CD908u, hle_fn_8006C9F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    LFS(0, R(31) + 308);
    LFS(3, R(31) + 172);
    ctx->f[4].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(2, R(31) + 176);
    LFS(1, R(31) + 180);
    LFS(0, F_1_19209eM07);
    F(4) = frsp(F(4));
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    cr_fcmp(ctx, 0, F(4), F(0));
    STFS(R(31) + 304, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(DWCAMERA_C_M_INSTANCE);
        R(4) = R(31) + 296;
        R(3) = R(3) + 1272;
        BL(0x800CD964u, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(DINFO_C_M_INSTANCE);
    R(0) = gm_u8(R(3) + 916);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x800CD9B0: calls fn_8006CA40 */
static void sys_cd9b0(GM_CTX) {
    hle_fn_8006CA40(ctx, base);
}

/* 0x800CD9C0: calls _Z17CreateChildObjectsPviii */
static void sys_cd9c0(GM_CTX) {
    hle__Z17CreateChildObjectsPviii(ctx, base);
}

/* 0x800CD9D0: a leaf (its arguments' fields only) */
static void sys_cd9d0(GM_CTX) {
    R(3) = 0;
}

/* 0x800CD9E0: calls __register_global_object */
static void sys_cd9e0(GM_CTX) {
    I2_FN(0x800CD9E0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(2, F_2160);
    R(6) = D_803178F0;
    LFS(1, F_M30);
    LFS(0, F_M478);
    R(0) = gm_u32(D_8042CF6C);
    R(4) = D_800CDA50;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = D_80359C80;
    R(3) = 0;
    STFS(f + 8, 2);
    STFS(f + 12, 1);
    STFS(f + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x800CDA38u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_80429FA8, R(0));
}

/* 0x800CDA50: calls __destroy_arr */
static void sys_cda50(GM_CTX) {
    R(3) = D_803178F0;
    R(5) = 36;
    R(4) = D_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* ==== 0x800CDA70-0x800CDEC0: dMessage_c (the rest: the message resources' helpers) ==== */

/* 0x800CDAB0: calls __dt__Q24dDvd8loader_cFv, __dl__FPv; virtual calls */
static void sys_cdab0(GM_CTX) {
    I2_FN(0x800CDAB0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 24);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 28);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            BLCTR(0x800CDAF4u);
        }
        R(3) = R(30);
        R(4) = -1;
        BL(0x800CDB00u, hle___dt__Q24dDvd8loader_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800CDB10u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800CDE70: calls fn_800CDA70, __register_global_object */
static void sys_cde70(GM_CTX) {
    I2_FN(0x800CDE70u);
    R(0) = ctx->lr;
    NV_R(31, GM_HA(D_80359C9C));
    R(3) = D_80359C9C;
    BL(0x800CDE8Cu, hle_fn_800CDA70);
    R(3) = R(31) + -25444;
    R(4) = D_800CDAB0;
    R(5) = D_80359C90;
    BL(0x800CDEA4u, __register_global_object_802DC780);
}

/* ==== 0x800CDEC0-0x800CE700: the save block (SaveBlock: the rest) ==== */

/* 0x800CDEC0: a leaf (its arguments' fields only) */
static void sys_cdec0(GM_CTX) {

}

/* 0x800CE2C0: calls fn_800CE300 */
static void sys_ce2c0(GM_CTX) {
    if (CMPS(R(6), 0) == 0 || CMPS(R(4), 2) != 0 || CMPS(R(5), 3) != 0) {
        R(0) = ((int32_t)R(4) * 42);
        R(0) = R(3) + R(0);
        R(3) = R(0) + R(5);
        R(3) = gm_u8(R(3) + 1988);
        return;
    }
    hle_fn_800CE300(ctx, base);
}

/* ==== 0x800CE700-0x800CE800: the unit after the save block (by use) ==== */

/* 0x800CE740: calls __dt__Q23EGG6MsgResFv, __dl__FPv */
static void sys_ce740(GM_CTX) {
    I2_FN(0x800CE740u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800CE76Cu, __dt__Q23EGG6MsgResFv_802D77E0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800CE77Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* ==== 0x800CE800-0x800CEC10: the sound helpers after it (OneofManySoundPlayers, by use) ==== */

/* 0x800CE800: a leaf (its arguments' fields only) */
static void sys_ce800(GM_CTX) {
    R(4) = D_803179B0;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(D_80429FB0, R(3));
}

/* 0x800CE820: calls __dl__FPv */
static void sys_ce820(GM_CTX) {
    I2_FN(0x800CE820u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800CE848u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800CE860: a leaf (its arguments' fields only) */
static void sys_ce860(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u32(R(3) + 72, R(0));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u8(R(3) + 88, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(3) + 76, R(0));
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u8(R(3) + 89, R(0));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 48, R(0));
    gm_set_u32(R(3) + 80, R(0));
    gm_set_u32(R(3) + 64, R(0));
    gm_set_u8(R(3) + 90, R(0));
    gm_set_u32(R(3) + 36, R(0));
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 84, R(0));
    gm_set_u32(R(3) + 68, R(0));
    gm_set_u8(R(3) + 91, R(0));
}

/* 0x800CE8C0 OneofManySoundPlayers: calls cvtSndObjctPos__6dAudioFRC7mVec2_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; uses DBGPARAMETER_C_MS_INSTANCE_P, DAUDIO_G_PSNDOBJMAP */
static void sys_ce8c0(GM_CTX) {
    I2_FN(0x800CE8C0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(0, F_0_5_C9B0);
    R(3) = (f + 8);
    R(4) = (f + 16);
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    LFS(1, R(5) + 68);
    LFS(3, R(5) + 64);
    FS(1, F(1) * F(0));
    LFS(2, R(5) + 60);
    FS(0, F(3) * F(0));
    LFS(3, R(5) + 56);
    FS(1, F(2) - F(1));
    FS(0, F(3) + F(0));
    STFS(f + 20, 1);
    STFS(f + 16, 0);
    BL(0x800CE910u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(31);
    R(5) = (f + 8);
    R(4) = 183;
    R(6) = 0;
    BL(0x800CE924u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x800CE940: a leaf (its arguments' fields only) */
static void sys_ce940(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + 8, R(4));
}

/* 0x800CE950: calls changeItemKinopioPlrNo__9daPyMng_cFRi */
static void sys_ce950(GM_CTX) {
    I2_FN(0x800CE950u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = (f + 8);
    gm_set_u32(f + 8, R(5));
    BL(0x800CE978u, hle_changeItemKinopioPlrNo__9daPyMng_cFRi);
    R(4) = gm_u32(f + 8);
    R(3) = 0xF0000u;
    R(0) = R(3) + 16960;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(3);
    R(3) = gm_u32(R(4) + 24);
    R(3) = R(3) + R(31);
    gm_set_u32(R(4) + 24, R(3));
    R(3) = gm_u32(f + 8);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(3);
    R(3) = gm_u32(R(4) + 24);
    if (CMPS(R(3), R(0)) > 0) {
        gm_set_u32(R(4) + 24, R(0));
    }
}

/* 0x800CE9D0: calls changeItemKinopioPlrNo__9daPyMng_cFRi */
static void sys_ce9d0(GM_CTX) {
    I2_FN(0x800CE9D0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = (f + 8);
    gm_set_u32(f + 8, R(4));
    BL(0x800CE9F0u, hle_changeItemKinopioPlrNo__9daPyMng_cFRi);
    R(0) = gm_u32(f + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(3) = gm_u32(R(4) + 40);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 40, R(0));
}

/* 0x800CEA20: calls changeItemKinopioPlrNo__9daPyMng_cFRi */
static void sys_cea20(GM_CTX) {
    I2_FN(0x800CEA20u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = (f + 8);
    gm_set_u32(f + 8, R(4));
    BL(0x800CEA40u, hle_changeItemKinopioPlrNo__9daPyMng_cFRi);
    R(0) = gm_u32(f + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(3) = gm_u32(R(4) + 56);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 56, R(0));
}

/* 0x800CEA70: calls getCtrlPlayer__9daPyMng_cFi, CreateSmallScore__8dGameComFRC7mVec3_ciib; uses DINFO_C_MGAMEFLAG */
static void sys_cea70(GM_CTX) {
    I2_FN(0x800CEA70u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, R(4));
    R(6) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(6) & 0x10u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2) || (R(0) = R(6) & 0x40u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        CMPS(R(5), 2);
        R(3) = R(3) + R(0);
        NV_R(31, -1);
        R(0) = gm_u32(R(3) + 72);
        R(0) = R(0) + R(5);
        gm_set_u32(R(3) + 72, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 21);
        } else {
            if (CMPS(R(5), 3) == 0) {
                NV_R(31, 22);
            } else {
                if (CMPS(R(5), 5) == 0) {
                    NV_R(31, 23);
                } else {
                    if (CMPS(R(5), 10) == 0) {
                        NV_R(31, 24);
                    } else {
                        if (CMPS(R(5), 15) == 0) {
                            NV_R(31, 25);
                        } else {
                            if (CMPS(R(5), 20) == 0) {
                                NV_R(31, 26);
                            }
                        }
                    }
                }
            }
        }
        if (CMPS(R(31), -1) != 0) {
            R(3) = R(30);
            BL(0x800CEB24u, hle_getCtrlPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(3) + 180);
                R(4) = R(31);
                LFS(1, R(3) + 176);
                R(5) = R(30);
                LFS(2, R(3) + 172);
                R(6) = 0;
                STFS(f + 8, 2);
                STFS(f + 12, 1);
                STFS(f + 16, 0);
                LFS(0, R(3) + 4144);
                R(3) = (f + 8);
                FS(0, F(1) + F(0));
                STFS(f + 12, 0);
                BL(0x800CEB64u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
            }
        }
    }
}

/* 0x800CEB80: a leaf (its arguments' fields only) */
static void sys_ceb80(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 88, R(0));
    R(6) = 0x80370000u;
    gm_set_u8(R(3) + 89, R(0));
    R(7) = D_802F1160;
    gm_set_u8(R(3) + 90, R(0));
    gm_set_u8(R(3) + 91, R(0));
    { uint32_t ea_ = R(6) + 16816; R(0) = gm_u32(ea_); R(6) = ea_; }
    if (CMPS(R(0), 4) != 0) {
        R(5) = R(3) + R(0);
        R(0) = gm_u32(R(7) + 0);
        R(4) = gm_u8(R(5) + 88);
        R(0) = R(0) & 0xFFu;
        R(0) = R(4) |R(0);
        gm_set_u8(R(5) + 88, R(0));
    }
    R(0) = gm_u32(R(6) + 4);
    if (CMPS(R(0), 4) != 0) {
        R(5) = R(3) + R(0);
        R(0) = gm_u32(R(7) + 4);
        R(4) = gm_u8(R(5) + 88);
        R(0) = R(0) & 0xFFu;
        R(0) = R(4) |R(0);
        gm_set_u8(R(5) + 88, R(0));
    }
    R(0) = gm_u32(R(6) + 8);
    if (CMPS(R(0), 4) == 0) return;
    R(5) = R(3) + R(0);
    R(0) = gm_u32(R(7) + 8);
    R(4) = gm_u8(R(5) + 88);
    R(0) = R(0) & 0xFFu;
    R(0) = R(4) |R(0);
    gm_set_u8(R(5) + 88, R(0));
}

/* ==== 0x800D0610-0x800D0910: dPad (the begin / end of the pad reads, beginPad_BR / endPad_BR) ==== */

/* 0x800D0610 dPad::beginPad_BR: calls beginPad__4mPadFv, fn_802BC8F0, fn_802BC8C0, fn_802BD250, fn_802BD270, sqrt__Q23EGG7Math_f_Ff, fn_801611C0, GetInstance__Q26dReset8Manage_cFv; uses MPAD_G_CORE, ACTIVEWIIMOTEID */
static void sys_d0610(GM_CTX) {
    I2_FN(0x800D0610u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    BL(0x800D0658u, beginPad__4mPadFv_8016F220);
    NV_R(29, D_80370D10);
    LFS(27, F_1_C9D8);
    LFS(28, F_304);
    NV_R(31, R(29));
    LFS(29, F_M304);
    NV_R(30, MPAD_G_CORE);
    LFS(30, F_M228);
    NV_R(28, 0);
    LFS(31, F_228);
    for (;;) {
        R(3) = gm_u32(R(30) + 0);
        BL(0x800D068Cu, hle_fn_802BC8F0);
        if (CMPS(R(3), 0) > 0) {
            R(4) = gm_u32(R(30) + 0);
            R(3) = (f + 8);
            BL(0x800D06A0u, hle_fn_802BC8C0);
            LFS(2, f + 8);
            LFS(3, f + 12);
            FS(1, F(27) + F(2));
            STFS(R(29) + 0, 2);
            FS(0, F(27) + F(3));
            STFS(R(29) + 4, 3);
            FS(1, F(28) * F(1));
            FS(0, F(30) * F(0));
            STFS(f + 16, 2);
            FS(1, F(29) + F(1));
            STFS(f + 20, 3);
            FS(0, F(31) + F(0));
            STFS(R(29) + 8, 1);
            STFS(R(31) + 12, 0);
        }
        R(3) = gm_u32(R(30) + 0);
        BL(0x800D06E0u, hle_fn_802BD250);
        STFS(R(29) + 16, 1);
        R(3) = gm_u32(R(30) + 0);
        BL(0x800D06ECu, hle_fn_802BD270);
        STFS(R(29) + 20, 1);
        F(0) = frsp(F(1));
        LFS(1, R(29) + 16);
        FS(0, F(0) * F(0));
        FS(1, F(1) * F(1));
        FS(1, F(1) + F(0));
        BL(0x800D0708u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        STFS(R(29) + 24, 1);
        LFS(1, R(29) + 16);
        LFS(2, R(29) + 20);
        BL(0x800D0718u, hle_fn_801611C0);
        NV_R(28, R(28) + 1);
        R(0) = (int16_t)R(3);
        CMPS(R(28), 4);
        NV_R(30, R(30) + 4);
        R(0) = -(int32_t)R(0);
        gm_set_u16(R(29) + 28, R(0));
        NV_R(29, R(29) + 32);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    BL(0x800D073Cu, GetInstance__Q26dReset8Manage_cFv_80107F10);
    R(6) = gm_u32(R(3) + 12);
    R(5) = 1;
    R(4) = 1;
    if (!(CMPS(R(6), 1) == 0 || (R(0) = gm_u32(R(3) + 8), CMPS(R(0), 1) == 0))) {
        R(4) = 0;
    }
    if (CMPS(R(4), 0) == 0) {
        CMPS(R(6), 5);
        R(4) = 0;
        if (!(!CR_BIT(ctx, 2) && (R(0) = gm_u32(R(3) + 8), CMPS(R(0), 5) != 0))) {
            R(4) = 1;
        }
        if (CMPS(R(4), 0) == 0) {
            R(5) = 0;
        }
    }
    if (CMPS(R(5), 0) != 0) {
        R(4) = GM_HA(MPAD_G_CORE);
        R(3) = gm_u32(MPAD_G_CORE);
        R(4) = MPAD_G_CORE;
        R(0) = gm_u32(R(3) + 24);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 24, R(0));
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 28, R(0));
        R(0) = gm_u32(R(3) + 32);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 32, R(0));
        R(3) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(3) + 24);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 24, R(0));
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 28, R(0));
        R(0) = gm_u32(R(3) + 32);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 32, R(0));
        R(3) = gm_u32(R(4) + 8);
        R(0) = gm_u32(R(3) + 24);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 24, R(0));
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 28, R(0));
        R(0) = gm_u32(R(3) + 32);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 32, R(0));
        R(3) = gm_u32(R(4) + 12);
        R(0) = gm_u32(R(3) + 24);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 24, R(0));
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 28, R(0));
        R(0) = gm_u32(R(3) + 32);
        R(0) = R(0) & 0x8000u;
        gm_set_u32(R(3) + 32, R(0));
    }
    R(0) = gm_u32(ACTIVEWIIMOTEID);
    R(3) = D_80370D10;
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(0) = R(3) + R(0);
    gm_set_u32(D_80427C78, R(0));
}

/* 0x800D08A0 dPad::endPad_BR: calls endPad__4mPadFv */
static void sys_d08a0(GM_CTX) {
    endPad__4mPadFv_8016F410(ctx, base);
}

/* 0x800D08B0: calls __construct_array, __register_global_object */
static void sys_d08b0(GM_CTX) {
    I2_FN(0x800D08B0u);
    R(0) = ctx->lr;
    R(6) = 32;
    R(3) = D_80370D10;
    R(4) = D_800D0910;
    R(5) = D_800D0940;
    R(7) = 4;
    BL(0x800D08E0u, __construct_array_802DC9A0);
    R(4) = D_800D0980;
    R(3) = 0;
    R(5) = D_80370D00;
    BL(0x800D08F8u, __register_global_object_802DC780);
}

/* ==== 0x800D9760-0x800DD770: dRc_c (the ride check), BasicCollider / StandOnTopCollider / RideableActorCollider (the ride colliders), dRemoconMng_c and dRemoconMng_c::dConnect_c / dExtension_c (the Wii Remotes' connection and extensions) ==== */

/* 0x800D9760: calls memset, OSGetTime, fn_801DD6E0, fn_802BC8C0, fn_802BC8E0, OSCalcCRC32; uses MPAD_G_CORE */
static void sys_d9760(GM_CTX) {
    I2_FN(0x800D9760u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 208);
    R(3) = (f + 48);
    R(4) = 0;
    R(5) = 128;
    BL(0x800D9784u, memset_800046B4);
    BL(0x800D9788u, hle_OSGetTime);
    gm_set_u32(f + 48, R(3));
    R(3) = (f + 56);
    gm_set_u32(f + 52, R(4));
    BL(0x800D9798u, fn_801DD6E0);
    NV_R(28, 0);
    NV_R(29, MPAD_G_CORE);
    NV_R(31, 0);
    NV_R(30, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + R(30));
        NV_R(27, (f + 80));
        NV_R(27, R(27) + R(31));
        R(3) = (f + 8);
        LFS(0, R(4) + 44);
        LFS(1, R(4) + 40);
        LFS(2, R(4) + 36);
        STFS(f + 24, 2);
        STFS(f + 28, 1);
        STFS(f + 32, 0);
        STFS(f + 36, 2);
        STFS(f + 40, 1);
        STFS(f + 44, 0);
        BL(0x800D97E4u, hle_fn_802BC8C0);
        LFS(0, f + 36);
        STFS(R(27) + 0, 0);
        LFS(0, f + 40);
        STFS(R(27) + 4, 0);
        LFS(0, f + 44);
        STFS(R(27) + 8, 0);
        LFS(0, f + 8);
        LFS(1, f + 12);
        STFS(R(27) + 12, 0);
        R(3) = gm_u32(R(29) + R(30));
        STFS(f + 16, 0);
        STFS(f + 20, 1);
        STFS(R(27) + 16, 1);
        BL(0x800D981Cu, hle_fn_802BC8E0);
        NV_R(28, R(28) + 1);
        STFS(R(27) + 20, 1);
        CMPS(R(28), 3);
        NV_R(31, R(31) + 24);
        NV_R(30, R(30) + 4);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(3) = (f + 48);
    R(4) = 128;
    BL(0x800D9840u, hle_OSCalcCRC32);
    R(11) = (f + 208);
}

/* 0x800D9860 dRc_c::(constructor): a leaf (its arguments' fields only) */
static void sys_d9860(GM_CTX) {
    R(0) = 0;
    R(4) = D_80318E70;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 24, R(0));
}

/* 0x800D9880 dRc_c::(destructor): calls __dl__FPv */
static void sys_d9880(GM_CTX) {
    I2_FN(0x800D9880u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800D98A8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800D98C0 dRc_c::set: a leaf (its arguments' fields only) */
static void sys_d98c0(GM_CTX) {
    LFS(0, F_0_CC38);
    R(0) = 0;
    R(6) = R(4) + 172;
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(6));
    gm_set_u8(R(3) + 46, R(5));
    gm_set_u8(R(3) + 48, R(0));
    STFS(R(3) + 40, 0);
    gm_set_u8(R(3) + 49, R(0));
}

/* 0x800D98F0 dRc_c::setRide: a leaf (its arguments' fields only) */
static void sys_d98f0(GM_CTX) {
    gm_set_u32(R(3) + 16, R(4));
    gm_set_u32(R(3) + 20, R(4));
}

/* 0x800D9900 dRc_c::getRide: a leaf (its arguments' fields only) */
static void sys_d9900(GM_CTX) {
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(3) + 20);
    } else {
        R(3) = R(0);
        return;
    }
}

/* 0x800D9920 dRc_c::isRideFlag: a leaf (its arguments' fields only) */
static void sys_d9920(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 60);
        R(3) = R(0) &R(4);
        return;
    }
}

/* 0x800D9940 dRc_c::check: calls __ptmf_scall; uses TIMESTOPFLAG, BASICCOLLIDER_GLOBALLISTHEAD */
static void sys_d9940(GM_CTX) {
    I2_FN(0x800D9940u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    LFS(0, F_M10000);
    NV_R(26, R(4));
    STFS(D_8042A010, 0);
    R(0) = 0;
    R(7) = gm_u8(TIMESTOPFLAG);
    NV_R(25, R(3));
    R(4) = gm_u32(R(3) + 16);
    NV_R(27, R(5));
    gm_set_u32(D_8042A014, R(4));
    NV_R(28, R(6));
    NV_R(30, R(7) & 0x8u);
    NV_R(31, 0x80370000u);
    gm_set_u32(R(3) + 16, R(0));
    NV_R(29, gm_u32(BASICCOLLIDER_GLOBALLISTHEAD));
    gm_set_u32(R(3) + 20, R(0));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(3) = R(25);
        R(4) = R(29);
        R(5) = R(26);
        R(6) = R(27);
        R(7) = R(28);
        R(12) = R(31) + 6160;
        BL(0x800D99B0u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        if (CMPS(R(3), 0) != 0) {
            CMPS(R(30), 0);
            R(4) = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) + 4);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(3) + 910);
                    R(0) = R(30) &R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 1;
                    }
                }
            } else {
                R(4) = 1;
            }
            if (CMPS(R(4), 0) != 0) {
                gm_set_u32(R(25) + 20, R(29));
            }
        }
        NV_R(29, gm_u32(R(29) + 8));
        continue;
    }
    R(3) = gm_u32(R(25) + 20);
    R(11) = (f + 48);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x800D9A30 dRc_c::check2: calls __ptmf_scall */
static void sys_d9a30(GM_CTX) {
    I2_FN(0x800D9A30u);
    R(0) = ctx->lr;
    R(10) = R(4);
    R(9) = R(5);
    R(7) = R(6);
    NV_R(31, R(3));
    R(8) = gm_u32(R(3) + 20);
    if (CMPS(R(8), 0) != 0) {
        gm_set_u32(D_8042A014, R(8));
        R(0) = gm_u8(R(8) + 68);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(8);
            R(5) = R(10);
            R(6) = R(9);
            R(12) = D_80371810;
            BL(0x800D9A84u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(0) = 0;
        gm_set_u32(R(31) + 20, R(0));
    }
    R(3) = 0;
}

/* 0x800D9AC0 dRc_c::clrLink: a leaf (its arguments' fields only) */
static void sys_d9ac0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 20, R(0));
}

/* 0x800D9AD0 dRc_c::chkLink: a leaf (its arguments' fields only) */
static void sys_d9ad0(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    if (CMPS(R(4), 0) == 0) {
        R(3) = 0;
    } else {
        R(5) = gm_u32(R(4) + 16);
        R(0) = 1;
        for (;;) {
            if (CMPS(R(5), 0) == 0) break;
            GM_LOOP();
            if (CMPU(R(5), R(3)) == 0) {
                R(0) = 0;
                break;
            }
            R(5) = gm_u32(R(5) + 12);
            continue;
        }
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            gm_set_u32(R(3) + 16, R(4));
            R(0) = gm_u32(R(4) + 16);
            gm_set_u32(R(3) + 12, R(0));
            gm_set_u32(R(4) + 16, R(3));
            R(3) = 1;
            return;
        }
    }
}

/* 0x800D9B30: a leaf (its arguments' fields only) */
static void sys_d9b30(GM_CTX) {
    R(5) = 0x80320000u;
    { uint32_t ea_ = R(5) + -29304; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(6) = 0x80370000u;
    { uint32_t ea_ = R(6) + 6160; st32(base, ea_, R(4)); R(6) = ea_; }
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(D_8042A018, R(3));
    R(3) = gm_u32(R(5) + 4);
    gm_set_u32(R(6) + 4, R(3));
    gm_set_u32(R(6) + 8, R(0));
}

/* 0x800D9B60: a leaf (its arguments' fields only) */
static void sys_d9b60(GM_CTX) {
    R(0) = R(5) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u16(R(3) + 44, R(4));
    } else {
        R(0) = 0;
        gm_set_u16(R(3) + 44, R(0));
        return;
    }
}

/* 0x800D9B80: calls __ptmf_scall, abs, fn_80070600; uses TIMESTOPFLAG, DBG_C_M_BG_P */
static void sys_d9b80(GM_CTX) {
    I2_FN(0x800D9B80u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(0) = gm_u8(TIMESTOPFLAG);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    NV_R(30, R(6));
    NV_R(31, R(7));
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
    }
    NV_R(26, gm_u8(R(4) + 66));
    R(8) = ((int32_t)R(0) * 12);
    LFS(1, F_0_CC38);
    R(3) = R(27);
    R(0) = ((int32_t)R(26) * 24);
    R(7) = D_80318D98;
    R(4) = R(28);
    R(5) = R(29);
    R(0) = R(7) + R(0);
    R(6) = R(30);
    NV_R(25, R(8) + R(0));
    R(7) = R(31);
    R(12) = R(25);
    BL(0x800D9BF8u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(0) = gm_u32(D_8042A018);
    NV_R(24, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(3), 0) == 0) {
            R(6) = gm_u32(DBG_C_M_BG_P);
            R(3) = R(27);
            R(4) = R(28);
            R(5) = R(29);
            R(7) = R(6) + 0x90000u;
            R(6) = R(30);
            LFS(1, R(7) + -352);
            R(7) = R(31);
            R(12) = R(25);
            BL(0x800D9C3Cu, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
            NV_R(24, R(3));
        }
        if (CMPS(R(24), 0) == 0) {
            R(6) = gm_u32(DBG_C_M_BG_P);
            R(3) = R(27);
            R(4) = R(28);
            R(5) = R(29);
            R(7) = R(6) + 0x90000u;
            R(6) = R(30);
            LFS(0, R(7) + -352);
            R(7) = R(31);
            R(12) = R(25);
            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
            BL(0x800D9C78u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
            NV_R(24, R(3));
        }
    }
    if (CMPS(R(24), 0) != 0) {
        NV_R(25, gm_u32(R(27) + 24));
        gm_set_u8(R(27) + 47, R(26));
        if (CMPS(R(25), 0) != 0) {
            R(4) = gm_u8(R(28) + 71);
            if (CMPS(R(4), 0) == 0) {
                R(0) = gm_u32(R(28) + 60);
                R(0) = R(0) & 0x10000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(30) & 0x20u;
                    CR0(ctx, R(0));
                    R(3) = gm_s16(R(27) + 44);
                    if (!(!CR_BIT(ctx, 2) || (BL(0x800D9CCCu, abs_802DE514), CMPS(R(3), 12288) < 0))) {
                        R(3) = R(25);
                        R(4) = 7;
                        BL(0x800D9CE0u, fn_80070600);
                    }
                }
            } else {
                R(3) = R(25);
                BL(0x800D9CACu, fn_80070600);
            }
        }
    }
    R(11) = (f + 48);
    R(3) = R(24);
}

/* 0x800D9D00: a leaf (its arguments' fields only) */
static void sys_d9d00(GM_CTX) {
    R(5) = gm_u8(R(3) + 46);
    R(0) = gm_u8(R(4) + 69);
    R(0) = R(5) &R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(5) = gm_u8(R(3) + 50);
        R(0) = gm_u8(R(4) + 74);
        if (CMPU(R(5), R(0)) != 0) {
            R(3) = 0;
        } else {
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(4) + 4);
            if (CMPU(R(3), R(0)) == 0) {
                R(3) = 0;
            } else {
                R(3) = 1;
                return;
            }
        }
    }
}

/* 0x800D9D40: a leaf (its arguments' fields only) */
static void sys_d9d40(GM_CTX) {
    R(0) = R(4) & 0x200u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2) || (R(3) = gm_u32(R(3) + 4), R(0) = gm_u8(R(3) + 908), CMPU(R(0), 0x1u) == 0 || CMPU(R(0), 0x2u) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
        return;
    }
}

/* 0x800D9D70: calls fn_800D9D40, getLoopPosX__10dScStage_cFf, fn_80072DB0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_800D9D00, sqrt__Q23EGG7Math_f_Ff */
static void sys_d9d70(GM_CTX) {
    I2_FN(0x800D9D70u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 80);
    NV_R(30, gm_u32(R(4) + 60));
    FMR(26, 1);
    NV_R(31, gm_u32(R(3) + 8));
    NV_R(25, R(3));
    R(0) = R(30) & 0x40000u;
    CR0(ctx, R(0));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u16(R(3) + 8);
        if (CMPU(R(0), 0x19Bu) == 0) {
            R(3) = 0;
            R(11) = (f + 80);
            return;
        }
    }
    R(3) = R(25);
    R(4) = R(30) & 0xFFFFu;
    BL(0x800D9E00u, hle_fn_800D9D40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        R(11) = (f + 80);
        return;
    }
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 8);
    LFS(2, R(31) + 4);
    STFS(f + 36, 1);
    STFS(f + 40, 2);
    STFS(f + 44, 0);
    BL(0x800D9E2Cu, hle_getLoopPosX__10dScStage_cFf);
    LFS(0, F_0_CC38);
    R(4) = (f + 24);
    STFS(f + 24, 0);
    STFS(f + 28, 0);
    STFS(f + 32, 0);
    STFS(f + 36, 1);
    R(3) = gm_u32(R(25) + 24);
    BL(0x800D9E4Cu, fn_80072DB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, f + 40);
        LFS(0, f + 32);
        FS(0, F(1) + F(0));
        STFS(f + 40, 0);
    }
    LFS(0, R(26) + 28);
    R(0) = R(30) & 0x80000u;
    CR0(ctx, R(0));
    LFS(1, R(26) + 20);
    R(4) = 0;
    FS(28, F(26) + F(0));
    LFS(31, R(26) + 32);
    FS(27, F(26) + F(1));
    LFS(30, F_8_CC4C);
    LFS(29, F_1_CC50);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(25) + 24);
        R(0) = gm_u8(R(3) + 188);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(30, F_4_CC54);
            R(4) = 1;
            LFS(29, F_3_CC58);
        }
    }
    if (!(CMPS(R(4), 0) != 0 || (R(0) = R(30) & 0x2000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
        LFS(30, F_16);
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_s16(R(26) + 64);
        R(3) = (f + 10);
        gm_set_u16(f + 10, R(0));
        NV_R(24, R(0) & 0xFFFFu);
        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800D9EE4u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, F_8_CC4C);
        R(3) = (f + 8);
        gm_set_u16(f + 8, R(24));
        FS(26, F(0) * F(1));
        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800D9F04u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, F_8_CC4C);
        R(0) = R(30) & 0x800u;
        CR0(ctx, R(0));
        FS(0, F(0) * F(1));
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        } else {
            FS(28, F(28) - F(26));
            FS(31, F(31) - F(0));
        }
        R(0) = R(30) & 0x400u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            FS(27, F(27) + F(26));
        }
    }
    R(3) = R(25);
    R(4) = R(26);
    BL(0x800D9F3Cu, hle_fn_800D9D00);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, f + 36);
        cr_fcmp(ctx, 0, F(0), F(28));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(0), F(27));
            if (CR_BIT(ctx, 0)) {
                FS(1, F(0) - F(28));
                LFS(0, R(26) + 40);
                R(0) = gm_u32(D_8042A014);
                R(4) = 0;
                LFS(2, R(26) + 36);
                FS(0, F(1) * F(0));
                CMPU(R(0), R(26));
                STFS(f + 16, 1);
                FS(0, F(0) / F(2));
                STFS(f + 20, 0);
                FS(31, F(0) + F(31));
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, R(30) & 0xFFFFFFFDu);
                }
                R(0) = R(30) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(30) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2) || (R(0) = gm_u8(R(25) + 49), CMPS(R(0), 0) != 0)) {
                        R(0) = R(30) & 0x8u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = R(30) & 0x4u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(25) + 4);
                                LFS(1, R(26) + 56);
                                LFS(0, R(3) + 236);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    NV_R(28, R(28) & 0xFFFFFFFEu);
                                }
                            }
                        } else {
                            NV_R(28, R(28) & 0xFFFFFFFEu);
                        }
                        R(0) = R(28) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            FS(0, F(31) + F(29));
                            LFS(1, f + 40);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                FS(0, F(31) - F(30));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    if (CMPS(R(27), 0) == 0) {
                                        R(4) = 1;
                                    } else {
                                        cr_fcmp(ctx, 0, F(1), F(31));
                                        if (CR_BIT(ctx, 0)) {
                                            R(4) = 1;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        LFS(0, f + 40);
                        cr_fcmp(ctx, 0, F(0), F(31));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 4);
                            LFS(1, R(26) + 48);
                            LFS(0, R(3) + 188);
                            cr_fcmp(ctx, 0, F(0), F(1));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(4) = 1;
                            }
                        }
                    }
                } else {
                    LFS(0, F_1_CC50);
                    LFS(1, f + 40);
                    FS(0, F(0) + F(31));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(27), 0) == 0) {
                            R(4) = 1;
                        } else {
                            cr_fcmp(ctx, 0, F(1), F(31));
                            if (CR_BIT(ctx, 0)) {
                                R(4) = 1;
                            }
                        }
                    }
                }
                if (CMPS(R(4), 0) != 0) {
                    LFS(1, f + 16);
                    LFS(0, f + 20);
                    FS(1, F(1) * F(1));
                    R(0) = gm_s16(R(26) + 64);
                    FS(0, F(0) * F(0));
                    gm_set_u16(R(25) + 44, R(0));
                    FS(1, F(1) + F(0));
                    BL(0x800DA0A4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                    CMPS(R(29), 0);
                    STFS(R(25) + 36, 1);
                    if (!CR_BIT(ctx, 2)) {
                        F(1) = frsp(F(1));
                        LFS(0, F_8_CC4C);
                        FS(0, F(1) - F(0));
                        STFS(R(25) + 36, 0);
                    }
                    LFS(0, f + 32);
                    R(3) = 1;
                    STFS(R(25) + 40, 0);
                    LFS(0, f + 32);
                    FS(0, F(31) - F(0));
                    STFS(R(31) + 4, 0);
                    R(11) = (f + 80);
                    return;
                }
            }
        }
    }
    R(3) = 0;
    R(11) = (f + 80);
}

/* 0x800DA130: calls fn_800D9D40, getLoopPosX__10dScStage_cFf, fn_80072DB0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_800B3000, fn_800D9D00 */
static void sys_da130(GM_CTX) {
    I2_FN(0x800DA130u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 128);
    R(0) = gm_u32(R(4) + 60);
    FMR(26, 1);
    NV_R(29, gm_u32(R(3) + 8));
    NV_R(22, R(3));
    NV_R(28, R(0) & 0xFFFFu);
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(26, R(7));
    R(4) = R(28);
    BL(0x800DA1A0u, hle_fn_800D9D40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        R(11) = (f + 128);
        return;
    }
    R(0) = R(28) & 0x4000u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2) || (R(3) = gm_u32(R(22) + 24), CMPS(R(3), 0) == 0))) {
        R(3) = gm_u32(R(3) + 8);
        R(0) = gm_u32(R(3) + 0);
        R(0) = R(0) & 0x8000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            R(11) = (f + 128);
            return;
        }
    }
    LFS(1, R(29) + 0);
    LFS(0, R(29) + 8);
    LFS(2, R(29) + 4);
    STFS(f + 52, 1);
    STFS(f + 56, 2);
    STFS(f + 60, 0);
    BL(0x800DA1F8u, hle_getLoopPosX__10dScStage_cFf);
    LFS(0, F_0_CC38);
    R(4) = (f + 40);
    STFS(f + 40, 0);
    STFS(f + 44, 0);
    STFS(f + 48, 0);
    STFS(f + 52, 1);
    R(3) = gm_u32(R(22) + 24);
    BL(0x800DA218u, fn_80072DB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, f + 56);
        LFS(0, f + 48);
        FS(0, F(1) + F(0));
        STFS(f + 56, 0);
    }
    LFS(0, R(23) + 28);
    R(0) = R(28) & 0x2000u;
    CR0(ctx, R(0));
    LFS(1, R(23) + 20);
    FS(31, F(26) + F(0));
    LFS(29, R(23) + 32);
    FS(30, F(26) + F(1));
    NV_R(31, gm_s16(R(23) + 64));
    LFS(28, F_8_CC4C);
    LFS(27, F_1_CC50);
    if (!CR_BIT(ctx, 2)) {
        LFS(28, F_16);
    }
    if (CMPS(R(26), 0) != 0) {
        gm_set_u16(f + 14, R(31));
        R(3) = (f + 14);
        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800DA27Cu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, F_8_CC4C);
        R(3) = (f + 12);
        gm_set_u16(f + 12, R(31));
        FS(26, F(0) * F(1));
        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800DA29Cu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, F_8_CC4C);
        R(0) = R(28) & 0x800u;
        CR0(ctx, R(0));
        FS(0, F(0) * F(1));
        if (!CR_BIT(ctx, 2)) {
            NV_R(26, 0);
        } else {
            FS(31, F(31) - F(26));
            FS(29, F(29) - F(0));
        }
        R(0) = R(28) & 0x400u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            FS(30, F(30) + F(26));
        }
    }
    LFS(0, R(23) + 24);
    NV_R(30, -(int32_t)R(31));
    FS(1, F(30) - F(31));
    R(3) = (f + 32);
    FS(2, F(0) - F(29));
    R(4) = (int16_t)R(30);
    BL(0x800DA2E4u, fn_800B3000);
    LFS(1, f + 52);
    R(3) = (f + 24);
    LFS(0, f + 56);
    R(4) = (int16_t)R(30);
    FS(1, F(1) - F(31));
    FS(2, F(0) - F(29));
    BL(0x800DA300u, fn_800B3000);
    R(3) = R(22);
    R(4) = R(23);
    BL(0x800DA30Cu, hle_fn_800D9D00);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, f + 24);
        LFS(0, F_0_CC38);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, f + 32);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u32(D_8042A014);
                NV_R(27, 0);
                if (CMPU(R(0), R(23)) == 0) {
                    NV_R(28, R(28) & 0xFFFDu);
                    CR0(ctx, R(28));
                }
                R(0) = R(28) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(28) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2) || (R(0) = gm_u8(R(22) + 49), CMPS(R(0), 0) != 0)) {
                        R(0) = R(28) & 0x8u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = R(28) & 0x4u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(22) + 4);
                                LFS(1, R(23) + 56);
                                LFS(0, R(3) + 236);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    NV_R(25, R(25) & 0xFFFFFFFEu);
                                }
                            }
                        } else {
                            NV_R(25, R(25) & 0xFFFFFFFEu);
                        }
                        R(0) = R(25) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = gm_u32(R(22) + 4);
                            R(3) = (f + 16);
                            R(4) = (int16_t)R(30);
                            LFS(1, R(5) + 184);
                            LFS(0, R(5) + 188);
                            FS(1, F(1) - F(31));
                            FS(2, F(0) - F(29));
                            BL(0x800DA420u, fn_800B3000);
                            LFS(1, f + 20);
                            LFS(0, F_M1_CC64);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                NV_R(25, R(25) & 0xFFFFFFFEu);
                            }
                        }
                        R(0) = R(25) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, f + 28);
                            cr_fcmp(ctx, 0, F(1), F(27));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                ctx->f[0].u = ctx->f[28].u ^ 0x8000000000000000ull;
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    if (CMPS(R(24), 0) == 0) {
                                        NV_R(27, 1);
                                    } else {
                                        LFS(0, F_0_CC38);
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 0)) {
                                            NV_R(27, 1);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        LFS(1, f + 28);
                        LFS(0, F_0_CC38);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(22) + 4);
                            LFS(1, R(23) + 48);
                            LFS(0, R(3) + 188);
                            cr_fcmp(ctx, 0, F(0), F(1));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                NV_R(27, 1);
                            }
                        }
                    }
                } else {
                    LFS(1, f + 28);
                    LFS(0, F_1_CC50);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(24), 0) == 0) {
                            NV_R(27, 1);
                        } else {
                            LFS(0, F_0_CC38);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                NV_R(27, 1);
                            }
                        }
                    }
                }
                if (CMPS(R(27), 0) != 0) {
                    R(0) = gm_s16(R(23) + 64);
                    CMPS(R(26), 0);
                    gm_set_u16(R(22) + 44, R(0));
                    LFS(1, f + 24);
                    STFS(R(22) + 36, 1);
                    LFS(0, f + 48);
                    STFS(R(22) + 40, 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, F_8_CC4C);
                        FS(0, F(1) - F(0));
                        STFS(R(22) + 36, 0);
                    }
                    gm_set_u16(f + 10, R(31));
                    R(3) = (f + 10);
                    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
                    LFS(0, F_0_00390625);
                    FS(1, F(0) * F(1));
                    BL(0x800DA4C4u, hle_CosFIdx__Q24nw4r4mathFf);
                    LFS(0, R(22) + 36);
                    R(3) = (f + 8);
                    FS(0, F(0) * F(1));
                    FS(0, F(31) + F(0));
                    STFS(R(29) + 0, 0);
                    gm_set_u16(f + 8, R(31));
                    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
                    LFS(0, F_0_00390625);
                    FS(1, F(0) * F(1));
                    BL(0x800DA4ECu, hle_SinFIdx__Q24nw4r4mathFf);
                    LFS(2, R(22) + 36);
                    R(3) = 1;
                    LFS(0, f + 48);
                    FS(1, F(2) * F(1));
                    FS(1, F(29) + F(1));
                    FS(0, F(1) - F(0));
                    STFS(R(29) + 4, 0);
                    R(11) = (f + 128);
                    return;
                }
            }
        }
    }
    R(0) = R(28) & 0x4000u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2) || (R(3) = gm_u32(R(22) + 24), CMPS(R(3), 0) == 0))) {
        R(5) = gm_u32(R(3) + 8);
        R(3) = 0x43300000u;
        gm_set_u32(f + 64, R(3));
        R(6) = 0;
        R(4) = gm_u32(R(5) + 4);
        R(0) = gm_u32(R(5) + 8);
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(f + 68, R(4));
        R(0) = R(0) ^ 0x80000000u;
        LFD(4, D_4_5036e15_CC40);
        LFD(0, f + 64);
        gm_set_u32(f + 76, R(0));
        FS(2, F(0) - F(4));
        LFS(3, F_4096);
        gm_set_u32(f + 72, R(3));
        LFS(1, f + 52);
        LFD(0, f + 72);
        FS(2, F(2) / F(3));
        FS(0, F(0) - F(4));
        FS(2, F(1) + F(2));
        FS(0, F(0) / F(3));
        cr_fcmp(ctx, 0, F(2), F(31));
        FS(0, F(1) + F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(2), F(30));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(6) = 1;
            }
        }
        cr_fcmp(ctx, 0, F(0), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(0), F(30));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(6) = 1;
            }
        }
        if (CMPS(R(6), 0) != 0) {
            LFS(1, f + 28);
            cr_fcmp(ctx, 0, F(1), F(27));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                ctx->f[0].u = ctx->f[28].u ^ 0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, f + 24);
                    CMPS(R(26), 0);
                    STFS(R(22) + 36, 1);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, F_8_CC4C);
                        FS(0, F(1) - F(0));
                        STFS(R(22) + 36, 0);
                    }
                    R(3) = 1;
                    R(11) = (f + 128);
                    return;
                }
            }
        }
    }
    R(3) = 0;
    R(11) = (f + 128);
}

/* 0x800DA650: calls FrSqrt__Q24nw4r4mathFf */
static void sys_da650(GM_CTX) {
    I2_FN(0x800DA650u);
    R(0) = ctx->lr;
    FS(3, F(1) * F(1));
    LFS(1, F_0_CC38);
    FS(0, F(2) * F(2));
    FS(31, F(3) - F(0));
    cr_fcmp(ctx, 0, F(31), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        FMR(1, 31);
        BL(0x800DA68Cu, hle_FrSqrt__Q24nw4r4mathFf);
        FS(1, F(31) * F(1));
    }
}

/* 0x800DA6B0: calls fn_800D9D40, fn_80072DB0, sqrt__Q23EGG7Math_f_Ff, fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_800D9B60, fn_800DA650 */
static void sys_da6b0(GM_CTX) {
    I2_FN(0x800DA6B0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    NV_R(31, gm_u32(R(4) + 60));
    NV_R(29, R(4));
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(28, R(3));
    R(4) = R(31) & 0xFFFFu;
    BL(0x800DA6ECu, hle_fn_800D9D40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        R(11) = (f + 64);
        return;
    }
    R(4) = gm_u8(R(29) + 69);
    R(3) = gm_u8(R(28) + 46);
    R(0) = R(3) &R(4);
    CR0(ctx, R(0));
    if (!(!(!CR_BIT(ctx, 2) || CMPU(R(3), 0x3u) == 0) && CMPU(R(4), 0x3u) != 0)) {
        R(3) = gm_u8(R(28) + 50);
        R(0) = gm_u8(R(29) + 74);
        if (CMPU(R(3), R(0)) == 0) {
            R(3) = gm_u32(R(28) + 4);
            R(0) = gm_u32(R(29) + 4);
            if (CMPU(R(3), R(0)) != 0) {
                LFS(2, R(30) + 0);
                R(4) = (f + 24);
                LFS(1, R(30) + 4);
                LFS(0, F_0_CC38);
                STFS(f + 24, 0);
                STFS(f + 28, 0);
                STFS(f + 32, 0);
                STFS(f + 16, 2);
                R(3) = gm_u32(R(28) + 24);
                STFS(f + 20, 1);
                BL(0x800DA768u, fn_80072DB0);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, f + 20);
                    LFS(0, f + 32);
                    FS(0, F(1) + F(0));
                    STFS(f + 20, 0);
                }
                LFS(2, f + 16);
                LFS(0, R(29) + 84);
                LFS(1, f + 20);
                FS(2, F(2) - F(0));
                LFS(0, R(29) + 88);
                FS(0, F(1) - F(0));
                STFS(f + 16, 2);
                FS(1, F(2) * F(2));
                STFS(f + 20, 0);
                FS(0, F(0) * F(0));
                FS(1, F(1) + F(0));
                BL(0x800DA7B0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                R(0) = R(31) & 0x1u;
                CR0(ctx, R(0));
                LFS(31, R(29) + 100);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, F_1_CC50);
                    FS(0, F(0) + F(31));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, F_8_CC4C);
                        FS(0, F(31) - F(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(1, f + 20);
                            LFS(2, f + 16);
                            BL(0x800DA894u, hle_fn_801611C0);
                            R(0) = (int16_t)R(3);
                            CR0(ctx, R(0));
                            NV_R(27, R(3));
                            if (!CR_BIT(ctx, 0)) {
                                R(5) = gm_u32(R(29) + 104);
                                R(4) = gm_s16(R(29) + 64);
                                R(0) = gm_u32(R(29) + 108);
                                R(4) = R(4) - R(5);
                                R(4) = R(3) - R(4);
                                R(4) = R(4) & 0xFFFFu;
                                if (CMPS(R(4), R(0)) < 0) {
                                    R(0) = gm_u32(D_8042A014);
                                    if (CMPU(R(0), R(29)) != 0) {
                                        gm_set_u16(f + 10, R(3));
                                        R(3) = (f + 10);
                                        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
                                        LFS(0, F_0_00390625);
                                        FS(1, F(0) * F(1));
                                        BL(0x800DA954u, hle_CosFIdx__Q24nw4r4mathFf);
                                        gm_set_u16(f + 8, R(27));
                                        R(3) = (f + 8);
                                        FS(30, F(31) * F(1));
                                        psq_l(ctx, base, 1, R(3) + 0, 1, 3);
                                        LFS(0, F_0_00390625);
                                        FS(1, F(0) * F(1));
                                        BL(0x800DA970u, hle_SinFIdx__Q24nw4r4mathFf);
                                        FS(2, F(31) * F(1));
                                        LFS(0, R(29) + 88);
                                        LFS(1, D_8042A010);
                                        FS(0, F(2) + F(0));
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                        if (!CR_BIT(ctx, 2)) {
                                            STFS(R(28) + 28, 30);
                                            R(0) = R(27) + -16384;
                                            R(3) = R(28);
                                            R(5) = R(31) & 0xFFFFu;
                                            STFS(R(28) + 32, 2);
                                            R(4) = (int16_t)R(0);
                                            LFS(0, R(29) + 84);
                                            FS(0, F(30) + F(0));
                                            STFS(R(30) + 0, 0);
                                            LFS(1, R(29) + 88);
                                            LFS(0, f + 32);
                                            FS(1, F(2) + F(1));
                                            STFS(D_8042A010, 1);
                                            FS(0, F(1) - F(0));
                                            STFS(R(30) + 4, 0);
                                            BL(0x800DA9D4u, hle_fn_800D9B60);
                                            LFS(0, f + 32);
                                            R(3) = 1;
                                            STFS(R(28) + 40, 0);
                                            R(11) = (f + 64);
                                            return;
                                        }
                                        R(3) = 0;
                                        R(11) = (f + 64);
                                        return;
                                    }
                                    FMR(1, 31);
                                    LFS(2, f + 16);
                                    R(3) = R(28);
                                    BL(0x800DA8DCu, hle_fn_800DA650);
                                    LFS(0, R(29) + 88);
                                    LFS(2, D_8042A010);
                                    FS(0, F(1) + F(0));
                                    cr_fcmp(ctx, 0, F(2), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    if (!CR_BIT(ctx, 2)) {
                                        LFS(2, f + 16);
                                        STFS(R(28) + 28, 2);
                                        STFS(R(28) + 32, 1);
                                        LFS(3, R(29) + 88);
                                        LFS(0, f + 32);
                                        FS(3, F(1) + F(3));
                                        STFS(D_8042A010, 3);
                                        FS(0, F(3) - F(0));
                                        STFS(R(30) + 4, 0);
                                        BL(0x800DA924u, hle_fn_801611C0);
                                        R(0) = R(3) + -16384;
                                        R(3) = R(28);
                                        R(4) = (int16_t)R(0);
                                        R(5) = R(31) & 0xFFFFu;
                                        BL(0x800DA938u, hle_fn_800D9B60);
                                        LFS(0, f + 32);
                                        R(3) = 1;
                                        STFS(R(28) + 40, 0);
                                        R(11) = (f + 64);
                                        return;
                                    }
                                    R(3) = 0;
                                    R(11) = (f + 64);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    cr_fcmp(ctx, 0, F(1), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, f + 20);
                        LFS(0, F_0_CC38);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            FMR(1, 31);
                            LFS(2, f + 16);
                            R(3) = R(28);
                            BL(0x800DA7ECu, hle_fn_800DA650);
                            LFS(3, R(29) + 88);
                            LFS(2, R(30) + 4);
                            LFS(0, f + 32);
                            FS(3, F(1) + F(3));
                            FS(0, F(2) + F(0));
                            cr_fcmp(ctx, 0, F(0), F(3));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                LFS(0, D_8042A010);
                                cr_fcmp(ctx, 0, F(0), F(3));
                                if (CR_BIT(ctx, 0)) {
                                    LFS(2, f + 16);
                                    STFS(R(28) + 28, 2);
                                    STFS(R(28) + 32, 1);
                                    LFS(3, R(29) + 88);
                                    LFS(0, f + 32);
                                    FS(3, F(1) + F(3));
                                    STFS(D_8042A010, 3);
                                    FS(0, F(3) - F(0));
                                    STFS(R(30) + 4, 0);
                                    BL(0x800DA840u, hle_fn_801611C0);
                                    R(0) = R(3) + -16384;
                                    R(3) = R(28);
                                    R(4) = (int16_t)R(0);
                                    R(5) = R(31) & 0xFFFFu;
                                    BL(0x800DA854u, hle_fn_800D9B60);
                                    LFS(0, f + 32);
                                    R(3) = 1;
                                    STFS(R(28) + 40, 0);
                                    R(11) = (f + 64);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 0;
    R(11) = (f + 64);
}

/* 0x800DAA10: calls fn_800DAC40, fn_800DAB40; uses BASICCOLLIDER_GLOBALLISTHEAD */
static void sys_daa10(GM_CTX) {
    I2_FN(0x800DAA10u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    NV_R(30, gm_u32(BASICCOLLIDER_GLOBALLISTHEAD));
    NV_R(31, 0);
    LFS(31, F_M10000);
    NV_R(23, R(3));
    gm_set_u16(R(5) + 0, R(31));
    NV_R(24, R(4));
    NV_R(25, R(5));
    NV_R(26, R(6));
    NV_R(27, R(7));
    NV_R(28, R(8));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(30) + 74);
        if (CMPU(R(26), R(0)) == 0) {
            R(0) = gm_u8(R(30) + 69);
            R(0) = R(27) &R(0);
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) || (R(4) = (int8_t)R(28), CMPS(R(4), -1) != 0 && (R(0) = gm_u8(R(30) + 71), CMPS(R(4), R(0)) != 0)))) {
                R(0) = gm_u8(R(30) + 66);
                if (CMPU(R(0), 0x3u) > 0) {
                    if (CMPU(R(0), 0x4u) == 0) {
                        R(3) = R(30);
                        R(4) = R(23);
                        R(5) = (f + 8);
                        R(6) = (f + 12);
                        BL(0x800DAAC8u, hle_fn_800DAC40);
                    }
                } else {
                    R(3) = R(30);
                    R(4) = R(23);
                    R(5) = (f + 8);
                    R(6) = (f + 12);
                    BL(0x800DAAA8u, hle_fn_800DAB40);
                }
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, f + 12);
                    NV_R(31, 1);
                    cr_fcmp(ctx, 0, F(0), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        FMR(31, 0);
                        NV_R(29, gm_s16(f + 8));
                    }
                }
            }
        }
        NV_R(30, gm_u32(R(30) + 8));
        continue;
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        STFS(R(24) + 0, 31);
        R(3) = 1;
        gm_set_u16(R(25) + 0, R(29));
    }
    R(11) = (f + 64);
}

/* 0x800DAB40: calls getLoopPosX__10dScStage_cFf */
static void sys_dab40(GM_CTX) {
    I2_FN(0x800DAB40u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = 0;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    gm_set_u16(R(5) + 0, R(0));
    LFS(1, R(4) + 0);
    LFS(0, R(4) + 8);
    LFS(2, R(4) + 4);
    STFS(f + 16, 1);
    STFS(f + 20, 2);
    STFS(f + 24, 0);
    BL(0x800DAB90u, hle_getLoopPosX__10dScStage_cFf);
    R(0) = gm_u32(R(28) + 60);
    STFS(f + 16, 1);
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    LFS(2, R(28) + 28);
    LFS(3, R(28) + 20);
    LFS(4, R(28) + 32);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 0);
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(0), F(3));
            if (CR_BIT(ctx, 0)) {
                F(1) = frsp(F(1));
                LFS(5, R(28) + 40);
                LFS(3, R(28) + 36);
                LFS(0, F_1_CC50);
                FS(2, F(1) - F(2));
                LFS(1, f + 20);
                STFS(f + 8, 2);
                FS(2, F(2) * F(5));
                FS(2, F(2) / F(3));
                STFS(f + 12, 2);
                FS(2, F(2) + F(4));
                FS(0, F(0) + F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    STFS(R(31) + 0, 2);
                    R(3) = 1;
                    R(0) = gm_s16(R(28) + 64);
                    gm_set_u16(R(30) + 0, R(0));
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x800DAC40: calls sqrt__Q23EGG7Math_f_Ff, fn_801611C0, FrSqrt__Q24nw4r4mathFf */
static void sys_dac40(GM_CTX) {
    I2_FN(0x800DAC40u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = 0;
    NV_R(31, R(4));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(3));
    gm_set_u16(R(5) + 0, R(0));
    LFS(2, R(4) + 0);
    LFS(0, R(3) + 84);
    LFS(1, R(4) + 4);
    FS(3, F(2) - F(0));
    LFS(0, R(3) + 88);
    LFS(4, R(4) + 8);
    FS(2, F(1) - F(0));
    LFS(5, R(4) + 4);
    FS(1, F(3) * F(3));
    LFS(6, R(4) + 0);
    FS(0, F(2) * F(2));
    STFS(f + 40, 6);
    STFS(f + 20, 5);
    FS(1, F(1) + F(0));
    STFS(f + 36, 4);
    STFS(f + 8, 3);
    STFS(f + 12, 2);
    BL(0x800DACC4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(31, R(28) + 100);
    LFS(2, R(28) + 84);
    LFS(1, R(31) + 0);
    FS(0, F(2) - F(31));
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(31) + F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(1, f + 12);
            LFS(2, f + 8);
            BL(0x800DACFCu, hle_fn_801611C0);
            R(0) = (int16_t)R(3);
            CR0(ctx, R(0));
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 0)) {
                R(5) = gm_u32(R(28) + 104);
                R(4) = gm_s16(R(28) + 64);
                R(0) = gm_u32(R(28) + 108);
                R(4) = R(4) - R(5);
                R(3) = R(3) - R(4);
                R(3) = R(3) & 0xFFFFu;
                if (CMPS(R(3), R(0)) < 0) {
                    LFS(0, f + 8);
                    FS(2, F(31) * F(31));
                    LFS(1, F_0_CC38);
                    FS(0, F(0) * F(0));
                    FS(31, F(2) - F(0));
                    cr_fcmp(ctx, 0, F(31), F(1));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        FMR(1, 31);
                        BL(0x800DAD54u, hle_FrSqrt__Q24nw4r4mathFf);
                        FS(1, F(31) * F(1));
                    }
                    LFS(0, R(28) + 88);
                    { uint32_t a_ = R(31); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
                    R(0) = -(int32_t)R(0);
                    R(3) = 1;
                    FS(0, F(1) + F(0));
                    STFS(R(30) + 0, 0);
                    gm_set_u16(R(29) + 0, R(0));
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x800DADB0: calls fn_800DAE60 */
static void sys_dadb0(GM_CTX) {
    I2_FN(0x800DADB0u);
    R(0) = ctx->lr;
    R(4) = D_80318E58;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(4));
    BL(0x800DADD4u, hle_fn_800DAE60);
    R(0) = 0;
    gm_set_u32(R(31) + 60, R(0));
    R(3) = R(31);
}

/* 0x800DAE00 BasicCollider::(destructor): calls fn_800DAED0, __dl__FPv */
static void sys_dae00(GM_CTX) {
    I2_FN(0x800DAE00u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_80318E58;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x800DAE34u, hle_fn_800DAED0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DAE44u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DAE60: a leaf (its arguments' fields only) */
static void sys_dae60(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u8(R(3) + 67, R(0));
    gm_set_u8(R(3) + 74, R(0));
    gm_set_u8(R(3) + 68, R(0));
}

/* 0x800DAE80 BasicCollider::addToList: uses BASICCOLLIDER_GLOBALLISTHEAD */
static void sys_dae80(GM_CTX) {
    R(0) = gm_u8(R(3) + 68);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(BASICCOLLIDER_GLOBALLISTHEAD);
    gm_set_u32(R(3) + 8, R(4));
    CMPS(R(4), 0);
    gm_set_u32(BASICCOLLIDER_GLOBALLISTHEAD, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 12);
        gm_set_u32(R(3) + 12, R(0));
        gm_set_u32(R(4) + 12, R(3));
    } else {
        R(0) = gm_u32(D_8042A020);
        gm_set_u32(R(3) + 12, R(0));
        gm_set_u32(D_8042A020, R(3));
    }
    R(0) = 1;
    gm_set_u8(R(3) + 68, R(0));
}

/* 0x800DAED0: calls fn_800DAE60; uses BASICCOLLIDER_GLOBALLISTHEAD */
static void sys_daed0(GM_CTX) {
    R(0) = gm_u8(R(3) + 68);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 8);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(D_8042A020, R(0));
    } else {
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(4) + 12, R(0));
    }
    R(4) = gm_u32(R(3) + 12);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(BASICCOLLIDER_GLOBALLISTHEAD, R(0));
    } else {
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(4) + 8, R(0));
    }
    hle_fn_800DAE60(ctx, base);
}

/* 0x800DAF30: a leaf (its arguments' fields only) */
static void sys_daf30(GM_CTX) {

}

/* 0x800DAF40: calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf, getLoopPosX__10dScStage_cFf */
static void sys_daf40(GM_CTX) {
    I2_FN(0x800DAF40u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = (f + 10);
    NV_R(29, R(3));
    R(0) = gm_s16(R(3) + 64);
    gm_set_u16(f + 10, R(0));
    psq_l(ctx, base, 1, R(4) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DAF98u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_s16(R(29) + 64);
    R(3) = (f + 8);
    gm_set_u16(f + 8, R(0));
    FMR(30, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DAFB8u, hle_CosFIdx__Q24nw4r4mathFf);
    FMR(31, 1);
    LFS(3, R(29) + 28);
    LFS(2, R(29) + 44);
    LFS(1, R(29) + 32);
    LFS(0, R(29) + 48);
    FS(2, F(3) - F(2));
    NV_R(30, gm_u32(R(29) + 16));
    FS(0, F(1) - F(0));
    STFS(f + 12, 2);
    STFS(f + 16, 0);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u8(R(30) + 48);
        R(0) = R(3) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(R(30) + 8));
            R(0) = gm_u8(R(29) + 67);
            LFS(2, R(31) + 0);
            LFS(1, R(31) + 4);
            CMPU(R(0), 0x1u);
            LFS(0, R(31) + 8);
            STFS(f + 24, 2);
            STFS(f + 28, 1);
            STFS(f + 32, 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 36);
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                LFS(29, R(30) + 40);
                FS(1, F(0) * F(31));
                FS(28, F(0) * F(30));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(29) + 28);
                    FS(1, F(0) + F(1));
                    BL(0x800DB074u, hle_getLoopPosX__10dScStage_cFf);
                    STFS(R(31) + 0, 1);
                }
                R(0) = gm_u32(R(29) + 60);
                R(0) = R(0) & 0x40u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(29) + 32);
                    FS(0, F(0) + F(28));
                    FS(0, F(0) - F(29));
                    STFS(R(31) + 4, 0);
                }
            } else {
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + 0);
                    LFS(0, f + 12);
                    FS(0, F(1) + F(0));
                    STFS(R(31) + 0, 0);
                }
                R(0) = gm_u32(R(29) + 60);
                R(0) = R(0) & 0x40u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + 4);
                    LFS(0, f + 16);
                    FS(0, F(1) + F(0));
                    STFS(R(31) + 4, 0);
                }
            }
            R(3) = gm_u32(R(30) + 4);
            if (CMPS(R(3), 0) != 0) {
                LFS(2, R(31) + 0);
                LFS(1, f + 24);
                LFS(0, R(3) + 784);
                FS(3, F(2) - F(1));
                LFS(2, R(31) + 4);
                LFS(1, f + 28);
                FS(0, F(0) + F(3));
                FS(1, F(2) - F(1));
                STFS(R(3) + 784, 0);
                LFS(0, R(3) + 788);
                FS(0, F(0) + F(1));
                STFS(R(3) + 788, 0);
            }
        }
        NV_R(30, gm_u32(R(30) + 12));
        continue;
    }
}

/* 0x800DB120: a leaf (its arguments' fields only) */
static void sys_db120(GM_CTX) {

}

/* 0x800DB130 StandOnTopCollider::(constructor): calls fn_800DADB0 */
static void sys_db130(GM_CTX) {
    I2_FN(0x800DB130u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800DB148u, hle_fn_800DADB0);
    R(0) = 0;
    R(3) = D_80318E40;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 66, R(0));
}

/* 0x800DB180 StandOnTopCollider::init: a leaf (its arguments' fields only) */
static void sys_db180(GM_CTX) {
    CMPS(R(7), 0);
    gm_set_u32(R(3) + 4, R(4));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(7) + 0);
        FS(0, F(1) * F(0));
        STFS(R(3) + 76, 0);
        LFS(0, R(7) + 4);
        FS(0, F(2) * F(0));
        STFS(R(3) + 80, 0);
        LFS(0, R(7) + 4);
        FS(0, F(3) * F(0));
        STFS(R(3) + 84, 0);
        LFS(0, R(7) + 0);
        FS(0, F(4) * F(0));
        STFS(R(3) + 88, 0);
        LFS(0, R(7) + 0);
        FS(0, F(5) * F(0));
        STFS(R(3) + 92, 0);
    } else {
        STFS(R(3) + 76, 1);
        STFS(R(3) + 80, 2);
        STFS(R(3) + 84, 3);
        STFS(R(3) + 88, 4);
        STFS(R(3) + 92, 5);
    }
    LFS(1, R(3) + 88);
    LFS(0, R(3) + 92);
    gm_set_u16(R(3) + 64, R(5));
    FS(0, F(1) - F(0));
    gm_set_u8(R(3) + 69, R(6));
    STFS(R(3) + 52, 0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DB210: a leaf (its arguments' fields only) */
static void sys_db210(GM_CTX) {
    CMPS(R(8), 0);
    gm_set_u32(R(3) + 4, R(4));
    if (!CR_BIT(ctx, 2)) {
        LFS(4, R(5) + 0);
        LFS(0, R(8) + 0);
        FS(0, F(4) * F(0));
        STFS(R(3) + 76, 0);
        LFS(4, R(5) + 4);
        LFS(0, R(8) + 4);
        FS(0, F(4) * F(0));
        STFS(R(3) + 80, 0);
        LFS(0, R(8) + 4);
        FS(0, F(1) * F(0));
        STFS(R(3) + 84, 0);
        LFS(0, R(8) + 0);
        FS(0, F(2) * F(0));
        STFS(R(3) + 88, 0);
        LFS(0, R(8) + 0);
        FS(0, F(3) * F(0));
        STFS(R(3) + 92, 0);
    } else {
        LFS(0, R(5) + 0);
        STFS(R(3) + 76, 0);
        LFS(0, R(5) + 4);
        STFS(R(3) + 80, 0);
        STFS(R(3) + 84, 1);
        STFS(R(3) + 88, 2);
        STFS(R(3) + 92, 3);
    }
    LFS(1, R(3) + 88);
    LFS(0, R(3) + 92);
    gm_set_u16(R(3) + 64, R(6));
    FS(0, F(1) - F(0));
    gm_set_u8(R(3) + 69, R(7));
    STFS(R(3) + 52, 0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DB2B0: a leaf (its arguments' fields only) */
static void sys_db2b0(GM_CTX) {
    F(3) = frsp(F(2));
    STFS(R(3) + 92, 1);
    F(0) = frsp(F(1));
    STFS(R(3) + 88, 2);
    FS(0, F(3) - F(0));
    STFS(R(3) + 52, 0);
}

/* 0x800DB2D0: a leaf (its arguments' fields only) */
static void sys_db2d0(GM_CTX) {
    FS(0, F(1) * F(3));
    FS(1, F(2) * F(3));
    STFS(R(3) + 92, 0);
    FS(0, F(1) - F(0));
    STFS(R(3) + 88, 1);
    STFS(R(3) + 52, 0);
}

/* 0x800DB2F0: calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf, getLoopPosX__10dScStage_cFf; virtual calls */
static void sys_db2f0(GM_CTX) {
    I2_FN(0x800DB2F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = (f + 10);
    NV_R(30, R(3));
    R(0) = gm_s16(R(3) + 64);
    gm_set_u16(f + 10, R(0));
    psq_l(ctx, base, 1, R(4) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB334u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_s16(R(30) + 64);
    R(3) = (f + 8);
    gm_set_u16(f + 8, R(0));
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB354u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 28);
    FMR(30, 1);
    LFS(0, R(30) + 32);
    STFS(R(30) + 44, 2);
    NV_R(31, gm_u32(R(30) + 4));
    STFS(R(30) + 48, 0);
    LFS(1, R(31) + 172);
    BL(0x800DB374u, hle_getLoopPosX__10dScStage_cFf);
    LFS(7, R(30) + 88);
    R(3) = R(30);
    LFS(8, R(30) + 84);
    FS(6, F(7) * F(30));
    LFS(3, R(30) + 92);
    FS(4, F(8) * F(31));
    LFS(2, R(30) + 76);
    FS(0, F(3) * F(30));
    LFS(5, R(30) + 80);
    FS(6, F(6) - F(4));
    FS(0, F(0) - F(4));
    FS(4, F(7) * F(31));
    FS(7, F(2) + F(6));
    FS(6, F(8) * F(30));
    FS(2, F(2) + F(0));
    FS(7, F(1) + F(7));
    FS(4, F(4) + F(6));
    STFS(R(30) + 20, 7);
    FS(0, F(3) * F(31));
    FS(2, F(1) + F(2));
    LFS(3, R(31) + 176);
    FS(4, F(5) + F(4));
    FS(1, F(0) + F(6));
    STFS(R(30) + 28, 2);
    FS(0, F(7) - F(2));
    FS(3, F(3) + F(4));
    FS(2, F(5) + F(1));
    STFS(R(30) + 24, 3);
    LFS(1, R(31) + 176);
    FS(1, F(1) + F(2));
    STFS(R(30) + 36, 0);
    STFS(R(30) + 32, 1);
    FS(0, F(3) - F(1));
    STFS(R(30) + 40, 0);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BLCTR(0x800DB40Cu);
    LFS(1, R(30) + 32);
    R(0) = 0;
    LFS(0, R(30) + 48);
    gm_set_u32(R(30) + 16, R(0));
    FS(0, F(1) - F(0));
    gm_set_u8(R(30) + 70, R(0));
    STFS(R(30) + 56, 0);
}

/* 0x800DB450 RideableActorCollider::(constructor): calls fn_800DADB0 */
static void sys_db450(GM_CTX) {
    I2_FN(0x800DB450u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800DB468u, hle_fn_800DADB0);
    R(0) = 2;
    R(3) = D_80318E28;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 66, R(0));
}

/* 0x800DB4A0 RideableActorCollider::init: calls setPosition__21RideableActorColliderFP7Point2dP7Point2d, sqrt__Q23EGG7Math_f_Ff; virtual calls */
static void sys_db4a0(GM_CTX) {
    I2_FN(0x800DB4A0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(4));
    R(4) = (f + 16);
    LFS(0, R(5) + 4);
    LFS(1, R(5) + 0);
    R(5) = (f + 8);
    STFS(f + 16, 1);
    STFS(f + 20, 0);
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    STFS(f + 8, 1);
    STFS(f + 12, 0);
    BL(0x800DB4E4u, hle_setPosition__21RideableActorColliderFP7Point2dP7Point2d);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BLCTR(0x800DB4F8u);
    LFS(1, R(31) + 36);
    LFS(0, R(31) + 40);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x800DB510u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    STFS(R(31) + 52, 1);
}

/* 0x800DB530 RideableActorCollider::init: calls setPosition__21RideableActorColliderFffff, sqrt__Q23EGG7Math_f_Ff; virtual calls */
static void sys_db530(GM_CTX) {
    I2_FN(0x800DB530u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(4));
    BL(0x800DB54Cu, hle_setPosition__21RideableActorColliderFffff);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BLCTR(0x800DB560u);
    LFS(1, R(31) + 36);
    LFS(0, R(31) + 40);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x800DB578u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    STFS(R(31) + 52, 1);
}

/* 0x800DB590 RideableActorCollider::setPosition: a leaf (its arguments' fields only) */
static void sys_db590(GM_CTX) {
    LFS(1, R(4) + 0);
    LFS(0, R(5) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(5) + 0);
        STFS(R(3) + 76, 0);
        LFS(0, R(5) + 4);
        STFS(R(3) + 80, 0);
        LFS(0, R(4) + 0);
        STFS(R(3) + 84, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 88, 0);
    } else {
        LFS(0, R(4) + 0);
        STFS(R(3) + 76, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 80, 0);
        LFS(0, R(5) + 0);
        STFS(R(3) + 84, 0);
        LFS(0, R(5) + 4);
        STFS(R(3) + 88, 0);
        return;
    }
}

/* 0x800DB5F0 RideableActorCollider::setPosition: a leaf (its arguments' fields only) */
static void sys_db5f0(GM_CTX) {
    cr_fcmp(ctx, 0, F(1), F(3));
    if (!CR_BIT(ctx, 0)) {
        STFS(R(3) + 76, 3);
        STFS(R(3) + 80, 4);
        STFS(R(3) + 84, 1);
        STFS(R(3) + 88, 2);
    } else {
        STFS(R(3) + 76, 1);
        STFS(R(3) + 80, 2);
        STFS(R(3) + 84, 3);
        STFS(R(3) + 88, 4);
        return;
    }
}

/* 0x800DB620: calls getLoopPosX__10dScStage_cFf, fn_801611C0; virtual calls */
static void sys_db620(GM_CTX) {
    I2_FN(0x800DB620u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    LFS(1, R(3) + 28);
    LFS(0, R(3) + 32);
    STFS(R(3) + 44, 1);
    NV_R(31, gm_u32(R(3) + 4));
    STFS(R(3) + 48, 0);
    LFS(1, R(31) + 172);
    BL(0x800DB654u, hle_getLoopPosX__10dScStage_cFf);
    LFS(2, R(30) + 76);
    LFS(0, R(30) + 84);
    FS(2, F(2) + F(1));
    LFS(4, R(30) + 80);
    FS(0, F(0) + F(1));
    LFS(1, R(30) + 88);
    STFS(R(30) + 28, 2);
    LFS(3, R(31) + 176);
    FS(2, F(0) - F(2));
    FS(3, F(4) + F(3));
    STFS(R(30) + 20, 0);
    STFS(R(30) + 32, 3);
    LFS(0, R(31) + 176);
    FS(0, F(1) + F(0));
    STFS(R(30) + 36, 2);
    STFS(R(30) + 24, 0);
    FS(1, F(0) - F(3));
    STFS(R(30) + 40, 1);
    BL(0x800DB6A0u, hle_fn_801611C0);
    gm_set_u16(R(30) + 64, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BLCTR(0x800DB6B8u);
    LFS(1, R(30) + 32);
    R(0) = 0;
    LFS(0, R(30) + 48);
    gm_set_u32(R(30) + 16, R(0));
    FS(0, F(1) - F(0));
    gm_set_u8(R(30) + 70, R(0));
    STFS(R(30) + 56, 0);
}

/* 0x800DB6F0: calls fn_800DADB0 */
static void sys_db6f0(GM_CTX) {
    I2_FN(0x800DB6F0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800DB708u, hle_fn_800DADB0);
    R(0) = 4;
    R(3) = D_80318E10;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 66, R(0));
}

/* 0x800DB740: a leaf (its arguments' fields only) */
static void sys_db740(GM_CTX) {
    FS(4, F(2) - F(4));
    R(7) = R(6) + R(7);
    FS(0, F(3) - F(5));
    R(0) = 0x10000u;
    CMPS(R(7), R(0));
    gm_set_u32(R(3) + 4, R(4));
    STFS(R(3) + 100, 1);
    STFS(R(3) + 76, 2);
    STFS(R(3) + 80, 3);
    STFS(R(3) + 92, 4);
    STFS(R(3) + 96, 0);
    gm_set_u16(R(3) + 64, R(5));
    gm_set_u32(R(3) + 104, R(6));
    gm_set_u32(R(3) + 108, R(7));
    gm_set_u8(R(3) + 69, R(9));
    if (CR_BIT(ctx, 1)) {
        gm_set_u32(R(3) + 108, R(0));
    }
    LFS(0, R(3) + 92);
    R(0) = 0;
    LFS(1, F_0_CC38);
    gm_set_u8(R(3) + 114, R(8));
    cr_fcmp(ctx, 0, F(0), F(1));
    gm_set_u8(R(3) + 115, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 115, R(0));
    } else {
        LFS(0, R(3) + 96);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(3) + 115, R(0));
        }
    }
    gm_set_u16(R(3) + 112, R(5));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DB7D0: a leaf (its arguments' fields only) */
static void sys_db7d0(GM_CTX) {
    R(0) = gm_s16(R(3) + 64);
    FS(4, F(2) - F(4));
    FS(0, F(3) - F(5));
    STFS(R(3) + 100, 1);
    STFS(R(3) + 76, 2);
    STFS(R(3) + 80, 3);
    STFS(R(3) + 92, 4);
    STFS(R(3) + 96, 0);
    gm_set_u16(R(3) + 112, R(0));
    gm_set_u16(R(3) + 64, R(4));
}

/* 0x800DB800: calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf; virtual calls */
static void sys_db800(GM_CTX) {
    I2_FN(0x800DB800u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = (f + 18);
    NV_R(31, R(3));
    LFS(1, R(3) + 84);
    LFS(0, R(3) + 88);
    STFS(R(3) + 44, 1);
    NV_R(30, gm_u32(R(3) + 4));
    STFS(R(3) + 48, 0);
    R(0) = gm_s16(R(3) + 64);
    gm_set_u16(f + 18, R(0));
    psq_l(ctx, base, 1, R(4) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB854u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_s16(R(31) + 64);
    R(3) = (f + 16);
    gm_set_u16(f + 16, R(0));
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB874u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 92);
    R(4) = (f + 14);
    LFS(6, R(31) + 96);
    FS(7, F(0) * F(1));
    LFS(4, R(31) + 76);
    FS(5, F(6) * F(31));
    LFS(3, R(30) + 172);
    FS(2, F(0) * F(31));
    LFS(0, R(31) + 80);
    FS(1, F(6) * F(1));
    R(3) = gm_u32(R(31) + 104);
    FS(5, F(7) - F(5));
    R(0) = gm_s16(R(31) + 64);
    FS(1, F(2) + F(1));
    R(0) = R(0) - R(3);
    FS(2, F(4) + F(5));
    NV_R(29, R(0) & 0xFFFFu);
    FS(1, F(0) + F(1));
    FS(0, F(3) + F(2));
    STFS(R(31) + 84, 0);
    LFS(0, R(30) + 176);
    FS(0, F(0) + F(1));
    STFS(R(31) + 88, 0);
    gm_set_u16(f + 14, R(0));
    psq_l(ctx, base, 1, R(4) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB8E4u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(f + 12, R(29));
    R(3) = (f + 12);
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB900u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(3, R(31) + 100);
    R(3) = (f + 10);
    R(0) = gm_u32(R(31) + 108);
    FS(2, F(3) * F(31));
    LFS(0, R(31) + 88);
    FS(3, F(3) * F(1));
    LFS(1, R(31) + 84);
    R(0) = R(29) + R(0);
    FS(0, F(0) + F(2));
    FS(1, F(1) + F(3));
    NV_R(29, R(0) & 0xFFFFu);
    STFS(R(31) + 24, 0);
    STFS(R(31) + 20, 1);
    gm_set_u16(f + 10, R(0));
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB948u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(f + 8, R(29));
    R(3) = (f + 8);
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800DB964u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(4, R(31) + 100);
    R(3) = R(31);
    LFS(3, R(31) + 84);
    FS(1, F(4) * F(1));
    LFS(0, R(31) + 88);
    FS(2, F(4) * F(31));
    FS(1, F(3) + F(1));
    FS(0, F(0) + F(2));
    STFS(R(31) + 28, 1);
    STFS(R(31) + 32, 0);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BLCTR(0x800DB99Cu);
    R(0) = 0;
    gm_set_u32(R(31) + 16, R(0));
    gm_set_u8(R(31) + 70, R(0));
}

/* 0x800DB9D0: calls getRide__5dRc_cCFv, fn_800B3000 */
static void sys_db9d0(GM_CTX) {
    I2_FN(0x800DB9D0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 67);
    if (CMPU(R(0), 0x1u) != 0) {
        R(4) = gm_s16(R(3) + 112);
        R(0) = gm_s16(R(3) + 64);
        NV_R(28, gm_u32(R(3) + 16));
        R(0) = R(0) - R(4);
        NV_R(29, (int16_t)R(0));
        for (;;) {
            if (CMPS(R(28), 0) == 0) break;
            GM_LOOP();
            R(3) = R(28);
            BL(0x800DBB00u, hle_getRide__5dRc_cCFv);
            if (CMPU(R(3), R(31)) == 0) {
                R(0) = gm_u8(R(28) + 48);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, gm_u32(R(28) + 8));
                    R(4) = R(29);
                    LFS(2, R(28) + 32);
                    R(3) = (f + 8);
                    LFS(4, R(30) + 0);
                    LFS(3, R(30) + 4);
                    LFS(0, R(30) + 8);
                    LFS(1, R(28) + 28);
                    STFS(f + 24, 4);
                    LFS(31, R(28) + 40);
                    STFS(f + 28, 3);
                    STFS(f + 32, 0);
                    BL(0x800DBB48u, fn_800B3000);
                    LFS(2, f + 8);
                    LFS(0, R(31) + 84);
                    LFS(1, f + 12);
                    FS(0, F(2) + F(0));
                    STFS(f + 16, 2);
                    STFS(R(30) + 0, 0);
                    R(0) = gm_u32(R(31) + 60);
                    STFS(f + 20, 1);
                    R(0) = R(0) & 0x40u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(31) + 88);
                        FS(0, F(1) + F(0));
                        FS(0, F(0) - F(31));
                        STFS(R(30) + 4, 0);
                    }
                    R(3) = gm_u32(R(28) + 4);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(2, R(30) + 0);
                        LFS(1, f + 24);
                        LFS(0, R(3) + 784);
                        FS(3, F(2) - F(1));
                        LFS(2, R(30) + 4);
                        LFS(1, f + 28);
                        FS(0, F(0) + F(3));
                        FS(1, F(2) - F(1));
                        STFS(R(3) + 784, 0);
                        LFS(0, R(3) + 788);
                        FS(0, F(0) + F(1));
                        STFS(R(3) + 788, 0);
                    }
                }
            }
            NV_R(28, gm_u32(R(28) + 12));
            continue;
        }
    } else {
        R(4) = gm_u32(R(3) + 4);
        NV_R(30, gm_u32(R(3) + 16));
        LFS(3, R(4) + 172);
        LFS(2, R(4) + 184);
        LFS(1, R(4) + 176);
        LFS(0, R(4) + 188);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(f + 16, 2);
        STFS(f + 20, 0);
        for (;;) {
            if (CMPS(R(30), 0) != 0) {
                GM_LOOP();
            } else {
                break;
            }
            R(3) = R(30);
            BL(0x800DBA38u, hle_getRide__5dRc_cCFv);
            if (CMPU(R(3), R(31)) == 0) {
                R(0) = gm_u8(R(30) + 48);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(30) + 8);
                    LFS(0, f + 16);
                    LFS(1, R(3) + 0);
                    LFS(3, R(3) + 0);
                    LFS(2, R(3) + 4);
                    FS(0, F(1) + F(0));
                    LFS(1, R(3) + 8);
                    STFS(f + 24, 3);
                    STFS(R(3) + 0, 0);
                    R(0) = gm_u32(R(31) + 60);
                    STFS(f + 28, 2);
                    R(0) = R(0) & 0x40u;
                    CR0(ctx, R(0));
                    STFS(f + 32, 1);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(3) + 4);
                        LFS(0, f + 20);
                        FS(0, F(1) + F(0));
                        STFS(R(3) + 4, 0);
                    }
                    R(4) = gm_u32(R(30) + 4);
                    if (CMPS(R(4), 0) != 0) {
                        LFS(2, R(3) + 0);
                        LFS(1, f + 24);
                        LFS(0, R(4) + 784);
                        FS(3, F(2) - F(1));
                        LFS(2, R(3) + 4);
                        LFS(1, f + 28);
                        FS(0, F(0) + F(3));
                        FS(1, F(2) - F(1));
                        STFS(R(4) + 784, 0);
                        LFS(0, R(4) + 788);
                        FS(0, F(0) + F(1));
                        STFS(R(4) + 788, 0);
                    }
                }
            }
            NV_R(30, gm_u32(R(30) + 12));
            continue;
        }
    }
}

/* 0x800DBBF0: a leaf (its arguments' fields only) */
static void sys_dbbf0(GM_CTX) {

}

/* 0x800DBC00: calls __dt__13BasicColliderFv, __dl__FPv */
static void sys_dbc00(GM_CTX) {
    I2_FN(0x800DBC00u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800DBC2Cu, hle___dt__13BasicColliderFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DBC3Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DBC60: calls __dt__13BasicColliderFv, __dl__FPv */
static void sys_dbc60(GM_CTX) {
    I2_FN(0x800DBC60u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800DBC8Cu, hle___dt__13BasicColliderFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DBC9Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DBCC0: calls showFukidashi__8dGameComFii */
static void sys_dbcc0(GM_CTX) {
    I2_FN(0x800DBCC0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(4);
        R(4) = 11;
        BL(0x800DBCECu, showFukidashi__8dGameComFii_800B3600);
        R(0) = 1;
        gm_set_u8(R(31) + 0, R(0));
    }
}

/* 0x800DBD10: calls hideFukidashiTemporarily__8dGameComFiii */
static void sys_dbd10(GM_CTX) {
    I2_FN(0x800DBD10u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4);
        R(4) = 11;
        R(5) = 0;
        BL(0x800DBD40u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
        R(0) = 0;
        gm_set_u8(R(31) + 0, R(0));
    }
}

/* 0x800DBD60: a leaf (its arguments' fields only) */
static void sys_dbd60(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, R(0));
    gm_set_u8(R(3) + 1, R(0));
    gm_set_u8(R(3) + 2, R(0));
}

/* 0x800DBD80: calls hideFukidashiForLevel__8dGameComFiii, fn_800DBCC0, fn_800DBD10 */
static void sys_dbd80(GM_CTX) {
    I2_FN(0x800DBD80u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(6) = gm_u8(R(3) + 2);
    if (CMPU(R(6), 0x2u) >= 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 1, R(0));
        return;
    }
    if (!(CMPS(R(4), R(5)) != 0 || (R(0) = gm_u8(R(3) + 1), CMPS(R(0), 0) == 0))) {
        R(0) = R(6) + 1;
        gm_set_u8(R(3) + 2, R(0));
        if (CMPU(R(0), 0x2u) >= 0) {
            R(3) = R(4);
            R(4) = 11;
            R(5) = 0;
            BL(0x800DBDD4u, hideFukidashiForLevel__8dGameComFiii_800B3720);
            R(0) = 0;
            gm_set_u8(R(31) + 0, R(0));
            gm_set_u8(R(31) + 1, R(0));
            return;
        }
    }
    if (CMPS(R(4), R(5)) == 0) {
        R(3) = R(31);
        BL(0x800DBE00u, hle_fn_800DBCC0);
        R(0) = 0;
        gm_set_u8(R(31) + 1, R(0));
        return;
    }
    R(3) = R(31);
    BL(0x800DBE14u, hle_fn_800DBD10);
    R(0) = 0;
    gm_set_u8(R(31) + 1, R(0));
}

/* 0x800DBE30: calls fn_800DBD60 */
static void sys_dbe30(GM_CTX) {
    I2_FN(0x800DBE30u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, R(3) + 12);
    for (;;) {
        R(3) = R(31);
        BL(0x800DBE54u, hle_fn_800DBD60);
        NV_R(31, R(31) + 3);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800DBE80: calls fn_800DBD80 */
static void sys_dbe80(GM_CTX) {
    I2_FN(0x800DBE80u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, R(4));
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = R(29);
        BL(0x800DBEB4u, hle_fn_800DBD80);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 3);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800DBEE0: a leaf (its arguments' fields only) */
static void sys_dbee0(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(0) = 1;
    gm_set_u8(R(4) + 84, R(0));
    R(4) = gm_u32(R(3) + 8);
    gm_set_u8(R(4) + 84, R(0));
    R(4) = gm_u32(R(3) + 12);
    gm_set_u8(R(4) + 84, R(0));
    R(3) = gm_u32(R(3) + 16);
    gm_set_u8(R(3) + 84, R(0));
}

/* 0x800DBF10: calls fn_800B45A0, fn_801DFAE0; uses DINFO_C_M_INSTANCE */
static void sys_dbf10(GM_CTX) {
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) return;
        R(3) = gm_u32(DINFO_C_M_INSTANCE);
        if (CMPS(R(3), 0) == 0) return;
        R(0) = gm_u8(R(3) + 2907);
        if (CMPS(R(0), 0) == 0) return;
        fn_800B45A0(ctx, base);
        return;
    }
    fn_801DFAE0(ctx, base);
}

/* 0x800DBF50: calls WPADSetSpeakerVolume, fn_801DFB00, __nw__FUl, fn_800DC570; uses DREMOCONMNG_C_M_INSTANCE */
static void sys_dbf50(GM_CTX) {
    I2_FN(0x800DBF50u);
    R(0) = ctx->lr;
    R(4) = D_80318E80;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = 10;
    BL(0x800DBF80u, WPADSetSpeakerVolume_801E0F00);
    R(3) = D_800DBF10;
    BL(0x800DBF8Cu, fn_801DFB00);
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(3) = 152;
        BL(0x800DBF9Cu, __nw__FUl_802B9210);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30);
            BL(0x800DBFACu, hle_fn_800DC570);
        }
        NV_R(30, R(30) + 1);
        { uint32_t ea_ = R(31) + 4; st32(base, ea_, R(3)); R(31) = ea_; }
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    gm_set_u32(DREMOCONMNG_C_M_INSTANCE, R(29));
    R(3) = R(29);
}

/* 0x800DBFE0: calls __dl__FPv; virtual calls; uses DREMOCONMNG_C_M_INSTANCE */
static void sys_dbfe0(GM_CTX) {
    I2_FN(0x800DBFE0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(28));
        R(4) = D_80318E80;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(R(31) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                BLCTR(0x800DC040u);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        CMPS(R(29), 0);
        R(0) = 0;
        gm_set_u32(DREMOCONMNG_C_M_INSTANCE, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x800DC068u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(28);
}

/* 0x800DC090: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc090(GM_CTX) {
    I2_FN(0x800DC090u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x5Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!(CR_BIT(ctx, 2) || CR_BIT(ctx, 2))) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800DC0D0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(0) = a_ + 0xCu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) || CR_BIT(ctx, 2))) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x800DC0F4u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC104u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC120: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc120(GM_CTX) {
    I2_FN(0x800DC120u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800DC158u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC168u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC190: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc190(GM_CTX) {
    I2_FN(0x800DC190u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800DC1C4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC1D4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC1F0: calls __dl__FPv */
static void sys_dc1f0(GM_CTX) {
    I2_FN(0x800DC1F0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800DC218u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800DC230: calls __dl__FPv */
static void sys_dc230(GM_CTX) {
    I2_FN(0x800DC230u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800DC258u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800DC270: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc270(GM_CTX) {
    I2_FN(0x800DC270u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0xCu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!(CR_BIT(ctx, 2) || CR_BIT(ctx, 2))) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800DC2B0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC2C0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC2E0: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc2e0(GM_CTX) {
    I2_FN(0x800DC2E0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800DC318u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC328u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC350: calls __dt__15dStateMgrBase_cFv, __dl__FPv */
static void sys_dc350(GM_CTX) {
    I2_FN(0x800DC350u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800DC384u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DC394u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DC3B0: calls __dl__FPv */
static void sys_dc3b0(GM_CTX) {
    I2_FN(0x800DC3B0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800DC3D8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800DC3F0: calls __dl__FPv */
static void sys_dc3f0(GM_CTX) {
    I2_FN(0x800DC3F0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800DC418u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800DC430 dRemoconMng_c::create: calls fn_8016E4F0, __nw__FUl, fn_800DBF50 */
static void sys_dc430(GM_CTX) {
    I2_FN(0x800DC430u);
    R(0) = ctx->lr;
    BL(0x800DC444u, hle_fn_8016E4F0);
    NV_R(31, R(3));
    R(3) = 20;
    BL(0x800DC450u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800DC45Cu, hle_fn_800DBF50);
    }
    R(3) = R(31);
    BL(0x800DC464u, hle_fn_8016E4F0);
}

/* 0x800DC480 dRemoconMng_c::execute: calls fn_800DC970, fn_801DFBD0; virtual calls; uses DREMOCONMNG_C_M_INSTANCE */
static void sys_dc480(GM_CTX) {
    I2_FN(0x800DC480u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    NV_R(29, gm_u32(DREMOCONMNG_C_M_INSTANCE));
    NV_R(31, 0);
    NV_R(30, R(29));
    for (;;) {
        R(3) = gm_u32(R(30) + 4);
        BL(0x800DC4A8u, hle_fn_800DC970);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(28, 1);
    NV_R(27, 0);
    NV_R(31, 0);
    NV_R(30, 0x80370000u);
    for (;;) {
        R(3) = R(29) + R(31);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u8(R(3) + 84);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 92; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            BLCTR(0x800DC4ECu);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 6256;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            BLCTR(0x800DC500u);
            if (CMPS(R(3), 0) == 0) {
                NV_R(28, 0);
                break;
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(28), 0) == 0) {
        R(3) = 1;
        BL(0x800DC53Cu, fn_801DFBD0);
    } else {
        R(3) = 0;
        BL(0x800DC530u, fn_801DFBD0);
    }
    R(11) = (f + 32);
}

/* 0x800DC560: a leaf (its arguments' fields only) */
static void sys_dc560(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DC570: calls __ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c, fn_802BD370, fn_802BC920 */
static void sys_dc570(GM_CTX) {
    I2_FN(0x800DC570u);
    R(0) = ctx->lr;
    R(11) = D_80318E8C;
    R(10) = D_80318F28;
    R(9) = D_80318F68;
    R(8) = D_80318F98;
    NV_R(29, R(3) + 8);
    R(7) = D_80318FB0;
    R(0) = 3;
    NV_R(31, 0);
    NV_R(30, D_802FEAF8);
    R(12) = R(29) + 16;
    gm_set_u32(R(3) + 0, R(11));
    R(5) = R(29) + 20;
    NV_R(28, R(3));
    R(6) = D_803718B0;
    gm_set_u32(R(3) + 4, R(4));
    R(3) = R(29) + 36;
    gm_set_u32(R(29) + 4, R(4));
    R(4) = R(12);
    gm_set_u32(R(29) + 0, R(10));
    gm_set_u32(R(29) + 8, R(0));
    gm_set_u32(R(29) + 12, R(9));
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(29) + 20, R(8));
    gm_set_u32(R(29) + 24, R(7));
    gm_set_u32(R(29) + 28, R(29));
    gm_set_u32(R(29) + 32, R(31));
    BL(0x800DC614u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(10) = D_80318F38;
    R(9) = D_80318EC8;
    R(8) = D_80318EF8;
    R(7) = D_80318F10;
    R(3) = -1;
    R(0) = 1;
    gm_set_u32(R(28) + 80, R(3));
    R(5) = R(28) + 100;
    R(4) = R(28) + 96;
    gm_set_u32(R(29) + 12, R(10));
    R(3) = R(28) + 116;
    R(6) = D_80371830;
    gm_set_u8(R(28) + 84, R(0));
    gm_set_u8(R(28) + 85, R(31));
    gm_set_u32(R(28) + 92, R(9));
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(28) + 100, R(8));
    gm_set_u32(R(28) + 104, R(7));
    gm_set_u32(R(28) + 108, R(28));
    gm_set_u32(R(28) + 112, R(31));
    BL(0x800DC67Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = gm_u32(R(28) + 4);
    R(3) = D_80318E98;
    gm_set_u32(R(28) + 92, R(3));
    R(3) = gm_u32(D_8042A460);
    BL(0x800DC694u, hle_fn_802BD370);
    R(4) = 8;
    BL(0x800DC69Cu, fn_802BC920);
    R(3) = R(28);
}

/* 0x800DC6C0: a leaf (its arguments' fields only) */
static void sys_dc6c0(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u32(R(3) + 80, R(4));
    gm_set_u32(R(3) + 88, R(0));
}

/* 0x800DC6E0: a leaf (its arguments' fields only) */
static void sys_dc6e0(GM_CTX) {

}

/* 0x800DC6F0: calls fn_801E0E40; virtual calls; uses MPAD_G_CORE */
static void sys_dc6f0(GM_CTX) {
    I2_FN(0x800DC6F0u);
    R(0) = ctx->lr;
    R(4) = MPAD_G_CORE;
    NV_R(31, R(3));
    NV_R(28, gm_u32(R(3) + 4));
    R(3) = 0;
    NV_R(30, gm_u32(D_8042A460));
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    CMPS(R(28), 0);
    R(4) = gm_u32(R(4) + R(0));
    NV_R(29, gm_u8(R(4) + 116));
    if (!(CR_BIT(ctx, 0) || (R(0) = gm_u32(R(30) + 3624), CMPS(R(28), R(0)) >= 0))) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 3620);
        R(3) = R(30) + 3620;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DC764u);
    }
    R(3) = gm_u32(R(30) + 3628);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(29), R(0)) == 0) {
        R(3) = gm_u32(R(31) + 4);
        R(4) = MPAD_G_CORE;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        R(0) = gm_u8(R(4) + 2844);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 84);
            if (CMPS(R(0), 0) == 0) {
                BL(0x800DC7E0u, fn_801E0E40);
            } else {
                R(3) = gm_u32(R(31) + 88);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = R(3) + 1;
                    gm_set_u32(R(31) + 88, R(0));
                } else {
                    R(12) = gm_u32(R(31) + 92);
                    R(3) = R(31) + 92;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = D_80371870;
                    ctx->ctr = R(12);
                    BLCTR(0x800DC7CCu);
                }
            }
        }
    }
}

/* 0x800DC800: a leaf (its arguments' fields only) */
static void sys_dc800(GM_CTX) {

}

/* 0x800DC810: a leaf (its arguments' fields only) */
static void sys_dc810(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DC820: calls fn_800DCED0, fn_8016F460, fn_802D6A60, fn_802BC9A0; uses DREMOCONMNG_C_DCONNECT_C_M_ISBOOT, MPAD_G_CORE */
static void sys_dc820(GM_CTX) {
    I2_FN(0x800DC820u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x800DC83Cu, hle_fn_800DCED0);
    R(3) = gm_u32(R(31) + 4);
    BL(0x800DC844u, fn_8016F460);
    gm_set_u32(R(31) + 80, R(3));
    R(4) = 0;
    R(3) = gm_u32(R(31) + 4);
    BL(0x800DC854u, hle_fn_802D6A60);
    R(0) = gm_u8(DREMOCONMNG_C_DCONNECT_C_M_ISBOOT);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 4);
        R(3) = MPAD_G_CORE;
        LFS(1, F_1_CC70);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = 10;
        R(3) = gm_u32(R(3) + R(0));
        R(5) = 0;
        BL(0x800DC884u, fn_802BC9A0);
    }
}

/* 0x800DC8A0: calls fn_800DCEE0, fn_802D6AC0 */
static void sys_dc8a0(GM_CTX) {
    I2_FN(0x800DC8A0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x800DC8BCu, hle_fn_800DCEE0);
    R(3) = gm_u32(R(31) + 4);
    R(4) = 0;
    BL(0x800DC8C8u, fn_802D6AC0);
}

/* 0x800DC8E0: calls fn_801E0E40, fn_800DCF00, fn_8016F460; virtual calls; uses MPAD_G_CORE */
static void sys_dc8e0(GM_CTX) {
    I2_FN(0x800DC8E0u);
    R(0) = ctx->lr;
    R(4) = MPAD_G_CORE;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    R(0) = gm_u8(R(4) + 2844);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 84);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(5);
            BL(0x800DC944u, fn_801E0E40);
        }
        R(3) = R(31) + 8;
        BL(0x800DC94Cu, hle_fn_800DCF00);
        R(3) = gm_u32(R(31) + 4);
        BL(0x800DC954u, fn_8016F460);
        gm_set_u32(R(31) + 80, R(3));
    } else {
        { uint32_t ea_ = R(3) + 92; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(4) = D_80371830;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DC92Cu);
    }
}

/* 0x800DC970: a leaf (its arguments' fields only) */
static void sys_dc970(GM_CTX) {
    { uint32_t ea_ = R(3) + 92; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DC980: a leaf (its arguments' fields only) */
static void sys_dc980(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DC990: a leaf (its arguments' fields only) */
static void sys_dc990(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 85, R(0));
}

/* 0x800DC9A0: calls fn_802BC9C0; uses MPAD_G_CORE */
static void sys_dc9a0(GM_CTX) {
    I2_FN(0x800DC9A0u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 85);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        R(3) = MPAD_G_CORE;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) + R(0));
        BL(0x800DC9D8u, fn_802BC9C0);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 85, R(0));
}

/* 0x800DCA00: a leaf (its arguments' fields only) */
static void sys_dca00(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x800DCA10: a leaf (its arguments' fields only) */
static void sys_dca10(GM_CTX) {

}

/* 0x800DCA20: virtual calls; uses MPAD_G_CORE */
static void sys_dca20(GM_CTX) {
    I2_FN(0x800DCA20u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    NV_R(28, gm_u32(R(3) + 4));
    NV_R(27, R(3));
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = MPAD_G_CORE;
    R(4) = gm_u32(R(4) + R(0));
    CMPS(R(28), 0);
    NV_R(30, gm_u32(D_8042A460));
    NV_R(31, D_80371820);
    NV_R(29, gm_u8(R(4) + 116));
    R(3) = 0;
    if (!(CR_BIT(ctx, 0) || (R(0) = gm_u32(R(30) + 3624), CMPS(R(28), R(0)) >= 0))) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 3620);
        R(3) = R(30) + 3620;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DCA94u);
    }
    R(3) = gm_u32(R(30) + 3628);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(29), R(0)) == 0) {
        R(0) = R(29) + -251;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(12) = gm_u32(R(27) + 12);
            R(3) = R(27) + 12;
            R(4) = R(31) + 336;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BLCTR(0x800DCB20u);
        } else {
            if (CMPS(R(29), 1) == 0) {
                R(12) = gm_u32(R(27) + 12);
                R(3) = R(27) + 12;
                R(4) = R(31) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                BLCTR(0x800DCAE8u);
            } else {
                if (CMPS(R(29), 0) == 0) {
                    R(12) = gm_u32(R(27) + 12);
                    R(3) = R(27) + 12;
                    R(4) = R(31) + 208;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    BLCTR(0x800DCB04u);
                } else {
                    if (CMPS(R(29), 2) == 0) {
                        R(12) = gm_u32(R(27) + 12);
                        R(3) = R(27) + 12;
                        R(4) = R(31) + 336;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        BLCTR(0x800DCB20u);
                    }
                }
            }
        }
    }
    R(11) = (f + 32);
}

/* 0x800DCB40: a leaf (its arguments' fields only) */
static void sys_dcb40(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCB50: a leaf (its arguments' fields only) */
static void sys_dcb50(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x800DCB60: a leaf (its arguments' fields only) */
static void sys_dcb60(GM_CTX) {

}

/* 0x800DCB70: virtual calls; uses MPAD_G_CORE */
static void sys_dcb70(GM_CTX) {
    I2_FN(0x800DCB70u);
    R(0) = ctx->lr;
    R(4) = MPAD_G_CORE;
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 4));
    R(3) = 0;
    NV_R(31, gm_u32(D_8042A460));
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    CMPS(R(29), 0);
    R(4) = gm_u32(R(4) + R(0));
    NV_R(30, gm_u8(R(4) + 116));
    if (!(CR_BIT(ctx, 0) || (R(0) = gm_u32(R(31) + 3624), CMPS(R(29), R(0)) >= 0))) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 3620);
        R(3) = R(31) + 3620;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DCBE4u);
    }
    R(3) = gm_u32(R(31) + 3628);
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(30), R(0)) != 0) {
        return;
    }
    R(0) = R(30) + -251;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(30), 1) == 0) {
            R(12) = gm_u32(R(28) + 12);
            R(3) = R(28) + 12;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80371930;
            ctx->ctr = R(12);
            BLCTR(0x800DCC34u);
            return;
        }
        if (CMPS(R(30), 2) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(28) + 12);
    R(3) = R(28) + 12;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80371970;
    ctx->ctr = R(12);
    BLCTR(0x800DCC54u);
}

/* 0x800DCC80: a leaf (its arguments' fields only) */
static void sys_dcc80(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x800DCC90: a leaf (its arguments' fields only) */
static void sys_dcc90(GM_CTX) {

}

/* 0x800DCCA0: virtual calls; uses MPAD_G_CORE */
static void sys_dcca0(GM_CTX) {
    I2_FN(0x800DCCA0u);
    R(0) = ctx->lr;
    R(4) = MPAD_G_CORE;
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 4));
    R(3) = 0;
    NV_R(31, gm_u32(D_8042A460));
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    CMPS(R(29), 0);
    R(4) = gm_u32(R(4) + R(0));
    NV_R(30, gm_u8(R(4) + 116));
    if (!(CR_BIT(ctx, 0) || (R(0) = gm_u32(R(31) + 3624), CMPS(R(29), R(0)) >= 0))) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 3620);
        R(3) = R(31) + 3620;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DCD14u);
    }
    R(3) = gm_u32(R(31) + 3628);
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(30), R(0)) != 0) {
        return;
    }
    R(0) = R(30) + -251;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(30), 0) == 0) {
            R(12) = gm_u32(R(28) + 12);
            R(3) = R(28) + 12;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_803718F0;
            ctx->ctr = R(12);
            BLCTR(0x800DCD64u);
            return;
        }
        if (CMPS(R(30), 2) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(28) + 12);
    R(3) = R(28) + 12;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80371970;
    ctx->ctr = R(12);
    BLCTR(0x800DCD84u);
}

/* 0x800DCDB0: a leaf (its arguments' fields only) */
static void sys_dcdb0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x800DCDC0: a leaf (its arguments' fields only) */
static void sys_dcdc0(GM_CTX) {

}

/* 0x800DCDD0: virtual calls; uses MPAD_G_CORE */
static void sys_dcdd0(GM_CTX) {
    I2_FN(0x800DCDD0u);
    R(0) = ctx->lr;
    R(4) = MPAD_G_CORE;
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 4));
    R(3) = 0;
    NV_R(31, gm_u32(D_8042A460));
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    CMPS(R(29), 0);
    R(4) = gm_u32(R(4) + R(0));
    NV_R(30, gm_u8(R(4) + 116));
    if (!(CR_BIT(ctx, 0) || (R(0) = gm_u32(R(31) + 3624), CMPS(R(29), R(0)) >= 0))) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 3620);
        R(3) = R(31) + 3620;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BLCTR(0x800DCE44u);
    }
    R(3) = gm_u32(R(31) + 3628);
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    if (CMPS(R(30), R(0)) == 0) {
        if (CMPS(R(30), 1) == 0) {
            R(12) = gm_u32(R(28) + 12);
            R(3) = R(28) + 12;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80371930;
            ctx->ctr = R(12);
            BLCTR(0x800DCE88u);
        } else {
            if (CMPS(R(30), 0) == 0) {
                R(12) = gm_u32(R(28) + 12);
                R(3) = R(28) + 12;
                R(12) = gm_u32(R(12) + 24);
                R(4) = D_803718F0;
                ctx->ctr = R(12);
                BLCTR(0x800DCEA8u);
            }
        }
    }
}

/* 0x800DCED0: a leaf (its arguments' fields only) */
static void sys_dced0(GM_CTX) {

}

/* 0x800DCEE0: a leaf (its arguments' fields only) */
static void sys_dcee0(GM_CTX) {
    { uint32_t ea_ = R(3) + 12; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(4) = D_803718B0;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF00: a leaf (its arguments' fields only) */
static void sys_dcf00(GM_CTX) {
    { uint32_t ea_ = R(3) + 12; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF10: a leaf (its arguments' fields only) */
static void sys_dcf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF20: a leaf (its arguments' fields only) */
static void sys_dcf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF30: a leaf (its arguments' fields only) */
static void sys_dcf30(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF40: a leaf (its arguments' fields only) */
static void sys_dcf40(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF50: a leaf (its arguments' fields only) */
static void sys_dcf50(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF60: a leaf (its arguments' fields only) */
static void sys_dcf60(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF70: a leaf (its arguments' fields only) */
static void sys_dcf70(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF80: a leaf (its arguments' fields only) */
static void sys_dcf80(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DCF90: virtual calls */
static void sys_dcf90(GM_CTX) {
    I2_FN(0x800DCF90u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BLCTR(0x800DCFC0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}

/* 0x800DCFF0: a leaf (its arguments' fields only) */
static void sys_dcff0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x800DD000: virtual calls */
static void sys_dd000(GM_CTX) {
    I2_FN(0x800DD000u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BLCTR(0x800DD030u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}

/* 0x800DD060: a leaf (its arguments' fields only) */
static void sys_dd060(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x800DD070: a leaf (its arguments' fields only) */
static void sys_dd070(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD090: a leaf (its arguments' fields only) */
static void sys_dd090(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD0B0: a leaf (its arguments' fields only) */
static void sys_dd0b0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD0D0: a leaf (its arguments' fields only) */
static void sys_dd0d0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD0F0: a leaf (its arguments' fields only) */
static void sys_dd0f0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD110: a leaf (its arguments' fields only) */
static void sys_dd110(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD130: a leaf (its arguments' fields only) */
static void sys_dd130(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD140: a leaf (its arguments' fields only) */
static void sys_dd140(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD150: a leaf (its arguments' fields only) */
static void sys_dd150(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD160: a leaf (its arguments' fields only) */
static void sys_dd160(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD170: a leaf (its arguments' fields only) */
static void sys_dd170(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD180: a leaf (its arguments' fields only) */
static void sys_dd180(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800DD2B0: calls __ct__12dStateBase_cFPCc, __register_global_object */
static void sys_dd2b0(GM_CTX) {
    I2_FN(0x800DD2B0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 256);
    NV_R(28, D_80318E80);
    R(3) = R(28) + 456;
    NV_R(27, gm_u32(R(28) + 456));
    R(6) = R(28) + 468;
    R(5) = R(28) + 480;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, D_80371820);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 672;
    R(10) = gm_u32(R(28) + 468);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 480);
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
    BL(0x800DD334u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(f + 212));
    NV_R(31, D_80319290);
    R(12) = gm_u32(f + 216);
    NV_R(30, GM_HA(D_800DD770));
    R(11) = gm_u32(f + 220);
    R(4) = D_800DD770;
    R(10) = gm_u32(f + 200);
    R(5) = R(29) + 0;
    R(9) = gm_u32(f + 204);
    R(8) = gm_u32(f + 208);
    R(7) = gm_u32(f + 188);
    R(6) = gm_u32(f + 192);
    R(0) = gm_u32(f + 196);
    gm_set_u32(R(29) + 16, R(31));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800DD39Cu, __register_global_object_802DC780);
    R(3) = R(28) + 492;
    R(6) = R(28) + 504;
    R(5) = R(28) + 516;
    NV_R(27, gm_u32(R(28) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 716;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 516);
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
    BL(0x800DD3FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(f + 176));
    R(12) = gm_u32(f + 180);
    R(4) = R(30) + -10384;
    R(11) = gm_u32(f + 184);
    R(5) = R(29) + 64;
    R(10) = gm_u32(f + 164);
    R(9) = gm_u32(f + 168);
    R(8) = gm_u32(f + 172);
    R(7) = gm_u32(f + 152);
    R(6) = gm_u32(f + 156);
    R(0) = gm_u32(f + 160);
    gm_set_u32(R(29) + 80, R(31));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800DD458u, __register_global_object_802DC780);
    R(3) = R(28) + 528;
    R(6) = R(28) + 540;
    R(5) = R(28) + 552;
    NV_R(27, gm_u32(R(28) + 528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 760;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 552);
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
    BL(0x800DD4B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(f + 140));
    NV_R(30, D_8031925C);
    R(12) = gm_u32(f + 144);
    NV_R(31, GM_HA(D_800DD7D0));
    R(11) = gm_u32(f + 148);
    R(4) = D_800DD7D0;
    R(10) = gm_u32(f + 128);
    R(5) = R(29) + 128;
    R(9) = gm_u32(f + 132);
    R(8) = gm_u32(f + 136);
    R(7) = gm_u32(f + 116);
    R(6) = gm_u32(f + 120);
    R(0) = gm_u32(f + 124);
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
    BL(0x800DD520u, __register_global_object_802DC780);
    R(3) = R(28) + 564;
    R(6) = R(28) + 576;
    R(5) = R(28) + 588;
    NV_R(27, gm_u32(R(28) + 564));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 576);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 588);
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
    BL(0x800DD580u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(f + 104));
    R(12) = gm_u32(f + 108);
    R(4) = R(31) + -10288;
    R(11) = gm_u32(f + 112);
    R(5) = R(29) + 192;
    R(10) = gm_u32(f + 92);
    R(9) = gm_u32(f + 96);
    R(8) = gm_u32(f + 100);
    R(7) = gm_u32(f + 80);
    R(6) = gm_u32(f + 84);
    R(0) = gm_u32(f + 88);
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
    BL(0x800DD5DCu, __register_global_object_802DC780);
    R(3) = R(28) + 600;
    R(6) = R(28) + 612;
    R(5) = R(28) + 624;
    NV_R(27, gm_u32(R(28) + 600));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 612);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 624);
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
    BL(0x800DD63Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(f + 68));
    R(12) = gm_u32(f + 72);
    R(4) = R(31) + -10288;
    R(11) = gm_u32(f + 76);
    R(5) = R(29) + 256;
    R(10) = gm_u32(f + 56);
    R(9) = gm_u32(f + 60);
    R(8) = gm_u32(f + 64);
    R(7) = gm_u32(f + 44);
    R(6) = gm_u32(f + 48);
    R(0) = gm_u32(f + 52);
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
    BL(0x800DD698u, __register_global_object_802DC780);
    R(3) = R(28) + 636;
    R(6) = R(28) + 648;
    R(5) = R(28) + 660;
    NV_R(27, gm_u32(R(28) + 636));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 932;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 648);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 660);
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
    BL(0x800DD6F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(28, gm_u32(f + 32));
    R(12) = gm_u32(f + 36);
    R(7) = R(27);
    R(11) = gm_u32(f + 40);
    R(4) = R(31) + -10288;
    R(10) = gm_u32(f + 20);
    R(5) = R(29) + 320;
    R(9) = gm_u32(f + 24);
    R(8) = gm_u32(f + 28);
    R(6) = gm_u32(f + 12);
    R(0) = gm_u32(f + 16);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800DD754u, __register_global_object_802DC780);
    R(11) = (f + 256);
}

/* ==== 0x800DE940-0x800DF680: dRes_c / dResMng_c (the rest: the resource info and the archive loader, d_res_info.cpp) ==== */

/* 0x800DE970: calls VIWaitForRetrace, fn_800DE9F0, __dl__FPv */
static void sys_de970(GM_CTX) {
    I2_FN(0x800DE970u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 36);
        R(0) = gm_u8(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            for (;;) {
                BL(0x800DE9A8u, VIWaitForRetrace_801BCCF0);
                R(3) = gm_u32(R(30) + 36);
                R(0) = gm_u8(R(3) + 8);
                if (CMPS(R(0), 0) != 0) break;
                GM_LOOP();
            }
        }
        R(3) = R(30);
        BL(0x800DE9C0u, hle_fn_800DE9F0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DE9D0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DEF70: calls __destroy_new_array, __dl__FPv */
static void sys_def70(GM_CTX) {
    I2_FN(0x800DEF70u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = D_800DE970;
            BL(0x800DEFACu, __destroy_new_array_802DCB10);
            R(0) = 0;
            gm_set_u32(R(30) + 0, R(0));
            gm_set_u16(R(30) + 4, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DEFC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800DF3A0: calls memcpy */
static void sys_df3a0(GM_CTX) {
    R(0) = R(3);
    R(3) = R(4);
    R(4) = R(0);
    memcpy_80004364(ctx, base);
}

/* ==== 0x800DF680-0x800DF860: the unit after the archive loader (by use) ==== */

/* 0x800DF6E0: calls fn_800DEF70, __dl__FPv; uses DVDCLASS */
static void sys_df6e0(GM_CTX) {
    I2_FN(0x800DF6E0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(DVDCLASS, R(0));
        R(4) = -1;
        R(3) = R(3) + 4;
        BL(0x800DF718u, hle_fn_800DEF70);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800DF728u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* ==== 0x800DF860-0x800E19B0: dSaveMng_c (the rest) and dsChrLib (the character animation helpers) ==== */

/* 0x800DF860: a leaf (its arguments' fields only) */
static void sys_df860(GM_CTX) {
    gptr f = R(1);    /* (the caller's frame: stack arguments) */
    R(0) = gm_s16(f + 10);
    gm_set_u16(R(3) + 0, R(9));
    gm_set_u16(R(3) + 2, R(8));
    gm_set_u16(R(3) + 4, R(5));
    gm_set_u16(R(3) + 6, R(6));
    gm_set_u16(R(3) + 8, R(7));
    gm_set_u16(R(3) + 10, R(10));
    gm_set_u16(R(3) + 12, R(0));
    gm_set_u16(R(3) + 14, R(4));
}

/* 0x800DF890: a leaf (its arguments' fields only) */
static void sys_df890(GM_CTX) {
    R(5) = gm_s16(R(3) + 2);
    R(0) = gm_s16(R(3) + 4);
    R(4) = -(int32_t)R(5);
    R(6) = gm_s16(R(3) + 0);
    R(0) = divw((int32_t)R(4), (int32_t)R(0));
    R(4) = gm_s16(R(3) + 6);
    R(0) = (int16_t)R(0);
    R(6) = R(6) + R(0);
    R(0) = (int16_t)R(6);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(6) = R(6) - R(4);
        R(0) = (int16_t)R(6);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(6) = 0;
        }
    } else {
        R(6) = R(6) + R(4);
        R(0) = (int16_t)R(6);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            R(6) = 0;
        }
    }
    R(4) = gm_s16(R(3) + 8);
    R(0) = (int16_t)R(6);
    if (CMPS(R(0), R(4)) <= 0) {
        R(4) = -(int32_t)R(4);
        if (CMPS(R(0), R(4)) < 0) {
            R(6) = (int16_t)R(4);
        }
    } else {
        R(6) = R(4);
    }
    R(8) = gm_s16(R(3) + 10);
    R(4) = (int16_t)R(6);
    R(9) = gm_s16(R(3) + 12);
    R(7) = 0;
    R(0) = -(int32_t)R(8);
    if (CMPS(R(4), R(0)) <= 0 || CMPS(R(4), R(8)) >= 0) {
        R(5) = R(5) + R(6);
    } else {
        if (CMPS(R(5), 0) >= 0) {
            R(5) = R(5) - R(8);
            R(0) = (int16_t)R(5);
            if (CMPS(R(0), R(9)) < 0) {
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
            }
        } else {
            R(5) = R(5) + R(8);
            R(0) = -(int32_t)R(9);
            R(4) = (int16_t)R(5);
            if (CMPS(R(4), R(0)) > 0) {
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
            }
        }
    }
    gm_set_u16(R(3) + 0, R(6));
    gm_set_u16(R(3) + 2, R(5));
    gm_set_u32(R(3) + 16, R(7));
    R(3) = R(5);
}

/* 0x800DF990: calls fn_80168400, fn_80164F00, fn_800DFA40; virtual calls; uses NW4R_G3D_ANMOBJCHRRES_TYPE_NAME */
static void sys_df990(GM_CTX) {
    I2_FN(0x800DF990u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = NW4R_G3D_ANMOBJCHRRES_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800DF9ECu);
    }
    R(3) = R(28);
    BL(0x800DF9F4u, hle_fn_80168400);
    gm_set_u32(f + 12, R(3));
    R(4) = R(30);
    R(3) = (f + 12);
    BL(0x800DFA04u, hle_fn_80164F00);
    CMPS(R(3), -1);
    R(5) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(6) = R(31);
        BL(0x800DFA20u, hle_fn_800DFA40);
    }
}

/* 0x800DFA40: calls fn_80168400; virtual calls; uses NW4R_G3D_ANMOBJCHRRES_TYPE_NAME */
static void sys_dfa40(GM_CTX) {
    I2_FN(0x800DFA40u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(27, R(3));
    NV_R(28, R(5));
    NV_R(29, R(6));
    CMPS(R(31), 0);
    NV_R(30, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = NW4R_G3D_ANMOBJCHRRES_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800DFA94u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(3) = R(27);
    BL(0x800DFAB8u, hle_fn_80168400);
    gm_set_u32(f + 12, R(3));
    R(3) = R(31);
    R(5) = R(28);
    R(6) = R(29);
    R(12) = gm_u32(R(31) + 0);
    R(4) = (f + 12);
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    BLCTR(0x800DFADCu);
    R(11) = (f + 48);
}

/* 0x800DFB00 dsChrLib::bindAnimToNodeList: calls fn_800DF990 */
static void sys_dfb00(GM_CTX) {
    I2_FN(0x800DFB00u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(31, R(6));
    NV_R(29, R(7));
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(26);
        R(4) = R(27);
        R(6) = R(29);
        BL(0x800DFB44u, hle_fn_800DF990);
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 1);
        continue;
    }
    R(11) = (f + 32);
}

/* 0x800DFB70: calls fn_800DFA40 */
static void sys_dfb70(GM_CTX) {
    I2_FN(0x800DFB70u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(31, R(6));
    NV_R(29, R(7));
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(26);
        R(4) = R(27);
        R(6) = R(29);
        BL(0x800DFBB4u, hle_fn_800DFA40);
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 1);
        continue;
    }
    R(11) = (f + 32);
}

/* 0x800DFBE0 dsChrLib::releaseAnim: virtual calls; uses NW4R_G3D_ANMOBJCHRRES_TYPE_NAME */
static void sys_dfbe0(GM_CTX) {
    I2_FN(0x800DFBE0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, 0);
    NV_R(31, gm_u32(R(3) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_ANMOBJCHRRES_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800DFC28u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
    }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    BLCTR(0x800DFC58u);
}

/* 0x800DFC70: calls GetResNode__Q34nw4r3g3d6ResMdlCFi */
static void sys_dfc70(GM_CTX) {
    I2_FN(0x800DFC70u);
    R(0) = ctx->lr;
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = -1;
    } else {
        BL(0x800DFC8Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        R(0) = gm_u32(R(3) + 96);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        if (CMPS(R(3), 0) == 0) {
            R(3) = -1;
        } else {
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = gm_u32(R(3) + 12);
            }
        }
    }
}

/* 0x800DFCE0: calls fn_80168400, fn_800DFC70 */
static void sys_dfce0(GM_CTX) {
    I2_FN(0x800DFCE0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(4));
    BL(0x800DFCF8u, hle_fn_80168400);
    gm_set_u32(f + 8, R(3));
    R(4) = R(31);
    R(3) = (f + 8);
    BL(0x800DFD08u, hle_fn_800DFC70);
}

/* 0x800DFD20: a leaf (its arguments' fields only) */
static void sys_dfd20(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(3) = 0;
    if (CMPS(R(4), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(4) + 96);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
    } else {
        R(4) = R(4) + R(0);
    }
    if (CMPS(R(4), 0) == 0) return;
    R(0) = gm_u32(R(4) + 100);
    R(3) = 1;
    if (CMPS(R(0), 0) == 0) {
        R(6) = 0;
    } else {
        R(6) = R(4) + R(0);
    }
    for (;;) {
        if (CMPS(R(6), 0) == 0) return;
        if (CMPS(R(4), 0) == 0) {
            R(5) = 0;
        } else {
            R(5) = gm_u32(R(4) + 12);
        }
        if (CMPS(R(6), 0) == 0) {
            R(0) = 0;
        } else {
            R(0) = gm_u32(R(6) + 12);
        }
        if (CMPU(R(0), R(5)) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(6) + 100);
        R(3) = R(3) + 1;
        if (CMPS(R(0), 0) == 0) {
            R(6) = 0;
            continue;
        }
        R(6) = R(6) + R(0);
        continue;
    }
}

/* 0x800DFDD0: calls fn_800DFD20 */
static void sys_dfdd0(GM_CTX) {
    I2_FN(0x800DFDD0u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800DFDF0u, hle_fn_800DFD20);
    R(3) = gm_u32(R(30) + 0);
    R(0) = gm_u32(R(3) + 96);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + R(0);
    }
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        if (CMPS(R(31), 0) <= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        NV_R(31, R(31) + -1);
        continue;
    }
}

/* 0x800DFE60: calls GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_800DFF30; virtual calls; uses NW4R_G3D_SCNMDL_TYPE_NAME */
static void sys_dfe60(GM_CTX) {
    I2_FN(0x800DFE60u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    NV_R(31, gm_u32(R(3) + 4));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    CMPS(R(31), 0);
    NV_R(29, R(6));
    NV_R(30, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800DFEB8u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(0) = gm_u32(R(31) + 232);
    R(4) = R(27);
    gm_set_u32(f + 12, R(0));
    R(3) = (f + 12);
    BL(0x800DFEE8u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) == 0) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(3) + 12);
    }
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(26);
        R(5) = R(28);
        R(6) = R(29);
        BL(0x800DFF14u, hle_fn_800DFF30);
    }
    R(11) = (f + 48);
}

/* 0x800DFF30: calls GetResNode__Q34nw4r3g3d6ResMdlCFi, fn_800DFD20, fn_800DFDD0, fn_800E0070; virtual calls; uses NW4R_G3D_SCNMDL_TYPE_NAME */
static void sys_dff30(GM_CTX) {
    I2_FN(0x800DFF30u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    NV_R(31, gm_u32(R(3) + 4));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    CMPS(R(31), 0);
    NV_R(29, R(6));
    NV_R(30, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800DFF88u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(29), 0) != 0) {
        if (CMPS(R(29), 1) == 0) {
            R(0) = gm_u32(R(31) + 232);
            R(4) = R(27);
            gm_set_u32(f + 12, R(0));
            R(3) = (f + 12);
            BL(0x800DFFDCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            gm_set_u32(f + 16, R(3));
            R(3) = (f + 16);
            BL(0x800DFFE8u, hle_fn_800DFD20);
            CMPS(R(3), 0);
            NV_R(31, R(3));
            NV_R(30, 0);
            if (CR_BIT(ctx, 1)) {
                for (;;) {
                    if (CMPS(R(30), R(31)) >= 0) break;
                    GM_LOOP();
                    R(4) = R(30);
                    R(3) = (f + 16);
                    BL(0x800E0008u, hle_fn_800DFDD0);
                    R(4) = R(3);
                    CR0(ctx, R(4));
                    R(3) = R(26);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 0;
                    } else {
                        R(4) = gm_u32(R(4) + 12);
                    }
                    R(5) = R(28);
                    BL(0x800E0028u, hle_fn_800E0070);
                    NV_R(30, R(30) + 1);
                    continue;
                }
            }
            R(4) = gm_u32(f + 16);
            R(3) = R(26);
            if (CMPS(R(4), 0) == 0) {
                R(4) = 0;
            } else {
                R(4) = gm_u32(R(4) + 12);
            }
            R(5) = R(28);
            BL(0x800E0058u, hle_fn_800E0070);
        }
    } else {
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(28);
        BL(0x800DFFBCu, hle_fn_800E0070);
    }
    R(11) = (f + 48);
}

/* 0x800E0070: calls fn_8025C960, GetResNode__Q34nw4r3g3d6ResMdlCFi; virtual calls; uses NW4R_G3D_SCNMDL_TYPE_NAME */
static void sys_e0070(GM_CTX) {
    I2_FN(0x800E0070u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(f + 8, R(4));
        R(4) = (f + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BLCTR(0x800E00C8u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(28), 0) >= 0) {
        R(4) = R(31);
        R(5) = R(28);
        R(3) = (f + 20);
        BL(0x800E00FCu, hle_fn_8025C960);
        R(0) = gm_u32(R(31) + 232);
        R(4) = R(28);
        gm_set_u32(f + 16, R(0));
        R(3) = (f + 16);
        BL(0x800E0110u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 232);
            R(4) = R(28);
            gm_set_u32(f + 12, R(0));
            R(3) = (f + 12);
            BL(0x800E012Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(29), 0) == 0) {
                    R(0) = gm_u32(R(3) + 20);
                    R(0) = R(0) & 0xFFFFFEFFu;
                    gm_set_u32(R(3) + 20, R(0));
                } else {
                    R(0) = gm_u32(R(3) + 20);
                    R(0) = R(0) | 0x100u;
                    gm_set_u32(R(3) + 20, R(0));
                }
            }
        }
    }
}

/* ==== 0x800E45F0-0x800E5400: dSys_c (the rest: d_system.cpp, EGG::ConfigurationData, the start-up) and the unit after it ==== */

/* 0x800E4730: a leaf (its arguments' fields only) */
static void sys_e4730(GM_CTX) {

}

/* 0x800E4790: a leaf (its arguments' fields only) */
static void sys_e4790(GM_CTX) {

}

/* 0x800E48D0: calls OSGetCurrentThread, fn_8016E500, create__6mVideoFv, fn_8016EB20, fn_8016EAA0, fn_8016EAB0, fn_8016EAC0, fn_8016EAF0 ...; virtual calls; uses EGGTSYSTEM_POINTER, EGG_BASESYSTEM_MCONFIGDATA, S_DSYS_C_ROOTHEAPMEM1, DSYS_C_ROOTHEAPMEM1, S_DSYS_C_ROOTHEAPMEM2, DSYS_C_ROOTHEAPMEM2 ... */
static void sys_e48d0(GM_CTX) {
    I2_FN(0x800E48D0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    BL(0x800E48F0u, hle_OSGetCurrentThread);
    gm_set_u32(D_8042A088, R(3));
    R(4) = D_80371AA0;
    gm_set_u32(EGGTSYSTEM_POINTER, R(4));
    R(3) = R(4);
    gm_set_u32(EGG_BASESYSTEM_MCONFIGDATA, R(4));
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    BLCTR(0x800E4918u);
    R(4) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
    R(5) = S_DSYS_C_ROOTHEAPMEM1;
    R(3) = -1;
    R(4) = gm_u32(R(4) + 24);
    R(6) = 32;
    R(7) = 4;
    BL(0x800E4938u, hle_fn_8016E500);
    gm_set_u32(DSYS_C_ROOTHEAPMEM1, R(3));
    R(4) = gm_u32(EGG_BASESYSTEM_MCONFIGDATA);
    R(5) = S_DSYS_C_ROOTHEAPMEM2;
    R(3) = -1;
    R(6) = 32;
    R(4) = gm_u32(R(4) + 28);
    R(7) = 4;
    BL(0x800E495Cu, hle_fn_8016E500);
    gm_set_u32(DSYS_C_ROOTHEAPMEM2, R(3));
    NV_R(29, R(3));
    NV_R(28, gm_u32(DSYS_C_ROOTHEAPMEM1));
    BL(0x800E496Cu, hle_create__6mVideoFv);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM1);
    R(3) = 0x500000u;
    BL(0x800E4978u, hle_fn_8016EB20);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM1);
    R(3) = 0x980000u;
    BL(0x800E4984u, hle_fn_8016EAA0);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    R(3) = 0x700000u;
    BL(0x800E4990u, hle_fn_8016EAB0);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    R(3) = 0x1200000u;
    BL(0x800E499Cu, hle_fn_8016EAC0);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    R(3) = 4096;
    BL(0x800E49A8u, hle_fn_8016EAF0);
    NV_R(30, GM_HA(MHEAP_GAMEHEAPS));
    R(3) = gm_u32(MHEAP_GAMEHEAPS);
    BL(0x800E49B4u, hle_fn_8016E4F0);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E49BCu, hle_fn_8016A700);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E49C4u, hle_fn_8016E4F0);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    NV_R(31, R(3));
    R(3) = 0x2A0000u;
    BL(0x800E49D4u, hle_initialize__Q23EGG13TextureBufferFUlPQ23EGG4Heap);
    R(3) = R(31);
    BL(0x800E49DCu, hle_fn_8016E4F0);
    BL(0x800E49E0u, create__4mPadFv_8016F1F0);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E49E8u, hle_createInstance__10dGameKey_cFPQ23EGG4Heap);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E49F0u, hle_create__13dRemoconMng_cFPQ23EGG4Heap);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x800E49FCu, KPADDisableDPD_801EE150);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    BL(0x800E4A0Cu, beginPad__4mPadFv_8016F220);
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    LFS(1, F_0_1);
    R(12) = gm_u32(R(3) + 0);
    LFS(2, F_1_CCDC);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    BLCTR(0x800E4A28u);
    BL(0x800E4A2Cu, endPad__4mPadFv_8016F410);
    NV_R(30, GM_HA(MHEAP_GAMEHEAPS));
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM1);
    R(3) = gm_u32(MHEAP_GAMEHEAPS);
    R(5) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    BL(0x800E4A40u, hle_create__8dGraph_cFPQ23EGG4HeapPQ23EGG4HeapPQ23EGG4Heap);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E4A48u, hle_createFader__8dFader_cFPQ23EGG4Heap);
    R(3) = 0;
    BL(0x800E4A50u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = gm_u32(D_8042A098);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
        R(5) = D_802F2FFC;
        R(3) = 0x400000u;
        R(6) = 32;
        R(7) = 4;
        BL(0x800E4A78u, hle_fn_8016E630);
        gm_set_u32(D_8042A098, R(3));
    }
    R(3) = gm_u32(D_8042A098);
    BL(0x800E4A84u, createInstance__13dRomFontMgr_cFPQ23EGG4Heap_80106DF0);
    NV_R(30, GM_HA(MHEAP_GAMEHEAPS));
    NV_R(31, MHEAP_GAMEHEAPS);
    R(3) = gm_u32(R(31) + 4);
    BL(0x800E4A94u, createInstance__9dDvdErr_cFPQ23EGG4Heap_801073B0);
    BL(0x800E4A98u, hle_fn_8015FE40);
    BL(0x800E4A9Cu, hle_OSGetCurrentThread);
    BL(0x800E4AA0u, hle_OSGetThreadPriority);
    R(4) = gm_u32(MHEAP_COMMANDHEAP);
    R(3) = R(3) + -1;
    R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
    BL(0x800E4AB0u, hle_create__4dDvdFlPQ23EGG4HeapPQ23EGG4Heap);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E4AB8u, hle_create__10dSaveMng_cFPQ23EGG4Heap);
    R(3) = gm_u32(R(30) + 31816);
    BL(0x800E4AC0u, hle_create__13dNandThread_cFPQ23EGG4Heap);
    R(3) = gm_u32(R(31) + 4);
    BL(0x800E4AC8u, CreateInstance__Q26dReset8Manage_cFPQ23EGG4Heap_80107EC0);
    R(3) = gm_u32(R(31) + 4);
    BL(0x800E4AD0u, CreateInstance__Q24dHbm8Manage_cFPQ23EGG4Heap_801092F0);
    R(3) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    BL(0x800E4AD8u, init__6dAudioFPQ23EGG4Heap_80069720);
    R(3) = gm_u32(DSYS_C_ROOTHEAPMEM1);
    R(4) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    BL(0x800E4AE4u, hle_fn_800E45F0);
    R(4) = 0x1C0000u;
    R(3) = gm_u32(DSYS_C_ROOTHEAPMEM2);
    R(4) = R(4) + 8192;
    R(5) = 4;
    BL(0x800E4AF8u, hle_createReplayDataHeap__10dScStage_cFPQ23EGG4HeapUli);
    R(0) = gm_u16(R(28) + 28);
    R(0) = R(0) | 0x1u;
    gm_set_u16(R(28) + 28, R(0));
    R(0) = gm_u16(R(29) + 28);
    R(0) = R(0) | 0x1u;
    gm_set_u16(R(29) + 28, R(0));
    BL(0x800E4B14u, hle_fn_800E1DB0);
    R(3) = 1;
    BL(0x800E4B1Cu, hle_fn_800E4830);
    R(0) = 255;
    gm_set_u32(f + 8, R(0));
    R(3) = (f + 8);
    BL(0x800E4B2Cu, hle_fn_800E4850);
    BL(0x800E4B30u, DBClose_80006790);
}

/* 0x800E4B50: calls KPADSetPosParam */
static void sys_e4b50(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    KPADSetPosParam_801EA940(ctx, base);
}

/* 0x800E4B60: calls DVDInit, SCInit, create__Q23EGG12GraphicsFifoFUlPQ23EGG4Heap, fn_8016EB50, __nw__FUlPQ23EGG4Heapi, initialize__Q23EGG5VideoFP16_GXRenderModeObjPCQ33EGG5Video16RenderModeObjSet, __ct__Q23EGG3XfbFPQ23EGG4Heap, attach__Q23EGG10XfbManagerFPQ23EGG3Xfb ...; virtual calls; uses EGG_HEAP_SCURRENTHEAP, EGG_CORECONTROLLERMGR_SWPADWORKSIZE */
static void sys_e4b60(GM_CTX) {
    I2_FN(0x800E4B60u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(29, R(3));
    BL(0x800E4B80u, DVDInit_801CAD30);
    BL(0x800E4B84u, SCInit_801DB840);
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BLCTR(0x800E4B98u);
    NV_R(30, gm_u32(EGG_HEAP_SCURRENTHEAP));
    R(3) = gm_u32(R(29) + 56);
    R(4) = R(30);
    BL(0x800E4BA8u, hle_create__Q23EGG12GraphicsFifoFUlPQ23EGG4Heap);
    R(3) = gm_u32(R(29) + 24);
    BL(0x800E4BB0u, hle_fn_8016EB50);
    R(4) = R(30);
    R(3) = 12;
    R(5) = 4;
    BL(0x800E4BC0u, __nw__FUlPQ23EGG4Heapi_802B9240);
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(29) + 60);
        R(0) = 0;
        R(5) = 0;
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u8(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        BL(0x800E4BE8u, hle_initialize__Q23EGG5VideoFP16_GXRenderModeObjPCQ33EGG5Video16RenderModeObjSet);
    }
    gm_set_u32(R(29) + 68, R(31));
    R(4) = R(30);
    R(3) = 16;
    R(5) = 4;
    BL(0x800E4BFCu, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, R(0));
        gm_set_u8(R(3) + 13, R(0));
    }
    gm_set_u32(R(29) + 72, R(3));
    NV_R(31, 0);
    for (;;) {
        R(4) = R(30);
        R(3) = 20;
        R(5) = 4;
        BL(0x800E4C34u, __nw__FUlPQ23EGG4Heapi_802B9240);
        CMPS(R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(29) + 28);
            BL(0x800E4C48u, hle___ct__Q23EGG3XfbFPQ23EGG4Heap);
            R(4) = R(3);
        }
        R(3) = gm_u32(R(29) + 72);
        BL(0x800E4C54u, attach__Q23EGG10XfbManagerFPQ23EGG3Xfb_802BC270);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) >= 0) break;
        GM_LOOP();
    }
    R(4) = R(30);
    R(3) = 192;
    R(5) = 4;
    BL(0x800E4C70u, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 1;
        BL(0x800E4C80u, hle___ct__Q23EGG12AsyncDisplayFUc);
    }
    R(0) = 255;
    gm_set_u32(f + 12, R(0));
    gm_set_u32(R(29) + 76, R(3));
    R(0) = gm_u8(f + 12);
    gm_set_u8(R(3) + 20, R(0));
    R(0) = gm_u8(f + 13);
    gm_set_u8(R(3) + 21, R(0));
    R(0) = gm_u8(f + 14);
    gm_set_u8(R(3) + 22, R(0));
    R(0) = gm_u8(f + 15);
    gm_set_u8(R(3) + 23, R(0));
    R(3) = gm_u32(R(29) + 76);
    BL(0x800E4CB4u, hle_clearEFB__Q23EGG12AsyncDisplayFv);
    R(3) = (f + 24);
    BL(0x800E4CBCu, hle___ct__Q33EGG9GfxEngine13ConfigurationFv);
    R(4) = gm_u16(f + 26);
    R(5) = (f + 8);
    R(3) = gm_u16(f + 44);
    R(6) = gm_u16(f + 46);
    R(0) = gm_u32(f + 28);
    gm_set_u16(f + 20, R(3));
    R(3) = gm_u16(f + 24);
    gm_set_u16(f + 22, R(6));
    R(6) = gm_u32(f + 32);
    gm_set_u16(f + 16, R(4));
    gm_set_u16(f + 18, R(4));
    gm_set_u32(f + 8, R(0));
    BL(0x800E4CF0u, hle_initialize__Q23EGG7StateGXFUsUs8_GXColor11_GXPixelFmt);
    R(3) = (f + 20);
    R(4) = (f + 16);
    R(5) = 0;
    BL(0x800E4D00u, hle_Initialize__Q23EGG6ScreenFPCUsPCUsPQ23EGG6Screen);
    BL(0x800E4D04u, hle_SetTVModeDefault__Q23EGG6ScreenFv);
    BL(0x800E4D08u, hle_initialize__Q23EGG6ThreadFv);
    R(4) = R(30);
    R(3) = 76;
    R(5) = 4;
    BL(0x800E4D18u, __nw__FUlPQ23EGG4Heapi_802B9240);
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x800E4D28u, hle_OSGetCurrentThread);
        R(4) = R(3);
        R(3) = R(31);
        R(5) = 4;
        BL(0x800E4D38u, hle___ct__Q23EGG6ThreadFP8OSThreadi);
        NV_R(31, R(3));
    }
    gm_set_u32(R(29) + 40, R(31));
    BL(0x800E4D44u, hle_initialize__Q23EGG7DvdFileFv);
    BL(0x800E4D48u, WPADGetWorkMemorySize_801DFB20);
    R(0) = R(3) + 232;
    gm_set_u32(EGG_CORECONTROLLERMGR_SWPADWORKSIZE, R(0));
    BL(0x800E4D54u, hle_createInstance__Q23EGG17CoreControllerMgrFv);
    R(6) = R(30);
    R(3) = 64;
    R(4) = 100;
    R(5) = 1;
    R(7) = 1;
    BL(0x800E4D6Cu, hle_create__Q23EGG9ExceptionFUsUsUsPQ23EGG4Heapi);
    R(3) = D_802F300C;
    BL(0x800E4D78u, hle_setPadInfo__Q23EGG9ExceptionFPCUs);
    R(3) = 63;
    BL(0x800E4D80u, hle_Exception_SetDisplayInfo__Q24nw4r2dbFUs);
    R(3) = gm_u32(R(29) + 24);
    BL(0x800E4D88u, becomeCurrentHeap__Q23EGG4HeapFv_802B9170);
}

/* 0x800E4FB0: calls create__16mDvd_toMainRam_cFPCcUcPQ23EGG4Heap; uses S_EFFECT_EFFECT_WNMARIO_BR, S_EFFECT_EFFECT_WNMARIO_BR_B0AC */
static void sys_e4fb0(GM_CTX) {
    I2_FN(0x800E4FB0u);
    R(0) = ctx->lr;
    R(0) = gm_u32(D_8042A0A8);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(D_8042A084);
        R(3) = S_EFFECT_EFFECT_WNMARIO_BR;
        R(4) = 0;
        BL(0x800E4FDCu, create__16mDvd_toMainRam_cFPCcUcPQ23EGG4Heap_8016BF70);
        CMPS(R(3), 0);
        gm_set_u32(D_8042A0A8, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u32(D_8042A0AC);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(D_8042A084);
        R(3) = S_EFFECT_EFFECT_WNMARIO_BR_B0AC;
        R(4) = 0;
        BL(0x800E5010u, create__16mDvd_toMainRam_cFPCcUcPQ23EGG4Heap_8016BF70);
        CMPS(R(3), 0);
        gm_set_u32(D_8042A0AC, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(D_8042A0A8);
    R(0) = gm_u8(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(D_8042A0AC);
    R(0) = gm_u8(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x800E5060: calls create__15EffectManager_cFPQ23EGG4HeapPQ23EGG4Heap, dump__Q23EGG4HeapFv, setResource__15EffectManager_cFPvPv, destroy__14mDvd_command_cFv */
static void sys_e5060(GM_CTX) {
    I2_FN(0x800E5060u);
    R(0) = ctx->lr;
    R(3) = gm_u32(D_8042A080);
    R(4) = gm_u32(D_8042A084);
    BL(0x800E5078u, create__15EffectManager_cFPQ23EGG4HeapPQ23EGG4Heap_800931F0);
    R(3) = gm_u32(D_8042A084);
    BL(0x800E5080u, hle_dump__Q23EGG4HeapFv);
    R(3) = gm_u32(D_8042A0A8);
    R(4) = gm_u32(D_8042A0AC);
    R(3) = gm_u32(R(3) + 16);
    R(4) = gm_u32(R(4) + 16);
    BL(0x800E5094u, setResource__15EffectManager_cFPvPv_800933C0);
    R(3) = gm_u32(D_8042A0A8);
    BL(0x800E509Cu, destroy__14mDvd_command_cFv_8016B7E0);
    R(3) = gm_u32(D_8042A0AC);
    BL(0x800E50A4u, destroy__14mDvd_command_cFv_8016B7E0);
    R(0) = 0;
    gm_set_u32(D_8042A0A8, R(0));
    R(3) = 1;
    gm_set_u32(D_8042A0AC, R(0));
}

/* 0x800E50D0: calls create__10dFontMng_cFPQ23EGG4Heap, dump__Q23EGG4HeapFv */
static void sys_e50d0(GM_CTX) {
    I2_FN(0x800E50D0u);
    R(0) = ctx->lr;
    R(3) = gm_u32(D_8042A098);
    BL(0x800E50E4u, hle_create__10dFontMng_cFPQ23EGG4Heap);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_8042A098);
        BL(0x800E50FCu, hle_dump__Q23EGG4HeapFv);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x800E5110: calls fn_8016E630, create__10dMessage_cFPQ23EGG4Heap, dump__Q23EGG4HeapFv; virtual calls; uses MHEAP_GAMEHEAPS */
static void sys_e5110(GM_CTX) {
    I2_FN(0x800E5110u);
    R(0) = ctx->lr;
    R(0) = gm_u32(D_8042A0B0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = MHEAP_GAMEHEAPS;
        R(6) = 0x10000u;
        R(4) = gm_u32(R(3) + 8);
        R(3) = R(6) + -14336;
        R(5) = D_802F3024;
        R(6) = 32;
        R(7) = 4;
        BL(0x800E5150u, hle_fn_8016E630);
        gm_set_u32(D_8042A0B0, R(3));
    }
    R(3) = gm_u32(D_8042A0B0);
    BL(0x800E515Cu, hle_create__10dMessage_cFPQ23EGG4Heap);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(D_8042A0B0);
        BL(0x800E5174u, hle_dump__Q23EGG4HeapFv);
        R(3) = gm_u32(D_8042A0B0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        BLCTR(0x800E5188u);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x800E51A0: calls OSGetMEM1ArenaLo, OSSetMEM1ArenaLo, OSGetMEM1ArenaHi, OSSetMEM1ArenaHi */
static void sys_e51a0(GM_CTX) {
    I2_FN(0x800E51A0u);
    R(0) = ctx->lr;
    BL(0x800E51B0u, hle_OSGetMEM1ArenaLo);
    R(0) = 0x806E0000u;
    gm_set_u32(D_8042A0B4, R(3));
    CMPU(R(3), R(0));
    gm_set_u32(D_8042A0B8, R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x806E0000u;
        BL(0x800E51CCu, hle_OSSetMEM1ArenaLo);
    }
    BL(0x800E51D0u, hle_OSGetMEM1ArenaHi);
    R(0) = 0x817F0000u;
    gm_set_u32(D_8042A0BC, R(3));
    CMPU(R(3), R(0));
    gm_set_u32(D_8042A0C0, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x817F0000u;
        BL(0x800E51ECu, hle_OSSetMEM1ArenaHi);
    }
}

/* 0x800E5200: calls setGroupID__Q23EGG7ExpHeapFUs; virtual calls */
static void sys_e5200(GM_CTX) {
    I2_FN(0x800E5200u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    R(4) = 255;
    NV_R(30, R(3));
    BL(0x800E5224u, hle_setGroupID__Q23EGG7ExpHeapFUs);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = -32;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BLCTR(0x800E5240u);
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(0) | 0x0u;
        for (;;) {
            GM_LOOP();
            continue;
        }
    }
    for (;;) {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(4) = 4;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BLCTR(0x800E526Cu);
        CMPS(R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) break;
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(5) = 4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BLCTR(0x800E5290u);
        GM_LOOP();
        continue;
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BLCTR(0x800E52ACu);
    R(3) = R(30);
    R(4) = 1;
    BL(0x800E52B8u, hle_setGroupID__Q23EGG7ExpHeapFUs);
}

/* 0x800E52D0: calls fn_800E5200; uses MHEAP_GAMEHEAPS, MHEAP_ARCHIVEHEAP */
static void sys_e52d0(GM_CTX) {
    I2_FN(0x800E52D0u);
    R(0) = ctx->lr;
    R(4) = 0x680000u;
    R(3) = MHEAP_GAMEHEAPS;
    NV_R(31, gm_u32(R(3) + 8));
    NV_R(30, gm_u32(MHEAP_ARCHIVEHEAP));
    R(3) = gm_u32(R(3) + 4);
    BL(0x800E5300u, hle_fn_800E5200);
    R(3) = R(31);
    R(4) = 0x500000u;
    BL(0x800E530Cu, hle_fn_800E5200);
    R(3) = R(30);
    R(4) = 0xA00000u;
    BL(0x800E5318u, hle_fn_800E5200);
}

/* 0x800E5330: calls setup__13FunctionChainFPPFPv_bUs */
static void sys_e5330(GM_CTX) {
    R(9) = GM_HA(D_80371AA0);
    R(8) = 0x80000u;
    R(7) = D_80371AA0;
    R(3) = R(8) + 29696;
    R(0) = 0;
    R(6) = D_8031B0CC;
    gm_set_u32(R(7) + 52, R(3));
    R(4) = D_8031B080;
    R(3) = D_8042A0A0;
    R(5) = 3;
    gm_set_u32(D_80371AA0, R(6));
    gm_set_u32(R(7) + 56, R(8));
    gm_set_u32(R(7) + 60, R(0));
    hle_setup__13FunctionChainFPPFPv_bUs(ctx, base);
}

/* 0x800E5370: a leaf (its arguments' fields only) */
static void sys_e5370(GM_CTX) {

}

/* 0x800E5380: a leaf (its arguments' fields only) */
static void sys_e5380(GM_CTX) {
    R(3) = gm_u32(R(3) + 68);
}

/* 0x800E5390: a leaf (its arguments' fields only) */
static void sys_e5390(GM_CTX) {
    R(3) = gm_u32(R(3) + 36);
}

/* 0x800E53A0: a leaf (its arguments' fields only) */
static void sys_e53a0(GM_CTX) {
    R(3) = gm_u32(R(3) + 76);
}

/* 0x800E53B0: a leaf (its arguments' fields only) */
static void sys_e53b0(GM_CTX) {
    R(3) = gm_u32(R(3) + 72);
}

/* 0x800E53C0: a leaf (its arguments' fields only) */
static void sys_e53c0(GM_CTX) {
    R(3) = gm_u32(R(3) + 80);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(3) + 76;
}

/* 0x800E53E0: a leaf (its arguments' fields only) */
static void sys_e53e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 84);
}

/* 0x800E53F0: a leaf (its arguments' fields only) */
static void sys_e53f0(GM_CTX) {
    R(3) = gm_u32(R(3) + 64);
}

/* ==== 0x800E5400-0x800E77C0: TagProcessor_c (the message tags: colours, numbers, pictures) ==== */

/* 0x800E5400 TagProcessor_c::(constructor): calls fn_80229810 */
static void sys_e5400(GM_CTX) {
    I2_FN(0x800E5400u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800E5418u, hle_fn_80229810);
    R(5) = R(31) + 76;
    R(3) = R(31) + 196;
    LFS(0, F_0_CCF0);
    R(4) = D_8031B194;
    CMPU(R(5), R(3));
    gm_set_u32(R(31) + 0, R(4));
    STFS(R(31) + 64, 0);
    STFS(R(31) + 68, 0);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(3) + 39;
        R(0) = 40;
        R(3) = R(3) - R(5);
        R(3) = divwu(R(3), R(0));
        ctx->ctr = R(3);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                STFS(R(5) + 28, 0);
                STFS(R(5) + 32, 0);
                R(5) = R(5) + 40;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(31);
}

/* 0x800E5480 TagProcessor_c::(destructor): calls fn_80229820, __dl__FPv */
static void sys_e5480(GM_CTX) {
    I2_FN(0x800E5480u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800E54ACu, fn_80229820);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800E54BCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800E54E0: calls GXSetFog, GXSetTevSwapModeTable, fn_801C8700, GXSetNumChans, GXSetChanCtrl, GXSetNumTexGens, GXSetTexCoordGen2, GXSetNumIndStages ... */
static void sys_e54e0(GM_CTX) {
    I2_FN(0x800E54E0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = gm_u8(D_8042A0C9);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(0) = 1;
        gm_set_u32(D_8042A0CC, R(3));
        gm_set_u8(D_8042A0C9, R(0));
    }
    LFS(1, F_0_CCF0);
    R(4) = (f + 8);
    R(0) = gm_u32(D_8042A0CC);
    R(3) = 0;
    FMR(2, 1);
    gm_set_u32(f + 8, R(0));
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800E552Cu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x800E5544u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 17;
    R(5) = 0;
    BL(0x800E5554u, fn_801C8700);
    R(3) = 1;
    BL(0x800E555Cu, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x800E557Cu, GXSetChanCtrl_801C6AF0);
    R(3) = 5;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x800E559Cu, GXSetChanCtrl_801C6AF0);
    R(3) = 1;
    BL(0x800E55A4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x800E55C0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0;
    BL(0x800E55C8u, GXSetNumIndStages_801C8110);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x800E55DCu, GXSetBlendMode_801C8DC0);
}

/* 0x800E55F0: calls GXSetNumTevStages, GXSetTevDirect, GXSetTevSwapMode, GXSetTevOrder, GXSetTevColor, GXSetTevColorIn, GXSetTevAlphaIn, GXSetTevColorOp ... */
static void sys_e55f0(GM_CTX) {
    I2_FN(0x800E55F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(4) = 0;
    R(3) = 2;
    R(0) = 128;
    gm_set_u8(f + 20, R(4));
    gm_set_u8(f + 21, R(4));
    gm_set_u8(f + 22, R(4));
    gm_set_u8(f + 23, R(4));
    gm_set_u8(f + 16, R(4));
    gm_set_u8(f + 17, R(4));
    gm_set_u8(f + 18, R(4));
    gm_set_u8(f + 19, R(0));
    BL(0x800E562Cu, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x800E5634u, GXSetTevDirect_801C8130);
    R(3) = 1;
    BL(0x800E563Cu, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x800E564Cu, GXSetTevSwapMode_801C8600);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    BL(0x800E565Cu, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x800E5670u, GXSetTevOrder_801C8790);
    R(0) = gm_u32(f + 20);
    R(4) = (f + 12);
    gm_set_u32(f + 12, R(0));
    R(3) = 1;
    BL(0x800E5684u, GXSetTevColor_801C8430);
    R(0) = gm_u32(f + 16);
    R(4) = (f + 8);
    gm_set_u32(f + 8, R(0));
    R(3) = 2;
    BL(0x800E5698u, GXSetTevColor_801C8430);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 15;
    BL(0x800E56B0u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 1;
    R(5) = 2;
    R(6) = 4;
    R(7) = 7;
    BL(0x800E56C8u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800E56E4u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800E5700u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x800E5714u, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 15;
    R(5) = 0;
    R(6) = 10;
    R(7) = 15;
    BL(0x800E572Cu, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 7;
    R(5) = 0;
    R(6) = 5;
    R(7) = 7;
    BL(0x800E5744u, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800E5760u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800E577Cu, GXSetTevAlphaOp_801C83D0);
}

/* 0x800E5790: calls GXSetVtxAttrFmt, GXClearVtxDesc, GXSetVtxDesc */
static void sys_e5790(GM_CTX) {
    I2_FN(0x800E5790u);
    R(0) = ctx->lr;
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x800E57B4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x800E57CCu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 2;
    R(7) = 15;
    BL(0x800E57E4u, GXSetVtxAttrFmt_801C40B0);
    BL(0x800E57E8u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x800E57F4u, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x800E5800u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x800E580Cu, GXSetVtxDesc_801C37C0);
}

/* 0x800E5820: calls getFont__10dFontMng_cFi, fn_8022D3C0, fn_8022C9C0, fn_800E54E0, fn_800E55F0, fn_800E5790, fn_8022D5F0, __dt__Q34nw4r2ut17TextWriterBase_w_Fv; virtual calls */
static void sys_e5820(GM_CTX) {
    I2_FN(0x800E5820u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 160);
    R(5) = gm_u32(R(4) + 0);
    NV_R(28, R(3));
    NV_R(29, R(4));
    R(3) = 1;
    R(0) = gm_u32(R(5) + 0);
    gm_set_u32(f + 16, R(0));
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(f + 20, R(0));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 24, R(0));
    R(0) = gm_u32(R(5) + 12);
    gm_set_u32(f + 28, R(0));
    R(0) = gm_u32(R(5) + 16);
    gm_set_u32(f + 32, R(0));
    R(0) = gm_u32(R(5) + 20);
    gm_set_u32(f + 36, R(0));
    R(0) = gm_u32(R(5) + 24);
    gm_set_u32(f + 40, R(0));
    R(0) = gm_u32(R(5) + 28);
    gm_set_u32(f + 44, R(0));
    R(0) = gm_u32(R(5) + 32);
    gm_set_u32(f + 48, R(0));
    R(4) = gm_u32(R(5) + 36);
    R(0) = gm_u32(R(5) + 40);
    gm_set_u32(f + 56, R(0));
    gm_set_u32(f + 52, R(4));
    R(4) = gm_u32(R(5) + 44);
    R(0) = gm_u32(R(5) + 48);
    gm_set_u32(f + 64, R(0));
    gm_set_u32(f + 60, R(4));
    R(0) = gm_u32(R(5) + 52);
    gm_set_u32(f + 68, R(0));
    R(4) = gm_u32(R(5) + 56);
    R(0) = gm_u32(R(5) + 60);
    gm_set_u32(f + 76, R(0));
    gm_set_u32(f + 72, R(4));
    R(0) = gm_u16(R(5) + 64);
    gm_set_u16(f + 80, R(0));
    R(0) = gm_u8(R(5) + 66);
    gm_set_u8(f + 82, R(0));
    R(0) = gm_u8(R(5) + 67);
    gm_set_u8(f + 83, R(0));
    LFS(0, R(5) + 68);
    STFS(f + 84, 0);
    R(0) = gm_u32(R(5) + 72);
    gm_set_u32(f + 88, R(0));
    LFS(0, R(5) + 76);
    STFS(f + 92, 0);
    LFS(0, R(5) + 80);
    STFS(f + 96, 0);
    LFS(0, R(5) + 84);
    STFS(f + 100, 0);
    R(0) = gm_u32(R(5) + 88);
    gm_set_u32(f + 104, R(0));
    R(0) = gm_u32(R(5) + 92);
    gm_set_u32(f + 108, R(0));
    R(0) = gm_u32(R(5) + 96);
    gm_set_u32(f + 112, R(0));
    BL(0x800E5928u, hle_getFont__10dFontMng_cFi);
    NV_R(30, R(3));
    R(3) = gm_u32(f + 88);
    R(4) = gm_u32(R(29) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(0) = gm_u16(R(4) + 0);
    R(12) = gm_u32(R(12) + 16);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0xFFu) != 0; R(31) = (v_ >> 8); }
    LFS(31, f + 56);
    ctx->ctr = R(12);
    BLCTR(0x800E5950u);
    R(0) = R(3) ^ 0x80000000u;
    R(3) = 0x43300000u;
    gm_set_u32(f + 124, R(0));
    R(4) = 0;
    LFD(1, D_4_5036e15_CCF8);
    R(0) = -1;
    gm_set_u32(f + 120, R(3));
    R(3) = (f + 16);
    R(5) = gm_u32(R(29) + 4);
    gm_set_u32(f + 8, R(4));
    R(4) = gm_u16(R(5) + 0);
    gm_set_u32(f + 12, R(0));
    LFD(0, f + 120);
    NV_R(27, R(4) & 0xFFu);
    R(10) = gm_u8(f + 8);
    FS(0, F(0) - F(1));
    R(9) = gm_u8(f + 9);
    R(8) = gm_u8(f + 10);
    R(7) = gm_u8(f + 11);
    R(6) = gm_u8(f + 12);
    FS(1, F(0) * F(31));
    R(5) = gm_u8(f + 13);
    R(4) = gm_u8(f + 14);
    R(0) = gm_u8(f + 15);
    gm_set_u32(f + 88, R(30));
    gm_set_u8(f + 16, R(10));
    gm_set_u8(f + 17, R(9));
    gm_set_u8(f + 18, R(8));
    gm_set_u8(f + 19, R(7));
    gm_set_u8(f + 20, R(6));
    gm_set_u8(f + 21, R(5));
    gm_set_u8(f + 22, R(4));
    gm_set_u8(f + 23, R(0));
    BL(0x800E59D8u, hle_fn_8022D3C0);
    R(0) = R(31) & 0xFFFFu;
    LFS(0, R(29) + 12);
    CMPU(R(0), 0x2u);
    STFS(f + 64, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (f + 16);
        BL(0x800E5A10u, hle_fn_8022C9C0);
    } else {
        R(3) = R(28);
        BL(0x800E59F4u, hle_fn_800E54E0);
        R(3) = R(28);
        BL(0x800E59FCu, hle_fn_800E55F0);
        R(3) = R(28);
        BL(0x800E5A04u, hle_fn_800E5790);
    }
    R(4) = R(27);
    R(3) = (f + 16);
    BL(0x800E5A1Cu, hle_fn_8022D5F0);
    R(4) = gm_u32(R(29) + 4);
    R(3) = gm_u32(R(29) + 0);
    R(0) = R(4) + 4;
    gm_set_u32(R(29) + 4, R(0));
    LFS(0, f + 60);
    STFS(R(3) + 44, 0);
    R(3) = gm_u32(R(29) + 0);
    BL(0x800E5A3Cu, hle_fn_8022C9C0);
    R(3) = (f + 16);
    R(4) = -1;
    BL(0x800E5A48u, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
    R(11) = (f + 160);
}

/* 0x800E5A70: a leaf (its arguments' fields only) */
static void sys_e5a70(GM_CTX) {
    GM_FRAME(16); gptr f = gm_frame_sp;
    R(0) = 0x43300000u;
    LFD(2, D_4_5036e15_CD08);
    R(3) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(4) + 0);
    R(3) = gm_u16(R(3) + 0);
    gm_set_u32(f + 12, R(3));
    LFS(0, F_100);
    gm_set_u32(f + 8, R(0));
    LFS(3, R(5) + 40);
    LFD(1, f + 8);
    FS(1, F(1) - F(2));
    FS(0, F(1) / F(0));
    FS(0, F(0) * F(3));
    STFS(R(5) + 36, 0);
    STFS(R(5) + 40, 0);
    R(3) = gm_u32(R(4) + 4);
    R(0) = R(3) + 2;
    gm_set_u32(R(4) + 4, R(0));
}

/* 0x800E5AD0: calls CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi, fn_8022D560, fn_8022D500, fn_80231870, __dt__Q34nw4r2ut17TextWriterBase_w_Fv */
static void sys_e5ad0(GM_CTX) {
    I2_FN(0x800E5AD0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 160);
    NV_R(30, gm_u32(R(4) + 0));
    NV_R(25, R(4));
    LFS(0, F_3_40282e38);
    LFS(31, R(30) + 76);
    STFS(R(30) + 76, 0);
    R(0) = gm_u32(R(4) + 16);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 80);
        LFS(0, R(30) + 44);
        FS(0, F(0) + F(1));
        STFS(R(30) + 44, 0);
    }
    R(4) = gm_u32(R(4) + 4);
    R(0) = 768;
    LFS(29, R(30) + 44);
    R(3) = R(30);
    R(6) = gm_u16(R(4) + 0);
    NV_R(27, R(4) + 2);
    NV_R(31, gm_u32(R(30) + 92));
    LFS(30, R(30) + 48);
    R(5) = rotl32(R(6), 25) & 0x1FEu;
    R(4) = gm_u32(R(30) + 0);
    NV_R(26, R(27) + R(5));
    gm_set_u32(f + 8, R(4));
    NV_R(28, R(6) & 0xFFu);
    NV_R(29, rotl32(R(6), 24) & 0xFFu);
    LFS(3, F_0_6);
    R(5) = gm_u32(R(30) + 4);
    R(4) = R(26);
    gm_set_u32(f + 12, R(5));
    R(5) = R(28);
    LFS(0, F_0_CCF0);
    R(6) = gm_u32(R(30) + 8);
    gm_set_u32(f + 16, R(6));
    R(6) = gm_u32(R(30) + 12);
    gm_set_u32(f + 20, R(6));
    R(6) = gm_u32(R(30) + 16);
    gm_set_u32(f + 24, R(6));
    R(6) = gm_u32(R(30) + 20);
    gm_set_u32(f + 28, R(6));
    R(6) = gm_u32(R(30) + 24);
    gm_set_u32(f + 32, R(6));
    R(6) = gm_u32(R(30) + 28);
    gm_set_u32(f + 36, R(6));
    R(6) = gm_u32(R(30) + 32);
    gm_set_u32(f + 40, R(6));
    R(7) = gm_u32(R(30) + 36);
    R(6) = gm_u32(R(30) + 40);
    gm_set_u32(f + 48, R(6));
    gm_set_u32(f + 44, R(7));
    LFS(1, f + 48);
    R(7) = gm_u32(R(30) + 44);
    R(6) = gm_u32(R(30) + 48);
    FS(2, F(3) * F(1));
    gm_set_u32(f + 56, R(6));
    LFS(1, f + 44);
    gm_set_u32(f + 52, R(7));
    FS(3, F(3) * F(1));
    R(6) = gm_u32(R(30) + 52);
    gm_set_u32(f + 60, R(6));
    R(7) = gm_u32(R(30) + 56);
    R(6) = gm_u32(R(30) + 60);
    gm_set_u32(f + 68, R(6));
    gm_set_u32(f + 64, R(7));
    R(6) = gm_u16(R(30) + 64);
    gm_set_u16(f + 72, R(6));
    R(6) = gm_u8(R(30) + 66);
    gm_set_u8(f + 74, R(6));
    R(6) = gm_u8(R(30) + 67);
    gm_set_u8(f + 75, R(6));
    LFS(1, R(30) + 68);
    STFS(f + 76, 1);
    R(6) = gm_u32(R(30) + 72);
    gm_set_u32(f + 80, R(6));
    LFS(1, R(30) + 76);
    STFS(f + 84, 1);
    LFS(1, R(30) + 80);
    STFS(f + 88, 1);
    LFS(1, R(30) + 84);
    STFS(f + 92, 1);
    R(6) = gm_u32(R(30) + 88);
    gm_set_u32(f + 96, R(6));
    R(6) = gm_u32(R(30) + 92);
    gm_set_u32(f + 100, R(6));
    R(6) = gm_u32(R(30) + 96);
    gm_set_u32(f + 104, R(6));
    gm_set_u32(f + 100, R(0));
    STFS(f + 88, 0);
    STFS(f + 92, 0);
    STFS(f + 44, 2);
    STFS(f + 48, 3);
    BL(0x800E5C7Cu, hle_CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi);
    FMR(27, 1);
    R(4) = R(27);
    R(5) = R(29);
    R(3) = (f + 8);
    BL(0x800E5C90u, hle_CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi);
    FS(28, F(27) - F(1));
    LFS(0, F_0_CCF0);
    cr_fcmp(ctx, 0, F(28), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(29) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(f + 116, R(3));
        LFD(2, D_4_5036e15_CCF8);
        gm_set_u32(f + 112, R(0));
        LFS(0, F_0_5_CD18);
        LFD(1, f + 112);
        FS(1, F(1) - F(2));
        FS(1, F(28) / F(1));
        STFS(f + 88, 1);
        FS(0, F(1) * F(0));
        FS(29, F(29) + F(0));
    }
    R(3) = (f + 8);
    BL(0x800E5CD8u, hle_fn_8022D560);
    FMR(27, 1);
    R(3) = R(30);
    BL(0x800E5CE4u, hle_fn_8022D500);
    FS(1, F(1) + F(27));
    LFS(0, F_0_75);
    STFS(f + 52, 29);
    R(4) = R(27);
    R(5) = R(29);
    R(3) = (f + 8);
    FS(0, F(0) * F(1));
    FS(0, F(30) - F(0));
    STFS(f + 56, 0);
    BL(0x800E5D0Cu, fn_80231870);
    LFS(0, F_0_CCF0);
    cr_fcmp(ctx, 0, F(28), F(0));
    if (CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[28].u ^ 0x8000000000000000ull;
        LFS(1, F_0_5_CD18);
        LFS(0, R(30) + 44);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(30) + 44, 0);
    }
    R(0) = 768;
    gm_set_u32(R(30) + 92, R(0));
    R(3) = R(30);
    R(4) = R(26);
    R(5) = R(28);
    BL(0x800E5D48u, fn_80231870);
    LFS(0, F_0_CCF0);
    gm_set_u32(R(30) + 92, R(31));
    cr_fcmp(ctx, 0, F(28), F(0));
    if (CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[28].u ^ 0x8000000000000000ull;
        LFS(1, F_0_5_CD18);
        LFS(0, R(30) + 44);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(30) + 44, 0);
    }
    R(0) = rotl32(R(28), 1) & 0x1FEu;
    R(3) = (f + 8);
    R(0) = R(26) + R(0);
    gm_set_u32(R(25) + 4, R(0));
    R(4) = -1;
    STFS(R(30) + 76, 31);
    BL(0x800E5D8Cu, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
    R(11) = (f + 160);
}

/* 0x800E5DD0: calls GXGetScissor, __cvt_fp2unsigned, GXSetScissor; uses MVIDEO_M_VIDEO */
static void sys_e5dd0(GM_CTX) {
    I2_FN(0x800E5DD0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = 0x43300000u;
    R(5) = (f + 12);
    R(6) = (f + 8);
    NV_R(30, R(3));
    R(3) = (f + 20);
    NV_R(29, R(4));
    R(4) = (f + 16);
    gm_set_u32(f + 72, R(0));
    gm_set_u32(f + 80, R(0));
    BL(0x800E5E30u, GXGetScissor_801C9CD0);
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    R(4) = ((int32_t)R(29) * 40);
    R(0) = gm_u32(f + 20);
    R(3) = gm_u32(R(5) + 0);
    R(4) = R(30) + R(4);
    LFS(6, F_M1_CD20);
    R(3) = gm_u16(R(3) + 4);
    gm_set_u32(f + 12, R(3));
    LFD(2, D_4_5036e15_CD08);
    R(3) = gm_u32(R(5) + 0);
    LFS(0, F_0_5_CD18);
    R(3) = gm_u16(R(3) + 6);
    gm_set_u32(f + 8, R(3));
    gm_set_u32(R(4) + 36, R(0));
    R(0) = gm_u32(f + 16);
    gm_set_u32(R(4) + 40, R(0));
    R(0) = gm_u32(f + 12);
    gm_set_u32(R(4) + 44, R(0));
    R(0) = gm_u32(f + 8);
    gm_set_u32(R(4) + 48, R(0));
    R(12) = gm_u32(R(4) + 60);
    R(5) = gm_u32(R(4) + 72);
    R(0) = gm_u32(R(12) + 144);
    gm_set_u32(f + 36, R(0));
    LFS(1, R(5) + 68);
    LFS(3, f + 36);
    R(3) = gm_u32(R(12) + 160);
    FS(31, F(3) / F(1));
    gm_set_u32(f + 52, R(3));
    R(0) = gm_u32(f + 12);
    gm_set_u32(f + 76, R(0));
    LFS(4, f + 52);
    LFD(1, f + 72);
    FS(1, F(1) - F(2));
    LFS(5, R(4) + 52);
    FS(30, F(6) * F(4));
    LFS(3, R(4) + 64);
    LFS(4, R(4) + 56);
    FS(31, F(31) * F(5));
    LFS(2, R(4) + 68);
    FS(30, F(30) * F(4));
    R(11) = gm_u32(R(12) + 132);
    FS(29, F(3) * F(5));
    R(10) = gm_u32(R(12) + 136);
    FS(28, F(2) * F(4));
    R(9) = gm_u32(R(12) + 140);
    R(8) = gm_u32(R(12) + 148);
    FS(1, F(1) * F(0));
    R(7) = gm_u32(R(12) + 152);
    R(6) = gm_u32(R(12) + 156);
    R(5) = gm_u32(R(12) + 164);
    R(4) = gm_u32(R(12) + 168);
    R(3) = gm_u32(R(12) + 172);
    R(0) = gm_u32(R(12) + 176);
    gm_set_u32(f + 24, R(11));
    gm_set_u32(f + 28, R(10));
    gm_set_u32(f + 32, R(9));
    gm_set_u32(f + 40, R(8));
    gm_set_u32(f + 44, R(7));
    gm_set_u32(f + 48, R(6));
    gm_set_u32(f + 56, R(5));
    gm_set_u32(f + 60, R(4));
    gm_set_u32(f + 64, R(3));
    gm_set_u32(f + 68, R(0));
    BL(0x800E5F34u, __cvt_fp2unsigned_802DCC4C);
    R(0) = gm_u32(f + 8);
    gm_set_u32(f + 84, R(0));
    LFD(2, D_4_5036e15_CD08);
    LFD(1, f + 80);
    LFS(0, F_0_5_CD18);
    FS(1, F(1) - F(2));
    gm_set_u32(f + 12, R(3));
    FS(1, F(1) * F(0));
    BL(0x800E5F58u, __cvt_fp2unsigned_802DCC4C);
    FMR(1, 28);
    gm_set_u32(f + 8, R(3));
    BL(0x800E5F64u, __cvt_fp2unsigned_802DCC4C);
    FMR(1, 29);
    NV_R(29, R(3));
    BL(0x800E5F70u, __cvt_fp2unsigned_802DCC4C);
    R(4) = gm_u32(f + 16);
    NV_R(30, R(3));
    R(0) = gm_u32(f + 8);
    LFS(0, F_0_5_CD18);
    R(0) = R(4) + R(0);
    gm_set_u32(f + 76, R(0));
    FS(0, F(0) * F(28));
    LFD(2, D_4_5036e15_CD08);
    LFD(1, f + 72);
    FS(1, F(1) - F(2));
    FS(0, F(30) - F(0));
    FS(1, F(1) + F(0));
    BL(0x800E5FA4u, __cvt_fp2unsigned_802DCC4C);
    R(4) = gm_u32(f + 20);
    NV_R(31, R(3));
    R(0) = gm_u32(f + 12);
    LFS(0, F_0_5_CD18);
    R(0) = R(4) + R(0);
    gm_set_u32(f + 84, R(0));
    FS(0, F(0) * F(29));
    LFD(2, D_4_5036e15_CD08);
    LFD(1, f + 80);
    FS(1, F(1) - F(2));
    FS(0, F(31) - F(0));
    FS(1, F(1) + F(0));
    BL(0x800E5FD8u, __cvt_fp2unsigned_802DCC4C);
    R(4) = R(31);
    R(5) = R(30);
    R(6) = R(29);
    BL(0x800E5FE8u, hle_GXSetScissor);
}

/* 0x800E6030: calls GXSetCullMode, GXSetScissor */
static void sys_e6030(GM_CTX) {
    I2_FN(0x800E6030u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = 0;
    BL(0x800E6054u, GXSetCullMode_801C5860);
    R(0) = ((int32_t)R(31) * 40);
    R(6) = R(30) + R(0);
    R(3) = gm_u32(R(6) + 36);
    R(4) = gm_u32(R(6) + 40);
    R(5) = gm_u32(R(6) + 44);
    R(6) = gm_u32(R(6) + 48);
    BL(0x800E6070u, hle_GXSetScissor);
}

/* 0x800E6090: calls __dt__Q34nw4r2ut17TextWriterBase_w_Fv; virtual calls */
static void sys_e6090(GM_CTX) {
    I2_FN(0x800E6090u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(6) = 1;
    LFS(28, F_0_CCF0);
    NV_R(31, R(4));
    R(5) = gm_u32(R(4) + 0);
    R(0) = gm_u32(R(5) + 0);
    gm_set_u32(f + 8, R(0));
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(f + 12, R(0));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(f + 16, R(0));
    R(0) = gm_u32(R(5) + 12);
    gm_set_u32(f + 20, R(0));
    R(0) = gm_u32(R(5) + 16);
    gm_set_u32(f + 24, R(0));
    R(0) = gm_u32(R(5) + 20);
    gm_set_u32(f + 28, R(0));
    R(0) = gm_u32(R(5) + 24);
    gm_set_u32(f + 32, R(0));
    R(0) = gm_u32(R(5) + 28);
    gm_set_u32(f + 36, R(0));
    R(0) = gm_u32(R(5) + 32);
    gm_set_u32(f + 40, R(0));
    R(3) = gm_u32(R(5) + 36);
    R(0) = gm_u32(R(5) + 40);
    gm_set_u32(f + 48, R(0));
    gm_set_u32(f + 44, R(3));
    R(3) = gm_u32(R(5) + 44);
    R(0) = gm_u32(R(5) + 48);
    gm_set_u32(f + 56, R(0));
    gm_set_u32(f + 52, R(3));
    R(0) = gm_u32(R(5) + 52);
    gm_set_u32(f + 60, R(0));
    R(3) = gm_u32(R(5) + 56);
    R(0) = gm_u32(R(5) + 60);
    gm_set_u32(f + 68, R(0));
    gm_set_u32(f + 64, R(3));
    R(0) = gm_u16(R(5) + 64);
    gm_set_u16(f + 72, R(0));
    R(0) = gm_u8(R(5) + 66);
    gm_set_u8(f + 74, R(0));
    R(0) = gm_u8(R(5) + 67);
    gm_set_u8(f + 75, R(0));
    LFS(0, R(5) + 68);
    STFS(f + 76, 0);
    R(0) = gm_u32(R(5) + 72);
    gm_set_u32(f + 80, R(0));
    LFS(0, R(5) + 76);
    STFS(f + 84, 0);
    LFS(0, R(5) + 80);
    STFS(f + 88, 0);
    LFS(0, R(5) + 84);
    STFS(f + 92, 0);
    R(0) = gm_u32(R(5) + 88);
    gm_set_u32(f + 96, R(0));
    R(0) = gm_u32(R(5) + 92);
    gm_set_u32(f + 100, R(0));
    R(0) = gm_u32(R(5) + 96);
    gm_set_u32(f + 104, R(0));
    R(3) = gm_u32(R(4) + 4);
    LFS(29, R(5) + 36);
    R(4) = gm_u16(R(3) + 2);
    if (CMPU(R(4), 0x2u) == 0) {
        R(4) = gm_u16(R(3) + 4);
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && (v_ & 0xFFu) != 0; R(3) = (v_ >> 8); }
        R(6) = R(3) + 2;
    }
    LFD(30, D_4_5036e15_CCF8);
    NV_R(29, rotl32(R(6), 1) & 0xFFFFFFFEu);
    LFS(31, F_0_5_CD18);
    NV_R(30, 0x43300000u);
    for (;;) {
        if (CMPU(R(4), 0xFu) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(f + 80);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        BLCTR(0x800E61F8u);
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(f + 116, R(0));
        R(3) = gm_u32(R(31) + 4);
        NV_R(29, R(29) + 2);
        gm_set_u32(f + 112, R(30));
        R(4) = gm_u16(R(3) + R(29));
        LFD(0, f + 112);
        FS(0, F(0) - F(30));
        FS(0, F(31) * F(0));
        FS(28, F(28) + F(0));
        continue;
    }
    FS(28, F(28) * F(29));
    LFS(0, F_M1_CD20);
    R(5) = gm_u32(R(31) + 0);
    R(3) = (f + 8);
    R(4) = -1;
    FS(28, F(28) * F(0));
    STFS(R(5) + 44, 28);
    BL(0x800E6248u, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
}

/* 0x800E6290: calls fn_800E5DD0, fn_800E6090, fn_800E6030 */
static void sys_e6290(GM_CTX) {
    I2_FN(0x800E6290u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 4);
    R(4) = gm_u16(R(5) + 0);
    R(0) = R(4) & 0xFu;
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && (v_ & 0xFu) != 0; R(4) = (v_ >> 4); }
    CMPS(R(0), 2);
    { uint64_t t_ = (uint64_t)(R(4)) + (0) + ctx->xer_ca; R(4) = t_; ctx->xer_ca = (t_ >> 32); }
    if (!CR_BIT(ctx, 2)) {
        BL(0x800E62D4u, hle_fn_800E5DD0);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800E62E0u, hle_fn_800E6090);
    } else {
        BL(0x800E62CCu, hle_fn_800E6030);
    }
    R(3) = gm_u32(R(31) + 4);
    R(0) = R(3) + 2;
    gm_set_u32(R(31) + 4, R(0));
}

/* 0x800E6310: calls fn_800E5820, fn_800E5AD0, fn_800E5A70, fn_800E6290, fn_80229860 */
static void sys_e6310(GM_CTX) {
    I2_FN(0x800E6310u);
    R(0) = ctx->lr;
    if (CMPS(R(4), 11) == 0) {
        R(4) = R(5);
        BL(0x800E6348u, hle_fn_800E5820);
        R(3) = 1;
    } else {
        if (CMPS(R(4), 2) == 0) {
            R(4) = R(5);
            BL(0x800E6358u, hle_fn_800E5AD0);
            R(3) = 2;
        } else {
            if (CMPS(R(4), 1) == 0) {
                R(4) = R(5);
                BL(0x800E6368u, hle_fn_800E5A70);
                R(3) = 0;
            } else {
                if (CMPS(R(4), 15) == 0) {
                    R(4) = R(5);
                    BL(0x800E6378u, hle_fn_800E6290);
                    R(3) = 0;
                } else {
                    BL(0x800E6384u, hle_fn_80229860);
                }
            }
        }
    }
}

/* 0x800E63A0: calls getFont__10dFontMng_cFi, fn_8022D3C0, __dt__Q34nw4r2ut17TextWriterBase_w_Fv; virtual calls; uses TAGPROCESSOR_C_ISZEROWIDTHSPACE */
static void sys_e63a0(GM_CTX) {
    I2_FN(0x800E63A0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(3) = 1;
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x800E63DCu, hle_getFont__10dFontMng_cFi);
    R(4) = gm_u32(R(29) + 4);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(0) = gm_u16(R(4) + 0);
    R(12) = gm_u32(R(12) + 72);
    R(4) = R(0) & 0xFFu;
    ctx->ctr = R(12);
    BLCTR(0x800E63FCu);
    R(4) = gm_u32(R(29) + 0);
    R(0) = R(3) ^ 0x80000000u;
    NV_R(31, 0x43300000u);
    gm_set_u32(f + 116, R(0));
    R(3) = gm_u32(R(4) + 72);
    gm_set_u32(f + 112, R(31));
    R(12) = gm_u32(R(3) + 0);
    LFD(1, D_4_5036e15_CCF8);
    LFD(0, f + 112);
    R(12) = gm_u32(R(12) + 16);
    FS(30, F(0) - F(1));
    LFS(31, R(4) + 40);
    ctx->ctr = R(12);
    BLCTR(0x800E6434u);
    R(4) = gm_u32(R(29) + 0);
    R(0) = R(3) ^ 0x80000000u;
    gm_set_u32(f + 124, R(0));
    R(3) = (f + 8);
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(f + 8, R(0));
    LFD(1, D_4_5036e15_CCF8);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(f + 12, R(0));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(f + 16, R(0));
    R(0) = gm_u32(R(4) + 12);
    gm_set_u32(f + 20, R(0));
    R(0) = gm_u32(R(4) + 16);
    gm_set_u32(f + 24, R(0));
    R(0) = gm_u32(R(4) + 20);
    gm_set_u32(f + 28, R(0));
    R(0) = gm_u32(R(4) + 24);
    gm_set_u32(f + 32, R(0));
    R(0) = gm_u32(R(4) + 28);
    gm_set_u32(f + 36, R(0));
    R(0) = gm_u32(R(4) + 32);
    gm_set_u32(f + 40, R(0));
    R(5) = gm_u32(R(4) + 36);
    R(0) = gm_u32(R(4) + 40);
    gm_set_u32(f + 48, R(0));
    gm_set_u32(f + 44, R(5));
    R(5) = gm_u32(R(4) + 44);
    R(0) = gm_u32(R(4) + 48);
    gm_set_u32(f + 56, R(0));
    gm_set_u32(f + 52, R(5));
    R(0) = gm_u32(R(4) + 52);
    gm_set_u32(f + 60, R(0));
    R(5) = gm_u32(R(4) + 56);
    R(0) = gm_u32(R(4) + 60);
    gm_set_u32(f + 68, R(0));
    gm_set_u32(f + 64, R(5));
    R(0) = gm_u16(R(4) + 64);
    gm_set_u16(f + 72, R(0));
    R(0) = gm_u8(R(4) + 66);
    gm_set_u8(f + 74, R(0));
    R(0) = gm_u8(R(4) + 67);
    gm_set_u8(f + 75, R(0));
    LFS(0, R(4) + 68);
    STFS(f + 76, 0);
    R(0) = gm_u32(R(4) + 72);
    gm_set_u32(f + 80, R(0));
    LFS(0, R(4) + 76);
    STFS(f + 84, 0);
    LFS(0, R(4) + 80);
    STFS(f + 88, 0);
    LFS(0, R(4) + 84);
    STFS(f + 92, 0);
    gm_set_u32(f + 120, R(31));
    R(0) = gm_u32(R(4) + 88);
    gm_set_u32(f + 96, R(0));
    LFD(0, f + 120);
    R(0) = gm_u32(R(4) + 92);
    FS(0, F(0) - F(1));
    gm_set_u32(f + 100, R(0));
    R(0) = gm_u32(R(4) + 96);
    FS(1, F(0) * F(31));
    gm_set_u32(f + 104, R(0));
    gm_set_u32(f + 80, R(30));
    BL(0x800E6538u, hle_fn_8022D3C0);
    LFS(0, f + 44);
    R(0) = gm_u8(TAGPROCESSOR_C_ISZEROWIDTHSPACE);
    FS(1, F(30) * F(0));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, F_0_CCF0);
    }
    R(3) = gm_u32(R(29) + 0);
    LFS(0, R(3) + 44);
    FS(0, F(0) + F(1));
    STFS(R(3) + 44, 0);
    R(3) = gm_u32(R(29) + 0);
    LFS(1, R(28) + 0);
    LFS(2, R(3) + 44);
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 1)) {
        FMR(1, 2);
    }
    LFS(0, R(28) + 8);
    STFS(R(28) + 0, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        FMR(2, 0);
    }
    STFS(R(28) + 8, 2);
    R(3) = (f + 8);
    R(4) = -1;
    R(5) = gm_u32(R(29) + 4);
    R(0) = R(5) + 4;
    gm_set_u32(R(29) + 4, R(0));
    BL(0x800E65ACu, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
}

/* 0x800E65E0: calls fn_8022D4A0, fn_8022D560 */
static void sys_e65e0(GM_CTX) {
    I2_FN(0x800E65E0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFD(2, D_4_5036e15_CD08);
    R(0) = 0x43300000u;
    LFS(0, F_100);
    NV_R(31, R(4));
    R(3) = gm_u32(R(4) + 4);
    gm_set_u32(f + 8, R(0));
    R(0) = gm_u16(R(3) + 0);
    gm_set_u32(f + 12, R(0));
    R(3) = gm_u32(R(4) + 0);
    LFD(1, f + 8);
    FS(1, F(1) - F(2));
    FS(31, F(1) / F(0));
    BL(0x800E662Cu, hle_fn_8022D4A0);
    R(3) = gm_u32(R(31) + 0);
    BL(0x800E6634u, hle_fn_8022D560);
    R(3) = gm_u32(R(31) + 0);
    LFS(0, R(3) + 40);
    FS(31, F(31) * F(0));
    STFS(R(3) + 36, 31);
    STFS(R(3) + 40, 31);
    R(3) = gm_u32(R(31) + 0);
    BL(0x800E6650u, hle_fn_8022D560);
    R(3) = gm_u32(R(31) + 4);
    R(0) = R(3) + 2;
    gm_set_u32(R(31) + 4, R(0));
}

/* 0x800E6680: calls CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi, fn_8022D4A0, __dt__Q34nw4r2ut17TextWriterBase_w_Fv */
static void sys_e6680(GM_CTX) {
    I2_FN(0x800E6680u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(3) = gm_u32(R(5) + 4);
    R(0) = 0;
    NV_R(31, gm_u32(R(5) + 0));
    NV_R(25, R(4));
    R(7) = gm_u16(R(3) + 0);
    NV_R(28, R(3) + 2);
    R(3) = gm_u32(R(31) + 0);
    NV_R(26, R(5));
    gm_set_u32(f + 8, R(3));
    R(3) = rotl32(R(7), 25) & 0x1FEu;
    NV_R(27, R(28) + R(3));
    NV_R(29, R(7) & 0xFFu);
    R(3) = gm_u32(R(31) + 4);
    NV_R(30, rotl32(R(7), 24) & 0xFFu);
    gm_set_u32(f + 12, R(3));
    R(3) = R(31);
    LFS(4, F_0_6);
    R(4) = R(27);
    R(6) = gm_u32(R(31) + 8);
    gm_set_u32(f + 16, R(6));
    LFS(1, F_0_CCF0);
    R(6) = gm_u32(R(31) + 12);
    gm_set_u32(f + 20, R(6));
    LFS(0, F_3_40282e38);
    R(6) = gm_u32(R(31) + 16);
    gm_set_u32(f + 24, R(6));
    R(6) = gm_u32(R(31) + 20);
    gm_set_u32(f + 28, R(6));
    R(6) = gm_u32(R(31) + 24);
    gm_set_u32(f + 32, R(6));
    R(6) = gm_u32(R(31) + 28);
    gm_set_u32(f + 36, R(6));
    R(6) = gm_u32(R(31) + 32);
    gm_set_u32(f + 40, R(6));
    R(7) = gm_u32(R(31) + 36);
    R(6) = gm_u32(R(31) + 40);
    gm_set_u32(f + 48, R(6));
    gm_set_u32(f + 44, R(7));
    LFS(2, f + 48);
    R(7) = gm_u32(R(31) + 44);
    R(6) = gm_u32(R(31) + 48);
    FS(3, F(4) * F(2));
    gm_set_u32(f + 56, R(6));
    LFS(2, f + 44);
    gm_set_u32(f + 52, R(7));
    FS(4, F(4) * F(2));
    R(6) = gm_u32(R(31) + 52);
    gm_set_u32(f + 60, R(6));
    R(7) = gm_u32(R(31) + 56);
    R(6) = gm_u32(R(31) + 60);
    gm_set_u32(f + 68, R(6));
    gm_set_u32(f + 64, R(7));
    R(6) = gm_u16(R(31) + 64);
    gm_set_u16(f + 72, R(6));
    R(6) = gm_u8(R(31) + 66);
    gm_set_u8(f + 74, R(6));
    R(6) = gm_u8(R(31) + 67);
    gm_set_u8(f + 75, R(6));
    LFS(2, R(31) + 68);
    STFS(f + 76, 2);
    R(6) = gm_u32(R(31) + 72);
    gm_set_u32(f + 80, R(6));
    LFS(2, R(31) + 76);
    STFS(f + 84, 2);
    LFS(2, R(31) + 80);
    STFS(f + 88, 2);
    LFS(2, R(31) + 84);
    STFS(f + 92, 2);
    R(6) = gm_u32(R(31) + 88);
    gm_set_u32(f + 96, R(6));
    R(6) = gm_u32(R(31) + 92);
    gm_set_u32(f + 100, R(6));
    R(6) = gm_u32(R(31) + 96);
    gm_set_u32(f + 104, R(6));
    gm_set_u32(f + 100, R(0));
    STFS(f + 88, 1);
    STFS(f + 44, 3);
    STFS(f + 48, 4);
    STFS(f + 84, 0);
    LFS(31, R(31) + 76);
    STFS(R(31) + 76, 0);
    R(0) = gm_u32(R(5) + 16);
    R(5) = R(29);
    R(0) = R(0) & 0x1u;
    NV_R(24, R(0) ^ 0x1u);
    BL(0x800E67FCu, hle_CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi);
    FMR(30, 1);
    R(4) = R(28);
    R(5) = R(30);
    R(3) = (f + 8);
    BL(0x800E6810u, hle_CalcStringWidth__Q34nw4r2ut10TextWriterCFPCwi);
    cr_fcmp(ctx, 0, F(30), F(1));
    if (!CR_BIT(ctx, 0)) {
        FMR(1, 30);
    }
    if (CMPS(R(24), 0) == 0) {
        LFS(0, F_0_CCF0);
    } else {
        LFS(0, R(31) + 80);
    }
    STFS(R(31) + 76, 31);
    FS(1, F(1) + F(0));
    R(3) = R(31);
    LFS(0, R(31) + 44);
    FS(0, F(0) + F(1));
    STFS(R(31) + 44, 0);
    LFS(0, R(25) + 0);
    FS(0, F(0) + F(1));
    STFS(R(25) + 8, 0);
    BL(0x800E685Cu, hle_fn_8022D4A0);
    LFS(0, R(25) + 4);
    R(0) = rotl32(R(29), 1) & 0x1FEu;
    R(0) = R(27) + R(0);
    R(3) = (f + 8);
    FS(0, F(0) + F(1));
    R(4) = -1;
    STFS(R(25) + 12, 0);
    gm_set_u32(R(26) + 4, R(0));
    BL(0x800E6880u, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
    R(11) = (f + 144);
}

/* 0x800E68B0: calls fn_800E6680, fn_800E65E0, fn_800E63A0, fn_80229990 */
static void sys_e68b0(GM_CTX) {
    I2_FN(0x800E68B0u);
    R(0) = ctx->lr;
    if (CMPS(R(5), 2) == 0) {
        R(5) = R(6);
        BL(0x800E68E8u, hle_fn_800E6680);
        R(3) = 2;
    } else {
        if (CMPS(R(5), 1) == 0) {
            R(4) = R(6);
            BL(0x800E68F8u, hle_fn_800E65E0);
            R(3) = 0;
        } else {
            if (CMPS(R(5), 11) == 0) {
                R(5) = R(6);
                BL(0x800E6908u, hle_fn_800E63A0);
                R(3) = 1;
            } else {
                if (CMPS(R(5), 15) == 0) {
                    R(3) = 0;
                } else {
                    BL(0x800E691Cu, hle_fn_80229990);
                }
            }
        }
    }
}

/* 0x800E6930: a leaf (its arguments' fields only) */
static void sys_e6930(GM_CTX) {
    if (CMPS(R(4), 1000) < 0) {
        if (CMPS(R(4), 100) < 0) {
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && (v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
            R(0) = 10;
            { uint64_t t_ = (uint64_t)(~R(0)) + (R(4)) + 1; R(0) = t_; ctx->xer_ca = (t_ >> 32); }
            R(0) = 0;
            { uint64_t t_ = (uint64_t)(R(3)) + (R(0)) + ctx->xer_ca; R(3) = t_; ctx->xer_ca = (t_ >> 32); }
            R(3) = R(3) + 1;
        } else {
            R(3) = 3;
            return;
        }
    } else {
        R(3) = 4;
        return;
    }
}

/* 0x800E6970: a leaf (its arguments' fields only) */
static void sys_e6970(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 4, R(0));
    gm_set_u16(R(3) + 6, R(0));
    gm_set_u16(R(3) + 8, R(0));
    gm_set_u16(R(3) + 10, R(0));
    gm_set_u16(R(3) + 12, R(0));
    gm_set_u16(R(3) + 14, R(0));
    gm_set_u16(R(3) + 16, R(0));
    gm_set_u16(R(3) + 18, R(0));
    gm_set_u16(R(3) + 20, R(0));
    gm_set_u16(R(3) + 22, R(0));
    gm_set_u16(R(3) + 24, R(0));
    gm_set_u16(R(3) + 26, R(0));
    gm_set_u16(R(3) + 28, R(0));
    gm_set_u16(R(3) + 30, R(0));
    gm_set_u16(R(3) + 32, R(0));
    gm_set_u16(R(3) + 34, R(0));
}

/* 0x800E69C0: calls fn_800CDC40, wcslen, fn_800CE7D0, fn_800E6970, memcpy; uses DINFO_C_M_INSTANCE */
static void sys_e69c0(GM_CTX) {
    I2_FN(0x800E69C0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    NV_R(28, R(5));
    NV_R(31, R(6));
    NV_R(26, R(3));
    NV_R(27, R(4));
    R(3) = R(28);
    R(4) = R(31);
    BL(0x800E69F0u, hle_fn_800CDC40);
    NV_R(29, R(3));
    BL(0x800E69F8u, wcslen_802E441C);
    CMPS(R(27), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(31);
        BL(0x800E6A1Cu, hle_fn_800CE7D0);
        NV_R(31, R(3));
    } else {
        NV_R(31, gm_u8(R(26) + 196));
    }
    R(3) = R(26);
    BL(0x800E6A28u, hle_fn_800E6970);
    R(0) = rotl32(R(31), 1) & 0x1FEu;
    R(3) = D_8042CCE0;
    R(0) = gm_u16(R(3) + R(0));
    R(4) = R(29);
    gm_set_u16(R(26) + 4, R(0));
    R(3) = R(26) + 6;
    R(5) = rotl32(R(30), 1) & 0xFFFFFFFEu;
    BL(0x800E6A48u, memcpy_80004364);
    R(3) = gm_u32(DINFO_C_M_INSTANCE);
    R(0) = gm_u8(R(3) + 986);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u16(R(26) + 6);
        R(0) = R(3) + 256;
        gm_set_u16(R(26) + 6, R(0));
    } else {
        R(3) = gm_u16(R(26) + 6);
        R(0) = R(3) + 512;
        gm_set_u16(R(26) + 6, R(0));
    }
    R(11) = (f + 32);
    R(3) = R(30) + 2;
}

/* 0x800E6A90: calls fn_800E6970, fn_800CDC70, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e6a90(GM_CTX) {
    I2_FN(0x800E6A90u);
    R(0) = ctx->lr;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(31, gm_u32(R(5) + 948));
    BL(0x800E6ABCu, hle_fn_800E6970);
    R(0) = gm_u8(R(30) + 0);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(3) = R(31) + 1;
                R(4) = R(29) + 4;
                R(5) = 16;
                R(6) = 1;
                R(7) = 1;
                BL(0x800E6B28u, hle_fn_800CDC70);
            }
        } else {
            R(3) = R(31) + -1;
            R(4) = R(29) + 4;
            R(5) = 16;
            R(6) = 1;
            R(7) = 0;
            BL(0x800E6B04u, hle_fn_800CDC70);
        }
    } else {
        R(3) = R(31);
        R(4) = R(29) + 4;
        R(5) = 16;
        R(6) = 1;
        R(7) = 0;
        BL(0x800E6AE0u, hle_fn_800CDC70);
    }
    R(3) = R(29) + 4;
    BL(0x800E6B30u, wcslen_802E441C);
}

/* 0x800E6B50: calls fn_800E6930, fn_800CDC70, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e6b50(GM_CTX) {
    I2_FN(0x800E6B50u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(4) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(31, gm_u32(R(4) + 952));
    R(4) = R(31);
    BL(0x800E6B78u, hle_fn_800E6930);
    R(6) = R(3);
    R(3) = R(31);
    R(4) = R(30) + 4;
    R(5) = 16;
    R(7) = 1;
    BL(0x800E6B90u, hle_fn_800CDC70);
    R(3) = R(30) + 4;
    BL(0x800E6B98u, wcslen_802E441C);
}

/* 0x800E6BB0: calls fn_800E69C0 */
static void sys_e6bb0(GM_CTX) {
    R(0) = gm_u8(R(5) + 0);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(6) = 3;
        }
    } else {
        R(6) = 1;
    }
    R(5) = 0;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E6BE0: calls fn_800CDC70, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e6be0(GM_CTX) {
    I2_FN(0x800E6BE0u);
    R(0) = ctx->lr;
    R(5) = 16;
    R(7) = 1;
    NV_R(31, R(3));
    R(4) = R(31) + 4;
    R(6) = gm_u32(DINFO_C_M_INSTANCE);
    R(3) = gm_u32(R(6) + 956);
    R(6) = 3;
    BL(0x800E6C10u, hle_fn_800CDC70);
    R(3) = R(31) + 4;
    BL(0x800E6C18u, wcslen_802E441C);
}

/* 0x800E6C30: calls fn_800E69C0 */
static void sys_e6c30(GM_CTX) {
    R(5) = 0;
    R(6) = 5;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E6C40: calls fn_800E69C0; uses JUMPTABLE_8031B108 */
static void sys_e6c40(GM_CTX) {
    R(0) = gm_u8(R(5) + 0);
    if (CMPU(R(0), 0xEu) <= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = JUMPTABLE_8031B108;
        R(5) = gm_u32(R(5) + R(0));
        ctx->ctr = R(5);
        switch (ctx->ctr) {
        case 0x800E6C64u:
            R(6) = 14;
            break;
        case 0x800E6C6Cu:
            R(6) = 15;
            break;
        case 0x800E6C74u:
            R(6) = 16;
            break;
        case 0x800E6C7Cu:
            R(6) = 17;
            break;
        case 0x800E6C84u:
            R(6) = 18;
            break;
        case 0x800E6C8Cu:
            R(6) = 19;
            break;
        case 0x800E6C94u:
            R(6) = 20;
            break;
        case 0x800E6C9Cu:
            R(6) = 21;
            break;
        case 0x800E6CA4u:
            R(6) = 22;
            break;
        case 0x800E6CACu:
            R(6) = 23;
            break;
        case 0x800E6CB4u:
            R(6) = 25;
            break;
        case 0x800E6CBCu:
            R(6) = 24;
            break;
        case 0x800E6CC4u:
            R(6) = 29;
            break;
        case 0x800E6CCCu:
            R(6) = 30;
            break;
        case 0x800E6CD4u:
            R(6) = 31;
            break;
        default: rt_fatal("800E6C40: jump table target %08X", ctx->ctr); return;
        }
    }
    R(5) = 0;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E6CE0: calls fn_800E6930, fn_800CDC70, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e6ce0(GM_CTX) {
    I2_FN(0x800E6CE0u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(4) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(31, gm_u32(R(4) + 960));
    R(4) = R(31);
    BL(0x800E6D08u, hle_fn_800E6930);
    R(6) = R(3);
    R(3) = R(31);
    R(4) = R(30) + 4;
    R(5) = 16;
    R(7) = 1;
    BL(0x800E6D20u, hle_fn_800CDC70);
    R(3) = R(30) + 4;
    BL(0x800E6D28u, wcslen_802E441C);
}

/* 0x800E6D40: calls fn_800E69C0; uses DINFO_C_M_INSTANCE */
static void sys_e6d40(GM_CTX) {
    R(0) = gm_u8(R(5) + 0);
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                if (CMPU(R(0), 0x3u) == 0) {
                    R(5) = gm_u8(R(5) + 985);
                    R(0) = -(int32_t)R(5);
                    R(0) = R(0) |R(5);
                    R(5) = rotl32(R(0), 1) & 0x1u;
                    R(6) = R(5) + 3;
                }
            } else {
                R(6) = 7;
            }
        } else {
            R(6) = 8;
        }
    } else {
        R(0) = gm_u8(R(5) + 985);
        if (CMPS(R(0), 0) == 0) {
            R(6) = 2;
        } else {
            R(6) = 10;
        }
    }
    R(5) = 0;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E6DB0: calls fn_800E6970, wcslen */
static void sys_e6db0(GM_CTX) {
    I2_FN(0x800E6DB0u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800E6DD0u, hle_fn_800E6970);
    R(3) = gm_u8(R(31) + 1);
    R(0) = 1;
    gm_set_u16(R(30) + 6, R(3));
    R(3) = R(30) + 4;
    gm_set_u16(R(30) + 4, R(0));
    BL(0x800E6DE8u, wcslen_802E441C);
}

/* 0x800E6E00: calls fn_800E6970, memcpy, wcslen */
static void sys_e6e00(GM_CTX) {
    I2_FN(0x800E6E00u);
    R(0) = ctx->lr;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800E6E20u, hle_fn_800E6970);
    R(4) = gm_u8(R(31) + 0);
    R(3) = R(31) + 1;
    R(5) = 0;
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) == 0) break;
        GM_LOOP();
        R(3) = R(3) + 1;
        R(5) = R(5) + 1;
        continue;
    }
    R(0) = 2;
    R(4) = (rotl32(R(5), 7) & 0xFF00u) | (R(4) & ~0xFF00u);
    gm_set_u16(R(30) + 6, R(4));
    R(3) = R(30) + 8;
    R(4) = R(31) + 1;
    gm_set_u16(R(30) + 4, R(0));
    BL(0x800E6E60u, memcpy_80004364);
    R(3) = R(30) + 4;
    BL(0x800E6E68u, wcslen_802E441C);
}

/* 0x800E6E80: calls fn_800E69C0 */
static void sys_e6e80(GM_CTX) {
    R(0) = gm_u8(R(5) + 0);
    R(6) = 0;
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                if (CMPU(R(0), 0x3u) != 0) {
                    if (CMPU(R(0), 0x4u) != 0) {
                        if (CMPU(R(0), 0x5u) == 0) {
                            R(6) = 11;
                        }
                    } else {
                        R(6) = 4;
                    }
                } else {
                    R(6) = 2;
                }
            } else {
                R(6) = 8;
            }
        } else {
            R(6) = 7;
        }
    } else {
        R(6) = 6;
    }
    R(5) = 0;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E6EF0: calls fn_800E6970, wcslen; uses DINFO_C_M_INSTANCE, MVIDEO_M_VIDEO */
static void sys_e6ef0(GM_CTX) {
    I2_FN(0x800E6EF0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    LFS(0, F_0_CCF0);
    NV_R(31, R(3));
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    R(0) = gm_u32(R(5) + 968);
    R(7) = gm_u32(R(5) + 992);
    R(9) = R(0) & 0xFFFFu;
    R(6) = gm_u32(R(5) + 988);
    R(8) = ((int32_t)R(9) * 40);
    R(5) = R(3) + R(8);
    gm_set_u32(R(5) + 60, R(6));
    LFS(1, R(6) + 76);
    STFS(R(5) + 64, 1);
    LFS(1, R(6) + 80);
    STFS(R(5) + 68, 1);
    gm_set_u32(R(5) + 72, R(7));
    LFS(6, R(7) + 52);
    LFS(4, R(7) + 60);
    LFS(5, R(7) + 56);
    LFS(3, R(7) + 64);
    FS(7, F(4) - F(6));
    LFS(2, R(7) + 68);
    FS(8, F(3) - F(5));
    LFS(1, R(7) + 72);
    FS(2, F(7) / F(2));
    STFS(f + 20, 3);
    STFS(f + 8, 6);
    STFS(f + 12, 5);
    STFS(f + 16, 4);
    FS(3, F(8) / F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_M1_CD20);
        FS(2, F(2) * F(0));
    }
    LFS(0, F_0_CCF0);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_M1_CD20);
        FS(3, F(3) * F(0));
    }
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    R(0) = 0x43300000u;
    R(6) = R(3) + R(8);
    gm_set_u32(f + 24, R(0));
    R(5) = gm_u32(R(5) + 0);
    NV_R(30, rotl32(R(9), 4) & 0xFFF0u);
    LFD(1, D_4_5036e15_CD08);
    R(3) = R(31);
    R(5) = gm_u16(R(5) + 4);
    gm_set_u32(f + 28, R(5));
    LFD(0, f + 24);
    gm_set_u32(f + 32, R(0));
    FS(0, F(0) - F(1));
    FS(0, F(0) / F(2));
    STFS(R(6) + 52, 0);
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    R(5) = gm_u32(R(5) + 0);
    R(0) = gm_u16(R(5) + 6);
    gm_set_u32(f + 36, R(0));
    LFD(0, f + 32);
    FS(0, F(0) - F(1));
    FS(0, F(0) / F(3));
    STFS(R(6) + 56, 0);
    R(4) = gm_u8(R(4) + 0);
    R(0) = R(4) + 1;
    R(0) = R(0) & 0xFFFFu;
    NV_R(30, R(30) |R(0));
    BL(0x800E700Cu, hle_fn_800E6970);
    R(0) = 15;
    gm_set_u16(R(31) + 4, R(0));
    R(3) = R(31) + 4;
    gm_set_u16(R(31) + 6, R(30));
    BL(0x800E7020u, wcslen_802E441C);
}

/* 0x800E7040: calls fn_800E69C0 */
static void sys_e7040(GM_CTX) {
    R(6) = R(5);
    R(5) = 0;
    R(0) = gm_u8(R(6) + 0);
    R(6) = 3;
    if (CMPS(R(0), 0) != 0) {
        R(6) = 1;
    }
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E7060: calls fn_800CDDB0, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e7060(GM_CTX) {
    I2_FN(0x800E7060u);
    R(0) = ctx->lr;
    R(5) = 16;
    R(7) = 0;
    NV_R(31, R(3));
    R(4) = R(31) + 4;
    R(6) = gm_u32(DINFO_C_M_INSTANCE);
    R(3) = gm_u32(R(6) + 964);
    R(6) = 1;
    BL(0x800E7090u, hle_fn_800CDDB0);
    R(3) = R(31) + 4;
    BL(0x800E7098u, wcslen_802E441C);
}

/* 0x800E70B0: calls fn_800CDC70, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e70b0(GM_CTX) {
    I2_FN(0x800E70B0u);
    R(0) = ctx->lr;
    R(5) = 16;
    R(6) = 4;
    R(7) = 0;
    NV_R(30, R(3));
    R(4) = R(30) + 4;
    NV_R(31, gm_u32(DINFO_C_M_INSTANCE));
    R(3) = gm_u32(R(31) + 976);
    BL(0x800E70E4u, hle_fn_800CDC70);
    R(0) = 95;
    gm_set_u16(R(30) + 12, R(0));
    R(4) = R(30) + 14;
    R(5) = 12;
    R(3) = gm_u32(R(31) + 980);
    R(6) = 4;
    R(7) = 0;
    BL(0x800E7104u, hle_fn_800CDC70);
    R(3) = R(30) + 4;
    BL(0x800E710Cu, wcslen_802E441C);
}

/* 0x800E7130: calls fn_800E6970, fn_800CDDB0, wcslen; uses DINFO_C_M_INSTANCE */
static void sys_e7130(GM_CTX) {
    I2_FN(0x800E7130u);
    R(0) = ctx->lr;
    NV_R(30, R(3));
    R(4) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(31, gm_u32(R(4) + 972));
    BL(0x800E7154u, hle_fn_800E6970);
    R(3) = R(31);
    R(4) = R(30) + 4;
    R(5) = 16;
    R(6) = 1;
    R(7) = 0;
    BL(0x800E716Cu, hle_fn_800CDDB0);
    R(3) = R(30) + 4;
    BL(0x800E7174u, wcslen_802E441C);
}

/* 0x800E7190: calls fn_800E69C0 */
static void sys_e7190(GM_CTX) {
    R(5) = 0;
    R(6) = 32;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E71A0: calls fn_800E69C0 */
static void sys_e71a0(GM_CTX) {
    R(6) = R(5);
    R(5) = 0;
    R(6) = gm_u8(R(6) + 0);
    R(0) = -(int32_t)R(6);
    R(0) = R(0) |R(6);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x7FFFFFFFu) != 0; R(6) = (v_ >> 31); }
    R(6) = R(6) + 34;
    hle_fn_800E69C0(ctx, base);
}

/* 0x800E71C0 TagProcessor_c::preProcess: calls fn_802D7820, memcpy, fn_800E6DB0, fn_800E6E00, fn_800E6A90, fn_800E6B50, fn_800E6BB0, fn_800E6BE0 ... */
static void sys_e71c0(GM_CTX) {
    I2_FN(0x800E71C0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(11) = (f + 80);
    NV_R(21, R(5));
    NV_R(20, R(3));
    NV_R(29, R(4));
    NV_R(22, R(6));
    NV_R(23, R(7));
    NV_R(24, R(8));
    NV_R(25, R(9));
    NV_R(26, R(10));
    NV_R(28, R(21));
    NV_R(27, 0);
    NV_R(31, 0x80320000u);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u16(R(29) + 0);
        if (CMPS(R(3), 0) == 0) break;
        if (CMPU(R(3), 0x1Au) != 0) {
            gm_set_u16(R(28) + 0, R(3));
            NV_R(29, R(29) + 2);
            NV_R(28, R(28) + 2);
        } else {
            gm_set_u8(f + 8, R(30));
            R(4) = R(29) + 2;
            R(5) = (f + 8);
            R(6) = (f + 16);
            gm_set_u32(f + 16, R(30));
            R(7) = (f + 12);
            gm_set_u32(f + 12, R(30));
            BL(0x800E7244u, hle_fn_802D7820);
            R(0) = gm_u32(f + 16);
            if (CMPS(R(0), 0) == 0) {
                R(5) = gm_u8(f + 8);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = R(5) + 2;
                BL(0x800E742Cu, memcpy_80004364);
                R(0) = gm_u8(f + 8);
                R(3) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                R(0) = R(3) + 1;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                NV_R(28, R(28) + R(0));
            } else {
                if (CMPS(R(24), R(27)) <= 0) {
                    R(3) = R(0) & 0xFF0000u;
                    R(5) = R(0) & 0xFFFFu;
                    R(0) = R(3) + 0xFF010000u;
                    CMPU(R(0), 0x0u);
                    R(3) = 0;
                    if (CR_BIT(ctx, 2)) {
                        if (CMPU(R(5), 0x2u) != 0) {
                            if (CMPU(R(5), 0x1u) == 0) {
                                R(4) = gm_u32(f + 12);
                                R(3) = R(20);
                                BL(0x800E73F8u, hle_fn_800E6DB0);
                            }
                        } else {
                            R(4) = gm_u32(f + 12);
                            R(3) = R(20);
                            BL(0x800E73E0u, hle_fn_800E6E00);
                        }
                    } else {
                        if (CMPU(R(5), 0x13u) <= 0) {
                            R(4) = R(31) + -20156;
                            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                            R(4) = gm_u32(R(4) + R(0));
                            ctx->ctr = R(4);
                            switch (ctx->ctr) {
                            case 0x800E72CCu:
                                R(4) = gm_u32(f + 12);
                                R(3) = R(20);
                                BL(0x800E72D8u, hle_fn_800E6A90);
                                break;
                            case 0x800E72DCu:
                                R(3) = R(20);
                                BL(0x800E72E4u, hle_fn_800E6B50);
                                break;
                            case 0x800E72E8u:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E72F8u, hle_fn_800E6BB0);
                                break;
                            case 0x800E72FCu:
                                R(3) = R(20);
                                BL(0x800E7304u, hle_fn_800E6BE0);
                                break;
                            case 0x800E7308u:
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E7314u, hle_fn_800E6C30);
                                break;
                            case 0x800E7318u:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E7328u, hle_fn_800E6C40);
                                break;
                            case 0x800E732Cu:
                                R(3) = R(20);
                                BL(0x800E7334u, hle_fn_800E6CE0);
                                break;
                            case 0x800E7338u:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E7348u, hle_fn_800E6D40);
                                break;
                            case 0x800E734Cu:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E735Cu, hle_fn_800E6E80);
                                break;
                            case 0x800E7360u:
                                R(4) = gm_u32(f + 12);
                                R(3) = R(20);
                                BL(0x800E736Cu, hle_fn_800E6EF0);
                                break;
                            case 0x800E7370u:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E7380u, hle_fn_800E7040);
                                break;
                            case 0x800E7384u:
                                R(3) = R(20);
                                BL(0x800E738Cu, hle_fn_800E7060);
                                break;
                            case 0x800E7390u:
                                R(3) = R(20);
                                BL(0x800E7398u, hle_fn_800E70B0);
                                break;
                            case 0x800E739Cu:
                                R(3) = R(20);
                                BL(0x800E73A4u, hle_fn_800E7130);
                                break;
                            case 0x800E73A8u:
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E73B4u, hle_fn_800E7190);
                                break;
                            case 0x800E73B8u:
                                R(5) = gm_u32(f + 12);
                                R(3) = R(20);
                                R(4) = R(26);
                                BL(0x800E73C8u, hle_fn_800E71A0);
                                break;
                            case 0x800E73F8u:
                                break;
                            default: rt_fatal("800E71C0: jump table target %08X", ctx->ctr); return;
                            }
                        }
                    }
                    NV_R(19, rotl32(R(3), 1) & 0xFFFFFFFEu);
                    R(3) = R(28);
                    R(5) = R(19);
                    R(4) = R(20) + 4;
                    BL(0x800E740Cu, memcpy_80004364);
                    NV_R(28, R(28) + R(19));
                    NV_R(27, R(27) + 1);
                } else {
                    R(3) = R(25);
                    R(4) = 1;
                    BL(0x800E7264u, __va_arg_802DC6B8);
                    NV_R(19, gm_u32(R(3) + 0));
                    R(3) = R(19);
                    BL(0x800E7270u, wcslen_802E441C);
                    R(5) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(3) = R(28);
                    R(4) = R(19);
                    BL(0x800E7280u, memcpy_80004364);
                    R(3) = R(19);
                    NV_R(27, R(27) + 1);
                    BL(0x800E728Cu, wcslen_802E441C);
                    R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    NV_R(28, R(28) + R(0));
                }
            }
            R(0) = gm_u8(f + 8);
            R(3) = rotl32(R(0), 31) & 0x7FFFFFFFu;
            R(0) = R(3) + 1;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            NV_R(29, R(29) + R(0));
        }
        R(3) = R(28) - R(21);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(0) + R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        if (CMPU(R(22), R(0)) > 0) { GM_LOOP(); continue; }
        R(0) = rotl32(R(22), 1) & 0xFFFFFFFEu;
        R(4) = 0;
        R(3) = R(21) + R(0);
        gm_set_u16(R(3) + -2, R(4));
        if (CMPS(R(23), 0) != 0) {
            R(3) = R(28) - R(21);
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(0) + R(3);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
            gm_set_u32(R(23) + 0, R(0));
        }
        R(11) = (f + 80);
        return;
    }
    R(0) = 0;
    gm_set_u16(R(28) + 0, R(0));
    if (CMPS(R(23), 0) != 0) {
        R(3) = R(28) - R(21);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(0) + R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        gm_set_u32(R(23) + 0, R(0));
    }
    R(11) = (f + 80);
}

/* 0x800E74C0: a leaf (its arguments' fields only) */
static void sys_e74c0(GM_CTX) {
    gm_set_u32(D_8042A0D0, R(3));
}

/* 0x800E74D0: calls fn_800E7590, __dl__FPv */
static void sys_e74d0(GM_CTX) {
    I2_FN(0x800E74D0u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x800E74F8u, hle_fn_800E7590);
        CMPS(R(31), 0);
        R(0) = 0;
        gm_set_u32(D_8042A0D0, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x800E7510u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800E7530: calls isGameStop__8dGameComFUl */
static void sys_e7530(GM_CTX) {
    I2_FN(0x800E7530u);
    R(0) = ctx->lr;
    R(3) = -1;
    BL(0x800E7544u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(D_8042A0D8);
        for (;;) {
            if (CMPS(R(5), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(5) + 8);
            R(5) = gm_u32(R(5) + 4);
            R(3) = gm_u16(R(4) + 30);
            if (CMPS(R(3), 0) == 0) continue;
            R(0) = R(3) + -1;
            gm_set_u16(R(4) + 30, R(0));
            continue;
        }
    }
}

/* 0x800E7590: calls fn_80160F60, __dl__FPv */
static void sys_e7590(GM_CTX) {
    I2_FN(0x800E7590u);
    R(0) = ctx->lr;
    NV_R(30, gm_u32(D_8042A0D8));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + 8));
        NV_R(30, gm_u32(R(30) + 4));
        if (CMPS(R(31), 0) == 0) continue;
        R(4) = R(31);
        R(3) = D_8042A0D8;
        BL(0x800E75C8u, hle_fn_80160F60);
        R(3) = R(31);
        BL(0x800E75D0u, __dl__FPv_802B9280);
        continue;
    }
}

/* 0x800E75F0: calls __nw__FUl, fn_80160FE0 */
static void sys_e75f0(GM_CTX) {
    I2_FN(0x800E75F0u);
    R(0) = ctx->lr;
    R(3) = 32;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x800E7620u, __nw__FUl_802B9210);
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0;
        gm_set_u32(R(3) + 0, R(5));
        R(0) = 280;
        R(4) = R(31);
        gm_set_u32(R(3) + 4, R(5));
        gm_set_u32(R(3) + 8, R(3));
        gm_set_u16(R(3) + 28, R(5));
        gm_set_u16(R(3) + 30, R(0));
        R(3) = D_8042A0D8;
        BL(0x800E7654u, hle_fn_80160FE0);
    }
    LFS(0, R(28) + 0);
    CMPS(R(30), 1);
    STFS(R(31) + 12, 0);
    LFS(0, R(28) + 4);
    STFS(R(31) + 16, 0);
    LFS(0, R(28) + 8);
    STFS(R(31) + 20, 0);
    gm_set_u32(R(31) + 24, R(29));
    if (CR_BIT(ctx, 2)) {
        R(0) = 200;
        gm_set_u16(R(31) + 30, R(0));
    }
}

/* 0x800E76A0: calls fn_800E75F0, fn_80160F60, __dl__FPv */
static void sys_e76a0(GM_CTX) {
    I2_FN(0x800E76A0u);
    R(0) = ctx->lr;
    NV_R(30, 0);
    R(7) = gm_u32(D_8042A0D8);
    for (;;) {
        if (CMPS(R(7), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(7) + 8));
        R(7) = gm_u32(R(7) + 4);
        R(0) = gm_u32(R(31) + 24);
        if (CMPS(R(5), R(0)) != 0) continue;
        LFS(1, R(31) + 12);
        LFS(0, R(4) + 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) continue;
        LFS(1, R(31) + 16);
        LFS(0, R(4) + 4);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) continue;
        R(7) = gm_u16(R(31) + 28);
        R(0) = R(7) + 1;
        gm_set_u16(R(31) + 28, R(0));
        R(0) = gm_u16(R(31) + 30);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, 1);
        } else {
            R(0) = gm_u16(R(31) + 28);
            if (CMPS(R(0), 10) < 0) {
                NV_R(30, 2);
            } else {
                NV_R(30, 3);
            }
        }
        break;
    }
    R(0) = R(30) + -2;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(30), 1) != 0) {
            BL(0x800E7778u, hle_fn_800E75F0);
            R(3) = R(30);
        } else {
            R(3) = R(30);
        }
    } else {
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(31);
            R(3) = D_8042A0D8;
            BL(0x800E7758u, hle_fn_80160F60);
            R(3) = R(31);
            BL(0x800E7760u, __dl__FPv_802B9280);
        }
        R(3) = R(30);
    }
}

/* 0x800E77A0: a leaf (its arguments' fields only) */
static void sys_e77a0(GM_CTX) {
    R(3) = D_8042A0D8;
    R(0) = 0;
    gm_set_u32(D_8042A0D8, R(0));
    gm_set_u32(R(3) + 4, R(0));
}

/* ==== 0x800E77C0-0x800E8130: the float helpers before the frame counter (by use) ==== */

/* 0x800E77C0: calls fn_800B2ED0 */
static void sys_e77c0(GM_CTX) {
    I2_FN(0x800E77C0u);
    R(0) = ctx->lr;
    R(0) = gm_u32(R(4) + 0);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(0), R(3)) < 0) {
        R(0) = R(3);
    }
    R(3) = R(0) - R(3);
    R(3) = R(3) + 1;
    BL(0x800E77F4u, fn_800B2ED0);
    R(0) = gm_u32(R(31) + 0);
    R(3) = R(0) + R(3);
}

/* 0x800E7810: a leaf (its arguments' fields only) */
static void sys_e7810(GM_CTX) {
    LFS(3, R(3) + 0);
    LFS(0, F_0_CD28);
    FS(3, F(3) - F(2));
    STFS(R(3) + 0, 3);
    LFS(3, R(4) + 0);
    FS(3, F(3) - F(2));
    STFS(R(4) + 0, 3);
    FS(4, F(3) * F(3));
    LFS(3, R(3) + 0);
    FS(3, F(3) * F(3));
    FS(3, F(3) - F(4));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 2)) {
        FMR(1, 0);
    } else {
        FS(5, F(1) - F(2));
        LFS(0, R(3) + 4);
        LFS(2, R(4) + 4);
        FS(0, F(0) - F(2));
        FS(0, F(0) / F(3));
        FS(1, F(0) * F(4));
        FS(0, F(0) * F(5));
        FS(1, F(2) - F(1));
        FS(0, F(5) * F(0));
        FS(1, F(1) + F(0));
        return;
    }
}

/* 0x800E7880: calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, PSMTXMultVec */
static void sys_e7880(GM_CTX) {
    I2_FN(0x800E7880u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(6));
    NV_R(30, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = (f + 8);
    BL(0x800E78ACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(31);
    R(5) = R(30);
    R(3) = (f + 8);
    BL(0x800E78BCu, PSMTXMultVec_801C1160);
}

/* 0x800E78E0: calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_800E7880 */
static void sys_e78e0(GM_CTX) {
    I2_FN(0x800E78E0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(29);
    BL(0x800E7914u, hle_fn_80168400);
    gm_set_u32(f + 8, R(3));
    R(4) = R(30);
    R(3) = (f + 8);
    BL(0x800E7924u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = R(3);
    CR0(ctx, R(5));
    R(3) = R(28);
    R(4) = R(29);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
    } else {
        R(5) = gm_u32(R(5) + 12);
    }
    R(6) = R(31);
    BL(0x800E7948u, hle_fn_800E7880);
}

/* 0x800E7970: calls bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void sys_e7970(GM_CTX) {
    I2_FN(0x800E7970u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = gm_u32(R(5) + 0);
    R(5) = (f + 8);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    gm_set_u32(f + 8, R(0));
    R(4) = R(30);
    BL(0x800E79B4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FMR(1, 30);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800E79C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FMR(1, 31);
    R(3) = R(31);
    BL(0x800E79D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x800E79F0: calls bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi */
static void sys_e79f0(GM_CTX) {
    I2_FN(0x800E79F0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = gm_u32(R(5) + 0);
    R(5) = R(6);
    R(6) = R(7);
    R(7) = R(5);
    FMR(31, 2);
    FMR(30, 1);
    R(5) = (f + 8);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    gm_set_u32(f + 8, R(0));
    R(4) = R(30);
    BL(0x800E7A40u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    FMR(1, 30);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800E7A50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FMR(1, 31);
    R(3) = R(31);
    R(4) = 0;
    BL(0x800E7A60u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x800E7A80: calls bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi */
static void sys_e7a80(GM_CTX) {
    I2_FN(0x800E7A80u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = gm_u32(R(5) + 0);
    R(5) = R(6);
    R(6) = R(7);
    R(7) = R(5);
    FMR(31, 2);
    FMR(30, 1);
    R(5) = (f + 8);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    gm_set_u32(f + 8, R(0));
    R(4) = R(30);
    BL(0x800E7AD0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    FMR(1, 30);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800E7AE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FMR(1, 31);
    R(3) = R(31);
    R(4) = 0;
    BL(0x800E7AF0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x800E7B10: calls bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d8anmClrFfi */
static void sys_e7b10(GM_CTX) {
    I2_FN(0x800E7B10u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(0) = gm_u32(R(5) + 0);
    R(5) = R(6);
    R(6) = R(7);
    R(7) = R(5);
    FMR(31, 2);
    FMR(30, 1);
    R(5) = (f + 8);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    gm_set_u32(f + 8, R(0));
    R(4) = R(30);
    BL(0x800E7B60u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    FMR(1, 30);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800E7B70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FMR(1, 31);
    R(3) = R(31);
    R(4) = 0;
    BL(0x800E7B80u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x800E7BA0: calls fn_800E8010, fn_800E8110; uses DBG_C_M_BG_P */
static void sys_e7ba0(GM_CTX) {
    I2_FN(0x800E7BA0u);
    R(0) = ctx->lr;
    R(4) = D_8031B1A8;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 255);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 4) != 0) {
            if (CMPS(R(0), 9) == 0) {
                R(0) = 23;
                gm_set_u8(R(4) + 276, R(0));
                LFS(1, F_168);
                LFS(0, F_448);
                STFS(R(3) + 4, 1);
                STFS(R(3) + 8, 0);
            }
        } else {
            R(0) = 14;
            gm_set_u8(R(4) + 276, R(0));
            LFS(1, F_224);
            LFS(0, F_384);
            STFS(R(3) + 4, 1);
            STFS(R(3) + 8, 0);
        }
    } else {
        R(0) = 14;
        gm_set_u8(R(4) + 276, R(0));
        LFS(1, F_224);
        LFS(0, F_384);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
    }
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(31);
    LFS(1, F_0_CD40);
    R(4) = R(4) + 0x90000u;
    STFS(R(4) + 272, 1);
    BL(0x800E7C4Cu, hle_fn_800E8010);
    LFS(1, F_0_CD40);
    R(3) = R(31);
    BL(0x800E7C58u, hle_fn_800E8110);
    R(3) = R(31);
}

/* 0x800E7C70: calls __dl__FPv */
static void sys_e7c70(GM_CTX) {
    I2_FN(0x800E7C70u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800E7C98u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800E7CB0: a leaf (its arguments' fields only) */
static void sys_e7cb0(GM_CTX) {
    LFS(3, R(4) + 0);
    LFS(2, R(5) + 0);
    cr_fcmp(ctx, 1, F(3), F(2));
    if (!CR_BIT(ctx, 6)) {
        cr_fcmp(ctx, 0, F(3), F(2));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(3) + 0);
            cr_fcmp(ctx, 0, F(0), F(3));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 6)) {
                cr_fcmp(ctx, 0, F(0), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(1, F(0) - F(3));
                    FS(0, F(2) - F(3));
                    FS(1, F(1) / F(0));
                } else {
                    LFS(1, F_1_CD44);
                    return;
                }
            } else {
                LFS(1, F_0_CD40);
                return;
            }
        } else {
            LFS(0, R(3) + 0);
            cr_fcmp(ctx, 0, F(0), F(3));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 6)) {
                cr_fcmp(ctx, 0, F(0), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(1, F(0) - F(3));
                    FS(0, F(2) - F(3));
                    FS(1, F(1) / F(0));
                    return;
                }
                LFS(1, F_1_CD44);
                return;
            }
            LFS(1, F_0_CD40);
            return;
        }
    } else {
        LFS(1, F_0_CD40);
        return;
    }
}

/* 0x800E7D50: a leaf (its arguments' fields only) */
static void sys_e7d50(GM_CTX) {
    LFS(2, R(3) + 0);
    LFS(0, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_CD40);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        }
        LFS(0, R(3) + 0);
        LFS(2, R(4) + 0);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 0);
                FS(1, F(0) - F(1));
            } else {
                FS(0, F(0) - F(1));
                cr_fcmp(ctx, 0, F(0), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(3) + 0);
                    FS(1, F(0) - F(1));
                } else {
                    FMR(1, 2);
                    return;
                }
            }
        } else {
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 0);
                FS(1, F(0) + F(1));
                return;
            }
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 0);
                FS(1, F(0) + F(1));
                return;
            }
            FMR(1, 2);
            return;
        }
    } else {
        FMR(1, 0);
        return;
    }
}

/* 0x800E7DE0: calls fn_800E7CB0; uses DBG_C_M_BG_P */
static void sys_e7de0(GM_CTX) {
    I2_FN(0x800E7DE0u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    R(5) = R(3);
    R(4) = R(5) + 4;
    R(3) = (f + 8);
    R(5) = R(5) + 8;
    STFS(f + 8, 1);
    BL(0x800E7E04u, hle_fn_800E7CB0);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) + 272, 1);
}

/* 0x800E7E20: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7e20(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 68);
}

/* 0x800E7E30: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7e30(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 64);
}

/* 0x800E7E40: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7e40(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 56);
}

/* 0x800E7E50: calls fn_800E7EE0, fn_800E7D50, fn_800E7ED0 */
static void sys_e7e50(GM_CTX) {
    I2_FN(0x800E7E50u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 2);
    NV_R(31, R(3));
    STFS(f + 8, 1);
    BL(0x800E7E78u, hle_fn_800E7EE0);
    STFS(f + 12, 1);
    FMR(1, 31);
    R(3) = (f + 12);
    R(4) = (f + 8);
    BL(0x800E7E8Cu, hle_fn_800E7D50);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x800E7E98u, hle_fn_800E7ED0);
    LFS(0, f + 8);
    cr_fcmp(ctx, 0, F(31), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x800E7ED0: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7ed0(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 88, 1);
}

/* 0x800E7EE0: calls fn_800E8020; uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7ee0(GM_CTX) {
    I2_FN(0x800E7EE0u);
    R(0) = ctx->lr;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(31, R(4) + 56);
    BL(0x800E7F00u, hle_fn_800E8020);
    FS(1, F(31) - F(1));
}

/* 0x800E7F20: calls fn_800E7F80, fn_800E7EE0, fn_800E8010; uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7f20(GM_CTX) {
    I2_FN(0x800E7F20u);
    R(0) = ctx->lr;
    NV_R(31, R(3));
    BL(0x800E7F40u, hle_fn_800E7F80);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x800E7F4Cu, hle_fn_800E7EE0);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(1, F(1) - F(31));
    LFS(0, F_M1e06);
    R(3) = R(31);
    STFS(R(4) + 88, 0);
    BL(0x800E7F64u, hle_fn_800E8010);
}

/* 0x800E7F80: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e7f80(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 96);
}

/* 0x800E7F90: calls fn_800E8020, fn_800E7D50, fn_800E8010 */
static void sys_e7f90(GM_CTX) {
    I2_FN(0x800E7F90u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 2);
    NV_R(31, R(3));
    STFS(f + 8, 1);
    BL(0x800E7FB8u, hle_fn_800E8020);
    STFS(f + 12, 1);
    FMR(1, 31);
    R(3) = (f + 12);
    R(4) = (f + 8);
    BL(0x800E7FCCu, hle_fn_800E7D50);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x800E7FD8u, hle_fn_800E8010);
    LFS(0, f + 8);
    cr_fcmp(ctx, 0, F(31), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x800E8010: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e8010(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 120, 1);
}

/* 0x800E8020: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e8020(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 120);
}

/* 0x800E8030: calls fn_800E80D0, fn_800E7D50, fn_800E80C0 */
static void sys_e8030(GM_CTX) {
    I2_FN(0x800E8030u); gptr f = gm_frame_sp;
    R(0) = ctx->lr;
    FMR(31, 2);
    NV_R(31, R(3));
    STFS(f + 8, 1);
    BL(0x800E8058u, hle_fn_800E80D0);
    STFS(f + 12, 1);
    FMR(1, 31);
    R(3) = (f + 12);
    R(4) = (f + 8);
    BL(0x800E806Cu, hle_fn_800E7D50);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x800E8078u, hle_fn_800E80C0);
    LFS(0, f + 8);
    cr_fcmp(ctx, 0, F(31), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x800E80B0: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e80b0(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 60);
}

/* 0x800E80C0: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e80c0(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 92, 1);
}

/* 0x800E80D0: calls fn_800E8120; uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e80d0(GM_CTX) {
    I2_FN(0x800E80D0u);
    R(0) = ctx->lr;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(31, R(4) + 60);
    BL(0x800E80F0u, hle_fn_800E8120);
    FS(1, F(31) - F(1));
}

/* 0x800E8110: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e8110(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 124, 1);
}

/* 0x800E8120: uses DBGPARAMETER_C_MS_INSTANCE_P */
static void sys_e8120(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 124);
}

/* ==== 0x800E8130-0x800E8300: the frame counter (d_util_frame_counter.cpp) ==== */

/* 0x800E8130: a leaf (its arguments' fields only) */
static void sys_e8130(GM_CTX) {
    LFS(0, F_0_CD50);
    R(4) = 0;
    R(0) = 1;
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    gm_set_u32(R(3) + 20, R(4));
    gm_set_u8(R(3) + 16, R(0));
}

/* 0x800E8160: calls __dl__FPv */
static void sys_e8160(GM_CTX) {
    I2_FN(0x800E8160u);
    R(0) = ctx->lr;
    CMPS(R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2) || CMPS(R(4), 0) <= 0)) {
        BL(0x800E8188u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800E81A0: a leaf (its arguments' fields only) */
static void sys_e81a0(GM_CTX) {
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 0, 1);
}

/* 0x800E81B0: calls fn_800E81C0 */
static void sys_e81b0(GM_CTX) {
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 3);
    hle_fn_800E81C0(ctx, base);
}

/* 0x800E81C0: a leaf (its arguments' fields only) */
static void sys_e81c0(GM_CTX) {
    LFS(0, R(3) + 4);
    STFS(R(3) + 12, 1);
    gm_set_u32(R(3) + 20, R(4));
    STFS(R(3) + 0, 0);
}

/* 0x800E81E0: a leaf (its arguments' fields only) */
static void sys_e81e0(GM_CTX) {
    LFS(1, R(3) + 0);
    R(0) = 0;
    LFS(3, R(3) + 12);
    LFS(0, F_0_CD50);
    FS(1, F(1) + F(3));
    gm_set_u8(R(3) + 16, R(0));
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(R(3) + 0, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 8);
        cr_fcmp(ctx, 0, F(1), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 20);
            R(0) = 1;
            gm_set_u8(R(3) + 16, R(0));
            if (CMPS(R(4), 0) == 0) {
                STFS(R(3) + 0, 2);
            } else {
                if (CMPS(R(4), 1) == 0) {
                    FS(1, F(1) - F(2));
                    LFS(0, R(3) + 4);
                    FS(0, F(0) + F(1));
                    STFS(R(3) + 0, 0);
                } else {
                    if (CMPS(R(4), 2) == 0) {
                        FS(1, F(1) - F(2));
                        LFS(0, F_M1_CD54);
                        FS(0, F(3) * F(0));
                        FS(1, F(2) - F(1));
                        STFS(R(3) + 12, 0);
                        STFS(R(3) + 0, 1);
                    }
                }
            }
        }
    }
    LFS(3, R(3) + 12);
    LFS(0, F_0_CD50);
    cr_fcmp(ctx, 0, F(3), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    LFS(0, R(3) + 0);
    LFS(2, R(3) + 4);
    cr_fcmp(ctx, 0, F(0), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    R(4) = gm_u32(R(3) + 20);
    R(0) = 1;
    gm_set_u8(R(3) + 16, R(0));
    if (CMPS(R(4), 0) == 0) {
        STFS(R(3) + 0, 2);
        return;
    }
    if (CMPS(R(4), 1) == 0) {
        FS(1, F(0) - F(2));
        LFS(0, R(3) + 8);
        FS(0, F(0) + F(1));
        STFS(R(3) + 0, 0);
        return;
    }
    if (CMPS(R(4), 2) == 0) {
        FS(1, F(0) - F(2));
        LFS(0, F_M1_CD54);
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        STFS(R(3) + 12, 0);
        STFS(R(3) + 0, 1);
    } else {
        return;
    }
}

/* ---- the hle entry points (RT_GM_VERIFY compares the object's first bytes as far as the
   function stores: A(0), its extent) */
#define A(i) GM_ARG(i)
GM_HLE_INT (fn_800B04A0, A(0), 4) { sys_b04a0(GM_PASS); }
GM_HLE_INT (fn_800B04B0, A(0), 4) { sys_b04b0(GM_PASS); }
GM_HLE_INT (fn_800B04C0, A(0), 4) { sys_b04c0(GM_PASS); }
GM_HLE_INT (fn_800B07B0, A(0), 4) { sys_b07b0(GM_PASS); }
GM_HLE_INT (fn_800B0800, A(0), 4) { sys_b0800(GM_PASS); }
GM_HLE_INT (fn_800B0840, A(0), 1288) { sys_b0840(GM_PASS); }
GM_HLE_INT (fn_800B09A0, A(0), 4) { sys_b09a0(GM_PASS); }
GM_HLE_INT (fn_800B09E0, A(0), 4) { sys_b09e0(GM_PASS); }
GM_HLE_INT (startFadeIn__8dFader_cFUs, A(0), 4) { sys_b0a20(GM_PASS); }
GM_HLE_INT (startFadeOut__8dFader_cFUs, A(0), 4) { sys_b0a90(GM_PASS); }
GM_HLE_INT (calc__8dFader_cFv, A(0), 4) { sys_b0b00(GM_PASS); }
GM_HLE_INT (draw__8dFader_cFv, A(0), 4) { sys_b0b20(GM_PASS); }
GM_HLE_INT (createFader__8dFader_cFPQ23EGG4Heap, A(0), 4) { sys_b0b50(GM_PASS); }
GM_HLE_INT (setFader__8dFader_cFQ28dFader_c12fader_type_e, A(0), 453) { sys_b0db0(GM_PASS); }
GM_HLE_INT (fn_800B0EA0, A(0), 4) { sys_b0ea0(GM_PASS); }
GM_HLE_INT (fn_800B0EB0, A(0), 130) { sys_b0eb0(GM_PASS); }
GM_HLE_INT (RestoreObjectState, A(0), 4) { sys_b0fd0(GM_PASS); }
GM_HLE_INT (StoreObjectState, A(0), 10) { sys_b1100(GM_PASS); }
GM_HLE_INT (fn_800B11D0, A(0), 208) { sys_b11d0(GM_PASS); }
GM_HLE_INT (fn_800B1250, A(0), 4) { sys_b1250(GM_PASS); }
GM_HLE_INT (getResFontData__10dFontMng_cFPCc, A(0), 4) { sys_b12d0(GM_PASS); }
GM_HLE_INT (getFont__10dFontMng_cFi, A(0), 4) { sys_b1310(GM_PASS); }
GM_HLE_INT (create__10dFontMng_cFPQ23EGG4Heap, A(0), 196) { sys_b1330(GM_PASS); }
GM_HLE_INT (getResFontIndex__10dFontMng_cFPCc, A(0), 4) { sys_b1410(GM_PASS); }
GM_HLE_INT (fn_800B1490, A(0), 4) { sys_b1490(GM_PASS); }
GM_HLE_INT (fn_800B58C0, A(0), 4) { sys_b58c0(GM_PASS); }
GM_HLE_INT (createInstance__10dGameKey_cFPQ23EGG4Heap, A(0), 4) { sys_b58e0(GM_PASS); }
GM_HLE_INT (fn_800B5930, A(0), 4) { sys_b5930(GM_PASS); }
GM_HLE_INT (fn_800B59B0, A(0), 4) { sys_b59b0(GM_PASS); }
GM_HLE_INT (fn_800B5A60, A(0), 4) { sys_b5a60(GM_PASS); }
GM_HLE_INT (fn_800B5B00, A(0), 12) { sys_b5b00(GM_PASS); }
GM_HLE_INT (fn_800B5B50, A(0), 4) { sys_b5b50(GM_PASS); }
GM_HLE_INT (fn_800B5B90, A(0), 150) { sys_b5b90(GM_PASS); }
GM_HLE_INT (getAccVerticalAngleX__14dGameKeyCore_cFv, A(0), 4) { sys_b5c50(GM_PASS); }
GM_HLE_INT (fn_800B5C60, A(0), 145) { sys_b5c60(GM_PASS); }
GM_HLE_INT (fn_800B6080, A(0), 4) { sys_b6080(GM_PASS); }
GM_HLE_INT (fn_800B61A0, A(0), 146) { sys_b61a0(GM_PASS); }
GM_HLE_INT (fn_800B6250, A(0), 150) { sys_b6250(GM_PASS); }
GM_HLE_INT (fn_800B63A0, A(0), 12) { sys_b63a0(GM_PASS); }
GM_HLE_INT (fn_800B6450, A(0), 4) { sys_b6450(GM_PASS); }
GM_HLE_INT (create__8dGraph_cFPQ23EGG4HeapPQ23EGG4HeapPQ23EGG4Heap, A(0), 4) { sys_b6460(GM_PASS); }
GM_HLE_INT (painter__8dGraph_cFv, A(0), 4) { sys_b64e0(GM_PASS); }
GM_HLE_INT (fn_800B6520, A(0), 4) { sys_b6520(GM_PASS); }
GM_HLE_INT (fn_800B6530, A(0), 4) { sys_b6530(GM_PASS); }
GM_HLE_INT (fn_800B6680, A(0), 4) { sys_b6680(GM_PASS); }
GM_HLE_INT (fn_800B6690, A(0), 4) { sys_b6690(GM_PASS); }
GM_HLE_INT (fn_800B66F0, A(0), 544) { sys_b66f0(GM_PASS); }
GM_HLE_INT (fn_800B6790, A(0), 552) { sys_b6790(GM_PASS); }
GM_HLE_INT (fn_800B6830, A(0), 148) { sys_b6830(GM_PASS); }
GM_HLE_INT (fn_800B6930, A(0), 148) { sys_b6930(GM_PASS); }
GM_HLE_INT (fn_800B69F0, A(0), 4) { sys_b69f0(GM_PASS); }
GM_HLE_INT (fn_800B6A70, A(0), 4) { sys_b6a70(GM_PASS); }
GM_HLE_INT (fn_800B6A80, A(0), 160) { sys_b6a80(GM_PASS); }
GM_HLE_INT (fn_800B6B50, A(0), 160) { sys_b6b50(GM_PASS); }
GM_HLE_INT (fn_800B6BE0, A(0), 4) { sys_b6be0(GM_PASS); }
GM_HLE_INT (fn_800B6C20, A(0), 688) { sys_b6c20(GM_PASS); }
GM_HLE_INT (fn_800B6D50, A(0), 4) { sys_b6d50(GM_PASS); }
GM_HLE_INT (fn_800B6DF0, A(0), 4) { sys_b6df0(GM_PASS); }
GM_HLE_INT (fn_800B6E50, A(0), 4) { sys_b6e50(GM_PASS); }
GM_HLE_INT (fn_800B6EF0, A(0), 4) { sys_b6ef0(GM_PASS); }
GM_HLE_INT (fn_800B6F50, A(0), 576) { sys_b6f50(GM_PASS); }
GM_HLE_INT (fn_800B70D0, A(0), 4) { sys_b70d0(GM_PASS); }
GM_HLE_INT (fn_800B70F0, A(0), 200) { sys_b70f0(GM_PASS); }
GM_HLE_INT (fn_800B7290, A(0), 634) { sys_b7290(GM_PASS); }
GM_HLE_INT (fn_800B7510, A(0), 4) { sys_b7510(GM_PASS); }
GM_HLE_INT (fn_800B7530, A(0), 996) { sys_b7530(GM_PASS); }
GM_HLE_INT (fn_800B7680, A(0), 4) { sys_b7680(GM_PASS); }
GM_HLE_INT (fn_800B76E0, A(0), 4) { sys_b76e0(GM_PASS); }
GM_HLE_INT (fn_800B7760, A(0), 648) { sys_b7760(GM_PASS); }
GM_HLE_INT (fn_800B7910, A(0), 4) { sys_b7910(GM_PASS); }
GM_HLE_INT (fn_800B7970, A(0), 4) { sys_b7970(GM_PASS); }
GM_HLE_INT (fn_800B7A20, A(0), 176) { sys_b7a20(GM_PASS); }
GM_HLE_INT (fn_800B7A50, A(0), 176) { sys_b7a50(GM_PASS); }
GM_HLE_INT (fn_800B7A80, A(0), 4) { sys_b7a80(GM_PASS); }
GM_HLE_INT (fn_800B7AB0, A(0), 4) { sys_b7ab0(GM_PASS); }
GM_HLE_INT (fn_800B7AC0, A(0), 4) { sys_b7ac0(GM_PASS); }
GM_HLE_INT (fn_800B7B10, A(0), 4) { sys_b7b10(GM_PASS); }
GM_HLE_INT (fn_800B7B60, A(0), 4) { sys_b7b60(GM_PASS); }
GM_HLE_INT (fn_800B7B70, A(0), 4) { sys_b7b70(GM_PASS); }
GM_HLE_INT (fn_800B7B80, A(0), 4) { sys_b7b80(GM_PASS); }
GM_HLE_INT (fn_800B7BC0, A(0), 4) { sys_b7bc0(GM_PASS); }
GM_HLE_INT (fn_800B7BD0, A(0), 4) { sys_b7bd0(GM_PASS); }
GM_HLE_INT (fn_800B7BE0, A(0), 4) { sys_b7be0(GM_PASS); }
GM_HLE_INT (fn_800B7BF0, A(0), 4) { sys_b7bf0(GM_PASS); }
GM_HLE_INT (fn_800B7C00, A(0), 4) { sys_b7c00(GM_PASS); }
GM_HLE_INT (fn_800B7C10, A(0), 4) { sys_b7c10(GM_PASS); }
GM_HLE_INT (fn_800B7C50, A(0), 4) { sys_b7c50(GM_PASS); }
GM_HLE_INT (fn_800B7D10, A(0), 4) { sys_b7d10(GM_PASS); }
GM_HLE_INT (fn_800B7DB0, A(0), 4) { sys_b7db0(GM_PASS); }
GM_HLE_INT (fn_800B7EA0, A(0), 4) { sys_b7ea0(GM_PASS); }
GM_HLE_INT (fn_800B7EB0, A(0), 4) { sys_b7eb0(GM_PASS); }
GM_HLE_INT (fn_800B7EC0, A(0), 4) { sys_b7ec0(GM_PASS); }
GM_HLE_INT (fn_800B7ED0, A(0), 4) { sys_b7ed0(GM_PASS); }
GM_HLE_INT (fn_800B7EE0, A(0), 4) { sys_b7ee0(GM_PASS); }
GM_HLE_INT (fn_800B7EF0, A(0), 4) { sys_b7ef0(GM_PASS); }
GM_HLE_INT (fn_800B7F00, A(0), 4) { sys_b7f00(GM_PASS); }
GM_HLE_INT (fn_800B8000, A(0), 4) { sys_b8000(GM_PASS); }
GM_HLE_INT (fn_800B80C0, A(0), 6) { sys_b80c0(GM_PASS); }
GM_HLE_INT (fn_800B80E0, A(0), 8) { sys_b80e0(GM_PASS); }
GM_HLE_INT (fn_800B8110, A(0), 4) { sys_b8110(GM_PASS); }
GM_HLE_INT (fn_800B81B0, A(0), 4) { sys_b81b0(GM_PASS); }
GM_HLE_INT (fn_800B81C0, A(0), 2092) { sys_b81c0(GM_PASS); }
GM_HLE_INT (fn_800B8250, A(0), 4) { sys_b8250(GM_PASS); }
GM_HLE_INT (fn_800B82D0, A(0), 4) { sys_b82d0(GM_PASS); }
GM_HLE_INT (fn_800B8340, A(0), 196) { sys_b8340(GM_PASS); }
GM_HLE_INT (fn_800C91F0, A(0), 4) { sys_c91f0(GM_PASS); }
GM_HLE_INT (fn_800C9A10, A(0), 4) { sys_c9a10(GM_PASS); }
GM_HLE_INT (fn_800C9F10, A(0), 4) { sys_c9f10(GM_PASS); }
GM_HLE_INT (fn_800C9F40, A(0), 4) { sys_c9f40(GM_PASS); }
GM_HLE_INT (fn_800C9F60, A(0), 4) { sys_c9f60(GM_PASS); }
GM_HLE_INT (main, A(0), 8) { sys_c9f90(GM_PASS); }
GM_HLE_INT (fn_800CD1A0, A(0), 4) { sys_cd1a0(GM_PASS); }
GM_HLE_INT (fn_800CD220, A(0), 4) { sys_cd220(GM_PASS); }
GM_HLE_INT (fn_800CD230, A(0), 4) { sys_cd230(GM_PASS); }
GM_HLE_INT (fn_800CD240, A(0), 4) { sys_cd240(GM_PASS); }
GM_HLE_INT (fn_800CD250, A(0), 4) { sys_cd250(GM_PASS); }
GM_HLE_INT (isCaveMask__8dMaskMngFv, A(0), 4) { sys_cd2c0(GM_PASS); }
GM_HLE_INT (fn_800CD330, A(0), 4) { sys_cd330(GM_PASS); }
GM_HLE_INT (fn_800CD350, A(0), 4) { sys_cd350(GM_PASS); }
GM_HLE_INT (fn_800CD360, A(0), 4) { sys_cd360(GM_PASS); }
GM_HLE_INT (fn_800CD370, A(0), 4) { sys_cd370(GM_PASS); }
GM_HLE_INT (fn_800CD380, A(0), 4) { sys_cd380(GM_PASS); }
GM_HLE_INT (fn_800CD390, A(0), 4) { sys_cd390(GM_PASS); }
GM_HLE_INT (fn_800CD3E0, A(0), 4) { sys_cd3e0(GM_PASS); }
GM_HLE_INT (fn_800CD470, A(0), 36) { sys_cd470(GM_PASS); }
GM_HLE_INT (fn_800CD520, A(0), 4) { sys_cd520(GM_PASS); }
GM_HLE_INT (fn_800CD580, A(0), 44) { sys_cd580(GM_PASS); }
GM_HLE_INT (fn_800CD600, A(0), 4) { sys_cd600(GM_PASS); }
GM_HLE_INT (fn_800CD610, A(0), 24) { sys_cd610(GM_PASS); }
GM_HLE_INT (fn_800CD6C0, A(0), 40) { sys_cd6c0(GM_PASS); }
GM_HLE_INT (fn_800CD710, A(0), 316) { sys_cd710(GM_PASS); }
GM_HLE_INT (fn_800CD770, A(0), 4) { sys_cd770(GM_PASS); }
GM_HLE_INT (fn_800CD7D0, A(0), 4) { sys_cd7d0(GM_PASS); }
GM_HLE_INT (fn_800CD800, A(0), 4) { sys_cd800(GM_PASS); }
GM_HLE_INT (fn_800CD810, A(0), 4) { sys_cd810(GM_PASS); }
GM_HLE_INT (fn_800CD840, A(0), 4) { sys_cd840(GM_PASS); }
GM_HLE_INT (fn_800CD850, A(0), 312) { sys_cd850(GM_PASS); }
GM_HLE_INT (fn_800CD8E0, A(0), 4) { sys_cd8e0(GM_PASS); }
GM_HLE_INT (fn_800CD8F0, A(0), 312) { sys_cd8f0(GM_PASS); }
GM_HLE_INT (fn_800CD9B0, A(0), 4) { sys_cd9b0(GM_PASS); }
GM_HLE_INT (fn_800CD9C0, A(0), 4) { sys_cd9c0(GM_PASS); }
GM_HLE_INT (fn_800CD9D0, A(0), 4) { sys_cd9d0(GM_PASS); }
GM_HLE_INT (fn_800CD9E0, A(0), 40) { sys_cd9e0(GM_PASS); }
GM_HLE_INT (fn_800CDA50, A(0), 4) { sys_cda50(GM_PASS); }
GM_HLE_INT (fn_800CDAB0, A(0), 4) { sys_cdab0(GM_PASS); }
GM_HLE_INT (fn_800CDE70, A(0), 4) { sys_cde70(GM_PASS); }
GM_HLE_INT (fn_800CDEC0, A(0), 4) { sys_cdec0(GM_PASS); }
GM_HLE_INT (fn_800CE260_entry, A(0), 4) { sys_ce2c0(GM_PASS); }
GM_HLE_INT (fn_800CE740, A(0), 4) { sys_ce740(GM_PASS); }
GM_HLE_INT (fn_800CE800, A(0), 4) { sys_ce800(GM_PASS); }
GM_HLE_INT (fn_800CE820, A(0), 4) { sys_ce820(GM_PASS); }
GM_HLE_INT (fn_800CE860, A(0), 95) { sys_ce860(GM_PASS); }
GM_HLE_INT (OneofManySoundPlayers, A(0), 4) { sys_ce8c0(GM_PASS); }
GM_HLE_INT (fn_800CE940, A(0), 12) { sys_ce940(GM_PASS); }
GM_HLE_INT (fn_800CE950, A(0), 28) { sys_ce950(GM_PASS); }
GM_HLE_INT (fn_800CE9D0, A(0), 44) { sys_ce9d0(GM_PASS); }
GM_HLE_INT (fn_800CEA20, A(0), 60) { sys_cea20(GM_PASS); }
GM_HLE_INT (fn_800CEA70, A(0), 76) { sys_cea70(GM_PASS); }
GM_HLE_INT (fn_800CEB80, A(0), 95) { sys_ceb80(GM_PASS); }
GM_HLE_INT (beginPad_BR__4dPadFv, A(0), 36) { sys_d0610(GM_PASS); }
GM_HLE_INT (endPad_BR__4dPadFv, A(0), 4) { sys_d08a0(GM_PASS); }
GM_HLE_INT (fn_800D08B0, A(0), 4) { sys_d08b0(GM_PASS); }
GM_HLE_INT (fn_800D9760, A(0), 28) { sys_d9760(GM_PASS); }
GM_HLE_INT (__ct__5dRc_cFv, A(0), 28) { sys_d9860(GM_PASS); }
GM_HLE_INT (__dt__5dRc_cFv, A(0), 4) { sys_d9880(GM_PASS); }
GM_HLE_INT (set__5dRc_cFP8dActor_cUc, A(0), 53) { sys_d98c0(GM_PASS); }
GM_HLE_INT (setRide__5dRc_cFP11dRide_ctr_c, A(0), 24) { sys_d98f0(GM_PASS); }
GM_HLE_INT (getRide__5dRc_cCFv, A(0), 4) { sys_d9900(GM_PASS); }
GM_HLE_INT (isRideFlag__5dRc_cFUs, A(0), 4) { sys_d9920(GM_PASS); }
GM_HLE_INT (check__5dRc_cFUlUlUl, A(0), 24) { sys_d9940(GM_PASS); }
GM_HLE_INT (check2__5dRc_cFUlUlUl, A(0), 24) { sys_d9a30(GM_PASS); }
GM_HLE_INT (clrLink__5dRc_cFv, A(0), 24) { sys_d9ac0(GM_PASS); }
GM_HLE_INT (chkLink__5dRc_cFv, A(0), 20) { sys_d9ad0(GM_PASS); }
GM_HLE_INT (fn_800D9B30, A(0), 12) { sys_d9b30(GM_PASS); }
GM_HLE_INT (fn_800D9B60, A(0), 48) { sys_d9b60(GM_PASS); }
GM_HLE_INT (fn_800D9B80, A(0), 51) { sys_d9b80(GM_PASS); }
GM_HLE_INT (fn_800D9D00, A(0), 4) { sys_d9d00(GM_PASS); }
GM_HLE_INT (fn_800D9D40, A(0), 4) { sys_d9d40(GM_PASS); }
GM_HLE_INT (fn_800D9D70, A(0), 48) { sys_d9d70(GM_PASS); }
GM_HLE_INT (fn_800DA130, A(0), 48) { sys_da130(GM_PASS); }
GM_HLE_INT (fn_800DA650, A(0), 4) { sys_da650(GM_PASS); }
GM_HLE_INT (fn_800DA6B0, A(0), 48) { sys_da6b0(GM_PASS); }
GM_HLE_INT (fn_800DAA10, A(0), 8) { sys_daa10(GM_PASS); }
GM_HLE_INT (fn_800DAB40, A(0), 8) { sys_dab40(GM_PASS); }
GM_HLE_INT (fn_800DAC40, A(0), 8) { sys_dac40(GM_PASS); }
GM_HLE_INT (fn_800DADB0, A(0), 64) { sys_dadb0(GM_PASS); }
GM_HLE_INT (__dt__13BasicColliderFv, A(0), 4) { sys_dae00(GM_PASS); }
GM_HLE_INT (fn_800DAE60, A(0), 78) { sys_dae60(GM_PASS); }
GM_HLE_INT (addToList__13BasicColliderFv, A(0), 72) { sys_dae80(GM_PASS); }
GM_HLE_INT (fn_800DAED0, A(0), 16) { sys_daed0(GM_PASS); }
GM_HLE_INT (fn_800DAF30, A(0), 4) { sys_daf30(GM_PASS); }
GM_HLE_INT (fn_800DAF40, A(0), 796) { sys_daf40(GM_PASS); }
GM_HLE_INT (fn_800DB120, A(0), 4) { sys_db120(GM_PASS); }
GM_HLE_INT (__ct__18StandOnTopColliderFv, A(0), 70) { sys_db130(GM_PASS); }
GM_HLE_INT (init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d, A(0), 100) { sys_db180(GM_PASS); }
GM_HLE_INT (fn_800DB210, A(0), 100) { sys_db210(GM_PASS); }
GM_HLE_INT (fn_800DB2B0, A(0), 100) { sys_db2b0(GM_PASS); }
GM_HLE_INT (fn_800DB2D0, A(0), 100) { sys_db2d0(GM_PASS); }
GM_HLE_INT (fn_800DB2F0, A(0), 74) { sys_db2f0(GM_PASS); }
GM_HLE_INT (__ct__21RideableActorColliderFv, A(0), 70) { sys_db450(GM_PASS); }
GM_HLE_INT (init__21RideableActorColliderFP13dStageActor_cP7Point2dP7Point2d, A(0), 60) { sys_db4a0(GM_PASS); }
GM_HLE_INT (init__21RideableActorColliderFP13dStageActor_cffff, A(0), 60) { sys_db530(GM_PASS); }
GM_HLE_INT (setPosition__21RideableActorColliderFP7Point2dP7Point2d, A(0), 96) { sys_db590(GM_PASS); }
GM_HLE_INT (setPosition__21RideableActorColliderFffff, A(0), 96) { sys_db5f0(GM_PASS); }
GM_HLE_INT (fn_800DB620, A(0), 74) { sys_db620(GM_PASS); }
GM_HLE_INT (fn_800DB6F0, A(0), 70) { sys_db6f0(GM_PASS); }
GM_HLE_INT (fn_800DB740, A(0), 119) { sys_db740(GM_PASS); }
GM_HLE_INT (fn_800DB7D0, A(0), 116) { sys_db7d0(GM_PASS); }
GM_HLE_INT (fn_800DB800, A(0), 96) { sys_db800(GM_PASS); }
GM_HLE_INT (fn_800DB9D0, A(0), 796) { sys_db9d0(GM_PASS); }
GM_HLE_INT (fn_800DBBF0, A(0), 4) { sys_dbbf0(GM_PASS); }
GM_HLE_INT (fn_800DBC00, A(0), 4) { sys_dbc00(GM_PASS); }
GM_HLE_INT (fn_800DBC60, A(0), 4) { sys_dbc60(GM_PASS); }
GM_HLE_INT (fn_800DBCC0, A(0), 4) { sys_dbcc0(GM_PASS); }
GM_HLE_INT (fn_800DBD10, A(0), 4) { sys_dbd10(GM_PASS); }
GM_HLE_INT (fn_800DBD60, A(0), 6) { sys_dbd60(GM_PASS); }
GM_HLE_INT (fn_800DBD80, A(0), 6) { sys_dbd80(GM_PASS); }
GM_HLE_INT (fn_800DBE30, A(0), 4) { sys_dbe30(GM_PASS); }
GM_HLE_INT (fn_800DBE80, A(0), 4) { sys_dbe80(GM_PASS); }
GM_HLE_INT (fn_800DBEE0, A(0), 88) { sys_dbee0(GM_PASS); }
GM_HLE_INT (fn_800DBF10, A(0), 4) { sys_dbf10(GM_PASS); }
GM_HLE_INT (fn_800DBF50, A(0), 4) { sys_dbf50(GM_PASS); }
GM_HLE_INT (fn_800DBFE0, A(0), 4) { sys_dbfe0(GM_PASS); }
GM_HLE_INT (fn_800DC090, A(0), 4) { sys_dc090(GM_PASS); }
GM_HLE_INT (fn_800DC120, A(0), 4) { sys_dc120(GM_PASS); }
GM_HLE_INT (fn_800DC190, A(0), 4) { sys_dc190(GM_PASS); }
GM_HLE_INT (fn_800DC1F0, A(0), 4) { sys_dc1f0(GM_PASS); }
GM_HLE_INT (fn_800DC230, A(0), 4) { sys_dc230(GM_PASS); }
GM_HLE_INT (fn_800DC270, A(0), 4) { sys_dc270(GM_PASS); }
GM_HLE_INT (fn_800DC2E0, A(0), 4) { sys_dc2e0(GM_PASS); }
GM_HLE_INT (fn_800DC350, A(0), 4) { sys_dc350(GM_PASS); }
GM_HLE_INT (fn_800DC3B0, A(0), 4) { sys_dc3b0(GM_PASS); }
GM_HLE_INT (fn_800DC3F0, A(0), 4) { sys_dc3f0(GM_PASS); }
GM_HLE_INT (create__13dRemoconMng_cFPQ23EGG4Heap, A(0), 4) { sys_dc430(GM_PASS); }
GM_HLE_INT (execute__13dRemoconMng_cFv, A(0), 4) { sys_dc480(GM_PASS); }
GM_HLE_INT (fn_800DC560, A(0), 4) { sys_dc560(GM_PASS); }
GM_HLE_INT (fn_800DC570, A(0), 116) { sys_dc570(GM_PASS); }
GM_HLE_INT (fn_800DC6C0, A(0), 92) { sys_dc6c0(GM_PASS); }
GM_HLE_INT (fn_800DC6E0, A(0), 4) { sys_dc6e0(GM_PASS); }
GM_HLE_INT (fn_800DC6F0, A(0), 92) { sys_dc6f0(GM_PASS); }
GM_HLE_INT (fn_800DC800, A(0), 4) { sys_dc800(GM_PASS); }
GM_HLE_INT (fn_800DC810, A(0), 4) { sys_dc810(GM_PASS); }
GM_HLE_INT (fn_800DC820, A(0), 84) { sys_dc820(GM_PASS); }
GM_HLE_INT (fn_800DC8A0, A(0), 4) { sys_dc8a0(GM_PASS); }
GM_HLE_INT (fn_800DC8E0, A(0), 84) { sys_dc8e0(GM_PASS); }
GM_HLE_INT (fn_800DC970, A(0), 4) { sys_dc970(GM_PASS); }
GM_HLE_INT (fn_800DC980, A(0), 4) { sys_dc980(GM_PASS); }
GM_HLE_INT (fn_800DC990, A(0), 89) { sys_dc990(GM_PASS); }
GM_HLE_INT (fn_800DC9A0, A(0), 89) { sys_dc9a0(GM_PASS); }
GM_HLE_INT (fn_800DCA00, A(0), 12) { sys_dca00(GM_PASS); }
GM_HLE_INT (fn_800DCA10, A(0), 4) { sys_dca10(GM_PASS); }
GM_HLE_INT (fn_800DCA20, A(0), 4) { sys_dca20(GM_PASS); }
GM_HLE_INT (fn_800DCB40, A(0), 4) { sys_dcb40(GM_PASS); }
GM_HLE_INT (fn_800DCB50, A(0), 12) { sys_dcb50(GM_PASS); }
GM_HLE_INT (fn_800DCB60, A(0), 4) { sys_dcb60(GM_PASS); }
GM_HLE_INT (fn_800DCB70, A(0), 4) { sys_dcb70(GM_PASS); }
GM_HLE_INT (fn_800DCC80, A(0), 12) { sys_dcc80(GM_PASS); }
GM_HLE_INT (fn_800DCC90, A(0), 4) { sys_dcc90(GM_PASS); }
GM_HLE_INT (fn_800DCCA0, A(0), 4) { sys_dcca0(GM_PASS); }
GM_HLE_INT (fn_800DCDB0, A(0), 12) { sys_dcdb0(GM_PASS); }
GM_HLE_INT (fn_800DCDC0, A(0), 4) { sys_dcdc0(GM_PASS); }
GM_HLE_INT (fn_800DCDD0, A(0), 4) { sys_dcdd0(GM_PASS); }
GM_HLE_INT (fn_800DCED0, A(0), 4) { sys_dced0(GM_PASS); }
GM_HLE_INT (fn_800DCEE0, A(0), 4) { sys_dcee0(GM_PASS); }
GM_HLE_INT (fn_800DCF00, A(0), 4) { sys_dcf00(GM_PASS); }
GM_HLE_INT (fn_800DCF10, A(0), 4) { sys_dcf10(GM_PASS); }
GM_HLE_INT (fn_800DCF20, A(0), 4) { sys_dcf20(GM_PASS); }
GM_HLE_INT (fn_800DCF30, A(0), 4) { sys_dcf30(GM_PASS); }
GM_HLE_INT (fn_800DCF40, A(0), 4) { sys_dcf40(GM_PASS); }
GM_HLE_INT (fn_800DCF50, A(0), 4) { sys_dcf50(GM_PASS); }
GM_HLE_INT (fn_800DCF60, A(0), 4) { sys_dcf60(GM_PASS); }
GM_HLE_INT (fn_800DCF70, A(0), 4) { sys_dcf70(GM_PASS); }
GM_HLE_INT (fn_800DCF80, A(0), 4) { sys_dcf80(GM_PASS); }
GM_HLE_INT (fn_800DCF90, A(0), 16) { sys_dcf90(GM_PASS); }
GM_HLE_INT (fn_800DCFF0, A(0), 4) { sys_dcff0(GM_PASS); }
GM_HLE_INT (fn_800DD000, A(0), 16) { sys_dd000(GM_PASS); }
GM_HLE_INT (fn_800DD060, A(0), 4) { sys_dd060(GM_PASS); }
GM_HLE_INT (fn_800DD070, A(0), 4) { sys_dd070(GM_PASS); }
GM_HLE_INT (fn_800DD090, A(0), 4) { sys_dd090(GM_PASS); }
GM_HLE_INT (fn_800DD0B0, A(0), 4) { sys_dd0b0(GM_PASS); }
GM_HLE_INT (fn_800DD0D0, A(0), 4) { sys_dd0d0(GM_PASS); }
GM_HLE_INT (fn_800DD0F0, A(0), 4) { sys_dd0f0(GM_PASS); }
GM_HLE_INT (fn_800DD110, A(0), 4) { sys_dd110(GM_PASS); }
GM_HLE_INT (fn_800DD130, A(0), 4) { sys_dd130(GM_PASS); }
GM_HLE_INT (fn_800DD140, A(0), 4) { sys_dd140(GM_PASS); }
GM_HLE_INT (fn_800DD150, A(0), 4) { sys_dd150(GM_PASS); }
GM_HLE_INT (fn_800DD160, A(0), 4) { sys_dd160(GM_PASS); }
GM_HLE_INT (fn_800DD170, A(0), 4) { sys_dd170(GM_PASS); }
GM_HLE_INT (fn_800DD180, A(0), 4) { sys_dd180(GM_PASS); }
GM_HLE_INT (fn_800DD2B0, A(0), 340) { sys_dd2b0(GM_PASS); }
GM_HLE_INT (fn_800DE970, A(0), 4) { sys_de970(GM_PASS); }
GM_HLE_INT (fn_800DEF70, A(0), 8) { sys_def70(GM_PASS); }
GM_HLE_INT (fn_800DF3A0, A(0), 4) { sys_df3a0(GM_PASS); }
GM_HLE_INT (fn_800DF6E0, A(0), 4) { sys_df6e0(GM_PASS); }
GM_HLE_INT (fn_800DF860, A(0), 18) { sys_df860(GM_PASS); }
GM_HLE_INT (fn_800DF890, A(0), 20) { sys_df890(GM_PASS); }
GM_HLE_INT (fn_800DF990, A(0), 4) { sys_df990(GM_PASS); }
GM_HLE_INT (fn_800DFA40, A(0), 4) { sys_dfa40(GM_PASS); }
GM_HLE_INT (bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption, A(0), 4) { sys_dfb00(GM_PASS); }
GM_HLE_INT (fn_800DFB70, A(0), 4) { sys_dfb70(GM_PASS); }
GM_HLE_INT (releaseAnim__8dsChrLibFPQ23m3d8anmChr_c, A(0), 4) { sys_dfbe0(GM_PASS); }
GM_HLE_INT (fn_800DFC70, A(0), 4) { sys_dfc70(GM_PASS); }
GM_HLE_INT (fn_800DFCE0, A(0), 4) { sys_dfce0(GM_PASS); }
GM_HLE_INT (fn_800DFD20, A(0), 4) { sys_dfd20(GM_PASS); }
GM_HLE_INT (fn_800DFDD0, A(0), 4) { sys_dfdd0(GM_PASS); }
GM_HLE_INT (fn_800DFE60, A(0), 4) { sys_dfe60(GM_PASS); }
GM_HLE_INT (fn_800DFF30, A(0), 4) { sys_dff30(GM_PASS); }
GM_HLE_INT (fn_800E0070, A(0), 24) { sys_e0070(GM_PASS); }
GM_HLE_INT (fn_800E4730, A(0), 4) { sys_e4730(GM_PASS); }
GM_HLE_INT (fn_800E4790, A(0), 4) { sys_e4790(GM_PASS); }
GM_HLE_INT (fn_800E48D0, A(0), 32) { sys_e48d0(GM_PASS); }
GM_HLE_INT (fn_800E4B50, A(0), 4) { sys_e4b50(GM_PASS); }
GM_HLE_INT (fn_800E4B60, A(0), 80) { sys_e4b60(GM_PASS); }
GM_HLE_INT (fn_800E4FB0, A(0), 4) { sys_e4fb0(GM_PASS); }
GM_HLE_INT (fn_800E5060, A(0), 4) { sys_e5060(GM_PASS); }
GM_HLE_INT (fn_800E50D0, A(0), 4) { sys_e50d0(GM_PASS); }
GM_HLE_INT (fn_800E5110, A(0), 4) { sys_e5110(GM_PASS); }
GM_HLE_INT (fn_800E51A0, A(0), 4) { sys_e51a0(GM_PASS); }
GM_HLE_INT (fn_800E5200, A(0), 4) { sys_e5200(GM_PASS); }
GM_HLE_INT (fn_800E52D0, A(0), 4) { sys_e52d0(GM_PASS); }
GM_HLE_INT (fn_800E5330, A(0), 64) { sys_e5330(GM_PASS); }
GM_HLE_INT (fn_800E5370, A(0), 4) { sys_e5370(GM_PASS); }
GM_HLE_INT (fn_800E5380, A(0), 4) { sys_e5380(GM_PASS); }
GM_HLE_INT (fn_800E5390, A(0), 4) { sys_e5390(GM_PASS); }
GM_HLE_INT (fn_800E53A0, A(0), 4) { sys_e53a0(GM_PASS); }
GM_HLE_INT (fn_800E53B0, A(0), 4) { sys_e53b0(GM_PASS); }
GM_HLE_INT (fn_800E53C0, A(0), 4) { sys_e53c0(GM_PASS); }
GM_HLE_INT (fn_800E53E0, A(0), 4) { sys_e53e0(GM_PASS); }
GM_HLE_INT (fn_800E53F0, A(0), 4) { sys_e53f0(GM_PASS); }
GM_HLE_INT (__ct__14TagProcessor_cFv, A(0), 76) { sys_e5400(GM_PASS); }
GM_HLE_INT (__dt__14TagProcessor_cFv, A(0), 4) { sys_e5480(GM_PASS); }
GM_HLE_INT (fn_800E54E0, A(0), 4) { sys_e54e0(GM_PASS); }
GM_HLE_INT (fn_800E55F0, A(0), 4) { sys_e55f0(GM_PASS); }
GM_HLE_INT (fn_800E5790, A(0), 4) { sys_e5790(GM_PASS); }
GM_HLE_INT (fn_800E5820, A(0), 52) { sys_e5820(GM_PASS); }
GM_HLE_INT (fn_800E5A70, A(0), 48) { sys_e5a70(GM_PASS); }
GM_HLE_INT (fn_800E5AD0, A(0), 96) { sys_e5ad0(GM_PASS); }
GM_HLE_INT (fn_800E5DD0, A(0), 52) { sys_e5dd0(GM_PASS); }
GM_HLE_INT (fn_800E6030, A(0), 4) { sys_e6030(GM_PASS); }
GM_HLE_INT (fn_800E6090, A(0), 52) { sys_e6090(GM_PASS); }
GM_HLE_INT (fn_800E6290, A(0), 8) { sys_e6290(GM_PASS); }
GM_HLE_INT (fn_800E6310, A(0), 4) { sys_e6310(GM_PASS); }
GM_HLE_INT (fn_800E63A0, A(0), 52) { sys_e63a0(GM_PASS); }
GM_HLE_INT (fn_800E65E0, A(0), 48) { sys_e65e0(GM_PASS); }
GM_HLE_INT (fn_800E6680, A(0), 84) { sys_e6680(GM_PASS); }
GM_HLE_INT (fn_800E68B0, A(0), 4) { sys_e68b0(GM_PASS); }
GM_HLE_INT (fn_800E6930, A(0), 4) { sys_e6930(GM_PASS); }
GM_HLE_INT (fn_800E6970, A(0), 38) { sys_e6970(GM_PASS); }
GM_HLE_INT (fn_800E69C0, A(0), 10) { sys_e69c0(GM_PASS); }
GM_HLE_INT (fn_800E6A90, A(0), 4) { sys_e6a90(GM_PASS); }
GM_HLE_INT (fn_800E6B50, A(0), 4) { sys_e6b50(GM_PASS); }
GM_HLE_INT (fn_800E6BB0, A(0), 4) { sys_e6bb0(GM_PASS); }
GM_HLE_INT (fn_800E6BE0, A(0), 4) { sys_e6be0(GM_PASS); }
GM_HLE_INT (fn_800E6C30, A(0), 4) { sys_e6c30(GM_PASS); }
GM_HLE_INT (fn_800E6C40, A(0), 4) { sys_e6c40(GM_PASS); }
GM_HLE_INT (fn_800E6CE0, A(0), 4) { sys_e6ce0(GM_PASS); }
GM_HLE_INT (fn_800E6D40, A(0), 4) { sys_e6d40(GM_PASS); }
GM_HLE_INT (fn_800E6DB0, A(0), 10) { sys_e6db0(GM_PASS); }
GM_HLE_INT (fn_800E6E00, A(0), 10) { sys_e6e00(GM_PASS); }
GM_HLE_INT (fn_800E6E80, A(0), 4) { sys_e6e80(GM_PASS); }
GM_HLE_INT (fn_800E6EF0, A(0), 76) { sys_e6ef0(GM_PASS); }
GM_HLE_INT (fn_800E7040, A(0), 4) { sys_e7040(GM_PASS); }
GM_HLE_INT (fn_800E7060, A(0), 4) { sys_e7060(GM_PASS); }
GM_HLE_INT (fn_800E70B0, A(0), 16) { sys_e70b0(GM_PASS); }
GM_HLE_INT (fn_800E7130, A(0), 4) { sys_e7130(GM_PASS); }
GM_HLE_INT (fn_800E7190, A(0), 4) { sys_e7190(GM_PASS); }
GM_HLE_INT (fn_800E71A0, A(0), 4) { sys_e71a0(GM_PASS); }
GM_HLE_INT (preProcess__14TagProcessor_cFPCwPwUlPilP16__va_list_structP8MsgRes_c, A(0), 4) { sys_e71c0(GM_PASS); }
GM_HLE_INT (fn_800E74C0, A(0), 4) { sys_e74c0(GM_PASS); }
GM_HLE_INT (fn_800E74D0, A(0), 4) { sys_e74d0(GM_PASS); }
GM_HLE_INT (fn_800E7530, A(0), 34) { sys_e7530(GM_PASS); }
GM_HLE_INT (fn_800E7590, A(0), 4) { sys_e7590(GM_PASS); }
GM_HLE_INT (fn_800E75F0, A(0), 34) { sys_e75f0(GM_PASS); }
GM_HLE_INT (fn_800E76A0, A(0), 32) { sys_e76a0(GM_PASS); }
GM_HLE_INT (fn_800E77A0, A(0), 8) { sys_e77a0(GM_PASS); }
GM_HLE_INT (fn_800E77C0, A(0), 4) { sys_e77c0(GM_PASS); }
GM_HLE_INT (fn_800E7810, A(0), 8) { sys_e7810(GM_PASS); }
GM_HLE_INT (fn_800E7880, A(0), 4) { sys_e7880(GM_PASS); }
GM_HLE_INT (fn_800E78E0, A(0), 4) { sys_e78e0(GM_PASS); }
GM_HLE_INT (fn_800E7970, A(0), 4) { sys_e7970(GM_PASS); }
GM_HLE_INT (fn_800E79F0, A(0), 4) { sys_e79f0(GM_PASS); }
GM_HLE_INT (fn_800E7A80, A(0), 4) { sys_e7a80(GM_PASS); }
GM_HLE_INT (fn_800E7B10, A(0), 4) { sys_e7b10(GM_PASS); }
GM_HLE_INT (fn_800E7BA0, A(0), 280) { sys_e7ba0(GM_PASS); }
GM_HLE_INT (fn_800E7C70, A(0), 4) { sys_e7c70(GM_PASS); }
GM_HLE_INT (fn_800E7CB0, A(0), 4) { sys_e7cb0(GM_PASS); }
GM_HLE_INT (fn_800E7D50, A(0), 4) { sys_e7d50(GM_PASS); }
GM_HLE_INT (fn_800E7DE0, A(0), 280) { sys_e7de0(GM_PASS); }
GM_HLE_INT (fn_800E7E20, A(0), 4) { sys_e7e20(GM_PASS); }
GM_HLE_INT (fn_800E7E30, A(0), 4) { sys_e7e30(GM_PASS); }
GM_HLE_INT (fn_800E7E40, A(0), 4) { sys_e7e40(GM_PASS); }
GM_HLE_INT (fn_800E7E50, A(0), 4) { sys_e7e50(GM_PASS); }
GM_HLE_INT (fn_800E7ED0, A(0), 96) { sys_e7ed0(GM_PASS); }
GM_HLE_INT (fn_800E7EE0, A(0), 4) { sys_e7ee0(GM_PASS); }
GM_HLE_INT (fn_800E7F20, A(0), 96) { sys_e7f20(GM_PASS); }
GM_HLE_INT (fn_800E7F80, A(0), 4) { sys_e7f80(GM_PASS); }
GM_HLE_INT (fn_800E7F90, A(0), 4) { sys_e7f90(GM_PASS); }
GM_HLE_INT (fn_800E8010, A(0), 128) { sys_e8010(GM_PASS); }
GM_HLE_INT (fn_800E8020, A(0), 4) { sys_e8020(GM_PASS); }
GM_HLE_INT (fn_800E8030, A(0), 4) { sys_e8030(GM_PASS); }
GM_HLE_INT (fn_800E80B0, A(0), 4) { sys_e80b0(GM_PASS); }
GM_HLE_INT (fn_800E80C0, A(0), 100) { sys_e80c0(GM_PASS); }
GM_HLE_INT (fn_800E80D0, A(0), 4) { sys_e80d0(GM_PASS); }
GM_HLE_INT (fn_800E8110, A(0), 132) { sys_e8110(GM_PASS); }
GM_HLE_INT (fn_800E8120, A(0), 4) { sys_e8120(GM_PASS); }
GM_HLE_INT (fn_800E8130, A(0), 24) { sys_e8130(GM_PASS); }
GM_HLE_INT (fn_800E8160, A(0), 4) { sys_e8160(GM_PASS); }
GM_HLE_INT (fn_800E81A0, A(0), 16) { sys_e81a0(GM_PASS); }
GM_HLE_INT (fn_800E81B0, A(0), 16) { sys_e81b0(GM_PASS); }
GM_HLE_INT (fn_800E81C0, A(0), 24) { sys_e81c0(GM_PASS); }
GM_HLE_INT (fn_800E81E0, A(0), 20) { sys_e81e0(GM_PASS); }


/* ---- the self-test (RT_GM_SELFTEST=dolsys): the leaf functions (no calls, no stores outside their
   arguments) over a scratch object of random words and small numbers, three random small arguments;
   the scratch and the low memory a small number points into are compared and put back. Started from
   the first dGameKey_c::read (every frame from boot). Left out: the three leaves that walk a list
   (fn_800B0EB0, dRc_c::chkLink, fn_800DFD20) - random links make cycles they never leave. */
#define SYS_SCRATCH          0x80380000u
#define SYS_SCRATCH_LEN      0x2000
#define SYS_S_PTR            (SYS_SCRATCH + 0x1000)  /* (the object: its fields to +0x1000 in the scratch) */
#define SYS_S_PTRS           0x1000                  /* (the pointers lead into the first 0x1000 bytes) */
#define SYS_LOWMEM           0x80000000u             /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define SYS_LOWMEM_LEN       0x20000
#define SYS_ROUNDS           300
static const gm_test_t sys_tests[] = {
    GM_TEST(fn_800B04A0, 0, "iii"), GM_TEST(fn_800B04B0, 0, "iii"), GM_TEST(fn_800B04C0, 0, "iii"),
    GM_TEST(fn_800B07B0, 0, "iii"), GM_TEST(fn_800B0800, 0, "iii"),
    GM_TEST(getFont__10dFontMng_cFi, 0, "iii"), GM_TEST(fn_800B5B90, 0, "iii"), GM_TEST(getAccVerticalAngleX__14dGameKeyCore_cFv, 0, "iii"),
    GM_TEST(fn_800B6080, 0, "iii"), GM_TEST(fn_800B6680, 0, "iii"), GM_TEST(fn_800B70D0, 0, "iii"),
    GM_TEST(fn_800B7A20, 0, "iii"), GM_TEST(fn_800B7A50, 0, "iii"), GM_TEST(fn_800B7EA0, 0, "iii"),
    GM_TEST(fn_800B7EB0, 0, "iii"), GM_TEST(fn_800B7EC0, 0, "iii"), GM_TEST(fn_800B7ED0, 0, "iii"),
    GM_TEST(fn_800B7EE0, 0, "iii"), GM_TEST(fn_800B7EF0, 0, "iii"), GM_TEST(fn_800B81B0, 0, "iii"),
    GM_TEST(fn_800B81C0, 0, "iii"), GM_TEST(fn_800B8340, 0, "iii"), GM_TEST(fn_800CD220, 0, "iii"),
    GM_TEST(fn_800CD230, 0, "iii"), GM_TEST(fn_800CD240, 0, "iii"), GM_TEST(fn_800CD330, 0, "iii"),
    GM_TEST(fn_800CD350, 0, "iii"), GM_TEST(fn_800CD360, 0, "iii"), GM_TEST(fn_800CD370, 0, "iii"),
    GM_TEST(fn_800CD380, 0, "iii"), GM_TEST(fn_800CD600, 0, "iii"), GM_TEST(fn_800CD9D0, 0, "iii"),
    GM_TEST(fn_800CDEC0, 0, "iii"), GM_TEST(fn_800CE860, 0, "iii"), GM_TEST(fn_800CE940, 0, "iii"),
    GM_TEST(fn_800CEB80, 0, "iii"), GM_TEST(__ct__5dRc_cFv, 0, "iii"), GM_TEST(set__5dRc_cFP8dActor_cUc, 0, "iii"),
    GM_TEST(setRide__5dRc_cFP11dRide_ctr_c, 0, "iii"), GM_TEST(getRide__5dRc_cCFv, 0, "iii"), GM_TEST(isRideFlag__5dRc_cFUs, 0, "iii"),
    GM_TEST(clrLink__5dRc_cFv, 0, "iii"), GM_TEST(fn_800D9B60, 0, "iii"),
    GM_TEST(fn_800D9D00, 0, "iii"), GM_TEST(fn_800D9D40, 0, "iii"), GM_TEST(fn_800DAE60, 0, "iii"),
    GM_TEST(fn_800DAF30, 0, "iii"), GM_TEST(fn_800DB120, 0, "iii"), GM_TEST(fn_800DB2B0, 0, "iii"),
    GM_TEST(fn_800DB2D0, 0, "iii"), GM_TEST(setPosition__21RideableActorColliderFP7Point2dP7Point2d, 0, "iii"), GM_TEST(setPosition__21RideableActorColliderFffff, 0, "iii"),
    GM_TEST(fn_800DB7D0, 0, "iii"), GM_TEST(fn_800DBBF0, 0, "iii"), GM_TEST(fn_800DBD60, 0, "iii"),
    GM_TEST(fn_800DBEE0, 0, "iii"), GM_TEST(fn_800DC6C0, 0, "iii"), GM_TEST(fn_800DC6E0, 0, "iii"),
    GM_TEST(fn_800DC800, 0, "iii"), GM_TEST(fn_800DC990, 0, "iii"), GM_TEST(fn_800DCA00, 0, "iii"),
    GM_TEST(fn_800DCA10, 0, "iii"), GM_TEST(fn_800DCB50, 0, "iii"), GM_TEST(fn_800DCB60, 0, "iii"),
    GM_TEST(fn_800DCC80, 0, "iii"), GM_TEST(fn_800DCC90, 0, "iii"), GM_TEST(fn_800DCDB0, 0, "iii"),
    GM_TEST(fn_800DCDC0, 0, "iii"), GM_TEST(fn_800DCED0, 0, "iii"), GM_TEST(fn_800DCFF0, 0, "iii"),
    GM_TEST(fn_800DD060, 0, "iii"), GM_TEST(fn_800DF890, 0, "iii"),
    GM_TEST(fn_800E4730, 0, "iii"), GM_TEST(fn_800E4790, 0, "iii"), GM_TEST(fn_800E5370, 0, "iii"),
    GM_TEST(fn_800E5380, 0, "iii"), GM_TEST(fn_800E5390, 0, "iii"), GM_TEST(fn_800E53A0, 0, "iii"),
    GM_TEST(fn_800E53B0, 0, "iii"), GM_TEST(fn_800E53C0, 0, "iii"), GM_TEST(fn_800E53E0, 0, "iii"),
    GM_TEST(fn_800E53F0, 0, "iii"), GM_TEST(fn_800E6930, 0, "iii"), GM_TEST(fn_800E6970, 0, "iii"),
    GM_TEST(fn_800E7810, 0, "iii"), GM_TEST(fn_800E7CB0, 0, "iii"), GM_TEST(fn_800E7D50, 0, "iii"),
    GM_TEST(fn_800E7E20, 0, "iii"), GM_TEST(fn_800E7E30, 0, "iii"), GM_TEST(fn_800E7E40, 0, "iii"),
    GM_TEST(fn_800E7ED0, 0, "iii"), GM_TEST(fn_800E7F80, 0, "iii"), GM_TEST(fn_800E8010, 0, "iii"),
    GM_TEST(fn_800E8020, 0, "iii"), GM_TEST(fn_800E80B0, 0, "iii"), GM_TEST(fn_800E80C0, 0, "iii"),
    GM_TEST(fn_800E8110, 0, "iii"), GM_TEST(fn_800E8120, 0, "iii"), GM_TEST(fn_800E8130, 0, "iii"),
    GM_TEST(fn_800E81A0, 0, "iii"), GM_TEST(fn_800E81C0, 0, "iii"), GM_TEST(fn_800E81E0, 0, "iii"),
};
static void sys_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SYS_SCRATCH_LEN; a += 4)
        gm_set_u32(SYS_SCRATCH + a, gm_rand() % 2 ? SYS_SCRATCH + (gm_rand() % SYS_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t sys_arg(char k) {
    if (k == 'P') return SYS_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void sys_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("dolsys")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { SYS_SCRATCH, SYS_SCRATCH_LEN, SYS_LOWMEM, SYS_LOWMEM_LEN };
    const gm_selftest_t t = { "dolsys", sys_tests, (int)(sizeof sys_tests / sizeof *sys_tests), SYS_ROUNDS, r, 2, sys_randomize, sys_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
/* dGameKey_c::read stays hooked by rt_menu.c (the title players' run key): the hook calls this, the
   native under the hook (verified as read__10dGameKey_cFv, like the hle entries) */
static void gm_sys_read_native(ppc_context *ctx, uint8_t *base) { sys_b5ab0(GM_PASS); }
void gm_sys_gamekey_read(ppc_context *ctx, uint8_t *base) {
    sys_selftest(GM_PASS);
    if (gm_verifying()) { const gptr r_[] = { A(0), 20 }; gm_verify("read__10dGameKey_cFv", ctx, base, gm_sys_read_native, orig_read__10dGameKey_cFv, r_, 1, GMV_RET); }
    else gm_sys_read_native(ctx, base);
}
