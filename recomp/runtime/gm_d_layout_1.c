/* gm_d_layout_1.c - dol-layout-1: the main program's 2D, E2 0x80006780-0x80015D60 - the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-layout-1.md). The 300 functions
 * of the range that were recompiled only; the ones already native in it (m2d::EmbedLayoutBase_c's
 * find*ByName, RenderAllLayouts ... in gm_d_2d.c and gm_m_2d.c; the state-ID templates in
 * gm_state_ids.c) stay where they are.
 *
 * The units (dol-scope's survey, the symbol map and NSMBW-Decomp's names):
 *   0x80006780-0x80006790  two 4-byte stubs (DVDDiskCheck, DBClose)
 *   0x80006790-0x80007510  d_2d.cpp: m2d::EmbedLayoutBase_c's resource side - nsmbw::ArcResourceAccessor
 *                          (its destructor, GetResource), the layout's archive load / free (dDvd::loader_c)
 *   0x80007510-0x8000D740  the 2D / GX drawing helpers after it (MakeScene, the immediate-mode GX draws
 *                          of the course-select guide's lines and the score effects, by use)
 *   0x8000D740-0x8000FBF0  m3d::proc_c and the models' helpers around it (SetCullModeForMaterial, the
 *                          tev colours of a model's materials, by use)
 *   0x8000FBF0-0x800141E0  d_CourseSelectGuide.cpp: dCourseSelectGuide_c (the world map's guide: the
 *                          course info, the lives / shadow / scroll guide layouts and their states)
 *   0x800141E0-0x80014330  dStateBase_c pieces (an array destructor, by use)
 *   0x80014330-0x80014F10  TileRenderer, TileRenderer::List
 *   0x80014F10-0x80015D60  d_SmallScore.cpp: dSmallScore_c (pointGet_02.brlyt: the small score pop-ups)
 *
 * Names: the symbol map's (config/symbols.txt) where it has them; the rest are by address
 * (<unit>_<5 hex>), each with a comment of its calls ("by use"). Addresses are #defines named from the
 * symbol map, strings by their text, float constants as F_ / D_ with their value; field offsets stay
 * numbers.
 *
 * Converted from the recompiled bodies by a script (tools/gm_conv.py's prologue scan; calls as BL,
 * I2_FN for framed functions, NV_R for r14-r31), the branches structured by a second one (Ramsey's
 * "Beyond Relooper": a for (;;) per loop header with GM_LOOP() on every back edge, if / else for the
 * merges, do { } while (0) and a skip flag where a jump leaves more than one construct - no PowerPC
 * gotos), the compares folded into their ifs. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the
 * other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define LFD(n, a)   (ctx->f[n].u = ld64(base, (a)))             /* lfd: ps0 only */
#define STFD(a, n)  st64(base, (a), ctx->f[n].u)
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define BCTRL(ra)   (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))   /* bctrl: a call through CTR */
#define A(i)        GM_ARG(i)

/* ---- addresses (config/symbols.txt names; strings by their text; the rest by address) */
#define DAPYMNG_C_MREST                      0x80354E90u  /* daPyMng_c::mRest */
#define DBGPARAMETER_C_MS_INSTANCE_P         0x80429E00u  /* dBgParameter_c::ms_Instance_p (r13 - 22656) */
#define DBG_C_M_BG_P                         0x80429DD0u  /* dBg_c::m_bg_p (r13 - 22704) */
#define DGAMEDISPLAY_C_C_PLAYNUM_DIGIT       0x8042DBB0u  /* dGameDisplay_c::c_PLAYNUM_DIGIT (r2 - 21712) */
#define DGAMEKEY_C_M_INSTANCE                0x80429F50u  /* dGameKey_c::m_instance (r13 - 22320) */
#define DINFO_C_MGAMEFLAG                    0x80429F80u  /* dInfo_c::mGameFlag (r13 - 22272) */
#define DINFO_C_M_INSTANCE                   0x80429F7Cu  /* dInfo_c::m_instance (r13 - 22276) */
#define DSAVEMNG_C_M_INSTANCE                0x8042A040u  /* dSaveMng_c::m_instance (r13 - 22080) */
#define DSCSTAGE_C_M_INSTANCE                0x8042A1C8u  /* dScStage_c::m_instance (r13 - 21688) */
#define DSCWMAP_C_M_WORLDNO                  0x8042A24Du  /* dScWMap_c::m_WorldNo (r13 - 21555) */
#define D_802EDCE0                           0x802EDCE0u  /* lbl_802EDCE0 */
#define D_802EDCF0                           0x802EDCF0u  /* lbl_802EDCF0 */
#define D_802EDD4C                           0x802EDD4Cu  /* lbl_802EDD4C */
#define D_802EDD58                           0x802EDD58u  /* lbl_802EDD58 */
#define D_802EDD68                           0x802EDD68u  /* lbl_802EDD68 */
#define D_802EDD78                           0x802EDD78u  /* lbl_802EDD78 */
#define D_802EDDD0                           0x802EDDD0u  /* lbl_802EDDD0 */
#define D_802F86F0                           0x802F86F0u  /* lbl_802F86F0 */
#define D_802F8F98                           0x802F8F98u  /* lbl_802F8F98 */
#define D_802F8FB8                           0x802F8FB8u  /* lbl_802F8FB8 */
#define D_802FE3A0                           0x802FE3A0u  /* lbl_802FE3A0 */
#define D_802FE3D8                           0x802FE3D8u  /* lbl_802FE3D8 */
#define D_802FE3F0                           0x802FE3F0u  /* lbl_802FE3F0 */
#define D_802FE400                           0x802FE400u  /* lbl_802FE400 */
#define D_802FE410                           0x802FE410u  /* lbl_802FE410 */
#define D_802FE448                           0x802FE448u  /* lbl_802FE448 */
#define D_802FE4A8                           0x802FE4A8u  /* lbl_802FE4A8 */
#define D_802FE9F8                           0x802FE9F8u  /* jumptable_802FE9F8 */
#define D_802FEA28                           0x802FEA28u  /* lbl_802FEA28 */
#define D_802FEA38                           0x802FEA38u  /* lbl_802FEA38 */
#define D_802FEA68                           0x802FEA68u  /* lbl_802FEA68 */
#define D_802FEA98                           0x802FEA98u  /* lbl_802FEA98 */
#define D_802FEAB0                           0x802FEAB0u  /* lbl_802FEAB0 */
#define D_802FEAF8                           0x802FEAF8u  /* lbl_802FEAF8 */
#define D_802FF63C                           0x802FF63Cu  /* lbl_802FF63C */
#define D_802FF670                           0x802FF670u  /* lbl_802FF670 */
#define D_802FF690                           0x802FF690u  /* lbl_802FF690 */
#define D_802FF700                           0x802FF700u  /* lbl_802FF700 */
#define D_802FF738                           0x802FF738u  /* lbl_802FF738 */
#define D_803294D8                           0x803294D8u  /* lbl_803294D8 */
#define D_80351680                           0x80351680u  /* lbl_80351680 */
#define D_80351690                           0x80351690u  /* lbl_80351690 */
#define D_803516A0                           0x803516A0u  /* lbl_803516A0 */
#define D_803516B8                           0x803516B8u  /* lbl_803516B8 */
#define D_803516F8                           0x803516F8u  /* lbl_803516F8 */
#define D_80351738                           0x80351738u  /* lbl_80351738 */
#define D_80351778                           0x80351778u  /* lbl_80351778 */
#define D_803517B8                           0x803517B8u  /* lbl_803517B8 */
#define D_803517F8                           0x803517F8u  /* lbl_803517F8 */
#define D_80351838                           0x80351838u  /* lbl_80351838 */
#define D_80351878                           0x80351878u  /* lbl_80351878 */
#define D_803518B8                           0x803518B8u  /* lbl_803518B8 */
#define D_803518F8                           0x803518F8u  /* lbl_803518F8 */
#define D_80351938                           0x80351938u  /* lbl_80351938 */
#define D_80351978                           0x80351978u  /* lbl_80351978 */
#define D_803519B8                           0x803519B8u  /* lbl_803519B8 */
#define D_803519F8                           0x803519F8u  /* lbl_803519F8 */
#define D_80351A38                           0x80351A38u  /* lbl_80351A38 */
#define D_80351A78                           0x80351A78u  /* lbl_80351A78 */
#define D_80351AB8                           0x80351AB8u  /* lbl_80351AB8 */
#define D_80351AF8                           0x80351AF8u  /* lbl_80351AF8 */
#define D_80351B38                           0x80351B38u  /* lbl_80351B38 */
#define D_80351B78                           0x80351B78u  /* lbl_80351B78 */
#define D_80351BB8                           0x80351BB8u  /* lbl_80351BB8 */
#define D_80351BF8                           0x80351BF8u  /* lbl_80351BF8 */
#define D_80351C38                           0x80351C38u  /* lbl_80351C38 */
#define D_80351C78                           0x80351C78u  /* lbl_80351C78 */
#define D_80351CB8                           0x80351CB8u  /* lbl_80351CB8 */
#define D_80351CF8                           0x80351CF8u  /* lbl_80351CF8 */
#define D_80351D38                           0x80351D38u  /* lbl_80351D38 */
#define D_80351D78                           0x80351D78u  /* lbl_80351D78 */
#define D_80351DB8                           0x80351DB8u  /* lbl_80351DB8 */
#define D_80351DF8                           0x80351DF8u  /* lbl_80351DF8 */
#define D_80351E38                           0x80351E38u  /* lbl_80351E38 */
#define D_80351E78                           0x80351E78u  /* lbl_80351E78 */
#define D_80351EA8                           0x80351EA8u  /* lbl_80351EA8 */
#define D_80351EBC                           0x80351EBCu  /* lbl_80351EBC */
#define D_80351ED0                           0x80351ED0u  /* lbl_80351ED0 */
#define D_80377C58                           0x80377C58u  /* lbl_80377C58 */
#define D_80427758                           0x80427758u  /* lbl_80427758 (r13 - 32552) */
#define D_80429BC0                           0x80429BC0u  /* lbl_80429BC0 (r13 - 23232) */
#define D_80429BC8                           0x80429BC8u  /* lbl_80429BC8 (r13 - 23224) */
#define D_80429BC9                           0x80429BC9u  /* lbl_80429BC9 (r13 - 23223) */
#define D_80429BD0                           0x80429BD0u  /* lbl_80429BD0 (r13 - 23216) */
#define D_80429BD8                           0x80429BD8u  /* lbl_80429BD8 (r13 - 23208) */
#define D_80429BE0                           0x80429BE0u  /* lbl_80429BE0 (r13 - 23200) */
#define D_80429BE4                           0x80429BE4u  /* lbl_80429BE4 (r13 - 23196) */
#define D_80429BE8                           0x80429BE8u  /* lbl_80429BE8 (r13 - 23192) */
#define D_80429BF0                           0x80429BF0u  /* lbl_80429BF0 (r13 - 23184) */
#define D_80429BF4                           0x80429BF4u  /* lbl_80429BF4 (r13 - 23180) */
#define D_80429BF8                           0x80429BF8u  /* lbl_80429BF8 (r13 - 23176) */
#define D_80429BFC                           0x80429BFCu  /* lbl_80429BFC (r13 - 23172) */
#define D_80429C00                           0x80429C00u  /* lbl_80429C00 (r13 - 23168) */
#define D_80429C04                           0x80429C04u  /* lbl_80429C04 (r13 - 23164) */
#define D_80429C08                           0x80429C08u  /* lbl_80429C08 (r13 - 23160) */
#define D_80429C0C                           0x80429C0Cu  /* lbl_80429C0C (r13 - 23156) */
#define D_80429C0D                           0x80429C0Du  /* lbl_80429C0D (r13 - 23155) */
#define D_80429C0E                           0x80429C0Eu  /* lbl_80429C0E (r13 - 23154) */
#define D_80429C0F                           0x80429C0Fu  /* lbl_80429C0F (r13 - 23153) */
#define D_80429C10                           0x80429C10u  /* lbl_80429C10 (r13 - 23152) */
#define D_80429C18                           0x80429C18u  /* lbl_80429C18 (r13 - 23144) */
#define D_80429C20                           0x80429C20u  /* lbl_80429C20 (r13 - 23136) */
#define D_8042AED0                           0x8042AED0u  /* lbl_8042AED0 (r13 - 18352) */
#define D_8042B0A8                           0x8042B0A8u  /* 4503599627370496.0 (double) (r2 - 32728) */
#define D_8042B0C0                           0x8042B0C0u  /* 4503601774854144.0 (double) (r2 - 32704) */
#define D_8042B0C8                           0x8042B0C8u  /* lbl_8042B0C8 (r2 - 32696) */
#define D_8042B0CC                           0x8042B0CCu  /* lbl_8042B0CC (r2 - 32692) */
#define D_8042B0D0                           0x8042B0D0u  /* lbl_8042B0D0 (r2 - 32688) */
#define D_8042B130                           0x8042B130u  /* 4503599627370496.0 (double) (r2 - 32592) */
#define D_8042B168                           0x8042B168u  /* 4503599627370496.0 (double) (r2 - 32536) */
#define D_8042B170                           0x8042B170u  /* lbl_8042B170 (r2 - 32528) */
#define D_8042B190                           0x8042B190u  /* 4503601774854144.0 (double) (r2 - 32496) */
#define D_8042B1A0                           0x8042B1A0u  /* 4503599627370496.0 (double) (r2 - 32480) */
#define D_8042B1B8                           0x8042B1B8u  /* 4503599627370496.0 (double) (r2 - 32456) */
#define D_8042CF6C                           0x8042CF6Cu  /* lbl_8042CF6C (r2 - 24852) */
#define D_8042CF84                           0x8042CF84u  /* lbl_8042CF84 (r2 - 24828) */
#define FN_80006850                          0x80006850u  /* fn_80006850 */
#define FN_800141E0                          0x800141E0u  /* fn_800141E0 */
#define FN_80014200                          0x80014200u  /* fn_80014200 */
#define FN_80014240                          0x80014240u  /* fn_80014240 */
#define F_8042B080                           0x8042B080u  /* 0.0 f (r2 - 32768) */
#define F_8042B084                           0x8042B084u  /* 0.7307692170143127 f (r2 - 32764) */
#define F_8042B088                           0x8042B088u  /* 1.0 f (r2 - 32760) */
#define F_8042B098                           0x8042B098u  /* 0.5 f (r2 - 32744) */
#define F_8042B09C                           0x8042B09Cu  /* -0.5 f (r2 - 32740) */
#define F_8042B0A0                           0x8042B0A0u  /* 0.0 f (r2 - 32736) */
#define F_8042B0A4                           0x8042B0A4u  /* 1.0 f (r2 - 32732) */
#define F_8042B0B0                           0x8042B0B0u  /* 0.10000000149011612 f (r2 - 32720) */
#define F_8042B0B4                           0x8042B0B4u  /* 150.0 f (r2 - 32716) */
#define F_8042B0B8                           0x8042B0B8u  /* 4.0 f (r2 - 32712) */
#define F_8042B0BC                           0x8042B0BCu  /* 0.00390625 f (r2 - 32708) */
#define F_8042B0D4                           0x8042B0D4u  /* 8.0 f (r2 - 32684) */
#define F_8042B0D8                           0x8042B0D8u  /* 32.0 f (r2 - 32680) */
#define F_8042B0E0                           0x8042B0E0u  /* 0.00390625 f (r2 - 32672) */
#define F_8042B0E4                           0x8042B0E4u  /* 0.0 f (r2 - 32668) */
#define F_8042B0E8                           0x8042B0E8u  /* 8.0 f (r2 - 32664) */
#define F_8042B0F0                           0x8042B0F0u  /* 0.10000000149011612 f (r2 - 32656) */
#define F_8042B0F4                           0x8042B0F4u  /* 0.0 f (r2 - 32652) */
#define F_8042B0F8                           0x8042B0F8u  /* 0.00390625 f (r2 - 32648) */
#define F_8042B100                           0x8042B100u  /* 0.0 f (r2 - 32640) */
#define F_8042B104                           0x8042B104u  /* 16.0 f (r2 - 32636) */
#define F_8042B108                           0x8042B108u  /* 0.00390625 f (r2 - 32632) */
#define F_8042B10C                           0x8042B10Cu  /* 512.0 f (r2 - 32628) */
#define F_8042B110                           0x8042B110u  /* 0.5 f (r2 - 32624) */
#define F_8042B118                           0x8042B118u  /* 1.0 f (r2 - 32616) */
#define F_8042B11C                           0x8042B11Cu  /* 0.0 f (r2 - 32612) */
#define F_8042B120                           0x8042B120u  /* 20000.0 f (r2 - 32608) */
#define F_8042B124                           0x8042B124u  /* -10000.0 f (r2 - 32604) */
#define F_8042B128                           0x8042B128u  /* 0.5 f (r2 - 32600) */
#define F_8042B138                           0x8042B138u  /* 0.5 f (r2 - 32584) */
#define F_8042B13C                           0x8042B13Cu  /* 0.125 f (r2 - 32580) */
#define F_8042B140                           0x8042B140u  /* 0.0 f (r2 - 32576) */
#define F_8042B144                           0x8042B144u  /* 0.10000000149011612 f (r2 - 32572) */
#define F_8042B148                           0x8042B148u  /* 128.0 f (r2 - 32568) */
#define F_8042B154                           0x8042B154u  /* 0.0 f (r2 - 32556) */
#define F_8042B158                           0x8042B158u  /* 0.5 f (r2 - 32552) */
#define F_8042B15C                           0x8042B15Cu  /* 330.0 f (r2 - 32548) */
#define F_8042B160                           0x8042B160u  /* 640.0 f (r2 - 32544) */
#define F_8042B174                           0x8042B174u  /* 2160.0 f (r2 - 32524) */
#define F_8042B178                           0x8042B178u  /* -30.0 f (r2 - 32520) */
#define F_8042B17C                           0x8042B17Cu  /* -478.0 f (r2 - 32516) */
#define F_8042B180                           0x8042B180u  /* 0.0 f (r2 - 32512) */
#define F_8042B184                           0x8042B184u  /* 1.0 f (r2 - 32508) */
#define F_8042B188                           0x8042B188u  /* 9.58738019107841e-05 f (r2 - 32504) */
#define F_8042B198                           0x8042B198u  /* 0.0 f (r2 - 32488) */
#define F_8042B19C                           0x8042B19Cu  /* 1.0 f (r2 - 32484) */
#define F_8042B1A8                           0x8042B1A8u  /* 0.0 f (r2 - 32472) */
#define F_8042B1AC                           0x8042B1ACu  /* 1.0 f (r2 - 32468) */
#define F_8042B1B0                           0x8042B1B0u  /* 0.5 f (r2 - 32464) */
#define F_8042B1C0                           0x8042B1C0u  /* 0.07999999821186066 f (r2 - 32448) */
#define F_8042B1C4                           0x8042B1C4u  /* 20.0 f (r2 - 32444) */
#define F_8042B1C8                           0x8042B1C8u  /* 0.02500000037252903 f (r2 - 32440) */
#define GX_FIFO                              0xCC008000u  /* the GX write-gather pipe */
#define MVIDEO_M_VIDEO                       0x8042A480u  /* mVideo::m_video (r13 - 20992) */
#define NW4R_G3D_SCNMDL_TYPE_NAME            0x802F8FF0u  /* nw4r::g3d::ScnMdl::TYPE_NAME */
#define S_ARC                                0x80427680u  /* "arc" (r13 - 32768) */
#define S_LM_01B                             0x804276F8u  /* "lm_01b" (r13 - 32648) */
#define S_LM_01E                             0x804276C8u  /* "lm_01e" (r13 - 32696) */
#define S_LM_01I                             0x80427718u  /* "lm_01i" (r13 - 32616) */
#define S_LM_01M                             0x80427688u  /* "lm_01m" (r13 - 32760) */
#define S_LM_01MO                            0x80427698u  /* "lm_01mo" (r13 - 32744) */
#define S_LM_01MO_2                          0x80427728u  /* "lm_01mo" (r13 - 32600) */
#define S_LM_01P                             0x804276B8u  /* "lm_01p" (r13 - 32712) */
#define S_LM_02B                             0x80427700u  /* "lm_02b" (r13 - 32640) */
#define S_LM_02E                             0x804276D0u  /* "lm_02e" (r13 - 32688) */
#define S_LM_02I                             0x80427720u  /* "lm_02i" (r13 - 32608) */
#define S_LM_02M                             0x80427690u  /* "lm_02m" (r13 - 32752) */
#define S_LM_02MO                            0x804276A0u  /* "lm_02mo" (r13 - 32736) */
#define S_LM_02MO_2                          0x80427730u  /* "lm_02mo" (r13 - 32592) */
#define S_LM_02P                             0x804276C0u  /* "lm_02p" (r13 - 32704) */
#define S_LM_03B                             0x80427708u  /* "lm_03b" (r13 - 32632) */
#define S_LM_03E                             0x804276D8u  /* "lm_03e" (r13 - 32680) */
#define S_LM_03MO                            0x804276A8u  /* "lm_03mo" (r13 - 32728) */
#define S_LM_03MO_2                          0x80427738u  /* "lm_03mo" (r13 - 32584) */
#define S_LM_04B                             0x80427710u  /* "lm_04b" (r13 - 32624) */
#define S_LM_04E                             0x804276E0u  /* "lm_04e" (r13 - 32672) */
#define S_LM_04MO                            0x804276B0u  /* "lm_04mo" (r13 - 32720) */
#define S_LM_04MO_2                          0x80427740u  /* "lm_04mo" (r13 - 32576) */
#define S_LM_05E                             0x804276E8u  /* "lm_05e" (r13 - 32664) */
#define S_LM_06E                             0x804276F0u  /* "lm_06e" (r13 - 32656) */
#define S_POINTGET_02_BRLYT                  0x802FF724u  /* "pointGet_02.brlyt" */

/* ================================================================== the DVD / debugger stubs */
/* 0x80006780 DVDDiskCheck - 4 bytes; calls fn_801D0CF0 */
static void stub_06780(GM_CTX) {
    fn_801D0CF0(ctx, base);
}

/* ================================================================== m2d::EmbedLayoutBase_c, nsmbw::ArcResourceAccessor (d_2d.cpp) */
/* 0x80006790 DBClose - 4 bytes */
static void elb_06790(GM_CTX) {
}
/* 0x800067D0 (by use) - 4 bytes; calls DrawAllLayoutsAfterXandBeforeY__Fii_80163420 */
static void elb_067d0(GM_CTX) {
    DrawAllLayoutsAfterXandBeforeY__Fii_80163420(ctx, base);
}
/* 0x800067E0 (by use) - 108 bytes; calls LinkListImpl::__dt, ResourceAccessor::__dt, __dl__FPv_802B9280 */
static void elb_067e0(GM_CTX) {
    I2_FN(0x800067E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x24u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80006814u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80006820u, hle___dt__Q34nw4r3lyt16ResourceAccessorFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80006830u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80006850 (by use) - 24 bytes */
static void elb_06850(GM_CTX) {
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(3) + 184, R(0));
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(3) + 185, R(0));
    R(3) = 0;
}
/* 0x80006870 (by use) - 52 bytes; calls fn_80163E10 */
static void elb_06870(GM_CTX) {
    I2_FN(0x80006870u); gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = (sp + 8);
    gm_set_u8(sp + 8, R(4));
    R(4) = FN_80006850;
    BL(0x80006894u, fn_80163E10);
}
/* 0x800068B0 (by use) - 120 bytes; calls ArcResourceAccessor::__ct; 1 virtual call */
static void elb_068b0(GM_CTX) {
    I2_FN(0x800068B0u);
    R(0) = 0;
    R(4) = D_802FE400;
    NV_R(31, R(3) + 12);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(31);
    BL(0x800068ECu, hle___ct__Q34nw4r3lyt19ArcResourceAccessorFv);
    R(3) = R(30);
    R(4) = D_802FE410;
    gm_set_u32(R(31) + 0, R(4));
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x8000690Cu);
    R(3) = R(30);
}
/* 0x80006930 _Z30nsmbw__ArcResourceAccessor__dtPvi - 112 bytes; calls LinkListImpl::__dt, ResourceAccessor::__dt, __dl__FPv_802B9280 */
static void elb_06930(GM_CTX) {
    I2_FN(0x80006930u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x24u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80006968u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x80006974u, hle___dt__Q34nw4r3lyt16ResourceAccessorFv);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80006984u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x800069A0 (by use) - 128 bytes; calls LinkListImpl::__dt, ResourceAccessor::__dt, __dl__FPv_802B9280 */
static void elb_069a0(GM_CTX) {
    I2_FN(0x800069A0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(3) = a_ + 0x24u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800069E4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
            }
            R(3) = R(31);
            R(4) = 0;
            BL(0x800069F0u, hle___dt__Q34nw4r3lyt16ResourceAccessorFv);
        }
    }
    if (CMPS(R(30), 0) <= 0) {
        R(3) = R(29);
        return;
    }
    R(3) = R(29);
    BL(0x80006A00u, __dl__FPv_802B9280);
    R(3) = R(29);
}
/* 0x80006A50 _Z39nsmbw__ArcResourceAccessor__GetResourcePvmPKcPm - 24 bytes; calls ArcResourceAccessor::GetResource, dFontMng_c::getResFontData */
static void elb_06a50(GM_CTX) {
    R(0) = R(4) + 0x99910000u;
    if (CMPU(R(0), 0x6E74u) != 0) {
        hle_GetResource__Q34nw4r3lyt19ArcResourceAccessorFUlPCcPUl(ctx, base);
        return;
    }
    R(3) = R(5);
    getResFontData__10dFontMng_cFPCc_800B12D0(ctx, base);
}
/* 0x80006AA0 (by use) - 76 bytes; calls fn_800068B0, loader_c::__ct */
static void elb_06aa0(GM_CTX) {
    I2_FN(0x80006AA0u);
    NV_R(31, R(3));
    BL(0x80006AB8u, hle_fn_800068B0);
    R(0) = 0;
    R(3) = D_802FE3F0;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31) + 192;
    gm_set_u32(R(31) + 188, R(0));
    BL(0x80006AD4u, hle___ct__Q24dDvd8loader_cFv);
    R(3) = R(31);
}
/* 0x80006AF0 (by use) - 104 bytes; calls loader_c::__dt, fn_800069A0, __dl__FPv_802B9280 */
static void elb_06af0(GM_CTX) {
    I2_FN(0x80006AF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 192;
    BL(0x80006B20u, hle___dt__Q24dDvd8loader_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80006B2Cu, hle_fn_800069A0);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80006B3Cu, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80006B60 (by use) - 120 bytes; calls loader_c::request, ResAcc_c::attachArc */
static void elb_06b60(GM_CTX) {
    I2_FN(0x80006B60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 188);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(6) = gm_u32(D_80429BC0);
    R(5) = R(5) & 0xFFu;
    R(3) = R(3) + 192;
    R(6) = gm_u32(R(6) + 20);
    BL(0x80006B9Cu, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
    gm_set_u32(R(31) + 188, R(3));
    R(4) = R(3);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(5) = S_ARC;
    BL(0x80006BB8u, hle_attachArc__Q23m2d8ResAcc_cFPvPCc);
    R(3) = 1;
}
/* 0x80006BE0 (by use) - 8 bytes; calls fn_80006B60 */
static void elb_06be0(GM_CTX) {
    R(5) = 0;
    hle_fn_80006B60(ctx, base);
}
/* 0x80006BF0 (by use) - 96 bytes; calls fn_80163690, loader_c::remove; 1 virtual call */
static void elb_06bf0(GM_CTX) {
    I2_FN(0x80006BF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 188);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80006C14u, hle_fn_80163690);
        R(3) = gm_u32(D_80429BC0);
        R(4) = gm_u32(R(31) + 188);
        R(12) = gm_u32(R(3) + 16);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80006C2Cu);
        R(0) = 0;
        gm_set_u32(R(31) + 188, R(0));
    }
    R(3) = R(31) + 192;
    BL(0x80006C3Cu, remove__Q24dDvd8loader_cFv_8008F2B0);
}
/* 0x80006C50 (by use) - 120 bytes; calls fn_8016E500, __nw__FUlPQ23EGG4Heapi_802B9240, mAllocator_c::__ct, mAllocator_c::setup */
static void elb_06c50(GM_CTX) {
    I2_FN(0x80006C50u);
    R(6) = 32;
    R(0) = R(3);
    R(3) = R(4);
    R(5) = D_802FE3A0;
    R(4) = R(0);
    R(7) = 4;
    BL(0x80006C80u, hle_fn_8016E500);
    NV_R(31, R(3));
    R(3) = 28;
    R(4) = R(31);
    R(5) = 4;
    BL(0x80006C94u, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) BL(0x80006CA0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(D_80429BC0, R(3));
    R(4) = R(31);
    R(5) = 32;
    BL(0x80006CB0u, hle_setup__12mAllocator_cFPvi);
    R(3) = 1;
}
/* 0x80006CD0 (by use) - 188 bytes; calls Layout::__ct, DrawInfo::__ct, dGameCom::GetAspectRatio */
static void elb_06cd0(GM_CTX) {
    I2_FN(0x80006CD0u); gptr sp = gm_frame_sp;
    R(0) = 128;
    R(4) = D_802FE3D8;
    NV_R(31, R(3) + 16);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 8, R(4));
    R(3) = R(31);
    BL(0x80006D08u, hle___ct__Q34nw4r3lyt6LayoutFv);
    R(3) = R(30) + 48;
    R(4) = D_803294D8;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x80006D1Cu, hle___ct__Q34nw4r3lyt8DrawInfoFv);
    LFS(0, F_8042B080);
    R(0) = 0;
    gm_set_u32(R(30) + 132, R(0));
    STFS(R(30) + 136, 0);
    STFS(R(30) + 140, 0);
    gm_set_u32(R(30) + 164, R(0));
    BL(0x80006D38u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) != 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 160, R(0));
        R(3) = R(30);
        return;
    }
    R(0) = gm_u8(R(30) + 128);
    LFS(1, F_8042B084);
    LFS(0, F_8042B088);
    R(0) = R(0) | 0x20u;
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    STFS(R(30) + 116, 1);
    STFS(R(30) + 120, 0);
    gm_set_u8(R(30) + 128, R(0));
    R(0) = 0;
    gm_set_u8(R(30) + 160, R(0));
    R(3) = R(30);
}
/* 0x80006D90 (by use) - 88 bytes; calls Layout::__dt, __dl__FPv_802B9280 */
static void elb_06d90(GM_CTX) {
    I2_FN(0x80006D90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = 0;
    BL(0x80006DBCu, hle___dt__Q34nw4r3lyt6LayoutFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80006DCCu, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80006DF0 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void elb_06df0(GM_CTX) {
    I2_FN(0x80006DF0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80006E18u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80006E30 (by use) - 108 bytes; calls DrawInfo::__dt, Layout::__dt, __dl__FPv_802B9280 */
static void elb_06e30(GM_CTX) {
    I2_FN(0x80006E30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 48;
    BL(0x80006E60u, hle___dt__Q34nw4r3lyt8DrawInfoFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80006E70u, hle___dt__Q34nw4r3lyt6LayoutFv);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80006E80u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80007220 CBGetBytesAvailableForRead - 8 bytes */
static void elb_07220(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
}
/* 0x80007230 (by use) - 196 bytes; calls fn_80006A20; 2 virtual calls */
static void elb_07230(GM_CTX) {
    I2_FN(0x80007230u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 32);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    if (CMPS(R(5), 0) == 0) {
        NV_R(31, gm_u32(R(3) + 132));
        if (CMPS(R(31), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(5) = R(4);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8000728Cu, hle_fn_80006A20);
    R(4) = R(3);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + 16);
    R(3) = R(30) + 16;
    R(5) = R(31) + 12;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x800072B8u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 8);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800072D8u);
    }
    R(3) = R(31);
}

/* ================================================================== the 2D drawing helpers after it (by use) */
/* 0x80007520 (by use) - 172 bytes; calls fn_801645F0, GetCameraByID__Fi, Camera::SetOrtho, fn_80253D00, fn_801644F0 */
static void d2d_07520(GM_CTX) {
    I2_FN(0x80007520u); gptr sp = gm_frame_sp;
    R(4) = 1;
    R(6) = 1000;
    R(0) = 0;
    R(5) = (sp + 16);
    R(7) = 1000;
    gm_set_u32(sp + 16, R(0));
    R(0) = 2;
    R(8) = 128;
    R(9) = 128;
    gm_set_u32(sp + 8, R(0));
    R(10) = 2;
    BL(0x8000755Cu, hle_fn_801645F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 31;
    BL(0x80007574u, hle_GetCameraByID__Fi);
    LFS(1, F_8042B098);
    LFS(2, F_8042B09C);
    FMR(4, 1);
    gm_set_u32(sp + 20, R(3));
    FMR(3, 2);
    LFS(5, F_8042B0A0);
    LFS(6, F_8042B0A4);
    R(3) = (sp + 20);
    BL(0x80007598u, hle_SetOrtho__Q34nw4r3g3d6CameraFffffff);
    LFS(1, F_8042B098);
    R(3) = (sp + 20);
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800075B0u, hle_fn_80253D00);
    R(3) = 0;
    BL(0x800075B8u, hle_fn_801644F0);
    R(3) = 1;
}
/* 0x80007610 MakeScene - 396 bytes; calls fn_80164770, GetSceneLightInfo, fn_8016E4F0, fn_802CD050 */
static void d2d_07610(GM_CTX) {
    I2_FN(0x80007610u);
    NV_R(29, R(8));
    NV_R(28, R(3));
    BL(0x80007638u, hle_fn_80164770);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(29);
    BL(0x80007650u, hle_GetSceneLightInfo);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(30, gm_u32(R(3) + 20));
    R(3) = R(28);
    BL(0x80007670u, hle_fn_8016E4F0);
    NV_R(29, R(3));
    R(3) = R(30);
    R(4) = S_LM_01M;
    BL(0x80007680u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02M;
    BL(0x8000768Cu, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_01MO;
    BL(0x80007698u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02MO;
    BL(0x800076A4u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_03MO;
    BL(0x800076B0u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_04MO;
    BL(0x800076BCu, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_01P;
    BL(0x800076C8u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02P;
    BL(0x800076D4u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_01E;
    BL(0x800076E0u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02E;
    BL(0x800076ECu, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_03E;
    BL(0x800076F8u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_04E;
    BL(0x80007704u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_05E;
    BL(0x80007710u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_06E;
    BL(0x8000771Cu, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_01B;
    BL(0x80007728u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02B;
    BL(0x80007734u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_03B;
    BL(0x80007740u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_04B;
    BL(0x8000774Cu, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_01I;
    BL(0x80007758u, hle_fn_802CD050);
    R(3) = R(30);
    R(4) = S_LM_02I;
    BL(0x80007764u, hle_fn_802CD050);
    R(3) = R(29);
    BL(0x8000776Cu, hle_fn_8016E4F0);
    R(4) = gm_u32(R(31) + 8);
    R(3) = 1;
    LFS(0, F_8042B0A4);
    STFS(R(4) + 48, 0);
}
/* 0x800077A0 (by use) - 188 bytes; calls fn_80007510, fn_8016A2A0, fn_8016A0F0 */
static void d2d_077a0(GM_CTX) {
    I2_FN(0x800077A0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    BL(0x800077D8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    gm_set_u32(R(28) + 8, R(29));
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x80007828u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x80007838u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x80007804u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x80007814u, hle_fn_8016A0F0);
    }
    R(3) = 1;
}
/* 0x80007860 (by use) - 860 bytes; calls fn_802C22C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_07860(GM_CTX) {
    I2_FN(0x80007860u); gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 8);
    BL(0x800078A4u, hle_fn_802C22C0);
    BL(0x800078A8u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x800078B4u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x800078C0u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x800078D8u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x800078F0u, GXSetVtxAttrFmt_801C40B0);
    BL(0x800078F4u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x800078FCu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x80007904u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80007920u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x80007928u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80007930u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80007948u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000795Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80007974u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80007990u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x800079A8u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800079C4u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x800079CCu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x800079E0u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x800079F0u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80007A08u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(31, 0);
    gm_set_u32(sp + 16, R(31));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80007A2Cu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80007A3Cu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x80007A44u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80007A4Cu, GXSetDither_801C8F90);
    R(0) = gm_u32(R(30) + 20);
    R(4) = (sp + 12);
    gm_set_u32(sp + 12, R(0));
    R(3) = 1;
    BL(0x80007A60u, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(30) + 24);
    R(4) = (sp + 8);
    gm_set_u32(sp + 8, R(0));
    R(3) = 2;
    BL(0x80007A74u, GXSetTevColor_801C8430);
    BL(0x80007A78u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x80007A88u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 72);
    R(4) = R(3);
    BL(0x80007A94u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(30);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x80007AB0u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x80007AC0u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x80007ACCu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80007AD4u, GXSetCurrentMtx_801C9A60);
    R(5) = gm_u32(R(30) + 8);
    R(6) = 0x43300000u;
    gm_set_u32(sp + 120, R(6));
    R(3) = 128;
    R(7) = gm_u16(R(5) + 2);
    R(4) = 0;
    R(0) = gm_u16(R(5) + 4);
    R(5) = 4;
    gm_set_u32(sp + 124, R(7));
    LFD(5, D_8042B0A8);
    LFD(0, sp + 120);
    gm_set_u32(sp + 132, R(0));
    FS(0, F(0) - F(5));
    LFS(4, F_8042B098);
    gm_set_u32(sp + 128, R(6));
    LFS(2, R(30) + 12);
    FS(3, F(4) * F(0));
    LFD(1, sp + 128);
    LFS(0, R(30) + 16);
    FS(1, F(1) - F(5));
    FS(31, F(3) * F(2));
    FS(1, F(4) * F(1));
    ctx->f[30].u = ctx->f[31].u ^ 0x8000000000000000ull;
    FS(29, F(1) * F(0));
    ctx->f[28].u = ctx->f[29].u ^ 0x8000000000000000ull;
    BL(0x80007B3Cu, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    R(0) = 1;
    STFS(GX_FIFO, 30);
    STFS(GX_FIFO, 29);
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(31));
    STFS(GX_FIFO, 31);
    STFS(GX_FIFO, 29);
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    STFS(GX_FIFO, 31);
    STFS(GX_FIFO, 28);
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(0));
    STFS(GX_FIFO, 30);
    STFS(GX_FIFO, 28);
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
}
/* 0x80007BC0 (by use) - 544 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_07bc0(GM_CTX) {
    I2_FN(0x80007BC0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(26, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(4) = R(9);
    R(5) = 0;
    BL(0x80007BF8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 48);
        return;
    }
    R(0) = gm_u32(R(27) + 0);
    R(3) = R(26) + 8;
    gm_set_u32(sp + 16, R(0));
    R(4) = (sp + 16);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80007C2Cu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(26) + 40;
    gm_set_u32(sp + 12, R(0));
    R(4) = (sp + 12);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80007C50u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(26) + 72;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80007C74u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(26);
        R(5) = R(31);
        R(4) = 0;
        BL(0x80007CB0u, hle_fn_8016A2A0);
        R(3) = R(26);
        R(4) = 6;
        R(5) = 1;
        BL(0x80007CC0u, hle_fn_8016A0F0);
    } else {
        R(3) = R(26);
        R(4) = R(30);
        R(5) = 0;
        BL(0x80007C8Cu, hle_fn_8016A2A0);
        R(3) = R(26);
        R(4) = 7;
        R(5) = 1;
        BL(0x80007C9Cu, hle_fn_8016A0F0);
    }
    R(0) = 25;
    R(4) = R(26);
    R(5) = R(26);
    LFS(0, F_8042B0A0);
    R(7) = 0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(4) + 1920, 0);
        R(6) = R(26) + R(7);
        R(7) = R(7) + 8;
        STFS(R(4) + 1924, 0);
        STFS(R(4) + 1928, 0);
        STFS(R(5) + 320, 0);
        STFS(R(5) + 1120, 0);
        gm_set_u8(R(6) + 120, R(3));
        STFS(R(4) + 1932, 0);
        STFS(R(4) + 1936, 0);
        STFS(R(4) + 1940, 0);
        STFS(R(5) + 324, 0);
        STFS(R(5) + 1124, 0);
        gm_set_u8(R(6) + 121, R(3));
        STFS(R(4) + 1944, 0);
        STFS(R(4) + 1948, 0);
        STFS(R(4) + 1952, 0);
        STFS(R(5) + 328, 0);
        STFS(R(5) + 1128, 0);
        gm_set_u8(R(6) + 122, R(3));
        STFS(R(4) + 1956, 0);
        STFS(R(4) + 1960, 0);
        STFS(R(4) + 1964, 0);
        STFS(R(5) + 332, 0);
        STFS(R(5) + 1132, 0);
        gm_set_u8(R(6) + 123, R(3));
        STFS(R(4) + 1968, 0);
        STFS(R(4) + 1972, 0);
        STFS(R(4) + 1976, 0);
        STFS(R(5) + 336, 0);
        STFS(R(5) + 1136, 0);
        gm_set_u8(R(6) + 124, R(3));
        STFS(R(4) + 1980, 0);
        STFS(R(4) + 1984, 0);
        STFS(R(4) + 1988, 0);
        STFS(R(5) + 340, 0);
        STFS(R(5) + 1140, 0);
        gm_set_u8(R(6) + 125, R(3));
        STFS(R(4) + 1992, 0);
        STFS(R(4) + 1996, 0);
        STFS(R(4) + 2000, 0);
        STFS(R(5) + 344, 0);
        STFS(R(5) + 1144, 0);
        gm_set_u8(R(6) + 126, R(3));
        STFS(R(4) + 2004, 0);
        STFS(R(4) + 2008, 0);
        STFS(R(4) + 2012, 0);
        R(4) = R(4) + 96;
        STFS(R(5) + 348, 0);
        STFS(R(5) + 1148, 0);
        R(5) = R(5) + 32;
        gm_set_u8(R(6) + 127, R(3));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        LFS(0, F_8042B0A4);
        R(0) = 0;
        gm_set_u16(R(26) + 4720, R(0));
        R(3) = 1;
        STFS(R(26) + 104, 0);
        STFS(R(26) + 108, 0);
        break;
    }
    R(11) = (sp + 48);
}
/* 0x80007DE0 (by use) - 1632 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_07de0(GM_CTX) {
    I2_FN(0x80007DE0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 240);
    NV_R(15, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x80007E64u, GXLoadTexObj_801C74C0);
    BL(0x80007E68u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80007E74u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80007E80u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x80007E98u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80007EB0u, GXSetVtxAttrFmt_801C40B0);
    BL(0x80007EB4u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x80007EBCu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x80007EC4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80007EE0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x80007EE8u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80007EF0u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80007F08u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x80007F1Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80007F34u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80007F50u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x80007F68u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80007F84u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x80007F8Cu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x80007FA0u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    R(4) = 3;
    R(5) = 0;
    BL(0x80007FB0u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80007FC8u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(26, 0);
    gm_set_u32(sp + 48, R(26));
    R(4) = (sp + 48);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80007FECu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80007FFCu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x80008004u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000800Cu, GXSetDither_801C8F90);
    R(0) = gm_u32(R(15) + 112);
    R(4) = (sp + 44);
    gm_set_u32(sp + 44, R(0));
    R(3) = 1;
    BL(0x80008020u, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(15) + 116);
    R(4) = (sp + 40);
    gm_set_u32(sp + 40, R(0));
    R(3) = 2;
    BL(0x80008034u, GXSetTevColor_801C8430);
    BL(0x80008038u, hle_fn_80164B30);
    gm_set_u32(sp + 60, R(3));
    R(3) = (sp + 60);
    R(4) = (sp + 112);
    BL(0x80008048u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 112);
    R(4) = R(3);
    BL(0x80008054u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(15);
    STFS(sp + 124, 0);
    R(4) = (sp + 64);
    STFS(sp + 140, 0);
    STFS(sp + 156, 0);
    BL(0x80008070u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 64);
    R(4) = (sp + 112);
    R(5) = R(3);
    BL(0x80008080u, PSMTXConcat_801C0540);
    R(3) = (sp + 64);
    R(4) = 0;
    BL(0x8000808Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80008094u, GXSetCurrentMtx_801C9A60);
    LFS(30, F_8042B0B8);
    NV_R(17, R(15) + 1920);
    LFD(28, D_8042B0C0);
    NV_R(25, (sp + 22));
    LFS(29, F_8042B0B0);
    NV_R(24, (sp + 20));
    LFS(31, F_8042B0BC);
    NV_R(23, (sp + 18));
    NV_R(22, (sp + 16));
    NV_R(21, (sp + 14));
    NV_R(20, (sp + 12));
    NV_R(19, (sp + 10));
    NV_R(18, (sp + 8));
    NV_R(16, 0);
    NV_R(27, 30);
    NV_R(14, 0x43300000u);
    NV_R(28, 0xCC010000u);
    NV_R(29, 1);
    for (;;) {
        do {
            R(3) = R(16) & 0x7u;
            R(0) = gm_u8(R(15) + 4722);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 164, R(3));
            NV_R(31, gm_u32(R(15) + 112));
            gm_set_u32(sp + 160, R(14));
            NV_R(30, gm_u32(R(15) + 116));
            LFD(0, sp + 160);
            LFS(1, R(15) + 104);
            FS(2, F(0) - F(28));
            LFS(0, R(17) + 8);
            gm_set_u32(sp + 56, R(31));
            FS(2, F(29) * F(2));
            gm_set_u32(sp + 52, R(30));
            FS(1, F(1) + F(2));
            FS(27, F(0) * F(1));
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x55550000u;
                R(0) = 0x55555556u;
                R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(16)) >> 32);
                R(0) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(3) + R(0);
                R(0) = ((int32_t)R(0) * 3);
                R(0) = R(16) - R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(15) + 8;
                    R(4) = 0;
                    BL(0x800081E4u, GXLoadTexObj_801C74C0);
                    break;
                }
                if (CMPS(R(0), 1) == 0) {
                    R(3) = R(15) + 40;
                    R(4) = 0;
                    BL(0x800081FCu, GXLoadTexObj_801C74C0);
                    break;
                }
                if (CMPS(R(0), 2) != 0) break;
                R(3) = R(15) + 72;
                R(4) = 0;
                BL(0x80008214u, GXLoadTexObj_801C74C0);
                break;
            }
            if (CMPS(R(16), 10) <= 0) {
                gm_set_u8(sp + 59, R(27));
                R(4) = (sp + 36);
                LFS(27, F_8042B0B4);
                R(3) = 1;
                R(0) = gm_u32(sp + 56);
                gm_set_u8(sp + 55, R(27));
                gm_set_u32(sp + 36, R(0));
                BL(0x8000814Cu, GXSetTevColor_801C8430);
                R(0) = gm_u32(sp + 52);
                R(4) = (sp + 32);
                gm_set_u32(sp + 32, R(0));
                R(3) = 2;
                BL(0x80008160u, GXSetTevColor_801C8430);
                break;
            }
            if (CMPS(R(16), 11) != 0) {
                if (CMPS(R(16), 190) < 0) break;
                FS(27, F(27) * F(30));
                R(3) = R(15) + 72;
                R(4) = 0;
                BL(0x800081B4u, GXLoadTexObj_801C74C0);
                break;
            }
            R(3) = R(15) + 40;
            R(4) = 0;
            BL(0x80008178u, GXLoadTexObj_801C74C0);
            gm_set_u32(sp + 28, R(31));
            R(4) = (sp + 28);
            R(3) = 1;
            BL(0x80008188u, GXSetTevColor_801C8430);
            gm_set_u32(sp + 24, R(30));
            R(4) = (sp + 24);
            R(3) = 2;
            BL(0x80008198u, GXSetTevColor_801C8430);
        } while (0);
        LFS(22, F_8042B09C);
        LFS(26, F_8042B098);
        FMR(25, 22);
        FMR(21, 26);
        FMR(20, 22);
        FMR(24, 26);
        FMR(23, 26);
        FMR(1, 22);
        if (CMPS(R(16), 10) > 0) {
            R(0) = gm_s16(R(15) + 4720);
            gm_set_u16(sp + 22, R(0));
            psq_l(ctx, base, 0, R(25) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80008250u, hle_SinFIdx__Q24nw4r4mathFf);
            R(0) = gm_s16(R(15) + 4720);
            FMR(22, 1);
            gm_set_u16(sp + 20, R(0));
            psq_l(ctx, base, 0, R(24) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80008268u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(26, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 18, R(0));
            psq_l(ctx, base, 0, R(23) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80008284u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(21, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 16, R(0));
            psq_l(ctx, base, 0, R(22) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800082A0u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(24, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 14, R(0));
            psq_l(ctx, base, 0, R(21) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800082C0u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(23, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 12, R(0));
            psq_l(ctx, base, 0, R(20) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800082E0u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(25, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 10, R(0));
            psq_l(ctx, base, 0, R(19) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80008300u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(15) + 4720);
            FMR(20, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 8, R(0));
            psq_l(ctx, base, 0, R(18) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80008320u, hle_CosFIdx__Q24nw4r4mathFf);
        }
        FS(10, F(27) * F(22));
        LFS(9, R(17) + 0);
        FS(7, F(27) * F(20));
        LFS(4, R(17) + 4);
        FS(8, F(27) * F(21));
        R(3) = 128;
        FS(6, F(27) * F(23));
        R(4) = 0;
        FS(3, F(27) * F(25));
        R(5) = 4;
        FS(5, F(27) * F(26));
        FS(2, F(27) * F(24));
        FS(0, F(27) * F(1));
        FS(20, F(9) + F(10));
        FS(21, F(9) + F(8));
        FS(22, F(9) + F(7));
        FS(23, F(9) + F(6));
        FS(24, F(4) + F(5));
        FS(25, F(4) + F(3));
        FS(26, F(4) + F(2));
        FS(27, F(4) + F(0));
        BL(0x80008378u, GXBegin_801C5570);
        STFS(R(28) + -32768, 20);
        NV_R(16, R(16) + 1);
        NV_R(17, R(17) + 12);
        STFS(R(28) + -32768, 24);
        gm_set_u8(R(28) + -32768, R(26));
        gm_set_u8(R(28) + -32768, R(26));
        STFS(R(28) + -32768, 21);
        STFS(R(28) + -32768, 26);
        gm_set_u8(R(28) + -32768, R(29));
        gm_set_u8(R(28) + -32768, R(26));
        STFS(R(28) + -32768, 23);
        STFS(R(28) + -32768, 25);
        gm_set_u8(R(28) + -32768, R(29));
        gm_set_u8(R(28) + -32768, R(29));
        STFS(R(28) + -32768, 22);
        STFS(R(28) + -32768, 27);
        gm_set_u8(R(28) + -32768, R(26));
        gm_set_u8(R(28) + -32768, R(29));
        if (CMPS(R(16), 200) < 0) {
            GM_LOOP();
            continue;
        }
        R(11) = (sp + 240);
        return;
    }
}
/* 0x80008440 (by use) - 632 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_08440(GM_CTX) {
    I2_FN(0x80008440u); gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    BL(0x80008478u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(28) + 8;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x800084ACu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x800084E8u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x800084F8u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x800084C4u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x800084D4u, hle_fn_8016A0F0);
    }
    R(0) = 18;
    R(4) = R(28);
    R(5) = R(28);
    LFS(0, F_8042B0A0);
    R(7) = 0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(4) + 1408, 0);
        R(6) = R(28) + R(7);
        R(7) = R(7) + 8;
        STFS(R(4) + 1412, 0);
        STFS(R(4) + 1416, 0);
        STFS(R(5) + 808, 0);
        STFS(R(5) + 208, 0);
        gm_set_u8(R(6) + 56, R(3));
        STFS(R(4) + 1420, 0);
        STFS(R(4) + 1424, 0);
        STFS(R(4) + 1428, 0);
        STFS(R(5) + 812, 0);
        STFS(R(5) + 212, 0);
        gm_set_u8(R(6) + 57, R(3));
        STFS(R(4) + 1432, 0);
        STFS(R(4) + 1436, 0);
        STFS(R(4) + 1440, 0);
        STFS(R(5) + 816, 0);
        STFS(R(5) + 216, 0);
        gm_set_u8(R(6) + 58, R(3));
        STFS(R(4) + 1444, 0);
        STFS(R(4) + 1448, 0);
        STFS(R(4) + 1452, 0);
        STFS(R(5) + 820, 0);
        STFS(R(5) + 220, 0);
        gm_set_u8(R(6) + 59, R(3));
        STFS(R(4) + 1456, 0);
        STFS(R(4) + 1460, 0);
        STFS(R(4) + 1464, 0);
        STFS(R(5) + 824, 0);
        STFS(R(5) + 224, 0);
        gm_set_u8(R(6) + 60, R(3));
        STFS(R(4) + 1468, 0);
        STFS(R(4) + 1472, 0);
        STFS(R(4) + 1476, 0);
        STFS(R(5) + 828, 0);
        STFS(R(5) + 228, 0);
        gm_set_u8(R(6) + 61, R(3));
        STFS(R(4) + 1480, 0);
        STFS(R(4) + 1484, 0);
        STFS(R(4) + 1488, 0);
        STFS(R(5) + 832, 0);
        STFS(R(5) + 232, 0);
        gm_set_u8(R(6) + 62, R(3));
        STFS(R(4) + 1492, 0);
        STFS(R(4) + 1496, 0);
        STFS(R(4) + 1500, 0);
        R(4) = R(4) + 96;
        STFS(R(5) + 836, 0);
        STFS(R(5) + 236, 0);
        R(5) = R(5) + 32;
        gm_set_u8(R(6) + 63, R(3));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        R(0) = ((int32_t)R(7) * 12);
        R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        LFS(0, F_8042B0A0);
        R(4) = R(28) + R(7);
        R(5) = R(28) + R(3);
        R(6) = R(28) + R(0);
        STFS(R(6) + 1408, 0);
        R(0) = 0;
        R(3) = 1;
        STFS(R(6) + 1412, 0);
        STFS(R(6) + 1416, 0);
        STFS(R(5) + 808, 0);
        STFS(R(5) + 208, 0);
        gm_set_u8(R(4) + 56, R(0));
        STFS(R(6) + 1420, 0);
        STFS(R(6) + 1424, 0);
        STFS(R(6) + 1428, 0);
        STFS(R(5) + 812, 0);
        STFS(R(5) + 212, 0);
        gm_set_u8(R(4) + 57, R(0));
        STFS(R(6) + 1432, 0);
        STFS(R(6) + 1436, 0);
        STFS(R(6) + 1440, 0);
        STFS(R(5) + 816, 0);
        STFS(R(5) + 216, 0);
        gm_set_u8(R(4) + 58, R(0));
        STFS(R(6) + 1444, 0);
        STFS(R(6) + 1448, 0);
        STFS(R(6) + 1452, 0);
        STFS(R(5) + 820, 0);
        STFS(R(5) + 220, 0);
        gm_set_u8(R(4) + 59, R(0));
        STFS(R(6) + 1456, 0);
        STFS(R(6) + 1460, 0);
        STFS(R(6) + 1464, 0);
        STFS(R(5) + 824, 0);
        STFS(R(5) + 224, 0);
        gm_set_u8(R(4) + 60, R(0));
        STFS(R(6) + 1468, 0);
        STFS(R(6) + 1472, 0);
        STFS(R(6) + 1476, 0);
        STFS(R(5) + 828, 0);
        STFS(R(5) + 228, 0);
        gm_set_u8(R(4) + 61, R(0));
        break;
    }
}
/* 0x800086C0 (by use) - 936 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_086c0(GM_CTX) {
    I2_FN(0x800086C0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 160);
    NV_R(25, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000871Cu, GXLoadTexObj_801C74C0);
    BL(0x80008720u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000872Cu, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80008738u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x80008750u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80008768u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000876Cu, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x80008774u, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000877Cu, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80008798u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x800087A0u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x800087A8u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x800087C0u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x800087D4u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x800087ECu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80008808u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x80008820u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000883Cu, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x80008844u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x80008858u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    R(4) = 3;
    R(5) = 0;
    BL(0x80008868u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80008880u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(28, 0);
    gm_set_u32(sp + 16, R(28));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800088A4u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x800088B4u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x800088BCu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x800088C4u, GXSetDither_801C8F90);
    R(0) = gm_u32(R(25) + 48);
    R(4) = (sp + 12);
    gm_set_u32(sp + 12, R(0));
    R(3) = 1;
    BL(0x800088D8u, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(25) + 52);
    R(4) = (sp + 8);
    gm_set_u32(sp + 8, R(0));
    R(3) = 2;
    BL(0x800088ECu, GXSetTevColor_801C8430);
    BL(0x800088F0u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x80008900u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 72);
    R(4) = R(3);
    BL(0x8000890Cu, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(25);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x80008928u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x80008938u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x80008944u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000894Cu, GXSetCurrentMtx_801C9A60);
    LFD(29, D_8042B0C0);
    NV_R(27, R(25) + 1408);
    LFS(30, F_8042B0B0);
    NV_R(26, 0);
    LFS(31, F_8042B0A4);
    NV_R(29, 0x43300000u);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = R(26) & 0x7u;
        gm_set_u32(sp + 120, R(29));
        R(0) = R(0) ^ 0x80000000u;
        LFS(3, R(27) + 8);
        gm_set_u32(sp + 124, R(0));
        R(3) = 128;
        LFS(2, R(25) + 208);
        R(4) = 0;
        LFD(0, sp + 120);
        R(5) = 4;
        LFS(1, R(27) + 0);
        FS(4, F(0) - F(29));
        LFS(0, R(27) + 4);
        FS(4, F(30) * F(4));
        FS(4, F(31) + F(4));
        FS(3, F(4) * F(3));
        FS(2, F(3) * F(2));
        FS(28, F(1) + F(2));
        FS(27, F(1) - F(2));
        FS(26, F(0) + F(2));
        FS(25, F(0) - F(2));
        BL(0x800089C4u, GXBegin_801C5570);
        STFS(R(30) + -32768, 27);
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 12);
        STFS(R(30) + -32768, 26);
        NV_R(25, R(25) + 4);
        gm_set_u8(R(30) + -32768, R(28));
        gm_set_u8(R(30) + -32768, R(28));
        STFS(R(30) + -32768, 28);
        STFS(R(30) + -32768, 26);
        gm_set_u8(R(30) + -32768, R(31));
        gm_set_u8(R(30) + -32768, R(28));
        STFS(R(30) + -32768, 28);
        STFS(R(30) + -32768, 25);
        gm_set_u8(R(30) + -32768, R(31));
        gm_set_u8(R(30) + -32768, R(31));
        STFS(R(30) + -32768, 27);
        STFS(R(30) + -32768, 25);
        gm_set_u8(R(30) + -32768, R(28));
        gm_set_u8(R(30) + -32768, R(31));
        if (CMPS(R(26), 150) < 0) {
            GM_LOOP();
            continue;
        }
        R(11) = (sp + 160);
        return;
    }
}
/* 0x80008A70 (by use) - 476 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_08a70(GM_CTX) {
    I2_FN(0x80008A70u); gptr sp = gm_frame_sp;
    R(11) = (sp + 64);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(7));
    NV_R(28, R(8));
    R(4) = R(9);
    R(5) = 0;
    BL(0x80008AA8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 64);
        return;
    }
    R(0) = gm_u32(R(26) + 0);
    R(3) = R(31) + 12;
    gm_set_u32(sp + 24, R(0));
    R(4) = (sp + 24);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80008ADCu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(27) + 0);
    R(3) = R(31) + 44;
    gm_set_u32(sp + 20, R(0));
    R(4) = (sp + 20);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80008B00u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(30) + 0);
    R(3) = R(31) + 76;
    gm_set_u32(sp + 16, R(0));
    R(4) = (sp + 16);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80008B24u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(29), 0) < 0) {
        R(3) = R(31);
        R(5) = R(28);
        R(4) = 0;
        BL(0x80008B60u, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 6;
        R(5) = 1;
        BL(0x80008B70u, hle_fn_8016A0F0);
    } else {
        R(3) = R(31);
        R(4) = R(29);
        R(5) = 0;
        BL(0x80008B3Cu, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 7;
        R(5) = 1;
        BL(0x80008B4Cu, hle_fn_8016A0F0);
    }
    R(0) = 500;
    R(12) = R(31);
    NV_R(30, R(31));
    NV_R(29, R(31));
    NV_R(28, R(31));
    R(3) = gm_u32(D_8042B0C8);
    LFS(0, F_8042B0A0);
    R(11) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(12) + 16108, 0);
        STFS(R(12) + 16112, 0);
        STFS(R(12) + 16116, 0);
        STFS(R(12) + 22108, 0);
        STFS(R(12) + 22112, 0);
        STFS(R(12) + 22116, 0);
        R(12) = R(12) + 12;
        STFS(R(30) + 12108, 0);
        gm_set_u32(sp + 12, R(3));
        STFS(R(30) + 14108, 0);
        R(10) = gm_u8(sp + 12);
        gm_set_u32(R(30) + 10108, R(11));
        R(9) = gm_u8(sp + 13);
        gm_set_u32(R(30) + 4108, R(11));
        R(8) = gm_u8(sp + 14);
        gm_set_u32(sp + 8, R(3));
        R(7) = gm_u8(sp + 15);
        gm_set_u16(R(29) + 28108, R(11));
        R(6) = gm_u8(sp + 8);
        gm_set_u16(R(29) + 29108, R(11));
        NV_R(29, R(29) + 2);
        R(5) = gm_u8(sp + 9);
        STFS(R(28) + 108, 0);
        R(4) = gm_u8(sp + 10);
        STFS(R(28) + 112, 0);
        NV_R(28, R(28) + 8);
        R(0) = gm_u8(sp + 11);
        gm_set_u8(R(30) + 6108, R(10));
        gm_set_u8(R(30) + 6109, R(9));
        gm_set_u8(R(30) + 6110, R(8));
        gm_set_u8(R(30) + 6111, R(7));
        gm_set_u8(R(30) + 8108, R(6));
        gm_set_u8(R(30) + 8109, R(5));
        gm_set_u8(R(30) + 8110, R(4));
        gm_set_u8(R(30) + 8111, R(0));
        NV_R(30, R(30) + 4);
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        R(0) = 500;
        gm_set_u32(R(31) + 8, R(0));
        R(3) = 1;
        break;
    }
    R(11) = (sp + 64);
}
/* 0x80008C50 (by use) - 1480 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_08c50(GM_CTX) {
    I2_FN(0x80008C50u); gptr sp = gm_frame_sp;
    R(11) = (sp + 224);
    NV_R(15, R(3));
    R(4) = 0;
    R(3) = R(3) + 12;
    BL(0x80008CBCu, GXLoadTexObj_801C74C0);
    R(3) = R(15) + 44;
    R(4) = 1;
    BL(0x80008CC8u, GXLoadTexObj_801C74C0);
    R(3) = R(15) + 76;
    R(4) = 2;
    BL(0x80008CD4u, GXLoadTexObj_801C74C0);
    BL(0x80008CD8u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80008CE4u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80008CF0u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x80008D08u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80008D20u, GXSetVtxAttrFmt_801C40B0);
    BL(0x80008D24u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x80008D2Cu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x80008D34u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80008D50u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x80008D58u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80008D60u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80008D78u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x80008D8Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80008DA4u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80008DC0u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x80008DD8u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80008DF4u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x80008DFCu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x80008E10u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x80008E20u, GXSetZMode_801C8E70);
    R(3) = 1;
    BL(0x80008E28u, GXSetClipMode_801C9D60);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80008E40u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(29, 0);
    gm_set_u32(sp + 32, R(29));
    R(4) = (sp + 32);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80008E64u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80008E74u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x80008E7Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80008E84u, GXSetDither_801C8F90);
    BL(0x80008E88u, hle_fn_80164B30);
    gm_set_u32(sp + 36, R(3));
    R(3) = (sp + 36);
    R(4) = (sp + 104);
    BL(0x80008E98u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 104);
    R(4) = R(3);
    BL(0x80008EA4u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(15);
    STFS(sp + 116, 0);
    R(4) = (sp + 56);
    STFS(sp + 132, 0);
    STFS(sp + 148, 0);
    BL(0x80008EC0u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 56);
    R(4) = (sp + 104);
    R(5) = R(3);
    BL(0x80008ED0u, PSMTXConcat_801C0540);
    R(3) = (sp + 56);
    R(4) = 0;
    BL(0x80008EDCu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80008EE4u, GXSetCurrentMtx_801C9A60);
    LFS(31, F_8042B0BC);
    NV_R(21, R(15));
    NV_R(18, R(15));
    NV_R(17, R(15));
    NV_R(20, R(15) + 22108);
    NV_R(19, R(15) + 16108);
    NV_R(14, (sp + 22));
    NV_R(28, (sp + 20));
    NV_R(27, (sp + 18));
    NV_R(26, (sp + 16));
    NV_R(25, (sp + 14));
    NV_R(24, (sp + 12));
    NV_R(23, (sp + 10));
    NV_R(22, (sp + 8));
    NV_R(16, 0);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = gm_u32(R(15) + 8);
        if (CMPS(R(16), R(0)) >= 0) {
            R(3) = 0;
            BL(0x800091B8u, GXSetClipMode_801C9D60);
            R(11) = (sp + 224);
            return;
        }
        GM_LOOP();
        R(0) = gm_u8(R(21) + 6111);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x55550000u;
            R(0) = 0x55555556u;
            R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(16)) >> 32);
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(3) + R(0);
            R(0) = ((int32_t)R(0) * 3);
            R(0) = R(16) - R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 0;
                R(6) = 4;
                BL(0x80008F6Cu, GXSetTevOrder_801C8790);
            } else if (CMPS(R(0), 1) == 0) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 1;
                R(6) = 4;
                BL(0x80008F8Cu, GXSetTevOrder_801C8790);
            } else if (CMPS(R(0), 2) == 0) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 2;
                R(6) = 4;
                BL(0x80008FACu, GXSetTevOrder_801C8790);
            }
            LFS(1, R(19) + 8);
            R(4) = (sp + 28);
            LFS(0, R(20) + 8);
            R(3) = 1;
            LFS(3, R(19) + 4);
            FS(4, F(1) + F(0));
            LFS(2, R(20) + 4);
            LFS(1, R(19) + 0);
            LFS(0, R(20) + 0);
            FS(2, F(3) + F(2));
            LFS(30, R(18) + 108);
            FS(0, F(1) + F(0));
            R(0) = gm_u32(R(21) + 6108);
            STFS(sp + 44, 2);
            STFS(sp + 40, 0);
            STFS(sp + 48, 4);
            gm_set_u32(sp + 28, R(0));
            BL(0x80008FF4u, GXSetTevColor_801C8430);
            R(0) = gm_u32(R(21) + 8108);
            R(4) = (sp + 24);
            gm_set_u32(sp + 24, R(0));
            R(3) = 2;
            BL(0x80009008u, GXSetTevColor_801C8430);
            R(3) = 0;
            BL(0x80009010u, GXSetCurrentMtx_801C9A60);
            R(0) = gm_s16(R(17) + 29108);
            gm_set_u16(sp + 22, R(0));
            psq_l(ctx, base, 0, R(14) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80009024u, hle_SinFIdx__Q24nw4r4mathFf);
            R(0) = gm_s16(R(17) + 29108);
            FMR(23, 1);
            gm_set_u16(sp + 20, R(0));
            psq_l(ctx, base, 0, R(28) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x8000903Cu, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(24, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 18, R(0));
            psq_l(ctx, base, 0, R(27) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80009058u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(25, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 16, R(0));
            psq_l(ctx, base, 0, R(26) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80009074u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(26, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 14, R(0));
            psq_l(ctx, base, 0, R(25) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80009094u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(27, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 12, R(0));
            psq_l(ctx, base, 0, R(24) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800090B4u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(28, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 10, R(0));
            psq_l(ctx, base, 0, R(23) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800090D4u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 29108);
            FMR(29, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 8, R(0));
            psq_l(ctx, base, 0, R(22) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800090F4u, hle_CosFIdx__Q24nw4r4mathFf);
            FS(10, F(30) * F(23));
            LFS(9, sp + 40);
            FS(8, F(30) * F(25));
            LFS(4, sp + 44);
            FS(7, F(30) * F(29));
            R(3) = 128;
            FS(5, F(30) * F(24));
            R(4) = 0;
            FS(6, F(30) * F(27));
            R(5) = 4;
            FS(2, F(30) * F(26));
            FS(3, F(30) * F(28));
            FS(0, F(30) * F(1));
            FS(23, F(9) + F(10));
            FS(24, F(9) + F(8));
            FS(25, F(9) + F(7));
            FS(26, F(9) + F(6));
            FS(27, F(4) + F(5));
            FS(28, F(4) + F(3));
            FS(29, F(4) + F(2));
            FS(30, F(4) + F(0));
            BL(0x8000914Cu, GXBegin_801C5570);
            STFS(R(30) + -32768, 23);
            STFS(R(30) + -32768, 27);
            gm_set_u8(R(30) + -32768, R(29));
            gm_set_u8(R(30) + -32768, R(29));
            STFS(R(30) + -32768, 24);
            STFS(R(30) + -32768, 29);
            gm_set_u8(R(30) + -32768, R(31));
            gm_set_u8(R(30) + -32768, R(29));
            STFS(R(30) + -32768, 26);
            STFS(R(30) + -32768, 28);
            gm_set_u8(R(30) + -32768, R(31));
            gm_set_u8(R(30) + -32768, R(31));
            STFS(R(30) + -32768, 25);
            STFS(R(30) + -32768, 30);
            gm_set_u8(R(30) + -32768, R(29));
            gm_set_u8(R(30) + -32768, R(31));
        }
        NV_R(21, R(21) + 4);
        NV_R(20, R(20) + 12);
        NV_R(19, R(19) + 12);
        NV_R(18, R(18) + 8);
        NV_R(17, R(17) + 2);
        NV_R(16, R(16) + 1);
    }
}
/* 0x80009220 (by use) - 476 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_09220(GM_CTX) {
    I2_FN(0x80009220u); gptr sp = gm_frame_sp;
    R(11) = (sp + 64);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(7));
    NV_R(28, R(8));
    R(4) = R(9);
    R(5) = 0;
    BL(0x80009258u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 64);
        return;
    }
    R(0) = gm_u32(R(26) + 0);
    R(3) = R(31) + 12;
    gm_set_u32(sp + 24, R(0));
    R(4) = (sp + 24);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000928Cu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(27) + 0);
    R(3) = R(31) + 44;
    gm_set_u32(sp + 20, R(0));
    R(4) = (sp + 20);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x800092B0u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(30) + 0);
    R(3) = R(31) + 76;
    gm_set_u32(sp + 16, R(0));
    R(4) = (sp + 16);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x800092D4u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(29), 0) < 0) {
        R(3) = R(31);
        R(5) = R(28);
        R(4) = 0;
        BL(0x80009310u, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 6;
        R(5) = 1;
        BL(0x80009320u, hle_fn_8016A0F0);
    } else {
        R(3) = R(31);
        R(4) = R(29);
        R(5) = 0;
        BL(0x800092ECu, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 7;
        R(5) = 1;
        BL(0x800092FCu, hle_fn_8016A0F0);
    }
    R(0) = 75;
    R(12) = R(31);
    NV_R(30, R(31));
    NV_R(29, R(31));
    NV_R(28, R(31));
    R(3) = gm_u32(D_8042B0CC);
    LFS(0, F_8042B0A0);
    R(11) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(12) + 2508, 0);
        STFS(R(12) + 2512, 0);
        STFS(R(12) + 2516, 0);
        STFS(R(12) + 3408, 0);
        STFS(R(12) + 3412, 0);
        STFS(R(12) + 3416, 0);
        R(12) = R(12) + 12;
        STFS(R(30) + 1908, 0);
        gm_set_u32(sp + 12, R(3));
        STFS(R(30) + 2208, 0);
        R(10) = gm_u8(sp + 12);
        gm_set_u32(R(30) + 1608, R(11));
        R(9) = gm_u8(sp + 13);
        gm_set_u32(R(30) + 708, R(11));
        R(8) = gm_u8(sp + 14);
        gm_set_u32(sp + 8, R(3));
        R(7) = gm_u8(sp + 15);
        gm_set_u16(R(29) + 4308, R(11));
        R(6) = gm_u8(sp + 8);
        gm_set_u16(R(29) + 4458, R(11));
        NV_R(29, R(29) + 2);
        R(5) = gm_u8(sp + 9);
        STFS(R(28) + 108, 0);
        R(4) = gm_u8(sp + 10);
        STFS(R(28) + 112, 0);
        NV_R(28, R(28) + 8);
        R(0) = gm_u8(sp + 11);
        gm_set_u8(R(30) + 1008, R(10));
        gm_set_u8(R(30) + 1009, R(9));
        gm_set_u8(R(30) + 1010, R(8));
        gm_set_u8(R(30) + 1011, R(7));
        gm_set_u8(R(30) + 1308, R(6));
        gm_set_u8(R(30) + 1309, R(5));
        gm_set_u8(R(30) + 1310, R(4));
        gm_set_u8(R(30) + 1311, R(0));
        NV_R(30, R(30) + 4);
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        R(0) = 75;
        gm_set_u32(R(31) + 8, R(0));
        R(3) = 1;
        break;
    }
    R(11) = (sp + 64);
}
/* 0x80009400 (by use) - 1488 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_09400(GM_CTX) {
    I2_FN(0x80009400u); gptr sp = gm_frame_sp;
    R(11) = (sp + 224);
    NV_R(15, R(3));
    R(4) = 0;
    R(3) = R(3) + 12;
    BL(0x8000946Cu, GXLoadTexObj_801C74C0);
    R(3) = R(15) + 44;
    R(4) = 1;
    BL(0x80009478u, GXLoadTexObj_801C74C0);
    R(3) = R(15) + 76;
    R(4) = 2;
    BL(0x80009484u, GXLoadTexObj_801C74C0);
    BL(0x80009488u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80009494u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x800094A0u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x800094B8u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x800094D0u, GXSetVtxAttrFmt_801C40B0);
    BL(0x800094D4u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x800094DCu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x800094E4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80009500u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x80009508u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80009510u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80009528u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000953Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80009554u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80009570u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x80009588u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x800095A4u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x800095ACu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 3;
    BL(0x800095C0u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x800095D0u, GXSetZMode_801C8E70);
    R(3) = 1;
    BL(0x800095D8u, GXSetClipMode_801C9D60);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x800095F0u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(29, 0);
    gm_set_u32(sp + 32, R(29));
    R(4) = (sp + 32);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80009614u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80009624u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000962Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80009634u, GXSetDither_801C8F90);
    BL(0x80009638u, hle_fn_80164B30);
    gm_set_u32(sp + 36, R(3));
    R(3) = (sp + 36);
    R(4) = (sp + 104);
    BL(0x80009648u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 104);
    R(4) = R(3);
    BL(0x80009654u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(15);
    STFS(sp + 116, 0);
    R(4) = (sp + 56);
    STFS(sp + 132, 0);
    STFS(sp + 148, 0);
    BL(0x80009670u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 56);
    R(4) = (sp + 104);
    R(5) = R(3);
    BL(0x80009680u, PSMTXConcat_801C0540);
    R(3) = (sp + 56);
    R(4) = 0;
    BL(0x8000968Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80009694u, GXSetCurrentMtx_801C9A60);
    LFS(31, F_8042B0BC);
    NV_R(21, R(15));
    NV_R(18, R(15));
    NV_R(17, R(15));
    NV_R(20, R(15) + 3408);
    NV_R(19, R(15) + 2508);
    NV_R(14, (sp + 22));
    NV_R(28, (sp + 20));
    NV_R(27, (sp + 18));
    NV_R(26, (sp + 16));
    NV_R(25, (sp + 14));
    NV_R(24, (sp + 12));
    NV_R(23, (sp + 10));
    NV_R(22, (sp + 8));
    NV_R(16, 0);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = gm_u32(R(15) + 8);
        if (CMPS(R(16), R(0)) >= 0) {
            R(3) = 0;
            BL(0x80009970u, GXSetClipMode_801C9D60);
            R(11) = (sp + 224);
            return;
        }
        GM_LOOP();
        R(0) = gm_u8(R(21) + 1011);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x55550000u;
            R(0) = 0x55555556u;
            R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(16)) >> 32);
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(3) + R(0);
            R(0) = ((int32_t)R(0) * 3);
            R(0) = R(16) - R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 0;
                R(6) = 4;
                BL(0x8000971Cu, GXSetTevOrder_801C8790);
            } else if (CMPS(R(0), 1) == 0) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 1;
                R(6) = 4;
                BL(0x8000973Cu, GXSetTevOrder_801C8790);
            } else if (CMPS(R(0), 2) == 0) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 2;
                R(6) = 4;
                BL(0x8000975Cu, GXSetTevOrder_801C8790);
            }
            LFS(3, R(19) + 8);
            R(4) = (sp + 28);
            LFS(2, R(20) + 8);
            R(3) = 1;
            LFS(1, R(19) + 4);
            FS(4, F(3) + F(2));
            LFS(0, R(20) + 4);
            LFS(3, R(19) + 0);
            FS(5, F(1) + F(0));
            LFS(2, R(20) + 0);
            LFS(1, R(18) + 108);
            LFS(0, R(18) + 112);
            FS(2, F(3) + F(2));
            R(0) = gm_u32(R(21) + 1008);
            FS(30, F(1) + F(0));
            STFS(sp + 40, 2);
            STFS(sp + 44, 5);
            STFS(sp + 48, 4);
            gm_set_u32(sp + 28, R(0));
            BL(0x800097ACu, GXSetTevColor_801C8430);
            R(0) = gm_u32(R(21) + 1308);
            R(4) = (sp + 24);
            gm_set_u32(sp + 24, R(0));
            R(3) = 2;
            BL(0x800097C0u, GXSetTevColor_801C8430);
            R(3) = 0;
            BL(0x800097C8u, GXSetCurrentMtx_801C9A60);
            R(0) = gm_s16(R(17) + 4458);
            gm_set_u16(sp + 22, R(0));
            psq_l(ctx, base, 0, R(14) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800097DCu, hle_SinFIdx__Q24nw4r4mathFf);
            R(0) = gm_s16(R(17) + 4458);
            FMR(23, 1);
            gm_set_u16(sp + 20, R(0));
            psq_l(ctx, base, 0, R(28) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800097F4u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(24, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 18, R(0));
            psq_l(ctx, base, 0, R(27) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x80009810u, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(25, 1);
            R(0) = R(3) + 16384;
            gm_set_u16(sp + 16, R(0));
            psq_l(ctx, base, 0, R(26) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x8000982Cu, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(26, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 14, R(0));
            psq_l(ctx, base, 0, R(25) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x8000984Cu, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(27, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -32768;
            gm_set_u16(sp + 12, R(0));
            psq_l(ctx, base, 0, R(24) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x8000986Cu, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(28, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 10, R(0));
            psq_l(ctx, base, 0, R(23) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x8000988Cu, hle_SinFIdx__Q24nw4r4mathFf);
            R(3) = gm_s16(R(17) + 4458);
            FMR(29, 1);
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) + -16384;
            gm_set_u16(sp + 8, R(0));
            psq_l(ctx, base, 0, R(22) + 0, 1, 3);
            FS(1, F(31) * F(0));
            BL(0x800098ACu, hle_CosFIdx__Q24nw4r4mathFf);
            FS(10, F(30) * F(23));
            LFS(9, sp + 40);
            FS(8, F(30) * F(25));
            LFS(4, sp + 44);
            FS(7, F(30) * F(29));
            R(3) = 128;
            FS(5, F(30) * F(24));
            R(4) = 0;
            FS(6, F(30) * F(27));
            R(5) = 4;
            FS(2, F(30) * F(26));
            FS(3, F(30) * F(28));
            FS(0, F(30) * F(1));
            FS(23, F(9) + F(10));
            FS(24, F(9) + F(8));
            FS(25, F(9) + F(7));
            FS(26, F(9) + F(6));
            FS(27, F(4) + F(5));
            FS(28, F(4) + F(3));
            FS(29, F(4) + F(2));
            FS(30, F(4) + F(0));
            BL(0x80009904u, GXBegin_801C5570);
            STFS(R(30) + -32768, 23);
            STFS(R(30) + -32768, 27);
            gm_set_u8(R(30) + -32768, R(29));
            gm_set_u8(R(30) + -32768, R(29));
            STFS(R(30) + -32768, 24);
            STFS(R(30) + -32768, 29);
            gm_set_u8(R(30) + -32768, R(31));
            gm_set_u8(R(30) + -32768, R(29));
            STFS(R(30) + -32768, 26);
            STFS(R(30) + -32768, 28);
            gm_set_u8(R(30) + -32768, R(31));
            gm_set_u8(R(30) + -32768, R(31));
            STFS(R(30) + -32768, 25);
            STFS(R(30) + -32768, 30);
            gm_set_u8(R(30) + -32768, R(29));
            gm_set_u8(R(30) + -32768, R(31));
        }
        NV_R(21, R(21) + 4);
        NV_R(20, R(20) + 12);
        NV_R(19, R(19) + 12);
        NV_R(18, R(18) + 8);
        NV_R(17, R(17) + 2);
        NV_R(16, R(16) + 1);
    }
}
/* 0x800099D0 (by use) - 504 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_099d0(GM_CTX) {
    I2_FN(0x800099D0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    NV_R(28, R(4));
    NV_R(27, R(5));
    NV_R(31, R(3));
    NV_R(26, R(6));
    R(4) = R(7);
    R(5) = 0;
    BL(0x80009A00u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 48);
        return;
    }
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(31) + 8;
    gm_set_u32(sp + 16, R(0));
    R(4) = (sp + 16);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x80009A34u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(27), 0) < 0) {
        R(3) = R(31);
        R(5) = R(26);
        R(4) = 0;
        BL(0x80009A70u, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 6;
        R(5) = 1;
        BL(0x80009A80u, hle_fn_8016A0F0);
    } else {
        R(3) = R(31);
        R(4) = R(27);
        R(5) = 0;
        BL(0x80009A4Cu, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 7;
        R(5) = 1;
        BL(0x80009A5Cu, hle_fn_8016A0F0);
    }
    R(0) = 250;
    NV_R(30, R(31));
    NV_R(29, R(31));
    NV_R(28, R(31));
    NV_R(27, R(31));
    R(3) = gm_u32(D_8042B0D0);
    LFS(0, F_8042B0A0);
    NV_R(26, 0);
    R(12) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(30) + 18040, 0);
        R(4) = R(31) + R(26);
        NV_R(26, R(26) + 1);
        STFS(R(30) + 18044, 0);
        STFS(R(30) + 18048, 0);
        STFS(R(29) + 16040, 0);
        gm_set_u32(R(29) + 14040, R(12));
        gm_set_u32(sp + 12, R(3));
        gm_set_u32(R(29) + 8040, R(12));
        R(11) = gm_u8(sp + 12);
        gm_set_u16(R(28) + 24040, R(12));
        R(10) = gm_u8(sp + 13);
        STFS(R(27) + 4040, 0);
        R(9) = gm_u8(sp + 14);
        gm_set_u32(sp + 8, R(3));
        R(8) = gm_u8(sp + 15);
        STFS(R(27) + 4044, 0);
        R(7) = gm_u8(sp + 8);
        gm_set_u8(R(29) + 10040, R(11));
        R(6) = gm_u8(sp + 9);
        gm_set_u8(R(29) + 10041, R(10));
        R(5) = gm_u8(sp + 10);
        gm_set_u8(R(29) + 10042, R(9));
        R(0) = gm_u8(sp + 11);
        gm_set_u8(R(29) + 10043, R(8));
        gm_set_u8(R(29) + 12040, R(7));
        gm_set_u8(R(29) + 12041, R(6));
        gm_set_u8(R(29) + 12042, R(5));
        gm_set_u8(R(29) + 12043, R(0));
        gm_set_u8(R(4) + 25040, R(12));
        R(4) = R(31) + R(26);
        NV_R(26, R(26) + 1);
        gm_set_u32(sp + 12, R(3));
        STFS(R(30) + 18052, 0);
        R(11) = gm_u8(sp + 12);
        STFS(R(30) + 18056, 0);
        R(10) = gm_u8(sp + 13);
        STFS(R(30) + 18060, 0);
        NV_R(30, R(30) + 24);
        R(9) = gm_u8(sp + 14);
        gm_set_u32(sp + 8, R(3));
        R(8) = gm_u8(sp + 15);
        STFS(R(29) + 16044, 0);
        R(7) = gm_u8(sp + 8);
        gm_set_u32(R(29) + 14044, R(12));
        R(6) = gm_u8(sp + 9);
        gm_set_u32(R(29) + 8044, R(12));
        R(5) = gm_u8(sp + 10);
        gm_set_u16(R(28) + 24042, R(12));
        NV_R(28, R(28) + 4);
        R(0) = gm_u8(sp + 11);
        STFS(R(27) + 4048, 0);
        STFS(R(27) + 4052, 0);
        NV_R(27, R(27) + 16);
        gm_set_u8(R(29) + 10044, R(11));
        gm_set_u8(R(29) + 10045, R(10));
        gm_set_u8(R(29) + 10046, R(9));
        gm_set_u8(R(29) + 10047, R(8));
        gm_set_u8(R(29) + 12044, R(7));
        gm_set_u8(R(29) + 12045, R(6));
        gm_set_u8(R(29) + 12046, R(5));
        gm_set_u8(R(29) + 12047, R(0));
        NV_R(29, R(29) + 8);
        gm_set_u8(R(4) + 25040, R(12));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        R(3) = 1;
        break;
    }
    R(11) = (sp + 48);
}
/* 0x80009BD0 (by use) - 1252 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_09bd0(GM_CTX) {
    I2_FN(0x80009BD0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 208);
    NV_R(15, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x80009C44u, GXLoadTexObj_801C74C0);
    BL(0x80009C48u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80009C54u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80009C60u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x80009C78u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80009C90u, GXSetVtxAttrFmt_801C40B0);
    BL(0x80009C94u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x80009C9Cu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x80009CA4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80009CC0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x80009CC8u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80009CD0u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80009CE8u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x80009CFCu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x80009D14u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80009D30u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x80009D48u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80009D64u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x80009D6Cu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x80009D80u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x80009D90u, GXSetZMode_801C8E70);
    R(3) = 1;
    BL(0x80009D98u, GXSetClipMode_801C9D60);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80009DB0u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(27, 0);
    gm_set_u32(sp + 32, R(27));
    R(4) = (sp + 32);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80009DD4u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80009DE4u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x80009DECu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80009DF4u, GXSetDither_801C8F90);
    BL(0x80009DF8u, hle_fn_80164B30);
    gm_set_u32(sp + 36, R(3));
    R(3) = (sp + 36);
    R(4) = (sp + 88);
    BL(0x80009E08u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 88);
    R(4) = R(3);
    BL(0x80009E14u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(15);
    STFS(sp + 100, 0);
    R(4) = (sp + 40);
    STFS(sp + 116, 0);
    STFS(sp + 132, 0);
    BL(0x80009E30u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 40);
    R(4) = (sp + 88);
    R(5) = R(3);
    BL(0x80009E40u, PSMTXConcat_801C0540);
    R(3) = (sp + 40);
    R(4) = 0;
    BL(0x80009E4Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80009E54u, GXSetCurrentMtx_801C9A60);
    LFS(31, F_8042B0BC);
    NV_R(17, R(15));
    NV_R(18, R(15) + 18040);
    NV_R(14, (sp + 24));
    NV_R(26, (sp + 22));
    NV_R(25, (sp + 20));
    NV_R(24, (sp + 18));
    NV_R(23, (sp + 16));
    NV_R(22, (sp + 14));
    NV_R(21, (sp + 12));
    NV_R(20, (sp + 10));
    NV_R(19, (sp + 8));
    NV_R(16, 0);
    NV_R(28, 16384);
    NV_R(29, 0x10000u);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = gm_u8(R(15) + 10043);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(15) + 14040);
            if (CMPS(R(0), 0) != 0) {
                LFS(30, R(17) + 4040);
                R(4) = (sp + 28);
                LFS(29, R(17) + 4044);
                R(3) = 1;
                R(0) = gm_u32(R(15) + 10040);
                gm_set_u32(sp + 28, R(0));
                BL(0x80009ECCu, GXSetTevColor_801C8430);
                R(0) = gm_u32(R(15) + 12040);
                R(4) = R(14);
                gm_set_u32(sp + 24, R(0));
                R(3) = 2;
                BL(0x80009EE0u, GXSetTevColor_801C8430);
                R(3) = 0;
                BL(0x80009EE8u, GXSetCurrentMtx_801C9A60);
                gm_set_u16(sp + 22, R(27));
                psq_l(ctx, base, 0, R(26) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009EF8u, hle_SinFIdx__Q24nw4r4mathFf);
                gm_set_u16(sp + 20, R(27));
                FMR(22, 1);
                psq_l(ctx, base, 0, R(25) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F0Cu, hle_CosFIdx__Q24nw4r4mathFf);
                gm_set_u16(sp + 18, R(28));
                FMR(23, 1);
                psq_l(ctx, base, 0, R(24) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F20u, hle_SinFIdx__Q24nw4r4mathFf);
                gm_set_u16(sp + 16, R(28));
                FMR(24, 1);
                psq_l(ctx, base, 0, R(23) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F34u, hle_CosFIdx__Q24nw4r4mathFf);
                R(0) = R(29) + -32768;
                gm_set_u16(sp + 14, R(0));
                FMR(25, 1);
                psq_l(ctx, base, 0, R(22) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F4Cu, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = R(29) + -32768;
                gm_set_u16(sp + 12, R(0));
                FMR(26, 1);
                psq_l(ctx, base, 0, R(21) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F64u, hle_CosFIdx__Q24nw4r4mathFf);
                R(0) = R(29) + -16384;
                gm_set_u16(sp + 10, R(0));
                FMR(27, 1);
                psq_l(ctx, base, 0, R(20) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F7Cu, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = R(29) + -16384;
                gm_set_u16(sp + 8, R(0));
                FMR(28, 1);
                psq_l(ctx, base, 0, R(19) + 0, 1, 3);
                FS(1, F(31) * F(0));
                BL(0x80009F94u, hle_CosFIdx__Q24nw4r4mathFf);
                FS(10, F(30) * F(22));
                LFS(9, R(18) + 0);
                FS(8, F(30) * F(24));
                LFS(4, R(18) + 4);
                FS(7, F(30) * F(28));
                R(3) = 128;
                FS(5, F(29) * F(23));
                R(4) = 0;
                FS(6, F(30) * F(26));
                R(5) = 4;
                FS(2, F(29) * F(25));
                FS(3, F(29) * F(27));
                FS(0, F(29) * F(1));
                FS(22, F(9) + F(10));
                FS(23, F(9) + F(8));
                FS(24, F(9) + F(7));
                FS(25, F(9) + F(6));
                FS(26, F(4) + F(5));
                FS(27, F(4) + F(3));
                FS(28, F(4) + F(2));
                FS(29, F(4) + F(0));
                BL(0x80009FECu, GXBegin_801C5570);
                STFS(R(30) + -32768, 22);
                STFS(R(30) + -32768, 26);
                gm_set_u8(R(30) + -32768, R(27));
                gm_set_u8(R(30) + -32768, R(27));
                STFS(R(30) + -32768, 23);
                STFS(R(30) + -32768, 28);
                gm_set_u8(R(30) + -32768, R(31));
                gm_set_u8(R(30) + -32768, R(27));
                STFS(R(30) + -32768, 25);
                STFS(R(30) + -32768, 27);
                gm_set_u8(R(30) + -32768, R(31));
                gm_set_u8(R(30) + -32768, R(31));
                STFS(R(30) + -32768, 24);
                STFS(R(30) + -32768, 29);
                gm_set_u8(R(30) + -32768, R(27));
                gm_set_u8(R(30) + -32768, R(31));
            }
        }
        NV_R(16, R(16) + 1);
        NV_R(18, R(18) + 12);
        NV_R(17, R(17) + 8);
        NV_R(15, R(15) + 4);
        if (CMPS(R(16), 500) < 0) {
            GM_LOOP();
            continue;
        }
        R(3) = 0;
        BL(0x8000A04Cu, GXSetClipMode_801C9D60);
        R(11) = (sp + 208);
        return;
    }
}
/* 0x8000A0C0 (by use) - 780 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_0a0c0(GM_CTX) {
    I2_FN(0x8000A0C0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 64);
    NV_R(24, R(4));
    R(4) = gm_u32(sp + 72);
    NV_R(25, R(5));
    NV_R(31, R(3));
    NV_R(26, R(6));
    NV_R(27, R(7));
    NV_R(28, R(8));
    NV_R(29, R(9));
    NV_R(30, R(10));
    R(5) = 0;
    BL(0x8000A100u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 64);
        return;
    }
    R(0) = gm_u32(R(24) + 0);
    R(3) = R(31) + 8;
    gm_set_u32(sp + 24, R(0));
    R(4) = (sp + 24);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000A134u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(25) + 0);
    R(3) = R(31) + 40;
    gm_set_u32(sp + 20, R(0));
    R(4) = (sp + 20);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000A158u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(26) + 0);
    R(3) = R(31) + 72;
    gm_set_u32(sp + 16, R(0));
    R(4) = (sp + 16);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000A17Cu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(27) + 0);
    R(3) = R(31) + 104;
    gm_set_u32(sp + 12, R(0));
    R(4) = (sp + 12);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000A1A0u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(31) + 136;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000A1C4u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(29), 0) < 0) {
        R(3) = R(31);
        R(5) = R(30);
        R(4) = 0;
        BL(0x8000A200u, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000A210u, hle_fn_8016A0F0);
    } else {
        R(3) = R(31);
        R(4) = R(29);
        R(5) = 0;
        BL(0x8000A1DCu, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000A1ECu, hle_fn_8016A0F0);
    }
    R(0) = 12;
    R(4) = R(31);
    R(5) = R(31);
    LFS(0, F_8042B0A0);
    R(7) = 0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(4) + 2972, 0);
        R(6) = R(31) + R(7);
        R(7) = R(7) + 8;
        STFS(R(4) + 2976, 0);
        STFS(R(4) + 2980, 0);
        STFS(R(5) + 1372, 0);
        STFS(R(5) + 1772, 0);
        gm_set_u32(R(5) + 972, R(3));
        gm_set_u8(R(6) + 4372, R(3));
        STFS(R(4) + 2984, 0);
        STFS(R(4) + 2988, 0);
        STFS(R(4) + 2992, 0);
        STFS(R(5) + 1376, 0);
        STFS(R(5) + 1776, 0);
        gm_set_u32(R(5) + 976, R(3));
        gm_set_u8(R(6) + 4373, R(3));
        STFS(R(4) + 2996, 0);
        STFS(R(4) + 3000, 0);
        STFS(R(4) + 3004, 0);
        STFS(R(5) + 1380, 0);
        STFS(R(5) + 1780, 0);
        gm_set_u32(R(5) + 980, R(3));
        gm_set_u8(R(6) + 4374, R(3));
        STFS(R(4) + 3008, 0);
        STFS(R(4) + 3012, 0);
        STFS(R(4) + 3016, 0);
        STFS(R(5) + 1384, 0);
        STFS(R(5) + 1784, 0);
        gm_set_u32(R(5) + 984, R(3));
        gm_set_u8(R(6) + 4375, R(3));
        STFS(R(4) + 3020, 0);
        STFS(R(4) + 3024, 0);
        STFS(R(4) + 3028, 0);
        STFS(R(5) + 1388, 0);
        STFS(R(5) + 1788, 0);
        gm_set_u32(R(5) + 988, R(3));
        gm_set_u8(R(6) + 4376, R(3));
        STFS(R(4) + 3032, 0);
        STFS(R(4) + 3036, 0);
        STFS(R(4) + 3040, 0);
        STFS(R(5) + 1392, 0);
        STFS(R(5) + 1792, 0);
        gm_set_u32(R(5) + 992, R(3));
        gm_set_u8(R(6) + 4377, R(3));
        STFS(R(4) + 3044, 0);
        STFS(R(4) + 3048, 0);
        STFS(R(4) + 3052, 0);
        STFS(R(5) + 1396, 0);
        STFS(R(5) + 1796, 0);
        gm_set_u32(R(5) + 996, R(3));
        gm_set_u8(R(6) + 4378, R(3));
        STFS(R(4) + 3056, 0);
        STFS(R(4) + 3060, 0);
        STFS(R(4) + 3064, 0);
        R(4) = R(4) + 96;
        STFS(R(5) + 1400, 0);
        STFS(R(5) + 1800, 0);
        gm_set_u32(R(5) + 1000, R(3));
        R(5) = R(5) + 32;
        gm_set_u8(R(6) + 4379, R(3));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        R(0) = ((int32_t)R(7) * 12);
        R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        LFS(0, F_8042B0A0);
        R(4) = R(31) + R(7);
        R(5) = R(31) + R(3);
        R(6) = R(31) + R(0);
        STFS(R(6) + 2972, 0);
        R(0) = 0;
        R(3) = 1;
        STFS(R(6) + 2976, 0);
        STFS(R(6) + 2980, 0);
        STFS(R(5) + 1372, 0);
        STFS(R(5) + 1772, 0);
        gm_set_u32(R(5) + 972, R(0));
        gm_set_u8(R(4) + 4372, R(0));
        STFS(R(6) + 2984, 0);
        STFS(R(6) + 2988, 0);
        STFS(R(6) + 2992, 0);
        STFS(R(5) + 1376, 0);
        STFS(R(5) + 1776, 0);
        gm_set_u32(R(5) + 976, R(0));
        gm_set_u8(R(4) + 4373, R(0));
        STFS(R(6) + 2996, 0);
        STFS(R(6) + 3000, 0);
        STFS(R(6) + 3004, 0);
        STFS(R(5) + 1380, 0);
        STFS(R(5) + 1780, 0);
        gm_set_u32(R(5) + 980, R(0));
        gm_set_u8(R(4) + 4374, R(0));
        STFS(R(6) + 3008, 0);
        STFS(R(6) + 3012, 0);
        STFS(R(6) + 3016, 0);
        STFS(R(5) + 1384, 0);
        STFS(R(5) + 1784, 0);
        gm_set_u32(R(5) + 984, R(0));
        gm_set_u8(R(4) + 4375, R(0));
        gm_set_u8(R(31) + 168, R(0));
        break;
    }
    R(11) = (sp + 64);
}
/* 0x8000A3D0 (by use) - 1692 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_0a3d0(GM_CTX) {
    I2_FN(0x8000A3D0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 208);
    NV_R(15, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000A44Cu, GXLoadTexObj_801C74C0);
    BL(0x8000A450u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000A45Cu, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000A468u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000A480u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x8000A498u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000A49Cu, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000A4A4u, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000A4ACu, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000A4C8u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x8000A4D0u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000A4D8u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000A4F0u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000A504u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x8000A51Cu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000A538u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000A550u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000A56Cu, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000A574u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000A588u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x8000A598u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000A5B0u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(29, 0);
    gm_set_u32(sp + 32, R(29));
    R(4) = (sp + 32);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000A5D4u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000A5E4u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000A5ECu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000A5F4u, GXSetDither_801C8F90);
    R(0) = -1;
    gm_set_u32(sp + 28, R(0));
    R(4) = (sp + 28);
    R(3) = 1;
    BL(0x8000A608u, GXSetTevColor_801C8430);
    R(0) = 255;
    gm_set_u32(sp + 24, R(0));
    R(4) = (sp + 24);
    R(3) = 2;
    BL(0x8000A61Cu, GXSetTevColor_801C8430);
    BL(0x8000A620u, hle_fn_80164B30);
    gm_set_u32(sp + 36, R(3));
    R(3) = (sp + 36);
    R(4) = (sp + 88);
    BL(0x8000A630u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 88);
    R(4) = R(3);
    BL(0x8000A63Cu, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(15);
    STFS(sp + 100, 0);
    R(4) = (sp + 40);
    STFS(sp + 116, 0);
    STFS(sp + 132, 0);
    BL(0x8000A658u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 40);
    R(4) = (sp + 88);
    R(5) = R(3);
    BL(0x8000A668u, PSMTXConcat_801C0540);
    R(3) = (sp + 40);
    R(4) = 0;
    BL(0x8000A674u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000A67Cu, GXSetCurrentMtx_801C9A60);
    LFS(30, F_8042B098);
    NV_R(20, R(15));
    LFS(31, F_8042B0BC);
    NV_R(18, R(15));
    NV_R(17, R(15));
    NV_R(21, R(15) + 2972);
    NV_R(14, (sp + 22));
    NV_R(28, (sp + 20));
    NV_R(27, (sp + 18));
    NV_R(26, (sp + 16));
    NV_R(25, (sp + 14));
    NV_R(24, (sp + 12));
    NV_R(23, (sp + 10));
    NV_R(22, (sp + 8));
    NV_R(16, 0);
    NV_R(19, 0);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = gm_u8(R(15) + 168);
        LFS(29, R(20) + 172);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(18) + 2572);
            R(3) = gm_u32(DBG_C_M_BG_P);
            ctx->f[1].u = ctx->f[0].u & ~0x8000000000000000ull;
            LFS(0, R(20) + 176);
            R(0) = R(3) + 0x90000u;
            R(3) = R(0) + R(19);
            F(1) = frsp(F(1));
            R(3) = R(3) + -2944;
            FS(28, F(0) * F(1));
        } else if (CMPU(R(0), 0x2u) == 0) {
            R(3) = gm_u32(DBG_C_M_BG_P);
            FMR(28, 29);
            R(0) = R(3) + 0x90000u;
            R(3) = R(0) + R(19);
            R(3) = R(3) + -1744;
        } else {
            R(3) = gm_u32(DBG_C_M_BG_P);
            LFS(28, R(20) + 176);
            R(0) = R(3) + 0x90000u;
            R(3) = R(0) + R(19);
            R(3) = R(3) + -1744;
        }
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u8(R(3) + 8);
            if (CMPU(R(4), 0xFFu) != 0) {
                R(3) = R(15) + R(16);
                R(0) = gm_u8(R(3) + 4372);
                if (CMPS(R(0), 0) != 0) {
                    if (CMPS(R(4), 0) == 0) {
                        R(3) = R(15) + 8;
                        R(4) = 0;
                        BL(0x8000A768u, GXLoadTexObj_801C74C0);
                    } else if (CMPU(R(4), 0x1u) == 0) {
                        R(3) = R(15) + 40;
                        R(4) = 0;
                        BL(0x8000A780u, GXLoadTexObj_801C74C0);
                    } else if (CMPU(R(4), 0x2u) == 0) {
                        R(3) = R(15) + 72;
                        R(4) = 0;
                        BL(0x8000A798u, GXLoadTexObj_801C74C0);
                    } else if (CMPU(R(4), 0x3u) == 0) {
                        R(3) = R(15) + 104;
                        R(4) = 0;
                        BL(0x8000A7B0u, GXLoadTexObj_801C74C0);
                    } else if (CMPU(R(4), 0x4u) == 0) {
                        R(3) = R(15) + 136;
                        R(4) = 0;
                        BL(0x8000A7C8u, GXLoadTexObj_801C74C0);
                    }
                    R(3) = 0;
                    BL(0x8000A7D0u, GXSetCurrentMtx_801C9A60);
                    R(0) = gm_u8(R(15) + 168);
                    if (CMPU(R(0), 0x2u) != 0) {
                        LFS(1, R(18) + 2172);
                        R(3) = 128;
                        LFS(0, R(21) + 0);
                        R(4) = 0;
                        FS(2, F(30) * F(1));
                        LFS(21, R(21) + 4);
                        FS(23, F(0) - F(29));
                        R(5) = 4;
                        FS(22, F(0) + F(29));
                        ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
                        FS(0, F(21) + F(28));
                        FS(24, F(23) + F(1));
                        F(2) = frsp(F(2));
                        FS(25, F(22) + F(1));
                        FS(26, F(0) - F(2));
                        BL(0x8000A81Cu, GXBegin_801C5570);
                        STFS(R(30) + -32768, 24);
                        STFS(R(30) + -32768, 26);
                        gm_set_u8(R(30) + -32768, R(29));
                        gm_set_u8(R(30) + -32768, R(29));
                        STFS(R(30) + -32768, 25);
                        STFS(R(30) + -32768, 26);
                        gm_set_u8(R(30) + -32768, R(31));
                        gm_set_u8(R(30) + -32768, R(29));
                        STFS(R(30) + -32768, 22);
                        STFS(R(30) + -32768, 21);
                        gm_set_u8(R(30) + -32768, R(31));
                        gm_set_u8(R(30) + -32768, R(31));
                        STFS(R(30) + -32768, 23);
                        STFS(R(30) + -32768, 21);
                        gm_set_u8(R(30) + -32768, R(29));
                        gm_set_u8(R(30) + -32768, R(31));
                    } else {
                        R(0) = gm_s16(R(17) + 4172);
                        gm_set_u16(sp + 22, R(0));
                        psq_l(ctx, base, 0, R(14) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A874u, hle_SinFIdx__Q24nw4r4mathFf);
                        R(0) = gm_s16(R(17) + 4172);
                        FMR(21, 1);
                        gm_set_u16(sp + 20, R(0));
                        psq_l(ctx, base, 0, R(28) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A88Cu, hle_CosFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(22, 1);
                        R(0) = R(3) + 16384;
                        gm_set_u16(sp + 18, R(0));
                        psq_l(ctx, base, 0, R(27) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A8A8u, hle_SinFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(23, 1);
                        R(0) = R(3) + 16384;
                        gm_set_u16(sp + 16, R(0));
                        psq_l(ctx, base, 0, R(26) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A8C4u, hle_CosFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(24, 1);
                        R(3) = R(3) + 0x10000u;
                        R(0) = R(3) + -32768;
                        gm_set_u16(sp + 14, R(0));
                        psq_l(ctx, base, 0, R(25) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A8E4u, hle_SinFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(25, 1);
                        R(3) = R(3) + 0x10000u;
                        R(0) = R(3) + -32768;
                        gm_set_u16(sp + 12, R(0));
                        psq_l(ctx, base, 0, R(24) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A904u, hle_CosFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(26, 1);
                        R(3) = R(3) + 0x10000u;
                        R(0) = R(3) + -16384;
                        gm_set_u16(sp + 10, R(0));
                        psq_l(ctx, base, 0, R(23) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A924u, hle_SinFIdx__Q24nw4r4mathFf);
                        R(3) = gm_s16(R(17) + 4172);
                        FMR(27, 1);
                        R(3) = R(3) + 0x10000u;
                        R(0) = R(3) + -16384;
                        gm_set_u16(sp + 8, R(0));
                        psq_l(ctx, base, 0, R(22) + 0, 1, 3);
                        FS(1, F(31) * F(0));
                        BL(0x8000A944u, hle_CosFIdx__Q24nw4r4mathFf);
                        FS(10, F(29) * F(21));
                        LFS(9, R(21) + 0);
                        FS(8, F(29) * F(23));
                        LFS(4, R(21) + 4);
                        FS(7, F(29) * F(27));
                        R(3) = 128;
                        FS(5, F(28) * F(22));
                        R(4) = 0;
                        FS(6, F(29) * F(25));
                        R(5) = 4;
                        FS(2, F(28) * F(24));
                        FS(3, F(28) * F(26));
                        FS(0, F(28) * F(1));
                        FS(21, F(9) + F(10));
                        FS(22, F(9) + F(8));
                        FS(23, F(9) + F(7));
                        FS(24, F(9) + F(6));
                        FS(25, F(4) + F(5));
                        FS(26, F(4) + F(3));
                        FS(27, F(4) + F(2));
                        FS(28, F(4) + F(0));
                        BL(0x8000A99Cu, GXBegin_801C5570);
                        STFS(R(30) + -32768, 21);
                        STFS(R(30) + -32768, 25);
                        gm_set_u8(R(30) + -32768, R(29));
                        gm_set_u8(R(30) + -32768, R(29));
                        STFS(R(30) + -32768, 22);
                        STFS(R(30) + -32768, 27);
                        gm_set_u8(R(30) + -32768, R(31));
                        gm_set_u8(R(30) + -32768, R(29));
                        STFS(R(30) + -32768, 24);
                        STFS(R(30) + -32768, 26);
                        gm_set_u8(R(30) + -32768, R(31));
                        gm_set_u8(R(30) + -32768, R(31));
                        STFS(R(30) + -32768, 23);
                        STFS(R(30) + -32768, 28);
                        gm_set_u8(R(30) + -32768, R(29));
                        gm_set_u8(R(30) + -32768, R(31));
                    }
                }
            }
        }
        NV_R(16, R(16) + 1);
        NV_R(20, R(20) + 8);
        NV_R(19, R(19) + 12);
        NV_R(18, R(18) + 4);
        NV_R(17, R(17) + 2);
        NV_R(21, R(21) + 12);
        if (CMPS(R(16), 100) < 0) {
            GM_LOOP();
            continue;
        }
        R(11) = (sp + 208);
        return;
    }
}
/* 0x8000AA70 (by use) - 220 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_0aa70(GM_CTX) {
    I2_FN(0x8000AA70u); gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    BL(0x8000AAA8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(28) + 8;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000AADCu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x8000AB18u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000AB28u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x8000AAF4u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000AB04u, hle_fn_8016A0F0);
    }
    R(3) = 1;
}
/* 0x8000AB50 (by use) - 760 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_0ab50(GM_CTX) {
    I2_FN(0x8000AB50u); gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x8000AB74u, GXLoadTexObj_801C74C0);
    BL(0x8000AB78u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000AB84u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000AB90u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000ABA8u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x8000ABC0u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000ABC4u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000ABCCu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000ABD4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000ABF0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x8000ABF8u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000AC00u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000AC18u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000AC2Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x8000AC44u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000AC60u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000AC78u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000AC94u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000AC9Cu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000ACB0u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000ACC0u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000ACD8u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0A0);
    NV_R(31, 0);
    gm_set_u32(sp + 16, R(31));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000ACFCu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000AD0Cu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000AD14u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000AD1Cu, GXSetDither_801C8F90);
    R(0) = gm_u32(R(30) + 88);
    R(4) = (sp + 12);
    gm_set_u32(sp + 12, R(0));
    R(3) = 1;
    BL(0x8000AD30u, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(30) + 92);
    R(4) = (sp + 8);
    gm_set_u32(sp + 8, R(0));
    R(3) = 2;
    BL(0x8000AD44u, GXSetTevColor_801C8430);
    BL(0x8000AD48u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000AD58u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(30);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000AD74u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000AD84u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000AD90u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000AD98u, GXSetCurrentMtx_801C9A60);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x8000ADA8u, GXBegin_801C5570);
    LFS(2, R(30) + 48);
    R(3) = 0xCC010000u;
    LFS(1, R(30) + 44);
    R(0) = 1;
    LFS(0, R(30) + 40);
    STFS(GX_FIFO, 0);
    STFS(GX_FIFO, 1);
    STFS(GX_FIFO, 2);
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(31));
    LFS(2, R(30) + 60);
    LFS(1, R(30) + 56);
    LFS(0, R(30) + 52);
    STFS(GX_FIFO, 0);
    STFS(GX_FIFO, 1);
    STFS(GX_FIFO, 2);
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    LFS(2, R(30) + 72);
    LFS(1, R(30) + 68);
    LFS(0, R(30) + 64);
    STFS(GX_FIFO, 0);
    STFS(GX_FIFO, 1);
    STFS(GX_FIFO, 2);
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(0));
    LFS(2, R(30) + 84);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 76);
    STFS(GX_FIFO, 0);
    STFS(GX_FIFO, 1);
    STFS(GX_FIFO, 2);
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
}
/* 0x8000AE50 (by use) - 100 bytes */
static void d2d_0ae50(GM_CTX) {
    LFS(11, R(4) + 0);
    LFS(10, R(4) + 4);
    LFS(9, R(4) + 8);
    LFS(8, R(4) + 12);
    LFS(7, R(4) + 16);
    LFS(6, R(4) + 20);
    LFS(5, R(4) + 24);
    LFS(4, R(4) + 28);
    LFS(3, R(4) + 32);
    LFS(2, R(4) + 36);
    LFS(1, R(4) + 40);
    LFS(0, R(4) + 44);
    STFS(R(3) + 40, 11);
    STFS(R(3) + 44, 10);
    STFS(R(3) + 48, 9);
    STFS(R(3) + 52, 8);
    STFS(R(3) + 56, 7);
    STFS(R(3) + 60, 6);
    STFS(R(3) + 64, 5);
    STFS(R(3) + 68, 4);
    STFS(R(3) + 72, 3);
    STFS(R(3) + 76, 2);
    STFS(R(3) + 80, 1);
    STFS(R(3) + 84, 0);
}
/* 0x8000AEC0 (by use) - 220 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_0aec0(GM_CTX) {
    I2_FN(0x8000AEC0u); gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    BL(0x8000AEF8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(28) + 8;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000AF2Cu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x8000AF68u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000AF78u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x8000AF44u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000AF54u, hle_fn_8016A0F0);
    }
    R(3) = 1;
}
/* 0x8000AFA0 (by use) - 884 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_0afa0(GM_CTX) {
    I2_FN(0x8000AFA0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 160);
    NV_R(23, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000AFE4u, GXLoadTexObj_801C74C0);
    BL(0x8000AFE8u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000AFF4u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000B000u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000B018u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x8000B030u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000B034u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000B03Cu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000B044u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000B060u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x8000B068u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000B070u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000B088u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000B09Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x8000B0B4u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B0D0u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000B0E8u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B104u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000B10Cu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000B120u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x8000B130u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000B148u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000B150u, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(29, 0);
    gm_set_u32(sp + 16, R(29));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000B174u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000B184u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000B18Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000B194u, GXSetDither_801C8F90);
    BL(0x8000B198u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000B1A8u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = (sp + 72);
    R(4) = R(3);
    BL(0x8000B1B4u, PSMTXInverse_801C07A0);
    LFS(0, F_8042B0A0);
    R(3) = R(23);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000B1D0u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000B1E0u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000B1ECu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000B1F4u, GXSetCurrentMtx_801C9A60);
    NV_R(26, R(23));
    NV_R(25, R(23));
    NV_R(28, (sp + 12));
    NV_R(27, (sp + 8));
    NV_R(24, 0);
    NV_R(30, 0xCC010000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(23) + R(24);
        LFS(2, R(25) + 392);
        LFS(1, R(26) + 632);
        R(4) = 0;
        LFS(0, R(25) + 396);
        R(0) = gm_u8(R(3) + 732);
        FS(31, F(2) + F(1));
        FS(30, F(2) - F(1));
        R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
        FS(29, F(0) + F(1));
        R(3) = R(23) + R(0);
        FS(28, F(0) - F(1));
        R(3) = R(3) + 8;
        BL(0x8000B248u, GXLoadTexObj_801C74C0);
        R(0) = gm_u32(R(26) + 752);
        R(4) = R(28);
        gm_set_u32(sp + 12, R(0));
        R(3) = 1;
        BL(0x8000B25Cu, GXSetTevColor_801C8430);
        R(0) = gm_u32(R(26) + 832);
        R(4) = R(27);
        gm_set_u32(sp + 8, R(0));
        R(3) = 2;
        BL(0x8000B270u, GXSetTevColor_801C8430);
        R(3) = 128;
        R(4) = 0;
        R(5) = 4;
        BL(0x8000B280u, GXBegin_801C5570);
        STFS(R(30) + -32768, 30);
        NV_R(24, R(24) + 1);
        NV_R(26, R(26) + 4);
        STFS(R(30) + -32768, 29);
        NV_R(25, R(25) + 12);
        gm_set_u8(R(30) + -32768, R(29));
        gm_set_u8(R(30) + -32768, R(29));
        STFS(R(30) + -32768, 31);
        STFS(R(30) + -32768, 29);
        gm_set_u8(R(30) + -32768, R(31));
        gm_set_u8(R(30) + -32768, R(29));
        STFS(R(30) + -32768, 31);
        STFS(R(30) + -32768, 28);
        gm_set_u8(R(30) + -32768, R(31));
        gm_set_u8(R(30) + -32768, R(31));
        STFS(R(30) + -32768, 30);
        STFS(R(30) + -32768, 28);
        gm_set_u8(R(30) + -32768, R(29));
        gm_set_u8(R(30) + -32768, R(31));
        if (CMPS(R(24), 20) < 0) {
            GM_LOOP();
            continue;
        }
        R(3) = 0;
        BL(0x8000B2DCu, GXSetClipMode_801C9D60);
        R(11) = (sp + 160);
        return;
    }
}
/* 0x8000B320 (by use) - 72 bytes; calls m3d::InitTexObjWithResTex */
static void d2d_0b320(GM_CTX) {
    I2_FN(0x8000B320u); gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 1;
    R(0) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(3) = R(3) + R(0);
    R(8) = 1;
    R(4) = gm_u32(R(5) + 0);
    R(3) = R(3) + 8;
    gm_set_u32(sp + 8, R(4));
    R(4) = (sp + 8);
    R(5) = 0;
    BL(0x8000B358u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
}
/* 0x8000B370 (by use) - 444 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void d2d_0b370(GM_CTX) {
    I2_FN(0x8000B370u); gptr sp = gm_frame_sp;
    R(11) = (sp + 64);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(26, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(4) = R(9);
    R(5) = 0;
    BL(0x8000B3A8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = (sp + 64);
        return;
    }
    if (CMPS(R(27), 0) == 0) {
        R(0) = gm_u32(R(28) + 0);
        R(3) = R(26) + 8;
        gm_set_u32(sp + 28, R(0));
        R(4) = (sp + 28);
        R(5) = 1;
        R(6) = 0;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B3E4u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
        R(0) = gm_u32(R(29) + 0);
        R(3) = R(26) + 40;
        gm_set_u32(sp + 24, R(0));
        R(4) = (sp + 24);
        R(5) = 1;
        R(6) = 0;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B408u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    } else if (CMPS(R(27), 4) != 0) {
        R(0) = gm_u32(R(28) + 0);
        R(3) = R(26) + 8;
        gm_set_u32(sp + 12, R(0));
        R(4) = (sp + 12);
        R(5) = 1;
        R(6) = 0;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B484u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
        R(0) = gm_u32(R(29) + 0);
        R(3) = R(26) + 40;
        gm_set_u32(sp + 8, R(0));
        R(4) = (sp + 8);
        R(5) = 1;
        R(6) = 1;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B4A8u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    } else {
        R(0) = gm_u32(R(28) + 0);
        R(3) = R(26) + 8;
        gm_set_u32(sp + 20, R(0));
        R(4) = (sp + 20);
        R(5) = 1;
        R(6) = 1;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B438u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
        R(0) = gm_u32(R(29) + 0);
        R(3) = R(26) + 40;
        gm_set_u32(sp + 16, R(0));
        R(4) = (sp + 16);
        R(5) = 1;
        R(6) = 0;
        R(7) = 1;
        R(8) = 1;
        BL(0x8000B45Cu, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    }
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(26);
        R(5) = R(31);
        R(4) = 0;
        BL(0x8000B4E4u, hle_fn_8016A2A0);
        R(3) = R(26);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000B4F4u, hle_fn_8016A0F0);
    } else {
        R(3) = R(26);
        R(4) = R(30);
        R(5) = 0;
        BL(0x8000B4C0u, hle_fn_8016A2A0);
        R(3) = R(26);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000B4D0u, hle_fn_8016A0F0);
    }
    R(4) = R(26) + 0x10000u;
    R(0) = 0;
    R(3) = 1100;
    gm_set_u32(R(4) + -12656, R(3));
    R(3) = 1;
    gm_set_u32(R(4) + -12652, R(27));
    gm_set_u16(R(4) + -12648, R(0));
    gm_set_u16(R(4) + -12646, R(0));
    R(11) = (sp + 64);
}
/* 0x8000B530 (by use) - 1340 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetChanCtrl_801C6AF0, GXSetNumTexGens_801C4A20 .. */
static void d2d_0b530(GM_CTX) {
    I2_FN(0x8000B530u); gptr sp = gm_frame_sp;
    R(11) = (sp + 160);
    NV_R(21, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000B554u, GXLoadTexObj_801C74C0);
    R(3) = R(21) + 40;
    R(4) = 1;
    BL(0x8000B560u, GXLoadTexObj_801C74C0);
    BL(0x8000B564u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000B570u, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x8000B57Cu, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000B588u, GXSetVtxDesc_801C37C0);
    R(3) = 14;
    R(4) = 1;
    BL(0x8000B594u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000B5ACu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x8000B5C4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000B5DCu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 14;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000B5F4u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000B5F8u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 1;
    BL(0x8000B600u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8000B620u, GXSetChanCtrl_801C6AF0);
    R(3) = 2;
    BL(0x8000B628u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000B644u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000B660u, GXSetTexCoordGen2_801C47D0);
    R(3) = 2;
    BL(0x8000B668u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000B670u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000B688u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000B69Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x8000B6B4u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B6D0u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 5;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000B6E8u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B704u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 4;
    BL(0x8000B718u, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 15;
    R(5) = 0;
    R(6) = 8;
    R(7) = 10;
    BL(0x8000B730u, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B74Cu, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 7;
    R(5) = 0;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000B764u, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000B780u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000B788u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000B79Cu, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x8000B7ACu, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000B7C4u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000B7CCu, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(27, 0);
    gm_set_u32(sp + 8, R(27));
    R(4) = (sp + 8);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000B7F0u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000B800u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000B808u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000B810u, GXSetDither_801C8F90);
    BL(0x8000B814u, hle_fn_80164B30);
    gm_set_u32(sp + 12, R(3));
    R(3) = (sp + 12);
    R(4) = (sp + 64);
    BL(0x8000B824u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(21);
    STFS(sp + 76, 0);
    R(4) = (sp + 16);
    STFS(sp + 92, 0);
    STFS(sp + 108, 0);
    BL(0x8000B840u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 16);
    R(4) = (sp + 64);
    R(5) = R(3);
    BL(0x8000B850u, PSMTXConcat_801C0540);
    R(3) = (sp + 16);
    R(4) = 0;
    BL(0x8000B85Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000B864u, GXSetCurrentMtx_801C9A60);
    NV_R(28, R(21) + 0x10000u);
    NV_R(22, 0);
    R(0) = gm_u32(R(28) + -12656);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x2E8C0000u;
        NV_R(26, R(21) + 72);
        NV_R(25, R(21) + 13272);
        NV_R(24, R(21) + 26472);
        NV_R(23, R(28) + -25864);
        NV_R(29, 0x2E8BA2E9u);
        NV_R(30, 0xCC010000u);
        NV_R(31, 1023);
        for (;;) {
            R(0) = gm_u32(R(28) + -12656);
            if (CMPS(R(22), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = (((int64_t)(int32_t)R(29) * (int32_t)R(22)) >> 32);
            R(3) = 128;
            R(4) = 0;
            R(5) = 4;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
            R(6) = rotl32(R(0), 1) & 0x1u;
            R(0) = R(0) + R(6);
            R(0) = ((int32_t)R(0) * 11);
            R(0) = R(22) - R(0);
            NV_R(21, ((int32_t)R(0) * 93));
            BL(0x8000B8C8u, GXBegin_801C5570);
            LFS(2, R(26) + 8);
            R(0) = R(21) + 92;
            LFS(1, R(26) + 4);
            LFS(0, R(26) + 0);
            STFS(R(30) + -32768, 0);
            STFS(R(30) + -32768, 1);
            STFS(R(30) + -32768, 2);
            R(6) = gm_u8(R(28) + -12661);
            R(5) = gm_u8(R(28) + -12662);
            R(4) = gm_u8(R(28) + -12663);
            R(3) = gm_u8(R(28) + -12664);
            gm_set_u8(R(30) + -32768, R(3));
            gm_set_u8(R(30) + -32768, R(4));
            gm_set_u8(R(30) + -32768, R(5));
            gm_set_u8(R(30) + -32768, R(6));
            R(3) = gm_s16(R(28) + -12648);
            R(3) = R(21) + R(3);
            gm_set_u16(R(30) + -32768, R(3));
            gm_set_u16(R(30) + -32768, R(27));
            R(3) = gm_s16(R(28) + -12646);
            R(3) = R(21) + R(3);
            gm_set_u16(R(30) + -32768, R(3));
            gm_set_u16(R(30) + -32768, R(27));
            LFS(2, R(25) + 8);
            LFS(1, R(25) + 4);
            LFS(0, R(25) + 0);
            STFS(R(30) + -32768, 0);
            STFS(R(30) + -32768, 1);
            STFS(R(30) + -32768, 2);
            R(6) = gm_u8(R(28) + -12661);
            R(5) = gm_u8(R(28) + -12662);
            R(4) = gm_u8(R(28) + -12663);
            R(3) = gm_u8(R(28) + -12664);
            gm_set_u8(R(30) + -32768, R(3));
            gm_set_u8(R(30) + -32768, R(4));
            gm_set_u8(R(30) + -32768, R(5));
            gm_set_u8(R(30) + -32768, R(6));
            R(3) = gm_s16(R(28) + -12648);
            R(3) = R(3) + R(0);
            gm_set_u16(R(30) + -32768, R(3));
            gm_set_u16(R(30) + -32768, R(27));
            R(3) = gm_s16(R(28) + -12646);
            R(3) = R(3) + R(0);
            gm_set_u16(R(30) + -32768, R(3));
            gm_set_u16(R(30) + -32768, R(27));
            LFS(2, R(24) + 8);
            NV_R(22, R(22) + 1);
            LFS(1, R(24) + 4);
            NV_R(26, R(26) + 12);
            LFS(0, R(24) + 0);
            NV_R(24, R(24) + 12);
            STFS(R(30) + -32768, 0);
            NV_R(25, R(25) + 12);
            STFS(R(30) + -32768, 1);
            STFS(R(30) + -32768, 2);
            R(6) = gm_u8(R(28) + -12657);
            R(5) = gm_u8(R(28) + -12658);
            R(4) = gm_u8(R(28) + -12659);
            R(3) = gm_u8(R(28) + -12660);
            gm_set_u8(R(30) + -32768, R(3));
            gm_set_u8(R(30) + -32768, R(4));
            gm_set_u8(R(30) + -32768, R(5));
            gm_set_u8(R(30) + -32768, R(6));
            R(3) = gm_s16(R(28) + -12648);
            R(3) = R(3) + R(0);
            gm_set_u16(R(30) + -32768, R(3));
            gm_set_u16(R(30) + -32768, R(31));
            R(3) = gm_s16(R(28) + -12646);
            R(0) = R(3) + R(0);
            gm_set_u16(R(30) + -32768, R(0));
            gm_set_u16(R(30) + -32768, R(31));
            LFS(2, R(23) + 8);
            LFS(1, R(23) + 4);
            LFS(0, R(23) + 0);
            NV_R(23, R(23) + 12);
            STFS(R(30) + -32768, 0);
            STFS(R(30) + -32768, 1);
            STFS(R(30) + -32768, 2);
            R(5) = gm_u8(R(28) + -12657);
            R(4) = gm_u8(R(28) + -12658);
            R(3) = gm_u8(R(28) + -12659);
            R(0) = gm_u8(R(28) + -12660);
            gm_set_u8(R(30) + -32768, R(0));
            gm_set_u8(R(30) + -32768, R(3));
            gm_set_u8(R(30) + -32768, R(4));
            gm_set_u8(R(30) + -32768, R(5));
            R(0) = gm_s16(R(28) + -12648);
            R(0) = R(21) + R(0);
            gm_set_u16(R(30) + -32768, R(0));
            gm_set_u16(R(30) + -32768, R(31));
            R(0) = gm_s16(R(28) + -12646);
            R(0) = R(21) + R(0);
            gm_set_u16(R(30) + -32768, R(0));
            gm_set_u16(R(30) + -32768, R(31));
        }
    }
    R(3) = 0;
    BL(0x8000BA54u, GXSetClipMode_801C9D60);
    R(11) = (sp + 160);
}
/* 0x8000BA70 (by use) - 1444 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetChanCtrl_801C6AF0, GXSetNumTexGens_801C4A20 .. */
static void d2d_0ba70(GM_CTX) {
    I2_FN(0x8000BA70u); gptr sp = gm_frame_sp;
    R(11) = (sp + 176);
    LFS(31, F_8042B0D4);
    NV_R(19, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000BAA0u, GXLoadTexObj_801C74C0);
    R(3) = R(19) + 40;
    R(4) = 1;
    BL(0x8000BAACu, GXLoadTexObj_801C74C0);
    BL(0x8000BAB0u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000BABCu, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x8000BAC8u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000BAD4u, GXSetVtxDesc_801C37C0);
    R(3) = 14;
    R(4) = 1;
    BL(0x8000BAE0u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000BAF8u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x8000BB10u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000BB28u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 14;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000BB40u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000BB44u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 1;
    BL(0x8000BB4Cu, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8000BB6Cu, GXSetChanCtrl_801C6AF0);
    R(3) = 2;
    BL(0x8000BB74u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000BB90u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000BBACu, GXSetTexCoordGen2_801C47D0);
    R(3) = 2;
    BL(0x8000BBB4u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000BBBCu, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000BBD4u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000BBE8u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x8000BC00u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000BC1Cu, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 5;
    BL(0x8000BC34u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000BC50u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 255;
    BL(0x8000BC64u, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 0;
    BL(0x8000BC7Cu, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000BC98u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 0;
    BL(0x8000BCB0u, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000BCCCu, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000BCD4u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000BCE8u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000BCF8u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000BD10u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000BD18u, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(25, 0);
    gm_set_u32(sp + 16, R(25));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000BD3Cu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000BD4Cu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000BD54u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000BD5Cu, GXSetDither_801C8F90);
    R(3) = R(19) + 0x10000u;
    R(4) = (sp + 12);
    R(0) = gm_u32(R(3) + -12664);
    R(3) = 1;
    gm_set_u32(sp + 12, R(0));
    BL(0x8000BD74u, GXSetTevColor_801C8430);
    R(3) = R(19) + 0x10000u;
    R(4) = (sp + 8);
    R(0) = gm_u32(R(3) + -12660);
    R(3) = 2;
    gm_set_u32(sp + 8, R(0));
    BL(0x8000BD8Cu, GXSetTevColor_801C8430);
    BL(0x8000BD90u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000BDA0u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(19);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000BDBCu, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000BDCCu, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000BDD8u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000BDE0u, GXSetCurrentMtx_801C9A60);
    NV_R(26, R(19) + 0x10000u);
    NV_R(20, 0);
    R(0) = gm_u32(R(26) + -12656);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x2AAB0000u;
        NV_R(24, R(19) + 72);
        NV_R(23, R(19) + 13272);
        NV_R(22, R(26) + -25864);
        NV_R(21, R(19) + 26472);
        NV_R(27, 0x2AAAAAABu);
        NV_R(28, 0xCC010000u);
        NV_R(29, 255);
        NV_R(30, 511);
        NV_R(31, 1023);
        for (;;) {
            R(0) = gm_u32(R(26) + -12656);
            if (CMPS(R(20), R(0)) >= 0) break;
            GM_LOOP();
            R(6) = (((int64_t)(int32_t)R(27) * (int32_t)R(20)) >> 32);
            R(3) = 152;
            R(4) = 0;
            R(5) = 6;
            R(0) = rotl32(R(6), 1) & 0x1u;
            R(0) = R(6) + R(0);
            R(0) = ((int32_t)R(0) * 6);
            R(0) = R(20) - R(0);
            NV_R(19, ((int32_t)R(0) * 170));
            BL(0x8000BE48u, GXBegin_801C5570);
            LFS(2, R(24) + 8);
            R(4) = R(19) + 169;
            LFS(1, R(24) + 4);
            LFS(0, R(24) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(25));
            R(0) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(23) + 8);
            LFS(1, R(23) + 4);
            LFS(0, R(23) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(25));
            R(0) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(22) + 8);
            LFS(1, R(22) + 4);
            LFS(0, R(22) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(30));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            R(0) = R(3) + 511;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(21) + 8);
            LFS(1, R(21) + 4);
            LFS(0, R(21) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(30));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            R(0) = R(3) + 511;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(0, R(22) + 4);
            LFS(2, R(22) + 8);
            LFS(1, R(22) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(31));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            R(0) = R(3) + 1023;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(0, R(21) + 4);
            LFS(2, R(21) + 8);
            LFS(1, R(21) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u16(R(28) + -32768, R(4));
            NV_R(24, R(24) + 12);
            NV_R(23, R(23) + 12);
            NV_R(22, R(22) + 12);
            gm_set_u16(R(28) + -32768, R(31));
            NV_R(21, R(21) + 12);
            NV_R(20, R(20) + 1);
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            R(0) = R(3) + 1023;
            gm_set_u16(R(28) + -32768, R(0));
        }
    }
    R(3) = 0;
    BL(0x8000BFF4u, GXSetClipMode_801C9D60);
    R(11) = (sp + 176);
}
/* 0x8000C020 (by use) - 1440 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetChanCtrl_801C6AF0, GXSetNumTexGens_801C4A20 .. */
static void d2d_0c020(GM_CTX) {
    I2_FN(0x8000C020u); gptr sp = gm_frame_sp;
    R(11) = (sp + 176);
    NV_R(20, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000C04Cu, GXLoadTexObj_801C74C0);
    R(3) = R(20) + 40;
    R(4) = 1;
    BL(0x8000C058u, GXLoadTexObj_801C74C0);
    BL(0x8000C05Cu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000C068u, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x8000C074u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000C080u, GXSetVtxDesc_801C37C0);
    R(3) = 14;
    R(4) = 1;
    BL(0x8000C08Cu, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000C0A4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x8000C0BCu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000C0D4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 14;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000C0ECu, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000C0F0u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 1;
    BL(0x8000C0F8u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8000C118u, GXSetChanCtrl_801C6AF0);
    R(3) = 2;
    BL(0x8000C120u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000C13Cu, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000C158u, GXSetTexCoordGen2_801C47D0);
    R(3) = 2;
    BL(0x8000C160u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000C168u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000C180u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000C194u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x8000C1ACu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C1C8u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 5;
    R(6) = 1;
    R(7) = 7;
    BL(0x8000C1E0u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C1FCu, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 4;
    BL(0x8000C210u, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 8;
    R(5) = 15;
    R(6) = 15;
    R(7) = 0;
    BL(0x8000C228u, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C244u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 0;
    BL(0x8000C25Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C278u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000C280u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000C294u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000C2A4u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000C2BCu, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000C2C4u, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(27, 0);
    gm_set_u32(sp + 16, R(27));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000C2E8u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000C2F8u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000C300u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000C308u, GXSetDither_801C8F90);
    R(3) = R(20) + 0x10000u;
    R(4) = (sp + 12);
    R(0) = gm_u32(R(3) + -12664);
    R(3) = 1;
    gm_set_u32(sp + 12, R(0));
    BL(0x8000C320u, GXSetTevColor_801C8430);
    R(3) = R(20) + 0x10000u;
    R(4) = (sp + 8);
    R(0) = gm_u32(R(3) + -12660);
    R(3) = 2;
    gm_set_u32(sp + 8, R(0));
    BL(0x8000C338u, GXSetTevColor_801C8430);
    BL(0x8000C33Cu, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000C34Cu, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(20);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000C368u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000C378u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000C384u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000C38Cu, GXSetCurrentMtx_801C9A60);
    NV_R(28, R(20) + 0x10000u);
    NV_R(22, 0);
    R(0) = gm_u32(R(28) + -12656);
    if (CMPS(R(0), 0) > 0) {
        LFS(31, F_8042B0D4);
        NV_R(26, R(20) + 72);
        NV_R(25, R(20) + 13272);
        NV_R(23, R(20) + 26472);
        NV_R(24, R(28) + -25864);
        NV_R(29, 0xCC010000u);
        NV_R(30, 255);
        NV_R(31, 511);
        NV_R(20, 1023);
        for (;;) {
            R(0) = gm_u32(R(28) + -12656);
            if (CMPS(R(22), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = rotl32(R(22), 30) & 0xC0000000u;
            R(5) = rotl32(R(22), 1) & 0x1u;
            R(0) = R(0) - R(5);
            R(3) = 152;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFFu;
            R(4) = 0;
            R(0) = R(0) + R(5);
            R(5) = 6;
            NV_R(21, rotl32(R(0), 8) & 0xFFFFFF00u);
            BL(0x8000C3F0u, GXBegin_801C5570);
            LFS(2, R(26) + 8);
            R(4) = R(21) + 255;
            LFS(1, R(26) + 4);
            LFS(0, R(26) + 0);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            R(0) = gm_s16(R(28) + -12648);
            gm_set_u16(R(29) + -32768, R(21));
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(21));
            gm_set_u16(R(29) + -32768, R(27));
            LFS(2, R(25) + 8);
            LFS(1, R(25) + 4);
            LFS(0, R(25) + 0);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            R(0) = gm_s16(R(28) + -12648);
            gm_set_u16(R(29) + -32768, R(4));
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(4));
            gm_set_u16(R(29) + -32768, R(27));
            LFS(2, R(24) + 8);
            LFS(1, R(24) + 4);
            LFS(0, R(24) + 0);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            R(3) = gm_s16(R(28) + -12648);
            R(0) = R(3) + 511;
            gm_set_u16(R(29) + -32768, R(21));
            R(0) = (int16_t)R(0);
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(21));
            gm_set_u16(R(29) + -32768, R(31));
            LFS(2, R(23) + 8);
            LFS(1, R(23) + 4);
            LFS(0, R(23) + 0);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            R(3) = gm_s16(R(28) + -12648);
            gm_set_u16(R(29) + -32768, R(4));
            R(0) = R(3) + 511;
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(4));
            gm_set_u16(R(29) + -32768, R(31));
            LFS(0, R(24) + 4);
            LFS(2, R(24) + 8);
            LFS(1, R(24) + 0);
            FS(0, F(0) - F(31));
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(27));
            R(3) = gm_s16(R(28) + -12648);
            gm_set_u16(R(29) + -32768, R(21));
            R(0) = R(3) + 1023;
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(21));
            gm_set_u16(R(29) + -32768, R(20));
            LFS(0, R(23) + 4);
            LFS(2, R(23) + 8);
            LFS(1, R(23) + 0);
            FS(0, F(0) - F(31));
            STFS(R(29) + -32768, 1);
            STFS(R(29) + -32768, 0);
            STFS(R(29) + -32768, 2);
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            gm_set_u8(R(29) + -32768, R(30));
            NV_R(26, R(26) + 12);
            NV_R(25, R(25) + 12);
            NV_R(24, R(24) + 12);
            gm_set_u8(R(29) + -32768, R(27));
            NV_R(23, R(23) + 12);
            NV_R(22, R(22) + 1);
            R(3) = gm_s16(R(28) + -12648);
            gm_set_u16(R(29) + -32768, R(4));
            R(0) = R(3) + 1023;
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(4));
            gm_set_u16(R(29) + -32768, R(20));
        }
    }
    R(3) = 0;
    BL(0x8000C5A0u, GXSetClipMode_801C9D60);
    R(11) = (sp + 176);
}
/* 0x8000C5C0 (by use) - 1168 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void d2d_0c5c0(GM_CTX) {
    I2_FN(0x8000C5C0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 160);
    NV_R(22, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000C5ECu, GXLoadTexObj_801C74C0);
    R(3) = R(22) + 40;
    R(4) = 1;
    BL(0x8000C5F8u, GXLoadTexObj_801C74C0);
    BL(0x8000C5FCu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000C608u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000C614u, GXSetVtxDesc_801C37C0);
    R(3) = 14;
    R(4) = 1;
    BL(0x8000C620u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000C638u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000C650u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 14;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000C668u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000C66Cu, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000C674u, GXSetNumChans_801C6AC0);
    R(3) = 2;
    BL(0x8000C67Cu, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000C698u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000C6B4u, GXSetTexCoordGen2_801C47D0);
    R(3) = 2;
    BL(0x8000C6BCu, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000C6C4u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000C6DCu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x8000C6F0u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x8000C708u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C724u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 4;
    BL(0x8000C73Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C758u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 255;
    BL(0x8000C76Cu, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 0;
    BL(0x8000C784u, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C7A0u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 4;
    R(5) = 7;
    R(6) = 7;
    R(7) = 0;
    BL(0x8000C7B8u, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000C7D4u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000C7DCu, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000C7F0u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000C800u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000C818u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000C820u, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(30, 0);
    gm_set_u32(sp + 16, R(30));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000C844u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000C854u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000C85Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000C864u, GXSetDither_801C8F90);
    R(3) = R(22) + 0x10000u;
    R(4) = (sp + 12);
    R(0) = gm_u32(R(3) + -12664);
    R(3) = 1;
    gm_set_u32(sp + 12, R(0));
    BL(0x8000C87Cu, GXSetTevColor_801C8430);
    R(3) = R(22) + 0x10000u;
    R(4) = (sp + 8);
    R(0) = gm_u32(R(3) + -12660);
    R(3) = 2;
    gm_set_u32(sp + 8, R(0));
    BL(0x8000C894u, GXSetTevColor_801C8430);
    BL(0x8000C898u, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000C8A8u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(22);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000C8C4u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000C8D4u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000C8E0u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000C8E8u, GXSetCurrentMtx_801C9A60);
    NV_R(31, R(22) + 0x10000u);
    NV_R(25, 0);
    R(0) = gm_u32(R(31) + -12656);
    if (CMPS(R(0), 0) > 0) {
        LFS(31, F_8042B0D8);
        NV_R(29, R(22) + 72);
        NV_R(28, R(22) + 13272);
        NV_R(27, R(22) + 26472);
        NV_R(26, R(31) + -25864);
        NV_R(23, 0xCC010000u);
        NV_R(24, 1023);
        for (;;) {
            R(0) = gm_u32(R(31) + -12656);
            if (CMPS(R(25), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = rotl32(R(25), 28) & 0xF0000000u;
            R(5) = rotl32(R(25), 1) & 0x1u;
            R(0) = R(0) - R(5);
            R(3) = 128;
            R(0) = rotl32(R(0), 4) & 0xFFFFFFFFu;
            R(4) = 0;
            R(0) = R(0) + R(5);
            R(5) = 4;
            NV_R(22, rotl32(R(0), 6) & 0xFFFFFFC0u);
            BL(0x8000C944u, GXBegin_801C5570);
            LFS(2, R(29) + 8);
            R(4) = R(22) + 63;
            LFS(1, R(29) + 4);
            LFS(0, R(29) + 0);
            STFS(R(23) + -32768, 0);
            STFS(R(23) + -32768, 1);
            STFS(R(23) + -32768, 2);
            gm_set_u16(R(23) + -32768, R(22));
            gm_set_u16(R(23) + -32768, R(30));
            R(0) = gm_s16(R(31) + -12648);
            gm_set_u16(R(23) + -32768, R(22));
            gm_set_u16(R(23) + -32768, R(0));
            LFS(2, R(28) + 8);
            LFS(1, R(28) + 4);
            LFS(0, R(28) + 0);
            STFS(R(23) + -32768, 0);
            STFS(R(23) + -32768, 1);
            STFS(R(23) + -32768, 2);
            gm_set_u16(R(23) + -32768, R(4));
            gm_set_u16(R(23) + -32768, R(30));
            R(0) = gm_s16(R(31) + -12648);
            gm_set_u16(R(23) + -32768, R(4));
            gm_set_u16(R(23) + -32768, R(0));
            LFS(0, R(27) + 4);
            LFS(2, R(27) + 8);
            LFS(1, R(27) + 0);
            FS(0, F(0) - F(31));
            STFS(R(23) + -32768, 1);
            STFS(R(23) + -32768, 0);
            STFS(R(23) + -32768, 2);
            gm_set_u16(R(23) + -32768, R(4));
            gm_set_u16(R(23) + -32768, R(24));
            R(3) = gm_s16(R(31) + -12648);
            gm_set_u16(R(23) + -32768, R(4));
            R(0) = R(3) + 1023;
            gm_set_u16(R(23) + -32768, R(0));
            LFS(0, R(26) + 4);
            LFS(2, R(26) + 8);
            LFS(1, R(26) + 0);
            FS(0, F(0) - F(31));
            STFS(R(23) + -32768, 1);
            STFS(R(23) + -32768, 0);
            STFS(R(23) + -32768, 2);
            gm_set_u16(R(23) + -32768, R(22));
            gm_set_u16(R(23) + -32768, R(24));
            R(3) = gm_s16(R(31) + -12648);
            gm_set_u16(R(23) + -32768, R(22));
            R(0) = R(3) + 1023;
            gm_set_u16(R(23) + -32768, R(0));
            NV_R(29, R(29) + 12);
            NV_R(28, R(28) + 12);
            NV_R(27, R(27) + 12);
            NV_R(26, R(26) + 12);
            NV_R(25, R(25) + 1);
        }
    }
    R(3) = 0;
    BL(0x8000CA30u, GXSetClipMode_801C9D60);
    R(11) = (sp + 160);
}
/* 0x8000CA50 (by use) - 1444 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetChanCtrl_801C6AF0, GXSetNumTexGens_801C4A20 .. */
static void d2d_0ca50(GM_CTX) {
    I2_FN(0x8000CA50u); gptr sp = gm_frame_sp;
    R(11) = (sp + 176);
    NV_R(19, R(3));
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000CA7Cu, GXLoadTexObj_801C74C0);
    R(3) = R(19) + 40;
    R(4) = 1;
    BL(0x8000CA88u, GXLoadTexObj_801C74C0);
    BL(0x8000CA8Cu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000CA98u, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x8000CAA4u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000CAB0u, GXSetVtxDesc_801C37C0);
    R(3) = 14;
    R(4) = 1;
    BL(0x8000CABCu, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000CAD4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x8000CAECu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000CB04u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 14;
    R(5) = 1;
    R(6) = 3;
    R(7) = 10;
    BL(0x8000CB1Cu, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000CB20u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 1;
    BL(0x8000CB28u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8000CB48u, GXSetChanCtrl_801C6AF0);
    R(3) = 2;
    BL(0x8000CB50u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000CB6Cu, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000CB88u, GXSetTexCoordGen2_801C47D0);
    R(3) = 2;
    BL(0x8000CB90u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000CB98u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000CBB0u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000CBC4u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x8000CBDCu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000CBF8u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 5;
    BL(0x8000CC10u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000CC2Cu, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 255;
    BL(0x8000CC40u, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 0;
    BL(0x8000CC58u, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000CC74u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 0;
    BL(0x8000CC8Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000CCA8u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000CCB0u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000CCC4u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000CCD4u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000CCECu, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8000CCF4u, GXSetClipMode_801C9D60);
    LFS(1, F_8042B0A0);
    NV_R(25, 0);
    gm_set_u32(sp + 16, R(25));
    R(4) = (sp + 16);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000CD18u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000CD28u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8000CD30u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000CD38u, GXSetDither_801C8F90);
    R(3) = R(19) + 0x10000u;
    R(4) = (sp + 12);
    R(0) = gm_u32(R(3) + -12664);
    R(3) = 1;
    gm_set_u32(sp + 12, R(0));
    BL(0x8000CD50u, GXSetTevColor_801C8430);
    R(3) = R(19) + 0x10000u;
    R(4) = (sp + 8);
    R(0) = gm_u32(R(3) + -12660);
    R(3) = 2;
    gm_set_u32(sp + 8, R(0));
    BL(0x8000CD68u, GXSetTevColor_801C8430);
    BL(0x8000CD6Cu, hle_fn_80164B30);
    gm_set_u32(sp + 20, R(3));
    R(3) = (sp + 20);
    R(4) = (sp + 72);
    BL(0x8000CD7Cu, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0A0);
    R(3) = R(19);
    STFS(sp + 84, 0);
    R(4) = (sp + 24);
    STFS(sp + 100, 0);
    STFS(sp + 116, 0);
    BL(0x8000CD98u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 24);
    R(4) = (sp + 72);
    R(5) = R(3);
    BL(0x8000CDA8u, PSMTXConcat_801C0540);
    R(3) = (sp + 24);
    R(4) = 0;
    BL(0x8000CDB4u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000CDBCu, GXSetCurrentMtx_801C9A60);
    NV_R(26, R(19) + 0x10000u);
    NV_R(20, 0);
    R(0) = gm_u32(R(26) + -12656);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x2AAB0000u;
        LFS(31, F_8042B0D4);
        NV_R(24, R(19) + 72);
        NV_R(23, R(19) + 13272);
        NV_R(22, R(26) + -25864);
        NV_R(21, R(19) + 26472);
        NV_R(27, 0x2AAAAAABu);
        NV_R(28, 0xCC010000u);
        NV_R(29, 255);
        NV_R(30, 511);
        NV_R(31, 1023);
        for (;;) {
            R(0) = gm_u32(R(26) + -12656);
            if (CMPS(R(20), R(0)) >= 0) break;
            GM_LOOP();
            R(6) = (((int64_t)(int32_t)R(27) * (int32_t)R(20)) >> 32);
            R(3) = 152;
            R(4) = 0;
            R(5) = 6;
            R(0) = rotl32(R(6), 1) & 0x1u;
            R(0) = R(6) + R(0);
            R(0) = ((int32_t)R(0) * 6);
            R(0) = R(20) - R(0);
            NV_R(19, ((int32_t)R(0) * 170));
            BL(0x8000CE28u, GXBegin_801C5570);
            LFS(2, R(24) + 8);
            R(4) = R(19) + 169;
            LFS(1, R(24) + 4);
            LFS(0, R(24) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(25));
            R(0) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(23) + 8);
            LFS(1, R(23) + 4);
            LFS(0, R(23) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(25));
            R(0) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(22) + 8);
            LFS(1, R(22) + 4);
            LFS(0, R(22) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(30));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            R(0) = R(3) + 511;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(2, R(21) + 8);
            LFS(1, R(21) + 4);
            LFS(0, R(21) + 0);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(30));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            R(0) = R(3) + 511;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(0, R(22) + 4);
            LFS(2, R(22) + 8);
            LFS(1, R(22) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u16(R(28) + -32768, R(19));
            gm_set_u16(R(28) + -32768, R(31));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(19));
            R(0) = R(3) + 1023;
            gm_set_u16(R(28) + -32768, R(0));
            LFS(0, R(21) + 4);
            LFS(2, R(21) + 8);
            LFS(1, R(21) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + -32768, 1);
            STFS(R(28) + -32768, 0);
            STFS(R(28) + -32768, 2);
            gm_set_u8(R(28) + -32768, R(29));
            gm_set_u8(R(28) + -32768, R(29));
            NV_R(24, R(24) + 12);
            NV_R(23, R(23) + 12);
            NV_R(22, R(22) + 12);
            gm_set_u8(R(28) + -32768, R(29));
            NV_R(21, R(21) + 12);
            NV_R(20, R(20) + 1);
            gm_set_u8(R(28) + -32768, R(25));
            gm_set_u16(R(28) + -32768, R(4));
            gm_set_u16(R(28) + -32768, R(31));
            R(3) = gm_s16(R(26) + -12648);
            gm_set_u16(R(28) + -32768, R(4));
            R(0) = R(3) + 1023;
            gm_set_u16(R(28) + -32768, R(0));
        }
    }
    R(3) = 0;
    BL(0x8000CFD4u, GXSetClipMode_801C9D60);
    R(11) = (sp + 176);
}
/* 0x8000D000 (by use) - 156 bytes; calls fn_8000B530, fn_8000CA50, fn_8000C020, fn_8000BA70, fn_8000C5C0 */
static void d2d_0d000(GM_CTX) {
    R(4) = R(3) + 0x10000u;
    R(5) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(0) = gm_u32(R(4) + -12652);
    if (CMPS(R(0), 0) == 0) {
        hle_fn_8000B530(ctx, base);
        return;
    }
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            hle_fn_8000CA50(ctx, base);
            return;
        }
        if (CMPS(R(0), 4) != 0) return;
        hle_fn_8000C020(ctx, base);
        return;
    }
    do {
        R(4) = gm_u8(R(5) + 4620);
        if (CMPU(R(4), 0x7u) == 0) {
            R(0) = gm_u8(R(5) + 4621);
            if (CMPU(R(0), 0x2u) == 0) break;
        }
        if (CMPU(R(4), 0x7u) == 0) {
            R(0) = gm_u8(R(5) + 4621);
            if (CMPU(R(0), 0x17u) == 0) {
                R(0) = gm_u8(R(5) + 4622);
                if (CMPU(R(0), 0x3u) == 0) break;
            }
        }
        if (CMPU(R(4), 0x1u) == 0) {
            R(0) = gm_u8(R(5) + 4621);
            if (CMPU(R(0), 0x17u) == 0) {
                R(0) = gm_u8(R(5) + 4622);
                if (CMPS(R(0), 0) == 0) break;
            }
        }
        hle_fn_8000BA70(ctx, base);
        return;
    } while (0);
    hle_fn_8000C5C0(ctx, base);
}
/* 0x8000D0A0 (by use) - 44 bytes */
static void d2d_0d0a0(GM_CTX) {
    R(0) = ((int32_t)R(5) * 13200);
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    R(4) = ((int32_t)R(6) * 12);
    R(0) = R(3) + R(0);
    R(3) = R(0) + R(4);
    STFS(R(3) + 72, 2);
    STFS(R(3) + 76, 1);
    STFS(R(3) + 80, 0);
}
/* 0x8000D0D0 (by use) - 152 bytes */
static void d2d_0d0d0(GM_CTX) {
    R(10) = ((int32_t)R(5) * 12);
    R(6) = R(3) + 72;
    LFS(1, R(4) + 0);
    R(7) = R(3) + 76;
    R(11) = R(3) + 80;
    LFS(0, R(4) + 4);
    STFS(R(6) + R(10), 1);
    R(9) = R(6) + R(10);
    R(5) = R(6) + 0x10000u;
    R(8) = R(7) + R(10);
    STFS(R(7) + R(10), 0);
    R(3) = R(7) + 0x10000u;
    LFS(0, R(4) + 8);
    R(6) = R(5) + R(10);
    STFS(R(11) + R(10), 0);
    R(7) = R(11) + R(10);
    LFS(0, R(4) + 12);
    R(0) = R(11) + 0x10000u;
    STFS(R(9) + 13200, 0);
    R(5) = R(3) + R(10);
    LFS(0, R(4) + 16);
    R(3) = R(0) + R(10);
    STFS(R(8) + 13200, 0);
    LFS(0, R(4) + 20);
    STFS(R(7) + 13200, 0);
    LFS(0, R(4) + 24);
    STFS(R(9) + 26400, 0);
    LFS(0, R(4) + 28);
    STFS(R(8) + 26400, 0);
    LFS(0, R(4) + 32);
    STFS(R(7) + 26400, 0);
    LFS(0, R(4) + 36);
    STFS(R(6) + -25936, 0);
    LFS(0, R(4) + 40);
    STFS(R(5) + -25936, 0);
    LFS(0, R(4) + 44);
    STFS(R(3) + -25936, 0);
}
/* 0x8000D170 (by use) - 28 bytes */
static void d2d_0d170(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F86F0;
    R(0) = R(3) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8000D190 SetCullModeForMaterial__FPQ23m3d5mdl_ciUi - 200 bytes; calls CopiedMatAccess::__ct, fn_8025C4C0, fn_8023D0A0; 1 virtual call */
static void d2d_0d190(GM_CTX) {
    I2_FN(0x8000D190u); gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 8, R(4));
        R(4) = (sp + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BCTRL(0x8000D1E8u);
        if (CMPS(R(3), 0) != 0) NV_R(30, 1);
    }
    if (CMPS(R(30), 0) == 0) NV_R(31, 0);
    if (CMPS(R(31), 0) == 0) return;
    R(4) = R(31);
    R(5) = R(28);
    R(3) = (sp + 16);
    BL(0x8000D21Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = (sp + 16);
    R(4) = 0;
    BL(0x8000D228u, hle_fn_8025C4C0);
    gm_set_u32(sp + 12, R(3));
    R(4) = R(29);
    R(3) = (sp + 12);
    BL(0x8000D238u, hle_fn_8023D0A0);
}
/* 0x8000D260 (by use) - 332 bytes; calls fn_80168400, ResMdl::GetResMatNumEntries, ResMdl::GetResMat, fn_8023D300, CopiedMatAccess::__ct, CopiedMatAccess::GetResMatTevColor, ResMatTevColor::GXSetTevColor, ResMatTevColor::DCStore; 1 virtual call */
static void d2d_0d260(GM_CTX) {
    I2_FN(0x8000D260u); gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x8000D28Cu, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 8, R(4));
        R(4) = (sp + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BCTRL(0x8000D2C4u);
        if (CMPS(R(3), 0) != 0) NV_R(30, 1);
    }
    if (CMPS(R(30), 0) == 0) NV_R(31, 0);
    R(0) = 0;
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(31), 0) == 0) return;
    NV_R(30, 0);
    for (;;) {
        R(3) = (sp + 20);
        BL(0x8000D384u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(30);
        R(3) = (sp + 20);
        BL(0x8000D304u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 16, R(0));
        R(4) = R(28);
        R(3) = (sp + 16);
        R(5) = (sp + 24);
        BL(0x8000D334u, hle_fn_8023D300);
        R(4) = R(31);
        R(5) = R(30);
        R(3) = (sp + 28);
        BL(0x8000D344u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(4) = R(29);
        R(3) = (sp + 28);
        BL(0x8000D350u, hle_GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        R(0) = gm_u32(sp + 24);
        R(4) = R(28);
        gm_set_u32(sp + 16, R(3));
        R(3) = (sp + 16);
        R(5) = (sp + 12);
        gm_set_u32(sp + 12, R(0));
        BL(0x8000D36Cu, hle_GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor);
        R(3) = (sp + 16);
        R(4) = 0;
        BL(0x8000D378u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
        NV_R(30, R(30) + 1);
    }
}
/* 0x8000D3B0 (by use) - 332 bytes; calls fn_80168400, ResMdl::GetResMatNumEntries, ResMdl::GetResMat, fn_8023D460, CopiedMatAccess::__ct, CopiedMatAccess::GetResMatTevColor, ResMatTevColor::GXSetTevKColor, ResMatTevColor::DCStore; 1 virtual call */
static void d2d_0d3b0(GM_CTX) {
    I2_FN(0x8000D3B0u); gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x8000D3DCu, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 8, R(4));
        R(4) = (sp + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BCTRL(0x8000D414u);
        if (CMPS(R(3), 0) != 0) NV_R(30, 1);
    }
    if (CMPS(R(30), 0) == 0) NV_R(31, 0);
    R(0) = 0;
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(31), 0) == 0) return;
    NV_R(30, 0);
    for (;;) {
        R(3) = (sp + 20);
        BL(0x8000D4D4u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(30);
        R(3) = (sp + 20);
        BL(0x8000D454u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 16, R(0));
        R(4) = R(28);
        R(3) = (sp + 16);
        R(5) = (sp + 24);
        BL(0x8000D484u, hle_fn_8023D460);
        R(4) = R(31);
        R(5) = R(30);
        R(3) = (sp + 28);
        BL(0x8000D494u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(4) = R(29);
        R(3) = (sp + 28);
        BL(0x8000D4A0u, hle_GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        R(0) = gm_u32(sp + 24);
        R(4) = R(28);
        gm_set_u32(sp + 16, R(3));
        R(3) = (sp + 16);
        R(5) = (sp + 12);
        gm_set_u32(sp + 12, R(0));
        BL(0x8000D4BCu, hle_GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor);
        R(3) = (sp + 16);
        R(4) = 0;
        BL(0x8000D4C8u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
        NV_R(30, R(30) + 1);
    }
}
/* 0x8000D500 (by use) - 172 bytes; calls fn_80168400, fn_8023B800, fn_8023D300 */
static void d2d_0d500(GM_CTX) {
    I2_FN(0x8000D500u); gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = R(4);
    BL(0x8000D52Cu, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(30);
    R(3) = (sp + 16);
    BL(0x8000D53Cu, hle_fn_8023B800);
    R(0) = gm_u32(R(3) + 60);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + R(0);
    }
    R(0) = R(3) + 32;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(31);
    R(3) = (sp + 12);
    R(5) = (sp + 8);
    BL(0x8000D56Cu, hle_fn_8023D300);
    R(0) = gm_u8(sp + 8);
    R(3) = 1;
    gm_set_u8(R(29) + 0, R(0));
    R(0) = gm_u8(sp + 9);
    gm_set_u8(R(29) + 1, R(0));
    R(0) = gm_u8(sp + 10);
    gm_set_u8(R(29) + 2, R(0));
    R(0) = gm_u8(sp + 11);
    gm_set_u8(R(29) + 3, R(0));
}
/* 0x8000D5B0 (by use) - 172 bytes; calls fn_80168400, fn_8023B800, fn_8023D460 */
static void d2d_0d5b0(GM_CTX) {
    I2_FN(0x8000D5B0u); gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = R(4);
    BL(0x8000D5DCu, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(30);
    R(3) = (sp + 16);
    BL(0x8000D5ECu, hle_fn_8023B800);
    R(0) = gm_u32(R(3) + 60);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + R(0);
    }
    R(0) = R(3) + 32;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(31);
    R(3) = (sp + 12);
    R(5) = (sp + 8);
    BL(0x8000D61Cu, hle_fn_8023D460);
    R(0) = gm_u8(sp + 8);
    R(3) = 1;
    gm_set_u8(R(29) + 0, R(0));
    R(0) = gm_u8(sp + 9);
    gm_set_u8(R(29) + 1, R(0));
    R(0) = gm_u8(sp + 10);
    gm_set_u8(R(29) + 2, R(0));
    R(0) = gm_u8(sp + 11);
    gm_set_u8(R(29) + 3, R(0));
}
/* 0x8000D660 (by use) - 192 bytes; calls fn_8025C960, fn_8025C8E0; 1 virtual call */
static void d2d_0d660(GM_CTX) {
    I2_FN(0x8000D660u); gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 8, R(4));
        R(4) = (sp + 8);
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        BCTRL(0x8000D6B8u);
        if (CMPS(R(3), 0) != 0) NV_R(30, 1);
    }
    if (CMPS(R(30), 0) == 0) NV_R(31, 0);
    if (CMPS(R(31), 0) == 0) return;
    R(4) = R(31);
    R(5) = R(28);
    R(3) = (sp + 12);
    BL(0x8000D6ECu, hle_fn_8025C960);
    R(0) = -(int32_t)R(29);
    R(3) = (sp + 12);
    R(0) = R(0) |R(29);
    R(4) = rotl32(R(0), 1) & 0x1u;
    BL(0x8000D700u, hle_fn_8025C8E0);
}
/* 0x8000D720 (by use) - 32 bytes */
static void d2d_0d720(GM_CTX) {
    R(5) = 0x80350000u;
    R(0) = 0;
    R(4) = D_80351680;
    R(3) = R(4) + -12;
    gm_set_u32(R(4) + 4, R(3));
    gm_set_u32(D_80351680, R(3));
    gm_set_u32(R(4) + 8, R(0));
}

/* ================================================================== m3d::proc_c and its users (by use) */
/* 0x8000D740 (by use) - 160 bytes; calls math::CosFIdx, math::SinFIdx */
static void proc_0d740(GM_CTX) {
    I2_FN(0x8000D740u); gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(31, R(4) + 16384);
    R(4) = (sp + 10);
    NV_R(30, R(3));
    gm_set_u16(sp + 10, R(31));
    psq_l(ctx, base, 1, R(4) + 0, 1, 3);
    LFS(0, F_8042B0E0);
    FS(1, F(0) * F(1));
    BL(0x8000D780u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    R(3) = (sp + 8);
    STFS(R(30) + 3340, 0);
    gm_set_u16(sp + 8, R(31));
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B0E0);
    FS(1, F(0) * F(1));
    BL(0x8000D7A0u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, F_8042B0E4);
    ctx->f[2].u = ctx->f[31].u ^ 0x8000000000000000ull;
    STFS(R(30) + 3356, 0);
    STFS(R(30) + 3344, 1);
    STFS(R(30) + 3360, 2);
    STFS(R(30) + 3364, 31);
    STFS(R(30) + 3368, 31);
}
/* 0x8000D7E0 (by use) - 60 bytes; calls fn_8000DE70 */
static void proc_0d7e0(GM_CTX) {
    I2_FN(0x8000D7E0u); gptr sp = gm_frame_sp;
    LFS(0, F_8042B0E4);
    LFS(1, F_8042B0E8);
    STFS(R(3) + 3348, 0);
    STFS(R(3) + 3352, 0);
    R(0) = gm_u32(R(4) + 0);
    R(4) = (sp + 8);
    gm_set_u32(sp + 8, R(0));
    BL(0x8000D80Cu, hle_fn_8000DE70);
}
/* 0x8000D820 (by use) - 72 bytes; calls fn_8000D740, fn_8000FBA0 */
static void proc_0d820(GM_CTX) {
    I2_FN(0x8000D820u);
    NV_R(31, R(3));
    BL(0x8000D838u, hle_fn_8000D740);
    R(5) = R(31) + 3364;
    LFS(1, F_8042B0E4);
    R(3) = R(31);
    R(4) = R(31) + 3340;
    R(6) = R(5);
    R(7) = R(31) + 3232;
    BL(0x8000D854u, hle_fn_8000FBA0);
}
/* 0x8000D870 (by use) - 36 bytes */
static void proc_0d870(GM_CTX) {
    LFS(3, R(5) + 4);
    LFS(2, R(4) + 4);
    LFS(1, R(5) + 0);
    LFS(0, R(4) + 0);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + 4, 2);
    STFS(R(3) + 0, 0);
}
/* 0x8000D8A0 (by use) - 136 bytes; calls fn_8000D870 */
static void proc_0d8a0(GM_CTX) {
    I2_FN(0x8000D8A0u); gptr sp = gm_frame_sp;
    R(5) = R(4);
    R(4) = R(3);
    R(3) = (sp + 8);
    BL(0x8000D8BCu, hle_fn_8000D870);
    LFS(2, F_8042B0F0);
    LFS(0, sp + 8);
    cr_fcmp(ctx, 0, F(0), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    LFS(0, sp + 12);
    cr_fcmp(ctx, 0, F(0), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}
/* 0x8000D930 (by use) - 1332 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void proc_0d930(GM_CTX) {
    I2_FN(0x8000D930u); gptr sp = gm_frame_sp;
    R(11) = (sp + 272);
    R(0) = gm_u16(R(3) + 3124);
    NV_R(23, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(11) = (sp + 272);
        return;
    }
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000D970u, GXLoadTexObj_801C74C0);
    BL(0x8000D974u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000D980u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000D98Cu, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000D9A4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 2;
    R(7) = 10;
    BL(0x8000D9BCu, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000D9C0u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000D9C8u, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000D9D0u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000D9ECu, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x8000D9F4u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000D9FCu, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000DA14u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000DA28u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    R(5) = 2;
    R(6) = 8;
    R(7) = 15;
    BL(0x8000DA40u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000DA5Cu, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 1;
    R(6) = 4;
    R(7) = 7;
    BL(0x8000DA74u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000DA90u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000DA98u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000DAACu, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000DABCu, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000DAD4u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B0F4);
    NV_R(28, 0);
    gm_set_u32(sp + 28, R(28));
    R(4) = (sp + 28);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000DAF8u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000DB08u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 2;
    BL(0x8000DB10u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000DB18u, GXSetDither_801C8F90);
    R(0) = gm_u32(R(23) + 40);
    R(4) = (sp + 24);
    gm_set_u32(sp + 24, R(0));
    R(3) = 1;
    BL(0x8000DB2Cu, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(23) + 44);
    R(4) = (sp + 20);
    gm_set_u32(sp + 20, R(0));
    R(3) = 2;
    BL(0x8000DB40u, GXSetTevColor_801C8430);
    BL(0x8000DB44u, hle_fn_80164B30);
    gm_set_u32(sp + 32, R(3));
    R(3) = (sp + 32);
    R(4) = (sp + 176);
    BL(0x8000DB54u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B0F4);
    R(3) = R(23);
    STFS(sp + 188, 0);
    R(4) = (sp + 128);
    STFS(sp + 204, 0);
    STFS(sp + 220, 0);
    BL(0x8000DB70u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 128);
    R(4) = (sp + 176);
    R(5) = R(3);
    BL(0x8000DB80u, PSMTXConcat_801C0540);
    R(3) = (sp + 128);
    R(4) = 0;
    BL(0x8000DB8Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000DB94u, GXSetCurrentMtx_801C9A60);
    R(5) = gm_u16(R(23) + 3124);
    R(3) = 152;
    R(4) = 0;
    BL(0x8000DBA4u, GXBegin_801C5570);
    NV_R(31, R(23) + 48);
    LFS(31, R(23) + 3120);
    R(4) = R(31);
    R(3) = (sp + 120);
    R(5) = R(31) + 12;
    BL(0x8000DBBCu, hle_fn_8000D870);
    LFS(1, sp + 124);
    LFS(2, sp + 120);
    BL(0x8000DBC8u, hle_fn_801611C0);
    NV_R(25, R(3) & 0xFFFFu);
    R(3) = (sp + 18);
    NV_R(26, (int16_t)R(25));
    NV_R(26, R(26) + 16384);
    gm_set_u16(sp + 18, R(26));
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B0F8);
    FS(1, F(0) * F(1));
    BL(0x8000DBECu, hle_CosFIdx__Q24nw4r4mathFf);
    F(0) = frsp(F(1));
    gm_set_u16(sp + 16, R(26));
    R(3) = (sp + 16);
    FS(0, F(0) * F(31));
    STFS(sp + 112, 0);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B0F8);
    FS(1, F(0) * F(1));
    BL(0x8000DC10u, hle_SinFIdx__Q24nw4r4mathFf);
    F(1) = frsp(F(1));
    LFS(0, R(31) + 0);
    LFS(2, sp + 112);
    NV_R(29, 0xCC010000u);
    NV_R(30, 1024);
    FS(3, F(1) * F(31));
    LFS(1, R(31) + 4);
    FS(5, F(0) - F(2));
    STFS(sp + 116, 3);
    FS(4, F(1) - F(3));
    STFS(GX_FIFO, 5);
    STFS(GX_FIFO, 4);
    R(0) = gm_u16(R(31) + 8);
    gm_set_u16(GX_FIFO, R(0));
    gm_set_u16(GX_FIFO, R(30));
    LFS(0, R(31) + 0);
    LFS(1, R(31) + 4);
    FS(2, F(0) + F(2));
    STFS(sp + 104, 5);
    FS(0, F(1) + F(3));
    STFS(GX_FIFO, 2);
    STFS(GX_FIFO, 0);
    R(0) = gm_u16(R(31) + 8);
    NV_R(31, R(31) + 12);
    gm_set_u16(GX_FIFO, R(0));
    gm_set_u16(GX_FIFO, R(28));
    R(0) = gm_u16(R(23) + 3124);
    STFS(sp + 108, 4);
    { uint32_t a_ = R(0); R(24) = a_ + 0xFFFFFFFCu; ctx->xer_ca = R(24) < a_; }
    CR0(ctx, R(24));
    STFS(sp + 96, 2);
    STFS(sp + 100, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(30, F_8042B0F8);
        NV_R(27, (sp + 14));
        NV_R(26, (sp + 12));
        for (;;) {
            if (CMPS(R(24), 0) == 0) break;
            GM_LOOP();
            R(4) = R(31);
            R(3) = (sp + 88);
            R(5) = R(31) + 12;
            BL(0x8000DCB0u, hle_fn_8000D870);
            LFS(1, sp + 92);
            LFS(2, sp + 88);
            BL(0x8000DCBCu, hle_fn_801611C0);
            NV_R(23, R(3) & 0xFFFFu);
            R(4) = (int16_t)R(25);
            NV_R(25, (int16_t)R(23));
            NV_R(25, R(25) - R(4));
            R(0) = (int16_t)R(25);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
            NV_R(25, R(3) + 16384);
            NV_R(25, R(25) + R(4));
            gm_set_u16(sp + 14, R(25));
            psq_l(ctx, base, 0, R(27) + 0, 1, 3);
            FS(1, F(30) * F(0));
            BL(0x8000DCECu, hle_CosFIdx__Q24nw4r4mathFf);
            F(0) = frsp(F(1));
            gm_set_u16(sp + 12, R(25));
            FS(0, F(0) * F(31));
            STFS(sp + 80, 0);
            psq_l(ctx, base, 0, R(26) + 0, 1, 3);
            FS(1, F(30) * F(0));
            BL(0x8000DD08u, hle_SinFIdx__Q24nw4r4mathFf);
            F(3) = frsp(F(1));
            LFS(0, R(31) + 0);
            LFS(2, sp + 80);
            NV_R(25, R(23));
            LFS(1, R(31) + 4);
            NV_R(24, R(24) + -2);
            FS(3, F(3) * F(31));
            FS(5, F(0) - F(2));
            STFS(sp + 84, 3);
            FS(4, F(1) - F(3));
            STFS(R(29) + -32768, 5);
            STFS(R(29) + -32768, 4);
            R(0) = gm_u16(R(31) + 8);
            gm_set_u16(R(29) + -32768, R(0));
            gm_set_u16(R(29) + -32768, R(30));
            LFS(0, R(31) + 0);
            LFS(1, R(31) + 4);
            FS(2, F(0) + F(2));
            STFS(sp + 72, 5);
            FS(0, F(1) + F(3));
            STFS(R(29) + -32768, 2);
            STFS(R(29) + -32768, 0);
            R(0) = gm_u16(R(31) + 8);
            NV_R(31, R(31) + 12);
            gm_set_u16(R(29) + -32768, R(0));
            STFS(sp + 76, 4);
            STFS(sp + 64, 2);
            STFS(sp + 68, 0);
            gm_set_u16(R(29) + -32768, R(28));
        }
    }
    NV_R(23, (int16_t)R(25));
    R(3) = (sp + 10);
    NV_R(23, R(23) + 16384);
    gm_set_u16(sp + 10, R(23));
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B0F8);
    FS(1, F(0) * F(1));
    BL(0x8000DDA4u, hle_CosFIdx__Q24nw4r4mathFf);
    F(0) = frsp(F(1));
    gm_set_u16(sp + 8, R(23));
    R(3) = (sp + 8);
    FS(0, F(0) * F(31));
    STFS(sp + 56, 0);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B0F8);
    FS(1, F(0) * F(1));
    BL(0x8000DDC8u, hle_SinFIdx__Q24nw4r4mathFf);
    F(1) = frsp(F(1));
    LFS(0, R(31) + 0);
    LFS(2, sp + 56);
    R(5) = 0xCC010000u;
    R(3) = 1024;
    R(0) = 0;
    FS(3, F(1) * F(31));
    LFS(1, R(31) + 4);
    FS(5, F(0) - F(2));
    STFS(sp + 60, 3);
    FS(4, F(1) - F(3));
    STFS(GX_FIFO, 5);
    STFS(GX_FIFO, 4);
    R(4) = gm_u16(R(31) + 8);
    gm_set_u16(GX_FIFO, R(4));
    gm_set_u16(GX_FIFO, R(3));
    LFS(0, R(31) + 0);
    LFS(1, R(31) + 4);
    FS(2, F(0) + F(2));
    STFS(sp + 48, 5);
    FS(0, F(1) + F(3));
    STFS(GX_FIFO, 2);
    STFS(GX_FIFO, 0);
    R(3) = gm_u16(R(31) + 8);
    gm_set_u16(GX_FIFO, R(3));
    STFS(sp + 52, 4);
    STFS(sp + 40, 2);
    STFS(sp + 44, 0);
    gm_set_u16(GX_FIFO, R(0));
    R(11) = (sp + 272);
}
/* 0x8000DE70 (by use) - 232 bytes; calls fn_80007510, m3d::InitTexObjWithResTex, fn_8016A2A0, fn_8016A0F0 */
static void proc_0de70(GM_CTX) {
    I2_FN(0x8000DE70u); gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    STFS(R(3) + 3120, 1);
    gm_set_u16(R(3) + 3124, R(0));
    BL(0x8000DEB4u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(29) + 0);
    R(3) = R(28) + 8;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(5) = 1;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    BL(0x8000DEE8u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x8000DF24u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000DF34u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x8000DF00u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000DF10u, hle_fn_8016A0F0);
    }
    R(3) = 1;
}
/* 0x8000DF60 (by use) - 200 bytes; calls fn_8000D8A0 */
static void proc_0df60(GM_CTX) {
    I2_FN(0x8000DF60u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    R(0) = 0;
    gm_set_u16(R(3) + 3124, R(0));
    NV_R(31, R(4));
    NV_R(25, R(3));
    LFS(0, R(4) + 0);
    NV_R(26, R(5));
    STFS(R(3) + 48, 0);
    NV_R(28, R(3) + 3120);
    NV_R(29, R(3) + 60);
    NV_R(30, R(4) + 12);
    LFS(0, R(4) + 4);
    NV_R(27, 0);
    STFS(R(3) + 52, 0);
    R(0) = gm_u16(R(4) + 8);
    gm_set_u16(R(3) + 56, R(0));
    for (;;) {
        if (CMPU(R(30), R(26)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8000DFC0u, hle_fn_8000D8A0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(30) + 0);
            NV_R(31, R(30));
            STFS(R(29) + 0, 0);
            NV_R(27, R(27) + 2);
            LFS(0, R(30) + 4);
            STFS(R(29) + 4, 0);
            R(0) = gm_u16(R(30) + 8);
            gm_set_u16(R(29) + 8, R(0));
            NV_R(29, R(29) + 12);
            if (CMPU(R(29), R(28)) == 0) break;
        }
        NV_R(30, R(30) + 12);
    }
    if (CMPS(R(27), 0) == 0) {
        R(11) = (sp + 48);
        return;
    }
    R(0) = R(27) + 2;
    gm_set_u16(R(25) + 3124, R(0));
    R(11) = (sp + 48);
}
/* 0x8000E030 (by use) - 48 bytes */
static void proc_0e030(GM_CTX) {
    R(0) = gm_u8(R(3) + 56);
    R(3) = gm_u32(R(3) + 48);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(1, F_8042B100);
    R(0) = R(3) + R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        LFS(0, R(3) + 0);
        R(3) = R(3) + 8;
        FS(1, F(1) + F(0));
        if (CMPU(R(3), R(0)) >= 0) return;
        GM_LOOP();
    }
}
/* 0x8000E060 (by use) - 2016 bytes; calls GXLoadTexObj_801C74C0, GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, m3d::DisableIndirectTexturing, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20, GXSetTexCoordGen2_801C47D0 .. */
static void proc_0e060(GM_CTX) {
    I2_FN(0x8000E060u); gptr sp = gm_frame_sp;
    int skip_8000e7d0_x8000e420 = 0;
    R(11) = (sp + 320);
    R(0) = gm_u8(R(3) + 56);
    NV_R(28, R(3));
    if (CMPU(R(0), 0x2u) < 0) {
        R(11) = (sp + 320);
        return;
    }
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x8000E0E8u, GXLoadTexObj_801C74C0);
    BL(0x8000E0ECu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000E0F8u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8000E104u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000E11Cu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 2;
    R(7) = 14;
    BL(0x8000E134u, GXSetVtxAttrFmt_801C40B0);
    BL(0x8000E138u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 0;
    BL(0x8000E140u, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x8000E148u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000E164u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    BL(0x8000E16Cu, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8000E174u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8000E18Cu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x8000E1A0u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 8;
    R(6) = 2;
    R(7) = 4;
    BL(0x8000E1B8u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 7;
    R(5) = 4;
    R(6) = 1;
    R(7) = 7;
    BL(0x8000E1D0u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000E1ECu, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8000E208u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    BL(0x8000E210u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8000E224u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x8000E234u, GXSetZMode_801C8E70);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000E24Cu, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B100);
    NV_R(25, 0);
    gm_set_u32(sp + 48, R(25));
    R(4) = (sp + 48);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8000E270u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8000E280u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 2;
    BL(0x8000E288u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8000E290u, GXSetDither_801C8F90);
    R(0) = gm_u32(R(28) + 40);
    R(4) = (sp + 44);
    gm_set_u32(sp + 44, R(0));
    R(3) = 1;
    BL(0x8000E2A4u, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(28) + 44);
    R(4) = (sp + 40);
    gm_set_u32(sp + 40, R(0));
    R(3) = 2;
    BL(0x8000E2B8u, GXSetTevColor_801C8430);
    BL(0x8000E2BCu, hle_fn_80164B30);
    gm_set_u32(sp + 52, R(3));
    R(3) = (sp + 52);
    R(4) = (sp + 208);
    BL(0x8000E2CCu, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    LFS(0, F_8042B100);
    R(3) = R(28);
    STFS(sp + 220, 0);
    R(4) = (sp + 160);
    STFS(sp + 236, 0);
    STFS(sp + 252, 0);
    BL(0x8000E2E8u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = (sp + 160);
    R(4) = (sp + 208);
    R(5) = R(3);
    BL(0x8000E2F8u, PSMTXConcat_801C0540);
    R(3) = (sp + 160);
    R(4) = 0;
    BL(0x8000E304u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8000E30Cu, GXSetCurrentMtx_801C9A60);
    R(3) = R(28);
    BL(0x8000E314u, hle_fn_8000E030);
    NV_R(31, gm_u32(R(28) + 48));
    R(3) = (sp + 38);
    LFS(0, F_8042B104);
    R(0) = gm_s16(R(31) + 4);
    LFS(31, R(31) + 0);
    FS(27, F(1) + F(0));
    NV_R(30, R(0) & 0xFFFFu);
    NV_R(21, R(30) + 16384);
    gm_set_u16(sp + 38, R(21));
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    NV_R(31, R(31) + 8);
    LFS(0, F_8042B108);
    FS(1, F(0) * F(1));
    BL(0x8000E34Cu, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 36, R(21));
    R(3) = (sp + 36);
    FMR(22, 1);
    psq_l(ctx, base, 1, R(3) + 0, 1, 3);
    LFS(0, F_8042B108);
    FS(1, F(0) * F(1));
    BL(0x8000E368u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, F_8042B104);
    R(3) = 152;
    LFS(0, F_8042B100);
    R(4) = 0;
    FS(3, F(2) * F(1));
    R(5) = gm_u8(R(28) + 56);
    FS(1, F(2) * F(22));
    STFS(sp + 136, 0);
    R(0) = R(5) + 9;
    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
    STFS(sp + 152, 1);
    R(5) = rotl32(R(0), 1) & 0xFFFEu;
    STFS(sp + 156, 3);
    STFS(sp + 144, 4);
    STFS(sp + 148, 2);
    STFS(sp + 140, 0);
    BL(0x8000E3B0u, GXBegin_801C5570);
    LFS(0, F_8042B10C);
    FS(1, F(27) * F(0));
    BL(0x8000E3BCu, __cvt_fp2unsigned_802DCC4C);
    NV_R(26, 0xCC010000u);
    LFS(0, sp + 144);
    STFS(GX_FIFO, 0);
    NV_R(27, 16384);
    LFS(0, sp + 148);
    NV_R(24, (sp + 34));
    STFS(GX_FIFO, 0);
    NV_R(23, (sp + 32));
    LFS(0, sp + 152);
    NV_R(22, (sp + 30));
    gm_set_u16(GX_FIFO, R(27));
    NV_R(21, (sp + 28));
    LFS(1, sp + 156);
    gm_set_u16(GX_FIFO, R(3));
    LFS(28, F_8042B108);
    STFS(GX_FIFO, 0);
    LFS(23, F_8042B104);
    STFS(GX_FIFO, 1);
    LFS(22, F_8042B10C);
    gm_set_u16(GX_FIFO, R(25));
    gm_set_u16(GX_FIFO, R(3));
    R(0) = gm_u8(R(28) + 56);
    R(3) = gm_u32(R(28) + 48);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    NV_R(20, R(3) + R(0));
    for (;;) {
        gm_set_u16(sp + 34, R(30));
        FS(27, F(27) - F(31));
        psq_l(ctx, base, 0, R(24) + 0, 1, 3);
        FS(1, F(28) * F(0));
        BL(0x8000E434u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 32, R(30));
        FMR(24, 1);
        psq_l(ctx, base, 0, R(23) + 0, 1, 3);
        FS(1, F(28) * F(0));
        BL(0x8000E448u, hle_SinFIdx__Q24nw4r4mathFf);
        R(0) = gm_s16(R(31) + 4);
        FS(4, F(31) * F(24));
        FS(3, F(31) * F(1));
        LFS(2, sp + 136);
        NV_R(29, R(0) & 0xFFFFu);
        LFS(0, sp + 140);
        R(0) = R(29) - R(30);
        R(0) = (int16_t)R(0);
        R(0) = rotl32(R(0), 31) & 0xFFFFu;
        FS(1, F(4) + F(2));
        R(3) = R(30) + R(0);
        FS(0, F(3) + F(0));
        NV_R(30, R(3) + 16384);
        gm_set_u16(sp + 30, R(30));
        STFS(sp + 128, 1);
        STFS(sp + 132, 0);
        psq_l(ctx, base, 0, R(22) + 0, 1, 3);
        FS(1, F(28) * F(0));
        BL(0x8000E494u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 28, R(30));
        FMR(24, 1);
        psq_l(ctx, base, 0, R(21) + 0, 1, 3);
        FS(1, F(28) * F(0));
        BL(0x8000E4A8u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(6, F(23) * F(1));
        LFS(5, sp + 128);
        FS(0, F(23) * F(24));
        LFS(4, sp + 132);
        FS(1, F(27) * F(22));
        ctx->f[2].u = ctx->f[6].u ^ 0x8000000000000000ull;
        ctx->f[7].u = ctx->f[0].u ^ 0x8000000000000000ull;
        FS(3, F(0) + F(5));
        F(0) = frsp(F(2));
        F(2) = frsp(F(7));
        STFS(sp + 120, 3);
        FS(3, F(6) + F(4));
        FS(0, F(0) + F(4));
        FS(2, F(2) + F(5));
        STFS(sp + 124, 3);
        STFS(sp + 112, 2);
        STFS(sp + 116, 0);
        BL(0x8000E4F0u, __cvt_fp2unsigned_802DCC4C);
        LFS(0, sp + 112);
        NV_R(30, R(29));
        STFS(R(26) + -32768, 0);
        LFS(0, sp + 116);
        STFS(R(26) + -32768, 0);
        LFS(2, sp + 128);
        gm_set_u16(R(26) + -32768, R(27));
        LFS(1, sp + 132);
        gm_set_u16(R(26) + -32768, R(3));
        LFS(0, sp + 120);
        STFS(R(26) + -32768, 0);
        LFS(0, sp + 124);
        STFS(R(26) + -32768, 0);
        gm_set_u16(R(26) + -32768, R(25));
        gm_set_u16(R(26) + -32768, R(3));
        LFS(31, R(31) + 0);
        NV_R(31, R(31) + 8);
        STFS(sp + 136, 2);
        STFS(sp + 140, 1);
        if (CMPU(R(31), R(20)) < 0) {
            GM_LOOP();
            continue;
        }
        LFS(26, R(28) + 52);
        F(29) = frsp(F(2));
        LFS(0, F_8042B110);
        F(30) = frsp(F(1));
        FS(31, F(31) - F(26));
        STFS(sp + 104, 2);
        LFS(28, F_8042B108);
        STFS(sp + 108, 1);
        NV_R(21, (sp + 26));
        FS(25, F(31) * F(0));
        LFS(31, F_8042B104);
        NV_R(22, (int16_t)R(29));
        LFS(23, F_8042B10C);
        NV_R(23, (sp + 24));
        NV_R(24, (sp + 22));
        NV_R(25, (sp + 20));
        NV_R(26, (sp + 18));
        NV_R(27, (sp + 16));
        NV_R(18, R(29) + 16384);
        NV_R(20, 28672);
        NV_R(19, 0);
        NV_R(31, 0xCC010000u);
        NV_R(30, 16384);
        NV_R(28, 0);
        for (;;) {
            gm_set_u16(sp + 26, R(20));
            psq_l(ctx, base, 0, R(21) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E5B4u, hle_CosFIdx__Q24nw4r4mathFf);
            FS(21, F(1) * F(25));
            gm_set_u16(sp + 24, R(22));
            FS(21, F(21) + F(25));
            FS(24, F(27) - F(21));
            psq_l(ctx, base, 0, R(23) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E5D0u, hle_CosFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 22, R(22));
            FMR(22, 1);
            psq_l(ctx, base, 0, R(24) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E5E4u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(0, F(21) * F(1));
            gm_set_u16(sp + 20, R(20));
            FS(2, F(21) * F(22));
            FS(0, F(0) + F(30));
            FS(1, F(2) + F(29));
            STFS(sp + 100, 0);
            STFS(sp + 96, 1);
            psq_l(ctx, base, 0, R(25) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E60Cu, hle_SinFIdx__Q24nw4r4mathFf);
            FS(21, F(26) * F(1));
            gm_set_u16(sp + 18, R(18));
            FS(21, F(21) + F(31));
            psq_l(ctx, base, 0, R(26) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E624u, hle_CosFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 16, R(18));
            FMR(22, 1);
            psq_l(ctx, base, 0, R(27) + 0, 1, 3);
            FS(1, F(28) * F(0));
            BL(0x8000E638u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(6, F(21) * F(1));
            LFS(5, sp + 96);
            FS(0, F(21) * F(22));
            LFS(4, sp + 100);
            FS(1, F(24) * F(23));
            ctx->f[2].u = ctx->f[6].u ^ 0x8000000000000000ull;
            ctx->f[7].u = ctx->f[0].u ^ 0x8000000000000000ull;
            FS(3, F(0) + F(5));
            F(0) = frsp(F(2));
            F(2) = frsp(F(7));
            STFS(sp + 88, 3);
            FS(3, F(6) + F(4));
            FS(0, F(0) + F(4));
            FS(2, F(2) + F(5));
            STFS(sp + 92, 3);
            STFS(sp + 80, 2);
            STFS(sp + 84, 0);
            BL(0x8000E680u, __cvt_fp2unsigned_802DCC4C);
            LFS(0, sp + 80);
            NV_R(19, R(19) + 1);
            STFS(R(31) + -32768, 0);
            LFS(0, sp + 84);
            NV_R(20, R(20) + -4096);
            STFS(R(31) + -32768, 0);
            LFS(1, sp + 96);
            gm_set_u16(R(31) + -32768, R(30));
            LFS(0, sp + 100);
            gm_set_u16(R(31) + -32768, R(3));
            LFS(2, sp + 88);
            STFS(R(31) + -32768, 2);
            LFS(2, sp + 92);
            STFS(R(31) + -32768, 2);
            gm_set_u16(R(31) + -32768, R(28));
            gm_set_u16(R(31) + -32768, R(3));
            STFS(sp + 136, 1);
            STFS(sp + 140, 0);
            if (CMPU(R(19), 0x8u) < 0) {
                GM_LOOP();
                continue;
            }
            gm_set_u16(sp + 14, R(29));
            R(3) = (sp + 14);
            psq_l(ctx, base, 1, R(3) + 0, 1, 3);
            LFS(0, F_8042B108);
            FS(1, F(0) * F(1));
            BL(0x8000E6E8u, hle_CosFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 12, R(29));
            R(3) = (sp + 12);
            FMR(24, 1);
            psq_l(ctx, base, 1, R(3) + 0, 1, 3);
            LFS(0, F_8042B108);
            FS(1, F(0) * F(1));
            BL(0x8000E704u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(3, F_8042B104);
            NV_R(30, R(29) + 16384);
            LFS(2, sp + 136);
            R(3) = (sp + 10);
            FS(4, F(3) * F(24));
            LFS(0, sp + 140);
            FS(3, F(3) * F(1));
            gm_set_u16(sp + 10, R(30));
            FS(1, F(4) + F(2));
            FS(0, F(3) + F(0));
            STFS(sp + 72, 1);
            STFS(sp + 76, 0);
            psq_l(ctx, base, 1, R(3) + 0, 1, 3);
            LFS(0, F_8042B108);
            FS(1, F(0) * F(1));
            BL(0x8000E744u, hle_CosFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 8, R(30));
            R(3) = (sp + 8);
            FMR(24, 1);
            psq_l(ctx, base, 1, R(3) + 0, 1, 3);
            LFS(0, F_8042B108);
            FS(1, F(0) * F(1));
            BL(0x8000E760u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(2, F_8042B104);
            R(4) = 0xCC010000u;
            LFS(5, sp + 72);
            R(3) = 16384;
            FS(0, F(2) * F(24));
            LFS(3, sp + 76);
            FS(2, F(2) * F(1));
            R(0) = 0;
            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
            ctx->f[6].u = ctx->f[2].u ^ 0x8000000000000000ull;
            FS(4, F(0) + F(5));
            F(1) = frsp(F(1));
            F(0) = frsp(F(6));
            STFS(sp + 64, 4);
            FS(2, F(2) + F(3));
            FS(1, F(1) + F(5));
            FS(0, F(0) + F(3));
            STFS(sp + 68, 2);
            STFS(GX_FIFO, 1);
            STFS(GX_FIFO, 0);
            gm_set_u16(GX_FIFO, R(3));
            gm_set_u16(GX_FIFO, R(0));
            STFS(GX_FIFO, 4);
            STFS(GX_FIFO, 2);
            gm_set_u16(GX_FIFO, R(0));
            STFS(sp + 56, 1);
            STFS(sp + 60, 0);
            gm_set_u16(GX_FIFO, R(0));
            skip_8000e7d0_x8000e420 = 1; break;
        }
        if (skip_8000e7d0_x8000e420) { skip_8000e7d0_x8000e420 = 0; break; }
    }
    R(11) = (sp + 320);
}
/* 0x8000E840 (by use) - 204 bytes; calls fn_80007510, fn_802C7B70, fn_8016A2A0, fn_8016A0F0 */
static void proc_0e840(GM_CTX) {
    I2_FN(0x8000E840u);
    R(0) = 0;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    R(4) = R(7);
    NV_R(28, R(3));
    gm_set_u8(R(3) + 56, R(0));
    BL(0x8000E880u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = R(29);
    R(3) = R(28) + 8;
    BL(0x8000E89Cu, hle_fn_802C7B70);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(28);
        R(5) = R(31);
        R(4) = 0;
        BL(0x8000E8D8u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 6;
        R(5) = 1;
        BL(0x8000E8E8u, hle_fn_8016A0F0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = 0;
        BL(0x8000E8B4u, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x8000E8C4u, hle_fn_8016A0F0);
    }
    R(3) = 1;
}
/* 0x8000E910 (by use) - 732 bytes; calls GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0, GXSetVtxAttrFmt_801C40B0, fn_802D0E50, Screen::SetProjectionGX, PSMTXScale_801C0C60, PSMTXTransApply_801C0C10, GXLoadPosMtxImm_801C9940 .. */
static void proc_0e910(GM_CTX) {
    I2_FN(0x8000E910u); gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(31, R(4));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(3));
    BL(0x8000E94Cu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8000E958u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8000E970u, GXSetVtxAttrFmt_801C40B0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = 13;
        R(4) = 1;
        BL(0x8000E984u, GXSetVtxDesc_801C37C0);
        R(3) = 0;
        R(4) = 13;
        R(5) = 1;
        R(6) = 0;
        R(7) = 0;
        BL(0x8000E99Cu, GXSetVtxAttrFmt_801C40B0);
    }
    R(0) = gm_u8(D_80429BC8);
    NV_R(31, gm_u32(D_8042AED0));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80350000u;
        LFS(0, F_8042B118);
        R(3) = D_80351690;
        R(0) = 1;
        STFS(D_80351690, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(D_80429BC8, R(0));
    }
    R(0) = gm_u8(D_80429BC9);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_8042B11C);
        R(3) = D_80429BD0;
        R(0) = 1;
        STFS(D_80429BD0, 0);
        STFS(R(3) + 4, 0);
        gm_set_u8(D_80429BC9, R(0));
    }
    do {
        R(4) = R(31);
        R(3) = (sp + 64);
        BL(0x8000E9FCu, hle_fn_802D0E50);
        R(0) = gm_u16(sp + 116);
        R(3) = R(0) | 0x40u;
        gm_set_u16(sp + 116, R(3));
        if (CMPS(R(28), 0) == 0) {
            R(0) = gm_u32(sp + 68);
            if (CMPS(R(0), 0) == 0) break;
            R(3) = R(3) | 0x1u;
            R(0) = 0;
            gm_set_u16(sp + 116, R(3));
            gm_set_u32(sp + 68, R(0));
            break;
        }
        R(0) = gm_u32(sp + 68);
        if (CMPS(R(0), 1) == 0) break;
        R(3) = R(3) | 0x1u;
        R(0) = 1;
        gm_set_u16(sp + 116, R(3));
        gm_set_u32(sp + 68, R(0));
    } while (0);
    R(3) = 0x80350000u;
    R(4) = D_80429BD0;
    R(5) = D_80351690;
    LFS(4, D_80351690);
    LFS(6, F_8042B118);
    R(0) = 0;
    LFS(5, F_8042B120);
    R(3) = (sp + 64);
    LFS(3, R(5) + 4);
    LFS(2, R(5) + 8);
    LFS(1, D_80429BD0);
    LFS(0, R(4) + 4);
    gm_set_u32(sp + 64, R(0));
    STFS(sp + 88, 6);
    STFS(sp + 92, 5);
    STFS(sp + 104, 4);
    STFS(sp + 108, 3);
    STFS(sp + 112, 2);
    STFS(sp + 96, 1);
    STFS(sp + 100, 0);
    BL(0x8000EAA0u, hle_SetProjectionGX__Q23EGG6ScreenCFv);
    LFS(1, R(31) + 12);
    R(4) = 0x43300000u;
    LFS(0, R(31) + 8);
    R(3) = (sp + 16);
    ctx->f[1].u = fctiw_bits(F(1), 1);
    gm_set_u32(sp + 208, R(4));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    LFD(4, D_8042B130);
    STFD(sp + 200, 1);
    LFS(1, R(30) + 4);
    R(0) = gm_u32(sp + 204);
    STFD(sp + 216, 0);
    R(0) = R(0) & 0xFFFFu;
    LFS(0, R(30) + 0);
    gm_set_u32(sp + 212, R(0));
    R(5) = gm_u32(sp + 220);
    LFD(2, sp + 208);
    R(0) = R(5) & 0xFFFFu;
    gm_set_u32(sp + 228, R(0));
    FS(2, F(2) - F(4));
    LFS(3, F_8042B118);
    gm_set_u32(sp + 224, R(4));
    FS(2, F(1) * F(2));
    LFD(1, sp + 224);
    FS(1, F(1) - F(4));
    STFS(sp + 12, 2);
    FS(1, F(0) * F(1));
    STFS(sp + 8, 1);
    BL(0x8000EB14u, PSMTXScale_801C0C60);
    if (CMPS(R(28), 0) != 0) {
        LFS(1, F_8042B11C);
        R(3) = (sp + 16);
        FMR(3, 31);
        R(4) = R(3);
        FMR(2, 1);
        BL(0x8000EB34u, PSMTXTransApply_801C0C10);
        LFS(1, F_8042B11C);
        R(3) = (sp + 16);
        LFS(3, F_8042B124);
        R(4) = R(3);
        FMR(2, 1);
        BL(0x8000EB4Cu, PSMTXTransApply_801C0C10);
    } else {
        LFS(1, sp + 8);
        R(3) = (sp + 16);
        LFS(0, sp + 12);
        FMR(3, 31);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(2, F_8042B128);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        R(4) = R(3);
        FS(1, F(2) * F(1));
        FS(2, F(2) * F(0));
        BL(0x8000EB7Cu, PSMTXTransApply_801C0C10);
        LFS(1, F_8042B11C);
        R(3) = (sp + 16);
        LFS(3, F_8042B124);
        R(4) = R(3);
        FMR(2, 1);
        BL(0x8000EB94u, PSMTXTransApply_801C0C10);
    }
    R(3) = (sp + 16);
    LFS(1, R(29) + 0);
    LFS(2, R(29) + 4);
    R(4) = R(3);
    LFS(3, F_8042B11C);
    BL(0x8000EBACu, PSMTXTransApply_801C0C10);
    R(3) = (sp + 16);
    R(4) = 0;
    BL(0x8000EBB8u, GXLoadPosMtxImm_801C9940);
    R(3) = (sp + 16);
    R(4) = 0;
    BL(0x8000EBC4u, GXLoadNrmMtxImm_801C99C0);
}
/* 0x8000EBF0 (by use) - 480 bytes; calls GXBegin_801C5570 */
static void proc_0ebf0(GM_CTX) {
    I2_FN(0x8000EBF0u);
    R(5) = 4;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 128;
    BL(0x8000EC1Cu, GXBegin_801C5570);
    if (CMPS(R(30), 0) == 0) {
        R(3) = 0xCC010000u;
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B118);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        if (CMPS(R(31), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(3) + -32768, R(0));
            gm_set_u8(R(3) + -32768, R(0));
        }
        R(3) = 0xCC010000u;
        LFS(0, F_8042B118);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B118);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        if (CMPS(R(31), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(3) + -32768, R(0));
            R(0) = 0;
            gm_set_u8(R(3) + -32768, R(0));
        }
        R(3) = 0xCC010000u;
        LFS(0, F_8042B118);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        if (CMPS(R(31), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(3) + -32768, R(0));
            gm_set_u8(R(3) + -32768, R(0));
        }
        R(3) = 0xCC010000u;
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        LFS(0, F_8042B11C);
        STFS(GX_FIFO, 0);
        if (CMPS(R(31), 0) == 0) return;
        R(0) = 0;
        gm_set_u8(R(3) + -32768, R(0));
        R(0) = 1;
        gm_set_u8(R(3) + -32768, R(0));
        return;
    }
    R(3) = 0xCC010000u;
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    if (CMPS(R(31), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + -32768, R(0));
        gm_set_u8(R(3) + -32768, R(0));
    }
    R(3) = 0xCC010000u;
    LFS(0, F_8042B118);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    if (CMPS(R(31), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + -32768, R(0));
        R(0) = 0;
        gm_set_u8(R(3) + -32768, R(0));
    }
    R(3) = 0xCC010000u;
    LFS(0, F_8042B118);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B118);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    if (CMPS(R(31), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + -32768, R(0));
        gm_set_u8(R(3) + -32768, R(0));
    }
    R(3) = 0xCC010000u;
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B118);
    STFS(GX_FIFO, 0);
    LFS(0, F_8042B11C);
    STFS(GX_FIFO, 0);
    if (CMPS(R(31), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + -32768, R(0));
    R(0) = 1;
    gm_set_u8(R(3) + -32768, R(0));
}
/* 0x8000EDD0 (by use) - 20 bytes */
static void proc_0edd0(GM_CTX) {
    R(3) = gm_u32(D_8042AED0);
    R(12) = gm_u32(R(3) + 56);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8000EDF0 (by use) - 192 bytes; calls fn_8000E910, fn_8000EBF0, fn_8000EDD0 */
static void proc_0edf0(GM_CTX) {
    I2_FN(0x8000EDF0u); gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(D_80429BD8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_8042B11C);
        R(3) = D_80429BE0;
        R(0) = 1;
        STFS(D_80429BE0, 0);
        STFS(R(3) + 4, 0);
        gm_set_u8(D_80429BD8, R(0));
    }
    R(0) = gm_u8(D_80429BE8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_8042B118);
        R(3) = D_80429BF0;
        R(0) = 1;
        STFS(D_80429BF0, 0);
        STFS(R(3) + 4, 0);
        gm_set_u8(D_80429BE8, R(0));
    }
    R(5) = gm_u32(D_80429BF0);
    R(3) = R(30);
    R(8) = gm_u32(D_80429BF4);
    R(4) = R(31);
    R(7) = gm_u32(D_80429BE0);
    R(6) = (sp + 8);
    R(0) = gm_u32(D_80429BE4);
    gm_set_u32(sp + 8, R(5));
    R(5) = (sp + 16);
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(0));
    BL(0x8000EE88u, hle_fn_8000E910);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8000EE94u, hle_fn_8000EBF0);
    BL(0x8000EE98u, hle_fn_8000EDD0);
}
/* 0x8000EEB0 (by use) - 112 bytes; calls fn_8000E910, fn_8000EBF0, fn_8000EDD0 */
static void proc_0eeb0(GM_CTX) {
    I2_FN(0x8000EEB0u); gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(7) = gm_u32(R(6) + 0);
    R(0) = gm_u32(R(6) + 4);
    R(6) = (sp + 8);
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 8, R(7));
    R(7) = gm_u32(R(5) + 0);
    R(0) = gm_u32(R(5) + 4);
    R(5) = (sp + 16);
    gm_set_u32(sp + 20, R(0));
    gm_set_u32(sp + 16, R(7));
    BL(0x8000EEF8u, hle_fn_8000E910);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8000EF04u, hle_fn_8000EBF0);
    BL(0x8000EF08u, hle_fn_8000EDD0);
}
/* 0x8000EF20 (by use) - 160 bytes; calls fn_8000E910, GXSetTexCoordGen2_801C47D0, GXLoadTexMtxImm_801C9A80, fn_8000EBF0, fn_8000EDD0 */
static void proc_0ef20(GM_CTX) {
    I2_FN(0x8000EF20u); gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = 1;
    NV_R(30, R(3));
    R(7) = gm_u32(R(6) + 0);
    R(0) = gm_u32(R(6) + 4);
    R(6) = (sp + 8);
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 8, R(7));
    R(7) = gm_u32(R(5) + 0);
    R(0) = gm_u32(R(5) + 4);
    R(5) = (sp + 16);
    gm_set_u32(sp + 20, R(0));
    gm_set_u32(sp + 16, R(7));
    BL(0x8000EF6Cu, hle_fn_8000E910);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 30;
    R(7) = 0;
    R(8) = 125;
    BL(0x8000EF88u, GXSetTexCoordGen2_801C47D0);
    R(3) = R(31);
    R(4) = 30;
    R(5) = 0;
    BL(0x8000EF98u, GXLoadTexMtxImm_801C9A80);
    R(3) = R(30);
    R(4) = 1;
    BL(0x8000EFA4u, hle_fn_8000EBF0);
    BL(0x8000EFA8u, hle_fn_8000EDD0);
}
/* 0x8000EFC0 (by use) - 100 bytes */
static void proc_0efc0(GM_CTX) {
    R(8) = 0;
    R(0) = 32;
    gm_set_u8(R(3) + 0, R(4));
    gm_set_u8(R(3) + 1, R(5));
    gm_set_u16(R(3) + 2, R(6));
    gm_set_u16(R(3) + 4, R(7));
    gm_set_u8(R(3) + 6, R(8));
    gm_set_u8(R(3) + 7, R(8));
    gm_set_u8(R(3) + 8, R(8));
    gm_set_u8(R(3) + 9, R(8));
    gm_set_u16(R(3) + 10, R(8));
    gm_set_u32(R(3) + 12, R(8));
    gm_set_u8(R(3) + 16, R(8));
    gm_set_u8(R(3) + 17, R(8));
    gm_set_u8(R(3) + 18, R(8));
    gm_set_u8(R(3) + 19, R(8));
    gm_set_u8(R(3) + 20, R(8));
    gm_set_u8(R(3) + 21, R(8));
    gm_set_u8(R(3) + 22, R(8));
    gm_set_u8(R(3) + 23, R(8));
    gm_set_u8(R(3) + 24, R(8));
    gm_set_u8(R(3) + 25, R(8));
    gm_set_u16(R(3) + 26, R(8));
    gm_set_u32(R(3) + 28, R(0));
}
/* 0x8000F030 (by use) - 188 bytes; calls fn_80168400, fn_80164C50, ResMdl::GetResMatNumEntries, ResMdl::GetResMat, ResMatMisc::SetLightSetIdx */
static void proc_0f030(GM_CTX) {
    I2_FN(0x8000F030u); gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8000F050u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    R(4) = R(30);
    R(5) = R(31);
    R(3) = S_LM_01MO_2;
    BL(0x8000F064u, hle_fn_80164C50);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = S_LM_02MO_2;
    BL(0x8000F074u, hle_fn_80164C50);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = S_LM_03MO_2;
    BL(0x8000F084u, hle_fn_80164C50);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = S_LM_04MO_2;
    BL(0x8000F094u, hle_fn_80164C50);
    NV_R(31, 0);
    for (;;) {
        R(3) = (sp + 12);
        BL(0x8000F0CCu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) return;
        GM_LOOP();
        R(4) = R(31);
        R(3) = (sp + 12);
        BL(0x8000F0A8u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        { uint32_t a_ = R(3); R(0) = a_ + 0x1Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(sp + 8, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = (sp + 8);
            R(4) = 2;
            BL(0x8000F0C0u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(31, R(31) + 1);
    }
}
/* 0x8000F0F0 (by use) - 180 bytes; calls ResMdl::GetResMatNumEntries, ResMdl::GetResMat, ResMatTevColor::GXSetTevColor, ResMatTevColor::DCStore */
static void proc_0f0f0(GM_CTX) {
    I2_FN(0x8000F0F0u); gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28);
        BL(0x8000F17Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) return;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(31);
        BL(0x8000F12Cu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 12, R(0));
        R(4) = R(29);
        R(3) = (sp + 12);
        R(0) = gm_u32(R(30) + 0);
        R(5) = (sp + 8);
        gm_set_u32(sp + 8, R(0));
        BL(0x8000F164u, hle_GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor);
        R(3) = (sp + 12);
        R(4) = 0;
        BL(0x8000F170u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
        NV_R(31, R(31) + 1);
    }
}
/* 0x8000F1B0 (by use) - 180 bytes; calls ResMdl::GetResMatNumEntries, ResMdl::GetResMat, ResMatTevColor::GXSetTevKColor, ResMatTevColor::DCStore */
static void proc_0f1b0(GM_CTX) {
    I2_FN(0x8000F1B0u); gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28);
        BL(0x8000F23Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) return;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(31);
        BL(0x8000F1ECu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 12, R(0));
        R(4) = R(29);
        R(3) = (sp + 12);
        R(0) = gm_u32(R(30) + 0);
        R(5) = (sp + 8);
        gm_set_u32(sp + 8, R(0));
        BL(0x8000F224u, hle_GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor);
        R(3) = (sp + 12);
        R(4) = 0;
        BL(0x8000F230u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
        NV_R(31, R(31) + 1);
    }
}
/* 0x8000F270 (by use) - 108 bytes; calls mAllocator_c::setup, fn_80007510 */
static void proc_0f270(GM_CTX) {
    I2_FN(0x8000F270u);
    NV_R(31, R(4));
    R(4) = R(5);
    R(5) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x8000F29Cu, hle_setup__12mAllocator_cFPvi);
    R(3) = R(30);
    R(4) = R(30) + 8;
    R(5) = 0;
    BL(0x8000F2ACu, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    gm_set_u32(R(30) + 36, R(31));
    R(3) = 1;
}
/* 0x8000F2E0 (by use) - 20 bytes */
static void proc_0f2e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 36);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8000F300 (by use) - 20 bytes */
static void proc_0f300(GM_CTX) {
    R(3) = gm_u32(R(3) + 36);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8000F320 (by use) - 72 bytes; calls fn_8016A5D0, scnLeaf_c::free */
static void proc_0f320(GM_CTX) {
    I2_FN(0x8000F320u);
    NV_R(31, R(3));
    BL(0x8000F338u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 28);
    if (CMPU(R(0), R(3)) == 0) return;
    R(0) = 0;
    gm_set_u32(R(31) + 36, R(0));
    R(3) = R(31);
    BL(0x8000F354u, hle_free__Q23m3d9scnLeaf_cFv);
}
/* 0x8000F370 (by use) - 108 bytes; calls mAllocator_c::setup, fn_80007510 */
static void proc_0f370(GM_CTX) {
    I2_FN(0x8000F370u);
    NV_R(31, R(4));
    R(4) = R(5);
    R(5) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x8000F39Cu, hle_setup__12mAllocator_cFPvi);
    R(3) = R(30);
    R(4) = R(30) + 8;
    R(5) = 0;
    BL(0x8000F3ACu, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    gm_set_u32(R(30) + 36, R(31));
    R(3) = 1;
}
/* 0x8000F3E0 (by use) - 32 bytes; calls fn_8000F570 */
static void proc_0f3e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 36);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = 6;
    R(5) = 0;
    R(6) = 0;
    hle_fn_8000F570(ctx, base);
}
/* 0x8000F400 (by use) - 4 bytes */
static void proc_0f400(GM_CTX) {
}
/* 0x8000F410 (by use) - 72 bytes; calls fn_8016A5D0, scnLeaf_c::free */
static void proc_0f410(GM_CTX) {
    I2_FN(0x8000F410u);
    NV_R(31, R(3));
    BL(0x8000F428u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 28);
    if (CMPU(R(0), R(3)) == 0) return;
    R(0) = 0;
    gm_set_u32(R(31) + 36, R(0));
    R(3) = R(31);
    BL(0x8000F444u, hle_free__Q23m3d9scnLeaf_cFv);
}
/* 0x8000F460 (by use) - 76 bytes; calls fn_80258710 */
static void proc_0f460(GM_CTX) {
    I2_FN(0x8000F460u);
    NV_R(31, R(3));
    BL(0x8000F478u, hle_fn_80258710);
    R(0) = gm_u32(R(31) + 204);
    R(3) = D_802FE448;
    gm_set_u32(R(31) + 0, R(3));
    R(0) = R(0) | 0x20000000u;
    R(0) = R(0) & 0xBFFFFFFFu;
    gm_set_u32(R(31) + 204, R(0));
    R(3) = R(31);
}
/* 0x8000F4B0 (by use) - 192 bytes; calls fn_8000F460, ScnObj::SetPriorityDrawOpa; 1 virtual call */
static void proc_0f4b0(GM_CTX) {
    I2_FN(0x8000F4B0u);
    R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(0) = R(7) + 235;
    R(0) = R(0) & 0xFFFFFFFCu;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(3));
    if (CMPS(R(4), 0) != 0) gm_set_u32(R(4) + 0, R(0));
    R(3) = gm_u32(R(3) + 20);
    R(4) = R(0);
    R(5) = 4;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x8000F50Cu);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(28);
        R(6) = R(29);
        R(5) = R(3) + 232;
        BL(0x8000F534u, hle_fn_8000F460);
        NV_R(31, R(3));
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8000F54Cu, hle_SetPriorityDrawOpa__Q34nw4r3g3d6ScnObjFi);
    }
    R(3) = R(31);
}
/* 0x8000F570 (by use) - 428 bytes; calls G3DState::Invalidate, fn_80164B30, Camera::GetCameraMtx; 5 virtual calls */
static void proc_0f570(GM_CTX) {
    I2_FN(0x8000F570u); gptr sp = gm_frame_sp;
    do {
        NV_R(31, R(4));
        NV_R(30, R(3));
        if (CMPU(R(4), 0x9u) < 0) {
            R(5) = R(4) + -1;
            R(7) = 1;
            R(0) = gm_u32(R(3) + 204);
            { uint32_t s_ = R(5) & 63; R(5) = s_ > 31 ? 0 : R(7) << s_; }
            R(0) = R(5) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 228);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u32(sp + 12, R(0));
    if (CMPU(R(4), 0x5u) == 0) {
        R(12) = gm_u32(R(6) + 0);
        R(4) = R(30);
        R(0) = gm_u32(R(3) + 204);
        R(3) = R(6);
        R(12) = gm_u32(R(12) + 12);
        R(5) = rotl32(R(0), 3) & 0x1u;
        R(6) = rotl32(R(0), 2) & 0x1u;
        ctx->ctr = R(12);
        BCTRL(0x8000F614u);
        return;
    }
    if (CMPU(R(4), 0x6u) != 0) return;
    R(3) = 2047;
    BL(0x8000F620u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    BL(0x8000F624u, hle_fn_80164B30);
    gm_set_u32(sp + 8, R(3));
    R(3) = (sp + 8);
    R(4) = (sp + 16);
    BL(0x8000F634u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = gm_u32(sp + 12);
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 228);
        if (CMPU(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = R(3) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 220);
            R(4) = 2;
            R(5) = 0;
            R(6) = 0;
            R(3) = gm_u32(R(3) + R(29));
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            BCTRL(0x8000F670u);
        }
        R(3) = gm_u32(R(30) + 220);
        R(4) = 1;
        R(5) = 0;
        R(6) = 0;
        R(3) = gm_u32(R(3) + R(29));
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        BCTRL(0x8000F694u);
        R(3) = gm_u32(R(30) + 220);
        R(6) = (sp + 16);
        R(4) = 4;
        R(5) = 0;
        R(3) = gm_u32(R(3) + R(29));
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        BCTRL(0x8000F6B8u);
        R(3) = gm_u32(R(30) + 220);
        R(4) = R(31);
        R(6) = (sp + 12);
        R(5) = 0;
        R(3) = gm_u32(R(3) + R(29));
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        BCTRL(0x8000F6DCu);
        R(0) = gm_u32(sp + 12);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 1);
        R(3) = R(0) | 0x4u;
        gm_set_u32(sp + 12, R(3));
    }
}
/* 0x8000F720 proc_c::returnUnknown - 8 bytes */
static void proc_0f720(GM_CTX) {
    R(3) = 2;
}
/* 0x8000F730 (by use) - 116 bytes; calls mAllocator_c::__dt, scnLeaf_c::__dt, __dl__FPv_802B9280 */
static void proc_0f730(GM_CTX) {
    I2_FN(0x8000F730u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 8;
    BL(0x8000F760u, hle___dt__12mAllocator_cFv);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8000F778u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x8000F788u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x8000F7B0 (by use) - 80 bytes */
static void proc_0f7b0(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8FB8;
    if (CMPU(R(0), R(3)) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8F98;
    if (CMPU(R(0), R(3)) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = D_802F86F0;
    R(0) = R(3) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}
/* 0x8000F800 (by use) - 48 bytes; 1 virtual call */
static void proc_0f800(GM_CTX) {
    I2_FN(0x8000F800u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x8000F81Cu);
    R(3) = R(3) + 4;
}
/* 0x8000F830 (by use) - 12 bytes */
static void proc_0f830(GM_CTX) {
    R(3) = D_802F8FB8;
}
/* 0x8000F840 (by use) - 60 bytes; calls fn_80258780 */
static void proc_0f840(GM_CTX) {
    I2_FN(0x8000F840u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    R(4) = 0;
    BL(0x8000F864u, fn_80258780);
    R(3) = R(31);
}
/* 0x8000F880 (by use) - 116 bytes; calls mAllocator_c::__dt, scnLeaf_c::__dt, __dl__FPv_802B9280 */
static void proc_0f880(GM_CTX) {
    I2_FN(0x8000F880u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 8;
    BL(0x8000F8B0u, hle___dt__12mAllocator_cFv);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8000F8C8u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x8000F8D8u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x8000F900 (by use) - 76 bytes; calls Math_f_::sqrt */
static void proc_0f900(GM_CTX) {
    I2_FN(0x8000F900u); gptr sp = gm_frame_sp;
    LFS(2, R(4) + 4);
    LFS(0, R(3) + 4);
    LFS(1, R(4) + 0);
    FS(2, F(2) - F(0));
    LFS(0, R(3) + 0);
    FS(1, F(1) - F(0));
    FS(0, F(2) * F(2));
    STFS(sp + 12, 2);
    STFS(sp + 8, 1);
    FS(1, F(1) * F(1));
    FS(1, F(1) + F(0));
    BL(0x8000F93Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
}
/* 0x8000F950 (by use) - 580 bytes; calls fn_800E2F10, fn_8000F900, __cvt_fp2unsigned_802DCC4C */
static void proc_0f950(GM_CTX) {
    I2_FN(0x8000F950u); gptr sp = gm_frame_sp;
    int skip_8000faf8 = 0;
    R(11) = (sp + 48);
    LFS(31, F_8042B138);
    FMR(28, 1);
    LFS(0, R(6) + 0);
    NV_R(23, R(3));
    LFS(29, F_8042B13C);
    NV_R(24, R(4));
    FS(0, F(31) * F(0));
    LFS(27, F_8042B148);
    NV_R(25, R(6));
    LFS(26, F_8042B144);
    NV_R(26, R(7));
    FS(30, F(1) - F(0));
    NV_R(31, R(5) + -16);
    for (;;) {
        FMR(1, 29);
        R(3) = R(24);
        R(4) = R(24) + 24;
        R(5) = R(23) + 3128;
        R(6) = 1;
        R(7) = 8;
        BL(0x8000F9F4u, fn_800E2F10);
        LFS(1, R(25) + 0);
        NV_R(29, R(23) + 3128);
        LFS(0, R(25) + 4);
        NV_R(30, R(3));
        FS(25, F(31) * F(1));
        LFS(24, F_8042B140);
        FS(0, F(31) * F(0));
        NV_R(28, R(29));
        NV_R(27, R(23) + 3200);
        FS(25, F(25) + F(0));
        for (;;) {
            NV_R(28, R(28) + 8);
            if (CMPU(R(28), R(30)) < 0) {
                GM_LOOP();
                R(3) = R(29);
                R(4) = R(28);
                BL(0x8000FA2Cu, hle_fn_8000F900);
                FS(24, F(24) + F(1));
                NV_R(29, R(29) + 8);
                STFS(R(27) + 0, 24);
                NV_R(27, R(27) + 4);
                continue;
            }
            do {
                cr_fcmp(ctx, 0, F(24), F(26));
                NV_R(29, R(23) + 3128);
                if (CR_BIT(ctx, 0)) {
                    FS(28, F(28) * F(27));
                    NV_R(30, R(30) + -8);
                    for (;;) {
                        LFS(0, R(29) + 0);
                        FMR(1, 28);
                        STFS(R(26) + 0, 0);
                        LFS(0, R(29) + 4);
                        STFS(R(26) + 4, 0);
                        BL(0x8000FA74u, __cvt_fp2unsigned_802DCC4C);
                        NV_R(29, R(29) + 8);
                        gm_set_u16(R(26) + 8, R(3));
                        NV_R(26, R(26) + 12);
                        if (CMPU(R(29), R(30)) >= 0) {
                            skip_8000faf8 = 1; break;
                        }
                        GM_LOOP();
                    }
                    if (skip_8000faf8) { skip_8000faf8 = 0; break; }
                }
                LFS(0, R(29) + 0);
                FS(1, F(28) * F(27));
                STFS(R(26) + 0, 0);
                NV_R(27, R(23) + 3200);
                LFS(0, R(29) + 4);
                STFS(R(26) + 4, 0);
                BL(0x8000FAA8u, __cvt_fp2unsigned_802DCC4C);
                gm_set_u16(R(26) + 8, R(3));
                NV_R(29, R(29) + 8);
                NV_R(26, R(26) + 12);
                NV_R(30, R(30) + -8);
                for (;;) {
                    LFS(0, R(29) + 0);
                    STFS(R(26) + 0, 0);
                    LFS(0, R(29) + 4);
                    STFS(R(26) + 4, 0);
                    LFS(0, R(27) + 0);
                    FS(0, F(0) / F(24));
                    FS(0, F(25) * F(0));
                    FS(0, F(0) + F(28));
                    FS(1, F(0) * F(27));
                    BL(0x8000FAE0u, __cvt_fp2unsigned_802DCC4C);
                    NV_R(29, R(29) + 8);
                    gm_set_u16(R(26) + 8, R(3));
                    NV_R(27, R(27) + 4);
                    NV_R(26, R(26) + 12);
                    if (CMPU(R(29), R(30)) >= 0) break;
                    GM_LOOP();
                }
            } while (0);
            LFS(1, R(25) + 0);
            NV_R(24, R(24) + 8);
            { uint32_t ea_ = R(25) + 4; F(0) = ctx->ps1[0] = ldfs(base, ea_); R(25) = ea_; }
            FS(30, F(30) + F(1));
            FS(0, F(31) * F(0));
            FS(28, F(30) + F(0));
            if (CMPU(R(24), R(31)) < 0) {
                GM_LOOP();
                break;
            }
            LFS(2, R(29) + 0);
            LFS(0, F_8042B148);
            STFS(R(26) + 0, 2);
            FS(1, F(28) * F(0));
            LFS(0, R(29) + 4);
            STFS(R(26) + 4, 0);
            BL(0x8000FB34u, __cvt_fp2unsigned_802DCC4C);
            gm_set_u16(R(26) + 8, R(3));
            R(3) = R(26) + 12;
            R(11) = (sp + 48);
            return;
        }
    }
}
/* 0x8000FBA0 (by use) - 72 bytes; calls fn_8000F950, fn_8000DF60 */
static void proc_0fba0(GM_CTX) {
    I2_FN(0x8000FBA0u);
    NV_R(31, R(7));
    NV_R(30, R(3));
    BL(0x8000FBC0u, hle_fn_8000F950);
    R(5) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8000FBD0u, hle_fn_8000DF60);
}

/* ================================================================== dCourseSelectGuide_c (d_CourseSelectGuide.cpp) */
/* 0x8000FBF0 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0fbf0(GM_CTX) {
    I2_FN(0x8000FBF0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FC18u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FC30 dCourseSelectGuide_c::dCourseSelectGuide_c (ctor) (NSMBW-Decomp) - 540 bytes; calls EmbedLayout_c::__ct, dStateMgr_c::__ct */
static void csg_0fc30(GM_CTX) {
    I2_FN(0x8000FC30u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    NV_R(25, R(3));
    R(4) = D_802FEA28;
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 8;
    BL(0x8000FC5Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(26, D_802FEA68);
    NV_R(27, D_802FEAF8);
    NV_R(28, D_802FEA98);
    NV_R(29, D_802FEAB0);
    NV_R(30, 0);
    gm_set_u32(R(25) + 416, R(26));
    R(5) = R(25) + 424;
    R(4) = R(25) + 420;
    R(3) = R(25) + 440;
    gm_set_u32(R(25) + 420, R(27));
    R(6) = D_803516B8;
    gm_set_u32(R(25) + 424, R(28));
    gm_set_u32(R(25) + 428, R(29));
    gm_set_u32(R(25) + 432, R(25));
    gm_set_u32(R(25) + 436, R(30));
    BL(0x8000FCB0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(31, D_802FEA38);
    gm_set_u32(R(25) + 416, R(31));
    R(5) = R(25) + 484;
    R(4) = R(25) + 480;
    gm_set_u32(R(25) + 476, R(26));
    R(3) = R(25) + 500;
    R(6) = D_803517B8;
    gm_set_u32(R(25) + 480, R(27));
    gm_set_u32(R(25) + 484, R(28));
    gm_set_u32(R(25) + 488, R(29));
    gm_set_u32(R(25) + 492, R(25));
    gm_set_u32(R(25) + 496, R(30));
    BL(0x8000FCECu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 476, R(31));
    R(5) = R(25) + 544;
    R(4) = R(25) + 540;
    gm_set_u32(R(25) + 536, R(26));
    R(3) = R(25) + 560;
    R(6) = D_803518B8;
    gm_set_u32(R(25) + 540, R(27));
    gm_set_u32(R(25) + 544, R(28));
    gm_set_u32(R(25) + 548, R(29));
    gm_set_u32(R(25) + 552, R(25));
    gm_set_u32(R(25) + 556, R(30));
    BL(0x8000FD20u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 536, R(31));
    R(5) = R(25) + 604;
    R(4) = R(25) + 600;
    gm_set_u32(R(25) + 596, R(26));
    R(3) = R(25) + 620;
    R(6) = D_803519B8;
    gm_set_u32(R(25) + 600, R(27));
    gm_set_u32(R(25) + 604, R(28));
    gm_set_u32(R(25) + 608, R(29));
    gm_set_u32(R(25) + 612, R(25));
    gm_set_u32(R(25) + 616, R(30));
    BL(0x8000FD54u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 596, R(31));
    R(5) = R(25) + 664;
    R(4) = R(25) + 660;
    gm_set_u32(R(25) + 656, R(26));
    R(3) = R(25) + 680;
    R(6) = D_80351AB8;
    gm_set_u32(R(25) + 660, R(27));
    gm_set_u32(R(25) + 664, R(28));
    gm_set_u32(R(25) + 668, R(29));
    gm_set_u32(R(25) + 672, R(25));
    gm_set_u32(R(25) + 676, R(30));
    BL(0x8000FD88u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 656, R(31));
    R(5) = R(25) + 724;
    R(4) = R(25) + 720;
    gm_set_u32(R(25) + 716, R(26));
    R(3) = R(25) + 740;
    R(6) = D_80351BB8;
    gm_set_u32(R(25) + 720, R(27));
    gm_set_u32(R(25) + 724, R(28));
    gm_set_u32(R(25) + 728, R(29));
    gm_set_u32(R(25) + 732, R(25));
    gm_set_u32(R(25) + 736, R(30));
    BL(0x8000FDBCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 716, R(31));
    R(5) = R(25) + 784;
    R(4) = R(25) + 780;
    gm_set_u32(R(25) + 776, R(26));
    R(3) = R(25) + 800;
    R(6) = D_80351CB8;
    gm_set_u32(R(25) + 780, R(27));
    gm_set_u32(R(25) + 784, R(28));
    gm_set_u32(R(25) + 788, R(29));
    gm_set_u32(R(25) + 792, R(25));
    gm_set_u32(R(25) + 796, R(30));
    BL(0x8000FDF0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 776, R(31));
    R(5) = R(25) + 844;
    R(4) = R(25) + 840;
    gm_set_u32(R(25) + 836, R(26));
    R(3) = R(25) + 860;
    R(6) = D_80351DB8;
    gm_set_u32(R(25) + 840, R(27));
    gm_set_u32(R(25) + 844, R(28));
    gm_set_u32(R(25) + 848, R(29));
    gm_set_u32(R(25) + 852, R(25));
    gm_set_u32(R(25) + 856, R(30));
    BL(0x8000FE24u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(25) + 836, R(31));
    R(11) = (sp + 48);
    R(3) = R(25);
    gm_set_u8(R(25) + 1077, R(30));
    gm_set_u32(D_80429BFC, R(25));
}
/* 0x8000FE50 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0fe50(GM_CTX) {
    I2_FN(0x8000FE50u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FE78u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FE90 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0fe90(GM_CTX) {
    I2_FN(0x8000FE90u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FEB8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FED0 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0fed0(GM_CTX) {
    I2_FN(0x8000FED0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FEF8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FF10 (by use) - 88 bytes; calls dStateMgrBase_c::__dt, __dl__FPv_802B9280 */
static void csg_0ff10(GM_CTX) {
    I2_FN(0x8000FF10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = 0;
    BL(0x8000FF3Cu, hle___dt__15dStateMgrBase_cFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x8000FF4Cu, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x8000FF70 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0ff70(GM_CTX) {
    I2_FN(0x8000FF70u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FF98u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FFB0 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0ffb0(GM_CTX) {
    I2_FN(0x8000FFB0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x8000FFD8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8000FFF0 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_0fff0(GM_CTX) {
    I2_FN(0x8000FFF0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80010018u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80010030 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void csg_10030(GM_CTX) {
    I2_FN(0x80010030u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80010058u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80010070 (by use) - 96 bytes; calls dStateMgrBase_c::__dt, __dl__FPv_802B9280 */
static void csg_10070(GM_CTX) {
    I2_FN(0x80010070u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800100A4u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x800100B4u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x800100D0 (by use) - 100 bytes; calls dStateMgrBase_c::__dt, __dl__FPv_802B9280 */
static void csg_100d0(GM_CTX) {
    I2_FN(0x800100D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80010108u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80010118u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80010140 (by use) - 324 bytes; calls dStateMgrBase_c::__dt, EmbedLayout_c::__dt, __dl__FPv_802B9280 */
static void csg_10140(GM_CTX) {
    I2_FN(0x80010140u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x344u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    R(0) = 0;
    gm_set_u32(D_80429BFC, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80010188u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x308u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800101A4u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x2CCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800101C0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x290u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800101DCu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x254u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x800101F8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x218u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80010214u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x1DCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80010230u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x1A0u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8001024Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + 8;
    R(4) = -1;
    BL(0x80010258u, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80010268u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80010290 dCourseSelectGuide_c::createLayout (NSMBW-Decomp) - 792 bytes; calls EmbedLayout_c::loadArc, EmbedLayout_c::loadAnimations, EmbedLayout_c::loadGroups, CBGetBytesAvailableForRead, EmbedLayout_c::getPanes, EmbedLayout_c::getTextBoxes, EmbedLayout_c::setLangStrings, EmbedLayout_c::getPictures ..; 3 virtual calls */
static void csg_10290(GM_CTX) {
    I2_FN(0x80010290u); gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, D_802FE4A8);
    R(0) = gm_u8(R(3) + 1077);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(30) + 1288;
    R(5) = 0;
    R(3) = R(3) + 8;
    BL(0x800102D4u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(4) = R(30) + 1332;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x80010300u);
    R(3) = R(31) + 8;
    R(4) = R(30) + 352;
    R(5) = 8;
    BL(0x80010310u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(31) + 8;
    R(4) = R(30) + 500;
    R(6) = 23;
    R(5) = D_802EDCF0;
    BL(0x80010328u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(31) + 8;
    BL(0x80010330u, hle_CBGetBytesAvailableForRead);
    gm_set_u32(R(31) + 896, R(3));
    R(3) = R(31) + 8;
    R(4) = R(30) + 780;
    R(5) = R(31) + 900;
    R(6) = 11;
    BL(0x80010348u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(31) + 8;
    R(4) = R(30) + 976;
    R(5) = R(31) + 944;
    R(6) = 9;
    BL(0x8001035Cu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(3) = R(31) + 8;
    R(4) = R(30) + 1060;
    R(6) = 4;
    R(5) = D_802EDD4C;
    R(7) = 3;
    BL(0x80010378u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(31) + 8;
    R(4) = R(30) + 1240;
    R(5) = R(31) + 980;
    R(6) = 12;
    BL(0x8001038Cu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(0) = 2;
    gm_set_u8(R(31) + 20, R(0));
    R(5) = gm_u32(R(31) + 896);
    R(0) = -1;
    R(3) = R(31);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, R(4));
    R(5) = gm_u32(R(31) + 916);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, R(4));
    R(5) = gm_u32(R(31) + 1004);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, R(4));
    gm_set_u32(R(31) + 1044, R(0));
    gm_set_u32(R(31) + 1048, R(0));
    gm_set_u32(R(31) + 1052, R(0));
    gm_set_u32(R(31) + 1056, R(0));
    BL(0x800103E8u, hle_fn_80010800);
    R(0) = 3;
    NV_R(30, 1);
    gm_set_u32(R(31) + 1028, R(0));
    gm_set_u8(R(31) + 1077, R(30));
    BL(0x800103FCu, hle_WPADGetDpdSensitivity);
    R(3) = R(3) & 0xFFu;
    R(4) = -10;
    R(0) = 11;
    gm_set_u32(R(31) + 1032, R(3));
    R(3) = R(31) + 8;
    gm_set_u32(R(31) + 1036, R(4));
    gm_set_u32(R(31) + 1040, R(0));
    BL(0x8001041Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(6) = 0;
    R(0) = 255;
    gm_set_u8(R(31) + 1089, R(30));
    R(3) = R(31) + 8;
    R(4) = 6;
    R(5) = 0;
    gm_set_u8(R(31) + 1078, R(6));
    gm_set_u8(R(31) + 1079, R(30));
    gm_set_u8(R(31) + 1080, R(6));
    gm_set_u8(R(31) + 1081, R(6));
    gm_set_u8(R(31) + 1082, R(6));
    gm_set_u8(R(31) + 1083, R(30));
    gm_set_u8(R(31) + 1084, R(6));
    gm_set_u8(R(31) + 1085, R(6));
    gm_set_u8(R(31) + 1088, R(6));
    gm_set_u8(R(31) + 1087, R(6));
    gm_set_u8(R(31) + 1090, R(6));
    gm_set_u8(R(31) + 1091, R(6));
    gm_set_u8(R(31) + 1092, R(6));
    gm_set_u8(R(31) + 1094, R(6));
    gm_set_u8(R(31) + 1095, R(6));
    gm_set_u8(R(31) + 1096, R(6));
    gm_set_u8(R(31) + 1097, R(6));
    gm_set_u8(R(31) + 1098, R(6));
    gm_set_u8(R(31) + 1099, R(6));
    gm_set_u8(R(31) + 1100, R(6));
    gm_set_u8(R(31) + 1101, R(6));
    gm_set_u8(R(31) + 1102, R(6));
    gm_set_u32(R(31) + 1060, R(6));
    gm_set_u32(R(31) + 1064, R(6));
    gm_set_u32(R(31) + 1068, R(0));
    gm_set_u32(R(31) + 1072, R(0));
    BL(0x800104A0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 7;
    R(5) = 0;
    BL(0x800104B0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 8;
    R(5) = 0;
    BL(0x800104C0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    BL(0x800104C8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x800104DCu);
    R(3) = R(31);
    BL(0x800104E4u, hle_fn_80010690);
    R(3) = R(31) + 8;
    R(4) = 21;
    R(5) = 0;
    BL(0x800104F4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 0;
    R(5) = 0;
    BL(0x80010504u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 1;
    R(5) = 0;
    BL(0x80010514u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 2;
    R(5) = 0;
    BL(0x80010524u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    BL(0x8001052Cu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80010540u);
    R(3) = (sp + 8);
    BL(0x80010548u, DispSizeScale__8dGameComFRQ34nw4r4math4VEC2_800B50F0);
    R(4) = gm_u32(R(31) + 920);
    R(3) = R(31);
    LFS(0, sp + 8);
    STFS(R(4) + 68, 0);
    LFS(0, sp + 12);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(31) + 924);
    LFS(0, sp + 8);
    STFS(R(4) + 68, 0);
    LFS(0, sp + 12);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(31) + 928);
    LFS(0, sp + 8);
    STFS(R(4) + 68, 0);
    LFS(0, sp + 12);
    STFS(R(4) + 72, 0);
    BL(0x8001058Cu, hle_fn_800105C0);
    R(3) = 1;
}
/* 0x800105B0 WPADGetDpdSensitivity - 8 bytes */
static void csg_105b0(GM_CTX) {
    R(3) = gm_u8(DSCWMAP_C_M_WORLDNO);
}
/* 0x800105C0 dCourseSelectGuide_c::ScissorMaskSet (NSMBW-Decomp) - 196 bytes; calls dGameCom::GetAspectRatio */
static void csg_105c0(GM_CTX) {
    I2_FN(0x800105C0u); gptr sp = gm_frame_sp;
    LFS(0, F_8042B154);
    R(0) = 0;
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    gm_set_u8(sp + 24, R(0));
    BL(0x800105F4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(MVIDEO_M_VIDEO);
        R(3) = 0x43300000u;
        LFS(0, F_8042B160);
        R(0) = 1;
        R(4) = gm_u32(R(4) + 0);
        LFS(2, F_8042B15C);
        R(4) = gm_u16(R(4) + 6);
        gm_set_u32(sp + 36, R(4));
        LFD(4, D_8042B168);
        gm_set_u32(sp + 32, R(3));
        LFS(1, F_8042B158);
        LFD(3, sp + 32);
        STFS(sp + 16, 0);
        FS(0, F(3) - F(4));
        STFS(sp + 20, 2);
        FS(0, F(0) - F(2));
        gm_set_u8(sp + 24, R(0));
        FS(0, F(1) * F(0));
        STFS(sp + 12, 0);
    }
    LFS(3, sp + 8);
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(0) = gm_u8(sp + 24);
    STFS(R(31) + 152, 3);
    STFS(R(31) + 156, 2);
    STFS(R(31) + 160, 1);
    STFS(R(31) + 164, 0);
    gm_set_u8(R(31) + 168, R(0));
}
/* 0x80010690 dCourseSelectGuide_c::WaKuPosSet (NSMBW-Decomp) - 360 bytes; calls daPyMng_c::getPlayerIndex, dGameCom::PlayerEnterCheck */
static void csg_10690(GM_CTX) {
    I2_FN(0x80010690u); gptr sp = gm_frame_sp;
    R(11) = (sp + 64);
    R(4) = gm_u32(R(3) + 1008);
    NV_R(27, R(3));
    R(0) = gm_u8(R(4) + 187);
    NV_R(30, R(27));
    NV_R(31, D_802EDCE0);
    NV_R(26, D_802EDD58);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, R(0));
    NV_R(29, -1);
    NV_R(28, 0);
    R(4) = gm_u32(R(3) + 1012);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, R(0));
    R(4) = gm_u32(R(3) + 1016);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, R(0));
    R(3) = gm_u32(R(3) + 1020);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
    for (;;) {
        NV_R(25, gm_u32(R(31) + 0));
        R(3) = R(25);
        BL(0x80010710u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        BL(0x80010714u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(30) + 900);
            R(0) = gm_u32(R(26) + R(0));
            NV_R(30, R(30) + 4);
            LFS(1, R(3) + 48);
            NV_R(29, R(29) + 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + 52);
            R(4) = R(27) + R(0);
            LFS(2, R(3) + 44);
            R(3) = gm_u32(R(4) + 980);
            STFS(sp + 8, 2);
            STFS(R(3) + 44, 2);
            STFS(R(3) + 48, 1);
            STFS(R(3) + 52, 0);
            R(3) = gm_u32(R(4) + 980);
            STFS(sp + 12, 1);
            R(0) = gm_u8(R(3) + 187);
            STFS(sp + 16, 0);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, R(0));
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(28), 4) < 0) {
            GM_LOOP();
            continue;
        }
        R(4) = gm_u32(R(27) + 900);
        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
        R(3) = R(27) + R(0);
        R(11) = (sp + 64);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        R(4) = gm_u32(R(27) + 904);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        R(4) = gm_u32(R(27) + 908);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        R(4) = gm_u32(R(27) + 912);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        R(3) = gm_u32(R(3) + 900);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
        return;
    }
}
/* 0x80010800 dCourseSelectGuide_c::RestNumberDisp (NSMBW-Decomp) - 184 bytes; calls daPyMng_c::getPlayerIndex, dGameCom::LayoutDispNumber */
static void csg_10800(GM_CTX) {
    I2_FN(0x80010800u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    NV_R(25, R(3));
    NV_R(29, R(25));
    NV_R(30, D_802EDCE0);
    NV_R(28, D_802EDD68);
    NV_R(31, DAPYMNG_C_MREST);
    NV_R(27, 0);
    for (;;) {
        NV_R(26, gm_u32(R(30) + 0));
        R(3) = R(26);
        BL(0x80010844u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        R(0) = rotl32(R(26), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(31) + R(0));
        gm_set_u32(sp + 8, R(4));
        R(0) = gm_u32(R(29) + 1044);
        if (CMPS(R(4), R(0)) != 0) {
            R(0) = gm_u32(R(28) + 0);
            R(3) = (sp + 8);
            gm_set_u32(R(29) + 1044, R(4));
            R(4) = DGAMEDISPLAY_C_C_PLAYNUM_DIGIT;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 1;
            R(5) = R(25) + R(0);
            R(5) = gm_u32(R(5) + 944);
            BL(0x80010880u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 4);
        NV_R(30, R(30) + 4);
        if (CMPS(R(27), 4) < 0) {
            GM_LOOP();
            continue;
        }
        R(0) = 0;
        gm_set_u8(R(25) + 1102, R(0));
        R(11) = (sp + 48);
        return;
    }
}
/* 0x800108C0 dCourseSelectGuide_c::RestAlphaDisp (NSMBW-Decomp) - 144 bytes */
static void csg_108c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1072);
    R(4) = gm_u32(R(3) + 1068);
    if (CMPS(R(4), R(0)) == 0) return;
    do {
        if (CMPS(R(0), 0) == 0) {
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFECu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 1068, R(0));
            if (!CR_BIT(ctx, 0)) break;
            R(0) = 0;
            gm_set_u32(R(3) + 1068, R(0));
            break;
        }
        R(0) = R(4) + 20;
        gm_set_u32(R(3) + 1068, R(0));
        if (CMPS(R(0), 255) < 0) break;
        R(0) = 255;
        gm_set_u32(R(3) + 1068, R(0));
    } while (0);
    R(4) = gm_u32(R(3) + 900);
    R(0) = gm_u32(R(3) + 1068);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 1008);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 904);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 1012);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 908);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 1016);
    gm_set_u8(R(4) + 184, R(0));
    R(4) = gm_u32(R(3) + 912);
    gm_set_u8(R(4) + 184, R(0));
    R(3) = gm_u32(R(3) + 1020);
    gm_set_u8(R(3) + 184, R(0));
}
/* 0x80010950 dCourseSelectGuide_c::execute (NSMBW-Decomp) - 424 bytes; calls fn_80010800, EmbedLayout_c::isAnimOn, EmbedLayout_c::execAnimations, fn_800126A0, fn_800108C0; 9 virtual calls */
static void csg_10950(GM_CTX) {
    I2_FN(0x80010950u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1077);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 1089);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 1102);
    if (CMPS(R(0), 0) != 0) BL(0x8001098Cu, hle_fn_80010800);
    do {
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800109A0u);
        R(12) = gm_u32(R(31) + 476);
        R(3) = R(31) + 476;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800109B4u);
        R(0) = gm_u8(R(31) + 1088);
        if (CMPS(R(0), 0) == 0) break;
        R(12) = gm_u32(R(31) + 536);
        R(3) = R(31) + 536;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800109D4u);
        R(12) = gm_u32(R(31) + 596);
        R(3) = R(31) + 596;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800109E8u);
        R(12) = gm_u32(R(31) + 656);
        R(3) = R(31) + 656;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800109FCu);
        R(12) = gm_u32(R(31) + 716);
        R(3) = R(31) + 716;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80010A10u);
        R(0) = gm_u8(R(31) + 1086);
        R(3) = 0;
        gm_set_u8(R(31) + 1076, R(3));
        if (CMPS(R(0), 0) != 0) gm_set_u8(R(31) + 1086, R(3));
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) break;
        R(3) = R(31) + 8;
        R(4) = 19;
        BL(0x80010A40u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31) + 8;
            R(4) = 20;
            BL(0x80010A54u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31) + 8;
                R(4) = 18;
                BL(0x80010A68u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31) + 8;
                    R(4) = 17;
                    BL(0x80010A7Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                    if (CMPS(R(3), 0) != 0) break;
                }
            }
        }
        R(0) = 0;
        gm_set_u8(R(31) + 1087, R(0));
        gm_set_u8(R(31) + 1088, R(0));
    } while (0);
    R(12) = gm_u32(R(31) + 836);
    R(3) = R(31) + 836;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80010AA4u);
    R(12) = gm_u32(R(31) + 776);
    R(3) = R(31) + 776;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80010AB8u);
    R(3) = R(31) + 8;
    BL(0x80010AC0u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31);
    BL(0x80010AC8u, hle_fn_800126A0);
    R(3) = R(31);
    BL(0x80010AD0u, hle_fn_800108C0);
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80010AE4u);
}
/* 0x80010B00 dCourseSelectGuide_c::draw (NSMBW-Decomp) - 16 bytes */
static void csg_10b00(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80010B10 dCourseSelectGuide_c::doDelete (NSMBW-Decomp) - 36 bytes; calls fn_80006EA0 */
static void csg_10b10(GM_CTX) {
    R(0) = gm_u8(R(3) + 1077);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 1089);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 8;
    hle_fn_80006EA0(ctx, base);
}
/* 0x80010B40 (by use) - 8 bytes; calls EmbedLayout_c::free */
static void csg_10b40(GM_CTX) {
    R(3) = R(3) + 8;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base);
}
/* 0x80010B50 dCourseSelectGuide_c::CourseNumberSet (NSMBW-Decomp) - 640 bytes; calls dMessage_c::getMesRes, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie, dScWMap_c::IsCourseType, dWmLib::isKoopaShipAnchor, dWmLib::getStartPointKinokoHouseKindNum, dWmLib::IsCourseClear, dWmLib::isStartPointKinokoHouseStar, dWmLib::isStartPointKinokoHouseRed */
static void csg_10b50(GM_CTX) {
    I2_FN(0x80010B50u);
    int skip_80010c1c = 0;
    NV_R(30, R(3));
    NV_R(28, R(4));
    NV_R(29, gm_u32(DINFO_C_M_INSTANCE));
    BL(0x80010B7Cu, hle_getMesRes__10dMessage_cFv);
    R(4) = gm_u32(R(30) + 1032);
    NV_R(31, R(3));
    R(4) = R(4) + 1;
    if (CMPS(R(28), 1) == 0) {
        R(0) = -2;
        gm_set_u32(R(30) + 1036, R(0));
        return;
    }
    R(0) = R(28) + -3;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(3) = gm_u32(R(30) + 1036);
        NV_R(28, R(3) + 1);
    } else if (CMPS(R(28), 2) != 0) {
        R(0) = 5;
        gm_set_u32(R(30) + 1040, R(0));
    } else {
        R(0) = 11;
        gm_set_u32(R(30) + 1040, R(0));
    }
    do {
        gm_set_u32(R(29) + 948, R(4));
        R(4) = R(31);
        R(5) = 4;
        R(6) = 61;
        R(3) = gm_u32(R(30) + 944);
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80010BF0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(0) = gm_u32(R(30) + 1040);
        R(3) = 255;
        gm_set_u32(R(30) + 1072, R(3));
        if (CMPU(R(0), 0xBu) > 0) break;
        do {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = D_802FE9F8;
            R(3) = gm_u32(R(3) + R(0));
            ctx->ctr = R(3);
            switch (ctx->ctr) {
            case 0x80010C1Cu:
                skip_80010c1c = 1; break;
            case 0x80010C64u:
                R(6) = 53;
                break;
            case 0x80010C6Cu:
                R(6) = 51;
                break;
            case 0x80010C74u:
                R(0) = gm_u32(R(30) + 1032);
                if (CMPS(R(0), 7) == 0) {
                    R(6) = 43;
                    break;
                }
                R(6) = 52;
                break;
            case 0x80010C90u:
                R(3) = gm_u32(R(30) + 1032);
                R(5) = 128;
                R(4) = gm_u32(R(30) + 1036);
                BL(0x80010CA0u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) {
                    R(6) = 41;
                    break;
                }
                R(3) = gm_u32(R(30) + 1032);
                R(5) = 512;
                R(4) = gm_u32(R(30) + 1036);
                BL(0x80010CC0u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) == 0) {
                    R(6) = 54;
                    break;
                }
                R(6) = 42;
                break;
            case 0x80010CD8u:
                R(6) = 58;
                break;
            case 0x80010CE0u:
                R(6) = 57;
                break;
            case 0x80010CE8u:
                BL(0x80010CECu, hle_isKoopaShipAnchor__6dWmLibFv);
                if (CMPS(R(3), 0) == 0) {
                    R(6) = 59;
                    break;
                }
                R(6) = 39;
                break;
            case 0x80010D04u:
                R(0) = 0;
                gm_set_u32(R(30) + 1072, R(0));
                R(6) = 40;
                break;
            case 0x80010D14u:
                BL(0x80010D18u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(30) + 1032);
                    R(4) = 38;
                    BL(0x80010D2Cu, hle_IsCourseClear__6dWmLibFii);
                    if (CMPS(R(3), 0) == 0) {
                        BL(0x80010D50u, hle_isStartPointKinokoHouseStar__6dWmLibFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(6) = 42;
                            break;
                        }
                        BL(0x80010D64u, hle_isStartPointKinokoHouseRed__6dWmLibFv);
                        R(6) = 41;
                        if (CMPS(R(3), 0) == 0) break;
                        R(6) = 54;
                        break;
                    }
                }
                R(0) = gm_u32(R(30) + 1032);
                R(3) = D_802EDD78;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(6) = gm_u32(R(3) + R(0));
                break;
            default:
                rt_fatal("jump table at %s: target %08X", "0x80010C1C", ctx->ctr); return;
            }
            if (skip_80010c1c) break;
        } while (0);
        if (skip_80010c1c) { skip_80010c1c = 0; break; }
        R(3) = gm_u32(R(30) + 952);
        R(4) = R(31);
        R(5) = 4;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80010D8Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + 948);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(30) + 952);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
        return;
    } while (0);
    gm_set_u32(R(29) + 952, R(28));
    R(4) = R(31);
    R(5) = 4;
    R(6) = 50;
    R(3) = gm_u32(R(30) + 948);
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80010C3Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(30) + 948);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, R(0));
    R(3) = gm_u32(R(30) + 952);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}
/* 0x80010DD0 dCourseSelectGuide_c::CollectionCoinSet (NSMBW-Decomp) - 356 bytes; calls dSaveMng_c::getSaveGame, dScWMap_c::IsCourseType, fn_800CE210 */
static void csg_10dd0(GM_CTX) {
    I2_FN(0x80010DD0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 48);
    NV_R(25, R(3));
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    R(4) = -1;
    BL(0x80010DF4u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(27, R(3));
    NV_R(29, R(25));
    NV_R(26, 0);
    NV_R(30, R(4) + 8);
    NV_R(31, 255);
    NV_R(28, R(30));
    NV_R(23, 0);
    NV_R(24, 70);
    for (;;) {
        do {
            R(3) = gm_u32(R(29) + 992);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, R(0));
            R(3) = gm_u32(R(29) + 992);
            gm_set_u8(R(3) + 184, R(31));
            R(3) = gm_u32(R(29) + 980);
            gm_set_u8(R(3) + 184, R(31));
            R(4) = gm_u32(R(25) + 1036);
            if (CMPS(R(4), 0) >= 0) {
                R(3) = gm_u32(R(25) + 1032);
                R(5) = 2;
                BL(0x80010E54u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = gm_u32(R(25) + 1032);
                    R(3) = R(27);
                    R(5) = gm_u32(R(25) + 1036);
                    R(6) = R(26);
                    BL(0x80010E84u, hle_fn_800CE210);
                    R(0) = R(3) & 0xFFu;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(29) + 980);
                        R(0) = gm_u8(R(3) + 187);
                        R(0) = R(0) & 0xFEu;
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(3) + 187, R(0));
                        break;
                    }
                    R(3) = gm_u32(R(25) + 1032);
                    R(0) = gm_u8(R(30) + 24);
                    if (CMPS(R(3), R(0)) == 0) {
                        R(3) = gm_u32(R(25) + 1036);
                        R(0) = gm_u8(R(30) + 25);
                        if (CMPS(R(3), R(0)) == 0) {
                            R(0) = gm_u32(R(28) + 32);
                            if (CMPS(R(0), 4) != 0) {
                                R(3) = gm_u32(R(29) + 992);
                                gm_set_u8(R(3) + 184, R(23));
                                R(3) = gm_u32(R(29) + 980);
                                R(0) = gm_u8(R(3) + 187);
                                R(0) = R(0) & 0xFEu;
                                R(0) = R(0) | 0x1u;
                                gm_set_u8(R(3) + 187, R(0));
                                R(3) = gm_u32(R(29) + 980);
                                gm_set_u8(R(3) + 184, R(24));
                                break;
                            }
                        }
                    }
                    R(3) = gm_u32(R(29) + 980);
                    R(0) = gm_u8(R(3) + 187);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 187, R(0));
                    break;
                }
            }
            R(3) = gm_u32(R(29) + 992);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, R(0));
        } while (0);
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 4);
        NV_R(29, R(29) + 4);
        if (CMPU(R(26), 0x3u) < 0) {
            GM_LOOP();
            continue;
        }
        R(11) = (sp + 48);
        return;
    }
}
/* 0x80010F40 dCourseSelectGuide_c::isArrowDispRequest (NSMBW-Decomp) - 32 bytes */
static void csg_10f40(GM_CTX) {
    R(5) = D_8042B170;
    R(3) = gm_u8(R(3) + 1076);
    R(0) = gm_u8(R(5) + R(4));
    R(3) = R(3) &R(0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x80010F60 dCourseSelectGuide_c::initializeState_WorldCourseOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_10f60(GM_CTX) {
}
/* 0x80010F70 dCourseSelectGuide_c::executeState_WorldCourseOnStageWait (NSMBW-Decomp) - 112 bytes */
static void csg_10f70(GM_CTX) {
    R(0) = gm_u8(R(3) + 1096);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1090);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1079);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 1060);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) + -1;
        gm_set_u32(R(3) + 1060, R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 1078);
    R(4) = 0;
    gm_set_u32(R(3) + 1060, R(4));
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 416; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_803516F8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80010FE0 (by use) - 16 bytes */
static void csg_10fe0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80010FF0 dCourseSelectGuide_c::finalizeState_WorldCourseOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_10ff0(GM_CTX) {
}
/* 0x80011000 dCourseSelectGuide_c::initializeState_WorldCourseOnStageAnimeEndCheck (NSMBW-Decomp) - 32 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_11000(GM_CTX) {
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 1097, R(4));
    R(4) = 2;
    R(5) = gm_u8(R(3) + 1081);
    gm_set_u8(R(3) + 1078, R(0));
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80011020 dCourseSelectGuide_c::executeState_WorldCourseOnStageAnimeEndCheck (NSMBW-Decomp) - 144 bytes; calls fn_800C9490, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11020(GM_CTX) {
    I2_FN(0x80011020u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1079);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 2;
        R(3) = R(3) + 8;
        BL(0x8001104Cu, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80351778;
        ctx->ctr = R(12);
        BCTRL(0x80011068u);
        return;
    }
    R(4) = 2;
    R(3) = R(3) + 8;
    BL(0x80011078u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 416);
    R(3) = R(31) + 416;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351738;
    ctx->ctr = R(12);
    BCTRL(0x8001109Cu);
}
/* 0x800110B0 dCourseSelectGuide_c::finalizeState_WorldCourseOnStageAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_110b0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1097, R(0));
}
/* 0x800110C0 dCourseSelectGuide_c::initializeState_WorldCourseDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_110c0(GM_CTX) {
    R(4) = 5;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x800110D0 dCourseSelectGuide_c::executeState_WorldCourseDisp (NSMBW-Decomp) - 60 bytes */
static void csg_110d0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1090);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1079);
    R(4) = 0;
    gm_set_u8(R(3) + 1078, R(4));
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 416; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_80351778;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80011110 dCourseSelectGuide_c::finalizeState_WorldCourseDisp (NSMBW-Decomp) - 4 bytes */
static void csg_11110(GM_CTX) {
}
/* 0x80011120 dCourseSelectGuide_c::initializeState_WorldCourseExitAnimeEndCheck (NSMBW-Decomp) - 84 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_11120(GM_CTX) {
    I2_FN(0x80011120u);
    R(4) = 1;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1097, R(4));
    R(4) = 5;
    gm_set_u8(R(3) + 1079, R(0));
    R(3) = R(3) + 8;
    BL(0x80011150u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 8;
    R(5) = 0;
    BL(0x80011160u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80011180 dCourseSelectGuide_c::executeState_WorldCourseExitAnimeEndCheck (NSMBW-Decomp) - 152 bytes; calls fn_800C9490, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11180(GM_CTX) {
    I2_FN(0x80011180u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1078);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 8;
        R(3) = R(3) + 8;
        BL(0x800111ACu, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_803516F8;
        ctx->ctr = R(12);
        BCTRL(0x800111C8u);
        return;
    }
    R(4) = 8;
    R(3) = R(3) + 8;
    BL(0x800111D8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = 0;
    gm_set_u8(R(31) + 1080, R(0));
    R(3) = R(31) + 416;
    R(12) = gm_u32(R(31) + 416);
    R(4) = D_803516B8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x80011204u);
}
/* 0x80011220 dCourseSelectGuide_c::finalizeState_WorldCourseExitAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11220(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1097, R(0));
}
/* 0x80011230 dCourseSelectGuide_c::initializeState_GuideOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11230(GM_CTX) {
}
/* 0x80011240 dCourseSelectGuide_c::executeState_GuideOnStageWait (NSMBW-Decomp) - 112 bytes */
static void csg_11240(GM_CTX) {
    R(0) = gm_u8(R(3) + 1096);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1090);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1083);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 1064);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) + -1;
        gm_set_u32(R(3) + 1064, R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 1082);
    R(4) = 0;
    gm_set_u32(R(3) + 1064, R(4));
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 476; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_803517F8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800112B0 dCourseSelectGuide_c::finalizeState_GuideOnStageWait (NSMBW-Decomp) - 4 bytes; calls fn_80010690 */
static void csg_112b0(GM_CTX) {
    hle_fn_80010690(ctx, base);
}
/* 0x800112C0 dCourseSelectGuide_c::initializeState_GuideOnStageAnimeEndCheck (NSMBW-Decomp) - 80 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_112c0(GM_CTX) {
    I2_FN(0x800112C0u);
    R(4) = 0;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1082, R(0));
    R(5) = gm_u8(R(3) + 1085);
    R(3) = R(3) + 8;
    BL(0x800112ECu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(5) = gm_u8(R(31) + 1085);
    R(3) = R(31) + 8;
    R(4) = 1;
    BL(0x800112FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80011310 dCourseSelectGuide_c::executeState_GuideOnStageAnimeEndCheck (NSMBW-Decomp) - 180 bytes; calls fn_800C9490, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11310(GM_CTX) {
    I2_FN(0x80011310u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1083);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        R(3) = R(3) + 8;
        BL(0x8001133Cu, hle_fn_800C9490);
        R(3) = R(31) + 8;
        R(4) = 1;
        BL(0x80011348u, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + 476);
        R(3) = R(31) + 476;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80351878;
        ctx->ctr = R(12);
        BCTRL(0x80011364u);
        return;
    }
    R(4) = 0;
    R(3) = R(3) + 8;
    BL(0x80011374u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31) + 8;
    R(4) = 1;
    BL(0x80011388u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 476);
    R(3) = R(31) + 476;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351838;
    ctx->ctr = R(12);
    BCTRL(0x800113B0u);
}
/* 0x800113D0 dCourseSelectGuide_c::finalizeState_GuideOnStageAnimeEndCheck (NSMBW-Decomp) - 4 bytes */
static void csg_113d0(GM_CTX) {
}
/* 0x800113E0 dCourseSelectGuide_c::initializeState_GuideDisp (NSMBW-Decomp) - 64 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_113e0(GM_CTX) {
    I2_FN(0x800113E0u);
    R(4) = 3;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80011400u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = R(31) + 8;
    R(4) = 4;
    BL(0x8001140Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
}
/* 0x80011420 dCourseSelectGuide_c::executeState_GuideDisp (NSMBW-Decomp) - 60 bytes */
static void csg_11420(GM_CTX) {
    R(0) = gm_u8(R(3) + 1090);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1083);
    R(4) = 0;
    gm_set_u8(R(3) + 1082, R(4));
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 476; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_80351878;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80011460 dCourseSelectGuide_c::finalizeState_GuideDisp (NSMBW-Decomp) - 4 bytes */
static void csg_11460(GM_CTX) {
}
/* 0x80011470 dCourseSelectGuide_c::initializeState_GuideExitAnimeEndCheck (NSMBW-Decomp) - 104 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_11470(GM_CTX) {
    I2_FN(0x80011470u);
    R(4) = 3;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1083, R(0));
    R(3) = R(3) + 8;
    BL(0x80011498u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 4;
    BL(0x800114A4u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 6;
    R(5) = 0;
    BL(0x800114B4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 7;
    R(5) = 0;
    BL(0x800114C4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x800114E0 dCourseSelectGuide_c::executeState_GuideExitAnimeEndCheck (NSMBW-Decomp) - 188 bytes; calls fn_800C9490, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_114e0(GM_CTX) {
    I2_FN(0x800114E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1082);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 6;
        R(3) = R(3) + 8;
        BL(0x8001150Cu, hle_fn_800C9490);
        R(3) = R(31) + 8;
        R(4) = 7;
        BL(0x80011518u, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + 476);
        R(3) = R(31) + 476;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_803517F8;
        ctx->ctr = R(12);
        BCTRL(0x80011534u);
        return;
    }
    R(4) = 6;
    R(3) = R(3) + 8;
    BL(0x80011544u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31) + 8;
    R(4) = 7;
    BL(0x80011558u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = 0;
    gm_set_u8(R(31) + 1084, R(0));
    R(3) = R(31) + 476;
    R(12) = gm_u32(R(31) + 476);
    R(4) = D_803517B8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x80011588u);
}
/* 0x800115A0 dCourseSelectGuide_c::finalizeState_GuideExitAnimeEndCheck (NSMBW-Decomp) - 4 bytes */
static void csg_115a0(GM_CTX) {
}
/* 0x800115B0 dCourseSelectGuide_c::initializeState_UpOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_115b0(GM_CTX) {
}
/* 0x800115C0 dCourseSelectGuide_c::executeState_UpOnStageWait (NSMBW-Decomp) - 108 bytes; calls fn_80010F40; 1 virtual call */
static void csg_115c0(GM_CTX) {
    I2_FN(0x800115C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1087);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 0;
    BL(0x800115E8u, hle_fn_80010F40);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 1086);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 536);
    R(3) = R(31) + 536;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_803518F8;
    ctx->ctr = R(12);
    BCTRL(0x80011618u);
}
/* 0x80011630 dCourseSelectGuide_c::finalizeState_UpOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11630(GM_CTX) {
}
/* 0x80011640 dCourseSelectGuide_c::initializeState_UpOnStageAnimeEndCheck (NSMBW-Decomp) - 24 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_11640(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1098, R(0));
    R(4) = 11;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80011660 dCourseSelectGuide_c::executeState_UpOnStageAnimeEndCheck (NSMBW-Decomp) - 184 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn, fn_800C9490; 2 virtual calls */
static void csg_11660(GM_CTX) {
    I2_FN(0x80011660u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8001167Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 8;
            R(4) = 11;
            BL(0x800116C8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) return;
            R(3) = R(31) + 8;
            R(4) = 0;
            BL(0x800116DCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) return;
            R(12) = gm_u32(R(31) + 536);
            R(3) = R(31) + 536;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80351938;
            ctx->ctr = R(12);
            BCTRL(0x80011704u);
            return;
        }
    }
    R(3) = R(31) + 8;
    R(4) = 11;
    BL(0x8001169Cu, hle_fn_800C9490);
    R(12) = gm_u32(R(31) + 536);
    R(3) = R(31) + 536;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351978;
    ctx->ctr = R(12);
    BCTRL(0x800116B8u);
}
/* 0x80011720 dCourseSelectGuide_c::finalizeState_UpOnStageAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11720(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1098, R(0));
}
/* 0x80011730 dCourseSelectGuide_c::initializeState_UpDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_11730(GM_CTX) {
    R(4) = 15;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x80011740 dCourseSelectGuide_c::executeState_UpDisp (NSMBW-Decomp) - 96 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11740(GM_CTX) {
    I2_FN(0x80011740u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8001175Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 536);
    R(3) = R(31) + 536;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351978;
    ctx->ctr = R(12);
    BCTRL(0x8001178Cu);
}
/* 0x800117A0 dCourseSelectGuide_c::finalizeState_UpDisp (NSMBW-Decomp) - 4 bytes */
static void csg_117a0(GM_CTX) {
}
/* 0x800117B0 dCourseSelectGuide_c::initializeState_UpExitAnimeEndCheck (NSMBW-Decomp) - 76 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_117b0(GM_CTX) {
    I2_FN(0x800117B0u);
    R(4) = 15;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1098, R(0));
    R(3) = R(3) + 8;
    BL(0x800117D8u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 19;
    R(5) = 0;
    BL(0x800117E8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80011800 dCourseSelectGuide_c::executeState_UpExitAnimeEndCheck (NSMBW-Decomp) - 136 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11800(GM_CTX) {
    I2_FN(0x80011800u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8001181Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 536);
        R(3) = R(31) + 536;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_803518F8;
        ctx->ctr = R(12);
        BCTRL(0x80011840u);
        return;
    }
    R(3) = R(31) + 8;
    R(4) = 19;
    BL(0x80011850u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 536);
    R(3) = R(31) + 536;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_803518B8;
    ctx->ctr = R(12);
    BCTRL(0x80011874u);
}
/* 0x80011890 dCourseSelectGuide_c::finalizeState_UpExitAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11890(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1098, R(0));
}
/* 0x800118A0 dCourseSelectGuide_c::initializeState_DownOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_118a0(GM_CTX) {
}
/* 0x800118B0 dCourseSelectGuide_c::executeState_DownOnStageWait (NSMBW-Decomp) - 108 bytes; calls fn_80010F40; 1 virtual call */
static void csg_118b0(GM_CTX) {
    I2_FN(0x800118B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1087);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    BL(0x800118D8u, hle_fn_80010F40);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 1086);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 596);
    R(3) = R(31) + 596;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_803519F8;
    ctx->ctr = R(12);
    BCTRL(0x80011908u);
}
/* 0x80011920 dCourseSelectGuide_c::finalizeState_DownOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11920(GM_CTX) {
}
/* 0x80011930 dCourseSelectGuide_c::initializeState_DownOnStageAnimeEndCheck (NSMBW-Decomp) - 24 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_11930(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1099, R(0));
    R(4) = 12;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80011950 dCourseSelectGuide_c::executeState_DownOnStageAnimeEndCheck (NSMBW-Decomp) - 160 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn, fn_800C9490; 2 virtual calls */
static void csg_11950(GM_CTX) {
    I2_FN(0x80011950u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x8001196Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 8;
            R(4) = 12;
            BL(0x800119B8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) return;
            R(12) = gm_u32(R(31) + 596);
            R(3) = R(31) + 596;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80351A38;
            ctx->ctr = R(12);
            BCTRL(0x800119DCu);
            return;
        }
    }
    R(3) = R(31) + 8;
    R(4) = 12;
    BL(0x8001198Cu, hle_fn_800C9490);
    R(12) = gm_u32(R(31) + 596);
    R(3) = R(31) + 596;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351A78;
    ctx->ctr = R(12);
    BCTRL(0x800119A8u);
}
/* 0x800119F0 dCourseSelectGuide_c::finalizeState_DownOnStageAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_119f0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1099, R(0));
}
/* 0x80011A00 dCourseSelectGuide_c::initializeState_DownDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_11a00(GM_CTX) {
    R(4) = 16;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x80011A10 dCourseSelectGuide_c::executeState_DownDisp (NSMBW-Decomp) - 96 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11a10(GM_CTX) {
    I2_FN(0x80011A10u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80011A2Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 596);
    R(3) = R(31) + 596;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351A78;
    ctx->ctr = R(12);
    BCTRL(0x80011A5Cu);
}
/* 0x80011A70 dCourseSelectGuide_c::finalizeState_DownDisp (NSMBW-Decomp) - 4 bytes */
static void csg_11a70(GM_CTX) {
}
/* 0x80011A80 dCourseSelectGuide_c::initializeState_DownExitAnimeEndCheck (NSMBW-Decomp) - 76 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_11a80(GM_CTX) {
    I2_FN(0x80011A80u);
    R(4) = 16;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1099, R(0));
    R(3) = R(3) + 8;
    BL(0x80011AA8u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 20;
    R(5) = 0;
    BL(0x80011AB8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80011AD0 dCourseSelectGuide_c::executeState_DownExitAnimeEndCheck (NSMBW-Decomp) - 136 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11ad0(GM_CTX) {
    I2_FN(0x80011AD0u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80011AECu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 596);
        R(3) = R(31) + 596;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_803519F8;
        ctx->ctr = R(12);
        BCTRL(0x80011B10u);
        return;
    }
    R(3) = R(31) + 8;
    R(4) = 20;
    BL(0x80011B20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 596);
    R(3) = R(31) + 596;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_803519B8;
    ctx->ctr = R(12);
    BCTRL(0x80011B44u);
}
/* 0x80011B60 dCourseSelectGuide_c::finalizeState_DownExitAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11b60(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1099, R(0));
}
/* 0x80011B70 dCourseSelectGuide_c::initializeState_LeftOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11b70(GM_CTX) {
}
/* 0x80011B80 dCourseSelectGuide_c::executeState_LeftOnStageWait (NSMBW-Decomp) - 108 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11b80(GM_CTX) {
    I2_FN(0x80011B80u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1087);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 2;
    BL(0x80011BA8u, hle_fn_80010F40);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 1086);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 656);
    R(3) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351AF8;
    ctx->ctr = R(12);
    BCTRL(0x80011BD8u);
}
/* 0x80011BF0 dCourseSelectGuide_c::finalizeState_LeftOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11bf0(GM_CTX) {
}
/* 0x80011C00 dCourseSelectGuide_c::initializeState_LeftOnStageAnimeEndCheck (NSMBW-Decomp) - 24 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_11c00(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1100, R(0));
    R(4) = 10;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80011C20 dCourseSelectGuide_c::executeState_LeftOnStageAnimeEndCheck (NSMBW-Decomp) - 160 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn, fn_800C9490; 2 virtual calls */
static void csg_11c20(GM_CTX) {
    I2_FN(0x80011C20u);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80011C3Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 8;
            R(4) = 10;
            BL(0x80011C88u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) return;
            R(12) = gm_u32(R(31) + 656);
            R(3) = R(31) + 656;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80351B38;
            ctx->ctr = R(12);
            BCTRL(0x80011CACu);
            return;
        }
    }
    R(3) = R(31) + 8;
    R(4) = 10;
    BL(0x80011C5Cu, hle_fn_800C9490);
    R(12) = gm_u32(R(31) + 656);
    R(3) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351B78;
    ctx->ctr = R(12);
    BCTRL(0x80011C78u);
}
/* 0x80011CC0 dCourseSelectGuide_c::finalizeState_LeftOnStageAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11cc0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1100, R(0));
}
/* 0x80011CD0 dCourseSelectGuide_c::initializeState_LeftDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_11cd0(GM_CTX) {
    R(4) = 14;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x80011CE0 dCourseSelectGuide_c::executeState_LeftDisp (NSMBW-Decomp) - 96 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11ce0(GM_CTX) {
    I2_FN(0x80011CE0u);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80011CFCu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 656);
    R(3) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351B78;
    ctx->ctr = R(12);
    BCTRL(0x80011D2Cu);
}
/* 0x80011D40 dCourseSelectGuide_c::finalizeState_LeftDisp (NSMBW-Decomp) - 4 bytes */
static void csg_11d40(GM_CTX) {
}
/* 0x80011D50 dCourseSelectGuide_c::initializeState_LeftExitAnimeEndCheck (NSMBW-Decomp) - 76 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_11d50(GM_CTX) {
    I2_FN(0x80011D50u);
    R(4) = 14;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1100, R(0));
    R(3) = R(3) + 8;
    BL(0x80011D78u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 18;
    R(5) = 0;
    BL(0x80011D88u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80011DA0 dCourseSelectGuide_c::executeState_LeftExitAnimeEndCheck (NSMBW-Decomp) - 136 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_11da0(GM_CTX) {
    I2_FN(0x80011DA0u);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80011DBCu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 656);
        R(3) = R(31) + 656;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80351AF8;
        ctx->ctr = R(12);
        BCTRL(0x80011DE0u);
        return;
    }
    R(3) = R(31) + 8;
    R(4) = 18;
    BL(0x80011DF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 656);
    R(3) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351AB8;
    ctx->ctr = R(12);
    BCTRL(0x80011E14u);
}
/* 0x80011E30 dCourseSelectGuide_c::finalizeState_LeftExitAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11e30(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1100, R(0));
}
/* 0x80011E40 dCourseSelectGuide_c::initializeState_RightOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11e40(GM_CTX) {
}
/* 0x80011E50 dCourseSelectGuide_c::executeState_RightOnStageWait (NSMBW-Decomp) - 108 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11e50(GM_CTX) {
    I2_FN(0x80011E50u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1087);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 3;
    BL(0x80011E78u, hle_fn_80010F40);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 1086);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 716);
    R(3) = R(31) + 716;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351BF8;
    ctx->ctr = R(12);
    BCTRL(0x80011EA8u);
}
/* 0x80011EC0 dCourseSelectGuide_c::finalizeState_RightOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_11ec0(GM_CTX) {
}
/* 0x80011ED0 dCourseSelectGuide_c::initializeState_RightOnStageAnimeEndCheck (NSMBW-Decomp) - 24 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_11ed0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1101, R(0));
    R(4) = 9;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80011EF0 dCourseSelectGuide_c::executeState_RightOnStageAnimeEndCheck (NSMBW-Decomp) - 160 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn, fn_800C9490; 2 virtual calls */
static void csg_11ef0(GM_CTX) {
    I2_FN(0x80011EF0u);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x80011F0Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 8;
            R(4) = 9;
            BL(0x80011F58u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) return;
            R(12) = gm_u32(R(31) + 716);
            R(3) = R(31) + 716;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80351C38;
            ctx->ctr = R(12);
            BCTRL(0x80011F7Cu);
            return;
        }
    }
    R(3) = R(31) + 8;
    R(4) = 9;
    BL(0x80011F2Cu, hle_fn_800C9490);
    R(12) = gm_u32(R(31) + 716);
    R(3) = R(31) + 716;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351C78;
    ctx->ctr = R(12);
    BCTRL(0x80011F48u);
}
/* 0x80011F90 dCourseSelectGuide_c::finalizeState_RightOnStageAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_11f90(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1101, R(0));
}
/* 0x80011FA0 dCourseSelectGuide_c::initializeState_RightDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_11fa0(GM_CTX) {
    R(4) = 13;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x80011FB0 dCourseSelectGuide_c::executeState_RightDisp (NSMBW-Decomp) - 96 bytes; calls fn_80010F40; 1 virtual call */
static void csg_11fb0(GM_CTX) {
    I2_FN(0x80011FB0u);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x80011FCCu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1087);
        if (CMPS(R(0), 0) == 0) return;
    }
    R(12) = gm_u32(R(31) + 716);
    R(3) = R(31) + 716;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351C78;
    ctx->ctr = R(12);
    BCTRL(0x80011FFCu);
}
/* 0x80012010 dCourseSelectGuide_c::finalizeState_RightDisp (NSMBW-Decomp) - 4 bytes */
static void csg_12010(GM_CTX) {
}
/* 0x80012020 dCourseSelectGuide_c::initializeState_RightExitAnimeEndCheck (NSMBW-Decomp) - 76 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_12020(GM_CTX) {
    I2_FN(0x80012020u);
    R(4) = 13;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1101, R(0));
    R(3) = R(3) + 8;
    BL(0x80012048u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 17;
    R(5) = 0;
    BL(0x80012058u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80012070 dCourseSelectGuide_c::executeState_RightExitAnimeEndCheck (NSMBW-Decomp) - 136 bytes; calls fn_80010F40, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_12070(GM_CTX) {
    I2_FN(0x80012070u);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x8001208Cu, hle_fn_80010F40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 716);
        R(3) = R(31) + 716;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80351BF8;
        ctx->ctr = R(12);
        BCTRL(0x800120B0u);
        return;
    }
    R(3) = R(31) + 8;
    R(4) = 17;
    BL(0x800120C0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 716);
    R(3) = R(31) + 716;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351BB8;
    ctx->ctr = R(12);
    BCTRL(0x800120E4u);
}
/* 0x80012100 dCourseSelectGuide_c::finalizeState_RightExitAnimeEndCheck (NSMBW-Decomp) - 12 bytes */
static void csg_12100(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1101, R(0));
}
/* 0x80012110 dCourseSelectGuide_c::initializeState_ShadowOnStageWait (NSMBW-Decomp) - 4 bytes */
static void csg_12110(GM_CTX) {
}
/* 0x80012120 dCourseSelectGuide_c::executeState_ShadowOnStageWait (NSMBW-Decomp) - 40 bytes */
static void csg_12120(GM_CTX) {
    R(0) = gm_u8(R(3) + 1091);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 776; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_80351CF8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012150 dCourseSelectGuide_c::finalizeState_ShadowOnStageWait (NSMBW-Decomp) - 12 bytes */
static void csg_12150(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1091, R(0));
}
/* 0x80012160 dCourseSelectGuide_c::initializeState_ShadowOnStageAnimeEndCheck (NSMBW-Decomp) - 16 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_12160(GM_CTX) {
    R(4) = 21;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80012170 dCourseSelectGuide_c::executeState_ShadowOnStageAnimeEndCheck (NSMBW-Decomp) - 88 bytes; calls EmbedLayout_c::isAnimOn; 1 virtual call */
static void csg_12170(GM_CTX) {
    I2_FN(0x80012170u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80012190u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 776);
    R(3) = R(31) + 776;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351D38;
    ctx->ctr = R(12);
    BCTRL(0x800121B4u);
}
/* 0x800121D0 dCourseSelectGuide_c::finalizeState_ShadowOnStageAnimeEndCheck (NSMBW-Decomp) - 4 bytes */
static void csg_121d0(GM_CTX) {
}
/* 0x800121E0 dCourseSelectGuide_c::initializeState_ShadowDisp (NSMBW-Decomp) - 4 bytes */
static void csg_121e0(GM_CTX) {
}
/* 0x800121F0 dCourseSelectGuide_c::executeState_ShadowDisp (NSMBW-Decomp) - 40 bytes */
static void csg_121f0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1092);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 776; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_80351D78;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012220 dCourseSelectGuide_c::finalizeState_ShadowDisp (NSMBW-Decomp) - 12 bytes */
static void csg_12220(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1092, R(0));
}
/* 0x80012230 dCourseSelectGuide_c::initializeState_ShadowExitAnimeEndCheck (NSMBW-Decomp) - 16 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_12230(GM_CTX) {
    R(4) = 22;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x80012240 dCourseSelectGuide_c::executeState_ShadowExitAnimeEndCheck (NSMBW-Decomp) - 88 bytes; calls EmbedLayout_c::isAnimOn; 1 virtual call */
static void csg_12240(GM_CTX) {
    I2_FN(0x80012240u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80012260u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 776);
    R(3) = R(31) + 776;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351CB8;
    ctx->ctr = R(12);
    BCTRL(0x80012284u);
}
/* 0x800122A0 dCourseSelectGuide_c::finalizeState_ShadowExitAnimeEndCheck (NSMBW-Decomp) - 4 bytes */
static void csg_122a0(GM_CTX) {
}
/* 0x800122B0 dCourseSelectGuide_c::initializeState_ScrollGuideOnStageWait (NSMBW-Decomp) - 12 bytes */
static void csg_122b0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1096, R(0));
}
/* 0x800122C0 dCourseSelectGuide_c::executeState_ScrollGuideOnStageWait (NSMBW-Decomp) - 88 bytes */
static void csg_122c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1095);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 1084);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 1094);
            if (CMPS(R(0), 0) == 0) return;
            { uint32_t ea_ = R(3) + 836; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = D_80351DF8;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
            return;
        }
    }
    R(0) = 0;
    gm_set_u8(R(3) + 1095, R(0));
    gm_set_u8(R(3) + 1096, R(0));
    gm_set_u8(R(3) + 1084, R(0));
    gm_set_u8(R(3) + 1093, R(0));
}
/* 0x80012320 dCourseSelectGuide_c::finalizeState_ScrollGuideOnStageWait (NSMBW-Decomp) - 12 bytes */
static void csg_12320(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1094, R(0));
}
/* 0x80012330 dCourseSelectGuide_c::initializeState_ScrollGuideOnStageAnimeEndCheck (NSMBW-Decomp) - 132 bytes; calls EmbedLayout_c::enableNonLoopAnim */
static void csg_12330(GM_CTX) {
    I2_FN(0x80012330u);
    R(4) = 0;
    R(5) = 0;
    R(0) = 3;
    NV_R(31, 1);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1028, R(0));
    R(6) = gm_u32(R(3) + 932);
    gm_set_u8(R(3) + 1093, R(31));
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, R(0));
    R(6) = gm_u32(R(3) + 936);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, R(0));
    R(6) = gm_u32(R(3) + 940);
    R(3) = R(3) + 8;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, R(0));
    BL(0x80012398u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    gm_set_u8(R(30) + 1096, R(31));
}
/* 0x800123C0 dCourseSelectGuide_c::executeState_ScrollGuideOnStageAnimeEndCheck (NSMBW-Decomp) - 144 bytes; calls fn_800C9490, EmbedLayout_c::isAnimOn; 2 virtual calls */
static void csg_123c0(GM_CTX) {
    I2_FN(0x800123C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1095);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        R(3) = R(3) + 8;
        BL(0x800123ECu, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + 836);
        R(3) = R(31) + 836;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80351E78;
        ctx->ctr = R(12);
        BCTRL(0x80012408u);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 8;
    BL(0x80012418u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 836);
    R(3) = R(31) + 836;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351E38;
    ctx->ctr = R(12);
    BCTRL(0x8001243Cu);
}
/* 0x80012450 dCourseSelectGuide_c::finalizeState_ScrollGuideOnStageAnimeEndCheck (NSMBW-Decomp) - 4 bytes */
static void csg_12450(GM_CTX) {
}
/* 0x80012460 dCourseSelectGuide_c::initializeState_ScrollGuideDisp (NSMBW-Decomp) - 12 bytes; calls EmbedLayout_c::enableLoopAnim */
static void csg_12460(GM_CTX) {
    R(4) = 3;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base);
}
/* 0x80012470 dCourseSelectGuide_c::executeState_ScrollGuideDisp (NSMBW-Decomp) - 40 bytes */
static void csg_12470(GM_CTX) {
    R(0) = gm_u8(R(3) + 1095);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 836; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = D_80351E78;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800124A0 dCourseSelectGuide_c::finalizeState_ScrollGuideDisp (NSMBW-Decomp) - 4 bytes */
static void csg_124a0(GM_CTX) {
}
/* 0x800124B0 dCourseSelectGuide_c::initializeState_ScrollGuideExitAnimeEndCheck (NSMBW-Decomp) - 76 bytes; calls fn_800C9490, EmbedLayout_c::enableNonLoopAnim */
static void csg_124b0(GM_CTX) {
    I2_FN(0x800124B0u);
    R(4) = 3;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1095, R(0));
    R(3) = R(3) + 8;
    BL(0x800124D8u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 6;
    R(5) = 0;
    BL(0x800124E8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80012500 dCourseSelectGuide_c::executeState_ScrollGuideExitAnimeEndCheck (NSMBW-Decomp) - 88 bytes; calls EmbedLayout_c::isAnimOn; 1 virtual call */
static void csg_12500(GM_CTX) {
    I2_FN(0x80012500u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80012520u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(12) = gm_u32(R(31) + 836);
    R(3) = R(31) + 836;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80351DB8;
    ctx->ctr = R(12);
    BCTRL(0x80012544u);
}
/* 0x80012560 dCourseSelectGuide_c::finalizeState_ScrollGuideExitAnimeEndCheck (NSMBW-Decomp) - 84 bytes */
static void csg_12560(GM_CTX) {
    R(0) = 3;
    R(4) = 0;
    gm_set_u32(R(3) + 1028, R(0));
    R(5) = gm_u32(R(3) + 932);
    gm_set_u8(R(3) + 1096, R(4));
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    R(5) = gm_u32(R(3) + 936);
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    R(5) = gm_u32(R(3) + 940);
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    gm_set_u8(R(3) + 1093, R(4));
}
/* 0x800125C0 dCourseSelectGuide_c::WorldCourseNumberWrite (NSMBW-Decomp) - 216 bytes; calls dWmLib::GetCourseTypeFromCourseNo, fn_80010B50, fn_80010DD0, fn_8008F000 */
static void csg_125c0(GM_CTX) {
    I2_FN(0x800125C0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 32);
    R(0) = gm_u32(R(3) + 1036);
    NV_R(27, R(3));
    NV_R(29, R(4));
    NV_R(28, R(5));
    if (CMPS(R(0), R(4)) == 0) {
        R(11) = (sp + 32);
        return;
    }
    R(3) = R(29);
    BL(0x800125F4u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    gm_set_u32(R(27) + 1040, R(3));
    R(3) = R(27);
    R(4) = R(28);
    gm_set_u32(R(27) + 1036, R(29));
    BL(0x80012608u, hle_fn_80010B50);
    if (CMPS(R(28), 1) != 0) {
        R(3) = R(27);
        BL(0x80012618u, hle_fn_80010DD0);
    }
    R(3) = gm_u32(R(27) + 1004);
    NV_R(29, R(29) & 0xFFu);
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    NV_R(28, 0);
    R(4) = gm_u32(R(27) + 1032);
    R(0) = gm_u8(R(3) + 187);
    NV_R(31, R(5) + 8);
    NV_R(30, R(4) & 0xFFu);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        R(5) = R(30);
        R(6) = R(29);
        BL(0x80012654u, fn_8008F000);
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 2) >= 0) break;
            GM_LOOP();
            continue;
        }
        R(3) = gm_u32(R(27) + 1004);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
        break;
    }
    R(11) = (sp + 32);
}
/* 0x800126A0 dCourseSelectGuide_c::ControllerConnectCheck (NSMBW-Decomp) - 208 bytes; calls dMessage_c::getMesRes, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie */
static void csg_126a0(GM_CTX) {
    I2_FN(0x800126A0u);
    NV_R(30, R(3));
    R(4) = gm_u32(DGAMEKEY_C_M_INSTANCE);
    R(0) = gm_u32(R(3) + 1028);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(4) + 8));
    if (CMPS(R(31), R(0)) == 0) return;
    gm_set_u32(R(3) + 1028, R(31));
    BL(0x800126D8u, hle_getMesRes__10dMessage_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    NV_R(31, R(3));
    R(0) = 1;
    if (CR_BIT(ctx, 2)) R(0) = 0;
    R(3) = gm_u32(DINFO_C_M_INSTANCE);
    gm_set_u8(R(3) + 985, R(0));
    R(0) = gm_u8(R(30) + 1093);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(30) + 972);
        R(4) = R(31);
        R(5) = 4;
        R(6) = 10;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8001273Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    } else {
        R(3) = gm_u32(R(30) + 972);
        R(4) = R(31);
        R(5) = 4;
        R(6) = 14;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8001271Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(3) = gm_u32(R(30) + 976);
    R(4) = R(31);
    R(5) = 4;
    R(6) = 15;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80012758u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}
/* 0x80012770 (by use) - 8 bytes */
static void csg_12770(GM_CTX) {
    R(3) = 1;
}
/* 0x80012780 (by use) - 96 bytes; 1 virtual call */
static void csg_12780(GM_CTX) {
    I2_FN(0x80012780u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x800127B0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    gm_set_u32(R(30) + 12, R(31));
    R(3) = R(30) + 4;
}
/* 0x800127E0 (by use) - 12 bytes */
static void csg_127e0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x800127F0 (by use) - 28 bytes */
static void csg_127f0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012810 (by use) - 28 bytes */
static void csg_12810(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012830 (by use) - 28 bytes */
static void csg_12830(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012850 (by use) - 16 bytes */
static void csg_12850(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012860 (by use) - 16 bytes */
static void csg_12860(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012870 (by use) - 16 bytes */
static void csg_12870(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012880 (by use) - 12 bytes */
static void csg_12880(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 16, R(0));
}
/* 0x80012890 (by use) - 16 bytes */
static void csg_12890(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800128A0 (by use) - 8 bytes */
static void csg_128a0(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
}
/* 0x800128B0 (by use) - 16 bytes */
static void csg_128b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800128C0 (by use) - 8 bytes */
static void csg_128c0(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
}
/* 0x800128D0 (by use) - 16 bytes */
static void csg_128d0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800128E0 (by use) - 8 bytes */
static void csg_128e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 28);
}
/* 0x800128F0 (by use) - 16 bytes */
static void csg_128f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80012900 (by use) - 8 bytes */
static void csg_12900(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}
/* 0x800129A0 (by use) - 6204 bytes; calls __register_global_object_802DC780, dStateBase_c::__ct */
static void csg_129a0(GM_CTX) {
    I2_FN(0x800129A0u); gptr sp = gm_frame_sp;
    R(11) = (sp + 1200);
    LFS(2, F_8042B174);
    NV_R(29, D_802FE4A8);
    LFS(1, F_8042B178);
    R(6) = R(29) + 0;
    LFS(0, F_8042B17C);
    R(0) = gm_u32(D_8042CF6C);
    NV_R(28, D_803516A0);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_800141E0;
    R(5) = R(28) + 0;
    R(3) = 0;
    STFS(sp + 1160, 2);
    STFS(sp + 1164, 1);
    STFS(sp + 1168, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80012A08u, __register_global_object_802DC780);
    R(0) = gm_u8(D_80429C04);
    R(3) = gm_u32(D_8042CF84);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(D_80429BF8, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = D_80429C00;
        R(5) = 20;
        R(4) = 70;
        R(0) = 1;
        gm_set_u16(D_80429C00, R(5));
        gm_set_u16(R(3) + 2, R(4));
        gm_set_u8(D_80429C04, R(0));
    }
    R(3) = R(29) + 1696;
    R(6) = R(29) + 1708;
    R(5) = R(29) + 1720;
    NV_R(27, gm_u32(R(29) + 1696));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 24;
    R(10) = gm_u32(R(29) + 1708);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1720);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1124, R(27));
    gm_set_u32(sp + 1128, R(12));
    gm_set_u32(sp + 1132, R(11));
    gm_set_u32(sp + 1136, R(10));
    gm_set_u32(sp + 1140, R(9));
    gm_set_u32(sp + 1144, R(8));
    gm_set_u32(sp + 1148, R(7));
    gm_set_u32(sp + 1152, R(6));
    gm_set_u32(sp + 1156, R(0));
    BL(0x80012A98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 1148));
    NV_R(30, D_802FF63C);
    R(12) = gm_u32(sp + 1152);
    NV_R(31, 0x80010000u);
    R(11) = gm_u32(sp + 1156);
    R(4) = FN_80014240;
    R(10) = gm_u32(sp + 1136);
    R(5) = R(28) + 12;
    R(9) = gm_u32(sp + 1140);
    R(8) = gm_u32(sp + 1144);
    R(7) = gm_u32(sp + 1124);
    R(6) = gm_u32(sp + 1128);
    R(0) = gm_u32(sp + 1132);
    gm_set_u32(R(28) + 24, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012B00u, __register_global_object_802DC780);
    R(3) = R(29) + 1732;
    R(6) = R(29) + 1744;
    R(5) = R(29) + 1756;
    NV_R(27, gm_u32(R(29) + 1732));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2904;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 1744);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1756);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1088, R(27));
    gm_set_u32(sp + 1092, R(12));
    gm_set_u32(sp + 1096, R(11));
    gm_set_u32(sp + 1100, R(10));
    gm_set_u32(sp + 1104, R(9));
    gm_set_u32(sp + 1108, R(8));
    gm_set_u32(sp + 1112, R(7));
    gm_set_u32(sp + 1116, R(6));
    gm_set_u32(sp + 1120, R(0));
    BL(0x80012B60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 1112));
    R(12) = gm_u32(sp + 1116);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 1120);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 1100);
    R(9) = gm_u32(sp + 1104);
    R(8) = gm_u32(sp + 1108);
    R(7) = gm_u32(sp + 1088);
    R(6) = gm_u32(sp + 1092);
    R(0) = gm_u32(sp + 1096);
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012BBCu, __register_global_object_802DC780);
    R(3) = R(29) + 1768;
    R(6) = R(29) + 1780;
    R(5) = R(29) + 1792;
    NV_R(27, gm_u32(R(29) + 1768));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 1780);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1792);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1052, R(27));
    gm_set_u32(sp + 1056, R(12));
    gm_set_u32(sp + 1060, R(11));
    gm_set_u32(sp + 1064, R(10));
    gm_set_u32(sp + 1068, R(9));
    gm_set_u32(sp + 1072, R(8));
    gm_set_u32(sp + 1076, R(7));
    gm_set_u32(sp + 1080, R(6));
    gm_set_u32(sp + 1084, R(0));
    BL(0x80012C1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 1076));
    R(12) = gm_u32(sp + 1080);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 1084);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 1064);
    R(9) = gm_u32(sp + 1068);
    R(8) = gm_u32(sp + 1072);
    R(7) = gm_u32(sp + 1052);
    R(6) = gm_u32(sp + 1056);
    R(0) = gm_u32(sp + 1060);
    gm_set_u32(R(28) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012C78u, __register_global_object_802DC780);
    R(3) = R(29) + 1804;
    R(6) = R(29) + 1816;
    R(5) = R(29) + 1828;
    NV_R(27, gm_u32(R(29) + 1804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 1816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1828);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1016, R(27));
    gm_set_u32(sp + 1020, R(12));
    gm_set_u32(sp + 1024, R(11));
    gm_set_u32(sp + 1028, R(10));
    gm_set_u32(sp + 1032, R(9));
    gm_set_u32(sp + 1036, R(8));
    gm_set_u32(sp + 1040, R(7));
    gm_set_u32(sp + 1044, R(6));
    gm_set_u32(sp + 1048, R(0));
    BL(0x80012CD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 1040));
    R(12) = gm_u32(sp + 1044);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 1048);
    R(5) = R(28) + 200;
    R(10) = gm_u32(sp + 1028);
    R(9) = gm_u32(sp + 1032);
    R(8) = gm_u32(sp + 1036);
    R(7) = gm_u32(sp + 1016);
    R(6) = gm_u32(sp + 1020);
    R(0) = gm_u32(sp + 1024);
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012D34u, __register_global_object_802DC780);
    R(3) = R(29) + 1840;
    R(6) = R(29) + 1852;
    R(5) = R(29) + 1864;
    NV_R(27, gm_u32(R(29) + 1840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 280;
    R(10) = gm_u32(R(29) + 1852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1864);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 980, R(27));
    gm_set_u32(sp + 984, R(12));
    gm_set_u32(sp + 988, R(11));
    gm_set_u32(sp + 992, R(10));
    gm_set_u32(sp + 996, R(9));
    gm_set_u32(sp + 1000, R(8));
    gm_set_u32(sp + 1004, R(7));
    gm_set_u32(sp + 1008, R(6));
    gm_set_u32(sp + 1012, R(0));
    BL(0x80012D94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 280;
    NV_R(27, gm_u32(sp + 1004));
    R(12) = gm_u32(sp + 1008);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 1012);
    R(5) = R(28) + 264;
    R(10) = gm_u32(sp + 992);
    R(9) = gm_u32(sp + 996);
    R(8) = gm_u32(sp + 1000);
    R(7) = gm_u32(sp + 980);
    R(6) = gm_u32(sp + 984);
    R(0) = gm_u32(sp + 988);
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012DF0u, __register_global_object_802DC780);
    R(3) = R(29) + 1876;
    R(6) = R(29) + 1888;
    R(5) = R(29) + 1900;
    NV_R(27, gm_u32(R(29) + 1876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 344;
    R(10) = gm_u32(R(29) + 1888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1900);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 944, R(27));
    gm_set_u32(sp + 948, R(12));
    gm_set_u32(sp + 952, R(11));
    gm_set_u32(sp + 956, R(10));
    gm_set_u32(sp + 960, R(9));
    gm_set_u32(sp + 964, R(8));
    gm_set_u32(sp + 968, R(7));
    gm_set_u32(sp + 972, R(6));
    gm_set_u32(sp + 976, R(0));
    BL(0x80012E50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 344;
    NV_R(27, gm_u32(sp + 968));
    R(12) = gm_u32(sp + 972);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 976);
    R(5) = R(28) + 328;
    R(10) = gm_u32(sp + 956);
    R(9) = gm_u32(sp + 960);
    R(8) = gm_u32(sp + 964);
    R(7) = gm_u32(sp + 944);
    R(6) = gm_u32(sp + 948);
    R(0) = gm_u32(sp + 952);
    gm_set_u32(R(28) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012EACu, __register_global_object_802DC780);
    R(3) = R(29) + 1912;
    R(6) = R(29) + 1924;
    R(5) = R(29) + 1936;
    NV_R(27, gm_u32(R(29) + 1912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3184;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 408;
    R(10) = gm_u32(R(29) + 1924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1936);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 908, R(27));
    gm_set_u32(sp + 912, R(12));
    gm_set_u32(sp + 916, R(11));
    gm_set_u32(sp + 920, R(10));
    gm_set_u32(sp + 924, R(9));
    gm_set_u32(sp + 928, R(8));
    gm_set_u32(sp + 932, R(7));
    gm_set_u32(sp + 936, R(6));
    gm_set_u32(sp + 940, R(0));
    BL(0x80012F0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 408;
    NV_R(27, gm_u32(sp + 932));
    R(12) = gm_u32(sp + 936);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 940);
    R(5) = R(28) + 392;
    R(10) = gm_u32(sp + 920);
    R(9) = gm_u32(sp + 924);
    R(8) = gm_u32(sp + 928);
    R(7) = gm_u32(sp + 908);
    R(6) = gm_u32(sp + 912);
    R(0) = gm_u32(sp + 916);
    gm_set_u32(R(28) + 408, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80012F68u, __register_global_object_802DC780);
    R(3) = R(29) + 1948;
    R(6) = R(29) + 1960;
    R(5) = R(29) + 1972;
    NV_R(27, gm_u32(R(29) + 1948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3224;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 472;
    R(10) = gm_u32(R(29) + 1960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1972);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 872, R(27));
    gm_set_u32(sp + 876, R(12));
    gm_set_u32(sp + 880, R(11));
    gm_set_u32(sp + 884, R(10));
    gm_set_u32(sp + 888, R(9));
    gm_set_u32(sp + 892, R(8));
    gm_set_u32(sp + 896, R(7));
    gm_set_u32(sp + 900, R(6));
    gm_set_u32(sp + 904, R(0));
    BL(0x80012FC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 472;
    NV_R(27, gm_u32(sp + 896));
    R(12) = gm_u32(sp + 900);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 904);
    R(5) = R(28) + 456;
    R(10) = gm_u32(sp + 884);
    R(9) = gm_u32(sp + 888);
    R(8) = gm_u32(sp + 892);
    R(7) = gm_u32(sp + 872);
    R(6) = gm_u32(sp + 876);
    R(0) = gm_u32(sp + 880);
    gm_set_u32(R(28) + 472, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013024u, __register_global_object_802DC780);
    R(3) = R(29) + 1984;
    R(6) = R(29) + 1996;
    R(5) = R(29) + 2008;
    NV_R(27, gm_u32(R(29) + 1984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3280;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 536;
    R(10) = gm_u32(R(29) + 1996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2008);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 836, R(27));
    gm_set_u32(sp + 840, R(12));
    gm_set_u32(sp + 844, R(11));
    gm_set_u32(sp + 848, R(10));
    gm_set_u32(sp + 852, R(9));
    gm_set_u32(sp + 856, R(8));
    gm_set_u32(sp + 860, R(7));
    gm_set_u32(sp + 864, R(6));
    gm_set_u32(sp + 868, R(0));
    BL(0x80013084u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 536;
    NV_R(27, gm_u32(sp + 860));
    R(12) = gm_u32(sp + 864);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 868);
    R(5) = R(28) + 520;
    R(10) = gm_u32(sp + 848);
    R(9) = gm_u32(sp + 852);
    R(8) = gm_u32(sp + 856);
    R(7) = gm_u32(sp + 836);
    R(6) = gm_u32(sp + 840);
    R(0) = gm_u32(sp + 844);
    gm_set_u32(R(28) + 536, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800130E0u, __register_global_object_802DC780);
    R(3) = R(29) + 2020;
    R(6) = R(29) + 2032;
    R(5) = R(29) + 2044;
    NV_R(27, gm_u32(R(29) + 2020));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3324;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 600;
    R(10) = gm_u32(R(29) + 2032);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2044);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 800, R(27));
    gm_set_u32(sp + 804, R(12));
    gm_set_u32(sp + 808, R(11));
    gm_set_u32(sp + 812, R(10));
    gm_set_u32(sp + 816, R(9));
    gm_set_u32(sp + 820, R(8));
    gm_set_u32(sp + 824, R(7));
    gm_set_u32(sp + 828, R(6));
    gm_set_u32(sp + 832, R(0));
    BL(0x80013140u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 600;
    NV_R(27, gm_u32(sp + 824));
    R(12) = gm_u32(sp + 828);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 832);
    R(5) = R(28) + 584;
    R(10) = gm_u32(sp + 812);
    R(9) = gm_u32(sp + 816);
    R(8) = gm_u32(sp + 820);
    R(7) = gm_u32(sp + 800);
    R(6) = gm_u32(sp + 804);
    R(0) = gm_u32(sp + 808);
    gm_set_u32(R(28) + 600, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8001319Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2056;
    R(6) = R(29) + 2068;
    R(5) = R(29) + 2080;
    NV_R(27, gm_u32(R(29) + 2056));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 664;
    R(10) = gm_u32(R(29) + 2068);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2080);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 764, R(27));
    gm_set_u32(sp + 768, R(12));
    gm_set_u32(sp + 772, R(11));
    gm_set_u32(sp + 776, R(10));
    gm_set_u32(sp + 780, R(9));
    gm_set_u32(sp + 784, R(8));
    gm_set_u32(sp + 788, R(7));
    gm_set_u32(sp + 792, R(6));
    gm_set_u32(sp + 796, R(0));
    BL(0x800131FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 664;
    NV_R(27, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 796);
    R(5) = R(28) + 648;
    R(10) = gm_u32(sp + 776);
    R(9) = gm_u32(sp + 780);
    R(8) = gm_u32(sp + 784);
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
    gm_set_u32(R(28) + 664, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013258u, __register_global_object_802DC780);
    R(3) = R(29) + 2092;
    R(6) = R(29) + 2104;
    R(5) = R(29) + 2116;
    NV_R(27, gm_u32(R(29) + 2092));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3420;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 728;
    R(10) = gm_u32(R(29) + 2104);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2116);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 728, R(27));
    gm_set_u32(sp + 732, R(12));
    gm_set_u32(sp + 736, R(11));
    gm_set_u32(sp + 740, R(10));
    gm_set_u32(sp + 744, R(9));
    gm_set_u32(sp + 748, R(8));
    gm_set_u32(sp + 752, R(7));
    gm_set_u32(sp + 756, R(6));
    gm_set_u32(sp + 760, R(0));
    BL(0x800132B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 728;
    NV_R(27, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 760);
    R(5) = R(28) + 712;
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
    gm_set_u32(R(28) + 728, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013314u, __register_global_object_802DC780);
    R(3) = R(29) + 2128;
    R(6) = R(29) + 2140;
    R(5) = R(29) + 2152;
    NV_R(27, gm_u32(R(29) + 2128));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 792;
    R(10) = gm_u32(R(29) + 2140);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2152);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 692, R(27));
    gm_set_u32(sp + 696, R(12));
    gm_set_u32(sp + 700, R(11));
    gm_set_u32(sp + 704, R(10));
    gm_set_u32(sp + 708, R(9));
    gm_set_u32(sp + 712, R(8));
    gm_set_u32(sp + 716, R(7));
    gm_set_u32(sp + 720, R(6));
    gm_set_u32(sp + 724, R(0));
    BL(0x80013374u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 792;
    NV_R(27, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 724);
    R(5) = R(28) + 776;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32(R(28) + 792, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800133D0u, __register_global_object_802DC780);
    R(3) = R(29) + 2164;
    R(6) = R(29) + 2176;
    R(5) = R(29) + 2188;
    NV_R(27, gm_u32(R(29) + 2164));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 856;
    R(10) = gm_u32(R(29) + 2176);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2188);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 656, R(27));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x80013430u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 856;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 688);
    R(5) = R(28) + 840;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(28) + 856, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8001348Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2200;
    R(6) = R(29) + 2212;
    R(5) = R(29) + 2224;
    NV_R(27, gm_u32(R(29) + 2200));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3576;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 920;
    R(10) = gm_u32(R(29) + 2212);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2224);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(27));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x800134ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 920;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 652);
    R(5) = R(28) + 904;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(28) + 920, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013548u, __register_global_object_802DC780);
    R(3) = R(29) + 2236;
    R(6) = R(29) + 2248;
    R(5) = R(29) + 2260;
    NV_R(27, gm_u32(R(29) + 2236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 984;
    R(10) = gm_u32(R(29) + 2248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2260);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(27));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x800135A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 984;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 616);
    R(5) = R(28) + 968;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(28) + 984, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013604u, __register_global_object_802DC780);
    R(3) = R(29) + 2272;
    R(6) = R(29) + 2284;
    R(5) = R(29) + 2296;
    NV_R(27, gm_u32(R(29) + 2272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1048;
    R(10) = gm_u32(R(29) + 2284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2296);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(27));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x80013664u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1048;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 1032;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(28) + 1048, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800136C0u, __register_global_object_802DC780);
    R(3) = R(29) + 2308;
    R(6) = R(29) + 2320;
    R(5) = R(29) + 2332;
    NV_R(27, gm_u32(R(29) + 2308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3716;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1112;
    R(10) = gm_u32(R(29) + 2320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2332);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(27));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x80013720u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1112;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 1096;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(28) + 1112, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8001377Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2344;
    R(6) = R(29) + 2356;
    R(5) = R(29) + 2368;
    NV_R(27, gm_u32(R(29) + 2344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3772;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1176;
    R(10) = gm_u32(R(29) + 2356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2368);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x800137DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1176;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 1160;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(28) + 1176, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013838u, __register_global_object_802DC780);
    R(3) = R(29) + 2380;
    R(6) = R(29) + 2392;
    R(5) = R(29) + 2404;
    NV_R(27, gm_u32(R(29) + 2380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3812;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1240;
    R(10) = gm_u32(R(29) + 2392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2404);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(27));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x80013898u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1240;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 1224;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(28) + 1240, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800138F4u, __register_global_object_802DC780);
    R(3) = R(29) + 2416;
    R(6) = R(29) + 2428;
    R(5) = R(29) + 2440;
    NV_R(27, gm_u32(R(29) + 2416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1304;
    R(10) = gm_u32(R(29) + 2428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2440);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(27));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x80013954u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1304;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 1288;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(28) + 1304, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800139B0u, __register_global_object_802DC780);
    R(3) = R(29) + 2452;
    R(6) = R(29) + 2464;
    R(5) = R(29) + 2476;
    NV_R(27, gm_u32(R(29) + 2452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3912;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1368;
    R(10) = gm_u32(R(29) + 2464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2476);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(27));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x80013A10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1368;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 1352;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 1368, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013A6Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2488;
    R(6) = R(29) + 2500;
    R(5) = R(29) + 2512;
    NV_R(27, gm_u32(R(29) + 2488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1432;
    R(10) = gm_u32(R(29) + 2500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2512);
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
    BL(0x80013ACCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1432;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 1416;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 1432, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013B28u, __register_global_object_802DC780);
    R(3) = R(29) + 2524;
    R(6) = R(29) + 2536;
    R(5) = R(29) + 2548;
    NV_R(27, gm_u32(R(29) + 2524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4008;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1496;
    R(10) = gm_u32(R(29) + 2536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2548);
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
    BL(0x80013B88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1496;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 1480;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 1496, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013BE4u, __register_global_object_802DC780);
    R(3) = R(29) + 2560;
    R(6) = R(29) + 2572;
    R(5) = R(29) + 2584;
    NV_R(27, gm_u32(R(29) + 2560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1560;
    R(10) = gm_u32(R(29) + 2572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2584);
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
    BL(0x80013C44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1560;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 1544;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 1560, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013CA0u, __register_global_object_802DC780);
    R(3) = R(29) + 2596;
    R(6) = R(29) + 2608;
    R(5) = R(29) + 2620;
    NV_R(27, gm_u32(R(29) + 2596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1624;
    R(10) = gm_u32(R(29) + 2608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2620);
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
    BL(0x80013D00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1624;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 1608;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 1624, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013D5Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2632;
    R(6) = R(29) + 2644;
    R(5) = R(29) + 2656;
    NV_R(27, gm_u32(R(29) + 2632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4172;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1688;
    R(10) = gm_u32(R(29) + 2644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2656);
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
    BL(0x80013DBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1688;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 1672;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 1688, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013E18u, __register_global_object_802DC780);
    R(3) = R(29) + 2668;
    R(6) = R(29) + 2680;
    R(5) = R(29) + 2692;
    NV_R(27, gm_u32(R(29) + 2668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1752;
    R(10) = gm_u32(R(29) + 2680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2692);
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
    BL(0x80013E78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1752;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 1736;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 1752, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013ED4u, __register_global_object_802DC780);
    R(3) = R(29) + 2704;
    R(6) = R(29) + 2716;
    R(5) = R(29) + 2728;
    NV_R(27, gm_u32(R(29) + 2704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4272;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1816;
    R(10) = gm_u32(R(29) + 2716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2728);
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
    BL(0x80013F34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1816;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 1800;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 1816, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80013F90u, __register_global_object_802DC780);
    R(3) = R(29) + 2740;
    R(6) = R(29) + 2752;
    R(5) = R(29) + 2764;
    NV_R(27, gm_u32(R(29) + 2740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4328;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1880;
    R(10) = gm_u32(R(29) + 2752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2764);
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
    BL(0x80013FF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1880;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 1864;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 1880, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8001404Cu, __register_global_object_802DC780);
    R(3) = R(29) + 2776;
    R(6) = R(29) + 2788;
    R(5) = R(29) + 2800;
    NV_R(27, gm_u32(R(29) + 2776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1944;
    R(10) = gm_u32(R(29) + 2788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2800);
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
    BL(0x800140ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1944;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_80014240;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 1928;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 1944, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80014108u, __register_global_object_802DC780);
    R(3) = R(29) + 2812;
    R(6) = R(29) + 2824;
    R(5) = R(29) + 2836;
    NV_R(27, gm_u32(R(29) + 2812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2008;
    R(10) = gm_u32(R(29) + 2824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2836);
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
    BL(0x80014168u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2008;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = FN_80014240;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 1992;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 2008, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800141C4u, __register_global_object_802DC780);
    R(11) = (sp + 1200);
}

/* ================================================================== dStateBase_c pieces (by use) */
/* 0x800141E0 (by use) - 28 bytes; calls __destroy_arr_802DCA98 */
static void stb_141e0(GM_CTX) {
    R(3) = D_802FE4A8;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}
/* 0x80014200 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void stb_14200(GM_CTX) {
    I2_FN(0x80014200u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80014228u, __dl__FPv_802B9280);
    R(3) = R(31);
}

/* ================================================================== TileRenderer, TileRenderer::List */
/* 0x80014340 (by use) - 64 bytes; calls __dl__FPv_802B9280 */
static void tile_14340(GM_CTX) {
    I2_FN(0x80014340u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80014368u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x800145B0 TileRenderer::__ct - 60 bytes */
static void tile_145b0(GM_CTX) {
    LFS(1, F_8042B180);
    R(4) = 0;
    LFS(0, F_8042B184);
    R(0) = 1;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u16(R(3) + 8, R(4));
    gm_set_u8(R(3) + 10, R(4));
    gm_set_u8(R(3) + 11, R(0));
    STFS(R(3) + 12, 1);
    STFS(R(3) + 16, 1);
    STFS(R(3) + 24, 0);
    gm_set_u16(R(3) + 28, R(4));
    gm_set_u8(R(3) + 30, R(4));
}
/* 0x800145F0 TileRenderer::__dt - 64 bytes; calls __dl__FPv_802B9280 */
static void tile_145f0(GM_CTX) {
    I2_FN(0x800145F0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
        return;
    }
    BL(0x80014618u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80014630 (by use) - 8 bytes */
static void tile_14630(GM_CTX) {
    R(3) = gm_u16(R(3) + 8);
}
/* 0x80014640 (by use) - 20 bytes */
static void tile_14640(GM_CTX) {
    R(3) = gm_u8(R(3) + 11);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x80014660 (by use) - 8 bytes */
static void tile_14660(GM_CTX) {
    gm_set_u8(R(3) + 11, R(4));
}
/* 0x80014670 (by use) - 8 bytes */
static void tile_14670(GM_CTX) {
    LFS(1, R(3) + 12);
}
/* 0x80014680 (by use) - 8 bytes */
static void tile_14680(GM_CTX) {
    LFS(1, R(3) + 16);
}
/* 0x80014690 (by use) - 8 bytes */
static void tile_14690(GM_CTX) {
    LFS(1, R(3) + 20);
}
/* 0x800146A0 (by use) - 12 bytes */
static void tile_146a0(GM_CTX) {
    STFS(R(3) + 12, 1);
    STFS(R(3) + 16, 2);
}
/* 0x800146B0 TileRenderer::setPosition - 16 bytes */
static void tile_146b0(GM_CTX) {
    STFS(R(3) + 12, 1);
    STFS(R(3) + 16, 2);
    STFS(R(3) + 20, 3);
}
/* 0x800146C0 (by use) - 8 bytes */
static void tile_146c0(GM_CTX) {
    R(3) = gm_u8(R(3) + 10);
}
/* 0x800146D0 TileRenderer::setVars - 28 bytes */
static void tile_146d0(GM_CTX) {
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 10, R(4));
    STFS(R(3) + 24, 1);
    gm_set_u16(R(3) + 28, R(0));
    gm_set_u8(R(3) + 30, R(0));
}
/* 0x800146F0 (by use) - 28 bytes */
static void tile_146f0(GM_CTX) {
    R(5) = 2;
    R(0) = 0;
    gm_set_u8(R(3) + 10, R(5));
    STFS(R(3) + 24, 1);
    gm_set_u16(R(3) + 28, R(4));
    gm_set_u8(R(3) + 30, R(0));
}
/* 0x80014710 (by use) - 64 bytes; calls fn_800146C0 */
static void tile_14710(GM_CTX) {
    I2_FN(0x80014710u);
    NV_R(31, R(3));
    BL(0x80014728u, hle_fn_800146C0);
    R(0) = R(3) + -1;
    LFS(1, F_8042B184);
    if (CMPU(R(0), 0x1u) > 0) return;
    LFS(1, R(31) + 24);
}
/* 0x80014750 (by use) - 72 bytes; calls fn_800147A0 */
static void tile_14750(GM_CTX) {
    I2_FN(0x80014750u); gptr sp = gm_frame_sp;
    BL(0x80014760u, hle_fn_800147A0);
    R(3) = (int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 8, R(0));
    LFD(2, D_8042B190);
    gm_set_u32(sp + 12, R(3));
    LFS(0, F_8042B188);
    LFD(1, sp + 8);
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}
/* 0x800147A0 (by use) - 64 bytes; calls fn_800146C0 */
static void tile_147a0(GM_CTX) {
    I2_FN(0x800147A0u);
    NV_R(31, R(3));
    BL(0x800147B8u, hle_fn_800146C0);
    R(0) = R(3) + -2;
    R(3) = 0;
    if (CMPU(R(0), 0x1u) > 0) return;
    R(3) = gm_s16(R(31) + 28);
}
/* 0x800147E0 (by use) - 64 bytes; calls fn_800146C0 */
static void tile_147e0(GM_CTX) {
    I2_FN(0x800147E0u);
    NV_R(31, R(3));
    BL(0x800147F8u, hle_fn_800146C0);
    if (CMPS(R(3), 3) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u8(R(31) + 30);
}
/* 0x80014820 List::add - 56 bytes */
static void tile_14820(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(R(3) + 8, R(4));
        gm_set_u32(R(3) + 4, R(4));
        R(4) = gm_u32(R(3) + 0);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 0, R(0));
        return;
    }
    gm_set_u32(R(4) + 0, R(0));
    R(5) = gm_u32(R(3) + 8);
    gm_set_u32(R(5) + 4, R(4));
    gm_set_u32(R(3) + 8, R(4));
    R(4) = gm_u32(R(3) + 0);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 0, R(0));
}
/* 0x80014860 List::remove - 80 bytes */
static void tile_14860(GM_CTX) {
    R(5) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(4) + 4);
    if (CMPS(R(5), 0) == 0) {
        gm_set_u32(R(3) + 4, R(6));
    } else {
        gm_set_u32(R(5) + 4, R(6));
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    if (CMPS(R(6), 0) == 0) {
        gm_set_u32(R(3) + 8, R(5));
        R(4) = gm_u32(R(3) + 0);
        R(0) = R(4) + -1;
        gm_set_u32(R(3) + 0, R(0));
        return;
    }
    gm_set_u32(R(6) + 0, R(5));
    R(0) = 0;
    gm_set_u32(R(4) + 4, R(0));
    R(4) = gm_u32(R(3) + 0);
    R(0) = R(4) + -1;
    gm_set_u32(R(3) + 0, R(0));
}
/* 0x800148B0 (by use) - 64 bytes; calls List::remove */
static void tile_148b0(GM_CTX) {
    I2_FN(0x800148B0u);
    NV_R(31, R(3));
    for (;;) {
        R(4) = gm_u32(R(31) + 8);
        if (CMPS(R(4), 0) == 0) return;
        GM_LOOP();
        R(3) = R(31);
        BL(0x800148D0u, hle_remove__Q212TileRenderer4ListFP12TileRenderer);
    }
}
/* 0x800148F0 GKI_init_timer_list - 20 bytes */
static void tile_148f0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
}
/* 0x80014910 (by use) - 96 bytes; calls fn_800148B0, __dl__FPv_802B9280 */
static void tile_14910(GM_CTX) {
    I2_FN(0x80014910u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) BL(0x80014944u, hle_fn_800148B0);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80014954u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80014970 (by use) - 68 bytes; calls scnLeaf_c::__ct */
static void tile_14970(GM_CTX) {
    I2_FN(0x80014970u);
    NV_R(31, R(3));
    BL(0x80014988u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(0) = 0;
    R(3) = D_802FF690;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 8, R(0));
}
/* 0x800149C0 (by use) - 96 bytes; calls scnLeaf_c::__dt, __dl__FPv_802B9280 */
static void tile_149c0(GM_CTX) {
    I2_FN(0x800149C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800149F4u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80014A04u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80014A20 (by use) - 8 bytes; calls fn_802D3370 */
static void tile_14a20(GM_CTX) {
    R(3) = gm_u32(R(3) + 8);
    hle_fn_802D3370(ctx, base);
}
/* 0x80014A30 (by use) - 152 bytes; calls fn_802D3700, fn_80007510, ScnObj::SetPriorityDrawOpa, ScnObj::SetPriorityDrawXlu */
static void tile_14a30(GM_CTX) {
    I2_FN(0x80014A30u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 6;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(7) = gm_u32(MVIDEO_M_VIDEO);
    R(4) = gm_u32(R(7) + 0);
    R(3) = gm_u16(R(4) + 4);
    R(0) = gm_u16(R(4) + 6);
    R(3) = rotl32(R(3), 31) & 0xFFFFu;
    R(4) = rotl32(R(0), 31) & 0xFFFFu;
    BL(0x80014A7Cu, hle_fn_802D3700);
    gm_set_u32(R(28) + 8, R(3));
    R(3) = R(28);
    R(4) = R(29);
    R(5) = 0;
    BL(0x80014A90u, hle_fn_80007510);
    R(3) = gm_u32(R(28) + 4);
    R(4) = R(30);
    BL(0x80014A9Cu, hle_SetPriorityDrawOpa__Q34nw4r3g3d6ScnObjFi);
    R(3) = gm_u32(R(28) + 4);
    R(4) = R(31);
    BL(0x80014AA8u, hle_SetPriorityDrawXlu__Q34nw4r3g3d6ScnObjFi);
}
/* 0x80014AD0 (by use) - 88 bytes; calls fn_802C02C0 */
static void tile_14ad0(GM_CTX) {
    R(8) = gm_u32(R(3) + 8);
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(0) = gm_u8(R(8) + 24);
    R(7) = -1;
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(8) + 24, R(0));
    R(8) = gm_u32(R(3) + 8);
    R(0) = gm_u8(R(8) + 24);
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    gm_set_u8(R(8) + 24, R(0));
    R(8) = gm_u32(R(3) + 8);
    R(0) = gm_u8(R(8) + 24);
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    gm_set_u8(R(8) + 24, R(0));
    R(8) = gm_u32(R(3) + 8);
    R(0) = gm_u8(R(8) + 24);
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(8) + 24, R(0));
    R(3) = gm_u32(R(3) + 8);
    hle_fn_802C02C0(ctx, base);
}
/* 0x80014B30 (by use) - 68 bytes; calls scnLeaf_c::__ct */
static void tile_14b30(GM_CTX) {
    I2_FN(0x80014B30u);
    NV_R(31, R(3));
    BL(0x80014B48u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(0) = 0;
    R(3) = D_802FF670;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 8, R(0));
}
/* 0x80014B80 (by use) - 96 bytes; calls scnLeaf_c::__dt, __dl__FPv_802B9280 */
static void tile_14b80(GM_CTX) {
    I2_FN(0x80014B80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80014BB4u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80014BC4u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80014BE0 (by use) - 8 bytes; calls fn_80007510 */
static void tile_14be0(GM_CTX) {
    R(5) = 0;
    hle_fn_80007510(ctx, base);
}
/* 0x80014BF0 (by use) - 760 bytes; calls GXSetViewport, GXSetScissor, fn_801C9D20, C_MTXOrtho_801C1350, GXSetProjection, mTexture_c::load, GXSetNumChans_801C6AC0, GXSetNumTexGens_801C4A20 .. */
static void tile_14bf0(GM_CTX) {
    I2_FN(0x80014BF0u); gptr sp = gm_frame_sp;
    LFS(1, F_8042B198);
    R(0) = 0x43300000u;
    LFD(4, D_8042B1A0);
    FMR(2, 1);
    FMR(5, 1);
    LFS(6, F_8042B19C);
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 80, R(0));
    R(4) = gm_u16(R(5) + 4);
    R(3) = gm_u16(R(5) + 6);
    NV_R(31, rotl32(R(4), 1) & 0xFFFEu);
    gm_set_u32(sp + 84, R(31));
    NV_R(30, rotl32(R(3), 1) & 0xFFFEu);
    LFD(0, sp + 80);
    gm_set_u32(sp + 92, R(30));
    FS(3, F(0) - F(4));
    gm_set_u32(sp + 88, R(0));
    LFD(0, sp + 88);
    FS(4, F(0) - F(4));
    BL(0x80014C5Cu, hle_GXSetViewport);
    R(5) = R(31);
    R(6) = R(30);
    R(3) = 0;
    R(4) = 0;
    BL(0x80014C70u, hle_GXSetScissor);
    R(3) = 0;
    R(4) = 0;
    BL(0x80014C7Cu, fn_801C9D20);
    LFS(1, F_8042B198);
    R(3) = (sp + 16);
    LFS(2, F_8042B19C);
    FMR(3, 1);
    FMR(4, 2);
    FMR(5, 1);
    FMR(6, 2);
    BL(0x80014C9Cu, C_MTXOrtho_801C1350);
    R(3) = (sp + 16);
    R(4) = 1;
    BL(0x80014CA8u, hle_GXSetProjection);
    R(3) = gm_u32(R(29) + 8);
    R(4) = 0;
    BL(0x80014CB4u, hle_load__10mTexture_cFUi);
    R(3) = 0;
    BL(0x80014CBCu, GXSetNumChans_801C6AC0);
    R(3) = 1;
    BL(0x80014CC4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x80014CE0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0;
    BL(0x80014CE8u, GXSetNumIndStages_801C8110);
    R(3) = 1;
    BL(0x80014CF0u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x80014CF8u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x80014D0Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x80014D24u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80014D40u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 7;
    BL(0x80014D58u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80014D74u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    BL(0x80014D7Cu, GXSetZCompLoc_801C8EB0);
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    R(6) = 15;
    BL(0x80014D90u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x80014DA0u, GXSetZMode_801C8E70);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x80014DB8u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_8042B198);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(4) = (sp + 12);
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x80014DDCu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80014DECu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x80014DF4u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80014DFCu, GXSetDither_801C8F90);
    R(0) = -1;
    gm_set_u32(sp + 8, R(0));
    R(4) = (sp + 8);
    R(3) = 1;
    BL(0x80014E10u, GXSetTevColor_801C8430);
    R(4) = 0;
    R(3) = D_80377C58;
    BL(0x80014E20u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80014E28u, GXSetCurrentMtx_801C9A60);
    BL(0x80014E2Cu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80014E38u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80014E44u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80014E5Cu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80014E74u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x80014E84u, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    R(0) = 1;
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
    gm_set_u8(GX_FIFO, R(31));
    gm_set_u8(GX_FIFO, R(0));
}
/* 0x80014EF0 (by use) - 4 bytes */
static void tile_14ef0(GM_CTX) {
}
/* 0x80014F00 (by use) - 4 bytes */
static void tile_14f00(GM_CTX) {
}

/* ================================================================== dSmallScore_c (d_SmallScore.cpp) */
/* 0x80014F10 dSmallScore_c::dSmallScore_c (ctor) (NSMBW-Decomp) - 112 bytes; calls EmbedLayout_c::__ct */
static void ssc_14f10(GM_CTX) {
    I2_FN(0x80014F10u);
    R(4) = D_802FF738;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x80014F38u, hle___ct__Q23m2d13EmbedLayout_cFv);
    LFS(1, F_8042B1A8);
    R(0) = 0;
    LFS(0, F_8042B1AC);
    R(3) = R(31);
    STFS(R(31) + 412, 1);
    STFS(R(31) + 416, 1);
    STFS(R(31) + 420, 1);
    STFS(R(31) + 424, 1);
    STFS(R(31) + 444, 0);
    STFS(R(31) + 448, 0);
    gm_set_u8(R(31) + 540, R(0));
    gm_set_u8(R(31) + 541, R(0));
    gm_set_u32(R(31) + 520, R(0));
}
/* 0x80014F80 dSmallScore_c::~dSmallScore_c (dtor) (NSMBW-Decomp) - 100 bytes; calls EmbedLayout_c::__dt, __dl__FPv_802B9280 */
static void ssc_14f80(GM_CTX) {
    I2_FN(0x80014F80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = 0;
    gm_set_u32(D_80429C08, R(0));
    R(4) = -1;
    R(3) = R(3) + 4;
    BL(0x80014FB8u, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80014FC8u, __dl__FPv_802B9280);
    R(3) = R(30);
}
/* 0x80014FF0 dSmallScore_c::createLayout (NSMBW-Decomp) - 356 bytes; calls CBGetBytesAvailableForRead, EmbedLayout_c::getTextBoxes, dMessage_c::getMesRes, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie, EmbedLayout_c::getPanes; 1 virtual call */
static void ssc_14ff0(GM_CTX) {
    I2_FN(0x80014FF0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 541);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    gm_set_u32(R(3) + 136, R(4));
    R(4) = S_POINTGET_02_BRLYT;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 12);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 4;
    BCTRL(0x8001503Cu);
    R(3) = R(31) + 4;
    BL(0x80015044u, hle_CBGetBytesAvailableForRead);
    gm_set_u32(R(31) + 468, R(3));
    R(3) = R(31) + 4;
    R(5) = R(31) + 472;
    R(4) = D_802FF700;
    R(6) = 6;
    BL(0x80015060u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    BL(0x80015064u, hle_getMesRes__10dMessage_cFv);
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 488);
    R(5) = 103;
    R(6) = 50;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80015080u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(31) + 4;
    R(5) = R(31) + 496;
    R(4) = D_80427758;
    R(6) = 1;
    BL(0x80015094u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(8) = gm_u32(R(31) + 472);
    R(6) = 7;
    R(5) = 4;
    R(4) = 1;
    R(7) = gm_u8(R(8) + 187);
    R(0) = 0;
    R(3) = 1;
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 476);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 480);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 484);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 488);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 492);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 496);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    R(8) = gm_u32(R(31) + 468);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, R(7));
    gm_set_u8(R(31) + 16, R(6));
    gm_set_u32(R(31) + 504, R(5));
    gm_set_u8(R(31) + 541, R(4));
    gm_set_u8(R(31) + 542, R(0));
    gm_set_u8(R(31) + 543, R(0));
    gm_set_u8(R(31) + 545, R(0));
}
/* 0x800151F0 dSmallScore_c::doDelete (NSMBW-Decomp) - 8 bytes; calls EmbedLayout_c::free */
static void ssc_151f0(GM_CTX) {
    R(3) = R(3) + 4;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base);
}
/* 0x80015200 dSmallScore_c::setPlayer1upColor (NSMBW-Decomp) - 8 bytes; calls dGameCom::Player1upColor */
static void ssc_15200(GM_CTX) {
    R(3) = gm_u32(R(3) + 484);
    Player1upColor__8dGameComFP12LytTextBox_ci_800B4730(ctx, base);
}
/* 0x80015210 dSmallScore_c::setPlayer1000Color (NSMBW-Decomp) - 412 bytes; 2 virtual calls */
static void ssc_15210(GM_CTX) {
    I2_FN(0x80015210u); gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429C0C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = 0x80350000u;
        NV_R(30, 255);
        R(10) = D_80351EA8;
        R(9) = 0;
        R(8) = 50;
        R(11) = 120;
        R(7) = 250;
        R(6) = 185;
        R(5) = 220;
        R(0) = 1;
        gm_set_u8(D_80351EA8, R(30));
        gm_set_u8(R(10) + 1, R(11));
        gm_set_u8(R(10) + 2, R(9));
        gm_set_u8(R(10) + 3, R(30));
        gm_set_u8(R(10) + 4, R(8));
        gm_set_u8(R(10) + 5, R(7));
        gm_set_u8(R(10) + 6, R(8));
        gm_set_u8(R(10) + 7, R(30));
        gm_set_u8(R(10) + 8, R(9));
        gm_set_u8(R(10) + 9, R(6));
        gm_set_u8(R(10) + 10, R(5));
        gm_set_u8(R(10) + 11, R(30));
        gm_set_u8(R(10) + 12, R(30));
        gm_set_u8(R(10) + 13, R(30));
        gm_set_u8(R(10) + 14, R(9));
        gm_set_u8(R(10) + 15, R(30));
        gm_set_u8(R(10) + 16, R(30));
        gm_set_u8(R(10) + 17, R(30));
        gm_set_u8(R(10) + 18, R(30));
        gm_set_u8(R(10) + 19, R(30));
        gm_set_u8(D_80429C0C, R(0));
    }
    R(0) = gm_u8(D_80429C0D);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = 0x80350000u;
        NV_R(30, 255);
        R(10) = D_80351EBC;
        R(11) = 200;
        R(9) = 40;
        R(8) = 0;
        R(7) = 210;
        R(6) = 250;
        R(5) = 180;
        R(0) = 1;
        gm_set_u8(D_80351EBC, R(30));
        gm_set_u8(R(10) + 1, R(11));
        gm_set_u8(R(10) + 2, R(9));
        gm_set_u8(R(10) + 3, R(30));
        gm_set_u8(R(10) + 4, R(30));
        gm_set_u8(R(10) + 5, R(30));
        gm_set_u8(R(10) + 6, R(8));
        gm_set_u8(R(10) + 7, R(30));
        gm_set_u8(R(10) + 8, R(7));
        gm_set_u8(R(10) + 9, R(30));
        gm_set_u8(R(10) + 10, R(6));
        gm_set_u8(R(10) + 11, R(30));
        gm_set_u8(R(10) + 12, R(30));
        gm_set_u8(R(10) + 13, R(30));
        gm_set_u8(R(10) + 14, R(5));
        gm_set_u8(R(10) + 15, R(30));
        gm_set_u8(R(10) + 16, R(30));
        gm_set_u8(R(10) + 17, R(30));
        gm_set_u8(R(10) + 18, R(30));
        gm_set_u8(R(10) + 19, R(30));
        gm_set_u8(D_80429C0D, R(0));
    }
    NV_R(30, rotl32(R(4), 2) & 0xFFFFFFFCu);
    R(6) = D_80351EA8;
    R(5) = (sp + 12);
    R(0) = gm_u32(R(6) + R(30));
    R(4) = 0;
    gm_set_u32(sp + 12, R(0));
    R(3) = gm_u32(R(3) + 476);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTRL(0x80015368u);
    R(5) = (sp + 8);
    R(3) = D_80351EBC;
    R(4) = 2;
    R(0) = gm_u32(R(3) + R(30));
    gm_set_u32(sp + 8, R(0));
    R(3) = gm_u32(R(31) + 476);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTRL(0x80015394u);
}
/* 0x800153B0 dSmallScore_c::setPlayer100Color (NSMBW-Decomp) - 304 bytes; 1 virtual call */
static void ssc_153b0(GM_CTX) {
    I2_FN(0x800153B0u); gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(0) = gm_u8(D_80429C0E);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = 0x80350000u;
        NV_R(31, 255);
        R(10) = D_80351ED0;
        R(8) = 70;
        R(7) = 250;
        R(11) = 150;
        R(9) = 85;
        R(6) = 200;
        R(5) = 230;
        R(4) = 80;
        R(0) = 1;
        gm_set_u8(D_80351ED0, R(31));
        gm_set_u8(R(10) + 1, R(11));
        gm_set_u8(R(10) + 2, R(9));
        gm_set_u8(R(10) + 3, R(31));
        gm_set_u8(R(10) + 4, R(8));
        gm_set_u8(R(10) + 5, R(7));
        gm_set_u8(R(10) + 6, R(8));
        gm_set_u8(R(10) + 7, R(31));
        gm_set_u8(R(10) + 8, R(8));
        gm_set_u8(R(10) + 9, R(6));
        gm_set_u8(R(10) + 10, R(5));
        gm_set_u8(R(10) + 11, R(31));
        gm_set_u8(R(10) + 12, R(7));
        gm_set_u8(R(10) + 13, R(31));
        gm_set_u8(R(10) + 14, R(4));
        gm_set_u8(R(10) + 15, R(31));
        gm_set_u8(R(10) + 16, R(7));
        gm_set_u8(R(10) + 17, R(31));
        gm_set_u8(R(10) + 18, R(31));
        gm_set_u8(R(10) + 19, R(31));
        gm_set_u8(D_80429C0E, R(0));
    }
    R(3) = gm_u32(R(3) + 472);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    BCTRL(0x80015468u);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = D_80351ED0;
    R(4) = R(5) + R(0);
    R(5) = gm_u8(R(5) + R(0));
    R(0) = gm_u8(R(4) + 1);
    gm_set_u16(sp + 8, R(5));
    R(6) = gm_u8(R(4) + 2);
    gm_set_u16(sp + 10, R(0));
    R(5) = gm_u8(R(4) + 3);
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 16, R(0));
    R(4) = gm_s16(sp + 16);
    gm_set_u16(sp + 12, R(6));
    R(0) = gm_s16(sp + 18);
    gm_set_u16(R(3) + 24, R(4));
    gm_set_u16(sp + 14, R(5));
    R(4) = gm_u32(sp + 12);
    gm_set_u32(sp + 20, R(4));
    gm_set_u16(R(3) + 26, R(0));
    R(0) = gm_s16(sp + 20);
    gm_set_u16(R(3) + 28, R(0));
    R(0) = gm_s16(sp + 22);
    gm_set_u16(R(3) + 30, R(0));
}
/* 0x800154E0 dSmallScore_c::chgColor (NSMBW-Decomp) - 156 bytes; calls fn_80015200 */
static void ssc_154e0(GM_CTX) {
    I2_FN(0x800154E0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 542);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 524);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 524, R(0));
    if (CMPS(R(0), 10) < 0) return;
    R(0) = 0;
    gm_set_u32(R(3) + 524, R(0));
    NV_R(31, gm_u32(R(3) + 528));
    R(3) = gm_u32(DINFO_C_M_INSTANCE);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    for (;;) {
        NV_R(31, R(31) + 1);
        R(3) = R(3) + 4;
        if (CMPS(R(31), 4) >= 0) {
            NV_R(31, 0);
            break;
        }
        R(0) = gm_u32(R(3) + 900);
        if (CMPS(R(0), 3) == 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80015560u, hle_fn_80015200);
    gm_set_u32(R(30) + 528, R(31));
}
/* 0x80015580 dSmallScore_c::setNormalOrBlueColor (NSMBW-Decomp) - 304 bytes; 2 virtual calls */
static void ssc_15580(GM_CTX) {
    I2_FN(0x80015580u); gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429C0F);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = D_80429C10;
        R(8) = 255;
        R(7) = 10;
        R(5) = 60;
        R(4) = 120;
        R(0) = 1;
        gm_set_u8(D_80429C10, R(8));
        gm_set_u8(R(6) + 1, R(7));
        gm_set_u8(R(6) + 2, R(7));
        gm_set_u8(R(6) + 3, R(8));
        gm_set_u8(R(6) + 4, R(5));
        gm_set_u8(R(6) + 5, R(4));
        gm_set_u8(R(6) + 6, R(8));
        gm_set_u8(R(6) + 7, R(8));
        gm_set_u8(D_80429C0F, R(0));
    }
    R(0) = gm_u8(D_80429C18);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = D_80429C20;
        R(8) = 255;
        R(7) = 150;
        R(5) = 200;
        R(4) = 240;
        R(0) = 1;
        gm_set_u8(D_80429C20, R(8));
        gm_set_u8(R(6) + 1, R(7));
        gm_set_u8(R(6) + 2, R(7));
        gm_set_u8(R(6) + 3, R(8));
        gm_set_u8(R(6) + 4, R(5));
        gm_set_u8(R(6) + 5, R(4));
        gm_set_u8(R(6) + 6, R(8));
        gm_set_u8(R(6) + 7, R(8));
        gm_set_u8(D_80429C18, R(0));
    }
    R(0) = gm_u8(R(3) + 545);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 545, R(0));
        R(4) = 1;
    }
    NV_R(30, rotl32(R(4), 2) & 0xFFFFFFFCu);
    R(4) = D_80429C10;
    R(0) = gm_u32(R(4) + R(30));
    R(5) = (sp + 12);
    gm_set_u32(sp + 12, R(0));
    R(4) = 0;
    R(3) = gm_u32(R(3) + 480);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTRL(0x80015670u);
    R(3) = D_80429C20;
    R(5) = (sp + 8);
    R(0) = gm_u32(R(3) + R(30));
    R(4) = 2;
    gm_set_u32(sp + 8, R(0));
    R(3) = gm_u32(R(31) + 480);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTRL(0x80015698u);
}
/* 0x800156B0 dSmallScore_c::ScissorMaskSet (NSMBW-Decomp) - 200 bytes; calls dGameCom::GetAspectRatio */
static void ssc_156b0(GM_CTX) {
    I2_FN(0x800156B0u); gptr sp = gm_frame_sp;
    LFS(0, F_8042B1A8);
    R(0) = 0;
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    gm_set_u8(sp + 24, R(0));
    BL(0x800156E4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(MVIDEO_M_VIDEO);
        R(3) = 0x43300000u;
        LFS(0, R(31) + 456);
        R(0) = 1;
        R(4) = gm_u32(R(4) + 0);
        LFS(1, R(31) + 452);
        R(4) = gm_u16(R(4) + 6);
        gm_set_u32(sp + 36, R(4));
        LFD(5, D_8042B1B8);
        gm_set_u32(sp + 32, R(3));
        LFS(3, R(31) + 456);
        LFD(4, sp + 32);
        STFS(sp + 20, 0);
        FS(4, F(4) - F(5));
        LFS(2, F_8042B1B0);
        STFS(sp + 16, 1);
        FS(0, F(4) - F(3));
        gm_set_u8(sp + 24, R(0));
        FS(0, F(2) * F(0));
        STFS(sp + 12, 0);
    }
    LFS(3, sp + 8);
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(0) = gm_u8(sp + 24);
    STFS(R(31) + 148, 3);
    STFS(R(31) + 152, 2);
    STFS(R(31) + 156, 1);
    STFS(R(31) + 160, 0);
    gm_set_u8(R(31) + 164, R(0));
}
/* 0x80015780 dSmallScore_c::BigSmallAnime (NSMBW-Decomp) - 216 bytes */
static void ssc_15780(GM_CTX) {
    GM_FN(0x80015780u); GM_NV_KEEP; gptr sp = gm_frame_sp;
    LFS(2, F_8042B1C0);
    R(0) = gm_u32(R(3) + 536);
    LFS(1, R(3) + 444);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 460);
    R(4) = R(3) + R(0);
    LFS(3, R(3) + 448);
    FS(1, F(1) + F(0));
    LFS(0, R(3) + 464);
    R(4) = gm_u32(R(4) + 472);
    FS(0, F(3) + F(0));
    STFS(sp + 8, 2);
    STFS(R(4) + 68, 1);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(3) + 532);
    STFS(sp + 12, 2);
    R(0) = R(4) + 1;
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    gm_set_u32(R(3) + 532, R(0));
    if (CMPS(R(0), 10) >= 0) {
        R(0) = gm_u8(R(3) + 544);
        R(4) = 0;
        gm_set_u32(R(3) + 532, R(4));
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(R(3) + 544, R(4));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 544, R(0));
        }
    }
    R(0) = gm_u8(R(3) + 544);
    if (CMPS(R(0), 0) == 0) {
        LFS(3, R(3) + 460);
        LFS(2, sp + 8);
        LFS(1, R(3) + 464);
        LFS(0, sp + 12);
        FS(2, F(3) + F(2));
        FS(0, F(1) + F(0));
        STFS(R(3) + 460, 2);
        STFS(R(3) + 464, 0);
        return;
    }
    LFS(3, R(3) + 460);
    LFS(2, sp + 8);
    LFS(1, R(3) + 464);
    LFS(0, sp + 12);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + 460, 2);
    STFS(R(3) + 464, 0);
}
/* 0x80015860 dSmallScore_c::MakeStart (NSMBW-Decomp) - 488 bytes; calls fn_800153B0, fn_80015210, fn_80015200, fn_80015580, dMessage_c::getMesRes, WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie, fn_800156B0 */
static void ssc_15860(GM_CTX) {
    I2_FN(0x80015860u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 508);
    R(4) = gm_u32(R(3) + 520);
    gm_set_u32(R(3) + 528, R(4));
    if (CMPS(R(0), 21) >= 0) {
        R(4) = gm_u32(R(3) + 488);
        NV_R(31, 5);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, R(0));
        R(4) = gm_u32(R(3) + 492);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, R(0));
        R(3) = gm_u32(R(3) + 496);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
    } else {
        if (CMPS(R(0), 3) <= 0) {
            BL(0x800158E0u, hle_fn_800153B0);
            NV_R(31, 0);
        } else if (CMPS(R(0), 7) <= 0) {
            BL(0x800158F4u, hle_fn_80015210);
            NV_R(31, 1);
        } else if (CMPS(R(0), 15) > 0) {
            BL(0x80015914u, hle_fn_80015200);
            NV_R(31, 3);
        } else {
            BL(0x80015908u, hle_fn_80015580);
            NV_R(31, 2);
        }
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(3) = gm_u32(R(3) + 472);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
    }
    BL(0x80015938u, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u32(R(30) + 508);
    R(6) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = R(3);
    NV_R(29, R(30) + R(6));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = D_802EDDD0;
    R(3) = gm_u32(R(29) + 472);
    R(6) = gm_u32(R(5) + R(0));
    R(5) = 103;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8001596Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(29) + 472);
    LFS(0, R(30) + 444);
    STFS(R(3) + 68, 0);
    LFS(0, F_8042B1C4);
    LFS(1, R(30) + 448);
    STFS(R(3) + 72, 1);
    gm_set_u32(R(30) + 536, R(31));
    R(4) = gm_u32(R(30) + 468);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 60);
    FS(0, F(1) - F(0));
    STFS(R(30) + 500, 0);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, R(0));
    R(0) = gm_u8(R(30) + 540);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 3;
        gm_set_u32(R(30) + 504, R(0));
    } else {
        LFS(0, F_8042B1A8);
        R(3) = 0;
        LFS(2, F_8042B1AC);
        R(0) = 1;
        LFS(1, F_8042B1C8);
        STFS(R(30) + 424, 2);
        STFS(R(30) + 432, 1);
        gm_set_u32(R(30) + 516, R(3));
        gm_set_u32(R(30) + 512, R(3));
        gm_set_u32(R(30) + 532, R(3));
        gm_set_u8(R(30) + 544, R(3));
        STFS(R(30) + 460, 0);
        STFS(R(30) + 464, 0);
        gm_set_u32(R(30) + 504, R(0));
    }
    R(0) = gm_u32(R(30) + 508);
    if (CMPS(R(0), 20) != 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 542, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 542, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(30) + 524, R(0));
    R(3) = R(30);
    BL(0x80015A2Cu, hle_fn_800156B0);
}
/* 0x80015A50 dSmallScore_c::UpMove (NSMBW-Decomp) - 116 bytes; calls fn_80015780, fn_800154E0 */
static void ssc_15a50(GM_CTX) {
    I2_FN(0x80015A50u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 543);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80015A74u, hle_fn_80015780);
        R(0) = 120;
        gm_set_u32(R(31) + 516, R(0));
    }
    R(3) = R(31);
    BL(0x80015A84u, hle_fn_800154E0);
    LFS(1, R(31) + 424);
    LFS(0, F_8042B1A8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u32(R(31) + 508);
    R(3) = 2;
    gm_set_u32(R(31) + 504, R(3));
    if (CMPS(R(0), 21) < 0) return;
    R(0) = 30;
    gm_set_u32(R(31) + 516, R(0));
}
/* 0x80015AD0 dSmallScore_c::DispWait (NSMBW-Decomp) - 292 bytes; calls fn_80015780, fn_800154E0 */
static void ssc_15ad0(GM_CTX) {
    I2_FN(0x80015AD0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 543);
    if (CMPS(R(0), 0) != 0) BL(0x80015AF4u, hle_fn_80015780);
    do {
        R(3) = R(31);
        BL(0x80015AFCu, hle_fn_800154E0);
        R(0) = gm_u32(R(31) + 520);
        R(3) = gm_u32(R(31) + 512);
        R(3) = R(3) + 1;
        gm_set_u32(R(31) + 512, R(3));
        if (CMPS(R(0), 4) == 0) {
            if (CMPS(R(3), 60) >= 0) break;
            return;
        }
        R(0) = gm_u32(R(31) + 516);
        if (CMPS(R(3), R(0)) < 0) return;
    } while (0);
    R(5) = 0;
    gm_set_u32(R(31) + 512, R(5));
    R(4) = gm_u32(R(31) + 468);
    R(0) = 4;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 472);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 476);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 480);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 484);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 488);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 492);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(4) = gm_u32(R(31) + 496);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    R(3) = gm_u32(R(31) + 536);
    gm_set_u8(R(31) + 543, R(5));
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 444);
    R(3) = R(31) + R(3);
    R(3) = gm_u32(R(3) + 472);
    STFS(R(3) + 68, 0);
    LFS(0, R(31) + 448);
    STFS(R(3) + 72, 0);
    gm_set_u32(R(31) + 504, R(0));
}
/* 0x80015C00 dSmallScore_c::GoalScoreDisp (NSMBW-Decomp) - 4 bytes */
static void ssc_15c00(GM_CTX) {
}
/* 0x80015CE0 dSmallScore_c::CreateSmallScore (NSMBW-Decomp) - 96 bytes */
static void ssc_15ce0(GM_CTX) {
    R(7) = gm_u32(R(3) + 468);
    R(0) = gm_u8(R(7) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(7) + 187, R(0));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 7) <= 0) return;
    }
    LFS(0, F_8042B1A8);
    R(0) = 0;
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    gm_set_u32(R(3) + 508, R(5));
    gm_set_u32(R(3) + 520, R(6));
    STFS(R(3) + 412, 2);
    STFS(R(3) + 416, 1);
    STFS(R(3) + 420, 0);
    STFS(R(3) + 424, 0);
    STFS(R(3) + 436, 0);
    STFS(R(3) + 440, 0);
    gm_set_u8(R(3) + 540, R(0));
    gm_set_u32(R(3) + 504, R(0));
}
/* 0x80015D40 dSmallScore_c::PosSet (NSMBW-Decomp) - 20 bytes */
static void ssc_15d40(GM_CTX) {
    LFS(1, R(4) + 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 412, 1);
    STFS(R(3) + 416, 0);
}

/* ================================================================== the entry points */
static void l1_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=dollayout1) */
GM_HLE_INT (DVDDiskCheck, A(0), 4) { stub_06780(GM_PASS); }
GM_HLE_INT (DBClose, A(0), 4) { elb_06790(GM_PASS); }
GM_HLE_INT (fn_800067D0, A(0), 4) { elb_067d0(GM_PASS); }
GM_HLE_INT (fn_800067E0, A(0), 4) { elb_067e0(GM_PASS); }
GM_HLE_INT (fn_80006850, A(0), 4) { elb_06850(GM_PASS); }
GM_HLE_INT (fn_80006870, A(0), 4) { elb_06870(GM_PASS); }
GM_HLE_INT (fn_800068B0, A(0), 4) { elb_068b0(GM_PASS); }
GM_HLE_INT (_Z30nsmbw__ArcResourceAccessor__dtPvi, A(0), 4) { elb_06930(GM_PASS); }
GM_HLE_INT (fn_800069A0, A(0), 4) { elb_069a0(GM_PASS); }
GM_HLE_INT (_Z39nsmbw__ArcResourceAccessor__GetResourcePvmPKcPm, A(0), 4) { elb_06a50(GM_PASS); }
GM_HLE_INT (fn_80006AA0, A(0), 192) { elb_06aa0(GM_PASS); }
GM_HLE_INT (fn_80006AF0, A(0), 4) { elb_06af0(GM_PASS); }
GM_HLE_INT (fn_80006B60, A(0), 192) { elb_06b60(GM_PASS); }
GM_HLE_INT (fn_80006BE0, A(0), 4) { elb_06be0(GM_PASS); }
GM_HLE_INT (fn_80006BF0, A(0), 192) { elb_06bf0(GM_PASS); }
GM_HLE_INT (fn_80006C50, A(0), 4, D_80429BC0, 4) { elb_06c50(GM_PASS); }
GM_HLE_INT (fn_80006CD0, A(0), 168) { elb_06cd0(GM_PASS); }
GM_HLE_INT (fn_80006D90, A(0), 4) { elb_06d90(GM_PASS); }
GM_HLE_INT (fn_80006DF0, A(0), 4) { elb_06df0(GM_PASS); }
GM_HLE_INT (fn_80006E30, A(0), 4) { elb_06e30(GM_PASS); }
GM_HLE_INT (CBGetBytesAvailableForRead, A(0), 4) { elb_07220(GM_PASS); }
GM_HLE_INT (fn_80007230, A(0), 4) { elb_07230(GM_PASS); }
GM_HLE_INT (fn_80007520, A(0), 4) { d2d_07520(GM_PASS); }
GM_HLE_INT (MakeScene, A(0), 4) { d2d_07610(GM_PASS); }
GM_HLE_INT (fn_800077A0, A(0), 12) { d2d_077a0(GM_PASS); }
GM_HLE_INT (fn_80007860, A(0), 4) { d2d_07860(GM_PASS); }
GM_HLE_INT (fn_80007BC0, A(0), 4722) { d2d_07bc0(GM_PASS); }
GM_HLE_INT (fn_80007DE0, A(0), 4) { d2d_07de0(GM_PASS); }
GM_HLE_INT (fn_80008440, A(0), 4) { d2d_08440(GM_PASS); }
GM_HLE_INT (fn_800086C0, A(0), 4) { d2d_086c0(GM_PASS); }
GM_HLE_INT (fn_80008A70, A(0), 12) { d2d_08a70(GM_PASS); }
GM_HLE_INT (fn_80008C50, A(0), 4) { d2d_08c50(GM_PASS); }
GM_HLE_INT (fn_80009220, A(0), 12) { d2d_09220(GM_PASS); }
GM_HLE_INT (fn_80009400, A(0), 4) { d2d_09400(GM_PASS); }
GM_HLE_INT (fn_800099D0, A(0), 4) { d2d_099d0(GM_PASS); }
GM_HLE_INT (fn_80009BD0, A(0), 4) { d2d_09bd0(GM_PASS); }
GM_HLE_INT (fn_8000A0C0, A(0), 169) { d2d_0a0c0(GM_PASS); }
GM_HLE_INT (fn_8000A3D0, A(0), 4) { d2d_0a3d0(GM_PASS); }
GM_HLE_INT (fn_8000AA70, A(0), 4) { d2d_0aa70(GM_PASS); }
GM_HLE_INT (fn_8000AB50, A(0), 4) { d2d_0ab50(GM_PASS); }
GM_HLE_INT (fn_8000AE50, A(0), 88) { d2d_0ae50(GM_PASS); }
GM_HLE_INT (fn_8000AEC0, A(0), 4) { d2d_0aec0(GM_PASS); }
GM_HLE_INT (fn_8000AFA0, A(0), 4) { d2d_0afa0(GM_PASS); }
GM_HLE_INT (fn_8000B320, A(0), 4) { d2d_0b320(GM_PASS); }
GM_HLE_INT (fn_8000B370, A(0), 4) { d2d_0b370(GM_PASS); }
GM_HLE_INT (fn_8000B530, A(0), 4) { d2d_0b530(GM_PASS); }
GM_HLE_INT (fn_8000BA70, A(0), 4) { d2d_0ba70(GM_PASS); }
GM_HLE_INT (fn_8000C020, A(0), 4) { d2d_0c020(GM_PASS); }
GM_HLE_INT (fn_8000C5C0, A(0), 4) { d2d_0c5c0(GM_PASS); }
GM_HLE_INT (fn_8000CA50, A(0), 4) { d2d_0ca50(GM_PASS); }
GM_HLE_INT (fn_8000D000, A(0), 4) { d2d_0d000(GM_PASS); }
GM_HLE_INT (fn_8000D0A0, A(0), 4) { d2d_0d0a0(GM_PASS); }
GM_HLE_INT (fn_8000D0D0, A(0), 4) { d2d_0d0d0(GM_PASS); }
GM_HLE_INT (fn_8000D170, A(0), 4) { d2d_0d170(GM_PASS); }
GM_HLE_INT (SetCullModeForMaterial__FPQ23m3d5mdl_ciUi, A(0), 4) { d2d_0d190(GM_PASS); }
GM_HLE_INT (fn_8000D260, A(0), 4) { d2d_0d260(GM_PASS); }
GM_HLE_INT (fn_8000D3B0, A(0), 4) { d2d_0d3b0(GM_PASS); }
GM_HLE_INT (fn_8000D500, A(0), 4) { d2d_0d500(GM_PASS); }
GM_HLE_INT (fn_8000D5B0, A(0), 4) { d2d_0d5b0(GM_PASS); }
GM_HLE_INT (fn_8000D660, A(0), 4) { d2d_0d660(GM_PASS); }
GM_HLE_INT (fn_8000D720, A(0), 4, D_80351680, 4) { d2d_0d720(GM_PASS); }
GM_HLE_INT (fn_8000D740, A(0), 3372) { proc_0d740(GM_PASS); }
GM_HLE_INT (fn_8000D7E0, A(0), 3356) { proc_0d7e0(GM_PASS); }
GM_HLE_INT (fn_8000D820, A(0), 4) { proc_0d820(GM_PASS); }
GM_HLE_INT (fn_8000D870, A(0), 8) { proc_0d870(GM_PASS); }
GM_HLE_INT (fn_8000D8A0, A(0), 4) { proc_0d8a0(GM_PASS); }
GM_HLE_INT (fn_8000D930, A(0), 4) { proc_0d930(GM_PASS); }
GM_HLE_INT (fn_8000DE70, A(0), 4) { proc_0de70(GM_PASS); }
GM_HLE_INT (fn_8000DF60, A(0), 3126) { proc_0df60(GM_PASS); }
GM_HLE_INT (fn_8000E030, A(0), 4) { proc_0e030(GM_PASS); }
GM_HLE_INT (fn_8000E060, A(0), 4) { proc_0e060(GM_PASS); }
GM_HLE_INT (fn_8000E840, A(0), 4) { proc_0e840(GM_PASS); }
GM_HLE_INT (fn_8000E910, A(0), 4, D_80351690, 4, D_80429BC8, 1, D_80429BC9, 1, D_80429BD0, 4) { proc_0e910(GM_PASS); }
GM_HLE_INT (fn_8000EBF0, A(0), 4) { proc_0ebf0(GM_PASS); }
GM_HLE_INT (fn_8000EDD0, A(0), 4) { proc_0edd0(GM_PASS); }
GM_HLE_INT (fn_8000EDF0, A(0), 4, D_80429BD8, 1, D_80429BE0, 4, D_80429BE8, 1, D_80429BF0, 4) { proc_0edf0(GM_PASS); }
GM_HLE_INT (fn_8000EEB0, A(0), 4) { proc_0eeb0(GM_PASS); }
GM_HLE_INT (fn_8000EF20, A(0), 4) { proc_0ef20(GM_PASS); }
GM_HLE_INT (fn_8000EFC0, A(0), 32) { proc_0efc0(GM_PASS); }
GM_HLE_INT (fn_8000F030, A(0), 4) { proc_0f030(GM_PASS); }
GM_HLE_INT (fn_8000F0F0, A(0), 4) { proc_0f0f0(GM_PASS); }
GM_HLE_INT (fn_8000F1B0, A(0), 4) { proc_0f1b0(GM_PASS); }
GM_HLE_INT (fn_8000F270, A(0), 40) { proc_0f270(GM_PASS); }
GM_HLE_INT (fn_8000F2E0, A(0), 4) { proc_0f2e0(GM_PASS); }
GM_HLE_INT (fn_8000F300, A(0), 4) { proc_0f300(GM_PASS); }
GM_HLE_INT (fn_8000F320, A(0), 40) { proc_0f320(GM_PASS); }
GM_HLE_INT (fn_8000F370, A(0), 40) { proc_0f370(GM_PASS); }
GM_HLE_INT (fn_8000F3E0, A(0), 4) { proc_0f3e0(GM_PASS); }
GM_HLE_INT (fn_8000F400, A(0), 4) { proc_0f400(GM_PASS); }
GM_HLE_INT (fn_8000F410, A(0), 40) { proc_0f410(GM_PASS); }
GM_HLE_INT (fn_8000F460, A(0), 208) { proc_0f460(GM_PASS); }
GM_HLE_INT (fn_8000F4B0, A(0), 4) { proc_0f4b0(GM_PASS); }
GM_HLE_INT (fn_8000F570, A(0), 4) { proc_0f570(GM_PASS); }
GM_HLE_INT (returnUnknown__Q23m3d6proc_cFv, A(0), 4) { proc_0f720(GM_PASS); }
GM_HLE_INT (fn_8000F730, A(0), 4) { proc_0f730(GM_PASS); }
GM_HLE_INT (fn_8000F7B0, A(0), 4) { proc_0f7b0(GM_PASS); }
GM_HLE_INT (fn_8000F800, A(0), 4) { proc_0f800(GM_PASS); }
GM_HLE_INT (fn_8000F830, A(0), 4) { proc_0f830(GM_PASS); }
GM_HLE_INT (fn_8000F840, A(0), 4) { proc_0f840(GM_PASS); }
GM_HLE_INT (fn_8000F880, A(0), 4) { proc_0f880(GM_PASS); }
GM_HLE_INT (fn_8000F900, A(0), 4) { proc_0f900(GM_PASS); }
GM_HLE_INT (fn_8000F950, A(0), 4) { proc_0f950(GM_PASS); }
GM_HLE_INT (fn_8000FBA0, A(0), 4) { proc_0fba0(GM_PASS); }
GM_HLE_INT (fn_8000FBF0, A(0), 4) { csg_0fbf0(GM_PASS); }
GM_HLE_INT (fn_8000FC30, A(0), 1078, D_80429BFC, 4) { csg_0fc30(GM_PASS); }
GM_HLE_INT (fn_8000FE50, A(0), 4) { csg_0fe50(GM_PASS); }
GM_HLE_INT (fn_8000FE90, A(0), 4) { csg_0fe90(GM_PASS); }
GM_HLE_INT (fn_8000FED0, A(0), 4) { csg_0fed0(GM_PASS); }
GM_HLE_INT (fn_8000FF10, A(0), 4) { csg_0ff10(GM_PASS); }
GM_HLE_INT (fn_8000FF70, A(0), 4) { csg_0ff70(GM_PASS); }
GM_HLE_INT (fn_8000FFB0, A(0), 4) { csg_0ffb0(GM_PASS); }
GM_HLE_INT (fn_8000FFF0, A(0), 4) { csg_0fff0(GM_PASS); }
GM_HLE_INT (fn_80010030, A(0), 4) { csg_10030(GM_PASS); }
GM_HLE_INT (fn_80010070, A(0), 4) { csg_10070(GM_PASS); }
GM_HLE_INT (fn_800100D0, A(0), 4) { csg_100d0(GM_PASS); }
GM_HLE_INT (fn_80010140, A(0), 4, D_80429BFC, 4) { csg_10140(GM_PASS); }
GM_HLE_INT (fn_80010290, A(0), 1103) { csg_10290(GM_PASS); }
GM_HLE_INT (WPADGetDpdSensitivity, A(0), 4) { csg_105b0(GM_PASS); }
GM_HLE_INT (fn_800105C0, A(0), 169) { csg_105c0(GM_PASS); }
GM_HLE_INT (fn_80010690, A(0), 4) { csg_10690(GM_PASS); }
GM_HLE_INT (fn_80010800, A(0), 1103) { csg_10800(GM_PASS); }
GM_HLE_INT (fn_800108C0, A(0), 4) { csg_108c0(GM_PASS); }
GM_HLE_INT (fn_80010950, A(0), 1089) { csg_10950(GM_PASS); }
GM_HLE_INT (fn_80010B00, A(0), 4) { csg_10b00(GM_PASS); }
GM_HLE_INT (fn_80010B10, A(0), 4) { csg_10b10(GM_PASS); }
GM_HLE_INT (fn_80010B40, A(0), 4) { csg_10b40(GM_PASS); }
GM_HLE_INT (fn_80010B50, A(0), 1076) { csg_10b50(GM_PASS); }
GM_HLE_INT (fn_80010DD0, A(0), 4) { csg_10dd0(GM_PASS); }
GM_HLE_INT (fn_80010F40, A(0), 4) { csg_10f40(GM_PASS); }
GM_HLE_INT (fn_80010F60, A(0), 4) { csg_10f60(GM_PASS); }
GM_HLE_INT (fn_80010F70, A(0), 4) { csg_10f70(GM_PASS); }
GM_HLE_INT (fn_80010FE0, A(0), 4) { csg_10fe0(GM_PASS); }
GM_HLE_INT (fn_80010FF0, A(0), 4) { csg_10ff0(GM_PASS); }
GM_HLE_INT (fn_80011000, A(0), 4) { csg_11000(GM_PASS); }
GM_HLE_INT (fn_80011020, A(0), 4) { csg_11020(GM_PASS); }
GM_HLE_INT (fn_800110B0, A(0), 1098) { csg_110b0(GM_PASS); }
GM_HLE_INT (fn_800110C0, A(0), 4) { csg_110c0(GM_PASS); }
GM_HLE_INT (fn_800110D0, A(0), 4) { csg_110d0(GM_PASS); }
GM_HLE_INT (fn_80011110, A(0), 4) { csg_11110(GM_PASS); }
GM_HLE_INT (fn_80011120, A(0), 4) { csg_11120(GM_PASS); }
GM_HLE_INT (fn_80011180, A(0), 1081) { csg_11180(GM_PASS); }
GM_HLE_INT (fn_80011220, A(0), 1098) { csg_11220(GM_PASS); }
GM_HLE_INT (fn_80011230, A(0), 4) { csg_11230(GM_PASS); }
GM_HLE_INT (fn_80011240, A(0), 4) { csg_11240(GM_PASS); }
GM_HLE_INT (fn_800112B0, A(0), 4) { csg_112b0(GM_PASS); }
GM_HLE_INT (fn_800112C0, A(0), 4) { csg_112c0(GM_PASS); }
GM_HLE_INT (fn_80011310, A(0), 4) { csg_11310(GM_PASS); }
GM_HLE_INT (fn_800113D0, A(0), 4) { csg_113d0(GM_PASS); }
GM_HLE_INT (fn_800113E0, A(0), 4) { csg_113e0(GM_PASS); }
GM_HLE_INT (fn_80011420, A(0), 4) { l1_selftest(GM_PASS); csg_11420(GM_PASS); }
GM_HLE_INT (fn_80011460, A(0), 4) { csg_11460(GM_PASS); }
GM_HLE_INT (fn_80011470, A(0), 4) { csg_11470(GM_PASS); }
GM_HLE_INT (fn_800114E0, A(0), 1085) { csg_114e0(GM_PASS); }
GM_HLE_INT (fn_800115A0, A(0), 4) { csg_115a0(GM_PASS); }
GM_HLE_INT (fn_800115B0, A(0), 4) { csg_115b0(GM_PASS); }
GM_HLE_INT (fn_800115C0, A(0), 4) { csg_115c0(GM_PASS); }
GM_HLE_INT (fn_80011630, A(0), 4) { csg_11630(GM_PASS); }
GM_HLE_INT (fn_80011640, A(0), 4) { csg_11640(GM_PASS); }
GM_HLE_INT (fn_80011660, A(0), 4) { csg_11660(GM_PASS); }
GM_HLE_INT (fn_80011720, A(0), 1099) { csg_11720(GM_PASS); }
GM_HLE_INT (fn_80011730, A(0), 4) { csg_11730(GM_PASS); }
GM_HLE_INT (fn_80011740, A(0), 4) { csg_11740(GM_PASS); }
GM_HLE_INT (fn_800117A0, A(0), 4) { csg_117a0(GM_PASS); }
GM_HLE_INT (fn_800117B0, A(0), 4) { csg_117b0(GM_PASS); }
GM_HLE_INT (fn_80011800, A(0), 4) { csg_11800(GM_PASS); }
GM_HLE_INT (fn_80011890, A(0), 1099) { csg_11890(GM_PASS); }
GM_HLE_INT (fn_800118A0, A(0), 4) { csg_118a0(GM_PASS); }
GM_HLE_INT (fn_800118B0, A(0), 4) { csg_118b0(GM_PASS); }
GM_HLE_INT (fn_80011920, A(0), 4) { csg_11920(GM_PASS); }
GM_HLE_INT (fn_80011930, A(0), 4) { csg_11930(GM_PASS); }
GM_HLE_INT (fn_80011950, A(0), 4) { csg_11950(GM_PASS); }
GM_HLE_INT (fn_800119F0, A(0), 1100) { csg_119f0(GM_PASS); }
GM_HLE_INT (fn_80011A00, A(0), 4) { csg_11a00(GM_PASS); }
GM_HLE_INT (fn_80011A10, A(0), 4) { csg_11a10(GM_PASS); }
GM_HLE_INT (fn_80011A70, A(0), 4) { csg_11a70(GM_PASS); }
GM_HLE_INT (fn_80011A80, A(0), 4) { csg_11a80(GM_PASS); }
GM_HLE_INT (fn_80011AD0, A(0), 4) { csg_11ad0(GM_PASS); }
GM_HLE_INT (fn_80011B60, A(0), 1100) { csg_11b60(GM_PASS); }
GM_HLE_INT (fn_80011B70, A(0), 4) { csg_11b70(GM_PASS); }
GM_HLE_INT (fn_80011B80, A(0), 4) { csg_11b80(GM_PASS); }
GM_HLE_INT (fn_80011BF0, A(0), 4) { csg_11bf0(GM_PASS); }
GM_HLE_INT (fn_80011C00, A(0), 4) { csg_11c00(GM_PASS); }
GM_HLE_INT (fn_80011C20, A(0), 4) { csg_11c20(GM_PASS); }
GM_HLE_INT (fn_80011CC0, A(0), 1101) { csg_11cc0(GM_PASS); }
GM_HLE_INT (fn_80011CD0, A(0), 4) { csg_11cd0(GM_PASS); }
GM_HLE_INT (fn_80011CE0, A(0), 4) { csg_11ce0(GM_PASS); }
GM_HLE_INT (fn_80011D40, A(0), 4) { csg_11d40(GM_PASS); }
GM_HLE_INT (fn_80011D50, A(0), 4) { csg_11d50(GM_PASS); }
GM_HLE_INT (fn_80011DA0, A(0), 4) { csg_11da0(GM_PASS); }
GM_HLE_INT (fn_80011E30, A(0), 1101) { csg_11e30(GM_PASS); }
GM_HLE_INT (fn_80011E40, A(0), 4) { csg_11e40(GM_PASS); }
GM_HLE_INT (fn_80011E50, A(0), 4) { csg_11e50(GM_PASS); }
GM_HLE_INT (fn_80011EC0, A(0), 4) { csg_11ec0(GM_PASS); }
GM_HLE_INT (fn_80011ED0, A(0), 4) { csg_11ed0(GM_PASS); }
GM_HLE_INT (fn_80011EF0, A(0), 4) { csg_11ef0(GM_PASS); }
GM_HLE_INT (fn_80011F90, A(0), 1102) { csg_11f90(GM_PASS); }
GM_HLE_INT (fn_80011FA0, A(0), 4) { csg_11fa0(GM_PASS); }
GM_HLE_INT (fn_80011FB0, A(0), 4) { csg_11fb0(GM_PASS); }
GM_HLE_INT (fn_80012010, A(0), 4) { csg_12010(GM_PASS); }
GM_HLE_INT (fn_80012020, A(0), 4) { csg_12020(GM_PASS); }
GM_HLE_INT (fn_80012070, A(0), 4) { csg_12070(GM_PASS); }
GM_HLE_INT (fn_80012100, A(0), 1102) { csg_12100(GM_PASS); }
GM_HLE_INT (fn_80012110, A(0), 4) { csg_12110(GM_PASS); }
GM_HLE_INT (fn_80012120, A(0), 4) { csg_12120(GM_PASS); }
GM_HLE_INT (fn_80012150, A(0), 1092) { csg_12150(GM_PASS); }
GM_HLE_INT (fn_80012160, A(0), 4) { csg_12160(GM_PASS); }
GM_HLE_INT (fn_80012170, A(0), 4) { csg_12170(GM_PASS); }
GM_HLE_INT (fn_800121D0, A(0), 4) { csg_121d0(GM_PASS); }
GM_HLE_INT (fn_800121E0, A(0), 4) { csg_121e0(GM_PASS); }
GM_HLE_INT (fn_800121F0, A(0), 4) { csg_121f0(GM_PASS); }
GM_HLE_INT (fn_80012220, A(0), 1093) { csg_12220(GM_PASS); }
GM_HLE_INT (fn_80012230, A(0), 4) { csg_12230(GM_PASS); }
GM_HLE_INT (fn_80012240, A(0), 4) { csg_12240(GM_PASS); }
GM_HLE_INT (fn_800122A0, A(0), 4) { csg_122a0(GM_PASS); }
GM_HLE_INT (fn_800122B0, A(0), 1097) { csg_122b0(GM_PASS); }
GM_HLE_INT (fn_800122C0, A(0), 4) { csg_122c0(GM_PASS); }
GM_HLE_INT (fn_80012320, A(0), 1095) { csg_12320(GM_PASS); }
GM_HLE_INT (fn_80012330, A(0), 1097) { csg_12330(GM_PASS); }
GM_HLE_INT (fn_800123C0, A(0), 4) { csg_123c0(GM_PASS); }
GM_HLE_INT (fn_80012450, A(0), 4) { csg_12450(GM_PASS); }
GM_HLE_INT (fn_80012460, A(0), 4) { csg_12460(GM_PASS); }
GM_HLE_INT (fn_80012470, A(0), 4) { csg_12470(GM_PASS); }
GM_HLE_INT (fn_800124A0, A(0), 4) { csg_124a0(GM_PASS); }
GM_HLE_INT (fn_800124B0, A(0), 4) { csg_124b0(GM_PASS); }
GM_HLE_INT (fn_80012500, A(0), 4) { csg_12500(GM_PASS); }
GM_HLE_INT (fn_80012560, A(0), 1097) { csg_12560(GM_PASS); }
GM_HLE_INT (fn_800125C0, A(0), 1044) { csg_125c0(GM_PASS); }
GM_HLE_INT (fn_800126A0, A(0), 4) { csg_126a0(GM_PASS); }
GM_HLE_INT (fn_80012770, A(0), 4) { csg_12770(GM_PASS); }
GM_HLE_INT (fn_80012780, A(0), 16) { csg_12780(GM_PASS); }
GM_HLE_INT (fn_800127E0, A(0), 4) { csg_127e0(GM_PASS); }
GM_HLE_INT (fn_800127F0, A(0), 4) { csg_127f0(GM_PASS); }
GM_HLE_INT (fn_80012810, A(0), 4) { csg_12810(GM_PASS); }
GM_HLE_INT (fn_80012830, A(0), 4) { csg_12830(GM_PASS); }
GM_HLE_INT (fn_80012850, A(0), 4) { csg_12850(GM_PASS); }
GM_HLE_INT (fn_80012860, A(0), 4) { csg_12860(GM_PASS); }
GM_HLE_INT (fn_80012870, A(0), 4) { csg_12870(GM_PASS); }
GM_HLE_INT (fn_80012880, A(0), 17) { csg_12880(GM_PASS); }
GM_HLE_INT (fn_80012890, A(0), 4) { csg_12890(GM_PASS); }
GM_HLE_INT (fn_800128A0, A(0), 4) { csg_128a0(GM_PASS); }
GM_HLE_INT (fn_800128B0, A(0), 4) { csg_128b0(GM_PASS); }
GM_HLE_INT (fn_800128C0, A(0), 4) { csg_128c0(GM_PASS); }
GM_HLE_INT (fn_800128D0, A(0), 4) { csg_128d0(GM_PASS); }
GM_HLE_INT (fn_800128E0, A(0), 4) { csg_128e0(GM_PASS); }
GM_HLE_INT (fn_800128F0, A(0), 4) { csg_128f0(GM_PASS); }
GM_HLE_INT (fn_80012900, A(0), 4) { csg_12900(GM_PASS); }
GM_HLE_INT (fn_800129A0, A(0), 4, D_80429BF8, 4, D_80429C00, 2, D_80429C04, 1) { csg_129a0(GM_PASS); }
GM_HLE_INT (fn_800141E0, A(0), 4) { stb_141e0(GM_PASS); }
GM_HLE_INT (fn_80014200, A(0), 4) { stb_14200(GM_PASS); }
GM_HLE_INT (fn_80014340, A(0), 4) { tile_14340(GM_PASS); }
GM_HLE_INT (__ct__12TileRendererFv, A(0), 31) { tile_145b0(GM_PASS); }
GM_HLE_INT (__dt__12TileRendererFv, A(0), 4) { tile_145f0(GM_PASS); }
GM_HLE_INT (fn_80014630, A(0), 4) { tile_14630(GM_PASS); }
GM_HLE_INT (fn_80014640, A(0), 4) { tile_14640(GM_PASS); }
GM_HLE_INT (fn_80014660, A(0), 12) { tile_14660(GM_PASS); }
GM_HLE_INT (fn_80014670, A(0), 4) { tile_14670(GM_PASS); }
GM_HLE_INT (fn_80014680, A(0), 4) { tile_14680(GM_PASS); }
GM_HLE_INT (fn_80014690, A(0), 4) { tile_14690(GM_PASS); }
GM_HLE_INT (fn_800146A0, A(0), 20) { tile_146a0(GM_PASS); }
GM_HLE_INT (setPosition__12TileRendererFfff, A(0), 24) { tile_146b0(GM_PASS); }
GM_HLE_INT (fn_800146C0, A(0), 4) { tile_146c0(GM_PASS); }
GM_HLE_INT (setVars__12TileRendererFf, A(0), 31) { tile_146d0(GM_PASS); }
GM_HLE_INT (fn_800146F0, A(0), 31) { tile_146f0(GM_PASS); }
GM_HLE_INT (fn_80014710, A(0), 4) { tile_14710(GM_PASS); }
GM_HLE_INT (fn_80014750, A(0), 4) { tile_14750(GM_PASS); }
GM_HLE_INT (fn_800147A0, A(0), 4) { tile_147a0(GM_PASS); }
GM_HLE_INT (fn_800147E0, A(0), 4) { tile_147e0(GM_PASS); }
GM_HLE_INT (add__Q212TileRenderer4ListFP12TileRenderer, A(0), 12) { tile_14820(GM_PASS); }
GM_HLE_INT (remove__Q212TileRenderer4ListFP12TileRenderer, A(0), 12) { tile_14860(GM_PASS); }
GM_HLE_INT (fn_800148B0, A(0), 4) { tile_148b0(GM_PASS); }
GM_HLE_INT (GKI_init_timer_list, A(0), 12) { tile_148f0(GM_PASS); }
GM_HLE_INT (fn_80014910, A(0), 4) { tile_14910(GM_PASS); }
GM_HLE_INT (fn_80014970, A(0), 12) { tile_14970(GM_PASS); }
GM_HLE_INT (fn_800149C0, A(0), 4) { tile_149c0(GM_PASS); }
GM_HLE_INT (fn_80014A20, A(0), 4) { tile_14a20(GM_PASS); }
GM_HLE_INT (fn_80014A30, A(0), 12) { tile_14a30(GM_PASS); }
GM_HLE_INT (fn_80014AD0, A(0), 4) { tile_14ad0(GM_PASS); }
GM_HLE_INT (fn_80014B30, A(0), 12) { tile_14b30(GM_PASS); }
GM_HLE_INT (fn_80014B80, A(0), 4) { tile_14b80(GM_PASS); }
GM_HLE_INT (fn_80014BE0, A(0), 4) { tile_14be0(GM_PASS); }
GM_HLE_INT (fn_80014BF0, A(0), 4) { tile_14bf0(GM_PASS); }
GM_HLE_INT (fn_80014EF0, A(0), 4) { tile_14ef0(GM_PASS); }
GM_HLE_INT (fn_80014F00, A(0), 4) { tile_14f00(GM_PASS); }
GM_HLE_INT (fn_80014F10, A(0), 542) { ssc_14f10(GM_PASS); }
GM_HLE_INT (fn_80014F80, A(0), 4, D_80429C08, 4) { ssc_14f80(GM_PASS); }
GM_HLE_INT (fn_80014FF0, A(0), 546) { ssc_14ff0(GM_PASS); }
GM_HLE_INT (fn_800151F0, A(0), 4) { ssc_151f0(GM_PASS); }
GM_HLE_INT (fn_80015200, A(0), 4) { ssc_15200(GM_PASS); }
GM_HLE_INT (fn_80015210, A(0), 4, D_80351EA8, 1, D_80351EBC, 1, D_80429C0C, 1, D_80429C0D, 1) { ssc_15210(GM_PASS); }
GM_HLE_INT (fn_800153B0, A(0), 4, D_80351ED0, 1, D_80429C0E, 1) { ssc_153b0(GM_PASS); }
GM_HLE_INT (fn_800154E0, A(0), 532) { ssc_154e0(GM_PASS); }
GM_HLE_INT (fn_80015580, A(0), 4, D_80429C0F, 1, D_80429C10, 1, D_80429C18, 1, D_80429C20, 1) { ssc_15580(GM_PASS); }
GM_HLE_INT (fn_800156B0, A(0), 165) { ssc_156b0(GM_PASS); }
GM_HLE_INT (fn_80015780, A(0), 545) { ssc_15780(GM_PASS); }
GM_HLE_INT (fn_80015860, A(0), 545) { ssc_15860(GM_PASS); }
GM_HLE_INT (fn_80015A50, A(0), 520) { ssc_15a50(GM_PASS); }
GM_HLE_INT (fn_80015AD0, A(0), 544) { ssc_15ad0(GM_PASS); }
GM_HLE_INT (fn_80015C00, A(0), 4) { ssc_15c00(GM_PASS); }
GM_HLE_INT (fn_80015CE0, A(0), 541) { ssc_15ce0(GM_PASS); }
GM_HLE_INT (fn_80015D40, A(0), 420) { ssc_15d40(GM_PASS); }

/* ================================================================== the self-test
 * RT_GM_SELFTEST=dollayout1: the 86 leaf functions (no calls) against their PowerPC versions over a
 * scratch object (random words, half of them pointers into it), 300 rounds; the scratch and the low
 * memory a small number taken as a pointer reaches are compared and put back. Run from the first
 * call of fn_80011420 (the course-select guide's, reached on the world map). */
#define L1_SCRATCH          0x80380000u
#define L1_SCRATCH_LEN      0x2000
#define L1_S_PTR            (L1_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define L1_S_PTRS           0x1000                  /* (the pointers lead into the first 0x1000 bytes) */
#define L1_LOWMEM           0x80000000u
#define L1_LOWMEM_LEN       0x20000
static const gm_test_t l1_tests[] = {
    GM_TEST(DBClose, 0, "iiii"), GM_TEST(fn_80006850, 0, "iiii"), GM_TEST(CBGetBytesAvailableForRead, 0, "iiii"),
    GM_TEST(fn_8000AE50, 0, "iiii"), GM_TEST(fn_8000D0A0, 0, "iiii"), GM_TEST(fn_8000D0D0, 0, "iiii"),
    GM_TEST(fn_8000D170, 0, "iiii"), GM_TEST(fn_8000D720, 0, "iiii"), GM_TEST(fn_8000D870, 0, "iiii"),
    GM_TEST(fn_8000E030, 0, "iiii"), GM_TEST(fn_8000EFC0, 0, "iiii"), GM_TEST(fn_8000F400, 0, "iiii"),
    GM_TEST(returnUnknown__Q23m3d6proc_cFv, 0, "iiii"), GM_TEST(fn_8000F7B0, 0, "iiii"), GM_TEST(fn_8000F830, 0, "iiii"),
    GM_TEST(WPADGetDpdSensitivity, 0, "iiii"), GM_TEST(fn_800108C0, 0, "iiii"), GM_TEST(fn_80010F40, 0, "iiii"),
    GM_TEST(fn_80010F60, 0, "iiii"), GM_TEST(fn_80010FF0, 0, "iiii"), GM_TEST(fn_800110B0, 0, "iiii"),
    GM_TEST(fn_80011110, 0, "iiii"), GM_TEST(fn_80011220, 0, "iiii"), GM_TEST(fn_80011230, 0, "iiii"),
    GM_TEST(fn_800113D0, 0, "iiii"), GM_TEST(fn_80011460, 0, "iiii"), GM_TEST(fn_800115A0, 0, "iiii"),
    GM_TEST(fn_800115B0, 0, "iiii"), GM_TEST(fn_80011630, 0, "iiii"), GM_TEST(fn_80011720, 0, "iiii"),
    GM_TEST(fn_800117A0, 0, "iiii"), GM_TEST(fn_80011890, 0, "iiii"), GM_TEST(fn_800118A0, 0, "iiii"),
    GM_TEST(fn_80011920, 0, "iiii"), GM_TEST(fn_800119F0, 0, "iiii"), GM_TEST(fn_80011A70, 0, "iiii"),
    GM_TEST(fn_80011B60, 0, "iiii"), GM_TEST(fn_80011B70, 0, "iiii"), GM_TEST(fn_80011BF0, 0, "iiii"),
    GM_TEST(fn_80011CC0, 0, "iiii"), GM_TEST(fn_80011D40, 0, "iiii"), GM_TEST(fn_80011E30, 0, "iiii"),
    GM_TEST(fn_80011E40, 0, "iiii"), GM_TEST(fn_80011EC0, 0, "iiii"), GM_TEST(fn_80011F90, 0, "iiii"),
    GM_TEST(fn_80012010, 0, "iiii"), GM_TEST(fn_80012100, 0, "iiii"), GM_TEST(fn_80012110, 0, "iiii"),
    GM_TEST(fn_80012150, 0, "iiii"), GM_TEST(fn_800121D0, 0, "iiii"), GM_TEST(fn_800121E0, 0, "iiii"),
    GM_TEST(fn_80012220, 0, "iiii"), GM_TEST(fn_800122A0, 0, "iiii"), GM_TEST(fn_800122B0, 0, "iiii"),
    GM_TEST(fn_80012320, 0, "iiii"), GM_TEST(fn_80012450, 0, "iiii"), GM_TEST(fn_800124A0, 0, "iiii"),
    GM_TEST(fn_80012560, 0, "iiii"), GM_TEST(fn_80012770, 0, "iiii"), GM_TEST(fn_800127E0, 0, "iiii"),
    GM_TEST(fn_80012880, 0, "iiii"), GM_TEST(fn_800128A0, 0, "iiii"), GM_TEST(fn_800128C0, 0, "iiii"),
    GM_TEST(fn_800128E0, 0, "iiii"), GM_TEST(fn_80012900, 0, "iiii"), GM_TEST(__ct__12TileRendererFv, 0, "iiii"),
    GM_TEST(fn_80014630, 0, "iiii"), GM_TEST(fn_80014640, 0, "iiii"), GM_TEST(fn_80014660, 0, "iiii"),
    GM_TEST(fn_80014670, 0, "iiii"), GM_TEST(fn_80014680, 0, "iiii"), GM_TEST(fn_80014690, 0, "iiii"),
    GM_TEST(fn_800146A0, 0, "iiii"), GM_TEST(setPosition__12TileRendererFfff, 0, "iiii"), GM_TEST(fn_800146C0, 0, "iiii"),
    GM_TEST(setVars__12TileRendererFf, 0, "iiii"), GM_TEST(fn_800146F0, 0, "iiii"), GM_TEST(add__Q212TileRenderer4ListFP12TileRenderer, 0, "iiii"),
    GM_TEST(remove__Q212TileRenderer4ListFP12TileRenderer, 0, "iiii"), GM_TEST(GKI_init_timer_list, 0, "iiii"), GM_TEST(fn_80014EF0, 0, "iiii"),
    GM_TEST(fn_80014F00, 0, "iiii"), GM_TEST(fn_80015780, 0, "iiii"), GM_TEST(fn_80015C00, 0, "iiii"),
    GM_TEST(fn_80015CE0, 0, "iiii"), GM_TEST(fn_80015D40, 0, "iiii"),
};
static void l1_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < L1_SCRATCH_LEN; a += 4)
        gm_set_u32(L1_SCRATCH + a, gm_rand() % 2 ? L1_SCRATCH + (gm_rand() % L1_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t l1_arg(char k) {
    if (k == 'i') return gm_rand() % 2 ? gm_rand() % 8 : L1_SCRATCH + (gm_rand() % L1_S_PTRS & ~3u);
    return 0xDEADBEEFu;
}
static void l1_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("dollayout1")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { L1_S_PTR, L1_SCRATCH_LEN - 0x1000, L1_SCRATCH, 0x1000, L1_LOWMEM, L1_LOWMEM_LEN };
    const gm_selftest_t t = { "dollayout1", l1_tests, (int)(sizeof l1_tests / sizeof *l1_tests), 300, r, 3, l1_randomize, l1_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
